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

#include "decode/dx12_descriptor_map.h"
#include "decode/dx12_object_info.h"
#include "decode/dx12_rv_translator.h"
#include "decode/dx_replay_options.h"
#include "graphics/dx12_gpu_va_map.h"
#include "graphics/dx12_shader_id_map.h"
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
// bytes it is about to read into a replay-owned shadow, rewriting capture GPU VAs, descriptor handles and shader
// identifiers to their replay values on the way, and the consumer is pointed at the shadow. Application memory is never
// written, so it holds capture values at every use site whoever produced them -- a CPU fill, a copy, or a compute
// shader earlier in the same submission -- and nothing needs reverting.
//
// Tiers: TLAS instance descriptors in both layouts (an ARRAY_OF_POINTERS build gets a shadow pointer array and a
// shadow desc per pointer), the four shader tables of a direct DispatchRays, and the address arguments of
// ExecuteIndirect calls (vertex and index buffer views, root views, a D3D12_DISPATCH_RAYS_DESC). Where the bytes to
// translate sit at addresses only the GPU knows (the pointed-to descs, the shader tables of an indirect DispatchRays),
// a first pass reads the pointers or descs and writes argument records, and a second pass driven by a replay-owned
// command signature translates from those addresses. Consumers inside render passes and bundles replay untranslated
// with an error, and are counted.
//
// The passes look values up in a table buffer that belongs to the command list recording. A pass binds the buffer's
// address when it is recorded, and the CPU writes the buffer when the list is submitted, so every execution reads the
// maps as they stood at that submission. A table has two parts, each rewritten only when it changed: the GPU VA ranges,
// and the record data that shader records need -- descriptor heaps, shader identifiers and the local root argument
// layouts of the identifiers. The buffers are CPU-written upload buffers of one fixed size. Table buffers, shadows and
// statistics slots are recycled once the last execution of the recording that used them completed.
class Dx12GpuResourceValueTranslator : public Dx12ResourceValueTranslator
{
  public:
    // options is read for --dx12-ags-inject-markers. When it is on, an AGS marker brackets every translation pass.
    Dx12GpuResourceValueTranslator(std::function<DxObjectInfo*(format::HandleId id)> get_object_info_func,
                                   const graphics::Dx12GpuVaMap&                     gpu_va_map,
                                   const graphics::Dx12ShaderIdMap&                  shader_id_map,
                                   const Dx12DescriptorMap&                          descriptor_map,
                                   const DxReplayOptions&                            options,
                                   std::function<uint64_t()>                         get_current_block_index_func,
                                   std::function<uint64_t()>                         get_current_frame_func);

    virtual ~Dx12GpuResourceValueTranslator() override;

    // False when the build carries no translator shaders (CMake found no dxc.exe).
    static bool IsAvailable();

    // Adds the local root argument layouts of the state object's shader identifiers to the record data.
    virtual void PostProcessCreateStateObject(HandlePointerDecoder<void*>* state_object_decoder,
                                              StructPointerDecoder<Decoded_D3D12_STATE_OBJECT_DESC>* desc_decoder,
                                              const D3D12StateObjectInfo* grow_from_state_object) override;

    virtual void RemoveCommandList(DxObjectInfo* command_list_object_info) override;

    virtual void PostProcessCommandListReset(DxObjectInfo* command_list_object_info) override;

    // A translated TLAS build reads its instance descs from a shadow.
    virtual void PreProcessBuildRaytracingAccelerationStructure(
        DxObjectInfo*                                                                     command_list4_object_info,
        StructPointerDecoder<Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC>* desc) override;

    // A translated DispatchRays reads its shader tables from a shadow.
    virtual void PreProcessDispatchRays(DxObjectInfo* command_list4_object_info,
                                        StructPointerDecoder<Decoded_D3D12_DISPATCH_RAYS_DESC>* desc_decoder) override;

    // A translated ExecuteIndirect reads a shadow argument buffer.
    virtual void PreProcessExecuteIndirect(DxObjectInfo*    command_list_object_info,
                                           DxObjectInfo*    command_signature_object_info,
                                           UINT             max_command_count,
                                           DxObjectInfo*    argument_buffer_object_info,
                                           UINT64           argument_buffer_offset,
                                           DxObjectInfo*    count_buffer_object_info,
                                           UINT64           count_buffer_offset,
                                           ID3D12Resource** replay_argument_buffer,
                                           UINT64*          replay_argument_buffer_offset) override;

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
    void StateObjectCreated(const D3D12StateObjectInfo* info);

