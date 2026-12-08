/*
** Copyright (c) 2021-2023 LunarG, Inc.
**
** Permission is hereby granted, free of charge, to any person obtaining a copy
** of this software and associated documentation files (the "Software"), to
** deal in the Software without restriction, including without limitation the
** rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
** sell copies of the Software, and to permit persons to whom the Software is
** furnished to do so, subject to the following conditions:
**
** The above copyright notice and this permission notice shall be included in
** all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
** IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
** FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
** AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
** LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
** FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
** IN THE SOFTWARE.
*/

/*
** This file is generated from dx12_struct_decoders_forward_generator.py.
**
*/

#ifndef  GFXRECON_GENERATED_DX12_STRUCT_DECODERS_FORWARD_H
#define  GFXRECON_GENERATED_DX12_STRUCT_DECODERS_FORWARD_H

#if defined(D3D12_SUPPORT)

#include "util/defines.h"
#include "util/monotonic_allocator.h"

#include <cstdint>

#if !defined(_WIN32)
#include <cstddef>
#endif

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

struct Decoded_D3D12_COMMAND_QUEUE_DESC;
struct Decoded_D3D12_INPUT_ELEMENT_DESC;
struct Decoded_D3D12_SO_DECLARATION_ENTRY;
struct Decoded_D3D12_VIEWPORT;
struct Decoded_D3D12_BOX;
struct Decoded_LUID;
struct Decoded_D3D12_DEPTH_STENCILOP_DESC;
struct Decoded_D3D12_DEPTH_STENCIL_DESC;
struct Decoded_D3D12_DEPTH_STENCIL_DESC1;
struct Decoded_D3D12_DEPTH_STENCILOP_DESC1;
struct Decoded_D3D12_DEPTH_STENCIL_DESC2;
struct Decoded_D3D12_RENDER_TARGET_BLEND_DESC;
struct Decoded_D3D12_BLEND_DESC;
struct Decoded_D3D12_RASTERIZER_DESC;
struct Decoded_D3D12_RASTERIZER_DESC1;
struct Decoded_D3D12_RASTERIZER_DESC2;
struct Decoded_D3D12_SHADER_BYTECODE;
struct Decoded_D3D12_STREAM_OUTPUT_DESC;
struct Decoded_D3D12_INPUT_LAYOUT_DESC;
struct Decoded_D3D12_CACHED_PIPELINE_STATE;
struct Decoded_D3D12_GRAPHICS_PIPELINE_STATE_DESC;
struct Decoded_D3D12_COMPUTE_PIPELINE_STATE_DESC;
struct Decoded_D3D12_SERIALIZED_ROOT_SIGNATURE_DESC;
struct Decoded_D3D12_GLOBAL_SERIALIZED_ROOT_SIGNATURE;
struct Decoded_D3D12_LOCAL_SERIALIZED_ROOT_SIGNATURE;
struct Decoded_D3D12_RT_FORMAT_ARRAY;
struct Decoded_D3D12_PIPELINE_STATE_STREAM_DESC;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS1;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS2;
struct Decoded_D3D12_FEATURE_DATA_ROOT_SIGNATURE;
struct Decoded_D3D12_FEATURE_DATA_ARCHITECTURE;
struct Decoded_D3D12_FEATURE_DATA_ARCHITECTURE1;
struct Decoded_D3D12_FEATURE_DATA_FEATURE_LEVELS;
struct Decoded_D3D12_FEATURE_DATA_SHADER_MODEL;
struct Decoded_D3D12_FEATURE_DATA_FORMAT_SUPPORT;
struct Decoded_D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS;
struct Decoded_D3D12_FEATURE_DATA_FORMAT_INFO;
struct Decoded_D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT;
struct Decoded_D3D12_FEATURE_DATA_SHADER_CACHE;
struct Decoded_D3D12_FEATURE_DATA_COMMAND_QUEUE_PRIORITY;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS3;
struct Decoded_D3D12_FEATURE_DATA_EXISTING_HEAPS;
struct Decoded_D3D12_FEATURE_DATA_DISPLAYABLE;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS4;
struct Decoded_D3D12_FEATURE_DATA_SERIALIZATION;
struct Decoded_D3D12_FEATURE_DATA_CROSS_NODE;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS5;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS6;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS7;
struct Decoded_D3D12_FEATURE_DATA_QUERY_META_COMMAND;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS8;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS9;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS10;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS11;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS12;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS13;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS14;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS15;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS16;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS17;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS18;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS19;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS20;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS21;
struct Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS22;
struct Decoded_D3D12_FEATURE_DATA_TIGHT_ALIGNMENT;
struct Decoded_D3D12_FEATURE_DATA_PREDICATION;
struct Decoded_D3D12_FEATURE_DATA_HARDWARE_COPY;
struct Decoded_D3D12_FEATURE_DATA_APPLICATION_SPECIFIC_DRIVER_STATE;
struct Decoded_D3D12_FEATURE_DATA_BYTECODE_BYPASS_HASH_SUPPORTED;
struct Decoded_D3D12_RESOURCE_ALLOCATION_INFO;
struct Decoded_D3D12_RESOURCE_ALLOCATION_INFO1;
struct Decoded_D3D12_HEAP_PROPERTIES;
struct Decoded_D3D12_HEAP_DESC;
struct Decoded_D3D12_FEATURE_DATA_PLACED_RESOURCE_SUPPORT_INFO;
struct Decoded_D3D12_MIP_REGION;
struct Decoded_D3D12_RESOURCE_DESC;
struct Decoded_D3D12_RESOURCE_DESC1;
struct Decoded_D3D12_DEPTH_STENCIL_VALUE;
struct Decoded_D3D12_CLEAR_VALUE;
struct Decoded_D3D12_RANGE;
struct Decoded_D3D12_RANGE_UINT64;
struct Decoded_D3D12_SUBRESOURCE_RANGE_UINT64;
struct Decoded_D3D12_SUBRESOURCE_INFO;
struct Decoded_D3D12_TILED_RESOURCE_COORDINATE;
struct Decoded_D3D12_TILE_REGION_SIZE;
struct Decoded_D3D12_SUBRESOURCE_TILING;
struct Decoded_D3D12_TILE_SHAPE;
struct Decoded_D3D12_PACKED_MIP_INFO;
struct Decoded_D3D12_RESOURCE_TRANSITION_BARRIER;
struct Decoded_D3D12_RESOURCE_ALIASING_BARRIER;
struct Decoded_D3D12_RESOURCE_UAV_BARRIER;
struct Decoded_D3D12_RESOURCE_BARRIER;
struct Decoded_D3D12_SUBRESOURCE_FOOTPRINT;
struct Decoded_D3D12_PLACED_SUBRESOURCE_FOOTPRINT;
struct Decoded_D3D12_TEXTURE_COPY_LOCATION;
struct Decoded_D3D12_SAMPLE_POSITION;
struct Decoded_D3D12_VIEW_INSTANCE_LOCATION;
struct Decoded_D3D12_VIEW_INSTANCING_DESC;
struct Decoded_D3D12_BUFFER_SRV;
struct Decoded_D3D12_TEX1D_SRV;
struct Decoded_D3D12_TEX1D_ARRAY_SRV;
struct Decoded_D3D12_TEX2D_SRV;
struct Decoded_D3D12_TEX2D_ARRAY_SRV;
struct Decoded_D3D12_TEX3D_SRV;
struct Decoded_D3D12_TEXCUBE_SRV;
struct Decoded_D3D12_TEXCUBE_ARRAY_SRV;
struct Decoded_D3D12_TEX2DMS_SRV;
struct Decoded_D3D12_TEX2DMS_ARRAY_SRV;
struct Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_SRV;
struct Decoded_D3D12_BUFFER_SRV_BYTE_OFFSET;
struct Decoded_D3D12_SHADER_RESOURCE_VIEW_DESC;
struct Decoded_D3D12_CONSTANT_BUFFER_VIEW_DESC;
struct Decoded_D3D12_SAMPLER_DESC;
struct Decoded_D3D12_SAMPLER_DESC2;
struct Decoded_D3D12_BUFFER_UAV;
struct Decoded_D3D12_TEX1D_UAV;
struct Decoded_D3D12_TEX1D_ARRAY_UAV;
struct Decoded_D3D12_TEX2D_UAV;
struct Decoded_D3D12_TEX2D_ARRAY_UAV;
struct Decoded_D3D12_TEX2DMS_UAV;
struct Decoded_D3D12_TEX2DMS_ARRAY_UAV;
struct Decoded_D3D12_TEX3D_UAV;
struct Decoded_D3D12_BUFFER_UAV_BYTE_OFFSET;
struct Decoded_D3D12_UNORDERED_ACCESS_VIEW_DESC;
struct Decoded_D3D12_BUFFER_RTV;
struct Decoded_D3D12_TEX1D_RTV;
struct Decoded_D3D12_TEX1D_ARRAY_RTV;
struct Decoded_D3D12_TEX2D_RTV;
struct Decoded_D3D12_TEX2DMS_RTV;
struct Decoded_D3D12_TEX2D_ARRAY_RTV;
struct Decoded_D3D12_TEX2DMS_ARRAY_RTV;
struct Decoded_D3D12_TEX3D_RTV;
struct Decoded_D3D12_RENDER_TARGET_VIEW_DESC;
struct Decoded_D3D12_TEX1D_DSV;
struct Decoded_D3D12_TEX1D_ARRAY_DSV;
struct Decoded_D3D12_TEX2D_DSV;
struct Decoded_D3D12_TEX2D_ARRAY_DSV;
struct Decoded_D3D12_TEX2DMS_DSV;
struct Decoded_D3D12_TEX2DMS_ARRAY_DSV;
struct Decoded_D3D12_DEPTH_STENCIL_VIEW_DESC;
struct Decoded_D3D12_DESCRIPTOR_HEAP_DESC;
struct Decoded_D3D12_DESCRIPTOR_RANGE;
struct Decoded_D3D12_ROOT_DESCRIPTOR_TABLE;
struct Decoded_D3D12_ROOT_CONSTANTS;
struct Decoded_D3D12_ROOT_DESCRIPTOR;
struct Decoded_D3D12_ROOT_PARAMETER;
struct Decoded_D3D12_STATIC_SAMPLER_DESC;
struct Decoded_D3D12_STATIC_SAMPLER_DESC1;
struct Decoded_D3D12_ROOT_SIGNATURE_DESC;
struct Decoded_D3D12_DESCRIPTOR_RANGE1;
struct Decoded_D3D12_ROOT_DESCRIPTOR_TABLE1;
struct Decoded_D3D12_ROOT_DESCRIPTOR1;
struct Decoded_D3D12_ROOT_PARAMETER1;
struct Decoded_D3D12_ROOT_SIGNATURE_DESC1;
struct Decoded_D3D12_ROOT_SIGNATURE_DESC2;
struct Decoded_D3D12_VERSIONED_ROOT_SIGNATURE_DESC;
struct Decoded_D3D12_CPU_DESCRIPTOR_HANDLE;
struct Decoded_D3D12_GPU_DESCRIPTOR_HANDLE;
struct Decoded_D3D12_DISCARD_REGION;
struct Decoded_D3D12_QUERY_HEAP_DESC;
struct Decoded_D3D12_QUERY_DATA_PIPELINE_STATISTICS;
struct Decoded_D3D12_QUERY_DATA_PIPELINE_STATISTICS1;
struct Decoded_D3D12_QUERY_DATA_SO_STATISTICS;
struct Decoded_D3D12_STREAM_OUTPUT_BUFFER_VIEW;
struct Decoded_D3D12_DRAW_ARGUMENTS;
struct Decoded_D3D12_DRAW_INDEXED_ARGUMENTS;
struct Decoded_D3D12_DISPATCH_ARGUMENTS;
struct Decoded_D3D12_VERTEX_BUFFER_VIEW;
struct Decoded_D3D12_INDEX_BUFFER_VIEW;
struct Decoded_D3D12_INDIRECT_ARGUMENT_DESC;
struct Decoded_D3D12_COMMAND_SIGNATURE_DESC;
struct Decoded_D3D12_WRITEBUFFERIMMEDIATE_PARAMETER;
struct Decoded_D3D12_FEATURE_DATA_HARDWARE_SCHEDULING_QUEUE_GROUPINGS;
struct Decoded_D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_SUPPORT;
struct Decoded_D3D12_PROTECTED_RESOURCE_SESSION_DESC;
struct Decoded_D3D12_META_COMMAND_PARAMETER_DESC;
struct Decoded_D3D12_META_COMMAND_DESC;
struct Decoded_D3D12_PROGRAM_IDENTIFIER;
struct Decoded_D3D12_NODE_ID;
struct Decoded_D3D12_WORK_GRAPH_MEMORY_REQUIREMENTS;
struct Decoded_D3D12_STATE_SUBOBJECT;
struct Decoded_D3D12_STATE_OBJECT_CONFIG;
struct Decoded_D3D12_GLOBAL_ROOT_SIGNATURE;
struct Decoded_D3D12_LOCAL_ROOT_SIGNATURE;
struct Decoded_D3D12_NODE_MASK;
struct Decoded_D3D12_SAMPLE_MASK;
struct Decoded_D3D12_IB_STRIP_CUT_VALUE;
struct Decoded_D3D12_PRIMITIVE_TOPOLOGY_DESC;
struct Decoded_D3D12_DEPTH_STENCIL_FORMAT;
struct Decoded_D3D12_EXPORT_DESC;
struct Decoded_D3D12_DXIL_LIBRARY_DESC;
struct Decoded_D3D12_EXISTING_COLLECTION_DESC;
struct Decoded_D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION;
struct Decoded_D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION;
struct Decoded_D3D12_HIT_GROUP_DESC;
struct Decoded_D3D12_RAYTRACING_SHADER_CONFIG;
struct Decoded_D3D12_RAYTRACING_PIPELINE_CONFIG;
struct Decoded_D3D12_RAYTRACING_PIPELINE_CONFIG1;
struct Decoded_D3D12_NODE_OUTPUT_OVERRIDES;
struct Decoded_D3D12_BROADCASTING_LAUNCH_OVERRIDES;
struct Decoded_D3D12_COALESCING_LAUNCH_OVERRIDES;
struct Decoded_D3D12_THREAD_LAUNCH_OVERRIDES;
struct Decoded_D3D12_COMMON_COMPUTE_NODE_OVERRIDES;
struct Decoded_D3D12_SHADER_NODE;
struct Decoded_D3D12_NODE;
struct Decoded_D3D12_WORK_GRAPH_DESC;
struct Decoded_D3D12_GENERIC_PROGRAM_DESC;
struct Decoded_D3D12_STATE_OBJECT_DESC;
struct Decoded_D3D12_GPU_VIRTUAL_ADDRESS_AND_STRIDE;
struct Decoded_D3D12_GPU_VIRTUAL_ADDRESS_RANGE;
struct Decoded_D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE;
struct Decoded_D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC;
struct Decoded_D3D12_RAYTRACING_AABB;
struct Decoded_D3D12_RAYTRACING_GEOMETRY_AABBS_DESC;
struct Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_DESC;
struct Decoded_D3D12_RAYTRACING_GEOMETRY_OMM_LINKAGE_DESC;
struct Decoded_D3D12_RAYTRACING_GEOMETRY_OMM_TRIANGLES_DESC;
struct Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC;
struct Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_COMPACTED_SIZE_DESC;
struct Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_TOOLS_VISUALIZATION_DESC;
struct Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_TOOLS_VISUALIZATION_HEADER;
struct Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC;
struct Decoded_D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER;
struct Decoded_D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER;
struct Decoded_D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER1;
struct Decoded_D3D12_RAYTRACING_SERIALIZED_BLOCK;
struct Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_CURRENT_SIZE_DESC;
struct Decoded_D3D12_RAYTRACING_INSTANCE_DESC;
struct Decoded_D3D12_RAYTRACING_GEOMETRY_DESC;
struct Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_HISTOGRAM_ENTRY;
struct Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_DESC;
struct Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS;
struct Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC;
struct Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO;
struct Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_DESC;
struct Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_CURRENT_SIZE_DESC;
struct Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_TOOLS_VISUALIZATION_DESC;
struct Decoded_D3D12_AUTO_BREADCRUMB_NODE;
struct Decoded_D3D12_DRED_BREADCRUMB_CONTEXT;
struct Decoded_D3D12_AUTO_BREADCRUMB_NODE1;
struct Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA;
struct Decoded_D3D12_DRED_ALLOCATION_NODE;
struct Decoded_D3D12_DRED_ALLOCATION_NODE1;
struct Decoded_D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT;
struct Decoded_D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT1;
struct Decoded_D3D12_DRED_PAGE_FAULT_OUTPUT;
struct Decoded_D3D12_DRED_PAGE_FAULT_OUTPUT1;
struct Decoded_D3D12_DRED_PAGE_FAULT_OUTPUT2;
struct Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA1;
struct Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA2;
struct Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA3;
struct Decoded_D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA;
struct Decoded_D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT;
struct Decoded_D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES;
struct Decoded_D3D12_PROTECTED_RESOURCE_SESSION_DESC1;
struct Decoded_D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS;
struct Decoded_D3D12_RENDER_PASS_BEGINNING_ACCESS_PRESERVE_LOCAL_PARAMETERS;
struct Decoded_D3D12_RENDER_PASS_BEGINNING_ACCESS;
struct Decoded_D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS;
struct Decoded_D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS;
struct Decoded_D3D12_RENDER_PASS_ENDING_ACCESS_PRESERVE_LOCAL_PARAMETERS;
struct Decoded_D3D12_RENDER_PASS_ENDING_ACCESS;
struct Decoded_D3D12_RENDER_PASS_RENDER_TARGET_DESC;
struct Decoded_D3D12_RENDER_PASS_DEPTH_STENCIL_DESC;
struct Decoded_D3D12_DISPATCH_RAYS_DESC;
struct Decoded_D3D12_SET_WORK_GRAPH_DESC;
struct Decoded_D3D12_SET_RAYTRACING_PIPELINE_DESC;
struct Decoded_D3D12_SET_GENERIC_PIPELINE_DESC;
struct Decoded_D3D12_SET_PROGRAM_DESC;
struct Decoded_D3D12_NODE_CPU_INPUT;
struct Decoded_D3D12_NODE_GPU_INPUT;
struct Decoded_D3D12_MULTI_NODE_CPU_INPUT;
struct Decoded_D3D12_MULTI_NODE_GPU_INPUT;
struct Decoded_D3D12_DISPATCH_GRAPH_DESC;
struct Decoded_D3D12_SHADER_CACHE_SESSION_DESC;
struct Decoded_D3D12_FEATURE_DATA_BARRIER_LAYOUT;
struct Decoded_D3D12_BARRIER_SUBRESOURCE_RANGE;
struct Decoded_D3D12_GLOBAL_BARRIER;
struct Decoded_D3D12_TEXTURE_BARRIER;
struct Decoded_D3D12_BUFFER_BARRIER;
struct Decoded_D3D12_BARRIER_GROUP;
struct Decoded_D3D12_TRIM_NOTIFICATION;
struct Decoded_D3D12_REGISTER_TRIM_NOTIFICATION;
struct Decoded_D3D12_FEATURE_DATA_SHADERCACHE_ABI_SUPPORT;
struct Decoded_D3D12_APPLICATION_DESC;
struct Decoded_D3D12_EXISTING_COLLECTION_BY_KEY_DESC;
struct Decoded_D3D12_SUBRESOURCE_DATA;
struct Decoded_D3D12_MEMCPY_DEST;
struct Decoded_D3D12_DEVICE_CONFIGURATION_DESC;
struct Decoded_D3D12_DISPATCH_MESH_ARGUMENTS;
struct Decoded_D3D12_CREATE_STATE_OBJECT_STATISTICS;
struct Decoded_D3D12_STATE_OBJECT_STATISTICS;
struct Decoded_D3D_SHADER_MACRO;
struct Decoded_D3D12_DEBUG_DEVICE_GPU_BASED_VALIDATION_SETTINGS;
struct Decoded_D3D12_DEBUG_DEVICE_GPU_SLOWDOWN_PERFORMANCE_FACTOR;
struct Decoded_D3D12_DEBUG_COMMAND_LIST_GPU_BASED_VALIDATION_SETTINGS;
struct Decoded_D3D12_MESSAGE;
struct Decoded_D3D12_INFO_QUEUE_FILTER_DESC;
struct Decoded_D3D12_INFO_QUEUE_FILTER;
struct Decoded_DXGI_FRAME_STATISTICS;
struct Decoded_DXGI_MAPPED_RECT;
struct Decoded_DXGI_ADAPTER_DESC;
struct Decoded_DXGI_OUTPUT_DESC;
struct Decoded_DXGI_SHARED_RESOURCE;
struct Decoded_DXGI_SURFACE_DESC;
struct Decoded_DXGI_SWAP_CHAIN_DESC;
struct Decoded_DXGI_ADAPTER_DESC1;
struct Decoded_DXGI_DISPLAY_COLOR_SPACE;
struct Decoded_DXGI_OUTDUPL_MOVE_RECT;
struct Decoded_DXGI_OUTDUPL_DESC;
struct Decoded_DXGI_OUTDUPL_POINTER_POSITION;
struct Decoded_DXGI_OUTDUPL_POINTER_SHAPE_INFO;
struct Decoded_DXGI_OUTDUPL_FRAME_INFO;
struct Decoded_DXGI_MODE_DESC1;
struct Decoded_DXGI_SWAP_CHAIN_DESC1;
struct Decoded_DXGI_SWAP_CHAIN_FULLSCREEN_DESC;
struct Decoded_DXGI_PRESENT_PARAMETERS;
struct Decoded_DXGI_ADAPTER_DESC2;
struct Decoded_DXGI_MATRIX_3X2_F;
struct Decoded_DXGI_DECODE_SWAP_CHAIN_DESC;
struct Decoded_DXGI_FRAME_STATISTICS_MEDIA;
struct Decoded_DXGI_QUERY_VIDEO_MEMORY_INFO;
struct Decoded_DXGI_HDR_METADATA_HDR10;
struct Decoded_DXGI_HDR_METADATA_HDR10PLUS;
struct Decoded_DXGI_ADAPTER_DESC3;
struct Decoded_DXGI_OUTPUT_DESC1;
struct Decoded_DXGI_RATIONAL;
struct Decoded_DXGI_SAMPLE_DESC;
struct Decoded_DXGI_RGB;
struct Decoded_D3DCOLORVALUE;
struct Decoded_DXGI_GAMMA_CONTROL;
struct Decoded_DXGI_GAMMA_CONTROL_CAPABILITIES;
struct Decoded_DXGI_MODE_DESC;
struct Decoded_DXGI_JPEG_DC_HUFFMAN_TABLE;
struct Decoded_DXGI_JPEG_AC_HUFFMAN_TABLE;
struct Decoded_DXGI_JPEG_QUANTIZATION_TABLE;
struct Decoded_GUID;
struct Decoded_tagRECT;
struct Decoded_tagPOINT;
struct Decoded__SECURITY_ATTRIBUTES;
struct Decoded_LARGE_INTEGER;

