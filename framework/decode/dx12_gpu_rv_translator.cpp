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

#include "decode/dx12_gpu_rv_translator.h"

#include "decode/custom_dx12_struct_decoders.h"
#ifdef GFXRECON_AGS_SUPPORT
#include "graphics/dx12_ags_marker_injector.h"
#endif
#include "util/logging.h"

#include <algorithm>
#include <cinttypes>
#include <cstdio>
#include <cstring>

#if defined(GFXRECON_GPU_RV_TRANSLATION)
#include "dx12_gpu_rv_indirect_cs.h"
#include "dx12_gpu_rv_pointers_cs.h"
#include "dx12_gpu_rv_records_cs.h"
#include "dx12_gpu_rv_tlas_cs.h"
#endif

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{
// A table buffer is a 16-byte header and the VA ranges, then the record data: a 16-byte header, the descriptor heaps,
// the layout entries and the shader identifiers, packed. dx12_gpu_rv_translator.hlsl describes the layout.
constexpr uint32_t kTableHeader        = 16;
constexpr uint32_t kMaxRanges          = 1 << 14;
constexpr uint32_t kRangeBytes         = 32;
constexpr uint32_t kRecordDataOffset   = kTableHeader + kMaxRanges * kRangeBytes;
constexpr uint32_t kRecordDataBytes    = 1 << 19;
constexpr uint32_t kRecordDataHeader   = 16;
constexpr uint32_t kHeapBytes          = 32;
constexpr uint32_t kLayoutEntryBytes   = 8;
constexpr uint32_t kShaderBytes        = 80;
constexpr uint32_t kTableBytes         = kRecordDataOffset + kRecordDataBytes;
constexpr uint32_t kTableRootParameter = 2;
constexpr uint32_t kStatsBytes         = 256;
constexpr uint32_t kStatsCapacity      = 8;
constexpr uint32_t kThreadsPerGroup    = 64;
constexpr uint32_t kMaxUnmappedLines   = 64;
constexpr uint64_t kInstanceDescBytes  = sizeof(D3D12_RAYTRACING_INSTANCE_DESC);
constexpr uint32_t kMaxElementsPerPass = D3D12_CS_DISPATCH_MAX_THREAD_GROUPS_PER_DIMENSION * kThreadsPerGroup;

// The kinds of a value: 1 and 2 in layout entries, all four in statistics samples.
constexpr uint32_t kKindGpuVa      = 1;
constexpr uint32_t kKindHandle     = 2;
constexpr uint32_t kKindTableStart = 3;
constexpr uint32_t kKindArgumentVa = 4;

// GPU VAs per command that the indirect pass takes as root constants.
constexpr uint32_t kMaxIndirectVas = 16;

// The zero buffer holds zeros for the stats clear, then the start value of a pool cursor.
constexpr uint32_t kZeroBytes      = 512;
constexpr uint32_t kPoolInitOffset = 256;

// A shadow pool starts with its cursor, and its shader tables are 64-byte aligned. It doubles after an overflow.
constexpr uint32_t kPoolHeader       = 64;
constexpr uint64_t kDefaultPoolBytes = 4u << 20;
constexpr uint64_t kMaxPoolBytes     = 256u << 20;

// An argument record of the records pass: RecordParams, the source view and the dispatch arguments.
constexpr uint32_t kRecordArgsStride = 64;

// An argument record of the TLAS pass, written by the pointer pass: TlasParams, the source view and the dispatch
// arguments.
constexpr uint32_t kTlasArgsStride = 48;
constexpr uint64_t kPointerBytes   = sizeof(D3D12_GPU_VIRTUAL_ADDRESS);

// The statistics of the pointer pass follow those of the TLAS pass. dx12_gpu_rv_translator.hlsl describes them.
constexpr uint32_t kPointerUnmappedOffset = 160;
constexpr uint32_t kPointerSamplesOffset  = 164;
constexpr uint32_t kPointerSampleBase     = 176;
constexpr uint32_t kPointerStatsCapacity  = (kStatsBytes - kPointerSampleBase) / 16;

struct TlasParams
{
    uint32_t num_descs;
    uint32_t src_offset;
    uint32_t stats_capacity;
    uint32_t dst_offset;
    uint32_t index_base;
    uint32_t unused;
};

struct PointerParams
{
    uint32_t num_pointers;
    uint32_t src_offset;
    uint32_t stats_capacity;
    uint32_t pointer_stats_capacity;
    uint32_t shadow_va_lo;
    uint32_t shadow_va_hi;
};

struct RecordParams
{
    uint32_t num_records;
    uint32_t record_bytes;
    uint32_t src_offset;
    uint32_t dst_offset;
    uint32_t record_data_offset;
    uint32_t shader_table;
    uint32_t stats_capacity;
    uint32_t unused;
};

struct IndirectParams
{
    uint32_t max_commands;
    uint32_t stride;
    uint32_t arg_offset;
    uint32_t desc_offset;
    uint32_t count_present;
    uint32_t count_offset;
    uint32_t pool_bytes;
    uint32_t pool_va_lo;
    uint32_t pool_va_hi;
    uint32_t stats_capacity;
    uint32_t record_data_offset;
    uint32_t desc_present;
    uint32_t va_count;
    uint32_t unused[3]; // The offsets below start a 16-byte row of the constant buffer.
    uint32_t va_offsets[kMaxIndirectVas];
};
static_assert(sizeof(IndirectParams) == 32 * sizeof(uint32_t),
              "IndirectParams must match dx12_gpu_rv_translator.hlsl.");

struct ShaderEntry
{
    uint8_t  capture_id[D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES];
    uint8_t  replay_id[D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES];
    uint32_t layout_offset;
    uint32_t layout_count;
    uint32_t unused[2];
};
static_assert(sizeof(ShaderEntry) == kShaderBytes, "ShaderEntry must match dx12_gpu_rv_translator.hlsl.");
static_assert(sizeof(GpuDescriptorHeapRange) == kHeapBytes,
              "GpuDescriptorHeapRange must match dx12_gpu_rv_translator.hlsl.");

// The shader compares identifiers as 256-bit numbers, dword 7 first, and the table must be sorted the same way.
bool IdLess(const graphics::Dx12ShaderIdentifier& a, const graphics::Dx12ShaderIdentifier& b)
{
    for (int k = 7; k >= 0; --k)
    {
        uint32_t wa = 0;
        uint32_t wb = 0;
        std::memcpy(&wa, a.data() + 4 * k, 4);
        std::memcpy(&wb, b.data() + 4 * k, 4);
        if (wa != wb)
        {
            return wa < wb;
        }
    }
    return false;
}

graphics::dx12::ID3D12RootSignatureComPtr CreateRootSignature(ID3D12Device*                    device,
                                                              const D3D12_ROOT_SIGNATURE_DESC& desc)
{
    graphics::dx12::ID3DBlobComPtr blob;
    graphics::dx12::ID3DBlobComPtr error;
    HRESULT hr = D3D12SerializeRootSignature(&desc, D3D_ROOT_SIGNATURE_VERSION_1_0, &blob, &error);
    if (FAILED(hr))
    {
        GFXRECON_LOG_ERROR("GPU RV translator: Failed to serialize a root signature (0x%08x): %s",
                           hr,
                           (error != nullptr) ? static_cast<const char*>(error->GetBufferPointer()) : "");
        return nullptr;
    }
    graphics::dx12::ID3D12RootSignatureComPtr root_signature;
    hr = device->CreateRootSignature(0, blob->GetBufferPointer(), blob->GetBufferSize(), IID_PPV_ARGS(&root_signature));
    if (FAILED(hr))
    {
        GFXRECON_LOG_ERROR("GPU RV translator: CreateRootSignature failed (0x%08x).", hr);
        return nullptr;
    }
    return root_signature;
}

D3D12_ROOT_PARAMETER Constants(UINT shader_register, UINT count)
{
    D3D12_ROOT_PARAMETER p{};
    p.ParameterType            = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    p.Constants.ShaderRegister = shader_register;
    p.Constants.Num32BitValues = count;
    p.ShaderVisibility         = D3D12_SHADER_VISIBILITY_ALL;
    return p;
}

D3D12_ROOT_PARAMETER Descriptor(D3D12_ROOT_PARAMETER_TYPE type, UINT shader_register)
{
    D3D12_ROOT_PARAMETER p{};
    p.ParameterType             = type;
    p.Descriptor.ShaderRegister = shader_register;
    p.ShaderVisibility          = D3D12_SHADER_VISIBILITY_ALL;
    return p;
}

D3D12_RESOURCE_BARRIER Transition(ID3D12Resource* resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
{
    D3D12_RESOURCE_BARRIER b{};
    b.Type                   = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b.Transition.pResource   = resource;
    b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b.Transition.StateBefore = before;
    b.Transition.StateAfter  = after;
    return b;
}

graphics::dx12::ID3D12PipelineStateComPtr CreateComputePipeline(
    ID3D12Device* device, ID3D12RootSignature* root_signature, const void* code, size_t size, const char* name)
{
    D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};
    pso.pRootSignature     = root_signature;
    pso.CS.pShaderBytecode = code;
    pso.CS.BytecodeLength  = size;
    graphics::dx12::ID3D12PipelineStateComPtr pipeline;
    HRESULT                                   hr = device->CreateComputePipelineState(&pso, IID_PPV_ARGS(&pipeline));
    if (FAILED(hr))
    {
        GFXRECON_LOG_ERROR("GPU RV translator: CreateComputePipelineState(%s) failed (0x%08x).", name, hr);
        return nullptr;
    }
    return pipeline;
}
} // namespace

Dx12GpuResourceValueTranslator::Dx12GpuResourceValueTranslator(
    std::function<DxObjectInfo*(format::HandleId id)> get_object_info_func,
    const graphics::Dx12GpuVaMap&                     gpu_va_map,
    const graphics::Dx12ShaderIdMap&                  shader_id_map,
    const Dx12DescriptorMap&                          descriptor_map,
    const DxReplayOptions&                            options,
    std::function<uint64_t()>                         get_current_block_index_func,
    std::function<uint64_t()>                         get_current_frame_func) :
    Dx12ResourceValueTranslator(get_object_info_func),
    gpu_va_map_(gpu_va_map), shader_id_map_(shader_id_map), descriptor_map_(descriptor_map), options_(options),
    get_current_block_index_func_(get_current_block_index_func), get_current_frame_func_(get_current_frame_func),
    pool_bytes_(kDefaultPoolBytes)
{}

Dx12GpuResourceValueTranslator::~Dx12GpuResourceValueTranslator()
{
    for (auto& table : tables_)
    {
        if ((table.resource != nullptr) && (table.mapped != nullptr))
        {
            table.resource->Unmap(0, nullptr);
        }
    }
    for (auto& slot : stats_)
    {
        if ((slot.readback != nullptr) && (slot.mapped != nullptr))
        {
            slot.readback->Unmap(0, nullptr);
        }
    }
    if (fence_event_ != nullptr)
    {
        CloseHandle(fence_event_);
    }
}

graphics::dx12::ID3D12ResourceComPtr Dx12GpuResourceValueTranslator::CreateBuffer(
    ID3D12Device* device, uint64_t size, D3D12_HEAP_TYPE heap_type, D3D12_RESOURCE_FLAGS flags, const wchar_t* name)
{
    // Upload heaps must start in GENERIC_READ and readback heaps in COPY_DEST. Default heap buffers start in COMMON and
    // are promoted on first use, which the translator's barriers rely on.
    D3D12_RESOURCE_STATES state = D3D12_RESOURCE_STATE_COMMON;
    if (heap_type == D3D12_HEAP_TYPE_UPLOAD)
    {
        state = D3D12_RESOURCE_STATE_GENERIC_READ;
    }
    else if (heap_type == D3D12_HEAP_TYPE_READBACK)
    {
        state = D3D12_RESOURCE_STATE_COPY_DEST;
    }

    auto resource = graphics::dx12::CreateBufferResource(device, size, heap_type, state, flags);
    if (resource == nullptr)
    {
        GFXRECON_LOG_ERROR_ONCE("GPU RV translator: Failed to create a %" PRIu64 "-byte buffer.", size);
        return nullptr;
    }
    resource->SetName(name);

    // Buffers are kept until the translator is destroyed, so the totals are also the peaks. A committed buffer occupies
    // a multiple of 64 KB.
    const uint64_t alignment = D3D12_DEFAULT_RESOURCE_PLACEMENT_ALIGNMENT;
    const uint64_t allocated = (size + alignment - 1) & ~(alignment - 1);
    if (heap_type == D3D12_HEAP_TYPE_DEFAULT)
    {
        default_heap_bytes_ += allocated;
    }
    else
    {
        cpu_heap_bytes_ += allocated;
    }
    return resource;
}

