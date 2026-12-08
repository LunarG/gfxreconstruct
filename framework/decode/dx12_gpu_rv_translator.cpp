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
#include "util/logging.h"

#include <algorithm>
#include <cinttypes>
#include <cstdio>
#include <cstring>

#if defined(GFXRECON_GPU_RV_TRANSLATION)
#include "dx12_gpu_rv_tlas_cs.h"
#endif

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{
// A table buffer is a 16-byte header followed by the VA ranges. dx12_gpu_rv_translator.hlsl describes the layout.
constexpr uint32_t kTableHeader        = 16;
constexpr uint32_t kMaxRanges          = 1 << 14;
constexpr uint32_t kRangeBytes         = 32;
constexpr uint32_t kTableBytes         = kTableHeader + kMaxRanges * kRangeBytes;
constexpr uint32_t kTableRootParameter = 2;
constexpr uint32_t kStatsBytes         = 256;
constexpr uint32_t kStatsCapacity      = 8;
constexpr uint32_t kThreadsPerGroup    = 64;
constexpr uint32_t kMaxUnmappedLines   = 64;
constexpr uint64_t kInstanceDescBytes  = sizeof(D3D12_RAYTRACING_INSTANCE_DESC);
constexpr uint32_t kZeroBytes          = 256;
constexpr uint32_t kMaxElementsPerPass = D3D12_CS_DISPATCH_MAX_THREAD_GROUPS_PER_DIMENSION * kThreadsPerGroup;

struct TlasParams
{
    uint32_t num_descs;
    uint32_t src_offset;
    uint32_t stats_capacity;
};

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
    std::function<uint64_t()>                         get_current_block_index_func,
    std::function<uint64_t()>                         get_current_frame_func) :
    Dx12ResourceValueTranslator(get_object_info_func),
    gpu_va_map_(gpu_va_map), get_current_block_index_func_(get_current_block_index_func),
    get_current_frame_func_(get_current_frame_func)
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

    if (tlas_root_signature_ == nullptr)
    {
        return false;
    }

    tlas_pipeline_ = CreateComputePipeline(
        device, tlas_root_signature_, g_dx12_gpu_rv_tlas_cs, sizeof(g_dx12_gpu_rv_tlas_cs), "tlas");
    if (tlas_pipeline_ == nullptr)
    {
        return false;
    }

    // The stats clear source is an upload buffer that the CPU zeroes, so the clear does not depend on the initial
    // contents of a new buffer.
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
    zero_->Unmap(0, nullptr);
    fence_event_ = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (fence_event_ == nullptr)
    {
        GFXRECON_LOG_ERROR("GPU RV translator: Failed to create the fence event.");
        return false;
    }

    device_ = device;
    failed_ = false;
    GFXRECON_LOG_INFO("GPU RV translator: Ready (table buffers of %u VA ranges).", kMaxRanges);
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

// Write the current ranges into a submitted recording's table. The passes of the recording bound this buffer when they
// were recorded, and they execute after this returns.
void Dx12GpuResourceValueTranslator::FillTable(Table& table)
{
    static_assert(sizeof(Range) == kRangeBytes, "Range must match the table layout in dx12_gpu_rv_translator.hlsl.");

    if (table.ranges_version == ranges_version_)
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

    uint32_t count = static_cast<uint32_t>(std::min<size_t>(ranges_.size(), kMaxRanges));
    std::memcpy(table.mapped, &count, sizeof(count));
    std::memcpy(table.mapped + kTableHeader, ranges_.data(), static_cast<size_t>(count) * kRangeBytes);
    table.ranges_version = ranges_version_;
    ++table_copies_;
}

uint32_t Dx12GpuResourceValueTranslator::AcquireTable()
{
    // Prefer the table written last: it is the most likely to still be current when the recording is submitted.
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
    uint32_t unmapped = 0;
    uint32_t samples  = 0;
    std::memcpy(&unmapped, slot.mapped, 4);
    std::memcpy(&samples, slot.mapped + 4, 4);

    ++tlas_passes_read_;
    if (unmapped > 0)
    {
        ++tlas_passes_with_unmapped_;
        tlas_unmapped_total_ += unmapped;
        if (unmapped_lines_logged_ < kMaxUnmappedLines)
        {
            ++unmapped_lines_logged_;
            char line[512];
            int  n  = snprintf(line,
                             sizeof(line),
                             "GPU RV translator: A TLAS build (frame %" PRIu64 ", block %" PRIu64
                             ") of %u descs has %u values that map to no resource. They are left as captured. First:",
                             slot.frame,
                             slot.block,
                             slot.count,
                             unmapped);
            samples = std::min(samples, kStatsCapacity);
            for (uint32_t i = 0; (i < samples) && (n > 0) && (n < static_cast<int>(sizeof(line))); ++i)
            {
                uint32_t sample[4];
                std::memcpy(sample, slot.mapped + 16 + i * 16, 16);
                uint64_t address = (static_cast<uint64_t>(sample[3]) << 32) | sample[2];
                n += snprintf(line + n,
                              sizeof(line) - n,
                              " [%u: 0x%" PRIx64 " mask 0x%02x]",
                              sample[0],
                              address,
                              sample[1] >> 24);
            }
            GFXRECON_LOG_WARNING("%s", line);
        }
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
    if ((inputs.Type != D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL) ||
        (inputs.DescsLayout != D3D12_ELEMENTS_LAYOUT_ARRAY) || (inputs.NumDescs == 0) || (inputs.InstanceDescs == 0))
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
    uint32_t shadow_id = UINT32_MAX;
    uint32_t stats_id  = UINT32_MAX;
    if (!AcquireBuffers(state, static_cast<uint64_t>(inputs.NumDescs) * kInstanceDescBytes, shadow_id, stats_id))
    {
        ++skipped_builds_no_buffer_;
        return false;
    }
    Shadow&    shadow = shadows_[shadow_id];
    StatsSlot& stats  = stats_[stats_id];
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

    // The tables are written before the application's lists are submitted, and hold the GPU VA map as it stands now.
    if ((ranges_version_ == 0) || (ranges_map_version_ != gpu_va_map_.Version()))
    {
        BuildVaRanges();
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
    GFXRECON_LOG_INFO("GPU RV translator: Translated %" PRIu64 " TLAS builds (%" PRIu64 " instance descs). %" PRIu64
                      " of %" PRIu64 " builds read back had addresses that map to no resource (%" PRIu64
                      " addresses). Untranslated: %" PRIu64 " builds inside render passes, %" PRIu64
                      " builds above the dispatch limit, %" PRIu64 " builds without a buffer.",
                      tlas_passes_recorded_,
                      descs_recorded_,
                      tlas_passes_with_unmapped_,
                      tlas_passes_read_,
                      tlas_unmapped_total_,
                      skipped_builds_in_render_pass_,
                      skipped_builds_over_limit_,
                      skipped_builds_no_buffer_);
    GFXRECON_LOG_INFO("GPU RV translator: Largest GPU VA map: %zu of %u ranges. Tables written at submission: %" PRIu64
                      " (%" PRIu64 " already current). Waits for a resubmitted command list: %" PRIu64
                      ". Buffers created: %zu tables, %.1f MB in default heaps, %.1f MB in upload and readback heaps.",
                      max_ranges_,
                      kMaxRanges,
                      table_copies_,
                      table_copy_skips_,
                      resubmit_waits_,
                      tables_.size(),
                      default_heap_bytes_ / (1024.0 * 1024.0),
                      cpu_heap_bytes_ / (1024.0 * 1024.0));
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