    // Record time. On success desc->Inputs.InstanceDescs names the shadow, which is a shadow pointer array for an
    // ARRAY_OF_POINTERS build. The layout is unchanged.
    bool TranslateInstanceDescs(ID3D12GraphicsCommandList*                          command_list,
                                D3D12CommandListInfo*                               list_info,
                                D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC* desc,
                                uint64_t                                            block_index,
                                uint64_t                                            frame);
    bool TranslateInstanceDescPointers(ID3D12GraphicsCommandList*                            command_list,
                                       GpuRvListState&                                       state,
                                       D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS& inputs,
                                       uint64_t                                              block_index,
                                       uint64_t                                              frame);

    // Record time. On success the StartAddress of each shader table names its place in the shadow. Sizes and strides
    // are unchanged.
    bool TranslateDispatchRays(ID3D12GraphicsCommandList* command_list,
                               D3D12CommandListInfo*      list_info,
                               D3D12_DISPATCH_RAYS_DESC*  desc,
                               uint64_t                   block_index,
                               uint64_t                   frame);

    // Record time. On success *shadow_arguments is the argument buffer the ExecuteIndirect must use instead, at offset
    // 0. The count buffer stays the application's. Handles the signature's GPU VAs and a DISPATCH_RAYS desc.
    bool TranslateExecuteIndirect(ID3D12GraphicsCommandList*       command_list,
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
                                  ID3D12Resource**                 shadow_arguments);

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

    enum class PassKind : uint32_t
    {
        kTlas     = 0,
        kRecords  = 1,
        kIndirect = 2,
        kPointers = 3, ///< A TLAS build through a pointer array: the pointer pass, then the TLAS pass per pointer.
    };

    struct StatsSlot
    {
        graphics::dx12::ID3D12ResourceComPtr gpu;      ///< DEFAULT heap, written by the pass.
        graphics::dx12::ID3D12ResourceComPtr readback; ///< READBACK heap, copied to in the command list.
        uint8_t*                             mapped{ nullptr };
        FencePoint                           last_use;
        PassKind                             kind{ PassKind::kTlas };
        uint64_t                             block{ 0 };
        uint64_t                             frame{ 0 };
        uint32_t                             count{ 0 }; ///< Instance descs, shader records or commands in the pass.
    };

    struct Table
    {
        graphics::dx12::ID3D12ResourceComPtr resource; ///< UPLOAD heap, written by the CPU at submit.
        uint8_t*                             mapped{ nullptr };
        uint64_t                             ranges_version{ 0 };      ///< The ranges_version_ it holds, 0 if none.
        uint64_t                             record_data_version{ 0 }; ///< The record_data_version_ it holds.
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

    /// An application buffer that a pass reads, and how to put its state back.
    struct ReadAccess
    {
        ID3D12Resource*       resource{ nullptr };
        D3D12_RESOURCE_STATES state{ D3D12_RESOURCE_STATE_COMMON };
        bool                  transitioned{ false };
    };

