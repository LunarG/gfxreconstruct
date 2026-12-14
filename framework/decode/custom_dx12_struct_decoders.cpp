/*
** Copyright (c) 2021 LunarG, Inc.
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

#include "custom_dx12_struct_decoders.h"

#include "format/dx12_subobject_types.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

template <typename T>
size_t DecodeDescriptorStruct(const uint8_t* buffer, size_t buffer_size, T* wrapper, util::MonotonicAllocator& arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                   bytes_read = 0;
    typename T::struct_type* value      = wrapper->decoded_value;

    bytes_read +=
        ValueDecoder::DecodeHandleIdValue((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->heap_id));
    value->ptr = 0;

    bytes_read += ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->index));

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                       buffer,
                    size_t                               buffer_size,
                    Decoded_D3D12_CPU_DESCRIPTOR_HANDLE* wrapper,
                    util::MonotonicAllocator&            arena)
{
    return DecodeDescriptorStruct(buffer, buffer_size, wrapper, arena);
}

size_t DecodeStruct(const uint8_t*             buffer,
                    size_t                     buffer_size,
                    Decoded_D3D12_CLEAR_VALUE* wrapper,
                    util::MonotonicAllocator&  arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t             bytes_read = 0;
    D3D12_CLEAR_VALUE* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Format));

    wrapper->Color.SetExternalMemory(value->Color, 4);
    bytes_read += wrapper->Color.DecodeFloat((buffer + bytes_read), (buffer_size - bytes_read), arena);

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                  buffer,
                    size_t                          buffer_size,
                    Decoded_D3D12_RESOURCE_BARRIER* wrapper,
                    util::MonotonicAllocator&       arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                  bytes_read = 0;
    D3D12_RESOURCE_BARRIER* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Flags));

    switch (value->Type)
    {
        case D3D12_RESOURCE_BARRIER_TYPE_TRANSITION:
            wrapper->Transition                = arena.Allocate<Decoded_D3D12_RESOURCE_TRANSITION_BARRIER>();
            wrapper->Transition->decoded_value = &(value->Transition);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Transition, arena);
            break;
        case D3D12_RESOURCE_BARRIER_TYPE_ALIASING:
            wrapper->Aliasing                = arena.Allocate<Decoded_D3D12_RESOURCE_ALIASING_BARRIER>();
            wrapper->Aliasing->decoded_value = &(value->Aliasing);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Aliasing, arena);
            break;
        case D3D12_RESOURCE_BARRIER_TYPE_UAV:
            wrapper->UAV                = arena.Allocate<Decoded_D3D12_RESOURCE_UAV_BARRIER>();
            wrapper->UAV->decoded_value = &(value->UAV);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->UAV, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                       buffer,
                    size_t                               buffer_size,
                    Decoded_D3D12_TEXTURE_COPY_LOCATION* wrapper,
                    util::MonotonicAllocator&            arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                       bytes_read = 0;
    D3D12_TEXTURE_COPY_LOCATION* value      = wrapper->decoded_value;

    bytes_read +=
        ValueDecoder::DecodeHandleIdValue((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->pResource));
    value->pResource = nullptr;
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));

    switch (value->Type)
    {
        case D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX:
            bytes_read += ValueDecoder::DecodeUInt32Value(
                (buffer + bytes_read), (buffer_size - bytes_read), &(value->SubresourceIndex));
            break;
        case D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT:
            wrapper->PlacedFootprint                = arena.Allocate<Decoded_D3D12_PLACED_SUBRESOURCE_FOOTPRINT>();
            wrapper->PlacedFootprint->decoded_value = &(value->PlacedFootprint);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->PlacedFootprint, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                           buffer,
                    size_t                                   buffer_size,
                    Decoded_D3D12_SHADER_RESOURCE_VIEW_DESC* wrapper,
                    util::MonotonicAllocator&                arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                           bytes_read = 0;
    D3D12_SHADER_RESOURCE_VIEW_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Format));
    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ViewDimension));
    bytes_read += ValueDecoder::DecodeUInt32Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->Shader4ComponentMapping));

    switch (value->ViewDimension)
    {
        case D3D12_SRV_DIMENSION_BUFFER:
            wrapper->Buffer                = arena.Allocate<Decoded_D3D12_BUFFER_SRV>();
            wrapper->Buffer->decoded_value = &(value->Buffer);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Buffer, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURE1D:
            wrapper->Texture1D                = arena.Allocate<Decoded_D3D12_TEX1D_SRV>();
            wrapper->Texture1D->decoded_value = &(value->Texture1D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture1D, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURE1DARRAY:
            wrapper->Texture1DArray                = arena.Allocate<Decoded_D3D12_TEX1D_ARRAY_SRV>();
            wrapper->Texture1DArray->decoded_value = &(value->Texture1DArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture1DArray, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURE2D:
            wrapper->Texture2D                = arena.Allocate<Decoded_D3D12_TEX2D_SRV>();
            wrapper->Texture2D->decoded_value = &(value->Texture2D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2D, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURE2DARRAY:
            wrapper->Texture2DArray                = arena.Allocate<Decoded_D3D12_TEX2D_ARRAY_SRV>();
            wrapper->Texture2DArray->decoded_value = &(value->Texture2DArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DArray, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURE2DMS:
            wrapper->Texture2DMS                = arena.Allocate<Decoded_D3D12_TEX2DMS_SRV>();
            wrapper->Texture2DMS->decoded_value = &(value->Texture2DMS);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DMS, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURE2DMSARRAY:
            wrapper->Texture2DMSArray                = arena.Allocate<Decoded_D3D12_TEX2DMS_ARRAY_SRV>();
            wrapper->Texture2DMSArray->decoded_value = &(value->Texture2DMSArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DMSArray, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURE3D:
            wrapper->Texture3D                = arena.Allocate<Decoded_D3D12_TEX3D_SRV>();
            wrapper->Texture3D->decoded_value = &(value->Texture3D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture3D, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURECUBE:
            wrapper->TextureCube                = arena.Allocate<Decoded_D3D12_TEXCUBE_SRV>();
            wrapper->TextureCube->decoded_value = &(value->TextureCube);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->TextureCube, arena);
            break;
        case D3D12_SRV_DIMENSION_TEXTURECUBEARRAY:
            wrapper->TextureCubeArray                = arena.Allocate<Decoded_D3D12_TEXCUBE_ARRAY_SRV>();
            wrapper->TextureCubeArray->decoded_value = &(value->TextureCubeArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->TextureCubeArray, arena);
            break;
        case D3D12_SRV_DIMENSION_RAYTRACING_ACCELERATION_STRUCTURE:
            wrapper->RaytracingAccelerationStructure =
                arena.Allocate<Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_SRV>();
            wrapper->RaytracingAccelerationStructure->decoded_value = &(value->RaytracingAccelerationStructure);
            bytes_read += DecodeStruct(
                (buffer + bytes_read), (buffer_size - bytes_read), wrapper->RaytracingAccelerationStructure, arena);
            break;
        case D3D12_SRV_DIMENSION_BUFFER_BYTE_OFFSET:
            wrapper->BufferByteOffset                = arena.Allocate<Decoded_D3D12_BUFFER_SRV_BYTE_OFFSET>();
            wrapper->BufferByteOffset->decoded_value = &(value->BufferByteOffset);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->BufferByteOffset, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                            buffer,
                    size_t                                    buffer_size,
                    Decoded_D3D12_UNORDERED_ACCESS_VIEW_DESC* wrapper,
                    util::MonotonicAllocator&                 arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                            bytes_read = 0;
    D3D12_UNORDERED_ACCESS_VIEW_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Format));
    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ViewDimension));

    switch (value->ViewDimension)
    {
        case D3D12_UAV_DIMENSION_BUFFER:
            wrapper->Buffer                = arena.Allocate<Decoded_D3D12_BUFFER_UAV>();
            wrapper->Buffer->decoded_value = &(value->Buffer);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Buffer, arena);
            break;
        case D3D12_UAV_DIMENSION_TEXTURE1D:
            wrapper->Texture1D                = arena.Allocate<Decoded_D3D12_TEX1D_UAV>();
            wrapper->Texture1D->decoded_value = &(value->Texture1D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture1D, arena);
            break;
        case D3D12_UAV_DIMENSION_TEXTURE1DARRAY:
            wrapper->Texture1DArray                = arena.Allocate<Decoded_D3D12_TEX1D_ARRAY_UAV>();
            wrapper->Texture1DArray->decoded_value = &(value->Texture1DArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture1DArray, arena);
            break;
        case D3D12_UAV_DIMENSION_TEXTURE2D:
            wrapper->Texture2D                = arena.Allocate<Decoded_D3D12_TEX2D_UAV>();
            wrapper->Texture2D->decoded_value = &(value->Texture2D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2D, arena);
            break;
        case D3D12_UAV_DIMENSION_TEXTURE2DARRAY:
            wrapper->Texture2DArray                = arena.Allocate<Decoded_D3D12_TEX2D_ARRAY_UAV>();
            wrapper->Texture2DArray->decoded_value = &(value->Texture2DArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DArray, arena);
            break;
        case D3D12_UAV_DIMENSION_TEXTURE2DMS:
            wrapper->Texture2DMS                = arena.Allocate<Decoded_D3D12_TEX2DMS_UAV>();
            wrapper->Texture2DMS->decoded_value = &(value->Texture2DMS);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DMS, arena);
            break;
        case D3D12_UAV_DIMENSION_TEXTURE2DMSARRAY:
            wrapper->Texture2DMSArray                = arena.Allocate<Decoded_D3D12_TEX2DMS_ARRAY_UAV>();
            wrapper->Texture2DMSArray->decoded_value = &(value->Texture2DMSArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DMSArray, arena);
            break;
        case D3D12_UAV_DIMENSION_TEXTURE3D:
            wrapper->Texture3D                = arena.Allocate<Decoded_D3D12_TEX3D_UAV>();
            wrapper->Texture3D->decoded_value = &(value->Texture3D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture3D, arena);
            break;
        case D3D12_UAV_DIMENSION_BUFFER_BYTE_OFFSET:
            wrapper->BufferByteOffset                = arena.Allocate<Decoded_D3D12_BUFFER_UAV_BYTE_OFFSET>();
            wrapper->BufferByteOffset->decoded_value = &(value->BufferByteOffset);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->BufferByteOffset, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                         buffer,
                    size_t                                 buffer_size,
                    Decoded_D3D12_RENDER_TARGET_VIEW_DESC* wrapper,
                    util::MonotonicAllocator&              arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                         bytes_read = 0;
    D3D12_RENDER_TARGET_VIEW_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Format));
    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ViewDimension));

    switch (value->ViewDimension)
    {
        case D3D12_RTV_DIMENSION_BUFFER:
            wrapper->Buffer                = arena.Allocate<Decoded_D3D12_BUFFER_RTV>();
            wrapper->Buffer->decoded_value = &(value->Buffer);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Buffer, arena);
            break;
        case D3D12_RTV_DIMENSION_TEXTURE1D:
            wrapper->Texture1D                = arena.Allocate<Decoded_D3D12_TEX1D_RTV>();
            wrapper->Texture1D->decoded_value = &(value->Texture1D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture1D, arena);
            break;
        case D3D12_RTV_DIMENSION_TEXTURE1DARRAY:
            wrapper->Texture1DArray                = arena.Allocate<Decoded_D3D12_TEX1D_ARRAY_RTV>();
            wrapper->Texture1DArray->decoded_value = &(value->Texture1DArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture1DArray, arena);
            break;
        case D3D12_RTV_DIMENSION_TEXTURE2D:
            wrapper->Texture2D                = arena.Allocate<Decoded_D3D12_TEX2D_RTV>();
            wrapper->Texture2D->decoded_value = &(value->Texture2D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2D, arena);
            break;
        case D3D12_RTV_DIMENSION_TEXTURE2DARRAY:
            wrapper->Texture2DArray                = arena.Allocate<Decoded_D3D12_TEX2D_ARRAY_RTV>();
            wrapper->Texture2DArray->decoded_value = &(value->Texture2DArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DArray, arena);
            break;
        case D3D12_RTV_DIMENSION_TEXTURE2DMS:
            wrapper->Texture2DMS                = arena.Allocate<Decoded_D3D12_TEX2DMS_RTV>();
            wrapper->Texture2DMS->decoded_value = &(value->Texture2DMS);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DMS, arena);
            break;
        case D3D12_RTV_DIMENSION_TEXTURE2DMSARRAY:
            wrapper->Texture2DMSArray                = arena.Allocate<Decoded_D3D12_TEX2DMS_ARRAY_RTV>();
            wrapper->Texture2DMSArray->decoded_value = &(value->Texture2DMSArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DMSArray, arena);
            break;
        case D3D12_RTV_DIMENSION_TEXTURE3D:
            wrapper->Texture3D                = arena.Allocate<Decoded_D3D12_TEX3D_RTV>();
            wrapper->Texture3D->decoded_value = &(value->Texture3D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture3D, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                         buffer,
                    size_t                                 buffer_size,
                    Decoded_D3D12_DEPTH_STENCIL_VIEW_DESC* wrapper,
                    util::MonotonicAllocator&              arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                         bytes_read = 0;
    D3D12_DEPTH_STENCIL_VIEW_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Format));
    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ViewDimension));
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Flags));

    switch (value->ViewDimension)
    {
        case D3D12_DSV_DIMENSION_TEXTURE1D:
            wrapper->Texture1D                = arena.Allocate<Decoded_D3D12_TEX1D_DSV>();
            wrapper->Texture1D->decoded_value = &(value->Texture1D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture1D, arena);
            break;
        case D3D12_DSV_DIMENSION_TEXTURE1DARRAY:
            wrapper->Texture1DArray                = arena.Allocate<Decoded_D3D12_TEX1D_ARRAY_DSV>();
            wrapper->Texture1DArray->decoded_value = &(value->Texture1DArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture1DArray, arena);
            break;
        case D3D12_DSV_DIMENSION_TEXTURE2D:
            wrapper->Texture2D                = arena.Allocate<Decoded_D3D12_TEX2D_DSV>();
            wrapper->Texture2D->decoded_value = &(value->Texture2D);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2D, arena);
            break;
        case D3D12_DSV_DIMENSION_TEXTURE2DARRAY:
            wrapper->Texture2DArray                = arena.Allocate<Decoded_D3D12_TEX2D_ARRAY_DSV>();
            wrapper->Texture2DArray->decoded_value = &(value->Texture2DArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DArray, arena);
            break;
        case D3D12_DSV_DIMENSION_TEXTURE2DMS:
            wrapper->Texture2DMS                = arena.Allocate<Decoded_D3D12_TEX2DMS_DSV>();
            wrapper->Texture2DMS->decoded_value = &(value->Texture2DMS);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DMS, arena);
            break;
        case D3D12_DSV_DIMENSION_TEXTURE2DMSARRAY:
            wrapper->Texture2DMSArray                = arena.Allocate<Decoded_D3D12_TEX2DMS_ARRAY_DSV>();
            wrapper->Texture2DMSArray->decoded_value = &(value->Texture2DMSArray);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Texture2DMSArray, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                buffer,
                    size_t                        buffer_size,
                    Decoded_D3D12_ROOT_PARAMETER* wrapper,
                    util::MonotonicAllocator&     arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                bytes_read = 0;
    D3D12_ROOT_PARAMETER* value      = wrapper->decoded_value;

    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ParameterType));

    switch (value->ParameterType)
    {
        case D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE:
            wrapper->DescriptorTable                = arena.Allocate<Decoded_D3D12_ROOT_DESCRIPTOR_TABLE>();
            wrapper->DescriptorTable->decoded_value = &(value->DescriptorTable);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->DescriptorTable, arena);
            break;
        case D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS:
            wrapper->Constants                = arena.Allocate<Decoded_D3D12_ROOT_CONSTANTS>();
            wrapper->Constants->decoded_value = &(value->Constants);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Constants, arena);
            break;
        case D3D12_ROOT_PARAMETER_TYPE_CBV:
        case D3D12_ROOT_PARAMETER_TYPE_SRV:
        case D3D12_ROOT_PARAMETER_TYPE_UAV:
            wrapper->Descriptor                = arena.Allocate<Decoded_D3D12_ROOT_DESCRIPTOR>();
            wrapper->Descriptor->decoded_value = &(value->Descriptor);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Descriptor, arena);
            break;
    }

    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ShaderVisibility));

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                 buffer,
                    size_t                         buffer_size,
                    Decoded_D3D12_ROOT_PARAMETER1* wrapper,
                    util::MonotonicAllocator&      arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                 bytes_read = 0;
    D3D12_ROOT_PARAMETER1* value      = wrapper->decoded_value;

    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ParameterType));

    switch (value->ParameterType)
    {
        case D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE:
            wrapper->DescriptorTable                = arena.Allocate<Decoded_D3D12_ROOT_DESCRIPTOR_TABLE1>();
            wrapper->DescriptorTable->decoded_value = &(value->DescriptorTable);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->DescriptorTable, arena);
            break;
        case D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS:
            wrapper->Constants                = arena.Allocate<Decoded_D3D12_ROOT_CONSTANTS>();
            wrapper->Constants->decoded_value = &(value->Constants);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Constants, arena);
            break;
        case D3D12_ROOT_PARAMETER_TYPE_CBV:
        case D3D12_ROOT_PARAMETER_TYPE_SRV:
        case D3D12_ROOT_PARAMETER_TYPE_UAV:
            wrapper->Descriptor                = arena.Allocate<Decoded_D3D12_ROOT_DESCRIPTOR1>();
            wrapper->Descriptor->decoded_value = &(value->Descriptor);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Descriptor, arena);
            break;
    }

    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ShaderVisibility));

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                               buffer,
                    size_t                                       buffer_size,
                    Decoded_D3D12_VERSIONED_ROOT_SIGNATURE_DESC* wrapper,
                    util::MonotonicAllocator&                    arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                               bytes_read = 0;
    D3D12_VERSIONED_ROOT_SIGNATURE_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Version));

    switch (value->Version)
    {
        case D3D_ROOT_SIGNATURE_VERSION_1_0:
            wrapper->Desc_1_0                = arena.Allocate<Decoded_D3D12_ROOT_SIGNATURE_DESC>();
            wrapper->Desc_1_0->decoded_value = &(value->Desc_1_0);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Desc_1_0, arena);
            break;
        case D3D_ROOT_SIGNATURE_VERSION_1_1:
            wrapper->Desc_1_1                = arena.Allocate<Decoded_D3D12_ROOT_SIGNATURE_DESC1>();
            wrapper->Desc_1_1->decoded_value = &(value->Desc_1_1);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Desc_1_1, arena);
            break;
        case D3D_ROOT_SIGNATURE_VERSION_1_2:
            wrapper->Desc_1_2                = arena.Allocate<Decoded_D3D12_ROOT_SIGNATURE_DESC2>();
            wrapper->Desc_1_2->decoded_value = &(value->Desc_1_2);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Desc_1_2, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                        buffer,
                    size_t                                buffer_size,
                    Decoded_D3D12_INDIRECT_ARGUMENT_DESC* wrapper,
                    util::MonotonicAllocator&             arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                        bytes_read = 0;
    D3D12_INDIRECT_ARGUMENT_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));
    bytes_read += ValueDecoder::DecodeUInt32Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->Constant.RootParameterIndex));
    bytes_read += ValueDecoder::DecodeUInt32Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->Constant.DestOffsetIn32BitValues));
    bytes_read += ValueDecoder::DecodeUInt32Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->Constant.Num32BitValuesToSet));

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                          buffer,
                    size_t                                  buffer_size,
                    Decoded_D3D12_RAYTRACING_GEOMETRY_DESC* wrapper,
                    util::MonotonicAllocator&               arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                          bytes_read = 0;
    D3D12_RAYTRACING_GEOMETRY_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Flags));

    switch (value->Type)
    {
        case D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES:
            wrapper->Triangles                = arena.Allocate<Decoded_D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC>();
            wrapper->Triangles->decoded_value = &(value->Triangles);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Triangles, arena);
            break;
        case D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS:
            wrapper->AABBs                = arena.Allocate<Decoded_D3D12_RAYTRACING_GEOMETRY_AABBS_DESC>();
            wrapper->AABBs->decoded_value = &(value->AABBs);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->AABBs, arena);
            break;
        case D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES:
            wrapper->OmmTriangles = arena.Allocate<Decoded_D3D12_RAYTRACING_GEOMETRY_OMM_TRIANGLES_DESC>();
            wrapper->OmmTriangles->decoded_value = &(value->OmmTriangles);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->OmmTriangles, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                                                buffer,
                    size_t                                                        buffer_size,
                    Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS* wrapper,
                    util::MonotonicAllocator&                                     arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                                                bytes_read = 0;
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Flags));
    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->NumDescs));
    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->DescsLayout));

    switch (value->Type)
    {
        case D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL:
            bytes_read += ValueDecoder::DecodeUInt64Value(
                (buffer + bytes_read), (buffer_size - bytes_read), &(value->InstanceDescs));
            break;
        case D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL:
            switch (value->DescsLayout)
            {
                case D3D12_ELEMENTS_LAYOUT_ARRAY:
                    wrapper->pGeometryDescs =
                        arena.Allocate<StructPointerDecoder<Decoded_D3D12_RAYTRACING_GEOMETRY_DESC>>();
                    bytes_read +=
                        wrapper->pGeometryDescs->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
                    value->pGeometryDescs = wrapper->pGeometryDescs->GetPointer();
                    break;
                case D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS:
                    wrapper->ppGeometryDescs =
                        arena.Allocate<StructPointerDecoder<Decoded_D3D12_RAYTRACING_GEOMETRY_DESC*>>();
                    bytes_read +=
                        wrapper->ppGeometryDescs->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
                    value->ppGeometryDescs = wrapper->ppGeometryDescs->GetPointer();
                    break;
            }
            break;
        case D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_OPACITY_MICROMAP_ARRAY:
            wrapper->pOpacityMicromapArrayDesc =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_DESC>>();
            bytes_read +=
                wrapper->pOpacityMicromapArrayDesc->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
            value->pOpacityMicromapArrayDesc = wrapper->pOpacityMicromapArrayDesc->GetPointer();
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                                        buffer,
                    size_t                                                buffer_size,
                    Decoded_D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA* wrapper,
                    util::MonotonicAllocator&                             arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                                        bytes_read = 0;
    D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Version));

    switch (value->Version)
    {
        case D3D12_DRED_VERSION_1_0:
            wrapper->Dred_1_0                = arena.Allocate<Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA>();
            wrapper->Dred_1_0->decoded_value = &(value->Dred_1_0);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Dred_1_0, arena);
            break;
        case D3D12_DRED_VERSION_1_1:
            wrapper->Dred_1_1                = arena.Allocate<Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA1>();
            wrapper->Dred_1_1->decoded_value = &(value->Dred_1_1);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Dred_1_1, arena);
            break;
        case D3D12_DRED_VERSION_1_2:
            wrapper->Dred_1_2                = arena.Allocate<Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA2>();
            wrapper->Dred_1_2->decoded_value = &(value->Dred_1_2);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Dred_1_2, arena);
            break;
        case D3D12_DRED_VERSION_1_3:
            wrapper->Dred_1_3                = arena.Allocate<Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA3>();
            wrapper->Dred_1_3->decoded_value = &(value->Dred_1_3);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Dred_1_3, arena);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                              buffer,
                    size_t                                      buffer_size,
                    Decoded_D3D12_RENDER_PASS_BEGINNING_ACCESS* wrapper,
                    util::MonotonicAllocator&                   arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                              bytes_read = 0;
    D3D12_RENDER_PASS_BEGINNING_ACCESS* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));

    switch (value->Type)
    {
        case D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR:
            wrapper->Clear = arena.Allocate<Decoded_D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS>();
            wrapper->Clear->decoded_value = &(value->Clear);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Clear, arena);
            break;
        case D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE_LOCAL_RENDER:
        case D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE_LOCAL_SRV:
        case D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE_LOCAL_UAV:
            wrapper->PreserveLocal =
                arena.Allocate<Decoded_D3D12_RENDER_PASS_BEGINNING_ACCESS_PRESERVE_LOCAL_PARAMETERS>();
            wrapper->PreserveLocal->decoded_value = &(value->PreserveLocal);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->PreserveLocal, arena);
            break;
        case D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_DISCARD:
        case D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE:
        case D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_NO_ACCESS:
            // These cases have no additional values to decode.
            break;
        default:
            GFXRECON_LOG_ERROR_ONCE("Unrecognized D3D12_RENDER_PASS_BEGINNING_ACCESS union type %u", value->Type);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                           buffer,
                    size_t                                   buffer_size,
                    Decoded_D3D12_RENDER_PASS_ENDING_ACCESS* wrapper,
                    util::MonotonicAllocator&                arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                           bytes_read = 0;
    D3D12_RENDER_PASS_ENDING_ACCESS* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));

    switch (value->Type)
    {
        case D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_RESOLVE:
            wrapper->Resolve = arena.Allocate<Decoded_D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS>();
            wrapper->Resolve->decoded_value = &(value->Resolve);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->Resolve, arena);
            break;
        case D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE_LOCAL_RENDER:
        case D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE_LOCAL_SRV:
        case D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE_LOCAL_UAV:
            wrapper->PreserveLocal =
                arena.Allocate<Decoded_D3D12_RENDER_PASS_ENDING_ACCESS_PRESERVE_LOCAL_PARAMETERS>();
            wrapper->PreserveLocal->decoded_value = &(value->PreserveLocal);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->PreserveLocal, arena);
            break;
        case D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD:
        case D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE:
        case D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_NO_ACCESS:
            // These cases have no additional values to decode.
            break;
        default:
            GFXRECON_LOG_ERROR_ONCE("Unrecognized D3D12_RENDER_PASS_ENDING_ACCESS union type %u", value->Type);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                                                      buffer,
                    size_t                                                              buffer_size,
                    Decoded_D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER1* wrapper,
                    util::MonotonicAllocator&                                           arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                                                      bytes_read = 0;
    D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER1* value      = wrapper->decoded_value;

    wrapper->DriverMatchingIdentifier = arena.Allocate<Decoded_D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER>();
    wrapper->DriverMatchingIdentifier->decoded_value = &(value->DriverMatchingIdentifier);
    bytes_read +=
        DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->DriverMatchingIdentifier, arena);
    bytes_read += ValueDecoder::DecodeUInt64Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->SerializedSizeInBytesIncludingHeader));
    bytes_read += ValueDecoder::DecodeUInt64Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->DeserializedSizeInBytes));
    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->HeaderPostambleType));

    switch (value->HeaderPostambleType)
    {
        case D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER_POSTAMBLE_TYPE_BOTTOM_LEVEL_POINTERS:
            bytes_read +=
                ValueDecoder::DecodeUInt32Value((buffer + bytes_read),
                                                (buffer_size - bytes_read),
                                                &(value->NumBottomLevelAccelerationStructurePointersAfterHeader));
            break;
        case D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER_POSTAMBLE_TYPE_BLOCKS:
            bytes_read +=
                ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->NumBlocks));
            break;
        default:
            GFXRECON_LOG_ERROR_ONCE(
                "Unrecognized D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER1 union type %u",
                value->HeaderPostambleType);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                                                                     buffer,
                    size_t                                                                             buffer_size,
                    Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC* wrapper,
                    util::MonotonicAllocator&                                                          arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                                                                     bytes_read = 0;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeUInt64Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->SerializedSizeInBytes));
    bytes_read +=
        ValueDecoder::DecodeUInt64Value((buffer + bytes_read),
                                        (buffer_size - bytes_read),
                                        &(value->NumBottomLevelAccelerationStructureHeaderAndPointerListPairs));

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                                      buffer,
                    size_t                                              buffer_size,
                    Decoded_D3D12_FEATURE_DATA_SHADERCACHE_ABI_SUPPORT* wrapper,
                    util::MonotonicAllocator&                           arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                                      bytes_read = 0;
    D3D12_FEATURE_DATA_SHADERCACHE_ABI_SUPPORT* value      = wrapper->decoded_value;

    wrapper->szAdapterFamily.SetExternalMemory(value->szAdapterFamily, 128);
    bytes_read += wrapper->szAdapterFamily.Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    bytes_read += ValueDecoder::DecodeUInt64Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->MinimumABISupportVersion));
    bytes_read += ValueDecoder::DecodeUInt64Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->MaximumABISupportVersion));
    bytes_read +=
        ValueDecoder::DecodeUInt64Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->CompilerVersion.Version));
    bytes_read += ValueDecoder::DecodeUInt64Value(
        (buffer + bytes_read), (buffer_size - bytes_read), &(value->ApplicationProfileVersion.Version));

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                  buffer,
                    size_t                          buffer_size,
                    Decoded_D3D12_APPLICATION_DESC* wrapper,
                    util::MonotonicAllocator&       arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                  bytes_read = 0;
    D3D12_APPLICATION_DESC* value      = wrapper->decoded_value;

    bytes_read += wrapper->pExeFilename.Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->pExeFilename = wrapper->pExeFilename.GetPointer();
    bytes_read += wrapper->pName.Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->pName = wrapper->pName.GetPointer();
    bytes_read += ValueDecoder::DecodeUInt64Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->Version.Version));
    bytes_read += wrapper->pEngineName.Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->pEngineName = wrapper->pEngineName.GetPointer();
    bytes_read +=
        ValueDecoder::DecodeUInt64Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->EngineVersion.Version));

    return bytes_read;
}

size_t
DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_LARGE_INTEGER* wrapper, util::MonotonicAllocator& arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t         bytes_read = 0;
    LARGE_INTEGER* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeInt64Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->QuadPart));

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                                  buffer,
                    size_t                                          buffer_size,
                    Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_DESC* wrapper,
                    util::MonotonicAllocator&                       arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                                  bytes_read = 0;
    D3D12_RAYTRACING_OPACITY_MICROMAP_DESC* value      = wrapper->decoded_value;

    // subdivision_level and format are bit-field. It cannot take the address of a bit-field.
    UINT                                     subdivision_level;
    D3D12_RAYTRACING_OPACITY_MICROMAP_FORMAT format;
    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->ByteOffset));

    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(subdivision_level));
    value->SubdivisionLevel = subdivision_level;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(format));
    value->Format = format;

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                            buffer,
                    size_t                                    buffer_size,
                    Decoded_D3D12_PIPELINE_STATE_STREAM_DESC* wrapper,
                    util::MonotonicAllocator&                 arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                            bytes_read = 0;
    D3D12_PIPELINE_STATE_STREAM_DESC* value      = wrapper->decoded_value;

    bytes_read +=
        ValueDecoder::DecodeSizeTValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->SizeInBytes));

    size_t   offset = 0;
    uint8_t* start  = arena.Allocate<uint8_t>(value->SizeInBytes, false);

    value->pPipelineStateSubobjectStream = start;

    while (offset < value->SizeInBytes)
    {
        D3D12_PIPELINE_STATE_SUBOBJECT_TYPE type{};
        auto                                current = start + offset;

        bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &type);

        switch (type)
        {
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_ROOT_SIGNATURE:
            {
                auto subobject   = reinterpret_cast<format::Dx12SignatureSubobject*>(current);
                subobject->type  = type;
                subobject->value = nullptr;

                // Store the pointer to the root signature object in the wrapper to simplify the handle mapping process.
                wrapper->root_signature_ptr = &subobject->value;

                bytes_read += ValueDecoder::DecodeHandleIdValue(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->root_signature));

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_VS:
            {
                auto subobject                     = reinterpret_cast<format::Dx12ShaderBytecodeSubobject*>(current);
                subobject->type                    = type;
                wrapper->vs_bytecode.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->vs_bytecode), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_PS:
            {
                auto subobject                     = reinterpret_cast<format::Dx12ShaderBytecodeSubobject*>(current);
                subobject->type                    = type;
                wrapper->ps_bytecode.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->ps_bytecode), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DS:
            {
                auto subobject                     = reinterpret_cast<format::Dx12ShaderBytecodeSubobject*>(current);
                subobject->type                    = type;
                wrapper->ds_bytecode.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->ds_bytecode), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_HS:
            {
                auto subobject                     = reinterpret_cast<format::Dx12ShaderBytecodeSubobject*>(current);
                subobject->type                    = type;
                wrapper->hs_bytecode.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->hs_bytecode), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_GS:
            {
                auto subobject                     = reinterpret_cast<format::Dx12ShaderBytecodeSubobject*>(current);
                subobject->type                    = type;
                wrapper->gs_bytecode.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->gs_bytecode), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_CS:
            {
                auto subobject                     = reinterpret_cast<format::Dx12ShaderBytecodeSubobject*>(current);
                subobject->type                    = type;
                wrapper->cs_bytecode.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->cs_bytecode), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_AS:
            {
                auto subobject                     = reinterpret_cast<format::Dx12ShaderBytecodeSubobject*>(current);
                subobject->type                    = type;
                wrapper->as_bytecode.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->as_bytecode), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_MS:
            {
                auto subobject                     = reinterpret_cast<format::Dx12ShaderBytecodeSubobject*>(current);
                subobject->type                    = type;
                wrapper->ms_bytecode.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->ms_bytecode), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_STREAM_OUTPUT:
            {
                auto subobject                       = reinterpret_cast<format::Dx12StreamOutputSubobject*>(current);
                subobject->type                      = type;
                wrapper->stream_output.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->stream_output), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_BLEND:
            {
                auto subobject               = reinterpret_cast<format::Dx12BlendSubobject*>(current);
                subobject->type              = type;
                wrapper->blend.decoded_value = &subobject->value;

                bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->blend), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_SAMPLE_MASK:
            {
                auto subobject  = reinterpret_cast<format::Dx12UIntSubobject*>(current);
                subobject->type = type;

                bytes_read += ValueDecoder::DecodeUInt32Value(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(subobject->value));

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_RASTERIZER:
            {
                auto subobject                    = reinterpret_cast<format::Dx12RasterizerSubobject*>(current);
                subobject->type                   = type;
                wrapper->rasterizer.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->rasterizer), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL:
            {
                auto subobject                       = reinterpret_cast<format::Dx12DepthStencilSubobject*>(current);
                subobject->type                      = type;
                wrapper->depth_stencil.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->depth_stencil), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_INPUT_LAYOUT:
            {
                auto subobject                      = reinterpret_cast<format::Dx12InputLayoutSubobject*>(current);
                subobject->type                     = type;
                wrapper->input_layout.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->input_layout), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_IB_STRIP_CUT_VALUE:
            {
                auto subobject  = reinterpret_cast<format::Dx12StripCutSubobject*>(current);
                subobject->type = type;

                bytes_read += ValueDecoder::DecodeEnumValue(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(subobject->value));

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_PRIMITIVE_TOPOLOGY:
            {
                auto subobject  = reinterpret_cast<format::Dx12PrimitiveTopologySubobject*>(current);
                subobject->type = type;

                bytes_read += ValueDecoder::DecodeEnumValue(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(subobject->value));

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_RENDER_TARGET_FORMATS:
            {
                auto subobject  = reinterpret_cast<format::Dx12RenderTargetFormatsSubobject*>(current);
                subobject->type = type;
                wrapper->render_target_formats.decoded_value = &subobject->value;

                bytes_read += DecodeStruct(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->render_target_formats), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL_FORMAT:
            {
                auto subobject  = reinterpret_cast<format::Dx12FormatSubobject*>(current);
                subobject->type = type;

                bytes_read += ValueDecoder::DecodeEnumValue(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(subobject->value));

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_SAMPLE_DESC:
            {
                auto subobject                     = reinterpret_cast<format::Dx12SampleDescSubobject*>(current);
                subobject->type                    = type;
                wrapper->sample_desc.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->sample_desc), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_NODE_MASK:
            {
                auto subobject  = reinterpret_cast<format::Dx12UIntSubobject*>(current);
                subobject->type = type;

                bytes_read += ValueDecoder::DecodeUInt32Value(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(subobject->value));

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_CACHED_PSO:
            {
                auto subobject                    = reinterpret_cast<format::Dx12CachedPsoSubobject*>(current);
                subobject->type                   = type;
                wrapper->cached_pso.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->cached_pso), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_FLAGS:
            {
                auto subobject  = reinterpret_cast<format::Dx12TypeFlagsSubobject*>(current);
                subobject->type = type;

                bytes_read += ValueDecoder::DecodeEnumValue(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(subobject->value));

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL1:
            {
                auto subobject                        = reinterpret_cast<format::Dx12DepthStencil1Subobject*>(current);
                subobject->type                       = type;
                wrapper->depth_stencil1.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->depth_stencil1), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_VIEW_INSTANCING:
            {
                auto subobject  = reinterpret_cast<format::Dx12ViewInstancingSubobject*>(current);
                subobject->type = type;
                wrapper->view_instancing.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->view_instancing), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_RASTERIZER1:
            {
                auto subobject                     = reinterpret_cast<format::Dx12Rasterizer1Subobject*>(current);
                subobject->type                    = type;
                wrapper->rasterizer1.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->rasterizer1), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_RASTERIZER2:
            {
                auto subobject                     = reinterpret_cast<format::Dx12Rasterizer2Subobject*>(current);
                subobject->type                    = type;
                wrapper->rasterizer2.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->rasterizer2), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL2:
            {
                auto subobject                        = reinterpret_cast<format::Dx12DepthStencil2Subobject*>(current);
                subobject->type                       = type;
                wrapper->depth_stencil2.decoded_value = &subobject->value;

                bytes_read +=
                    DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->depth_stencil2), arena);

                offset += sizeof(*subobject);
                break;
            }
            case D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_SERIALIZED_ROOT_SIGNATURE:
            {
                auto subobject  = reinterpret_cast<format::Dx12SerializedRootSignatureSubobject*>(current);
                subobject->type = type;
                wrapper->serialized_root_signature.decoded_value = &subobject->value;

                bytes_read += DecodeStruct(
                    (buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->serialized_root_signature), arena);

                offset += sizeof(*subobject);
                break;
            }
            default:
                // Type is unrecognized.  Check for an invalid type value to determine if capture did not recogize the
                // type and log a warning.
                offset = value->SizeInBytes;

                if (type == format::kInvalidSubobjectType)
                {
                    GFXRECON_LOG_ERROR(
                        "A pipeline state subobject encoding indicates that the stream contained an unrecognized "
                        "subobject type during capture and the captured data is incomplete, which may cause replay to "
                        "fail.");
                }
                else
                {
                    GFXRECON_LOG_ERROR("Pipeline state subobject decoding encountered unrecognized subobject type "
                                       "D3D12_PIPELINE_STATE_SUBOBJECT_TYPE = %d, which may cause replay to fail.",
                                       type);
                }

                break;
        }
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                   buffer,
                    size_t                           buffer_size,
                    Decoded_D3D12_STATE_OBJECT_DESC* wrapper,
                    util::MonotonicAllocator&        arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                   bytes_read = 0;
    D3D12_STATE_OBJECT_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));
    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->NumSubobjects));

    // Decode the D3D12_STATE_SUBOBJECT array stride value, which is added by the capture encoder.
    bytes_read +=
        ValueDecoder::DecodeSizeTValue((buffer + bytes_read), (buffer_size - bytes_read), &(wrapper->subobject_stride));

    wrapper->pSubobjects = arena.Allocate<StructPointerDecoder<Decoded_D3D12_STATE_SUBOBJECT>>();
    bytes_read += wrapper->pSubobjects->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->pSubobjects = wrapper->pSubobjects->GetPointer();

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                 buffer,
                    size_t                         buffer_size,
                    Decoded_D3D12_STATE_SUBOBJECT* wrapper,
                    util::MonotonicAllocator&      arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                 bytes_read = 0;
    D3D12_STATE_SUBOBJECT* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));
    auto buffer2      = buffer + bytes_read;
    auto buffer_size2 = buffer_size - bytes_read;
    switch (value->Type)
    {
        case D3D12_STATE_SUBOBJECT_TYPE_STATE_OBJECT_CONFIG:
            wrapper->state_object_config = +arena.Allocate<StructPointerDecoder<Decoded_D3D12_STATE_OBJECT_CONFIG>>();
            bytes_read += wrapper->state_object_config->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->state_object_config->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_GLOBAL_ROOT_SIGNATURE:
            wrapper->global_root_signature =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_GLOBAL_ROOT_SIGNATURE>>();
            bytes_read += wrapper->global_root_signature->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->global_root_signature->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_LOCAL_ROOT_SIGNATURE:
            wrapper->local_root_signature = arena.Allocate<StructPointerDecoder<Decoded_D3D12_LOCAL_ROOT_SIGNATURE>>();
            bytes_read += wrapper->local_root_signature->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->local_root_signature->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_NODE_MASK:
            wrapper->node_mask = arena.Allocate<StructPointerDecoder<Decoded_D3D12_NODE_MASK>>();
            bytes_read += wrapper->node_mask->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->node_mask->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_DXIL_LIBRARY:
            wrapper->dxil_library_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_DXIL_LIBRARY_DESC>>();
            bytes_read += wrapper->dxil_library_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->dxil_library_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_EXISTING_COLLECTION:
            wrapper->existing_collection_desc =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_EXISTING_COLLECTION_DESC>>();
            bytes_read += wrapper->existing_collection_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->existing_collection_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_SUBOBJECT_TO_EXPORTS_ASSOCIATION:
            wrapper->subobject_to_exports_association =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION>>();
            bytes_read += wrapper->subobject_to_exports_association->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->subobject_to_exports_association->GetPointer();
            break;
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION:
            wrapper->dxil_subobject_to_exports_association =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION>>();
            bytes_read += wrapper->dxil_subobject_to_exports_association->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->dxil_subobject_to_exports_association->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_SHADER_CONFIG:
            wrapper->raytracing_shader_config =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_RAYTRACING_SHADER_CONFIG>>();
            bytes_read += wrapper->raytracing_shader_config->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->raytracing_shader_config->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_PIPELINE_CONFIG:
            wrapper->raytracing_pipeline_config =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_RAYTRACING_PIPELINE_CONFIG>>();
            bytes_read += wrapper->raytracing_pipeline_config->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->raytracing_pipeline_config->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_HIT_GROUP:
            wrapper->hit_group_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_HIT_GROUP_DESC>>();
            bytes_read += wrapper->hit_group_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->hit_group_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_PIPELINE_CONFIG1:
            wrapper->raytracing_pipeline_config1 =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_RAYTRACING_PIPELINE_CONFIG1>>();
            bytes_read += wrapper->raytracing_pipeline_config1->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->raytracing_pipeline_config1->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_WORK_GRAPH:
            wrapper->work_graph_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_WORK_GRAPH_DESC>>();
            bytes_read += wrapper->work_graph_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->work_graph_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_STREAM_OUTPUT:
            wrapper->stream_output_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_STREAM_OUTPUT_DESC>>();
            bytes_read += wrapper->stream_output_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->stream_output_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_BLEND:
            wrapper->blend_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_BLEND_DESC>>();
            bytes_read += wrapper->blend_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->blend_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_SAMPLE_MASK:
            bytes_read += ValueDecoder::DecodeUInt32Value((buffer + bytes_read),
                                                          (buffer_size - bytes_read),
                                                          reinterpret_cast<uint32_t*>(const_cast<void*>(value->pDesc)));
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_RASTERIZER:
            wrapper->rasterizer_desc2 = arena.Allocate<StructPointerDecoder<Decoded_D3D12_RASTERIZER_DESC2>>();
            bytes_read += wrapper->rasterizer_desc2->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->rasterizer_desc2->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL:
            wrapper->depth_stencil_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_DEPTH_STENCIL_DESC>>();
            bytes_read += wrapper->depth_stencil_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->depth_stencil_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_INPUT_LAYOUT:
            wrapper->input_layout_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_INPUT_LAYOUT_DESC>>();
            bytes_read += wrapper->input_layout_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->input_layout_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_IB_STRIP_CUT_VALUE:
            // enum D3D12_INDEX_BUFFER_STRIP_CUT_VALUE
            bytes_read += ValueDecoder::DecodeEnumValue(
                (buffer + bytes_read),
                (buffer_size - bytes_read),
                reinterpret_cast<D3D12_INDEX_BUFFER_STRIP_CUT_VALUE*>(const_cast<void*>(value->pDesc)));
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_PRIMITIVE_TOPOLOGY:
            // enum D3D12_PRIMITIVE_TOPOLOGY_TYPE
            bytes_read += ValueDecoder::DecodeEnumValue(
                (buffer + bytes_read),
                (buffer_size - bytes_read),
                reinterpret_cast<D3D12_PRIMITIVE_TOPOLOGY_TYPE*>(const_cast<void*>(value->pDesc)));
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_RENDER_TARGET_FORMATS:
            wrapper->rt_format_array = arena.Allocate<StructPointerDecoder<Decoded_D3D12_RT_FORMAT_ARRAY>>();
            bytes_read += wrapper->rt_format_array->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->rt_format_array->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL_FORMAT:
            // enum DXGI_FORMAT
            bytes_read +=
                ValueDecoder::DecodeEnumValue((buffer + bytes_read),
                                              (buffer_size - bytes_read),
                                              reinterpret_cast<DXGI_FORMAT*>(const_cast<void*>(value->pDesc)));
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_SAMPLE_DESC:
            wrapper->dxgi_sample_desc = arena.Allocate<StructPointerDecoder<Decoded_DXGI_SAMPLE_DESC>>();
            bytes_read += wrapper->dxgi_sample_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->dxgi_sample_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_FLAGS:
            // enum D3D12_PIPELINE_STATE_FLAGS
            bytes_read += ValueDecoder::DecodeFlagsValue(
                (buffer + bytes_read),
                (buffer_size - bytes_read),
                reinterpret_cast<D3D12_PIPELINE_STATE_FLAGS*>(const_cast<void*>(value->pDesc)));
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL1:
            wrapper->depth_stencil_desc1 = arena.Allocate<StructPointerDecoder<Decoded_D3D12_DEPTH_STENCIL_DESC1>>();
            bytes_read += wrapper->depth_stencil_desc1->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->depth_stencil_desc1->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_VIEW_INSTANCING:
            wrapper->view_instancing_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_VIEW_INSTANCING_DESC>>();
            bytes_read += wrapper->view_instancing_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->view_instancing_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_GENERIC_PROGRAM:
            wrapper->generic_program_desc = arena.Allocate<StructPointerDecoder<Decoded_D3D12_GENERIC_PROGRAM_DESC>>();
            bytes_read += wrapper->generic_program_desc->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->generic_program_desc->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL2:
            wrapper->depth_stencil_desc2 = arena.Allocate<StructPointerDecoder<Decoded_D3D12_DEPTH_STENCIL_DESC2>>();
            bytes_read += wrapper->depth_stencil_desc2->Decode(buffer2, buffer_size2, arena);
            value->pDesc = wrapper->depth_stencil_desc2->GetPointer();
            break;
        case D3D12_STATE_SUBOBJECT_TYPE_MAX_VALID:
            break;
        default:
            GFXRECON_LOG_WARNING("Pipeline state subobject decoding encountered unrecognized subobject type "
                                 "D3D12_STATE_SUBOBJECT_TYPE = %d, which may cause replay to fail.",
                                 value->Type);
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                                  buffer,
                    size_t                                          buffer_size,
                    Decoded_D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION* wrapper,
                    util::MonotonicAllocator&                       arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                                  bytes_read = 0;
    D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION* value      = wrapper->decoded_value;

    wrapper->pSubobjectToAssociate = arena.Allocate<StructPointerDecoder<Decoded_D3D12_STATE_SUBOBJECT>>();
    bytes_read += wrapper->pSubobjectToAssociate->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->pSubobjectToAssociate = wrapper->pSubobjectToAssociate->GetPointer();
    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->NumExports));
    bytes_read += wrapper->pExports.Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->pExports = const_cast<LPCWSTR*>(wrapper->pExports.GetPointer());

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                      buffer,
                    size_t                              buffer_size,
                    Decoded_D3D12_GENERIC_PROGRAM_DESC* wrapper,
                    util::MonotonicAllocator&           arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t                      bytes_read = 0;
    D3D12_GENERIC_PROGRAM_DESC* value      = wrapper->decoded_value;

    bytes_read += wrapper->ProgramName.Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->ProgramName = wrapper->ProgramName.GetPointer();
    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->NumExports));
    bytes_read += wrapper->pExports.Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->pExports = const_cast<LPCWSTR*>(wrapper->pExports.GetPointer());
    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->NumSubobjects));
    wrapper->ppSubobjects = arena.Allocate<StructPointerDecoder<Decoded_D3D12_STATE_SUBOBJECT*>>();
    bytes_read += wrapper->ppSubobjects->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    value->ppSubobjects = wrapper->ppSubobjects->GetPointer();

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*               buffer,
                    size_t                       buffer_size,
                    Decoded_D3D12_BARRIER_GROUP* wrapper,
                    util::MonotonicAllocator&    arena)
{
    assert((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    size_t               bytes_read = 0;
    D3D12_BARRIER_GROUP* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));
    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->NumBarriers));

    switch (value->Type)
    {
        case D3D12_BARRIER_TYPE_GLOBAL:
            wrapper->global_barriers = arena.Allocate<StructPointerDecoder<Decoded_D3D12_GLOBAL_BARRIER>>();
            bytes_read += wrapper->global_barriers->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
            value->pGlobalBarriers = wrapper->global_barriers->GetPointer();
            break;
        case D3D12_BARRIER_TYPE_TEXTURE:
            wrapper->texture_barriers = arena.Allocate<StructPointerDecoder<Decoded_D3D12_TEXTURE_BARRIER>>();
            bytes_read += wrapper->texture_barriers->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
            value->pTextureBarriers = wrapper->texture_barriers->GetPointer();
            break;
        case D3D12_BARRIER_TYPE_BUFFER:
            wrapper->buffer_barriers = arena.Allocate<StructPointerDecoder<Decoded_D3D12_BUFFER_BARRIER>>();
            bytes_read += wrapper->buffer_barriers->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
            value->pBufferBarriers = wrapper->buffer_barriers->GetPointer();
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*               buffer,
                    size_t                       buffer_size,
                    Decoded_D3D12_SAMPLER_DESC2* wrapper,
                    util::MonotonicAllocator&    arena)
{
    size_t               bytes_read = 0;
    D3D12_SAMPLER_DESC2* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Filter));
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->AddressU));
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->AddressV));
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->AddressW));
    bytes_read +=
        ValueDecoder::DecodeFloatValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->MipLODBias));
    bytes_read +=
        ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &(value->MaxAnisotropy));
    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->ComparisonFunc));

    wrapper->FloatBorderColor.SetExternalMemory(value->FloatBorderColor, 4);
    bytes_read += wrapper->FloatBorderColor.DecodeFloat((buffer + bytes_read), (buffer_size - bytes_read), arena);

    bytes_read += ValueDecoder::DecodeFloatValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->MinLOD));
    bytes_read += ValueDecoder::DecodeFloatValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->MaxLOD));
    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Flags));

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*             buffer,
                    size_t                     buffer_size,
                    Decoded_D3D12_SHADER_NODE* wrapper,
                    util::MonotonicAllocator&  arena)
{
    size_t             bytes_read = 0;
    WStringDecoder     Shader;
    D3D12_SHADER_NODE* value = wrapper->decoded_value;

    bytes_read += Shader.Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
    bytes_read +=
        ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->OverridesType));

    switch (value->OverridesType)
    {
        case D3D12_NODE_OVERRIDES_TYPE_BROADCASTING_LAUNCH:
            wrapper->broadcasting_launch_overrides =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_BROADCASTING_LAUNCH_OVERRIDES>>();
            bytes_read += wrapper->broadcasting_launch_overrides->Decode(
                (buffer + bytes_read), (buffer_size - bytes_read), arena);
            value->pBroadcastingLaunchOverrides = wrapper->broadcasting_launch_overrides->GetPointer();
            break;
        case D3D12_NODE_OVERRIDES_TYPE_COALESCING_LAUNCH:
            wrapper->coalescing_launch_overrides =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_COALESCING_LAUNCH_OVERRIDES>>();
            bytes_read +=
                wrapper->coalescing_launch_overrides->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
            value->pCoalescingLaunchOverrides = wrapper->coalescing_launch_overrides->GetPointer();
            break;
        case D3D12_NODE_OVERRIDES_TYPE_THREAD_LAUNCH:
            wrapper->thread_launch_overrides =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_THREAD_LAUNCH_OVERRIDES>>();
            bytes_read +=
                wrapper->thread_launch_overrides->Decode((buffer + bytes_read), (buffer_size - bytes_read), arena);
            value->pThreadLaunchOverrides = wrapper->thread_launch_overrides->GetPointer();
            break;
        case D3D12_NODE_OVERRIDES_TYPE_COMMON_COMPUTE:
            wrapper->common_compute_node_overrides =
                arena.Allocate<StructPointerDecoder<Decoded_D3D12_COMMON_COMPUTE_NODE_OVERRIDES>>();
            bytes_read += wrapper->common_compute_node_overrides->Decode(
                (buffer + bytes_read), (buffer_size - bytes_read), arena);
            value->pCommonComputeNodeOverrides = wrapper->common_compute_node_overrides->GetPointer();
            break;
        default:
            break;
    }

    return bytes_read;
}

size_t
DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_NODE* wrapper, util::MonotonicAllocator& arena)
{
    size_t      bytes_read = 0;
    D3D12_NODE* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->NodeType));

    switch (value->NodeType)
    {
        case D3D12_NODE_TYPE_SHADER:
            wrapper->shader                = arena.Allocate<Decoded_D3D12_SHADER_NODE>();
            wrapper->shader->decoded_value = &(value->Shader);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->shader, arena);
            break;
        default:
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                  buffer,
                    size_t                          buffer_size,
                    Decoded_D3D12_SET_PROGRAM_DESC* wrapper,
                    util::MonotonicAllocator&       arena)
{
    size_t                  bytes_read = 0;
    D3D12_SET_PROGRAM_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Type));

    switch (value->Type)
    {
        case D3D12_PROGRAM_TYPE_GENERIC_PIPELINE:
            wrapper->generic_pipeline                = arena.Allocate<Decoded_D3D12_SET_GENERIC_PIPELINE_DESC>();
            wrapper->generic_pipeline->decoded_value = &(value->GenericPipeline);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->generic_pipeline, arena);
            break;
        case D3D12_PROGRAM_TYPE_RAYTRACING_PIPELINE:
            wrapper->raytracing_pipeline                = arena.Allocate<Decoded_D3D12_SET_RAYTRACING_PIPELINE_DESC>();
            wrapper->raytracing_pipeline->decoded_value = &(value->RaytracingPipeline);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->raytracing_pipeline, arena);
            break;
        case D3D12_PROGRAM_TYPE_WORK_GRAPH:
            wrapper->work_graph                = arena.Allocate<Decoded_D3D12_SET_WORK_GRAPH_DESC>();
            wrapper->work_graph->decoded_value = &(value->WorkGraph);
            bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->work_graph, arena);
            break;
        default:
            break;
    }

    return bytes_read;
}

size_t DecodeStruct(const uint8_t*                     buffer,
                    size_t                             buffer_size,
                    Decoded_D3D12_DISPATCH_GRAPH_DESC* wrapper,
                    util::MonotonicAllocator&          arena)
{
    size_t                     bytes_read = 0;
    D3D12_DISPATCH_GRAPH_DESC* value      = wrapper->decoded_value;

    bytes_read += ValueDecoder::DecodeEnumValue((buffer + bytes_read), (buffer_size - bytes_read), &(value->Mode));

    switch (value->Mode)
    {
        case D3D12_DISPATCH_MODE_NODE_CPU_INPUT:
            wrapper->node_cpu_input                = arena.Allocate<Decoded_D3D12_NODE_CPU_INPUT>();
            wrapper->node_cpu_input->decoded_value = &(value->NodeCPUInput);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->node_cpu_input, arena);
            break;
        case D3D12_DISPATCH_MODE_NODE_GPU_INPUT:
            bytes_read += ValueDecoder::DecodeUInt64Value(
                (buffer + bytes_read), (buffer_size - bytes_read), &(value->NodeGPUInput));
            break;
        case D3D12_DISPATCH_MODE_MULTI_NODE_CPU_INPUT:
            wrapper->multi_node_cpu_input                = arena.Allocate<Decoded_D3D12_MULTI_NODE_CPU_INPUT>();
            wrapper->multi_node_cpu_input->decoded_value = &(value->MultiNodeCPUInput);
            bytes_read +=
                DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), wrapper->multi_node_cpu_input, arena);
            break;
        case D3D12_DISPATCH_MODE_MULTI_NODE_GPU_INPUT:
            bytes_read += ValueDecoder::DecodeUInt64Value(
                (buffer + bytes_read), (buffer_size - bytes_read), &(value->MultiNodeGPUInput));
            break;
        default:
            break;
    }

    return bytes_read;
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