bool Dx12GpuResourceValueTranslator::IsAvailable()
{
#if defined(GFXRECON_GPU_RV_TRANSLATION)
    return true;
#else
    return false;
#endif
}

void Dx12GpuResourceValueTranslator::PostProcessCreateStateObject(
    HandlePointerDecoder<void*>*                           state_object_decoder,
    StructPointerDecoder<Decoded_D3D12_STATE_OBJECT_DESC>* desc_decoder,
    const D3D12StateObjectInfo*                            grow_from_state_object)
{
    Dx12ResourceValueTranslator::PostProcessCreateStateObject(
        state_object_decoder, desc_decoder, grow_from_state_object);

    // The object joins replay's object table after this call, so its info is read from the decoder.
    StateObjectCreated(
        GetExtraInfo<D3D12StateObjectInfo>(static_cast<DxObjectInfo*>(state_object_decoder->GetConsumerData(0))));
}

void Dx12GpuResourceValueTranslator::RemoveCommandList(DxObjectInfo* command_list_object_info)
{
    CommandListReset(GetExtraInfo<D3D12CommandListInfo>(command_list_object_info));
}

void Dx12GpuResourceValueTranslator::PostProcessCommandListReset(DxObjectInfo* command_list_object_info)
{
    CommandListReset(GetExtraInfo<D3D12CommandListInfo>(command_list_object_info));
}

void Dx12GpuResourceValueTranslator::PreProcessBuildRaytracingAccelerationStructure(
    DxObjectInfo*                                                                     command_list4_object_info,
    StructPointerDecoder<Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC>* desc)
{
    TranslateInstanceDescs(static_cast<ID3D12GraphicsCommandList4*>(command_list4_object_info->object),
                           GetExtraInfo<D3D12CommandListInfo>(command_list4_object_info),
                           desc->GetPointer(),
                           get_current_block_index_func_(),
                           get_current_frame_func_());
}

void Dx12GpuResourceValueTranslator::PreProcessDispatchRays(
    DxObjectInfo* command_list4_object_info, StructPointerDecoder<Decoded_D3D12_DISPATCH_RAYS_DESC>* desc_decoder)
{
    TranslateDispatchRays(static_cast<ID3D12GraphicsCommandList4*>(command_list4_object_info->object),
                          GetExtraInfo<D3D12CommandListInfo>(command_list4_object_info),
                          desc_decoder->GetPointer(),
                          get_current_block_index_func_(),
                          get_current_frame_func_());
}

void Dx12GpuResourceValueTranslator::PreProcessExecuteIndirect(DxObjectInfo*    command_list_object_info,
                                                               DxObjectInfo*    command_signature_object_info,
                                                               UINT             max_command_count,
                                                               DxObjectInfo*    argument_buffer_object_info,
                                                               UINT64           argument_buffer_offset,
                                                               DxObjectInfo*    count_buffer_object_info,
                                                               UINT64           count_buffer_offset,
                                                               ID3D12Resource** replay_argument_buffer,
                                                               UINT64*          replay_argument_buffer_offset)
{
    ID3D12Resource*  count_buffer    = nullptr;
    format::HandleId count_buffer_id = format::kNullHandleId;
    if (count_buffer_object_info != nullptr)
    {
        count_buffer    = static_cast<ID3D12Resource*>(count_buffer_object_info->object);
        count_buffer_id = count_buffer_object_info->capture_id;
    }
    if (TranslateExecuteIndirect(static_cast<ID3D12GraphicsCommandList*>(command_list_object_info->object),
                                 GetExtraInfo<D3D12CommandListInfo>(command_list_object_info),
                                 GetExtraInfo<D3D12CommandSignatureInfo>(command_signature_object_info),
                                 max_command_count,
                                 static_cast<ID3D12Resource*>(argument_buffer_object_info->object),
                                 argument_buffer_object_info->capture_id,
                                 argument_buffer_offset,
                                 count_buffer,
                                 count_buffer_id,
                                 count_buffer_offset,
                                 get_current_block_index_func_(),
                                 get_current_frame_func_(),
                                 replay_argument_buffer))
    {
        *replay_argument_buffer_offset = 0;
    }
}

void Dx12GpuResourceValueTranslator::PreProcessExecuteCommandLists(
    DxObjectInfo*                             command_queue_object_info,
    UINT                                      num_command_lists,
    HandlePointerDecoder<ID3D12CommandList*>* command_lists_decoder,
    bool&                                     needs_mapping)
{
    GFXRECON_UNREFERENCED_PARAMETER(needs_mapping);
    GetListInfos(num_command_lists, command_lists_decoder, submit_lists_);
    PreExecuteCommandLists(static_cast<ID3D12CommandQueue*>(command_queue_object_info->object), submit_lists_);
}

void Dx12GpuResourceValueTranslator::PostProcessExecuteCommandLists(
    DxObjectInfo*                             command_queue_object_info,
    UINT                                      num_command_lists,
    HandlePointerDecoder<ID3D12CommandList*>* command_lists_decoder,
    bool                                      needs_mapping)
{
    GFXRECON_UNREFERENCED_PARAMETER(num_command_lists);
    GFXRECON_UNREFERENCED_PARAMETER(command_lists_decoder);
    GFXRECON_UNREFERENCED_PARAMETER(needs_mapping);
    PostExecuteCommandLists(static_cast<ID3D12CommandQueue*>(command_queue_object_info->object), submit_lists_);
}

void Dx12GpuResourceValueTranslator::PostReplay()
{
    Report();
}

void Dx12GpuResourceValueTranslator::GetListInfos(UINT                                      num_command_lists,
                                                  HandlePointerDecoder<ID3D12CommandList*>* command_lists_decoder,
                                                  std::vector<D3D12CommandListInfo*>&       list_infos)
{
    list_infos.clear();
    const format::HandleId* list_ids = command_lists_decoder->GetPointer();
    for (UINT i = 0; (list_ids != nullptr) && (i < num_command_lists); ++i)
    {
        DxObjectInfo* list_object_info = get_object_info_func_(list_ids[i]);
        list_infos.push_back((list_object_info != nullptr) ? GetExtraInfo<D3D12CommandListInfo>(list_object_info)
                                                           : nullptr);
    }
}

void Dx12GpuResourceValueTranslator::StateObjectCreated(const D3D12StateObjectInfo* info)
{
    if (info == nullptr)
    {
        return;
    }
    for (const auto& entry : info->shader_id_lrs_map)
    {
        Layout layout;
        for (const auto& value : entry.second)
        {
            if (value.type == ResourceValueType::kGpuVirtualAddress)
            {
                layout.push_back({ static_cast<uint32_t>(value.offset), kKindGpuVa });
            }
            else if (value.type == ResourceValueType::kGpuDescriptorHandle)
            {
                layout.push_back({ static_cast<uint32_t>(value.offset), kKindHandle });
            }
        }
        auto layout_iter = layout_index_.emplace(layout, static_cast<uint32_t>(layouts_.size()));
        if (layout_iter.second)
        {
            layouts_.push_back(layout);
        }
        uint32_t index   = layout_iter.first->second;
        auto     id_iter = replay_id_layout_.emplace(entry.first, index);
        if (id_iter.second)
        {
            ++layout_version_;
        }
        else if ((id_iter.first->second != index) && !layout_conflict_reported_)
        {
            layout_conflict_reported_ = true;
            GFXRECON_LOG_ERROR("GPU RV translator: A shader identifier has different local root signatures in "
                               "different state objects. The first one is used for its shader records.");
        }
    }
}

bool Dx12GpuResourceValueTranslator::EnsureDevice(ID3D12GraphicsCommandList* command_list)
{
    if (device_ != nullptr)
    {
        return true;
    }
    if (!failed_ && !InitializeDevice(command_list))
    {
        // Without its device objects the translator translates nothing and every consumer would read capture values.
        GFXRECON_LOG_FATAL("GPU RV translator: Failed to initialize. Replay cannot continue.");
    }
    return (device_ != nullptr);
}

