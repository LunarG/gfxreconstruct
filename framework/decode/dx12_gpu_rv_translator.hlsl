/*
** Copyright (c) 2026 LunarG, Inc.
**
** Permission is hereby granted, free of charge, to any person obtaining a
** copy of this software and associated documentation files (the "Software"),
** to deal in the Software without restriction, including without limitation
** the rights to use, copy, modify, merge, publish, distribute, sublicense,
** and/or sell copies of the Software, and to permit persons to whom the
** Software is furnished to do so, subject to the following conditions:
**
** The above copyright notice and this permission notice shall be included in
** all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
** IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
** FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
** AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
** LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
** FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
** DEALINGS IN THE SOFTWARE.
*/

// GPU translation of resource values (decode/dx12_gpu_rv_translator.h).
//
// Table layout (ByteAddressBuffer `table`, one buffer per command list recording), all offsets in bytes:
//   0   uint  count     VA ranges in the table, sorted by capture start, disjoint
//   16  range 0, 48 range 1, ... 32 bytes each: capture_start(8) capture_end(8) replay_start(8) unused(8)
//
// Statistics (RWByteAddressBuffer `stats`, one per pass): 0 unmapped, 4 samples, 16 + 16*i sample i:
//   TLAS pass:   { index, dword at +48 of the desc (InstanceID:24 | InstanceMask:8), address lo, hi }

// 64-bit compare and add on uint2 (x low, y high): every DXR-capable GPU has 64-bit integers, but the
// pair form needs no shader model feature and is exact.
bool Less(uint2 a, uint2 b)
{
    return (a.y < b.y) || ((a.y == b.y) && (a.x < b.x));
}

uint2 Sub(uint2 a, uint2 b)
{
    uint2 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y - ((a.x < b.x) ? 1u : 0u);
    return r;
}

uint2 Add(uint2 a, uint2 b)
{
    uint2 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y + ((r.x < a.x) ? 1u : 0u);
    return r;
}

ByteAddressBuffer   src    : register(t0);
ByteAddressBuffer   table  : register(t1);
RWByteAddressBuffer dst    : register(u0);
RWByteAddressBuffer stats  : register(u1);

// replay VA of a capture VA, or found == false. Binary search for the last range starting at or
// before the address, then check the range's end.
uint2 Translate(uint2 address, out bool found)
{
    found  = false;
    uint lo = 0;
    uint hi = table.Load(0);
    while (lo < hi)
    {
        uint  mid   = (lo + hi) / 2;
        uint2 start = table.Load2(16 + mid * 32);
        if (Less(address, start))
        {
            hi = mid;
        }
        else
        {
            lo = mid + 1;
        }
    }
    if (lo == 0)
    {
        return address;
    }
    uint  entry = 16 + (lo - 1) * 32;
    uint2 start = table.Load2(entry);
    uint2 end   = table.Load2(entry + 8);
    if (!Less(address, end))
    {
        return address;
    }
    found = true;
    return Add(table.Load2(entry + 16), Sub(address, start));
}

// ---------------------------------------------------------------------------------------------------
// TLAS instance descriptors: one thread per 64-byte desc, translate the AccelerationStructure at +56.

cbuffer Params : register(b0)
{
    uint num_descs;      // D3D12_RAYTRACING_INSTANCE_DESC entries to translate
    uint src_offset;     // byte offset of desc 0 in `src` (the view starts at the 16-byte floor)
    uint stats_capacity; // samples `stats` can hold
};

[numthreads(64, 1, 1)]
void main_tlas(uint3 id : SV_DispatchThreadID)
{
    uint i = id.x;
    if (i >= num_descs)
    {
        return;
    }

    uint  in_base  = src_offset + i * 64;
    uint  out_base = i * 64;
    uint4 d0       = src.Load4(in_base);
    uint4 d1       = src.Load4(in_base + 16);
    uint4 d2       = src.Load4(in_base + 32);
    uint4 d3       = src.Load4(in_base + 48); // .zw = AccelerationStructure at +56

    uint2 address = uint2(d3.z, d3.w);
    if ((address.x | address.y) != 0)
    {
        bool  found;
        uint2 mapped = Translate(address, found);
        if (found)
        {
            d3.z = mapped.x;
            d3.w = mapped.y;
        }
        else
        {
            uint n;
            stats.InterlockedAdd(0, 1, n);
            if (n < stats_capacity)
            {
                stats.Store4(16 + n * 16, uint4(i, d3.x, address.x, address.y));
                uint unused;
                stats.InterlockedAdd(4, 1, unused);
            }
        }
    }

    dst.Store4(out_base, d0);
    dst.Store4(out_base + 16, d1);
    dst.Store4(out_base + 32, d2);
    dst.Store4(out_base + 48, d3);
}