/*
** This part is generated from d3d12.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_COMMAND_QUEUE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_INPUT_ELEMENT_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SO_DECLARATION_ENTRY* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_VIEWPORT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BOX* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_LUID* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEPTH_STENCILOP_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEPTH_STENCIL_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEPTH_STENCIL_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEPTH_STENCILOP_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEPTH_STENCIL_DESC2* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RENDER_TARGET_BLEND_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BLEND_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RASTERIZER_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RASTERIZER_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RASTERIZER_DESC2* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SHADER_BYTECODE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_STREAM_OUTPUT_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_INPUT_LAYOUT_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_CACHED_PIPELINE_STATE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_GRAPHICS_PIPELINE_STATE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_COMPUTE_PIPELINE_STATE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SERIALIZED_ROOT_SIGNATURE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_GLOBAL_SERIALIZED_ROOT_SIGNATURE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_LOCAL_SERIALIZED_ROOT_SIGNATURE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RT_FORMAT_ARRAY* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS2* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_ROOT_SIGNATURE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_ARCHITECTURE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_ARCHITECTURE1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_FEATURE_LEVELS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_SHADER_MODEL* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_FORMAT_SUPPORT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_FORMAT_INFO* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_SHADER_CACHE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_COMMAND_QUEUE_PRIORITY* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS3* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_EXISTING_HEAPS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_DISPLAYABLE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS4* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_SERIALIZATION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_CROSS_NODE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS5* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS6* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS7* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_QUERY_META_COMMAND* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS8* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS9* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS10* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS11* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS12* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS13* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS14* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS15* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS16* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS17* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS18* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS19* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS20* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS21* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_D3D12_OPTIONS22* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_TIGHT_ALIGNMENT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_PREDICATION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_HARDWARE_COPY* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_APPLICATION_SPECIFIC_DRIVER_STATE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_BYTECODE_BYPASS_HASH_SUPPORTED* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RESOURCE_ALLOCATION_INFO* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RESOURCE_ALLOCATION_INFO1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_HEAP_PROPERTIES* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_HEAP_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_PLACED_RESOURCE_SUPPORT_INFO* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_MIP_REGION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RESOURCE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RESOURCE_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEPTH_STENCIL_VALUE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RANGE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RANGE_UINT64* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SUBRESOURCE_RANGE_UINT64* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SUBRESOURCE_INFO* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TILED_RESOURCE_COORDINATE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TILE_REGION_SIZE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SUBRESOURCE_TILING* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TILE_SHAPE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_PACKED_MIP_INFO* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RESOURCE_TRANSITION_BARRIER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RESOURCE_ALIASING_BARRIER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RESOURCE_UAV_BARRIER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SUBRESOURCE_FOOTPRINT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_PLACED_SUBRESOURCE_FOOTPRINT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SAMPLE_POSITION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_VIEW_INSTANCE_LOCATION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_VIEW_INSTANCING_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BUFFER_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX1D_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX1D_ARRAY_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2D_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2D_ARRAY_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX3D_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEXCUBE_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEXCUBE_ARRAY_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2DMS_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2DMS_ARRAY_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_SRV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BUFFER_SRV_BYTE_OFFSET* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_CONSTANT_BUFFER_VIEW_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SAMPLER_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BUFFER_UAV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX1D_UAV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX1D_ARRAY_UAV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2D_UAV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2D_ARRAY_UAV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2DMS_UAV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2DMS_ARRAY_UAV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX3D_UAV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BUFFER_UAV_BYTE_OFFSET* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BUFFER_RTV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX1D_RTV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX1D_ARRAY_RTV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2D_RTV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2DMS_RTV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2D_ARRAY_RTV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2DMS_ARRAY_RTV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX3D_RTV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX1D_DSV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX1D_ARRAY_DSV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2D_DSV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2D_ARRAY_DSV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2DMS_DSV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEX2DMS_ARRAY_DSV* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DESCRIPTOR_HEAP_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DESCRIPTOR_RANGE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_ROOT_DESCRIPTOR_TABLE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_ROOT_CONSTANTS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_ROOT_DESCRIPTOR* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_STATIC_SAMPLER_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_STATIC_SAMPLER_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_ROOT_SIGNATURE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DESCRIPTOR_RANGE1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_ROOT_DESCRIPTOR_TABLE1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_ROOT_DESCRIPTOR1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_ROOT_SIGNATURE_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_ROOT_SIGNATURE_DESC2* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_GPU_DESCRIPTOR_HANDLE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DISCARD_REGION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_QUERY_HEAP_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_QUERY_DATA_PIPELINE_STATISTICS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_QUERY_DATA_PIPELINE_STATISTICS1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_QUERY_DATA_SO_STATISTICS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_STREAM_OUTPUT_BUFFER_VIEW* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRAW_ARGUMENTS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRAW_INDEXED_ARGUMENTS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DISPATCH_ARGUMENTS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_VERTEX_BUFFER_VIEW* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_INDEX_BUFFER_VIEW* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_COMMAND_SIGNATURE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_WRITEBUFFERIMMEDIATE_PARAMETER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_HARDWARE_SCHEDULING_QUEUE_GROUPINGS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_SUPPORT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_PROTECTED_RESOURCE_SESSION_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_META_COMMAND_PARAMETER_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_META_COMMAND_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_PROGRAM_IDENTIFIER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_NODE_ID* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_WORK_GRAPH_MEMORY_REQUIREMENTS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_STATE_OBJECT_CONFIG* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_GLOBAL_ROOT_SIGNATURE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_LOCAL_ROOT_SIGNATURE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_NODE_MASK* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SAMPLE_MASK* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_IB_STRIP_CUT_VALUE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_PRIMITIVE_TOPOLOGY_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEPTH_STENCIL_FORMAT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_EXPORT_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DXIL_LIBRARY_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_EXISTING_COLLECTION_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_HIT_GROUP_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_SHADER_CONFIG* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_PIPELINE_CONFIG* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_PIPELINE_CONFIG1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_NODE_OUTPUT_OVERRIDES* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BROADCASTING_LAUNCH_OVERRIDES* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_COALESCING_LAUNCH_OVERRIDES* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_THREAD_LAUNCH_OVERRIDES* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_COMMON_COMPUTE_NODE_OVERRIDES* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_WORK_GRAPH_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_GPU_VIRTUAL_ADDRESS_AND_STRIDE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_GPU_VIRTUAL_ADDRESS_RANGE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_AABB* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_GEOMETRY_AABBS_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_GEOMETRY_OMM_LINKAGE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_GEOMETRY_OMM_TRIANGLES_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_COMPACTED_SIZE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_TOOLS_VISUALIZATION_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_TOOLS_VISUALIZATION_HEADER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_SERIALIZED_BLOCK* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_CURRENT_SIZE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_INSTANCE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_HISTOGRAM_ENTRY* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_CURRENT_SIZE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_TOOLS_VISUALIZATION_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_AUTO_BREADCRUMB_NODE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRED_BREADCRUMB_CONTEXT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_AUTO_BREADCRUMB_NODE1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRED_ALLOCATION_NODE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRED_ALLOCATION_NODE1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRED_PAGE_FAULT_OUTPUT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRED_PAGE_FAULT_OUTPUT1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DRED_PAGE_FAULT_OUTPUT2* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA2* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEVICE_REMOVED_EXTENDED_DATA3* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_PROTECTED_RESOURCE_SESSION_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RENDER_PASS_BEGINNING_ACCESS_PRESERVE_LOCAL_PARAMETERS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RENDER_PASS_ENDING_ACCESS_PRESERVE_LOCAL_PARAMETERS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RENDER_PASS_RENDER_TARGET_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_RENDER_PASS_DEPTH_STENCIL_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DISPATCH_RAYS_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SET_WORK_GRAPH_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SET_RAYTRACING_PIPELINE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SET_GENERIC_PIPELINE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_NODE_CPU_INPUT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_NODE_GPU_INPUT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_MULTI_NODE_CPU_INPUT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_MULTI_NODE_GPU_INPUT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SHADER_CACHE_SESSION_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_FEATURE_DATA_BARRIER_LAYOUT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BARRIER_SUBRESOURCE_RANGE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_GLOBAL_BARRIER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TEXTURE_BARRIER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_BUFFER_BARRIER* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_TRIM_NOTIFICATION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_REGISTER_TRIM_NOTIFICATION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_EXISTING_COLLECTION_BY_KEY_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_SUBRESOURCE_DATA* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_MEMCPY_DEST* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEVICE_CONFIGURATION_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DISPATCH_MESH_ARGUMENTS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_CREATE_STATE_OBJECT_STATISTICS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_STATE_OBJECT_STATISTICS* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from d3dcommon.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D_SHADER_MACRO* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from d3d12sdklayers.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEBUG_DEVICE_GPU_BASED_VALIDATION_SETTINGS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEBUG_DEVICE_GPU_SLOWDOWN_PERFORMANCE_FACTOR* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_DEBUG_COMMAND_LIST_GPU_BASED_VALIDATION_SETTINGS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_MESSAGE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_INFO_QUEUE_FILTER_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3D12_INFO_QUEUE_FILTER* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from dxgi.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_FRAME_STATISTICS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_MAPPED_RECT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_ADAPTER_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_OUTPUT_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_SHARED_RESOURCE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_SURFACE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_SWAP_CHAIN_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_ADAPTER_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_DISPLAY_COLOR_SPACE* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from dxgi1_2.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_OUTDUPL_MOVE_RECT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_OUTDUPL_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_OUTDUPL_POINTER_POSITION* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_OUTDUPL_POINTER_SHAPE_INFO* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_OUTDUPL_FRAME_INFO* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_MODE_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_SWAP_CHAIN_DESC1* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_SWAP_CHAIN_FULLSCREEN_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_PRESENT_PARAMETERS* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_ADAPTER_DESC2* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from dxgi1_3.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_MATRIX_3X2_F* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_DECODE_SWAP_CHAIN_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_FRAME_STATISTICS_MEDIA* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from dxgi1_4.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_QUERY_VIDEO_MEMORY_INFO* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from dxgi1_5.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_HDR_METADATA_HDR10* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_HDR_METADATA_HDR10PLUS* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from dxgi1_6.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_ADAPTER_DESC3* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_OUTPUT_DESC1* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from dxgicommon.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_RATIONAL* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_SAMPLE_DESC* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from dxgitype.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_RGB* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_D3DCOLORVALUE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_GAMMA_CONTROL* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_GAMMA_CONTROL_CAPABILITIES* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_MODE_DESC* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_JPEG_DC_HUFFMAN_TABLE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_JPEG_AC_HUFFMAN_TABLE* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_DXGI_JPEG_QUANTIZATION_TABLE* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from guiddef.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_GUID* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from windef.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_tagRECT* wrapper, util::MonotonicAllocator& arena);

size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded_tagPOINT* wrapper, util::MonotonicAllocator& arena);

/*
** This part is generated from minwinbase.h in Windows SDK: 10.0.26100.0
**
*/
size_t DecodeStruct(const uint8_t* buffer, size_t buffer_size, Decoded__SECURITY_ATTRIBUTES* wrapper, util::MonotonicAllocator& arena);



GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // defined(D3D12_SUPPORT)

#endif