bool Dx12GpuResourceValueTranslator::InitializeDevice(ID3D12GraphicsCommandList* command_list)
{
    // Cleared at the end if everything below succeeds.
    failed_ = true;

#if !defined(GFXRECON_GPU_RV_TRANSLATION)
    GFXRECON_UNREFERENCED_PARAMETER(command_list);
    GFXRECON_LOG_ERROR("GPU RV translator: This build carries no translator shaders (dxc.exe was not found when it was "
                       "built). Nothing is translated.");
    return false;
#else
    graphics::dx12::ID3D12DeviceComPtr device;
    if (FAILED(command_list->GetDevice(IID_PPV_ARGS(&device))))
    {
        GFXRECON_LOG_ERROR("GPU RV translator: GetDevice failed.");
        return false;
    }

    D3D12_ROOT_PARAMETER tlas_params[] = {
        Constants(0, sizeof(TlasParams) / sizeof(uint32_t)), Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 0),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 1),        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 0),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 1),
    };
    D3D12_ROOT_SIGNATURE_DESC tlas_desc{};
    tlas_desc.NumParameters = static_cast<UINT>(sizeof(tlas_params) / sizeof(tlas_params[0]));
    tlas_desc.pParameters   = tlas_params;
    tlas_root_signature_    = CreateRootSignature(device, tlas_desc);

    // Every root signature has the table at kTableRootParameter.
    D3D12_ROOT_PARAMETER records_params[] = {
        Constants(1, sizeof(RecordParams) / sizeof(uint32_t)), Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 0),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 1),          Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 0),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 1),
    };
    D3D12_ROOT_SIGNATURE_DESC records_desc{};
    records_desc.NumParameters = static_cast<UINT>(sizeof(records_params) / sizeof(records_params[0]));
    records_desc.pParameters   = records_params;
    records_root_signature_    = CreateRootSignature(device, records_desc);

    D3D12_ROOT_PARAMETER indirect_params[] = {
        Constants(2, sizeof(IndirectParams) / sizeof(uint32_t)),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 0),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 1),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 2),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 0),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 1),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 2),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 3),
    };
    D3D12_ROOT_SIGNATURE_DESC indirect_desc{};
    indirect_desc.NumParameters = static_cast<UINT>(sizeof(indirect_params) / sizeof(indirect_params[0]));
    indirect_desc.pParameters   = indirect_params;
    indirect_root_signature_    = CreateRootSignature(device, indirect_desc);

    D3D12_ROOT_PARAMETER pointers_params[] = {
        Constants(3, sizeof(PointerParams) / sizeof(uint32_t)), Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 0),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_SRV, 1),           Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 0),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 1),           Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 4),
        Descriptor(D3D12_ROOT_PARAMETER_TYPE_UAV, 5),
    };
    D3D12_ROOT_SIGNATURE_DESC pointers_desc{};
    pointers_desc.NumParameters = static_cast<UINT>(sizeof(pointers_params) / sizeof(pointers_params[0]));
    pointers_desc.pParameters   = pointers_params;
    pointers_root_signature_    = CreateRootSignature(device, pointers_desc);

    if ((tlas_root_signature_ == nullptr) || (records_root_signature_ == nullptr) ||
        (indirect_root_signature_ == nullptr) || (pointers_root_signature_ == nullptr))
    {
        return false;
    }

    // The TLAS pass run from GPU data, once per pointer of a pointer array build.
    D3D12_INDIRECT_ARGUMENT_DESC tlas_args[3]{};
    tlas_args[0].Type                                  = D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT;
    tlas_args[0].Constant.RootParameterIndex           = 0;
    tlas_args[0].Constant.DestOffsetIn32BitValues      = 0;
    tlas_args[0].Constant.Num32BitValuesToSet          = sizeof(TlasParams) / sizeof(uint32_t);
    tlas_args[1].Type                                  = D3D12_INDIRECT_ARGUMENT_TYPE_SHADER_RESOURCE_VIEW;
    tlas_args[1].ShaderResourceView.RootParameterIndex = 1;
    tlas_args[2].Type                                  = D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH;
    D3D12_COMMAND_SIGNATURE_DESC pointers_signature_desc{};
    pointers_signature_desc.ByteStride       = kTlasArgsStride;
    pointers_signature_desc.NumArgumentDescs = 3;
    pointers_signature_desc.pArgumentDescs   = tlas_args;
    if (FAILED(device->CreateCommandSignature(
            &pointers_signature_desc, tlas_root_signature_, IID_PPV_ARGS(&pointers_signature_))))
    {
        GFXRECON_LOG_ERROR("GPU RV translator: CreateCommandSignature failed for the TLAS pass.");
        return false;
    }

    // The records pass run from GPU data: the constants and the source view per command, then the dispatch.
    D3D12_INDIRECT_ARGUMENT_DESC record_args[3]{};
    record_args[0].Type                                  = D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT;
    record_args[0].Constant.RootParameterIndex           = 0;
    record_args[0].Constant.DestOffsetIn32BitValues      = 0;
    record_args[0].Constant.Num32BitValuesToSet          = sizeof(RecordParams) / sizeof(uint32_t);
    record_args[1].Type                                  = D3D12_INDIRECT_ARGUMENT_TYPE_SHADER_RESOURCE_VIEW;
    record_args[1].ShaderResourceView.RootParameterIndex = 1;
    record_args[2].Type                                  = D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH;
    D3D12_COMMAND_SIGNATURE_DESC records_signature_desc{};
    records_signature_desc.ByteStride       = kRecordArgsStride;
    records_signature_desc.NumArgumentDescs = 3;
    records_signature_desc.pArgumentDescs   = record_args;
    if (FAILED(device->CreateCommandSignature(
            &records_signature_desc, records_root_signature_, IID_PPV_ARGS(&records_signature_))))
    {
        GFXRECON_LOG_ERROR("GPU RV translator: CreateCommandSignature failed for the records pass.");
        return false;
    }

    tlas_pipeline_ = CreateComputePipeline(
        device, tlas_root_signature_, g_dx12_gpu_rv_tlas_cs, sizeof(g_dx12_gpu_rv_tlas_cs), "tlas");
    records_pipeline_ = CreateComputePipeline(
        device, records_root_signature_, g_dx12_gpu_rv_records_cs, sizeof(g_dx12_gpu_rv_records_cs), "records");
    indirect_pipeline_ = CreateComputePipeline(
        device, indirect_root_signature_, g_dx12_gpu_rv_indirect_cs, sizeof(g_dx12_gpu_rv_indirect_cs), "indirect");
    pointers_pipeline_ = CreateComputePipeline(
        device, pointers_root_signature_, g_dx12_gpu_rv_pointers_cs, sizeof(g_dx12_gpu_rv_pointers_cs), "pointers");
    if ((tlas_pipeline_ == nullptr) || (records_pipeline_ == nullptr) || (indirect_pipeline_ == nullptr) ||
        (pointers_pipeline_ == nullptr))
    {
        return false;
    }

    // The stats clear source and the start value of a pool cursor are in an upload buffer that the CPU writes, so
    // neither depends on the initial contents of a new buffer.
    zero_ = CreateBuffer(
        device, kZeroBytes, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_FLAG_NONE, L"gfxrecon GPU RV translator zero");
    if (zero_ == nullptr)
    {
        return false;
    }
    D3D12_RANGE no_read{ 0, 0 };
    void*       zero_mapped = nullptr;
    if (FAILED(zero_->Map(0, &no_read, &zero_mapped)))
    {
        GFXRECON_LOG_ERROR("GPU RV translator: Failed to map the zero buffer.");
        return false;
    }
    std::memset(zero_mapped, 0, kZeroBytes);
    const uint32_t pool_start = kPoolHeader;
    std::memcpy(static_cast<uint8_t*>(zero_mapped) + kPoolInitOffset, &pool_start, sizeof(pool_start));
    zero_->Unmap(0, nullptr);
    fence_event_ = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (fence_event_ == nullptr)
    {
        GFXRECON_LOG_ERROR("GPU RV translator: Failed to create the fence event.");
        return false;
    }

    device_ = device;
    failed_ = false;
    GFXRECON_LOG_INFO("GPU RV translator: Ready (table buffers of %u VA ranges and %u bytes of record data).",
                      kMaxRanges,
                      kRecordDataBytes);
    return true;
#endif
}

Dx12GpuResourceValueTranslator::QueueState& Dx12GpuResourceValueTranslator::EnsureQueue(ID3D12CommandQueue* queue)
{
    auto it = queues_.find(queue);
    if (it != queues_.end())
    {
        return it->second;
    }
    QueueState& state = queues_[queue];
    if (FAILED(device_->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&state.fence))))
    {
        // Without a fence the translator cannot tell when a submission completed, and its buffers would be reused while
        // a command list still reads them.
        GFXRECON_LOG_FATAL("GPU RV translator: CreateFence failed. Replay cannot continue.");
    }
    return state;
}

bool Dx12GpuResourceValueTranslator::FencePassed(const FencePoint& point)
{
    if (point.queue == nullptr)
    {
        return true;
    }
    auto it = queues_.find(point.queue);
    if ((it == queues_.end()) || (it->second.fence == nullptr))
    {
        return true;
    }
    return it->second.fence->GetCompletedValue() >= point.value;
}

bool Dx12GpuResourceValueTranslator::WaitFence(const FencePoint& point, DWORD milliseconds)
{
    if (FencePassed(point))
    {
        return true;
    }
    // After a timeout the fence still sets fence_event_ when it passes, which would end a later wait early, so only the
    // last waits of a replay are bounded.
    auto& fence = queues_[point.queue].fence;
    if (SUCCEEDED(fence->SetEventOnCompletion(point.value, fence_event_)))
    {
        WaitForSingleObject(fence_event_, milliseconds);
    }
    return FencePassed(point);
}

// Flatten the GPU VA map into the sorted, disjoint ranges that a table holds. Overlapping ranges with one delta
// (placed aliases in one heap) merge; a range that overlaps with a different delta keeps the earlier one and
// contributes only its tail, and is counted.
void Dx12GpuResourceValueTranslator::BuildVaRanges()
{
    std::vector<graphics::GpuVaRange> raw;
    gpu_va_map_.GetRanges(raw);
    std::sort(raw.begin(), raw.end(), [](const graphics::GpuVaRange& a, const graphics::GpuVaRange& b) {
        return (a.old_start < b.old_start) || ((a.old_start == b.old_start) && (a.old_end > b.old_end));
    });

    ranges_.clear();
    uint64_t conflicts = 0;
    for (const auto& r : raw)
    {
        if (r.old_end <= r.old_start)
        {
            continue;
        }
        uint64_t delta = r.new_start - r.old_start;
        if (!ranges_.empty())
        {
            Range& last = ranges_.back();
            if (r.old_start <= last.capture_end)
            {
                uint64_t last_delta = last.replay_start - last.capture_start;
                if (delta == last_delta)
                {
                    last.capture_end = std::max(last.capture_end, r.old_end);
                    continue;
                }
                if (r.old_start < last.capture_end)
                {
                    ++conflicts;
                    if (r.old_end <= last.capture_end)
                    {
                        continue;
                    }
                    ranges_.push_back({ last.capture_end, r.old_end, last.capture_end + delta, 0 });
                    continue;
                }
            }
        }
        ranges_.push_back({ r.old_start, r.old_end, r.new_start, 0 });
    }
    if (conflicts > 0)
    {
        GFXRECON_LOG_WARNING_ONCE("GPU RV translator: %" PRIu64
                                  " VA ranges overlap earlier ones with a different replay offset. The earlier range "
                                  "wins where they overlap. CPU translation picks the later range, so results may "
                                  "differ.",
                                  conflicts);
    }
    max_ranges_ = std::max(max_ranges_, ranges_.size());
    if ((ranges_.size() > kMaxRanges) && !range_overflow_reported_)
    {
        range_overflow_reported_ = true;
        GFXRECON_LOG_ERROR("GPU RV translator: %zu VA ranges exceed the table capacity of %u. Addresses in the excess "
                           "ranges will not be translated.",
                           ranges_.size(),
                           kMaxRanges);
    }

    ranges_map_version_ = gpu_va_map_.Version();
    ++ranges_version_;
}

// Pack the descriptor heaps, the layouts and the shader identifiers into record_data_, in that order. A part that does
// not fit in a table is cut short, and reported.
void Dx12GpuResourceValueTranslator::BuildRecordData()
{
    std::vector<GpuDescriptorHeapRange> heaps;
    descriptor_map_.GetGpuHeaps(heaps);
    std::sort(heaps.begin(), heaps.end(), [](const GpuDescriptorHeapRange& a, const GpuDescriptorHeapRange& b) {
        return a.capture_begin < b.capture_begin;
    });
    std::vector<std::pair<graphics::Dx12ShaderIdentifier, graphics::Dx12ShaderIdentifier>> ids;
    shader_id_map_.GetEntries(ids);
    std::sort(ids.begin(), ids.end(), [](const auto& a, const auto& b) { return IdLess(a.first, b.first); });

    uint64_t layout_entries = 0;
    for (const auto& layout : layouts_)
    {
        layout_entries += layout.size();
    }
    uint64_t needed =
        kRecordDataHeader + heaps.size() * kHeapBytes + layout_entries * kLayoutEntryBytes + ids.size() * kShaderBytes;
    max_record_data_bytes_ = std::max(max_record_data_bytes_, needed);
    if ((needed > kRecordDataBytes) && !record_data_overflow_reported_)
    {
        record_data_overflow_reported_ = true;
        GFXRECON_LOG_ERROR("GPU RV translator: %zu descriptor heaps, %zu shader identifiers and %" PRIu64
                           " local root argument entries need %" PRIu64
                           " bytes and exceed the table capacity of %u. Shader records that use the excess will not "
                           "be translated.",
                           heaps.size(),
                           ids.size(),
                           layout_entries,
                           needed,
                           kRecordDataBytes);
    }

    uint32_t heap_count =
        static_cast<uint32_t>(std::min<size_t>(heaps.size(), (kRecordDataBytes - kRecordDataHeader) / kHeapBytes));
    uint32_t offset = kRecordDataHeader + heap_count * kHeapBytes;

    // The layout entries come before the identifiers, so each identifier can name its entries. An identifier whose
    // layout did not fit gets none, and only its identifier is translated.
    std::vector<uint32_t> layout_offsets(layouts_.size(), 0);
    std::vector<uint32_t> layout_counts(layouts_.size(), 0);
    for (size_t i = 0; i < layouts_.size(); ++i)
    {
        uint64_t bytes = layouts_[i].size() * kLayoutEntryBytes;
        if (bytes <= (kRecordDataBytes - offset))
        {
            layout_offsets[i] = offset;
            layout_counts[i]  = static_cast<uint32_t>(layouts_[i].size());
            offset += static_cast<uint32_t>(bytes);
        }
    }
    uint32_t shaders_offset = offset;
    uint32_t shader_count =
        static_cast<uint32_t>(std::min<size_t>(ids.size(), (kRecordDataBytes - shaders_offset) / kShaderBytes));

    record_data_.assign(shaders_offset + shader_count * kShaderBytes, 0);
    uint8_t* data      = record_data_.data();
    uint32_t header[4] = { heap_count, shader_count, shaders_offset, 0 };
    std::memcpy(data, header, sizeof(header));
    if (heap_count > 0)
    {
        std::memcpy(data + kRecordDataHeader, heaps.data(), static_cast<size_t>(heap_count) * kHeapBytes);
    }
    for (size_t i = 0; i < layouts_.size(); ++i)
    {
        uint8_t* at = data + layout_offsets[i];
        for (uint32_t entry_i = 0; entry_i < layout_counts[i]; ++entry_i)
        {
            uint32_t entry[2] = { layouts_[i][entry_i].first, layouts_[i][entry_i].second };
            std::memcpy(at, entry, sizeof(entry));
            at += kLayoutEntryBytes;
        }
    }
    for (uint32_t i = 0; i < shader_count; ++i)
    {
        ShaderEntry entry{};
        std::memcpy(entry.capture_id, ids[i].first.data(), D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES);
        std::memcpy(entry.replay_id, ids[i].second.data(), D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES);
        auto iter = replay_id_layout_.find(ids[i].second);
        if (iter != replay_id_layout_.end())
        {
            entry.layout_offset = layout_offsets[iter->second];
            entry.layout_count  = layout_counts[iter->second];
        }
        std::memcpy(data + shaders_offset + i * kShaderBytes, &entry, sizeof(entry));
    }

    record_data_shader_version_ = shader_id_map_.Version();
    record_data_heap_version_   = descriptor_map_.Version();
    record_data_layout_version_ = layout_version_;
    ++record_data_version_;
}

