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

#ifndef GFXRECON_DECODE_DX12_GPU_RV_TRANSLATOR_H
#define GFXRECON_DECODE_DX12_GPU_RV_TRANSLATOR_H

#include "decode/dx12_object_info.h"
#include "decode/dx12_rv_translator.h"
#include "graphics/dx12_gpu_va_map.h"
#include "graphics/dx12_util.h"
#include "util/defines.h"

#include <d3d12.h>

#include <functional>
#include <map>
#include <utility>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// Translates resource values where D3D12 consumes them. A compute pass recorded right before the consumer copies the
// bytes it is about to read into a replay-owned shadow, rewriting capture GPU VAs to their replay values on the way,
// and the consumer is pointed at the shadow. Application memory is never written, so it holds capture values at every
// use site whoever produced them -- a CPU fill, a copy, or a compute shader earlier in the same submission -- and
// nothing needs reverting.
//
// Tiers so far: TLAS instance descriptors in the ARRAY layout. Consumers inside render passes replay untranslated with
// an error, and are counted.
//
// The passes look values up in a table buffer that belongs to the command list recording. A pass binds the buffer's
// address when it is recorded, and the CPU writes the GPU VA ranges into the buffer when the list is submitted, so
// every execution reads the map as it stood at that submission. The buffers are CPU-written upload buffers of one
// fixed size. Table buffers, shadows and statistics slots are recycled once the last execution of the recording that
// used them completed.
class Dx12GpuResourceValueTranslator : public Dx12ResourceValueTranslator
{
  public:
    Dx12GpuResourceValueTranslator(std::function<DxObjectInfo*(format::HandleId id)> get_object_info_func,
                                   const graphics::Dx12GpuVaMap&                     gpu_va_map,
                                   std::function<uint64_t()>                         get_current_block_index_func,
                                   std::function<uint64_t()>                         get_current_frame_func);

    virtual ~Dx12GpuResourceValueTranslator() override;

    // False when the build carries no translator shaders (CMake found no dxc.exe).
    static bool IsAvailable();

    virtual void RemoveCommandList(DxObjectInfo* command_list_object_info) override;

    virtual void PostProcessCommandListReset(DxObjectInfo* command_list_object_info) override;

    // A translated TLAS build reads its instance descs from a shadow.
    virtual void PreProcessBuildRaytracingAccelerationStructure(
        DxObjectInfo*                                                                     command_list4_object_info,
        StructPointerDecoder<Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC>* desc) override;

    virtual void PreProcessExecuteCommandLists(DxObjectInfo*                             command_queue_object_info,
                                               UINT                                      num_command_lists,
                                               HandlePointerDecoder<ID3D12CommandList*>* command_lists_decoder,
                                               bool&                                     needs_mapping) override;

    virtual void PostProcessExecuteCommandLists(DxObjectInfo*                             command_queue_object_info,
                                                UINT                                      num_command_lists,
                                                HandlePointerDecoder<ID3D12CommandList*>* command_lists_decoder,
                                                bool                                      needs_mapping) override;

    virtual void PostReplay() override;

  private:
    // Record time. On success desc->Inputs.InstanceDescs names the shadow.
    bool TranslateInstanceDescs(ID3D12GraphicsCommandList*                          command_list,
                                D3D12CommandListInfo*                               list_info,
                                D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC* desc,
                                uint64_t                                            block_index,
                                uint64_t                                            frame);

    // Submit time, around the application's ExecuteCommandLists on `queue`.
    void PreExecuteCommandLists(ID3D12CommandQueue* queue, const std::vector<D3D12CommandListInfo*>& lists);
    void PostExecuteCommandLists(ID3D12CommandQueue* queue, const std::vector<D3D12CommandListInfo*>& lists);
    void GetListInfos(UINT                                      num_command_lists,
                      HandlePointerDecoder<ID3D12CommandList*>* command_lists_decoder,
                      std::vector<D3D12CommandListInfo*>&       list_infos);

    // The recording is over (Reset or release): its buffers are recycled once the last execution completed, and its
    // statistics are read.
    void CommandListReset(D3D12CommandListInfo* list_info);

    // Drains every statistics slot and logs the totals.
    void Report();

    struct FencePoint
    {
        ID3D12CommandQueue* queue{ nullptr };
        uint64_t            value{ 0 };
    };

    struct Shadow
    {
        graphics::dx12::ID3D12ResourceComPtr resource;
        uint64_t                             size{ 0 };
        FencePoint                           last_use;
    };

    struct StatsSlot
    {
        graphics::dx12::ID3D12ResourceComPtr gpu;      ///< DEFAULT heap, written by the pass.
        graphics::dx12::ID3D12ResourceComPtr readback; ///< READBACK heap, copied to in the command list.
        uint8_t*                             mapped{ nullptr };
        FencePoint                           last_use;
        uint64_t                             block{ 0 };
        uint64_t                             frame{ 0 };
        uint32_t                             count{ 0 }; ///< Instance descs in the pass.
    };

    struct Table
    {
        graphics::dx12::ID3D12ResourceComPtr resource; ///< UPLOAD heap, written by the CPU at submit.
        uint8_t*                             mapped{ nullptr };
        uint64_t                             ranges_version{ 0 }; ///< The ranges_version_ it holds, 0 if none.
        FencePoint                           last_use;
    };