    /// The local root arguments of a shader record to translate: (offset after the identifier, kind).
    typedef std::vector<std::pair<uint32_t, uint32_t>> Layout;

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
    void     BuildRecordData();
    void     FillTable(Table& table);
    uint32_t AcquireTable();
    uint32_t AcquireShadow(uint64_t size);
    uint32_t AcquireStats();
    // Takes a shadow, a statistics slot and, for the first pass of a recording, the recording's table.
    bool AcquireBuffers(GpuRvListState& state, uint64_t shadow_bytes, uint32_t& shadow_id, uint32_t& stats_id);
    // Every pass is dispatched by one of these two, with the recording's table bound: one thread per element, or
    // through a replay-owned command signature whose argument records an earlier pass wrote.
    void DispatchPass(ID3D12GraphicsCommandList* command_list, const GpuRvListState& state, uint32_t count);
    void DispatchPassIndirect(ID3D12GraphicsCommandList* command_list,
                              const GpuRvListState&      state,
                              ID3D12CommandSignature*    signature,
                              uint32_t                   max_commands,
                              ID3D12Resource*            arguments);
    void Reclaim();
    void ReadStats(StatsSlot& slot);
    void BeginPass(ID3D12GraphicsCommandList* command_list, const GpuRvListState& state, StatsSlot& stats);
    // Moves the shadow to the state its consumer requires, copies the statistics out and restores the list state.
    void       EndPass(ID3D12GraphicsCommandList* command_list,
                       const GpuRvListState&      state,
                       Shadow&                    shadow,
                       D3D12_RESOURCE_STATES      shadow_state,
                       StatsSlot&                 stats);
    ReadAccess BeginRead(ID3D12GraphicsCommandList*  command_list,
                         const D3D12CommandListInfo* list_info,
                         ID3D12Resource*             resource,
                         format::HandleId            resource_id);
    void       EndRead(ID3D12GraphicsCommandList* command_list, const ReadAccess& access);
    void       RestoreListState(ID3D12GraphicsCommandList* command_list, const GpuRvListState& state);
    void       PushMarker(ID3D12GraphicsCommandList* command_list, const char* marker);
    void       PopMarker(ID3D12GraphicsCommandList* command_list);

    const graphics::Dx12GpuVaMap&    gpu_va_map_;
    const graphics::Dx12ShaderIdMap& shader_id_map_;
    const Dx12DescriptorMap&         descriptor_map_;
    const DxReplayOptions&           options_;
    std::function<uint64_t()>        get_current_block_index_func_;
    std::function<uint64_t()>        get_current_frame_func_;
    std::vector<D3D12CommandListInfo*>
         submit_lists_; ///< The submission between Pre- and PostProcessExecuteCommandLists.
    bool failed_{ false };

    graphics::dx12::ID3D12DeviceComPtr           device_;
    graphics::dx12::ID3D12RootSignatureComPtr    tlas_root_signature_;
    graphics::dx12::ID3D12PipelineStateComPtr    tlas_pipeline_;
    graphics::dx12::ID3D12RootSignatureComPtr    records_root_signature_;
    graphics::dx12::ID3D12PipelineStateComPtr    records_pipeline_;
    graphics::dx12::ID3D12CommandSignatureComPtr records_signature_; ///< Runs the records pass from GPU data.
    graphics::dx12::ID3D12RootSignatureComPtr    indirect_root_signature_;
    graphics::dx12::ID3D12PipelineStateComPtr    indirect_pipeline_;
    graphics::dx12::ID3D12RootSignatureComPtr    pointers_root_signature_;
    graphics::dx12::ID3D12PipelineStateComPtr    pointers_pipeline_;
    graphics::dx12::ID3D12CommandSignatureComPtr pointers_signature_; ///< Runs the TLAS pass once per pointer.
    graphics::dx12::ID3D12ResourceComPtr         zero_; ///< UPLOAD heap: zeros, then the start value of a pool cursor.
    HANDLE                                       fence_event_{ nullptr };
    std::map<ID3D12CommandQueue*, QueueState>    queues_;

    // The GPU VA map as the tables hold it, rebuilt when the map changed before a submission.
    std::vector<Range> ranges_;
    uint64_t           ranges_map_version_{ 0 }; ///< The Dx12GpuVaMap version ranges_ was built from.
    uint64_t           ranges_version_{ 0 };     ///< Counts the rebuilds of ranges_. A table holds one of them.
    bool               range_overflow_reported_{ false };
    bool               assumed_common_reported_{ false };

    // The record data as the tables hold it, rebuilt when a shader identifier, descriptor heap or layout was added or
    // removed before a submission.
    std::vector<uint8_t> record_data_;
    uint64_t             record_data_version_{ 0 }; ///< Counts the rebuilds of record_data_.
    uint64_t             record_data_shader_version_{ 0 };
    uint64_t             record_data_heap_version_{ 0 };
    uint64_t             record_data_layout_version_{ 0 };
    bool                 record_data_overflow_reported_{ false };