// Write the parts of a submitted recording's table that are not current. The passes of the recording bound this buffer
// when they were recorded, and they execute after this returns.
void Dx12GpuResourceValueTranslator::FillTable(Table& table)
{
    static_assert(sizeof(Range) == kRangeBytes, "Range must match the table layout in dx12_gpu_rv_translator.hlsl.");

    const bool ranges_current      = (table.ranges_version == ranges_version_);
    const bool record_data_current = (table.record_data_version == record_data_version_);
    if (ranges_current && record_data_current)
    {
        ++table_copy_skips_;
        return;
    }

    // A recording submitted again before a reset may still be executing, and that execution reads this table.
    if (!FencePassed(table.last_use))
    {
        ++resubmit_waits_;
        WaitFence(table.last_use);
    }

    if (!ranges_current)
    {
        uint32_t count = static_cast<uint32_t>(std::min<size_t>(ranges_.size(), kMaxRanges));
        std::memcpy(table.mapped, &count, sizeof(count));
        std::memcpy(table.mapped + kTableHeader, ranges_.data(), static_cast<size_t>(count) * kRangeBytes);
        table.ranges_version = ranges_version_;
    }
    if (!record_data_current)
    {
        std::memcpy(table.mapped + kRecordDataOffset, record_data_.data(), record_data_.size());
        table.record_data_version = record_data_version_;
    }
    ++table_copies_;
}

uint32_t Dx12GpuResourceValueTranslator::AcquireTable()
{
    // Prefer the table whose ranges were written last: it is the most likely to still be current when the recording is
    // submitted. The record data changes far less often.
    if (!free_tables_.empty())
    {
        size_t best_pos = 0;
        for (size_t i = 1; i < free_tables_.size(); ++i)
        {
            if (tables_[free_tables_[i]].ranges_version > tables_[free_tables_[best_pos]].ranges_version)
            {
                best_pos = i;
            }
        }
        uint32_t id = free_tables_[best_pos];
        free_tables_.erase(free_tables_.begin() + best_pos);
        return id;
    }
    Table table;
    table.resource = CreateBuffer(
        device_, kTableBytes, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_FLAG_NONE, L"gfxrecon GPU RV translator table");
    if (table.resource == nullptr)
    {
        return UINT32_MAX;
    }
    D3D12_RANGE no_read{ 0, 0 };
    if (FAILED(table.resource->Map(0, &no_read, reinterpret_cast<void**>(&table.mapped))))
    {
        GFXRECON_LOG_ERROR_ONCE("GPU RV translator: Failed to map a table buffer.");
        return UINT32_MAX;
    }
    tables_.push_back(std::move(table));
    return static_cast<uint32_t>(tables_.size() - 1);
}

uint32_t Dx12GpuResourceValueTranslator::AcquireShadow(uint64_t size)
{
    uint32_t best     = UINT32_MAX;
    size_t   best_pos = 0;
    for (size_t i = 0; i < free_shadows_.size(); ++i)
    {
        const Shadow& s = shadows_[free_shadows_[i]];
        if ((s.size >= size) && ((best == UINT32_MAX) || (s.size < shadows_[best].size)))
        {
            best     = free_shadows_[i];
            best_pos = i;
        }
    }
    if (best != UINT32_MAX)
    {
        free_shadows_.erase(free_shadows_.begin() + best_pos);
        return best;
    }
    // Round up so re-recorded lists with slightly different counts reuse the same buffers.
    uint64_t rounded = (size + 65535) & ~static_cast<uint64_t>(65535);
    Shadow   shadow;
    shadow.resource = CreateBuffer(device_,
                                   rounded,
                                   D3D12_HEAP_TYPE_DEFAULT,
                                   D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
                                   L"gfxrecon GPU RV translator shadow");
    if (shadow.resource == nullptr)
    {
        return UINT32_MAX;
    }
    shadow.size = rounded;
    shadows_.push_back(std::move(shadow));
    return static_cast<uint32_t>(shadows_.size() - 1);
}

bool Dx12GpuResourceValueTranslator::AcquireBuffers(GpuRvListState& state,
                                                    uint64_t        shadow_bytes,
                                                    uint32_t&       shadow_id,
                                                    uint32_t&       stats_id)
{
    shadow_id = AcquireShadow(shadow_bytes);
    stats_id  = AcquireStats();
    // Every pass of a recording reads the recording's one table.
    uint32_t table_id = (state.table_id != UINT32_MAX) ? state.table_id : AcquireTable();
    if ((shadow_id != UINT32_MAX) && (stats_id != UINT32_MAX) && (table_id != UINT32_MAX))
    {
        state.table_id = table_id;
        return true;
    }

    if (shadow_id != UINT32_MAX)
    {
        free_shadows_.push_back(shadow_id);
    }
    if (stats_id != UINT32_MAX)
    {
        free_stats_.push_back(stats_id);
    }
    if ((table_id != UINT32_MAX) && (state.table_id == UINT32_MAX))
    {
        free_tables_.push_back(table_id);
    }
    return false;
}

void Dx12GpuResourceValueTranslator::DispatchPass(ID3D12GraphicsCommandList* command_list,
                                                  const GpuRvListState&      state,
                                                  uint32_t                   count)
{
    command_list->SetComputeRootShaderResourceView(kTableRootParameter,
                                                   tables_[state.table_id].resource->GetGPUVirtualAddress());
    command_list->Dispatch((count + kThreadsPerGroup - 1) / kThreadsPerGroup, 1, 1);
}

void Dx12GpuResourceValueTranslator::DispatchPassIndirect(ID3D12GraphicsCommandList* command_list,
                                                          const GpuRvListState&      state,
                                                          ID3D12CommandSignature*    signature,
                                                          uint32_t                   max_commands,
                                                          ID3D12Resource*            arguments)
{
    command_list->SetComputeRootShaderResourceView(kTableRootParameter,
                                                   tables_[state.table_id].resource->GetGPUVirtualAddress());
    command_list->ExecuteIndirect(signature, max_commands, arguments, 0, nullptr, 0);
}

uint32_t Dx12GpuResourceValueTranslator::AcquireStats()
{
    if (!free_stats_.empty())
    {
        uint32_t id = free_stats_.back();
        free_stats_.pop_back();
        return id;
    }
    StatsSlot slot;
    slot.gpu      = CreateBuffer(device_,
                            kStatsBytes,
                            D3D12_HEAP_TYPE_DEFAULT,
                            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
                            L"gfxrecon GPU RV translator stats");
    slot.readback = CreateBuffer(device_,
                                 kStatsBytes,
                                 D3D12_HEAP_TYPE_READBACK,
                                 D3D12_RESOURCE_FLAG_NONE,
                                 L"gfxrecon GPU RV translator stats readback");
    if ((slot.gpu == nullptr) || (slot.readback == nullptr))
    {
        return UINT32_MAX;
    }
    if (FAILED(slot.readback->Map(0, nullptr, reinterpret_cast<void**>(&slot.mapped))))
    {
        return UINT32_MAX;
    }
    stats_.push_back(std::move(slot));
    return static_cast<uint32_t>(stats_.size() - 1);
}

