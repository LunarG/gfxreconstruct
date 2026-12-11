/*
** Copyright (c) 2022-2026 LunarG, Inc.
** Copyright (c) 2022-2026 Advanced Micro Devices, Inc. All rights reserved.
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

#ifndef GFXRECON_DECODE_DX12_RV_TRANSLATOR_H
#define GFXRECON_DECODE_DX12_RV_TRANSLATOR_H

#include "decode/custom_dx12_struct_decoders_forward.h"
#include "decode/dx12_object_info.h"
#include "decode/handle_pointer_decoder.h"
#include "decode/pointer_decoder.h"
#include "decode/struct_pointer_decoder.h"
#include "format/format.h"
#include "generated/generated_dx12_struct_decoders_forward.h"
#include "graphics/dx12_shader_id_map.h"
#include "util/defines.h"

#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// Translates the resource values that DXR and ExecuteIndirect commands read from GPU buffers (GPU virtual addresses,
// descriptor handles, shader identifiers) from their capture values to replay values. The replay consumer creates one
// of the child translator types (CPU or GPU) and calls the hooks below.
class Dx12ResourceValueTranslator
{
  public:
    Dx12ResourceValueTranslator(std::function<DxObjectInfo*(format::HandleId id)> get_object_info_func);

    virtual ~Dx12ResourceValueTranslator() {}

    void PostProcessCreateCommandSignature(HandlePointerDecoder<void*>*        command_signature_decoder,
                                           const D3D12_COMMAND_SIGNATURE_DESC* desc);

    void PostProcessCreateRootSignature(PointerDecoder<uint8_t>*     blob_with_root_signature_decoder,
                                        SIZE_T                       blob_length_in_bytes,
                                        HandlePointerDecoder<void*>* root_signature_decoder);

    virtual void PostProcessCreateStateObject(HandlePointerDecoder<void*>* state_object_decoder,
                                              StructPointerDecoder<Decoded_D3D12_STATE_OBJECT_DESC>* desc_decoder,
                                              const D3D12StateObjectInfo* grow_from_state_object);

    virtual void AddResourceGpuVa(format::HandleId          resource_id,
                                  D3D12_GPU_VIRTUAL_ADDRESS replay_address,
                                  UINT64                    width,
                                  D3D12_GPU_VIRTUAL_ADDRESS capture_address)
    {}

    virtual void RemoveResourceGpuVa(format::HandleId resource_id, uint64_t replay_address, uint64_t capture_address) {}

    virtual void AddGpuDescriptorHeap(const D3D12_GPU_DESCRIPTOR_HANDLE&     capture_gpu_start,
                                      const D3D12_GPU_DESCRIPTOR_HANDLE&     replay_gpu_start,
                                      D3D12_DESCRIPTOR_HEAP_TYPE             heap_info_descriptor_type,
                                      uint32_t                               heap_info_descriptor_count,
                                      std::shared_ptr<DescriptorIncrements>& heap_info_capture_increments,
                                      std::shared_ptr<DescriptorIncrements>& heap_info_replay_increments)
    {}

    virtual void RemoveGpuDescriptorHeap(uint64_t capture_gpu_start) {}

    // The command list is being destroyed.
    virtual void RemoveCommandList(DxObjectInfo* command_list_object_info) {}

    virtual void PostProcessFillMemoryCommand(uint64_t resource_id, uint64_t offset, uint64_t size, const uint8_t* data)
    {}

    virtual void PostProcessInitSubresourceCommand(ID3D12Resource*                             resource,
                                                   const format::InitSubresourceCommandHeader& command_header,
                                                   const uint8_t*                              data)
    {}

    virtual void PostProcessCommandListReset(DxObjectInfo* command_list_object_info) {}

    virtual void PostProcessCopyResource(DxObjectInfo* command_list_object_info,
                                         DxObjectInfo* dst_resource_object_info,
                                         DxObjectInfo* src_resource_object_info)
    {}

    virtual void PostProcessCopyBufferRegion(DxObjectInfo* command_list_object_info,
                                             DxObjectInfo* dst_buffer_object_info,
                                             UINT64        dst_offset,
                                             DxObjectInfo* src_buffer_object_info,
                                             UINT64        src_offset,
                                             UINT64        num_bytes)
    {}

    virtual void PostProcessCopyTextureRegion(DxObjectInfo* command_list_object_info,
                                              StructPointerDecoder<Decoded_D3D12_TEXTURE_COPY_LOCATION>* dst_decoder,
                                              UINT                                                       dst_x,
                                              UINT                                                       dst_y,
                                              UINT                                                       dst_z,
                                              StructPointerDecoder<Decoded_D3D12_TEXTURE_COPY_LOCATION>* src_decoder,
                                              StructPointerDecoder<Decoded_D3D12_BOX>* src_box_decoder)
    {}

    virtual void PostProcessIASetIndexBuffer(DxObjectInfo* command_list_object_info,
                                             StructPointerDecoder<Decoded_D3D12_INDEX_BUFFER_VIEW>* views_decoder)
    {}

    virtual void PostProcessIASetVertexBuffers(DxObjectInfo* command_list_object_info,
                                               UINT          start_slot,
                                               UINT          num_views,
                                               StructPointerDecoder<Decoded_D3D12_VERTEX_BUFFER_VIEW>* views_decoder)
    {}

    virtual void PostProcessSetPipelineState1(DxObjectInfo* command_list4_object_info,
                                              DxObjectInfo* state_object_object_info)
    {}

    // May rewrite the decoded desc, which is what the runtime then receives.
    virtual void PreProcessBuildRaytracingAccelerationStructure(
        DxObjectInfo*                                                                     command_list4_object_info,
        StructPointerDecoder<Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC>* desc)
    {}

    virtual void PostProcessBuildRaytracingAccelerationStructure(
        DxObjectInfo*                                                                     command_list4_object_info,
        StructPointerDecoder<Decoded_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC>* desc)
    {}

    // May rewrite the decoded desc, which is what the runtime then receives.
    virtual void PreProcessDispatchRays(DxObjectInfo* command_list4_object_info,
                                        StructPointerDecoder<Decoded_D3D12_DISPATCH_RAYS_DESC>* desc_decoder)
    {}

    virtual void PostProcessDispatchRays(DxObjectInfo* command_list4_object_info,
                                         StructPointerDecoder<Decoded_D3D12_DISPATCH_RAYS_DESC>* desc_decoder)
    {}

    // *replay_argument_buffer and *replay_argument_buffer_offset hold the application's argument buffer and offset on
    // entry and may name a replacement the call then uses instead.
    virtual void PreProcessExecuteIndirect(DxObjectInfo*    command_list_object_info,
                                           DxObjectInfo*    command_signature_object_info,
                                           UINT             max_command_count,
                                           DxObjectInfo*    argument_buffer_object_info,
                                           UINT64           argument_buffer_offset,
                                           DxObjectInfo*    count_buffer_object_info,
                                           UINT64           count_buffer_offset,
                                           ID3D12Resource** replay_argument_buffer,
                                           UINT64*          replay_argument_buffer_offset)
    {}

    virtual void PostProcessExecuteIndirect(DxObjectInfo* command_list_object_info,
                                            DxObjectInfo* command_signature_object_info,
                                            UINT          max_command_count,
                                            DxObjectInfo* argument_buffer_object_info,
                                            UINT64        argument_buffer_offset,
                                            DxObjectInfo* count_buffer_object_info,
                                            UINT64        count_buffer_offset)
    {}

    // Sets needs_mapping when the translator waits for this submission itself, so replay adds no sync after it.
    virtual void PreProcessExecuteCommandLists(DxObjectInfo*                             command_queue_object_info,
                                               UINT                                      num_command_lists,
                                               HandlePointerDecoder<ID3D12CommandList*>* command_lists_decoder,
                                               bool&                                     needs_mapping)
    {}

    virtual void PostProcessExecuteCommandLists(DxObjectInfo*                             command_queue_object_info,
                                                UINT                                      num_command_lists,
                                                HandlePointerDecoder<ID3D12CommandList*>* command_lists_decoder,
                                                bool                                      needs_mapping)
    {}

    // Replay is over: report what was translated.
    virtual void PostReplay() {}

  protected:
    std::function<DxObjectInfo*(format::HandleId id)> get_object_info_func_;

  private:
    // Parse the D3D12_STATE_OBJECT_DESC for LRS association information.
    void GetStateObjectLrsAssociationInfo(
        format::HandleId                                       state_object_id,
        StructPointerDecoder<Decoded_D3D12_STATE_OBJECT_DESC>* desc_decoder,
        std::set<std::wstring>&                                export_names,
        std::vector<format::HandleId>&                         local_root_signature_ids,
        format::HandleId&                                      explicit_default_local_root_signature_id,
        std::map<std::wstring, format::HandleId>&              explicit_local_root_signature_associations,
        std::map<std::wstring, std::set<std::wstring>>&        hit_group_imports,
        std::map<std::wstring, format::HandleId>&              lrs_associations_map,
        std::map<graphics::Dx12ShaderIdentifier, std::set<ResourceValueInfo>>& existing_shader_id_lrs_map);
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_DX12_RV_TRANSLATOR_H