    // Layouts by replay shader identifier, from every state object created. Equal layouts are stored once.
    std::vector<Layout>                                layouts_;
    std::map<Layout, uint32_t>                         layout_index_;
    std::map<graphics::Dx12ShaderIdentifier, uint32_t> replay_id_layout_;
    uint64_t                                           layout_version_{ 0 };
    bool                                               layout_conflict_reported_{ false };

    std::vector<Table>     tables_;
    std::vector<uint32_t>  free_tables_;
    std::vector<uint32_t>  retired_tables_;
    std::vector<Shadow>    shadows_;
    std::vector<uint32_t>  free_shadows_;
    std::vector<uint32_t>  retired_shadows_;
    std::vector<StatsSlot> stats_;
    std::vector<uint32_t>  free_stats_;
    std::vector<uint32_t>  retired_stats_;
    uint64_t               pool_bytes_; ///< Shadow pool of an indirect DispatchRays. Doubles after an overflow.

    // Totals for Report().
    uint64_t tlas_passes_recorded_{ 0 };
    uint64_t descs_recorded_{ 0 };
    uint64_t tlas_passes_read_{ 0 };
    uint64_t tlas_passes_with_unmapped_{ 0 };
    uint64_t tlas_unmapped_total_{ 0 };
    uint64_t pointer_passes_recorded_{ 0 }; ///< The TLAS builds above that went through a pointer array.
    uint64_t pointer_passes_with_unmapped_{ 0 };
    uint64_t pointer_unmapped_total_{ 0 };
    uint64_t skipped_builds_in_render_pass_{ 0 };
    uint64_t skipped_builds_over_limit_{ 0 };
    uint64_t skipped_builds_no_buffer_{ 0 };
    uint64_t record_passes_recorded_{ 0 };
    uint64_t records_recorded_{ 0 };
    uint64_t record_passes_read_{ 0 };
    uint64_t record_passes_with_unmapped_{ 0 };
    uint64_t record_unmapped_total_{ 0 };
    uint64_t records_unknown_id_{ 0 }; ///< Records whose identifier is not in the shader identifier map.
    uint64_t skipped_dispatches_in_render_pass_{ 0 };
    uint64_t skipped_dispatches_in_bundles_{ 0 };
    uint64_t skipped_dispatches_bad_tables_{ 0 };
    uint64_t skipped_dispatches_no_buffer_{ 0 };
    uint64_t indirect_passes_recorded_{ 0 };
    uint64_t indirect_commands_recorded_{ 0 };
    uint64_t indirect_addresses_recorded_{ 0 }; ///< GPU VAs of the commands (vertex, index and root views).
    uint64_t indirect_passes_with_desc_{ 0 };   ///< The calls above with a DISPATCH_RAYS desc.
    uint64_t indirect_passes_read_{ 0 };
    uint64_t indirect_passes_with_unmapped_{ 0 };
    uint64_t indirect_unmapped_total_{ 0 };
    uint64_t indirect_pool_overflows_{ 0 };
    uint64_t indirect_bad_tables_{ 0 };
    uint64_t max_pool_bytes_needed_{ 0 }; ///< The most bytes one indirect DispatchRays needed of its shadow pool.
    uint64_t skipped_indirect_in_render_pass_{ 0 };
    uint64_t skipped_indirect_in_bundles_{ 0 };
    uint64_t skipped_indirect_unsupported_{ 0 };
    uint64_t skipped_indirect_no_buffer_{ 0 };
    size_t   max_ranges_{ 0 };            ///< The most ranges the GPU VA map held, before the capacity limit.
    uint64_t max_record_data_bytes_{ 0 }; ///< The most bytes the record data needed, before the capacity limit.
    uint64_t table_copies_{ 0 };          ///< Tables written at a submission.
    uint64_t table_copy_skips_{ 0 };      ///< Tables that were already current at a submission.
    uint64_t resubmit_waits_{ 0 };        ///< Waits for an earlier execution before a table was rewritten.
    uint64_t default_heap_bytes_{ 0 };    ///< Bytes of the buffers created in default heaps.
    uint64_t cpu_heap_bytes_{ 0 };        ///< Bytes of the buffers created in upload and readback heaps.
    uint32_t unmapped_lines_logged_{ 0 };
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_DX12_GPU_RV_TRANSLATOR_H