void Dx12GpuResourceValueTranslator::ReadStats(StatsSlot& slot)
{
    if (slot.mapped == nullptr)
    {
        return;
    }
    uint32_t unmapped    = 0;
    uint32_t samples     = 0;
    uint32_t unknown_ids = 0;
    std::memcpy(&unmapped, slot.mapped, 4);
    std::memcpy(&samples, slot.mapped + 4, 4);
    std::memcpy(&unknown_ids, slot.mapped + 8, 4);

    const char* what = "";
    const char* unit = "";
    switch (slot.kind)
    {
        case PassKind::kTlas:
            what = "A TLAS build";
            unit = "descs";
            ++tlas_passes_read_;
            if (unmapped > 0)
            {
                ++tlas_passes_with_unmapped_;
                tlas_unmapped_total_ += unmapped;
            }
            break;
        case PassKind::kPointers:
        {
            what = "A TLAS build through a pointer array";
            unit = "descs";
            ++tlas_passes_read_;
            if (unmapped > 0)
            {
                ++tlas_passes_with_unmapped_;
                tlas_unmapped_total_ += unmapped;
            }

            uint32_t pointers_unmapped = 0;
            uint32_t pointer_samples   = 0;
            std::memcpy(&pointers_unmapped, slot.mapped + kPointerUnmappedOffset, 4);
            std::memcpy(&pointer_samples, slot.mapped + kPointerSamplesOffset, 4);
            if (pointers_unmapped > 0)
            {
                ++pointer_passes_with_unmapped_;
                pointer_unmapped_total_ += pointers_unmapped;
                if (unmapped_lines_logged_ < kMaxUnmappedLines)
                {
                    ++unmapped_lines_logged_;
                    pointer_samples = std::min(pointer_samples, kPointerStatsCapacity);
                    char line[512];
                    int  n = snprintf(line,
                                     sizeof(line),
                                     "GPU RV translator: A TLAS build through a pointer array (frame %" PRIu64
                                     ", block %" PRIu64 ") of %u pointers has %u pointers that map to no resource. "
                                      "They are left as captured and their descs are not translated. First:",
                                     slot.frame,
                                     slot.block,
                                     slot.count,
                                     pointers_unmapped);
                    for (uint32_t i = 0; (i < pointer_samples) && (n > 0) && (n < static_cast<int>(sizeof(line))); ++i)
                    {
                        uint32_t sample[4];
                        std::memcpy(sample, slot.mapped + kPointerSampleBase + i * 16, 16);
                        n += snprintf(line + n,
                                      sizeof(line) - n,
                                      " [%u: 0x%" PRIx64 "]",
                                      sample[0],
                                      (static_cast<uint64_t>(sample[3]) << 32) | sample[2]);
                    }
                    GFXRECON_LOG_WARNING("%s", line);
                }
            }
            break;
        }
        case PassKind::kRecords:
            what = "A DispatchRays";
            unit = "shader records";
            ++record_passes_read_;
            records_unknown_id_ += unknown_ids;
            if (unmapped > 0)
            {
                ++record_passes_with_unmapped_;
                record_unmapped_total_ += unmapped;
            }
            break;
        case PassKind::kIndirect:
        {
            what = "An ExecuteIndirect";
            unit = "commands";
            ++indirect_passes_read_;
            records_unknown_id_ += unknown_ids;

            uint32_t overflows  = 0;
            uint32_t bad_tables = 0;
            std::memcpy(&overflows, slot.mapped + 240, 4);
            std::memcpy(&bad_tables, slot.mapped + 244, 4);
            uint32_t pool_needed = 0;
            std::memcpy(&pool_needed, slot.mapped + 248, 4);
            max_pool_bytes_needed_ = std::max<uint64_t>(max_pool_bytes_needed_, pool_needed);
            indirect_bad_tables_ += bad_tables;
            if (bad_tables > 0)
            {
                GFXRECON_LOG_WARNING_ONCE(
                    "GPU RV translator: An indirect DispatchRays names a shader table with a size, stride or "
                    "alignment that is not handled (frame %" PRIu64 ", block %" PRIu64
                    "). Its records are translated in part or not at all.",
                    slot.frame,
                    slot.block);
            }
            if (overflows > 0)
            {
                indirect_pool_overflows_ += overflows;
                const uint64_t grown = std::min<uint64_t>(pool_bytes_ * 2, kMaxPoolBytes);
                if (grown != pool_bytes_)
                {
                    GFXRECON_LOG_ERROR("GPU RV translator: %u shader tables of an indirect DispatchRays (frame %" PRIu64
                                       ", block %" PRIu64 ") did not fit the %" PRIu64
                                       " MB shadow pool and were not translated. Later calls get %" PRIu64 " MB.",
                                       overflows,
                                       slot.frame,
                                       slot.block,
                                       pool_bytes_ >> 20,
                                       grown >> 20);
                }
                else
                {
                    GFXRECON_LOG_ERROR_ONCE("GPU RV translator: The shader tables of an indirect DispatchRays do not "
                                            "fit the largest shadow pool (%" PRIu64 " MB). They are not translated.",
                                            pool_bytes_ >> 20);
                }
                pool_bytes_ = grown;
            }
            if (unmapped > 0)
            {
                ++indirect_passes_with_unmapped_;
                indirect_unmapped_total_ += unmapped;
            }
            break;
        }
    }

    if ((unmapped > 0) && (unmapped_lines_logged_ < kMaxUnmappedLines))
    {
        ++unmapped_lines_logged_;
        char line[512];
        int  n  = snprintf(line,
                         sizeof(line),
                         "GPU RV translator: %s (frame %" PRIu64 ", block %" PRIu64
                         ") of %u %s has %u values that map to no resource. They are left as captured. First:",
                         what,
                         slot.frame,
                         slot.block,
                         slot.count,
                         unit,
                         unmapped);
        samples = std::min(samples, kStatsCapacity);
        for (uint32_t i = 0; (i < samples) && (n > 0) && (n < static_cast<int>(sizeof(line))); ++i)
        {
            uint32_t sample[4];
            std::memcpy(sample, slot.mapped + 16 + i * 16, 16);
            uint64_t address    = (static_cast<uint64_t>(sample[3]) << 32) | sample[2];
            uint32_t value_kind = (sample[1] >> 16) & 0xff;
            if ((slot.kind == PassKind::kTlas) || (slot.kind == PassKind::kPointers))
            {
                n += snprintf(line + n,
                              sizeof(line) - n,
                              " [%u: 0x%" PRIx64 " mask 0x%02x]",
                              sample[0],
                              address,
                              sample[1] >> 24);
            }
            else if (value_kind == kKindArgumentVa)
            {
                n += snprintf(line + n,
                              sizeof(line) - n,
                              " [command %u +%u VA 0x%" PRIx64 "]",
                              sample[0],
                              sample[1] & 0xffff,
                              address);
            }
            else if (value_kind == kKindTableStart)
            {
                n += snprintf(line + n,
                              sizeof(line) - n,
                              " [command %u table %u start 0x%" PRIx64 "]",
                              sample[0],
                              sample[1] >> 24,
                              address);
            }
            else
            {
                n += snprintf(line + n,
                              sizeof(line) - n,
                              " [table %u record %u +%u %s 0x%" PRIx64 "]",
                              sample[1] >> 24,
                              sample[0],
                              sample[1] & 0xffff,
                              (value_kind == kKindGpuVa) ? "VA" : "handle",
                              address);
            }
        }
        GFXRECON_LOG_WARNING("%s", line);
    }
    slot.last_use = {};
}

void Dx12GpuResourceValueTranslator::Reclaim()
{
    for (size_t i = 0; i < retired_tables_.size();)
    {
        if (FencePassed(tables_[retired_tables_[i]].last_use))
        {
            free_tables_.push_back(retired_tables_[i]);
            retired_tables_[i] = retired_tables_.back();
            retired_tables_.pop_back();
        }
        else
        {
            ++i;
        }
    }
    for (size_t i = 0; i < retired_shadows_.size();)
    {
        Shadow& s = shadows_[retired_shadows_[i]];
        if (FencePassed(s.last_use))
        {
            free_shadows_.push_back(retired_shadows_[i]);
            retired_shadows_[i] = retired_shadows_.back();
            retired_shadows_.pop_back();
        }
        else
        {
            ++i;
        }
    }
    for (size_t i = 0; i < retired_stats_.size();)
    {
        StatsSlot& s = stats_[retired_stats_[i]];
        if (FencePassed(s.last_use))
        {
            if (s.last_use.queue != nullptr)
            {
                ReadStats(s);
            }
            free_stats_.push_back(retired_stats_[i]);
            retired_stats_[i] = retired_stats_.back();
            retired_stats_.pop_back();
        }
        else
        {
            ++i;
        }
    }
}

void Dx12GpuResourceValueTranslator::RestoreListState(ID3D12GraphicsCommandList* command_list,
                                                      const GpuRvListState&      state)
{
    if (state.predication_buffer != nullptr)
    {
        command_list->SetPredication(state.predication_buffer, state.predication_offset, state.predication_op);
    }
    if (state.state_object != nullptr)
    {
        graphics::dx12::ID3D12GraphicsCommandList4ComPtr list4;
        if (SUCCEEDED(command_list->QueryInterface(IID_PPV_ARGS(&list4))))
        {
            list4->SetPipelineState1(state.state_object);
        }
    }
    else if (state.pipeline_state != nullptr)
    {
        command_list->SetPipelineState(state.pipeline_state);
    }
    if (state.compute_root_signature != nullptr)
    {
        command_list->SetComputeRootSignature(state.compute_root_signature);
        for (size_t i = 0; i < state.compute_root_parameters.size(); ++i)
        {
            const GpuRvRootParameter& p     = state.compute_root_parameters[i];
            UINT                      index = static_cast<UINT>(i);
            switch (p.kind)
            {
                case GpuRvRootParameter::kConstants:
                    command_list->SetComputeRoot32BitConstants(
                        index, static_cast<UINT>(p.constants.size()), p.constants.data(), 0);
                    break;
                case GpuRvRootParameter::kCbv:
                    command_list->SetComputeRootConstantBufferView(index, p.address);
                    break;
                case GpuRvRootParameter::kSrv:
                    command_list->SetComputeRootShaderResourceView(index, p.address);
                    break;
                case GpuRvRootParameter::kUav:
                    command_list->SetComputeRootUnorderedAccessView(index, p.address);
                    break;
                case GpuRvRootParameter::kTable:
                    command_list->SetComputeRootDescriptorTable(index, p.table);
                    break;
                default:
                    break;
            }
        }
    }
}

