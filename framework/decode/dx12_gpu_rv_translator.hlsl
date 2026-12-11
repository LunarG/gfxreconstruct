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
// Record data, at record_data_offset in the table (a pass parameter). Offsets are relative to it:
//   0   uint  heap_count     GPU-visible descriptor heaps, sorted by capture begin
//   4   uint  shader_count   shader identifiers, sorted by capture identifier (256-bit compare, dword 7 first)
//   8   uint  shaders_offset where the identifiers start (after the heaps and the layout entries)
//   16  heap i, 32 bytes: capture_begin(8) capture_end(8) replay_begin(8) capture_increment(4) replay_increment(4)
//   then layout entries, 8 bytes each: offset(4) kind(4) -- offset relative to the record's local root
//        arguments (after the identifier), kind 1 = GPU VA, 2 = GPU descriptor handle
//   shaders_offset  shader i, 80 bytes: capture_id(32) replay_id(32) layout_offset(4) layout_count(4) unused(8)
//
// Statistics (RWByteAddressBuffer `stats`, one per pass): 0 unmapped, 4 samples, 8 records whose identifier is not in
// the table (records pass), 16 + 16*i sample i:
//   TLAS pass:    { index, dword at +48 of the desc (InstanceID:24 | InstanceMask:8), address lo, hi }
//   records pass: { record, shader table:8 | kind:8 | offset:16, address lo, hi }
//   indirect pass: { command, kind:8 (4 = argument GPU VA) | offset:16, address lo, hi } or
//                  { command, shader table:8 | kind:8 (3 = shader table start) | offset in the desc:16, address lo, hi }
// The pointer and indirect passes keep more at 160 and up (see them).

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

// replay GPU descriptor handle of a capture handle, rescaled by the heap's increments. `heaps` is the
// byte offset of heap 0 in the table.
uint2 TranslateHandle(uint heaps, uint count, uint2 handle, out bool found)
{
    found  = false;
    uint lo = 0;
    uint hi = count;
    while (lo < hi)
    {
        uint  mid   = (lo + hi) / 2;
        uint2 start = table.Load2(heaps + mid * 32);
        if (Less(handle, start))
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
        return handle;
    }
    uint  entry = heaps + (lo - 1) * 32;
    uint2 start = table.Load2(entry);
    uint2 end   = table.Load2(entry + 8);
    if (!Less(handle, end))
    {
        return handle;
    }
    found              = true;
    uint capture_inc   = table.Load(entry + 24);
    uint replay_inc    = table.Load(entry + 28);
    uint offset        = Sub(handle, start).x; // heaps are far smaller than 4 GB
    uint replay_offset = (capture_inc == replay_inc) ? offset : (offset / capture_inc) * replay_inc;
    return Add(table.Load2(entry + 16), uint2(replay_offset, 0));
}

// ---------------------------------------------------------------------------------------------------
// TLAS instance descriptors: one thread per 64-byte desc, translate the AccelerationStructure at +56.