    struct QueueState
    {
        graphics::dx12::ID3D12FenceComPtr fence;
        uint64_t                          fence_value{ 0 };
    };

    struct Range
    {
        uint64_t capture_start;
        uint64_t capture_end;
        uint64_t replay_start;
        uint64_t unused;
    };

    // Creates a named buffer and adds it to the totals for Report().
    graphics::dx12::ID3D12ResourceComPtr CreateBuffer(ID3D12Device*        device,
                                                      uint64_t             size,
                                                      D3D12_HEAP_TYPE      heap_type,
                                                      D3D12_RESOURCE_FLAGS flags,
                                                      const wchar_t*       name);

    bool        EnsureDevice(ID3D12GraphicsCommandList* command_list);
    bool        InitializeDevice(ID3D12GraphicsCommandList* command_list);
    QueueState& EnsureQueue(ID3D12CommandQueue* queue);
    bool        FencePassed(const FencePoint& point);
    // Returns false if the fence had not passed after `milliseconds`.
    bool     WaitFence(const FencePoint& point, DWORD milliseconds = INFINITE);
    void     BuildVaRanges();
    void     FillTable(Table& table);
    uint32_t AcquireTable();
    uint32_t AcquireShadow(uint64_t size);
    uint32_t AcquireStats();
    // Takes a shadow, a statistics slot and, for the first pass of a recording, the recording's table.
    bool AcquireBuffers(GpuRvListState& state, uint64_t shadow_bytes, uint32_t& shadow_id, uint32_t& stats_id);
    // Every pass is dispatched here: one thread per element, with the recording's table bound.
    void DispatchPass(ID3D12GraphicsCommandList* command_list, const GpuRvListState& state, uint32_t count);
    void Reclaim();
    void ReadStats(StatsSlot& slot);
    void BeginPass(ID3D12GraphicsCommandList* command_list, const GpuRvListState& state, StatsSlot& stats);
    // Moves the shadow to the state its consumer requires, copies the statistics out and restores the list state.
    void EndPass(ID3D12GraphicsCommandList* command_list,
                 const GpuRvListState&      state,
                 Shadow&                    shadow,
                 D3D12_RESOURCE_STATES      shadow_state,
                 StatsSlot&                 stats);
    void RestoreListState(ID3D12GraphicsCommandList* command_list, const GpuRvListState& state);

    const graphics::Dx12GpuVaMap& gpu_va_map_;
    std::function<uint64_t()>     get_current_block_index_func_;
    std::function<uint64_t()>     get_current_frame_func_;
    std::vector<D3D12CommandListInfo*>
         submit_lists_; ///< The submission between Pre- and PostProcessExecuteCommandLists.
    bool failed_{ false };

    graphics::dx12::ID3D12DeviceComPtr        device_;
    graphics::dx12::ID3D12RootSignatureComPtr tlas_root_signature_;
    graphics::dx12::ID3D12PipelineStateComPtr tlas_pipeline_;
    graphics::dx12::ID3D12ResourceComPtr      zero_; ///< UPLOAD heap: zeros.
    HANDLE                                    fence_event_{ nullptr };
    std::map<ID3D12CommandQueue*, QueueState> queues_;

    // The GPU VA map as the tables hold it, rebuilt when the map changed before a submission.
    std::vector<Range> ranges_;
    uint64_t           ranges_map_version_{ 0 }; ///< The Dx12GpuVaMap version ranges_ was built from.
    uint64_t           ranges_version_{ 0 };     ///< Counts the rebuilds of ranges_. A table holds one of them.
    bool               range_overflow_reported_{ false };

    std::vector<Table>     tables_;
    std::vector<uint32_t>  free_tables_;
    std::vector<uint32_t>  retired_tables_;
    std::vector<Shadow>    shadows_;
    std::vector<uint32_t>  free_shadows_;
    std::vector<uint32_t>  retired_shadows_;
    std::vector<StatsSlot> stats_;
    std::vector<uint32_t>  free_stats_;
    std::vector<uint32_t>  retired_stats_;

    // Totals for Report().
    uint64_t tlas_passes_recorded_{ 0 };
    uint64_t descs_recorded_{ 0 };
    uint64_t tlas_passes_read_{ 0 };
    uint64_t tlas_passes_with_unmapped_{ 0 };
    uint64_t tlas_unmapped_total_{ 0 };
    uint64_t skipped_builds_in_render_pass_{ 0 };
    uint64_t skipped_builds_over_limit_{ 0 };
    uint64_t skipped_builds_no_buffer_{ 0 };
    size_t   max_ranges_{ 0 };         ///< The most ranges the GPU VA map held, before the capacity limit.
    uint64_t table_copies_{ 0 };       ///< Tables written at a submission.
    uint64_t table_copy_skips_{ 0 };   ///< Tables that already held the current ranges at a submission.
    uint64_t resubmit_waits_{ 0 };     ///< Waits for an earlier execution before a table was rewritten.
    uint64_t default_heap_bytes_{ 0 }; ///< Bytes of the buffers created in default heaps.
    uint64_t cpu_heap_bytes_{ 0 };     ///< Bytes of the buffers created in upload and readback heaps.
    uint32_t unmapped_lines_logged_{ 0 };
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_DX12_GPU_RV_TRANSLATOR_H