// Barrier plan, all on replay-owned buffers that start the submission in COMMON: the stats slot is zeroed by a copy
// (promoted to COPY_DEST), moved to UAV for the pass, then to COPY_SOURCE for the readback; the shadow is written by
// the pass (promoted to UAV) and moved to the state the consumer requires. The application's buffers are only read, in
// the state the consumer already requires. With legacy barriers the application's own barrier before the consumer
// already orders every earlier write ahead of the pass; a recording that uses enhanced barriers may have scoped that
// barrier to the consumer's stage, so the pass adds a full UAV barrier first.
void Dx12GpuResourceValueTranslator::BeginPass(ID3D12GraphicsCommandList* command_list,
                                               const GpuRvListState&      state,
                                               StatsSlot&                 stats)
{
    // The marker covers the whole pass, the statistics copies included. EndPass pops it.
    const char* marker = "gfxr rv: indirect";
    switch (stats.kind)
    {
        case PassKind::kTlas:
            marker = "gfxr rv: tlas";
            break;
        case PassKind::kPointers:
            marker = "gfxr rv: pointers";
            break;
        case PassKind::kRecords:
            marker = "gfxr rv: records";
            break;
        default:
            break;
    }
    PushMarker(command_list, marker);

    if (state.predication_buffer != nullptr)
    {
        // A predicate would skip the pass but the D3D12 docs do not list DXR commands as predicated, so suspend it.
        // RestoreListState sets it again, which reads the predicate value a second time.
        GFXRECON_LOG_WARNING_ONCE(
            "GPU RV translator: Predication was suspended around a translation pass (block %" PRIu64 ").", stats.block);
        command_list->SetPredication(nullptr, 0, D3D12_PREDICATION_OP_EQUAL_ZERO);
    }
    if (state.enhanced_barriers)
    {
        D3D12_RESOURCE_BARRIER all_uav{};
        all_uav.Type = D3D12_RESOURCE_BARRIER_TYPE_UAV;
        command_list->ResourceBarrier(1, &all_uav);
    }
    command_list->CopyBufferRegion(stats.gpu, 0, zero_, 0, kStatsBytes);
    D3D12_RESOURCE_BARRIER to_uav =
        Transition(stats.gpu, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    command_list->ResourceBarrier(1, &to_uav);
}

void Dx12GpuResourceValueTranslator::EndPass(ID3D12GraphicsCommandList* command_list,
                                             const GpuRvListState&      state,
                                             Shadow&                    shadow,
                                             D3D12_RESOURCE_STATES      shadow_state,
                                             StatsSlot&                 stats)
{
    D3D12_RESOURCE_BARRIER barriers[2] = {
        Transition(shadow.resource, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, shadow_state),
        Transition(stats.gpu, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE),
    };
    command_list->ResourceBarrier(2, barriers);
    command_list->CopyBufferRegion(stats.readback, 0, stats.gpu, 0, kStatsBytes);
    RestoreListState(command_list, state);
    PopMarker(command_list);
}

void Dx12GpuResourceValueTranslator::PushMarker(ID3D12GraphicsCommandList* command_list, const char* marker)
{
#ifdef GFXRECON_AGS_SUPPORT
    // Device creation turns ags_inject_markers off if AGS cannot create the device or lacks user markers, so each
    // marker checks it.
    if (options_.ags_inject_markers)
    {
        graphics::Dx12AgsMarkerInjector* injector = graphics::Dx12AgsMarkerInjector::Get();
        if (injector != nullptr)
        {
            injector->PushMarker(command_list, marker);
        }
    }
#else
    GFXRECON_UNREFERENCED_PARAMETER(command_list);
    GFXRECON_UNREFERENCED_PARAMETER(marker);
#endif
}

void Dx12GpuResourceValueTranslator::PopMarker(ID3D12GraphicsCommandList* command_list)
{
#ifdef GFXRECON_AGS_SUPPORT
    if (options_.ags_inject_markers)
    {
        graphics::Dx12AgsMarkerInjector* injector = graphics::Dx12AgsMarkerInjector::Get();
        if (injector != nullptr)
        {
            injector->PopMarker(command_list);
        }
    }
#else
    GFXRECON_UNREFERENCED_PARAMETER(command_list);
#endif
}

bool Dx12GpuResourceValueTranslator::TranslateInstanceDescs(ID3D12GraphicsCommandList* command_list,
                                                            D3D12CommandListInfo*      list_info,
                                                            D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC* desc,
                                                            uint64_t block_index,
                                                            uint64_t frame)
{
    if ((desc == nullptr) || (list_info == nullptr))
    {
        return false;
    }
    auto& inputs = desc->Inputs;
    if ((inputs.Type != D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL) || (inputs.NumDescs == 0) ||
        (inputs.InstanceDescs == 0))
    {
        return false;
    }
    GpuRvListState& state = list_info->gpu_rv;
    if (state.render_pass_depth > 0)
    {
        ++skipped_builds_in_render_pass_;
        GFXRECON_LOG_ERROR_ONCE(
            "GPU RV translator: A TLAS build inside a render pass cannot be translated (block %" PRIu64
            "). It replays untranslated.",
            block_index);
        return false;
    }
    if (inputs.NumDescs > kMaxElementsPerPass)
    {
        // TODO: Translate the descs with more than one Dispatch.
        ++skipped_builds_over_limit_;
        GFXRECON_LOG_ERROR_ONCE("GPU RV translator: A TLAS build of %u instance descs exceeds the %u that one pass can "
                                "translate (block %" PRIu64 "). It replays untranslated.",
                                inputs.NumDescs,
                                kMaxElementsPerPass,
                                block_index);
        return false;
    }
    if (!EnsureDevice(command_list))
    {
        return false;
    }
    if (inputs.DescsLayout == D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS)
    {
        return TranslateInstanceDescPointers(command_list, state, inputs, block_index, frame);
    }

    uint32_t shadow_id = UINT32_MAX;
    uint32_t stats_id  = UINT32_MAX;
    if (!AcquireBuffers(state, static_cast<uint64_t>(inputs.NumDescs) * kInstanceDescBytes, shadow_id, stats_id))
    {
        ++skipped_builds_no_buffer_;
        return false;
    }
    Shadow&    shadow = shadows_[shadow_id];
    StatsSlot& stats  = stats_[stats_id];
    stats.kind        = PassKind::kTlas;
    stats.block       = block_index;
    stats.frame       = frame;
    stats.count       = inputs.NumDescs;

    // Raw root SRVs need 16-byte alignment; instance descs are 16-byte aligned by the DXR spec, but keep the floor and
    // residue so an odd address still reads the right bytes.
    D3D12_GPU_VIRTUAL_ADDRESS src_base = inputs.InstanceDescs & ~static_cast<D3D12_GPU_VIRTUAL_ADDRESS>(15);
    TlasParams                params{};
    params.num_descs      = inputs.NumDescs;
    params.src_offset     = static_cast<uint32_t>(inputs.InstanceDescs - src_base);
    params.stats_capacity = kStatsCapacity;

    BeginPass(command_list, state, stats);
    command_list->SetComputeRootSignature(tlas_root_signature_);
    command_list->SetPipelineState(tlas_pipeline_);
    command_list->SetComputeRoot32BitConstants(0, sizeof(params) / sizeof(uint32_t), &params, 0);
    command_list->SetComputeRootShaderResourceView(1, src_base);
    command_list->SetComputeRootUnorderedAccessView(3, shadow.resource->GetGPUVirtualAddress());
    command_list->SetComputeRootUnorderedAccessView(4, stats.gpu->GetGPUVirtualAddress());
    DispatchPass(command_list, state, inputs.NumDescs);
    EndPass(command_list, state, shadow, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, stats);

    inputs.InstanceDescs = shadow.resource->GetGPUVirtualAddress();
    state.shadow_ids.push_back(shadow_id);
    state.stats_ids.push_back(stats_id);
    ++state.pass_count;
    ++tlas_passes_recorded_;
    descs_recorded_ += inputs.NumDescs;
    return true;
}

// The descs sit wherever the application's pointers say, so the pointer pass reads the pointers first: it writes a
// shadow pointer array that names a shadow desc per pointer, and an argument record per pointer that runs the TLAS
// shader on that one desc at its replay address. The build then reads the shadow pointer array in its own layout.
bool Dx12GpuResourceValueTranslator::TranslateInstanceDescPointers(
    ID3D12GraphicsCommandList*                            command_list,
    GpuRvListState&                                       state,
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS& inputs,
    uint64_t                                              block_index,
    uint64_t                                              frame)
{
    uint32_t descs_id = UINT32_MAX;
    uint32_t stats_id = UINT32_MAX;
    if (!AcquireBuffers(state, static_cast<uint64_t>(inputs.NumDescs) * kInstanceDescBytes, descs_id, stats_id))
    {
        ++skipped_builds_no_buffer_;
        return false;
    }
    uint32_t pointers_id  = AcquireShadow(static_cast<uint64_t>(inputs.NumDescs) * kPointerBytes);
    uint32_t tlas_args_id = AcquireShadow(static_cast<uint64_t>(inputs.NumDescs) * kTlasArgsStride);
    if ((pointers_id == UINT32_MAX) || (tlas_args_id == UINT32_MAX))
    {
        for (uint32_t id : { descs_id, pointers_id, tlas_args_id })
        {
            if (id != UINT32_MAX)
            {
                free_shadows_.push_back(id);
            }
        }
        free_stats_.push_back(stats_id);
        ++skipped_builds_no_buffer_;
        return false;
    }
    Shadow&    descs     = shadows_[descs_id];
    Shadow&    pointers  = shadows_[pointers_id];
    Shadow&    tlas_args = shadows_[tlas_args_id];
    StatsSlot& stats     = stats_[stats_id];
    stats.kind           = PassKind::kPointers;
    stats.block          = block_index;
    stats.frame          = frame;
    stats.count          = inputs.NumDescs;

    D3D12_GPU_VIRTUAL_ADDRESS src_base = inputs.InstanceDescs & ~static_cast<D3D12_GPU_VIRTUAL_ADDRESS>(15);
    D3D12_GPU_VIRTUAL_ADDRESS descs_va = descs.resource->GetGPUVirtualAddress();
    PointerParams             params{};
    params.num_pointers           = inputs.NumDescs;
    params.src_offset             = static_cast<uint32_t>(inputs.InstanceDescs - src_base);
    params.stats_capacity         = kStatsCapacity;
    params.pointer_stats_capacity = kPointerStatsCapacity;
    params.shadow_va_lo           = static_cast<uint32_t>(descs_va);
    params.shadow_va_hi           = static_cast<uint32_t>(descs_va >> 32);

    BeginPass(command_list, state, stats);
    command_list->SetComputeRootSignature(pointers_root_signature_);
    command_list->SetPipelineState(pointers_pipeline_);
    command_list->SetComputeRoot32BitConstants(0, sizeof(params) / sizeof(uint32_t), &params, 0);
    command_list->SetComputeRootShaderResourceView(1, src_base);
    command_list->SetComputeRootUnorderedAccessView(3, pointers.resource->GetGPUVirtualAddress());
    command_list->SetComputeRootUnorderedAccessView(4, stats.gpu->GetGPUVirtualAddress());
    command_list->SetComputeRootUnorderedAccessView(5, tlas_args.resource->GetGPUVirtualAddress());
    command_list->SetComputeRootUnorderedAccessView(6, descs_va);
    DispatchPass(command_list, state, inputs.NumDescs);

    // The desc shadow needs no barrier between the passes: the pointer pass zeroed the slots of the pointers it did not
    // translate, the TLAS pass writes the other slots, and nothing reads the shadow before EndPass.
    D3D12_RESOURCE_BARRIER after_pointers[3]{};
    after_pointers[0] =
        Transition(tlas_args.resource, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT);
    after_pointers[1] = Transition(
        pointers.resource, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    after_pointers[2].Type          = D3D12_RESOURCE_BARRIER_TYPE_UAV;
    after_pointers[2].UAV.pResource = stats.gpu;
    command_list->ResourceBarrier(3, after_pointers);

    command_list->SetComputeRootSignature(tlas_root_signature_);
    command_list->SetPipelineState(tlas_pipeline_);
    command_list->SetComputeRootUnorderedAccessView(3, descs_va);
    command_list->SetComputeRootUnorderedAccessView(4, stats.gpu->GetGPUVirtualAddress());
    DispatchPassIndirect(command_list, state, pointers_signature_, inputs.NumDescs, tlas_args.resource);
    EndPass(command_list, state, descs, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, stats);

    inputs.InstanceDescs = pointers.resource->GetGPUVirtualAddress();
    state.shadow_ids.push_back(descs_id);
    state.shadow_ids.push_back(pointers_id);
    state.shadow_ids.push_back(tlas_args_id);
    state.stats_ids.push_back(stats_id);
    ++state.pass_count;
    ++tlas_passes_recorded_;
    ++pointer_passes_recorded_;
    descs_recorded_ += inputs.NumDescs;
    return true;
}

bool Dx12GpuResourceValueTranslator::TranslateDispatchRays(ID3D12GraphicsCommandList* command_list,
                                                           D3D12CommandListInfo*      list_info,
                                                           D3D12_DISPATCH_RAYS_DESC*  desc,
                                                           uint64_t                   block_index,
                                                           uint64_t                   frame)
{
    if ((desc == nullptr) || (list_info == nullptr))
    {
        return false;
    }
    if ((desc->Width == 0) || (desc->Height == 0) || (desc->Depth == 0))
    {
        return false;
    }
    GpuRvListState& state = list_info->gpu_rv;
    if (list_info->create_list_type == D3D12_COMMAND_LIST_TYPE_BUNDLE)
    {
        ++skipped_dispatches_in_bundles_;
        GFXRECON_LOG_ERROR_ONCE("GPU RV translator: A DispatchRays inside a bundle cannot be translated (block %" PRIu64
                                "). It replays untranslated.",
                                block_index);
        return false;
    }
    if (state.render_pass_depth > 0)
    {
        ++skipped_dispatches_in_render_pass_;
        GFXRECON_LOG_ERROR_ONCE(
            "GPU RV translator: A DispatchRays inside a render pass cannot be translated (block %" PRIu64
            "). It replays untranslated.",
            block_index);
        return false;
    }

    struct ShaderTable
    {
        D3D12_GPU_VIRTUAL_ADDRESS* start;
        uint64_t                   size;
        uint64_t                   stride;
        uint64_t                   dst_offset;
        uint32_t                   records;
        uint32_t                   record_bytes;
    };
    // A ray generation table is one record of the table's size.
    ShaderTable shader_tables[4] = {
        { &desc->RayGenerationShaderRecord.StartAddress, desc->RayGenerationShaderRecord.SizeInBytes, 0, 0, 0, 0 },
        { &desc->MissShaderTable.StartAddress,
          desc->MissShaderTable.SizeInBytes,
          desc->MissShaderTable.StrideInBytes,
          0,
          0,
          0 },
        { &desc->HitGroupTable.StartAddress,
          desc->HitGroupTable.SizeInBytes,
          desc->HitGroupTable.StrideInBytes,
          0,
          0,
          0 },
        { &desc->CallableShaderTable.StartAddress,
          desc->CallableShaderTable.SizeInBytes,
          desc->CallableShaderTable.StrideInBytes,
          0,
          0,
          0 },
    };

    // The shader tables are packed into one shadow, each at the alignment D3D12 requires of a shader table.
    uint64_t total_bytes   = 0;
    uint32_t total_records = 0;
    for (auto& t : shader_tables)
    {
        if ((*t.start == 0) || (t.size == 0))
        {
            continue;
        }
        // A zero stride means one record of the table's size, which the CPU translator assumes too.
        uint64_t record_bytes = (t.stride != 0) ? t.stride : t.size;
        if (((*t.start % D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT) != 0) || ((record_bytes % 4) != 0) ||
            (record_bytes < D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES) || ((total_bytes + t.size) > UINT32_MAX) ||
            ((t.size / record_bytes) > kMaxElementsPerPass))
        {
            ++skipped_dispatches_bad_tables_;
            GFXRECON_LOG_ERROR_ONCE(
                "GPU RV translator: A DispatchRays names a shader table that cannot be translated (start 0x%" PRIx64
                ", size %" PRIu64 ", stride %" PRIu64 ", block %" PRIu64 "). It replays untranslated.",
                *t.start,
                t.size,
                t.stride,
                block_index);
            return false;
        }
        if ((t.size % record_bytes) != 0)
        {
            // D3D12 requires the size to be a multiple of the stride. As the CPU translator does, translate the whole
            // records.
            GFXRECON_LOG_WARNING_ONCE("GPU RV translator: A DispatchRays shader table's size (%" PRIu64
                                      ") is not a multiple of its stride (%" PRIu64
                                      "). Only its whole records are translated.",
                                      t.size,
                                      t.stride);
        }
        t.records      = static_cast<uint32_t>(t.size / record_bytes);
        t.record_bytes = static_cast<uint32_t>(record_bytes);
        t.dst_offset   = total_bytes;
        total_bytes += (t.size + D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT - 1) &
                       ~static_cast<uint64_t>(D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT - 1);
        total_records += t.records;
    }
    if (total_records == 0)
    {
        return false;
    }
    if (!EnsureDevice(command_list))
    {
        return false;
    }

    uint32_t shadow_id = UINT32_MAX;
    uint32_t stats_id  = UINT32_MAX;
    if (!AcquireBuffers(state, total_bytes, shadow_id, stats_id))
    {
        ++skipped_dispatches_no_buffer_;
        return false;
    }
    Shadow&    shadow = shadows_[shadow_id];
    StatsSlot& stats  = stats_[stats_id];
    stats.kind        = PassKind::kRecords;
    stats.block       = block_index;
    stats.frame       = frame;
    stats.count       = total_records;

    BeginPass(command_list, state, stats);
    command_list->SetComputeRootSignature(records_root_signature_);
    command_list->SetPipelineState(records_pipeline_);
    command_list->SetComputeRootUnorderedAccessView(3, shadow.resource->GetGPUVirtualAddress());
    command_list->SetComputeRootUnorderedAccessView(4, stats.gpu->GetGPUVirtualAddress());
    for (uint32_t i = 0; i < 4; ++i)
    {
        const ShaderTable& t = shader_tables[i];
        if (t.records == 0)
        {
            continue;
        }
        D3D12_GPU_VIRTUAL_ADDRESS src_base = *t.start & ~static_cast<D3D12_GPU_VIRTUAL_ADDRESS>(15);
        RecordParams              params{};
        params.num_records        = t.records;
        params.record_bytes       = t.record_bytes;
        params.src_offset         = static_cast<uint32_t>(*t.start - src_base);
        params.dst_offset         = static_cast<uint32_t>(t.dst_offset);
        params.record_data_offset = kRecordDataOffset;
        params.shader_table       = i;
        params.stats_capacity     = kStatsCapacity;
        command_list->SetComputeRoot32BitConstants(0, sizeof(params) / sizeof(uint32_t), &params, 0);
        command_list->SetComputeRootShaderResourceView(1, src_base);
        DispatchPass(command_list, state, t.records);
    }
    EndPass(command_list, state, shadow, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, stats);

    D3D12_GPU_VIRTUAL_ADDRESS shadow_base = shadow.resource->GetGPUVirtualAddress();
    for (auto& t : shader_tables)
    {
        if (t.records != 0)
        {
            *t.start = shadow_base + t.dst_offset;
        }
    }
    state.shadow_ids.push_back(shadow_id);
    state.stats_ids.push_back(stats_id);
    ++state.pass_count;
    ++record_passes_recorded_;
    records_recorded_ += total_records;
    return true;
}

// The application's argument or count buffer must be readable by the pass. Its state at this point is what this
// recording transitioned it to, or COMMON: buffers start every ExecuteCommandLists in COMMON, and an upload heap reads
// as GENERIC_READ. A transition recorded earlier in the same submission by another command list is the one case this
// cannot see, and it is reported once.
Dx12GpuResourceValueTranslator::ReadAccess
Dx12GpuResourceValueTranslator::BeginRead(ID3D12GraphicsCommandList*  command_list,
                                          const D3D12CommandListInfo* list_info,
                                          ID3D12Resource*             resource,
                                          format::HandleId            resource_id)
{
    ReadAccess access;
    access.resource = resource;
    if (resource == nullptr)
    {
        return access;
    }
    auto iter = list_info->pending_resource_states.find(resource_id);
    if ((iter != list_info->pending_resource_states.end()) && !iter->second.empty())
    {
        access.state = iter->second.back().transition.StateAfter;
    }
    else
    {
        D3D12_HEAP_PROPERTIES props{};
        D3D12_HEAP_FLAGS      flags{};
        if (SUCCEEDED(resource->GetHeapProperties(&props, &flags)) && (props.Type == D3D12_HEAP_TYPE_UPLOAD))
        {
            access.state = D3D12_RESOURCE_STATE_GENERIC_READ;
        }
        else
        {
            access.state = D3D12_RESOURCE_STATE_COMMON;
            if (!assumed_common_reported_)
            {
                assumed_common_reported_ = true;
                GFXRECON_LOG_WARNING(
                    "GPU RV translator: An ExecuteIndirect argument or count buffer has no transition in "
                    "its command list, so the pass reads it in the COMMON state. That is wrong only "
                    "if an earlier command list of the same submission left the buffer in another "
                    "state.");
            }
        }
    }
    const bool readable = (access.state == D3D12_RESOURCE_STATE_COMMON) ||
                          ((access.state & D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE) != 0);
    if (!readable)
    {
        D3D12_RESOURCE_BARRIER barrier =
            Transition(resource, access.state, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
        command_list->ResourceBarrier(1, &barrier);
        access.transitioned = true;
    }
    return access;
}

void Dx12GpuResourceValueTranslator::EndRead(ID3D12GraphicsCommandList* command_list, const ReadAccess& access)
{
    if (access.transitioned)
    {
        D3D12_RESOURCE_BARRIER barrier =
            Transition(access.resource, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, access.state);
        command_list->ResourceBarrier(1, &barrier);
    }
}

bool Dx12GpuResourceValueTranslator::TranslateExecuteIndirect(ID3D12GraphicsCommandList*       command_list,
                                                              D3D12CommandListInfo*            list_info,
                                                              const D3D12CommandSignatureInfo* signature_info,
                                                              UINT                             max_command_count,
                                                              ID3D12Resource*                  argument_buffer,
                                                              format::HandleId                 argument_buffer_id,
                                                              UINT64                           argument_buffer_offset,
                                                              ID3D12Resource*                  count_buffer,
                                                              format::HandleId                 count_buffer_id,
                                                              UINT64                           count_buffer_offset,
                                                              uint64_t                         block_index,
                                                              uint64_t                         frame,
                                                              ID3D12Resource**                 shadow_arguments)
{
    if ((list_info == nullptr) || (signature_info == nullptr) || (argument_buffer == nullptr) ||
        (max_command_count == 0) || (shadow_arguments == nullptr))
    {
        return false;
    }
    if (signature_info->resource_value_infos.empty())
    {
        return false;
    }

    // The signature's GPU VAs (vertex and index buffer views, root views) go to the pass as root constants, and a
    // DISPATCH_RAYS desc by its offset. A signature with more of them, with another kind of address argument, or with
    // a size the pass cannot step replays untranslated.
    const uint32_t stride     = signature_info->byte_stride;
    const uint64_t args_bytes = static_cast<uint64_t>(max_command_count) * stride;
    uint32_t       va_count   = 0;
    bool unsupported  = ((stride % 4) != 0) || (max_command_count > kMaxElementsPerPass) || (args_bytes > UINT32_MAX);
    bool desc_present = false;
    uint64_t       desc_offset = 0;
    IndirectParams params{};
    for (const ResourceValueInfo& value : signature_info->resource_value_infos)
    {
        if ((value.type == ResourceValueType::kGpuVirtualAddress) &&
            (value.size == sizeof(D3D12_GPU_VIRTUAL_ADDRESS)) && ((value.offset + value.size) <= stride) &&
            (va_count < kMaxIndirectVas))
        {
            params.va_offsets[va_count++] = static_cast<uint32_t>(value.offset);
        }
        else if ((value.type == ResourceValueType::kIndirectArgumentDispatchRays) && !desc_present &&
                 ((value.offset + sizeof(D3D12_DISPATCH_RAYS_DESC)) <= stride))
        {
            desc_present = true;
            desc_offset  = value.offset;
        }
        else
        {
            unsupported = true;
        }
    }
    if (unsupported)
    {
        ++skipped_indirect_unsupported_;
        GFXRECON_LOG_ERROR_ONCE(
            "GPU RV translator: An ExecuteIndirect cannot be translated (block %" PRIu64
            "): its command signature has more than %u GPU addresses or an argument kind that is not handled, or "
            "its stride (%u) or command count (%u) is not handled. It replays untranslated.",
            block_index,
            kMaxIndirectVas,
            stride,
            max_command_count);
        return false;
    }
    GpuRvListState& state = list_info->gpu_rv;
    if (list_info->create_list_type == D3D12_COMMAND_LIST_TYPE_BUNDLE)
    {
        ++skipped_indirect_in_bundles_;
        GFXRECON_LOG_ERROR_ONCE(
            "GPU RV translator: An ExecuteIndirect with address arguments inside a bundle cannot be translated "
            "(block %" PRIu64 "). It replays untranslated.",
            block_index);
        return false;
    }
    if (state.render_pass_depth > 0)
    {
        ++skipped_indirect_in_render_pass_;
        GFXRECON_LOG_ERROR_ONCE(
            "GPU RV translator: An ExecuteIndirect with address arguments inside a render pass cannot be translated "
            "(block %" PRIu64 "). It replays untranslated.",
            block_index);
        return false;
    }
    if (!EnsureDevice(command_list))
    {
        return false;
    }

    uint32_t args_id  = UINT32_MAX;
    uint32_t stats_id = UINT32_MAX;
    if (!AcquireBuffers(state, args_bytes, args_id, stats_id))
    {
        ++skipped_indirect_no_buffer_;
        return false;
    }
    // The argument records of the records pass and the shadow pool exist only for a DISPATCH_RAYS desc. Without one
    // their root parameters name the argument shadow, and the pass does not touch them.
    uint32_t record_args_id = UINT32_MAX;
    uint32_t pool_id        = UINT32_MAX;
    if (desc_present)
    {
        record_args_id = AcquireShadow(static_cast<uint64_t>(max_command_count) * 4 * kRecordArgsStride);
        pool_id        = AcquireShadow(pool_bytes_);
        if ((record_args_id == UINT32_MAX) || (pool_id == UINT32_MAX))
        {
            for (uint32_t id : { args_id, record_args_id, pool_id })
            {
                if (id != UINT32_MAX)
                {
                    free_shadows_.push_back(id);
                }
            }
            free_stats_.push_back(stats_id);
            ++skipped_indirect_no_buffer_;
            return false;
        }
    }
    Shadow&    args        = shadows_[args_id];
    Shadow&    record_args = desc_present ? shadows_[record_args_id] : args;
    Shadow&    pool        = desc_present ? shadows_[pool_id] : args;
    StatsSlot& stats       = stats_[stats_id];
    stats.kind             = PassKind::kIndirect;
    stats.block            = block_index;
    stats.frame            = frame;
    stats.count            = max_command_count;

    // Without a count buffer the count view names the argument buffer, and the pass does not read it.
    D3D12_GPU_VIRTUAL_ADDRESS arg_va   = argument_buffer->GetGPUVirtualAddress() + argument_buffer_offset;
    D3D12_GPU_VIRTUAL_ADDRESS arg_base = arg_va & ~static_cast<D3D12_GPU_VIRTUAL_ADDRESS>(15);
    D3D12_GPU_VIRTUAL_ADDRESS count_va =
        (count_buffer != nullptr) ? (count_buffer->GetGPUVirtualAddress() + count_buffer_offset) : arg_base;
    D3D12_GPU_VIRTUAL_ADDRESS count_base = count_va & ~static_cast<D3D12_GPU_VIRTUAL_ADDRESS>(15);
    D3D12_GPU_VIRTUAL_ADDRESS pool_va    = pool.resource->GetGPUVirtualAddress();

    params.max_commands       = max_command_count;
    params.stride             = stride;
    params.arg_offset         = static_cast<uint32_t>(arg_va - arg_base);
    params.desc_offset        = static_cast<uint32_t>(desc_offset);
    params.count_present      = (count_buffer != nullptr) ? 1 : 0;
    params.count_offset       = static_cast<uint32_t>(count_va - count_base);
    params.pool_bytes         = desc_present ? static_cast<uint32_t>(pool.size) : 0;
    params.pool_va_lo         = static_cast<uint32_t>(pool_va);
    params.pool_va_hi         = static_cast<uint32_t>(pool_va >> 32);
    params.stats_capacity     = kStatsCapacity;
    params.record_data_offset = kRecordDataOffset;
    params.desc_present       = desc_present ? 1 : 0;
    params.va_count           = va_count;

    BeginPass(command_list, state, stats);
    ReadAccess arg_access   = BeginRead(command_list, list_info, argument_buffer, argument_buffer_id);
    ReadAccess count_access = ((count_buffer != nullptr) && (count_buffer != argument_buffer))
                                  ? BeginRead(command_list, list_info, count_buffer, count_buffer_id)
                                  : ReadAccess{};
    if (desc_present)
    {
        // Set the pool cursor to its start value, which promotes the pool to COPY_DEST. Both passes write the pool.
        command_list->CopyBufferRegion(pool.resource, 0, zero_, kPoolInitOffset, 16);
        D3D12_RESOURCE_BARRIER pool_to_uav =
            Transition(pool.resource, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        command_list->ResourceBarrier(1, &pool_to_uav);
    }

    command_list->SetComputeRootSignature(indirect_root_signature_);
    command_list->SetPipelineState(indirect_pipeline_);
    command_list->SetComputeRoot32BitConstants(0, sizeof(params) / sizeof(uint32_t), &params, 0);
    command_list->SetComputeRootShaderResourceView(1, arg_base);
    command_list->SetComputeRootShaderResourceView(3, count_base);
    command_list->SetComputeRootUnorderedAccessView(4, args.resource->GetGPUVirtualAddress());
    command_list->SetComputeRootUnorderedAccessView(5, stats.gpu->GetGPUVirtualAddress());
    command_list->SetComputeRootUnorderedAccessView(6, record_args.resource->GetGPUVirtualAddress());
    command_list->SetComputeRootUnorderedAccessView(7, pool_va);
    DispatchPass(command_list, state, max_command_count);

    if (desc_present)
    {
        D3D12_RESOURCE_BARRIER after_first[3]{};
        after_first[0] = Transition(
            record_args.resource, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT);
        after_first[1].Type          = D3D12_RESOURCE_BARRIER_TYPE_UAV;
        after_first[1].UAV.pResource = pool.resource;
        after_first[2].Type          = D3D12_RESOURCE_BARRIER_TYPE_UAV;
        after_first[2].UAV.pResource = stats.gpu;
        command_list->ResourceBarrier(3, after_first);

        // One command per shader table of each command, with the application's shader table as its source.
        command_list->SetComputeRootSignature(records_root_signature_);
        command_list->SetPipelineState(records_pipeline_);
        command_list->SetComputeRootUnorderedAccessView(3, pool_va);
        command_list->SetComputeRootUnorderedAccessView(4, stats.gpu->GetGPUVirtualAddress());
        DispatchPassIndirect(command_list, state, records_signature_, max_command_count * 4, record_args.resource);

        D3D12_RESOURCE_BARRIER pool_done = Transition(
            pool.resource, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
        command_list->ResourceBarrier(1, &pool_done);
    }
    EndRead(command_list, count_access);
    EndRead(command_list, arg_access);
    EndPass(command_list, state, args, D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT, stats);

    *shadow_arguments = args.resource;
    state.shadow_ids.push_back(args_id);
    if (desc_present)
    {
        state.shadow_ids.push_back(record_args_id);
        state.shadow_ids.push_back(pool_id);
        ++indirect_passes_with_desc_;
    }
    state.stats_ids.push_back(stats_id);
    ++state.pass_count;
    ++indirect_passes_recorded_;
    indirect_commands_recorded_ += max_command_count;
    indirect_addresses_recorded_ += static_cast<uint64_t>(max_command_count) * va_count;
    return true;
}

void Dx12GpuResourceValueTranslator::PreExecuteCommandLists(ID3D12CommandQueue*                       queue,
                                                            const std::vector<D3D12CommandListInfo*>& lists)
{
    GFXRECON_UNREFERENCED_PARAMETER(queue);

    if (device_ == nullptr)
    {
        return;
    }
    Reclaim();
    bool any = false;
    for (auto* l : lists)
    {
        any = any || ((l != nullptr) && (l->gpu_rv.pass_count > 0));
    }
    if (!any)
    {
        return;
    }

    // The tables are written before the application's lists are submitted, and hold the maps as they stand now.
    if ((ranges_version_ == 0) || (ranges_map_version_ != gpu_va_map_.Version()))
    {
        BuildVaRanges();
    }
    if ((record_data_version_ == 0) || (record_data_shader_version_ != shader_id_map_.Version()) ||
        (record_data_heap_version_ != descriptor_map_.Version()) || (record_data_layout_version_ != layout_version_))
    {
        BuildRecordData();
    }
    for (auto* l : lists)
    {
        if ((l != nullptr) && (l->gpu_rv.table_id != UINT32_MAX))
        {
            FillTable(tables_[l->gpu_rv.table_id]);
        }
    }
}

void Dx12GpuResourceValueTranslator::PostExecuteCommandLists(ID3D12CommandQueue*                       queue,
                                                             const std::vector<D3D12CommandListInfo*>& lists)
{
    if (device_ == nullptr)
    {
        return;
    }
    bool any = false;
    for (auto* l : lists)
    {
        any = any || ((l != nullptr) && (l->gpu_rv.pass_count > 0));
    }
    if (!any)
    {
        return;
    }
    QueueState& state = EnsureQueue(queue);
    if (state.fence == nullptr)
    {
        return;
    }
    ++state.fence_value;
    queue->Signal(state.fence, state.fence_value);
    FencePoint point{ queue, state.fence_value };
    for (auto* l : lists)
    {
        if (l == nullptr)
        {
            continue;
        }
        for (uint32_t id : l->gpu_rv.shadow_ids)
        {
            shadows_[id].last_use = point;
        }
        for (uint32_t id : l->gpu_rv.stats_ids)
        {
            stats_[id].last_use = point;
        }
        if (l->gpu_rv.table_id != UINT32_MAX)
        {
            tables_[l->gpu_rv.table_id].last_use = point;
        }
    }
}

void Dx12GpuResourceValueTranslator::CommandListReset(D3D12CommandListInfo* list_info)
{
    if (list_info == nullptr)
    {
        return;
    }
    GpuRvListState& state = list_info->gpu_rv;
    for (uint32_t id : state.shadow_ids)
    {
        retired_shadows_.push_back(id);
    }
    for (uint32_t id : state.stats_ids)
    {
        retired_stats_.push_back(id);
    }
    if (state.table_id != UINT32_MAX)
    {
        retired_tables_.push_back(state.table_id);
    }
    state.shadow_ids.clear();
    state.stats_ids.clear();
    state.table_id   = UINT32_MAX;
    state.pass_count = 0;
}

void Dx12GpuResourceValueTranslator::Report()
{
    if (device_ == nullptr)
    {
        return;
    }
    // A capture can end with a queue blocked on a fence that is never signaled, so the waits are bounded, as replay's
    // own wait at exit is, and the report covers the passes that completed.
    const DWORD kWaitMilliseconds = 2000;
    bool        timed_out         = false;
    uint64_t    unread_passes     = 0;
    auto        wait              = [&](const FencePoint& point) {
        if (timed_out)
        {
            return FencePassed(point);
        }
        timed_out = !WaitFence(point, kWaitMilliseconds);
        return !timed_out;
    };
    for (uint32_t id : retired_stats_)
    {
        wait(stats_[id].last_use);
    }
    Reclaim();
    // Slots still owned by recordings that were never reset: read what completed.
    for (auto& slot : stats_)
    {
        if (slot.last_use.queue != nullptr)
        {
            if (wait(slot.last_use))
            {
                ReadStats(slot);
            }
            else
            {
                ++unread_passes;
            }
        }
    }
    if (unread_passes > 0)
    {
        GFXRECON_LOG_WARNING("GPU RV translator: The report omits %" PRIu64
                             " passes whose command lists had not completed when replay ended.",
                             unread_passes);
    }
    GFXRECON_LOG_INFO("GPU RV translator: Translated %" PRIu64 " TLAS builds (%" PRIu64 " instance descs, %" PRIu64
                      " builds through pointer arrays). %" PRIu64 " of %" PRIu64
                      " builds read back had addresses that map to no resource (%" PRIu64 " addresses) and %" PRIu64
                      " had pointers that map to no resource (%" PRIu64 " pointers). Untranslated: %" PRIu64
                      " builds inside render passes, %" PRIu64 " builds above the dispatch limit, %" PRIu64
                      " builds without a buffer.",
                      tlas_passes_recorded_,
                      descs_recorded_,
                      pointer_passes_recorded_,
                      tlas_passes_with_unmapped_,
                      tlas_passes_read_,
                      tlas_unmapped_total_,
                      pointer_passes_with_unmapped_,
                      pointer_unmapped_total_,
                      skipped_builds_in_render_pass_,
                      skipped_builds_over_limit_,
                      skipped_builds_no_buffer_);
    GFXRECON_LOG_INFO(
        "GPU RV translator: Translated %" PRIu64 " DispatchRays (%" PRIu64 " shader records, %" PRIu64
        " of them copied as captured because their identifier is not in the shader identifier map). %" PRIu64
        " of %" PRIu64 " dispatches read back had values that map to no resource (%" PRIu64
        " values). Untranslated: %" PRIu64 " dispatches inside render passes, %" PRIu64
        " dispatches in bundles, %" PRIu64 " dispatches with a shader table that cannot be translated, %" PRIu64
        " dispatches without a buffer.",
        record_passes_recorded_,
        records_recorded_,
        records_unknown_id_,
        record_passes_with_unmapped_,
        record_passes_read_,
        record_unmapped_total_,
        skipped_dispatches_in_render_pass_,
        skipped_dispatches_in_bundles_,
        skipped_dispatches_bad_tables_,
        skipped_dispatches_no_buffer_);
    GFXRECON_LOG_INFO(
        "GPU RV translator: Translated %" PRIu64 " ExecuteIndirect calls (up to %" PRIu64 " commands and %" PRIu64
        " argument addresses). %" PRIu64 " of %" PRIu64 " calls read back had values that map to no resource (%" PRIu64
        " values). Untranslated: %" PRIu64 " calls inside render passes, %" PRIu64 " calls in bundles, %" PRIu64
        " calls with a command signature or size that is not handled, %" PRIu64 " calls without a buffer.",
        indirect_passes_recorded_,
        indirect_commands_recorded_,
        indirect_addresses_recorded_,
        indirect_passes_with_unmapped_,
        indirect_passes_read_,
        indirect_unmapped_total_,
        skipped_indirect_in_render_pass_,
        skipped_indirect_in_bundles_,
        skipped_indirect_unsupported_,
        skipped_indirect_no_buffer_);
    GFXRECON_LOG_INFO("GPU RV translator: %" PRIu64 " of the ExecuteIndirect calls had a DispatchRays desc. %" PRIu64
                      " of their shader tables did not fit the shadow pool and %" PRIu64
                      " had a size, stride or alignment that is not handled. The most one call needed of its shadow "
                      "pool: %" PRIu64 " of %" PRIu64 " bytes.",
                      indirect_passes_with_desc_,
                      indirect_pool_overflows_,
                      indirect_bad_tables_,
                      max_pool_bytes_needed_,
                      pool_bytes_);
    GFXRECON_LOG_INFO("GPU RV translator: Largest GPU VA map: %zu of %u ranges. Largest record data: %" PRIu64
                      " of %u bytes. Tables written at submission: %" PRIu64 " (%" PRIu64
                      " already current). Waits for a resubmitted command list: %" PRIu64
                      ". Buffers created: %zu tables, %.1f MB in default heaps, %.1f MB in upload and readback heaps.",
                      max_ranges_,
                      kMaxRanges,
                      max_record_data_bytes_,
                      kRecordDataBytes,
                      table_copies_,
                      table_copy_skips_,
                      resubmit_waits_,
                      tables_.size(),
                      default_heap_bytes_ / (1024.0 * 1024.0),
                      cpu_heap_bytes_ / (1024.0 * 1024.0));
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