cbuffer Params : register(b0)
{
    uint num_descs;      // D3D12_RAYTRACING_INSTANCE_DESC entries to translate
    uint src_offset;     // byte offset of desc 0 in `src` (the view starts at the 16-byte floor)
    uint stats_capacity; // samples `stats` can hold
    uint dst_offset;     // byte offset of desc 0 in `dst`
    uint index_base;     // added to the thread index in samples (the pointer pass runs this once per desc)
    uint unused;         // keeps the root view that follows in an argument record 8-byte aligned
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
    uint  out_base = dst_offset + i * 64;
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
                stats.Store4(16 + n * 16, uint4(index_base + i, d3.x, address.x, address.y));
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

// ---------------------------------------------------------------------------------------------------
// Shader tables of a direct DispatchRays: one thread per record. The record is copied verbatim, then
// its identifier is looked up; a hit rewrites the identifier and the local root arguments its layout
// names. A miss (or an all-zero identifier) is not a record -- what the CPU translator does too --
// and stays a plain copy.

cbuffer RecordParams : register(b1)
{
    uint r_num_records;
    uint r_record_bytes;       // stride, or the table size for a single-record table
    uint r_src_offset;         // byte offset of record 0 in `src` (the view starts at the 16-byte floor)
    uint r_dst_offset;         // byte offset of record 0 in `dst` (this shader table's place in the shadow)
    uint r_record_data_offset; // byte offset of the record data in `table`
    uint r_shader_table;       // 0 raygen, 1 miss, 2 hit group, 3 callable (for the samples)
    uint r_stats_capacity;     // samples `stats` can hold
    uint r_unused;             // keeps the struct a multiple of 8 bytes for the argument records of an indirect pass
};

bool LessId(uint4 a0, uint4 a1, uint4 b0, uint4 b1)
{
    if (a1.w != b1.w) return a1.w < b1.w;
    if (a1.z != b1.z) return a1.z < b1.z;
    if (a1.y != b1.y) return a1.y < b1.y;
    if (a1.x != b1.x) return a1.x < b1.x;
    if (a0.w != b0.w) return a0.w < b0.w;
    if (a0.z != b0.z) return a0.z < b0.z;
    if (a0.y != b0.y) return a0.y < b0.y;
    return a0.x < b0.x;
}

bool EqualId(uint4 a0, uint4 a1, uint4 b0, uint4 b1)
{
    return all(a0 == b0) && all(a1 == b1);
}

[numthreads(64, 1, 1)]
void main_records(uint3 id : SV_DispatchThreadID)
{
    uint i = id.x;
    if (i >= r_num_records)
    {
        return;
    }
    uint in_base  = r_src_offset + i * r_record_bytes;
    uint out_base = r_dst_offset + i * r_record_bytes;

    uint off = 0;
    for (; off + 16 <= r_record_bytes; off += 16)
    {
        dst.Store4(out_base + off, src.Load4(in_base + off));
    }
    for (; off + 4 <= r_record_bytes; off += 4)
    {
        dst.Store(out_base + off, src.Load(in_base + off));
    }

    uint4 id0 = src.Load4(in_base);
    uint4 id1 = src.Load4(in_base + 16);
    if (all(id0 == 0) && all(id1 == 0))
    {
        return; // empty record
    }

    uint data         = r_record_data_offset;
    uint heap_count   = table.Load(data);
    uint shader_count = table.Load(data + 4);
    uint shaders      = data + table.Load(data + 8);
    uint lo           = 0;
    uint hi           = shader_count;
    while (lo < hi)
    {
        uint  mid = (lo + hi) / 2;
        uint4 k0  = table.Load4(shaders + mid * 80);
        uint4 k1  = table.Load4(shaders + mid * 80 + 16);
        if (LessId(id0, id1, k0, k1))
        {
            hi = mid;
        }
        else
        {
            lo = mid + 1;
        }
    }
    uint unused;
    if (lo == 0)
    {
        stats.InterlockedAdd(8, 1, unused);
        return;
    }
    uint  entry = shaders + (lo - 1) * 80;
    uint4 k0    = table.Load4(entry);
    uint4 k1    = table.Load4(entry + 16);
    if (!EqualId(id0, id1, k0, k1))
    {
        stats.InterlockedAdd(8, 1, unused);
        return;
    }
    dst.Store4(out_base, table.Load4(entry + 32));
    dst.Store4(out_base + 16, table.Load4(entry + 48));

    uint layout       = data + table.Load(entry + 64);
    uint layout_count = table.Load(entry + 68);
    for (uint e = 0; e < layout_count; ++e)
    {
        uint2 ent  = table.Load2(layout + e * 8);
        uint  at   = 32 + ent.x;
        uint  kind = ent.y;
        if (at + 8 > r_record_bytes)
        {
            continue;
        }
        uint2 value = src.Load2(in_base + at);
        if ((value.x | value.y) == 0)
        {
            continue;
        }
        bool  found;
        uint2 mapped;
        if (kind == 1)
        {
            mapped = Translate(value, found);
        }
        else
        {
            mapped = TranslateHandle(data + 16, heap_count, value, found);
        }
        if (found)
        {
            dst.Store2(out_base + at, mapped);
        }
        else
        {
            uint n;
            stats.InterlockedAdd(0, 1, n);
            if (n < r_stats_capacity)
            {
                stats.Store4(16 + n * 16, uint4(i, (r_shader_table << 24) | (kind << 16) | at, value.x, value.y));
                stats.InterlockedAdd(4, 1, unused);
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------
// ExecuteIndirect with address arguments: one thread per command. The command is copied verbatim
// into the shadow argument buffer, and for a live command (below the count) every GPU VA the
// signature carries (vertex and index buffer views, root views) is translated in place. A
// DISPATCH_RAYS argument goes further: each shader table named by its desc gets space in a shadow
// pool (bump allocation, 64-byte aligned, data from offset 64), the desc in the shadow arguments is
// pointed at that space, and one argument record for the records pass is written per (command,
// shader table): the RecordParams constants, the root SRV (the application's shader table at its
// replay address, floored to 16) and the dispatch size. Commands past the count, empty shader tables
// and pool overflow produce empty dispatches.
//
// Records pass argument record (64 bytes): 0..31 RecordParams, 32 SRV VA (8), 40 dispatch groups (12).
// Extra statistics: 240 shader tables that did not fit the pool, 244 shader tables the pass does not
// handle (size, stride or alignment), 248 the most pool bytes needed (the cursor after an allocation).

cbuffer IndirectParams : register(b2)
{
    uint  e_max_commands;
    uint  e_stride;             // bytes per command in the argument buffer
    uint  e_arg_offset;         // byte offset of command 0 in `src` (the view starts at the 16-byte floor)
    uint  e_desc_offset;        // D3D12_DISPATCH_RAYS_DESC within a command
    uint  e_count_present;      // 1 = min(count buffer value, max_commands)
    uint  e_count_offset;       // byte offset of the count in `count_src`
    uint  e_pool_bytes;         // size of `pool`
    uint  e_pool_va_lo;         // GPU VA of `pool`
    uint  e_pool_va_hi;
    uint  e_stats_capacity;     // samples `stats` can hold
    uint  e_record_data_offset; // byte offset of the record data in `table`, for the records pass
    uint  e_desc_present;       // 1 = the signature carries a DISPATCH_RAYS desc (`record_args` and `pool` are bound)
    uint  e_va_count;           // GPU VAs per command, at the offsets below
    uint  e_unused0;
    uint  e_unused1;
    uint  e_unused2;
    uint4 e_va_offsets[4];      // 16 byte offsets within a command
};

ByteAddressBuffer   count_src   : register(t2);
RWByteAddressBuffer record_args : register(u2);
RWByteAddressBuffer pool        : register(u3);

[numthreads(64, 1, 1)]
void main_indirect(uint3 id : SV_DispatchThreadID)
{
    uint i = id.x;
    if (i >= e_max_commands)
    {
        return;
    }
    uint in_base  = e_arg_offset + i * e_stride;
    uint out_base = i * e_stride;
    uint off      = 0;
    for (; off + 16 <= e_stride; off += 16)
    {
        dst.Store4(out_base + off, src.Load4(in_base + off));
    }
    for (; off + 4 <= e_stride; off += 4)
    {
        dst.Store(out_base + off, src.Load(in_base + off));
    }

    // Empty argument records first. Live shader tables overwrite theirs below.
    if (e_desc_present != 0)
    {
        for (uint t0 = 0; t0 < 4; ++t0)
        {
            uint arg = (i * 4 + t0) * 64;
            for (uint w = 0; w < 64; w += 16)
            {
                record_args.Store4(arg + w, uint4(0, 0, 0, 0));
            }
            record_args.Store3(arg + 40, uint3(0, 1, 1));
        }
    }

    uint count = e_max_commands;
    if (e_count_present != 0)
    {
        count = min(count_src.Load(e_count_offset), e_max_commands);
    }
    if (i >= count)
    {
        return;
    }
    uint unused;
    for (uint k = 0; k < e_va_count; ++k)
    {
        uint  at    = e_va_offsets[k / 4][k % 4];
        uint2 value = src.Load2(in_base + at);
        if ((value.x | value.y) == 0)
        {
            continue;
        }
        bool  found;
        uint2 mapped = Translate(value, found);
        if (found)
        {
            dst.Store2(out_base + at, mapped);
        }
        else
        {
            uint n;
            stats.InterlockedAdd(0, 1, n);
            if (n < e_stats_capacity)
            {
                stats.Store4(16 + n * 16, uint4(i, (4u << 16) | at, value.x, value.y));
                stats.InterlockedAdd(4, 1, unused);
            }
        }
    }
    if (e_desc_present == 0)
    {
        return;
    }

    uint  desc    = in_base + e_desc_offset;
    uint2 pool_va = uint2(e_pool_va_lo, e_pool_va_hi);
    for (uint t = 0; t < 4; ++t)
    {
        // D3D12_DISPATCH_RAYS_DESC: raygen {start, size} at 0; miss, hit group, callable
        // {start, size, stride} at 16, 40, 64.
        uint  field  = (t == 0) ? 0 : 16 + (t - 1) * 24;
        // The size and stride are 64-bit. A shader table with a high dword set is not handled.
        uint2 start    = src.Load2(desc + field);
        uint2 size64   = src.Load2(desc + field + 8);
        uint2 stride64 = (t == 0) ? size64 : src.Load2(desc + field + 16);
        uint  size     = size64.x;
        uint  stride   = stride64.x;
        if ((start.x | start.y) == 0 || (size64.x | size64.y) == 0)
        {
            continue;
        }
        uint  record_bytes = (stride != 0) ? stride : size;
        bool  found;
        uint2 src_va = Translate(start, found);
        if (!found)
        {
            uint n;
            stats.InterlockedAdd(0, 1, n);
            if (n < e_stats_capacity)
            {
                stats.Store4(16 + n * 16, uint4(i, (t << 24) | (3u << 16) | field, start.x, start.y));
                stats.InterlockedAdd(4, 1, unused);
            }
            continue;
        }
        // 4194240 records is the most one dispatch of 64-thread groups can cover.
        if (size64.y != 0 || stride64.y != 0 || record_bytes < 32 || (record_bytes & 3) != 0 ||
            (start.x & 63) != 0 || size / record_bytes > 4194240)
        {
            // Not a shader table the records pass can step: the desc names the application's shader table, its
            // records untranslated, counted.
            stats.InterlockedAdd(244, 1, unused);
            dst.Store2(out_base + e_desc_offset + field, src_va);
            continue;
        }
        if ((size % record_bytes) != 0)
        {
            // D3D12 requires the size to be a multiple of the stride. The whole records are translated, as the CPU
            // translator does, counted.
            stats.InterlockedAdd(244, 1, unused);
        }
        uint alloc = (size + 63) & ~63u;
        uint at;
        pool.InterlockedAdd(0, alloc, at);
        stats.InterlockedMax(248, at + alloc, unused);
        if (at + alloc > e_pool_bytes)
        {
            // No room: the desc keeps the application's shader table (records untranslated), counted.
            stats.InterlockedAdd(240, 1, unused);
            dst.Store2(out_base + e_desc_offset + field, src_va);
            continue;
        }
        dst.Store2(out_base + e_desc_offset + field, Add(pool_va, uint2(at, 0)));

        uint arg = (i * 4 + t) * 64;
        record_args.Store4(arg, uint4(size / record_bytes, record_bytes, src_va.x & 15u, at));
        record_args.Store4(arg + 16, uint4(e_record_data_offset, t, e_stats_capacity, 0));
        record_args.Store2(arg + 32, uint2(src_va.x & ~15u, src_va.y));
        record_args.Store3(arg + 40, uint3((size / record_bytes + 63) / 64, 1, 1));
    }
}

// ---------------------------------------------------------------------------------------------------
// TLAS instance descriptor pointer arrays (D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS): one thread per
// 8-byte pointer. Every entry of the shadow pointer array (`dst`) names its shadow desc, and one
// argument record for the TLAS pass is written per pointer: the TLAS pass constants for a single
// desc, the root SRV (the application's desc at its replay address, floored to 16) and the dispatch
// size. A null pointer stays null and a pointer that maps to no resource stays as captured (what the
// CPU translator does); both get an empty dispatch, and the shadow desc they would have filled is
// zeroed here so the shadow is written whatever the pointers hold.
//
// TLAS pass argument record (48 bytes): 0..23 the TLAS pass constants, 24 SRV VA (8), 32 dispatch
// groups (12).
// Extra statistics: 160 pointers that map to no resource, 164 pointer samples, 176 + 16*j pointer
// sample j: { index, 0, address lo, hi }.

cbuffer PointerParams : register(b3)
{
    uint p_num_pointers;
    uint p_src_offset;             // byte offset of pointer 0 in `src` (the view starts at the 16-byte floor)
    uint p_stats_capacity;         // samples the TLAS pass can store
    uint p_pointer_stats_capacity; // pointer samples this pass can store
    uint p_shadow_va_lo;           // GPU VA of shadow desc 0
    uint p_shadow_va_hi;
};

RWByteAddressBuffer tlas_args    : register(u4);
RWByteAddressBuffer shadow_descs : register(u5);

[numthreads(64, 1, 1)]
void main_pointers(uint3 id : SV_DispatchThreadID)
{
    uint i = id.x;
    if (i >= p_num_pointers)
    {
        return;
    }
    uint2 pointer = src.Load2(p_src_offset + i * 8);
    uint  arg     = i * 48;
    uint  desc    = i * 64;
    uint  unused;

    bool  translated = false;
    uint2 mapped     = pointer;
    if ((pointer.x | pointer.y) != 0)
    {
        mapped = Translate(pointer, translated);
        if (!translated)
        {
            uint n;
            stats.InterlockedAdd(160, 1, n);
            if (n < p_pointer_stats_capacity)
            {
                stats.Store4(176 + n * 16, uint4(i, 0, pointer.x, pointer.y));
                stats.InterlockedAdd(164, 1, unused);
            }
        }
    }

    if (!translated)
    {
        dst.Store2(i * 8, pointer);
        for (uint w = 0; w < 48; w += 16)
        {
            tlas_args.Store4(arg + w, uint4(0, 0, 0, 0));
        }
        for (uint v = 0; v < 64; v += 16)
        {
            shadow_descs.Store4(desc + v, uint4(0, 0, 0, 0));
        }
        tlas_args.Store3(arg + 32, uint3(0, 1, 1));
        return;
    }
    dst.Store2(i * 8, Add(uint2(p_shadow_va_lo, p_shadow_va_hi), uint2(desc, 0)));
    tlas_args.Store4(arg, uint4(1, mapped.x & 15u, p_stats_capacity, desc));
    tlas_args.Store2(arg + 16, uint2(i, 0));
    tlas_args.Store2(arg + 24, uint2(mapped.x & ~15u, mapped.y));
    tlas_args.Store3(arg + 32, uint3(1, 1, 1));
}
