/*
** Copyright (c) 2024-2025 LunarG, Inc.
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

#include "decode/vulkan_command_buffer_util.h"
#include "decode/vulkan_object_info.h"
#include "decode/vulkan_replay_dump_resources_draw_calls.h"
#include "decode/vulkan_replay_dump_resources_common.h"
#include "decode/vulkan_replay_dump_resources_windows.h"
#include "decode/vulkan_replay_dump_resources_delegate.h"
#include "decode/vulkan_replay_dump_resources_delegate_dumped_resources.h"
#include "decode/vulkan_replay_options.h"
#include "format/format.h"
#include "generated/generated_vulkan_enum_to_string.h"
#include "decode/vulkan_descriptor_utils.h"
#include "graphics/vulkan_resources_util.h"
#include "Vulkan-Utility-Libraries/vk_format_utils.h"
#include "util/compressor.h"
#include "util/logging.h"
#include "util/platform.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <ranges>
#include <tuple>
#include <unordered_map>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

DrawCallsDumpingContext::DrawCallsDumpingContext(
    std::shared_ptr<DumpingContextWindows>            windows,
    decode::Index                                     bcb_index,
    decode::Index                                     qs_index,
    const CommandImageSubresource&                    dc_subresources,
    CommonObjectInfoTable&                            object_info_table,
    const VulkanReplayOptions&                        options,
    VulkanDumpResourcesDelegate&                      delegate,
    const util::Compressor*                           compressor,
    const DumpResourcesAccelerationStructuresContext& acceleration_structures_context,
    const VulkanPerDeviceContexts&                    device_contexts) :
    DumpingContextBase(std::move(windows),
                       bcb_index,
                       qs_index,
                       object_info_table,
                       options,
                       delegate,
                       compressor,
                       acceleration_structures_context,
                       device_contexts),
    dc_subresources_(dc_subresources), bound_gr_pipeline_(nullptr), aux_command_buffer_(VK_NULL_HANDLE),
    aux_fence_(VK_NULL_HANDLE)
{}

DrawCallsDumpingContext::~DrawCallsDumpingContext()
{
    Release();
}

void DrawCallsDumpingContext::Release()
{
    if (original_command_buffer_info_)
    {
        const VulkanDeviceInfo* device_info =
            object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);

        if (device_info == nullptr)
        {
            return;
        }

        VkDevice device = device_info->handle;
        assert(device_table_.IsValid());

        const VulkanCommandPoolInfo* pool_info =
            object_info_table_.GetVkCommandPoolInfo(original_command_buffer_info_->pool_id);
        assert(pool_info);

        auto injected = device_table_.Open();

        if (aux_command_buffer_ != VK_NULL_HANDLE)
        {
            injected->FreeCommandBuffers(device, pool_info->handle, 1, &aux_command_buffer_);
            aux_command_buffer_ = VK_NULL_HANDLE;
        }

        if (aux_fence_ != VK_NULL_HANDLE)
        {
            injected->DestroyFence(device, aux_fence_, nullptr);
            aux_fence_ = VK_NULL_HANDLE;
        }

        DestroyMutableResourceBackups();
        ReleaseIndirectParams();

        original_command_buffer_info_ = nullptr;
    }

    draw_call_params_.clear();
    render_pass_dumped_descriptors_.clear();
}

DrawCallsDumpingContext::DrawCallParams* DrawCallsDumpingContext::InsertNewDrawParameters(
    uint64_t index, uint32_t vertex_count, uint32_t instance_count, uint32_t first_vertex, uint32_t first_instance)
{
    auto [entry_it, success] =
        draw_call_params_.insert({ index,
                                   std::make_shared<DrawCallParams>(DrawCallType::kDraw,
                                                                    windows_->GetCommandBufferLevel(),
                                                                    index,
                                                                    vertex_count,
                                                                    instance_count,
                                                                    first_vertex,
                                                                    first_instance) });
    GFXRECON_ASSERT(success);
    SnapshotState(*entry_it->second);

    return entry_it->second.get();
}

DrawCallsDumpingContext::DrawCallParams*
DrawCallsDumpingContext::InsertNewDrawIndexedParameters(uint64_t index,
                                                        uint32_t index_count,
                                                        uint32_t instance_count,
                                                        uint32_t first_index,
                                                        int32_t  vertexOffset,
                                                        uint32_t first_instance)
{
    auto [entry_it, success] =
        draw_call_params_.insert({ index,
                                   std::make_shared<DrawCallParams>(DrawCallType::kDrawIndexed,
                                                                    windows_->GetCommandBufferLevel(),
                                                                    index,
                                                                    index_count,
                                                                    instance_count,
                                                                    first_index,
                                                                    vertexOffset,
                                                                    first_instance) });
    GFXRECON_ASSERT(success);
    SnapshotState(*entry_it->second);

    return entry_it->second.get();
}

DrawCallsDumpingContext::DrawCallParams* DrawCallsDumpingContext::InsertNewDrawIndirectParameters(
    uint64_t index, const VulkanBufferInfo* buffer_info, VkDeviceSize offset, uint32_t draw_count, uint32_t stride)
{
    auto [entry_it, success] =
        draw_call_params_.insert({ index,
                                   std::make_shared<DrawCallParams>(DrawCallType::kDrawIndirect,
                                                                    windows_->GetCommandBufferLevel(),
                                                                    index,
                                                                    buffer_info,
                                                                    offset,
                                                                    draw_count,
                                                                    stride) });
    GFXRECON_ASSERT(success);
    SnapshotState(*entry_it->second);

    return entry_it->second.get();
}

DrawCallsDumpingContext::DrawCallParams* DrawCallsDumpingContext::InsertNewDrawIndexedIndirectParameters(
    uint64_t index, const VulkanBufferInfo* buffer_info, VkDeviceSize offset, uint32_t draw_count, uint32_t stride)
{
    auto [entry_it, success] =
        draw_call_params_.insert({ index,
                                   std::make_shared<DrawCallParams>(DrawCallType::kDrawIndexedIndirect,
                                                                    windows_->GetCommandBufferLevel(),
                                                                    index,
                                                                    buffer_info,
                                                                    offset,
                                                                    draw_count,
                                                                    stride) });
    GFXRECON_ASSERT(success);
    SnapshotState(*entry_it->second);

    return entry_it->second.get();
}

DrawCallsDumpingContext::DrawCallParams*
DrawCallsDumpingContext::InsertNewIndirectCountParameters(uint64_t                index,
                                                          const VulkanBufferInfo* buffer_info,
                                                          VkDeviceSize            offset,
                                                          const VulkanBufferInfo* count_buffer_info,
                                                          VkDeviceSize            count_buffer_offset,
                                                          uint32_t                max_draw_count,
                                                          uint32_t                stride,
                                                          DrawCallType            drawcall_type)
{
    GFXRECON_ASSERT(drawcall_type == kDrawIndirectCount || drawcall_type == kDrawIndirectCountKHR ||
                    drawcall_type == kDrawIndirectCountAMD);
    auto [entry_it, success] =
        draw_call_params_.insert({ index,
                                   std::make_shared<DrawCallParams>(drawcall_type,
                                                                    windows_->GetCommandBufferLevel(),
                                                                    index,
                                                                    buffer_info,
                                                                    offset,
                                                                    count_buffer_info,
                                                                    count_buffer_offset,
                                                                    max_draw_count,
                                                                    stride) });
    GFXRECON_ASSERT(success);
    SnapshotState(*entry_it->second);

    return entry_it->second.get();
}

DrawCallsDumpingContext::DrawCallParams*
DrawCallsDumpingContext::InsertNewDrawIndexedIndirectCountParameters(uint64_t                index,
                                                                     const VulkanBufferInfo* buffer_info,
                                                                     VkDeviceSize            offset,
                                                                     const VulkanBufferInfo* count_buffer_info,
                                                                     VkDeviceSize            count_buffer_offset,
                                                                     uint32_t                max_draw_count,
                                                                     uint32_t                stride,
                                                                     DrawCallType            drawcall_type)
{
    GFXRECON_ASSERT(drawcall_type == kDrawIndexedIndirectCount || drawcall_type == kDrawIndexedIndirectCountKHR ||
                    drawcall_type == kDrawIndexedIndirectCountAMD);
    auto [entry_it, success] =
        draw_call_params_.insert({ index,
                                   std::make_shared<DrawCallParams>(drawcall_type,
                                                                    windows_->GetCommandBufferLevel(),
                                                                    index,
                                                                    buffer_info,
                                                                    offset,
                                                                    count_buffer_info,
                                                                    count_buffer_offset,
                                                                    max_draw_count,
                                                                    stride) });
    GFXRECON_ASSERT(success);
    SnapshotState(*entry_it->second);

    return entry_it->second.get();
}

DrawCallsDumpingContext::DrawCallParams*
DrawCallsDumpingContext::InsertNewDrawIndirectByteCountParameters(uint64_t                index,
                                                                  uint32_t                instance_count,
                                                                  uint32_t                first_instance,
                                                                  const VulkanBufferInfo* counter_buffer_info,
                                                                  VkDeviceSize            counter_buffer_offset,
                                                                  uint32_t                counter_offset,
                                                                  uint32_t                vertex_stride)
{
    auto [entry_it, success] =
        draw_call_params_.insert({ index,
                                   std::make_shared<DrawCallParams>(DrawCallType::kDrawIndirectByteCountEXT,
                                                                    windows_->GetCommandBufferLevel(),
                                                                    index,
                                                                    instance_count,
                                                                    first_instance,
                                                                    counter_buffer_info,
                                                                    counter_buffer_offset,
                                                                    counter_offset,
                                                                    vertex_stride) });
    GFXRECON_ASSERT(success);
    SnapshotState(*entry_it->second);

    return entry_it->second.get();
}

void DrawCallsDumpingContext::FinalizeBeforeWindow(Index dc_index)
{
    if (options_.dump_resources_before)
    {
        // The parameters of the draw call are not stored yet
        FinalizeWindow(CommandOptions(dc_index));
    }
}

void DrawCallsDumpingContext::BeforeDraw(
    uint64_t dc_index, uint32_t vertex_count, uint32_t instance_count, uint32_t first_vertex, uint32_t first_instance)
{
    if (MustDumpDrawCall(dc_index))
    {
        FinalizeBeforeWindow(dc_index);
        InsertNewDrawParameters(dc_index, vertex_count, instance_count, first_vertex, first_instance);
    }
}

void DrawCallsDumpingContext::BeforeDrawIndexed(uint64_t dc_index,
                                                uint32_t index_count,
                                                uint32_t instance_count,
                                                uint32_t first_index,
                                                int32_t  vertex_offset,
                                                uint32_t first_instance)
{
    if (MustDumpDrawCall(dc_index))
    {
        FinalizeBeforeWindow(dc_index);
        InsertNewDrawIndexedParameters(
            dc_index, index_count, instance_count, first_index, vertex_offset, first_instance);
    }
}

void DrawCallsDumpingContext::BeforeDrawIndirect(
    uint64_t dc_index, const VulkanBufferInfo* buffer_info, VkDeviceSize offset, uint32_t draw_count, uint32_t stride)
{
    if (MustDumpDrawCall(dc_index))
    {
        FinalizeBeforeWindow(dc_index);
        InsertNewDrawIndirectParameters(dc_index, buffer_info, offset, draw_count, stride);
    }
}

void DrawCallsDumpingContext::BeforeDrawIndexedIndirect(
    uint64_t dc_index, const VulkanBufferInfo* buffer_info, VkDeviceSize offset, uint32_t draw_count, uint32_t stride)
{
    if (MustDumpDrawCall(dc_index))
    {
        FinalizeBeforeWindow(dc_index);
        InsertNewDrawIndexedIndirectParameters(dc_index, buffer_info, offset, draw_count, stride);
    }
}

void DrawCallsDumpingContext::BeforeDrawIndirectCount(uint64_t                              dc_index,
                                                      const VulkanBufferInfo*               buffer_info,
                                                      VkDeviceSize                          offset,
                                                      const VulkanBufferInfo*               count_buffer_info,
                                                      VkDeviceSize                          count_buffer_offset,
                                                      uint32_t                              max_draw_count,
                                                      uint32_t                              stride,
                                                      DrawCallsDumpingContext::DrawCallType drawcall_type)
{
    if (MustDumpDrawCall(dc_index))
    {
        FinalizeBeforeWindow(dc_index);
        InsertNewIndirectCountParameters(dc_index,
                                         buffer_info,
                                         offset,
                                         count_buffer_info,
                                         count_buffer_offset,
                                         max_draw_count,
                                         stride,
                                         drawcall_type);
    }
}

void DrawCallsDumpingContext::BeforeDrawIndexedIndirectCount(uint64_t                              dc_index,
                                                             const VulkanBufferInfo*               buffer_info,
                                                             VkDeviceSize                          offset,
                                                             const VulkanBufferInfo*               count_buffer_info,
                                                             VkDeviceSize                          count_buffer_offset,
                                                             uint32_t                              max_draw_count,
                                                             uint32_t                              stride,
                                                             DrawCallsDumpingContext::DrawCallType drawcall_type)
{
    if (MustDumpDrawCall(dc_index))
    {
        FinalizeBeforeWindow(dc_index);
        InsertNewDrawIndexedIndirectCountParameters(dc_index,
                                                    buffer_info,
                                                    offset,
                                                    count_buffer_info,
                                                    count_buffer_offset,
                                                    max_draw_count,
                                                    stride,
                                                    drawcall_type);
    }
}

void DrawCallsDumpingContext::BeforeDrawIndirectByteCount(uint64_t                dc_index,
                                                          uint32_t                instance_count,
                                                          uint32_t                first_instance,
                                                          const VulkanBufferInfo* counter_buffer_info,
                                                          VkDeviceSize            counter_buffer_offset,
                                                          uint32_t                counter_offset,
                                                          uint32_t                vertex_stride)
{
    if (MustDumpDrawCall(dc_index))
    {
        FinalizeBeforeWindow(dc_index);
        InsertNewDrawIndirectByteCountParameters(dc_index,
                                                 instance_count,
                                                 first_instance,
                                                 counter_buffer_info,
                                                 counter_buffer_offset,
                                                 counter_offset,
                                                 vertex_stride);
    }
}

void DrawCallsDumpingContext::AfterDraw(uint64_t dc_index)
{
    if (MustDumpDrawCall(dc_index))
    {
        const auto dc_params_entry = draw_call_params_.find(dc_index);
        GFXRECON_ASSERT(dc_params_entry != draw_call_params_.end());

        FinalizeWindow(dc_params_entry->second->options, dc_params_entry->second.get());
    }
}

VkResult DrawCallsDumpingContext::CopyDrawIndirectParameters(DrawCallParams& dc_params)
{
    GFXRECON_ASSERT(IsDrawCallIndirect(dc_params.type));

    // All helper functions called from here Open() scopes to issue api calls. Opening a scope here should avoid
    // triggering multiple callbacks
    util::MarkInjectedCommandsHelper injected_commands_scope;

    if (IsDrawCallIndirectByteCount(dc_params.type))
    {
        DrawCallParams::DrawCallParamsUnion::DrawIndirectByteCountParams& bc_params =
            dc_params.dc_params_union.draw_indirect_byte_count;

        // Create a buffer to copy the byte count into. The counter is copied each time a window of the draw call
        // closes (more than once when a secondary is executed multiple times or with --dump-resources-before) and
        // is fetched before the next one executes, so one buffer serves all the copies.
        const VkDeviceSize counter_size = sizeof(uint32_t);
        GFXRECON_ASSERT(bc_params.counter_buffer_offset + counter_size <= bc_params.counter_buffer_info->size);
        if (bc_params.new_counter_buffer == VK_NULL_HANDLE)
        {
            VkResult res =
                CreateVkBuffer(counter_size,
                               device_table_,
                               object_info_table_.GetVkDeviceInfo(bc_params.counter_buffer_info->parent_id)->handle,
                               nullptr,
                               nullptr,
                               replay_device_phys_mem_props_,
                               VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                               &bc_params.new_counter_buffer,
                               &bc_params.new_counter_memory);
            if (res != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("Failed cloning vk buffer (%s).", util::ToString<VkResult>(res).c_str())
                return res;
            }
        }

        // Inject a cmdCopyBuffer to copy the byte count into the new buffer
        const std::vector<VkBufferCopy> copy_region{ VkBufferCopy{ bc_params.counter_buffer_offset, 0, counter_size } };

        VkCommandBuffer cmd_buf = windows_->GetWorkCommandBuffer();
        CopyBufferAndBarrier(
            cmd_buf, device_table_, bc_params.counter_buffer_info->handle, bc_params.new_counter_buffer, copy_region);
    }
    else if (IsDrawCallIndirectCount(dc_params.type))
    {
        DrawCallParams::DrawCallParamsUnion::DrawIndirectCountParams& ic_params =
            dc_params.dc_params_union.draw_indirect_count;

        const uint32_t max_draw_count = ic_params.max_draw_count;

        // Not sure from spec if maxDrawCount can be zero. Assume it can
        if (!max_draw_count)
        {
            ic_params.actual_draw_count = 0;
            return VK_SUCCESS;
        }

        const uint32_t draw_call_params_size =
            IsDrawCallIndexed(dc_params.type) ? sizeof(VkDrawIndexedIndirectCommand) : sizeof(VkDrawIndirectCommand);

        // Create a buffer to copy the parameters buffer
        const uint32_t     param_buffer_stride = max_draw_count > 1 ? ic_params.stride : draw_call_params_size;
        const VkDeviceSize param_buffer_offset = ic_params.params_buffer_offset;
        const VkDeviceSize copy_buffer_size    = draw_call_params_size * max_draw_count;

        ic_params.new_params_buffer_size = copy_buffer_size;

        VkResult res =
            CreateVkBuffer(copy_buffer_size,
                           device_table_,
                           object_info_table_.GetVkDeviceInfo(ic_params.params_buffer_info->parent_id)->handle,
                           nullptr,
                           nullptr,
                           replay_device_phys_mem_props_,
                           VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                           &ic_params.new_params_buffer,
                           &ic_params.new_params_memory);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Failed cloning vk buffer (%s).", util::ToString<VkResult>(res).c_str())
            return res;
        }

        // Inject a cmdCopyBuffer to copy the draw params into the new buffer
        {
            std::vector<VkBufferCopy> regions(1);
            if (param_buffer_stride != draw_call_params_size)
            {
                // requires separate copies
                regions.resize(max_draw_count);

                VkDeviceSize src_offset = param_buffer_offset;
                VkDeviceSize dst_offset = 0;
                for (uint32_t i = 0; i < max_draw_count; ++i)
                {
                    regions[i].size = draw_call_params_size;

                    regions[i].srcOffset = src_offset;
                    src_offset += param_buffer_stride;

                    regions[i].dstOffset = dst_offset;
                    dst_offset += draw_call_params_size;
                }
            }
            else
            {
                regions[0].size      = copy_buffer_size;
                regions[0].srcOffset = param_buffer_offset;
                regions[0].dstOffset = 0;
            }

            VkCommandBuffer cmd_buf = windows_->GetWorkCommandBuffer();
            CopyBufferAndBarrier(
                cmd_buf, device_table_, ic_params.params_buffer_info->handle, ic_params.new_params_buffer, regions);
        }

        // Create a buffer to copy the draw count parameter
        const VkDeviceSize count_buffer_size = sizeof(uint32_t);
        assert(count_buffer_size <= ic_params.count_buffer_info->size);
        res = CreateVkBuffer(count_buffer_size,
                             device_table_,
                             object_info_table_.GetVkDeviceInfo(ic_params.count_buffer_info->parent_id)->handle,
                             nullptr,
                             nullptr,
                             replay_device_phys_mem_props_,
                             VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                             &ic_params.new_count_buffer,
                             &ic_params.new_count_memory);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Failed cloning vk buffer (%s).", util::ToString<VkResult>(res).c_str())
            return res;
        }

        // Inject a cmdCopyBuffer to copy the count into the new buffer
        const std::vector<VkBufferCopy> copy_region{ VkBufferCopy{
            ic_params.count_buffer_offset, 0, count_buffer_size } };

        VkCommandBuffer cmd_buf = windows_->GetWorkCommandBuffer();
        CopyBufferAndBarrier(
            cmd_buf, device_table_, ic_params.count_buffer_info->handle, ic_params.new_count_buffer, copy_region);
    }
    else
    {
        DrawCallParams::DrawCallParamsUnion::DrawIndirectParams& i_params = dc_params.dc_params_union.draw_indirect;

        const uint32_t draw_count = i_params.draw_count;

        // According to spec drawCount can be zero. Nothing to do in this case
        if (!draw_count)
        {
            return VK_SUCCESS;
        }

        const VkDeviceSize draw_call_params_size =
            IsDrawCallIndexed(dc_params.type) ? sizeof(VkDrawIndexedIndirectCommand) : sizeof(VkDrawIndirectCommand);

        // Create a buffer to copy the parameters buffer
        const VkDeviceSize param_buffer_stride = draw_count > 1 ? i_params.stride : draw_call_params_size;
        const VkDeviceSize param_buffer_offset = i_params.params_buffer_offset;
        const VkDeviceSize copy_buffer_size    = draw_call_params_size * draw_count;

        i_params.new_params_buffer_size = copy_buffer_size;

        VkResult res =
            CreateVkBuffer(copy_buffer_size,
                           device_table_,
                           object_info_table_.GetVkDeviceInfo(i_params.params_buffer_info->parent_id)->handle,
                           nullptr,
                           nullptr,
                           replay_device_phys_mem_props_,
                           VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                           &i_params.new_params_buffer,
                           &i_params.new_params_memory);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Failed cloning vk buffer (%s).", util::ToString<VkResult>(res).c_str())
            return res;
        }

        // Inject a cmdCopyBuffer to copy the draw params into the new buffer
        {
            std::vector<VkBufferCopy> regions(1);
            if (param_buffer_stride != draw_call_params_size)
            {
                // requires separate copies
                regions.resize(draw_count);

                VkDeviceSize src_offset = param_buffer_offset;
                VkDeviceSize dst_offset = 0;
                for (uint32_t i = 0; i < draw_count; ++i)
                {
                    regions[i].size = draw_call_params_size;

                    regions[i].srcOffset = src_offset;
                    src_offset += param_buffer_stride;

                    regions[i].dstOffset = dst_offset;
                    dst_offset += draw_call_params_size;
                }
            }
            else
            {
                regions[0].size      = copy_buffer_size;
                regions[0].srcOffset = i_params.params_buffer_offset;
                regions[0].dstOffset = 0;
            }

            VkCommandBuffer cmd_buf = windows_->GetWorkCommandBuffer();
            CopyBufferAndBarrier(
                cmd_buf, device_table_, i_params.params_buffer_info->handle, i_params.new_params_buffer, regions);
        }
    }

    return VK_SUCCESS;
}

static void SnapshotBoundDescriptors(DrawCallsDumpingContext::DrawCallParams& dc_params,
                                     const VulkanPipelineInfo*                bound_pipeline,
                                     const BoundDescriptorSets&               bound_descriptor_sets)
{
    if (dc_params.updated_referenced_descriptors || bound_descriptor_sets.empty() || bound_pipeline == nullptr)
    {
        return;
    }

    // Copy all bound descriptors that are compatible with the current pipeline layout
    for (const auto& [desc_set_index, set_info] : bound_descriptor_sets)
    {
        // Check against pipeline layout
        if (bound_pipeline->desc_set_layouts.size() <= desc_set_index)
        {
            continue;
        }

        for (const auto& [desc_binding_index, binding_info] : set_info)
        {
            // Check against pipeline layout
            const auto layout_entry = bound_pipeline->desc_set_layouts[desc_set_index].find(desc_binding_index);

            if (layout_entry == bound_pipeline->desc_set_layouts[desc_set_index].end() ||
                !(bound_pipeline->shader_stages & binding_info.stage_flags))
            {
                continue;
            }

            dc_params.referenced_descriptors[desc_set_index][desc_binding_index].desc_type = binding_info.desc_type;
            dc_params.referenced_descriptors[desc_set_index][desc_binding_index].stage_flags =
                (bound_pipeline->shader_stages & binding_info.stage_flags);

            switch (binding_info.desc_type)
            {
                case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
                case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
                case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
                case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
                {
                    for (const auto& [array_idx, img_info] : binding_info.image_info)
                    {
                        // Check against pipeline layout
                        if (layout_entry->second.count <= array_idx)
                        {
                            continue;
                        }

                        dc_params.referenced_descriptors[desc_set_index][desc_binding_index].image_info[array_idx] =
                            img_info;
                    }
                }
                break;

                case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
                case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
                {
                    for (const auto& [array_idx, buf_info] : binding_info.texel_buffer_view_info)
                    {
                        // Check against pipeline layout
                        if (layout_entry->second.count <= array_idx)
                        {
                            continue;
                        }

                        dc_params.referenced_descriptors[desc_set_index][desc_binding_index]
                            .texel_buffer_view_info[array_idx] = buf_info;
                    }
                }
                break;

                case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
                case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
                case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
                case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
                {
                    for (const auto& [array_idx, buf_info] : binding_info.buffer_info)
                    {
                        // Check against pipeline layout
                        if (layout_entry->second.count <= array_idx)
                        {
                            continue;
                        }

                        dc_params.referenced_descriptors[desc_set_index][desc_binding_index].buffer_info[array_idx] =
                            buf_info;
                    }
                }
                break;

                case VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK:
                {
                    dc_params.referenced_descriptors[desc_set_index][desc_binding_index].inline_uniform_block =
                        binding_info.inline_uniform_block;
                }
                break;

                case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
                {
                    for (const auto& [array_idx, as_info] : binding_info.acceleration_structs_khr_info)
                    {
                        dc_params.referenced_descriptors[desc_set_index][desc_binding_index]
                            .acceleration_structs_khr_info[array_idx] = as_info;
                    }
                }
                break;

                default:
                    break;
            }
        }
    }
}

static void CopyVertexInputStateInfo(DrawCallsDumpingContext::DrawCallParams&               dc_params,
                                     const VulkanPipelineInfo*                              bound_pipeline,
                                     const DrawCallsDumpingContext::VertexInputState&       dynamic_vertex_input_state,
                                     const DrawCallsDumpingContext::BoundVertexBuffersInfo& bound_vertex_buffers,
                                     const DrawCallsDumpingContext::BoundIndexBuffer&       bound_index_buffer)
{
    // params for this draw call are already updated or there's nothing to update
    if ((dc_params.updated_bound_vertex_buffers && dc_params.updated_bound_index_buffer) ||
        (bound_vertex_buffers.bound_vertex_buffer_per_binding.empty() && bound_index_buffer.buffer_info == nullptr))
    {
        return;
    }

    // Pipeline has no vertex binding and/or attribute information.
    // This can be a case of shader generated vertices, or vertex buffer is bound as a UBO
    if (bound_pipeline != nullptr &&
        (bound_pipeline->vertex_input_attribute_map.empty() && bound_pipeline->vertex_input_attribute_map.empty()) &&
        (!bound_pipeline->dynamic_vertex_input && !bound_pipeline->dynamic_vertex_binding_stride))
    {
        return;
    }

    // If VK_DYNAMIC_STATE_VERTEX_INPUT_EXT is enabled then get all vertex input state from
    // vkCmdSetVertexInputEXT
    if (bound_pipeline == nullptr || bound_pipeline->dynamic_vertex_input)
    {
        dc_params.vertex_input_state = dynamic_vertex_input_state;
    }
    else
    {
        if (bound_pipeline)
        {
            // Copy vertex input binding state
            dc_params.vertex_input_state.vertex_input_binding_map = bound_pipeline->vertex_input_binding_map;

            // If VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE_EXT is enabled, ignore strides from
            // pipeline and get them from vkCmdBindVertexBuffers2EXT instead
            if (bound_pipeline->dynamic_vertex_binding_stride)
            {
                for (auto& vb_binding : dc_params.vertex_input_state.vertex_input_binding_map)
                {
                    const uint32_t binding = vb_binding.first;
                    if (dynamic_vertex_input_state.vertex_input_binding_map.find(binding) !=
                        dynamic_vertex_input_state.vertex_input_binding_map.end())
                    {
                        const auto& binding_entry = dynamic_vertex_input_state.vertex_input_binding_map.find(binding);
                        if (binding_entry != dynamic_vertex_input_state.vertex_input_binding_map.end())
                        {
                            vb_binding.second.stride = binding_entry->second.stride;
                        }
                    }
                }
            }

            // Copy vertex attributes info
            dc_params.vertex_input_state.vertex_input_attribute_map = bound_pipeline->vertex_input_attribute_map;
        }
    }

    // Keep a copy of the bound vertex buffers information
    dc_params.referenced_vertex_buffers    = bound_vertex_buffers;
    dc_params.updated_bound_vertex_buffers = !bound_vertex_buffers.bound_vertex_buffer_per_binding.empty();

    if (DrawCallsDumpingContext::IsDrawCallIndexed(dc_params.type))
    {
        dc_params.referenced_index_buffer    = bound_index_buffer;
        dc_params.updated_bound_index_buffer = (bound_index_buffer.buffer_info != nullptr);
    }
}

void DrawCallsDumpingContext::SnapshotState(DrawCallParams& dc_params)
{
    dc_params.options = CommandOptions(dc_params.draw_call_index);

    gfxrecon::decode::SnapshotBoundDescriptors(dc_params, bound_gr_pipeline_, bound_descriptor_sets_gr_);

    // Copy vertex input information
    CopyVertexInputStateInfo(
        dc_params, bound_gr_pipeline_, dynamic_vertex_input_state_, bound_vertex_buffers_, bound_index_buffer_);

    // NOTE: for indirect draws, we defer copying the indirect command-buffer until FinalizeWindow
}

void DrawCallsDumpingContext::FinalizeWindow(const DumpResourcesCommandOptions&       command_options,
                                             DrawCallsDumpingContext::DrawCallParams* dc_params)
{
    assert(device_table_.IsValid());

    // A window that closes inside a render pass has had the render pass ended in its clone. Its render targets are
    // what gets dumped after the window executes.
    const std::shared_ptr<RenderPassContext> render_pass_context = windows_->EndRenderPassInWindow();
    if (render_pass_context != nullptr)
    {
        // Transition render targets into VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL
        TransitionRenderTargetLayouts(*render_pass_context, command_options);
    }

    if (windows_->IsPrimary())
    {
        // Copy indirect draw params.
        // In case --dump-resources-before-draw is set, since each dc_params (each entry in draw_call_params_)
        // represents both "before" and "after" case, we should do this only once. For the "before" commands dc_params
        // in FinalizeWindow() will be null so we distinguish between "before" and "after" and call
        // CopyDrawIndirectParameters() just once.
        if (dc_params != nullptr && IsDrawCallIndirect(dc_params->type))
        {
            CopyDrawIndirectParameters(*dc_params);
        }
    }

    windows_->EndWindow();
}

bool DrawCallsDumpingContext::MustDumpDrawCall(uint64_t index) const
{
    return windows_->IsNextSlot(index, WindowSlot::Kind::kDraw);
}

VkResult DrawCallsDumpingContext::DumpSlot(const WindowSlot& slot,
                                           size_t            window_index,
                                           VkQueue           queue,
                                           Index             submit_info_index,
                                           Index             submit_info_cmd_buf_index)
{
    GFXRECON_ASSERT(slot.kind == WindowSlot::Kind::kDraw);

    const Index dc_index = slot.index;

    auto dc_params_entry = draw_call_params_.find(dc_index);
    GFXRECON_ASSERT(dc_params_entry != draw_call_params_.end());

    DrawCallParams& dc_params = *dc_params_entry->second;
    GFXRECON_ASSERT(dc_params.draw_call_index == dc_index);

    uint64_t rp = 0;
    uint64_t sp = 0;
    if (slot.render_pass_context != nullptr)
    {
        rp = slot.render_pass_context->begin_block_index;
        sp = slot.subpass;
    }
    else
    {
        GFXRECON_LOG_ERROR("Could not correlate draw call with index %" PRIu64
                           " with a render pass. There might be an error with the provided draw call indices in "
                           "combination with the render pass indices.",
                           dc_index);
    }

    // Some things need to be dumped once. It shouldn't matter if this is for the "before" or "after" command buffer
    // but we need to distinguish between the two in order to make sure we make each thing once.
    const bool is_before_command =
        !options_.dump_resources_before || (options_.dump_resources_before && !(window_index % 2));

    // The last window of the draw call is the one that executes it: the "after" command buffer with
    // --dump-resources-before, otherwise its only one.
    const bool is_last_window = !options_.dump_resources_before || (window_index % 2);

    VkResult res = VK_SUCCESS;

    // Fetch draw params for all Indirect and IndirectCount draw calls from the buffers into the DrawCallParams.
    // The copy of the parameters is recorded in one of the windows of the draw call, which for a draw call of this
    // command buffer is the last one, so they are fetched once all the windows have executed.
    if (is_last_window)
    {
        res = FetchDrawIndirectParams(dc_params);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Fetching indirect draw parameters failed (%s).", util::ToString<VkResult>(res).c_str())
            return res;
        }
    }

    SecondaryIdentifiers secondary_indices;
    if (dc_params.command_buffer_level == DumpResourcesCommandBufferLevel::kSecondary)
    {
        // This map is updated in ExecuteSecondarySlot accordingly
        const auto entry = secondary_identifiers_.find(window_index);
        GFXRECON_ASSERT(entry != secondary_identifiers_.end());
        if (entry != secondary_identifiers_.end())
        {
            secondary_indices = entry->second;
            GFXRECON_ASSERT(secondary_indices.execute_cmds_index != UNDEFINED_INDEX);
            GFXRECON_ASSERT(secondary_indices.execute_cmds_cmd_buf_index != UNDEFINED_INDEX);
        }
    }

    const DumpedResourceBase dumped_resource_base(DumpResourcesPipelineStage::kGraphics,
                                                  bcb_index_,
                                                  dc_index,
                                                  qs_index_,
                                                  rp,
                                                  sp,
                                                  submit_info_index,
                                                  submit_info_cmd_buf_index,
                                                  secondary_indices.execute_cmds_index,
                                                  secondary_indices.execute_cmds_cmd_buf_index);

    // A DrawCallParams object is shared between every execution of the same secondary draw call, so the
    // resources dumped for a previous slot must not leak into this slot's entry. Reset once per slot: with
    // dump_resources_before the "after" command buffer appends to the entries created by the "before" one.
    if (is_before_command)
    {
        dc_params.dumped_resources.Reset();
        dc_params.dumped_resources.SetLocation(dumped_resource_base);
    }

    // Dump vertex/index buffers. The range an indirect draw call uses depends on its fetched parameters.
    if (dc_params.options.dump_vertex_index_buffer && is_last_window)
    {
        res = DumpVertexIndexBuffers(window_index, dc_params, dumped_resource_base);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Dumping vertex/index buffers failed (%s)", util::ToString<VkResult>(res).c_str())
            return res;
        }
    }

    // Dump render targets
    res = DumpRenderTargetAttachments(slot, window_index, dc_params, dumped_resource_base);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Dumping render target attachments failed (%s)", util::ToString<VkResult>(res).c_str())
        return res;
    }

    // Dump immutable resources
    if (dc_params.options.dump_all_descriptors && is_before_command)
    {
        res = DumpDescriptors(slot, dc_params, dumped_resource_base);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Dumping immutable resources failed (%s)", util::ToString<VkResult>(res).c_str())
            return res;
        }
    }

    if (is_last_window)
    {
        const VulkanDelegateDumpDrawCallContext draw_call_info{
            DumpResourcesPipelineStage::kGraphics, instance_table_, device_table_, &dc_params
        };

        delegate_.DumpDrawCallInfo(draw_call_info);

        DumpResourcesProgress::Advance();
    }

    res = RevertRenderTargetImageLayouts(queue, slot, dc_params.options);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Reverting render target attachments layouts failed(%s)",
                           util::ToString<VkResult>(res).c_str())
        return res;
    }

    return VK_SUCCESS;
}

void DrawCallsDumpingContext::ResetDumpedResources()
{
    // Clean up some state in case this command buffer is submitted again
    ResetFetchedIndirectParams();
    for (auto& rpc : render_pass_dumped_descriptors_)
    {
        rpc.second.Clear();
    }

    for (auto& dc_params : draw_call_params_)
    {
        dc_params.second->dumped_resources.Reset();
    }
}

void DrawCallsDumpingContext::TransitionRenderTargetLayouts(const RenderPassContext&           renderpass_context,
                                                            const DumpResourcesCommandOptions& command_options)
{
    VkCommandBuffer current_command_buffer = windows_->GetWorkCommandBuffer();

    // Insert pipeline barriers to flush render pass writes and transition render targets to LAYOUT_TRANSFER_SRC
    const auto& subpass_attachments = renderpass_context.render_targets.back();

    std::vector<VkImageMemoryBarrier> att_barriers;

    VkImageMemoryBarrier att_barrier;
    att_barrier.sType         = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    att_barrier.pNext         = nullptr;
    att_barrier.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    att_barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    att_barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    att_barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    att_barrier.newLayout           = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;

    GFXRECON_ASSERT(subpass_attachments.color_att_imgs.size() == subpass_attachments.color_attachment_layouts.size());
    for (size_t rt = 0; rt < subpass_attachments.color_att_imgs.size(); ++rt)
    {
        // Only the attachment that is going to be dumped needs to be transitioned. RevertRenderTargetImageLayouts
        // applies the same filter, so transitioning the rest would leave them stuck in TRANSFER_SRC_OPTIMAL.
        if (command_options.color_attachment_index != kUnspecifiedColorAttachment &&
            static_cast<size_t>(command_options.color_attachment_index) != rt)
        {
            continue;
        }

        auto* attachment_img_info = subpass_attachments.color_att_imgs[rt];
        GFXRECON_ASSERT(attachment_img_info != nullptr);
        att_barrier.oldLayout        = subpass_attachments.color_attachment_layouts[rt];
        att_barrier.image            = attachment_img_info->handle;
        att_barrier.subresourceRange = { graphics::GetFormatAspects(attachment_img_info->format),
                                         0,
                                         VK_REMAINING_MIP_LEVELS,
                                         0,
                                         VK_REMAINING_ARRAY_LAYERS };
        att_barriers.push_back(att_barrier);

        attachment_img_info->intermediate_layout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    }

    if (command_options.dump_depth && subpass_attachments.depth_att_img != nullptr)
    {
        auto* depth_att              = subpass_attachments.depth_att_img;
        att_barrier.oldLayout        = subpass_attachments.depth_attachment_layout;
        att_barrier.image            = depth_att->handle;
        att_barrier.subresourceRange = {
            graphics::GetFormatAspects(depth_att->format), 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS
        };
        att_barriers.push_back(att_barrier);

        depth_att->intermediate_layout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    }

    if (!att_barriers.empty())
    {
        auto injected = device_table_.Open();
        injected->CmdPipelineBarrier(current_command_buffer,
                                     VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
                                     VK_PIPELINE_STAGE_TRANSFER_BIT,
                                     0,
                                     0,
                                     nullptr,
                                     0,
                                     nullptr,
                                     GFXRECON_NARROWING_CAST(uint32_t, att_barriers.size()),
                                     att_barriers.data());
    }
}

VkResult DrawCallsDumpingContext::RevertRenderTargetImageLayouts(VkQueue                            queue,
                                                                 const WindowSlot&                  slot,
                                                                 const DumpResourcesCommandOptions& command_options)
{
    if (slot.render_pass_context == nullptr)
    {
        GFXRECON_LOG_ERROR("Could not correlate draw call with index %" PRIu64
                           " with a render pass. Skipping render target layout revert.",
                           slot.index);
        return VK_SUCCESS;
    }

    const auto&    render_pass_context = *slot.render_pass_context;
    const uint64_t sp                  = slot.subpass;
    GFXRECON_ASSERT(render_pass_context.render_targets.size() > sp);
    auto& render_targets = slot.render_pass_context->render_targets[sp];

    if (render_targets.color_att_imgs.empty() && render_targets.depth_att_img == nullptr)
    {
        return VK_SUCCESS;
    }

    auto injected = device_table_.Open();

    std::vector<VkImageMemoryBarrier> img_barriers;

    VkImageMemoryBarrier img_barrier;
    img_barrier.sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    img_barrier.pNext               = nullptr;
    img_barrier.srcAccessMask       = VK_ACCESS_TRANSFER_READ_BIT;
    img_barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    img_barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    img_barrier.oldLayout           = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    img_barrier.subresourceRange    = {
           VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS
    };

    bool depth_barrier = false;

    for (size_t i = 0; i < render_targets.color_att_imgs.size(); ++i)
    {
        if (command_options.color_attachment_index != kUnspecifiedColorAttachment &&
            static_cast<size_t>(command_options.color_attachment_index) != i)
        {
            continue;
        }

        VulkanImageInfo* image_info = render_targets.color_att_imgs[i];

        img_barrier.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
        img_barrier.newLayout     = render_targets.color_attachment_layouts[i];
        img_barrier.image         = image_info->handle;
        img_barriers.push_back(img_barrier);

        image_info->intermediate_layout = render_targets.color_attachment_layouts[i];
    }

    if (command_options.dump_depth && render_targets.depth_att_img != nullptr)
    {
        VulkanImageInfo* image_info = render_targets.depth_att_img;

        img_barrier.subresourceRange.aspectMask = graphics::GetFormatAspects(image_info->format);

        img_barrier.dstAccessMask =
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
        img_barrier.newLayout = render_targets.depth_attachment_layout;
        img_barrier.image     = image_info->handle;
        img_barriers.push_back(img_barrier);

        image_info->intermediate_layout = render_targets.depth_attachment_layout;
        depth_barrier                   = true;
    }

    if (!img_barriers.empty())
    {
        const VkCommandBufferBeginInfo bi{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, nullptr, 0, nullptr };
        VkResult                       res = injected.BeginCommandBuffer(aux_command_buffer_, &bi, __func__);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR(
                "(%s:%u) BeginCommandBuffer failed with %s", __FILE__, __LINE__, util::ToString<VkResult>(res).c_str());
            return res;
        }

        VkPipelineStageFlags dst_stages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        if (depth_barrier)
        {
            dst_stages |= VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        }

        injected->CmdPipelineBarrier(aux_command_buffer_,
                                     VK_PIPELINE_STAGE_TRANSFER_BIT,
                                     dst_stages,
                                     0,
                                     0,
                                     nullptr,
                                     0,
                                     nullptr,
                                     GFXRECON_NARROWING_CAST(uint32_t, img_barriers.size()),
                                     img_barriers.data());

        res = injected->EndCommandBuffer(aux_command_buffer_);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR(
                "(%s:%u) EndCommandBuffer failed with %s", __FILE__, __LINE__, util::ToString<VkResult>(res).c_str());
            return res;
        }

        VkSubmitInfo si;
        si.sType                = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        si.pNext                = nullptr;
        si.waitSemaphoreCount   = 0;
        si.pWaitSemaphores      = nullptr;
        si.pWaitDstStageMask    = nullptr;
        si.commandBufferCount   = 1;
        si.pCommandBuffers      = &aux_command_buffer_;
        si.signalSemaphoreCount = 0;
        si.pSignalSemaphores    = nullptr;

        const VulkanDeviceInfo* device_info =
            object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);
        assert(device_info);

        res = injected->ResetFences(device_info->handle, 1, &aux_fence_);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR(
                "(%s:%u) EndCommandBuffer failed with %s", __FILE__, __LINE__, util::ToString<VkResult>(res).c_str());
            return res;
        }

        res = injected->QueueSubmit(queue, 1, &si, aux_fence_);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR(
                "(%s:%u) QueueSubmit failed with %s", __FILE__, __LINE__, util::ToString<VkResult>(res).c_str());
            return res;
        }

        // Wait
        res = injected->WaitForFences(device_info->handle, 1, &aux_fence_, VK_TRUE, ~0UL);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR(
                "(%s:%u) WaitForFences failed with %s", __FILE__, __LINE__, util::ToString<VkResult>(res).c_str());
            return res;
        }
    }

    return VK_SUCCESS;
}

VkResult DrawCallsDumpingContext::DumpRenderTargetAttachments(const WindowSlot&         slot,
                                                              uint64_t                  cmd_buf_index,
                                                              DrawCallParams&           dc_params,
                                                              const DumpedResourceBase& dumped_resource_base)
{
    assert(device_table_.IsValid());

    const Index dc_index = slot.index;
    GFXRECON_ASSERT(dc_params.draw_call_index == dc_index);

    if (slot.render_pass_context == nullptr)
    {
        GFXRECON_LOG_ERROR("Draw call with index %" PRIu64 " is not correlated with a render pass. Skipping dump.",
                           dc_index);
        return VK_SUCCESS;
    }

    const auto&    render_pass_context = *slot.render_pass_context;
    const uint64_t sp                  = slot.subpass;
    GFXRECON_ASSERT(render_pass_context.render_targets.size() > sp);
    const auto& render_targets = render_pass_context.render_targets[sp];

    if (render_targets.color_att_imgs.empty() && render_targets.depth_att_img == nullptr)
    {
        return VK_SUCCESS;
    }

    assert(original_command_buffer_info_);
    assert(original_command_buffer_info_->parent_id != format::kNullHandleId);
    const VulkanDeviceInfo* device_info = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);
    assert(device_info);

    auto&      dumped_rts                = dc_params.dumped_resources.dumped_render_targets;
    const bool before_command            = options_.dump_resources_before && !(cmd_buf_index % 2);
    const bool insert_new_resource_entry = before_command || !options_.dump_resources_before;
    const bool has_depth                 = render_targets.depth_att_img != nullptr;

    VulkanDelegateDumpResourceContext res_info_base(instance_table_, device_table_, compressor_, before_command);
    res_info_base.command_parameters = &dc_params;

    // Dump color attachments
    for (size_t i = 0; i < render_targets.color_att_imgs.size(); ++i)
    {
        if (dc_params.options.color_attachment_index != kUnspecifiedColorAttachment &&
            static_cast<size_t>(dc_params.options.color_attachment_index) != i)
        {
            continue;
        }

        const VulkanImageInfo* image_info     = render_targets.color_att_imgs[i];
        const ImageDumpResult  can_dump_image = CanDumpImage(instance_table_,
                                                            device_info->parent,
                                                            image_info,
                                                            device_info->property_feature_info,
                                                            device_info->version_extension_info,
                                                            device_info->enabled_queue_family_flags);

        auto& dumped_rt = insert_new_resource_entry ? dumped_rts.emplace_back(dumped_resource_base,
                                                                              DumpResourceType::kRtv,
                                                                              static_cast<uint32_t>(i),
                                                                              before_command,
                                                                              image_info,
                                                                              can_dump_image)
                                                    : *(dumped_rts.begin() + i);
        if (can_dump_image != ImageDumpResult::kCanDump)
        {
            continue;
        }

        VulkanDelegateDumpResourceContext res_info = res_info_base;
        res_info.dumped_resource                   = &dumped_rt;
        res_info.dumped_data                       = VulkanDelegateImageDumpedData();
        auto& dumped_image_data                    = std::get<VulkanDelegateImageDumpedData>(res_info.dumped_data);

        const ImageSubresourceRanges subresource_range = {
            graphics::GetFormatAspects(image_info->format),
            0,
            dc_params.options.dump_all_image_subresources ? VK_REMAINING_MIP_LEVELS : 1,
            0,
            dc_params.options.dump_all_image_subresources ? VK_REMAINING_ARRAY_LAYERS : 1,
            0,
            REMAINING_Z_INDICES
        };
        VkResult res = DumpImage(before_command ? dumped_rt.dumped_image_before : dumped_rt.dumped_image,
                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                 dc_params.options.scale,
                                 dc_params.options.dump_raw_images,
                                 subresource_range,
                                 dumped_image_data.data,
                                 device_info,
                                 device_table_,
                                 instance_table_,
                                 object_info_table_);
        if (res == VK_SUCCESS)
        {
            delegate_.DumpResource(res_info);
        }
        else
        {
            dumped_rts.pop_back();

            if (res == VK_ERROR_FEATURE_NOT_PRESENT)
            {
                // Failures to dump images due to multisampling should be ok
                GFXRECON_LOG_WARNING("Image %" PRIu64 " could not be resolved (%s)",
                                     image_info->capture_id,
                                     util::ToString<VkFormat>(image_info->format).c_str())
            }
            else
            {
                GFXRECON_LOG_ERROR("Reading from render target image %" PRIu64 " failed (%s)",
                                   image_info->capture_id,
                                   util::ToString(res).c_str());

                return res;
            }
        }
    }

    // Dump depth attachment
    if (has_depth && dc_params.options.dump_depth)
    {
        const VulkanImageInfo* image_info = render_targets.depth_att_img;

        const ImageDumpResult can_dump_image = CanDumpImage(instance_table_,
                                                            device_info->parent,
                                                            image_info,
                                                            device_info->property_feature_info,
                                                            device_info->version_extension_info,
                                                            device_info->enabled_queue_family_flags);
        // The "before" depth target will be at the back() of the vector
        GFXRECON_ASSERT(image_info != nullptr);
        auto& dumped_rt = insert_new_resource_entry ? dumped_rts.emplace_back(dumped_resource_base,
                                                                              DumpResourceType::kDsv,
                                                                              DEPTH_ATTACHMENT,
                                                                              before_command,
                                                                              image_info,
                                                                              can_dump_image)
                                                    : dumped_rts.back();

        if (can_dump_image == ImageDumpResult::kCanDump)
        {
            VulkanDelegateDumpResourceContext res_info = res_info_base;
            res_info.dumped_resource                   = &dumped_rt;
            res_info.dumped_data                       = VulkanDelegateImageDumpedData();
            auto& dumped_image_data                    = std::get<VulkanDelegateImageDumpedData>(res_info.dumped_data);

            const ImageSubresourceRanges subresource_range = {
                graphics::GetFormatAspects(image_info->format),
                0,
                dc_params.options.dump_all_image_subresources ? VK_REMAINING_MIP_LEVELS : 1,
                0,
                dc_params.options.dump_all_image_subresources ? VK_REMAINING_ARRAY_LAYERS : 1,
                0,
                REMAINING_Z_INDICES
            };
            VkResult res = DumpImage(before_command ? dumped_rt.dumped_image_before : dumped_rt.dumped_image,
                                     VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                     dc_params.options.scale,
                                     dc_params.options.dump_raw_images,
                                     subresource_range,
                                     dumped_image_data.data,
                                     device_info,
                                     device_table_,
                                     instance_table_,
                                     object_info_table_);

            if (res == VK_SUCCESS)
            {
                delegate_.DumpResource(res_info);
            }
            else
            {
                dumped_rts.pop_back();

                if (res == VK_ERROR_FEATURE_NOT_PRESENT)
                {
                    // Failures to dump images due to multisampling should be ok
                    GFXRECON_LOG_WARNING("Image %" PRIu64 " could not be resolved (%s)",
                                         image_info->capture_id,
                                         util::ToString<VkFormat>(image_info->format).c_str())
                }
                else
                {
                    GFXRECON_LOG_ERROR("Reading from depth render target image %" PRIu64 " failed (%s)",
                                       image_info->capture_id,
                                       util::ToString(res).c_str());

                    return res;
                }
            }
        }
    }

    return VK_SUCCESS;
}

VkResult DrawCallsDumpingContext::DumpDescriptors(const WindowSlot&         slot,
                                                  DrawCallParams&           dc_params,
                                                  const DumpedResourceBase& dumped_resource_base)
{
    // Descriptors are deduplicated per render pass. Uncorrelated draw calls share the nullptr entry.
    RenderPassDumpedDescriptors& dumped_descriptors = render_pass_dumped_descriptors_[slot.render_pass_context.get()];

    // The files of an earlier draw call can be used only if they were dumped with the same options. If the options
    // of this draw call are different then we dump its descriptors again.
    if (dumped_descriptors.options != dc_params.options)
    {
        dumped_descriptors.Clear();
        dumped_descriptors.options = dc_params.options;
    }

    const Index                   dc_index = dc_params.draw_call_index;
    const decode::CommandLocation command_location(bcb_index_, qs_index_, dc_index);
    const auto&                   cmd_subresources_entry = dc_subresources_.find(command_location);

    // If there is no entry for this command index then we should dump all referenced descriptors
    const bool cull_resources = cmd_subresources_entry != dc_subresources_.end();

    // An empty descriptors array in the input json means that we don't want to dump any descriptors for this call
    if (cull_resources && cmd_subresources_entry->second.empty())
    {
        return VK_SUCCESS;
    }

    GFXRECON_ASSERT(original_command_buffer_info_);
    GFXRECON_ASSERT(original_command_buffer_info_->parent_id != format::kNullHandleId);
    const VulkanDeviceInfo* device_info = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);
    GFXRECON_ASSERT(device_info);
    VulkanDelegateDumpResourceContext res_info_base(instance_table_, device_table_, compressor_);
    res_info_base.command_parameters = &dc_params;

    // Filter requested descriptors based on which are actually relevant to this draw call
    const DescriptorImageSubresourcesVector* requested_descriptors =
        cull_resources ? &cmd_subresources_entry->second : nullptr;
    DescriptorImageSubresourcesVector descriptors_to_dump;
    CullDescriptors(object_info_table_,
                    dc_params.referenced_descriptors,
                    requested_descriptors,
                    dc_index,
                    dc_params.options.dump_all_image_subresources,
                    descriptors_to_dump);

    for (const auto& [desc_tuple, img_subres_range] : descriptors_to_dump)
    {
        const auto desc_set_entry = dc_params.referenced_descriptors.find(desc_tuple.set);
        GFXRECON_ASSERT(desc_set_entry != dc_params.referenced_descriptors.end());
        const auto& desc_set = desc_set_entry->second;

        const auto desc_binding_entry = desc_set.find(desc_tuple.binding);
        GFXRECON_ASSERT(desc_binding_entry != desc_set.end());
        const auto& desc_binding = desc_binding_entry->second;

        switch (desc_binding.desc_type)
        {
            case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
            case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
            case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
            case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
            {
                const auto img_desc_info_entry = desc_binding.image_info.find(desc_tuple.array_index);
                GFXRECON_ASSERT(img_desc_info_entry != desc_binding.image_info.end());
                const auto img_desc_info = img_desc_info_entry->second;
                if (img_desc_info.image_view_info != nullptr)
                {
                    const VulkanImageInfo* image_info =
                        object_info_table_.GetVkImageInfo(img_desc_info.image_view_info->image_id);
                    if (image_info == nullptr)
                    {
                        continue;
                    }

                    const ImageDumpResult can_dump_image = CanDumpImage(instance_table_,
                                                                        device_info->parent,
                                                                        image_info,
                                                                        device_info->property_feature_info,
                                                                        device_info->version_extension_info,
                                                                        device_info->enabled_queue_family_flags);

                    auto& new_dumped_desc =
                        dc_params.dumped_resources.dumped_descriptors.emplace_back(dumped_resource_base,
                                                                                   DumpResourceType::kImageDescriptor,
                                                                                   desc_binding.stage_flags,
                                                                                   desc_binding.desc_type,
                                                                                   desc_tuple,
                                                                                   image_info,
                                                                                   can_dump_image);

                    if (can_dump_image != ImageDumpResult::kCanDump)
                    {
                        continue;
                    }

                    auto&      new_dumped_image  = std::get<DumpedImage>(new_dumped_desc.dumped_resource);
                    const auto dumped_desc_entry = dumped_descriptors.image_descriptors.find(desc_tuple);
                    if (dumped_desc_entry == dumped_descriptors.image_descriptors.end() ||
                        dumped_desc_entry->second.image_info != image_info)
                    {
                        VulkanDelegateDumpResourceContext res_info = res_info_base;
                        res_info.dumped_resource                   = &new_dumped_desc;
                        res_info.dumped_data                       = VulkanDelegateImageDumpedData();
                        auto& image_raw_data = std::get<VulkanDelegateImageDumpedData>(res_info.dumped_data);

                        VkResult res = DumpImage(new_dumped_image,
                                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                                 dc_params.options.scale,
                                                 dc_params.options.dump_raw_images,
                                                 img_subres_range,
                                                 image_raw_data.data,
                                                 device_info,
                                                 device_table_,
                                                 instance_table_,
                                                 object_info_table_);
                        if (res != VK_SUCCESS)
                        {
                            dc_params.dumped_resources.dumped_descriptors.pop_back();

                            if (res == VK_ERROR_FEATURE_NOT_PRESENT)
                            {
                                // Failures to dump images due to multisampling should be ok
                                GFXRECON_LOG_WARNING("Image %" PRIu64 " could not be resolved (%s)",
                                                     image_info->capture_id,
                                                     util::ToString<VkFormat>(image_info->format).c_str())

                                return VK_SUCCESS;
                            }
                            else
                            {
                                GFXRECON_LOG_ERROR("Reading from image %" PRIu64 " failed (%s)",
                                                   image_info->capture_id,
                                                   util::ToString(res).c_str());

                                return res;
                            }
                        }

                        delegate_.DumpResource(res_info);
                        dumped_descriptors.image_descriptors.emplace(desc_tuple, new_dumped_image);
                    }
                    else
                    {
                        new_dumped_image = dumped_desc_entry->second;
                    }
                }
            }
            break;

            case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
            case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
            {
                const auto buf_desc_info_entry = desc_binding.texel_buffer_view_info.find(desc_tuple.array_index);
                GFXRECON_ASSERT(buf_desc_info_entry != desc_binding.texel_buffer_view_info.end());
                const auto buf_desc_info = buf_desc_info_entry->second;
                if (buf_desc_info == nullptr)
                {
                    continue;
                }

                const VulkanBufferInfo* buffer_info = object_info_table_.GetVkBufferInfo(buf_desc_info->buffer_id);
                if (buffer_info == nullptr)
                {
                    continue;
                }

                const VkDeviceSize offset = buf_desc_info->offset;
                const VkDeviceSize range  = buf_desc_info->range;
                const VkDeviceSize size   = range == VK_WHOLE_SIZE ? buffer_info->size - offset : range;

                auto& new_dumped_desc =
                    dc_params.dumped_resources.dumped_descriptors.emplace_back(dumped_resource_base,
                                                                               DumpResourceType::kBufferDescriptor,
                                                                               desc_binding.stage_flags,
                                                                               desc_binding.desc_type,
                                                                               desc_tuple,
                                                                               buffer_info->handle,
                                                                               buffer_info->capture_id,
                                                                               offset,
                                                                               size);

                const auto& dumped_desc_entry = dumped_descriptors.buffer_descriptors.find(desc_tuple);
                if (dumped_desc_entry == dumped_descriptors.buffer_descriptors.end() ||
                    dumped_desc_entry->second.buffer_info.capture_id != buffer_info->capture_id)
                {
                    const auto& new_dumped_buffer = std::get<DumpedBuffer>(new_dumped_desc.dumped_resource);
                    VulkanDelegateDumpResourceContext res_info = res_info_base;
                    res_info.dumped_resource                   = &new_dumped_desc;
                    res_info.dumped_data                       = VulkanDelegateBufferDumpedData();
                    auto& dumped_buffer_data = std::get<VulkanDelegateBufferDumpedData>(res_info.dumped_data);

                    VkResult res = DumpBuffer(new_dumped_buffer,
                                              dumped_buffer_data.data,
                                              device_info,
                                              device_table_,
                                              instance_table_,
                                              object_info_table_);
                    if (res != VK_SUCCESS)
                    {
                        GFXRECON_LOG_ERROR("Reading from buffer descriptor %" PRIu64 " failed (%s)",
                                           buffer_info->capture_id,
                                           util::ToString(res).c_str());

                        dc_params.dumped_resources.dumped_descriptors.pop_back();

                        return res;
                    }

                    delegate_.DumpResource(res_info);
                    dumped_descriptors.buffer_descriptors.emplace(desc_tuple, new_dumped_buffer);
                }
                else
                {
                    auto& new_dumped_buffer = std::get<DumpedBuffer>(new_dumped_desc.dumped_resource);
                    new_dumped_buffer       = dumped_desc_entry->second;
                }
            }
            break;

            case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
            case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
            case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
            case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
            {
                const auto desc_buf_info_entry = desc_binding.buffer_info.find(desc_tuple.array_index);
                GFXRECON_ASSERT(desc_buf_info_entry != desc_binding.buffer_info.end());
                const auto buf_desc_info = desc_buf_info_entry->second;

                const VulkanBufferInfo* buffer_info = buf_desc_info.buffer_info;
                if (buffer_info == nullptr)
                {
                    continue;
                }

                const VkDeviceSize offset = buf_desc_info.offset;
                const VkDeviceSize range  = buf_desc_info.range;
                const VkDeviceSize size   = range == VK_WHOLE_SIZE ? buffer_info->size - offset : range;

                auto& new_dumped_desc =
                    dc_params.dumped_resources.dumped_descriptors.emplace_back(dumped_resource_base,
                                                                               DumpResourceType::kBufferDescriptor,
                                                                               desc_binding.stage_flags,
                                                                               desc_binding.desc_type,
                                                                               desc_tuple,
                                                                               buffer_info->handle,
                                                                               buffer_info->capture_id,
                                                                               offset,
                                                                               size);

                const auto& dumped_desc_entry = dumped_descriptors.buffer_descriptors.find(desc_tuple);
                if (dumped_desc_entry == dumped_descriptors.buffer_descriptors.end() ||
                    dumped_desc_entry->second.buffer_info.capture_id != buffer_info->capture_id)
                {
                    const auto& new_dumped_buffer = std::get<DumpedBuffer>(new_dumped_desc.dumped_resource);
                    VulkanDelegateDumpResourceContext res_info = res_info_base;
                    res_info.dumped_resource                   = &new_dumped_desc;
                    res_info.dumped_data                       = VulkanDelegateBufferDumpedData();
                    auto& dumped_buffer_data = std::get<VulkanDelegateBufferDumpedData>(res_info.dumped_data);

                    VkResult res = DumpBuffer(new_dumped_buffer,
                                              dumped_buffer_data.data,
                                              device_info,
                                              device_table_,
                                              instance_table_,
                                              object_info_table_);
                    if (res != VK_SUCCESS)
                    {
                        GFXRECON_LOG_ERROR("Reading from buffer descriptor %" PRIu64 " failed (%s)",
                                           buffer_info->capture_id,
                                           util::ToString(res).c_str());

                        dc_params.dumped_resources.dumped_descriptors.pop_back();

                        return res;
                    }

                    delegate_.DumpResource(res_info);
                    dumped_descriptors.buffer_descriptors.emplace(desc_tuple, new_dumped_buffer);
                }
                else
                {
                    auto& new_dumped_buffer = std::get<DumpedBuffer>(new_dumped_desc.dumped_resource);
                    new_dumped_buffer       = dumped_desc_entry->second;
                }
            }
            break;

            case VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK:
            {
                GFXRECON_ASSERT(!desc_tuple.array_index);
                auto& new_dumped_desc = dc_params.dumped_resources.dumped_descriptors.emplace_back(
                    dumped_resource_base,
                    DumpResourceType::kInlineUniformBufferDescriptor,
                    desc_binding.stage_flags,
                    desc_binding.desc_type,
                    desc_tuple);

                VulkanDelegateDumpResourceContext res_info = res_info_base;
                res_info.dumped_resource                   = &new_dumped_desc;
                res_info.dumped_data                       = VulkanDelegateBufferDumpedData();
                auto& dumped_buffer_data = std::get<VulkanDelegateBufferDumpedData>(res_info.dumped_data);
                dumped_buffer_data.data  = desc_binding.inline_uniform_block;
                delegate_.DumpResource(res_info);
            }
            break;

            case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
            {
                const auto as_info_entry = desc_binding.acceleration_structs_khr_info.find(desc_tuple.array_index);
                GFXRECON_ASSERT(as_info_entry != desc_binding.acceleration_structs_khr_info.end());
                const auto as_info = as_info_entry->second;
                if (as_info == nullptr)
                {
                    continue;
                }

                GFXRECON_ASSERT(as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR);
                auto& new_dumped_desc = dc_params.dumped_resources.dumped_descriptors.emplace_back(
                    dumped_resource_base,
                    DumpResourceType::kAccelerationStructure,
                    desc_binding.stage_flags,
                    desc_binding.desc_type,
                    desc_tuple,
                    as_info,
                    dc_params.options.dump_build_as_input_buffers);

                auto&       new_dumped_as      = std::get<DumpedAccelerationStructure>(new_dumped_desc.dumped_resource);
                const auto& dumped_descs_entry = dumped_descriptors.acceleration_structures.find(desc_tuple);
                if (dumped_descs_entry == dumped_descriptors.acceleration_structures.end() ||
                    dumped_descs_entry->second.as_info->capture_id != as_info->capture_id)
                {
                    VulkanDelegateDumpResourceContext res_info = res_info_base;
                    res_info.dumped_resource                   = &new_dumped_desc;
                    res_info.dumped_data                       = VulkanDelegateAccelerationStructureDumpedData();
                    auto& dumped_as_data =
                        std::get<VulkanDelegateAccelerationStructureDumpedData>(res_info.dumped_data);

                    auto tlas_context_entry = acceleration_structures_context_.find(as_info);
                    GFXRECON_ASSERT(tlas_context_entry != acceleration_structures_context_.end());
                    AccelerationStructureDumpResourcesContext* tlas_context = tlas_context_entry->second.get();

                    VkResult res = DumpAccelerationStructure(new_dumped_as,
                                                             dumped_as_data.data,
                                                             tlas_context,
                                                             acceleration_structures_context_,
                                                             device_info,
                                                             device_table_,
                                                             object_info_table_,
                                                             *instance_table_,
                                                             device_contexts_);
                    if (res != VK_SUCCESS)
                    {
                        GFXRECON_LOG_ERROR("Dumping acceleration structure %" PRIu64 " failed (%s)",
                                           as_info->capture_id,
                                           util::ToString(res).c_str());
                        dc_params.dumped_resources.dumped_descriptors.pop_back();
                        return res;
                    }

                    delegate_.DumpResource(res_info);

                    // Stored once it is complete: this is a copy of what was dumped
                    dumped_descriptors.acceleration_structures.emplace(desc_tuple, new_dumped_as);
                }
                else
                {
                    new_dumped_as = dumped_descs_entry->second;
                }
            }
            break;

            case VK_DESCRIPTOR_TYPE_SAMPLER:
                break;

            default:
                GFXRECON_LOG_WARNING_ONCE("%s(): Descriptor type (%s) not handled",
                                          __func__,
                                          util::ToString<VkDescriptorType>(desc_binding.desc_type).c_str());
                break;
        }
    }

    return VK_SUCCESS;
}

VkResult DrawCallsDumpingContext::FetchDrawIndirectParams(DrawCallParams& dc_params)
{
    assert(original_command_buffer_info_);
    assert(original_command_buffer_info_->parent_id != format::kNullHandleId);
    const VulkanDeviceInfo* device_info = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);
    assert(device_info);

    const VulkanPhysicalDeviceInfo* phys_dev_info = object_info_table_.GetVkPhysicalDeviceInfo(device_info->parent_id);
    assert(phys_dev_info);

    graphics::VulkanResourcesUtil resource_util(device_info->handle,
                                                device_info->parent,
                                                device_table_,
                                                *instance_table_,
                                                device_info->property_feature_info,
                                                device_info->version_extension_info,
                                                device_info->enabled_queue_family_flags,
                                                *phys_dev_info->replay_device_info->memory_properties);

    if (!IsDrawCallIndirect(dc_params.type))
    {
        return VK_SUCCESS;
    }

    if (IsDrawCallIndirectByteCount(dc_params.type))
    {
        DrawCallParams::DrawCallParamsUnion::DrawIndirectByteCountParams& bc_params =
            dc_params.dc_params_union.draw_indirect_byte_count;

        // Fetch the byte count
        std::vector<uint8_t> data;
        VkResult res = resource_util.ReadFromBufferResource(bc_params.new_counter_buffer, sizeof(uint32_t), 0, data);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Reading from buffer resource failed (%s).", util::ToString<VkResult>(res).c_str())
            return res;
        }

        GFXRECON_ASSERT(data.size() == sizeof(uint32_t));
        util::platform::MemoryCopy(&bc_params.byte_count, sizeof(uint32_t), data.data(), data.size());

        // The vertex count as the draw call derives it: floor(max(0, byte count - counterOffset) / vertexStride).
        // A zero vertexStride is not valid usage.
        bc_params.vertex_count = (bc_params.byte_count > bc_params.counter_offset && bc_params.vertex_stride != 0)
                                     ? (bc_params.byte_count - bc_params.counter_offset) / bc_params.vertex_stride
                                     : 0;
    }
    else if (IsDrawCallIndirectCount(dc_params.type))
    {
        DrawCallParams::DrawCallParamsUnion::DrawIndirectCountParams& ic_params =
            dc_params.dc_params_union.draw_indirect_count;

        if (!ic_params.max_draw_count)
        {
            return VK_SUCCESS;
        }

        // Fetch draw count buffer
        std::vector<uint8_t> data;
        VkResult res = resource_util.ReadFromBufferResource(ic_params.new_count_buffer, sizeof(uint32_t), 0, data);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Reading from buffer resource failed (%s).", util::ToString<VkResult>(res).c_str())
            return res;
        }

        assert(data.size() == sizeof(uint32_t));
        assert(ic_params.actual_draw_count == std::numeric_limits<uint32_t>::max());
        util::platform::MemoryCopy(&ic_params.actual_draw_count, sizeof(uint32_t), data.data(), data.size());
        assert(ic_params.actual_draw_count != std::numeric_limits<uint32_t>::max());

        if (!ic_params.actual_draw_count)
        {
            return VK_SUCCESS;
        }

        const uint32_t actual_draw_count = ic_params.actual_draw_count;

        VkDeviceSize params_actual_size;
        if (IsDrawCallIndexed(dc_params.type))
        {
            assert(ic_params.draw_indexed_params == nullptr);
            ic_params.draw_indexed_params = new VkDrawIndexedIndirectCommand[actual_draw_count];
            if (ic_params.draw_indexed_params == nullptr)
            {
                return VK_ERROR_OUT_OF_HOST_MEMORY;
            }

            // Now we know the exact draw count. We can fetch the exact draw params instead of the whole buffer
            params_actual_size = sizeof(VkDrawIndexedIndirectCommand) * actual_draw_count;
        }
        else
        {
            assert(ic_params.draw_params == nullptr);
            ic_params.draw_params = new VkDrawIndirectCommand[actual_draw_count];
            if (ic_params.draw_params == nullptr)
            {
                return VK_ERROR_OUT_OF_HOST_MEMORY;
            }

            // Now we know the exact draw count. We can fetch the exact draw params instead of the whole buffer
            params_actual_size = sizeof(VkDrawIndirectCommand) * actual_draw_count;
        }

        // Fetch param buffers
        res = resource_util.ReadFromBufferResource(ic_params.new_params_buffer, params_actual_size, 0, data);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Reading from buffer resource failed (%s).", util::ToString<VkResult>(res).c_str())
            return res;
        }

        assert(data.size() == params_actual_size);
        if (IsDrawCallIndexed(dc_params.type))
        {
            util::platform::MemoryCopy(
                ic_params.draw_indexed_params, params_actual_size, data.data(), params_actual_size);
        }
        else
        {
            util::platform::MemoryCopy(ic_params.draw_params, params_actual_size, data.data(), params_actual_size);
        }
    }
    else
    {
        DrawCallParams::DrawCallParamsUnion::DrawIndirectParams& i_params = dc_params.dc_params_union.draw_indirect;

        if (!i_params.draw_count)
        {
            return VK_SUCCESS;
        }

        if (IsDrawCallIndexed(dc_params.type))
        {
            assert(i_params.draw_indexed_params == nullptr);
            i_params.draw_indexed_params = new VkDrawIndexedIndirectCommand[i_params.draw_count];
            if (i_params.draw_indexed_params == nullptr)
            {
                return VK_ERROR_OUT_OF_HOST_MEMORY;
            }
        }
        else
        {
            assert(i_params.draw_params == nullptr);
            i_params.draw_params = new VkDrawIndirectCommand[i_params.draw_count];
            if (i_params.draw_params == nullptr)
            {
                return VK_ERROR_OUT_OF_HOST_MEMORY;
            }
        }

        std::vector<uint8_t> params_data;
        VkResult             res = resource_util.ReadFromBufferResource(
            i_params.new_params_buffer, i_params.new_params_buffer_size, 0, params_data);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Reading from buffer resource failed (%s).", util::ToString<VkResult>(res).c_str())
            return res;
        }

        assert(params_data.size() == i_params.new_params_buffer_size);

        if (IsDrawCallIndexed(dc_params.type))
        {
            util::platform::MemoryCopy(
                i_params.draw_indexed_params, i_params.new_params_buffer_size, params_data.data(), params_data.size());
        }
        else
        {
            GFXRECON_ASSERT(dc_params.type == DrawCallType::kDrawIndirect);
            util::platform::MemoryCopy(
                i_params.draw_params, i_params.new_params_buffer_size, params_data.data(), params_data.size());
        }
    }

    return VK_SUCCESS;
}

VkResult DrawCallsDumpingContext::DumpVertexIndexBuffers(uint64_t                  cmd_buf_index,
                                                         DrawCallParams&           dc_params,
                                                         const DumpedResourceBase& dumped_resource_base)
{
    assert(original_command_buffer_info_);
    assert(original_command_buffer_info_->parent_id != format::kNullHandleId);
    const VulkanDeviceInfo* device_info = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);
    assert(device_info);

    MinMaxVertexIndex min_max_vertex_indices = { 0, 0 };
    bool              empty_draw_call        = false;

    VulkanDelegateDumpResourceContext res_info_base(instance_table_, device_table_, compressor_);
    res_info_base.command_parameters = &dc_params;

    // Dump index buffer
    if (IsDrawCallIndexed(dc_params.type) && dc_params.referenced_index_buffer.buffer_info != nullptr)
    {
        min_max_vertex_indices.min = std::numeric_limits<uint32_t>::max();

        struct DrawIndexedParams
        {
            uint32_t index_count;
            uint32_t first_index;
            int32_t  vertex_offset;
        };

        // Store all indexCount, firstIndex and vertexOffset used by all draw calls (in case of indirect)
        // associated with this index buffer. Then we will parse the index buffer using all these pairs
        // in order to detect the greatest index which should help calculate the size of the vertex buffer
        // actually used by the draw calls.
        std::vector<DrawIndexedParams> indexed_params;
        uint32_t                       abs_index_count = 0;

        if (IsDrawCallIndirect(dc_params.type))
        {
            if (IsDrawCallIndirectCount(dc_params.type))
            {
                const DrawCallParams::DrawCallParamsUnion::DrawIndirectCountParams& ic_params =
                    dc_params.dc_params_union.draw_indirect_count;
                empty_draw_call = !ic_params.actual_draw_count;

                if (ic_params.actual_draw_count)
                {
                    bool has_count = false;
                    assert(ic_params.draw_indexed_params != nullptr);
                    for (uint32_t d = 0; d < ic_params.actual_draw_count; ++d)
                    {
                        const uint32_t indirect_index_count    = ic_params.draw_indexed_params[d].indexCount;
                        const uint32_t indirect_instance_count = ic_params.draw_indexed_params[d].instanceCount;
                        if (indirect_index_count && indirect_instance_count)
                        {
                            const uint32_t indirect_first_index = ic_params.draw_indexed_params[d].firstIndex;
                            abs_index_count = std::max(abs_index_count, indirect_index_count + indirect_first_index);
                            indexed_params.emplace_back(
                                DrawIndexedParams{ indirect_index_count,
                                                   indirect_first_index,
                                                   ic_params.draw_indexed_params[d].vertexOffset });
                            has_count = true;
                        }
                    }
                    empty_draw_call = !has_count;
                }
            }
            else
            {
                const DrawCallParams::DrawCallParamsUnion::DrawIndirectParams& i_params =
                    dc_params.dc_params_union.draw_indirect;
                empty_draw_call = !i_params.draw_count;

                if (i_params.draw_count)
                {
                    bool has_count = false;
                    assert(i_params.draw_indexed_params != nullptr);
                    for (uint32_t d = 0; d < i_params.draw_count; ++d)
                    {
                        const uint32_t indirect_index_count    = i_params.draw_indexed_params[d].indexCount;
                        const uint32_t indirect_instance_count = i_params.draw_indexed_params[d].instanceCount;
                        if (indirect_index_count && indirect_instance_count)
                        {
                            const uint32_t indirect_first_index = i_params.draw_indexed_params[d].firstIndex;
                            abs_index_count = std::max(abs_index_count, indirect_index_count + indirect_first_index);
                            indexed_params.emplace_back(
                                DrawIndexedParams{ indirect_index_count,
                                                   indirect_first_index,
                                                   i_params.draw_indexed_params[d].vertexOffset });
                            has_count = true;
                        }
                    }
                    empty_draw_call = !has_count;
                }
            }
        }
        else
        {
            const uint32_t index_count = dc_params.dc_params_union.draw_indexed.indexCount;
            if (index_count && dc_params.dc_params_union.draw_indexed.instanceCount)
            {
                const uint32_t first_index = dc_params.dc_params_union.draw_indexed.firstIndex;
                empty_draw_call            = !index_count;
                abs_index_count            = index_count + first_index;

                indexed_params.emplace_back(
                    DrawIndexedParams{ index_count, first_index, dc_params.dc_params_union.draw_indexed.vertexOffset });
            }
        }

        if (abs_index_count)
        {
            const VkIndexType  index_type = dc_params.referenced_index_buffer.index_type;
            const uint32_t     index_size = VkIndexTypeToBytes(index_type);
            const VkDeviceSize offset     = dc_params.referenced_index_buffer.offset;

            // Check if the exact size has been provided by vkCmdBindIndexBuffer2
            VkDeviceSize total_size = (dc_params.referenced_index_buffer.size != 0)
                                          ? (dc_params.referenced_index_buffer.size)
                                          : (abs_index_count * index_size);

            // There is something wrong with the calculations if this is true
            assert(total_size <= dc_params.referenced_index_buffer.buffer_info->size - offset);
            if (total_size > dc_params.referenced_index_buffer.buffer_info->size - offset)
            {
                total_size = dc_params.referenced_index_buffer.buffer_info->size - offset;
            }

            auto& new_dumped_index_buffer = dc_params.dumped_resources.dumped_vertex_index_buffers.emplace_back(
                dumped_resource_base,
                DumpResourceType::kIndex,
                index_type,
                dc_params.referenced_index_buffer.buffer_info->handle,
                dc_params.referenced_index_buffer.buffer_info->capture_id,
                total_size,
                offset);

            VulkanDelegateDumpResourceContext res_info = res_info_base;
            res_info.dumped_resource                   = &new_dumped_index_buffer;
            res_info.dumped_data                       = VulkanDelegateBufferDumpedData();
            auto& dumped_buffer_data                   = std::get<VulkanDelegateBufferDumpedData>(res_info.dumped_data);

            VkResult res = DumpBuffer(new_dumped_index_buffer.buffer,
                                      dumped_buffer_data.data,
                                      device_info,
                                      device_table_,
                                      instance_table_,
                                      object_info_table_);
            if (res != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("Reading from index buffer resource failed (%s).",
                                   util::ToString<VkResult>(res).c_str())

                dc_params.dumped_resources.dumped_vertex_index_buffers.erase(
                    dc_params.dumped_resources.dumped_vertex_index_buffers.end() - 1);

                return res;
            }

            delegate_.DumpResource(res_info);

            // Parse all indices in order to find the smallest and greatest index
            for (const auto& params : indexed_params)
            {
                MinMaxVertexIndex min_max_indices = FindMinMaxVertexIndices(
                    dumped_buffer_data.data, params.index_count, params.first_index, params.vertex_offset, index_type);

                min_max_vertex_indices.min = std::min(min_max_indices.min, min_max_vertex_indices.min);
                min_max_vertex_indices.max = std::max(min_max_indices.max, min_max_vertex_indices.max);
            }
        }
    }

    // Dump vertex buffer
    if (!empty_draw_call && !dc_params.referenced_vertex_buffers.bound_vertex_buffer_per_binding.empty())
    {
        uint32_t vertex_count   = 0;
        uint32_t instance_count = 0;
        uint32_t first_vertex   = 0;
        uint32_t first_instance = 0;

        if (IsDrawCallIndexed(dc_params.type))
        {
            // For indexed draw calls the greatest vertex index will be used as the max vertex count
            GFXRECON_ASSERT(min_max_vertex_indices.max >= min_max_vertex_indices.min);
            vertex_count = (min_max_vertex_indices.max - min_max_vertex_indices.min) + 1;

            if (IsDrawCallIndirect(dc_params.type))
            {
                if (IsDrawCallIndirectCount(dc_params.type))
                {
                    const DrawCallParams::DrawCallParamsUnion::DrawIndirectCountParams& ic_params =
                        dc_params.dc_params_union.draw_indirect_count;

                    if (ic_params.actual_draw_count)
                    {
                        assert(ic_params.draw_indexed_params != nullptr);
                        assert(ic_params.draw_params == nullptr);
                        for (uint32_t d = 0; d < ic_params.actual_draw_count; ++d)
                        {
                            instance_count = std::max(instance_count, ic_params.draw_indexed_params[d].instanceCount);
                            first_instance = std::min(first_instance, ic_params.draw_indexed_params[d].firstInstance);
                        }
                    }
                }
                else
                {
                    const DrawCallParams::DrawCallParamsUnion::DrawIndirectParams& i_params =
                        dc_params.dc_params_union.draw_indirect;

                    if (i_params.draw_count)
                    {
                        assert(i_params.draw_indexed_params != nullptr);
                        assert(i_params.draw_params == nullptr);
                        for (uint32_t d = 0; d < i_params.draw_count; ++d)
                        {
                            instance_count = std::max(instance_count, i_params.draw_indexed_params[d].instanceCount);
                            first_instance = std::min(first_instance, i_params.draw_indexed_params[d].firstInstance);
                        }
                    }
                }
            }
            else
            {
                instance_count = dc_params.dc_params_union.draw_indexed.instanceCount;
                first_instance = dc_params.dc_params_union.draw_indexed.firstInstance;
            }
        }
        else
        {
            if (IsDrawCallIndirectByteCount(dc_params.type))
            {
                const DrawCallParams::DrawCallParamsUnion::DrawIndirectByteCountParams& bc_params =
                    dc_params.dc_params_union.draw_indirect_byte_count;

                // The effective firstVertex of these draw calls is zero
                if (bc_params.instance_count)
                {
                    vertex_count   = bc_params.vertex_count;
                    instance_count = bc_params.instance_count;
                    first_instance = bc_params.first_instance;
                }
            }
            else if (IsDrawCallIndirect(dc_params.type))
            {
                first_vertex = std::numeric_limits<uint32_t>::max();

                if (IsDrawCallIndirectCount(dc_params.type))
                {
                    const DrawCallParams::DrawCallParamsUnion::DrawIndirectCountParams& ic_params =
                        dc_params.dc_params_union.draw_indirect_count;

                    if (ic_params.actual_draw_count)
                    {
                        assert(ic_params.draw_params != nullptr);
                        assert(ic_params.draw_indexed_params == nullptr);
                        for (uint32_t d = 0; d < ic_params.actual_draw_count; ++d)
                        {
                            if (ic_params.draw_params[d].vertexCount && ic_params.draw_params[d].instanceCount)
                            {
                                vertex_count   = std::max(vertex_count, ic_params.draw_params[d].vertexCount);
                                instance_count = std::max(instance_count, ic_params.draw_params[d].instanceCount);
                                first_vertex   = std::min(first_vertex, ic_params.draw_params[d].firstVertex);
                                first_instance = std::min(first_instance, ic_params.draw_params[d].firstInstance);
                            }
                        }
                    }
                }
                else
                {
                    const DrawCallParams::DrawCallParamsUnion::DrawIndirectParams& i_params =
                        dc_params.dc_params_union.draw_indirect;

                    if (i_params.draw_count)
                    {
                        assert(i_params.draw_params != nullptr);
                        assert(i_params.draw_indexed_params == nullptr);
                        for (uint32_t d = 0; d < i_params.draw_count; ++d)
                        {
                            if (i_params.draw_params[d].vertexCount && i_params.draw_params[d].instanceCount)
                            {
                                vertex_count   = std::max(vertex_count, i_params.draw_params[d].vertexCount);
                                instance_count = std::max(instance_count, i_params.draw_params[d].instanceCount);
                                first_vertex   = std::min(first_vertex, i_params.draw_params[d].firstVertex);
                                first_instance = std::min(first_instance, i_params.draw_params[d].firstInstance);
                            }
                        }
                    }
                }

                if (first_vertex == std::numeric_limits<uint32_t>::max())
                {
                    first_vertex = 0;
                }
            }
            else
            {
                vertex_count   = dc_params.dc_params_union.draw.vertexCount;
                instance_count = dc_params.dc_params_union.draw.instanceCount;
                first_vertex   = dc_params.dc_params_union.draw.firstVertex;
                first_instance = dc_params.dc_params_union.draw.firstInstance;
            }
        }

        if (vertex_count)
        {
            for (const auto& [binding_index, binding_desc] : dc_params.vertex_input_state.vertex_input_binding_map)
            {
                auto vb_entry_it =
                    dc_params.referenced_vertex_buffers.bound_vertex_buffer_per_binding.find(binding_index);
                GFXRECON_ASSERT(vb_entry_it !=
                                dc_params.referenced_vertex_buffers.bound_vertex_buffer_per_binding.end());

                // For some reason there was no buffer bound for this binding
                if (vb_entry_it == dc_params.referenced_vertex_buffers.bound_vertex_buffer_per_binding.end())
                {
                    continue;
                }

                auto& vb_entry = vb_entry_it->second;

                // Buffers can be NULL
                if (vb_entry.buffer_info == nullptr)
                {
                    continue;
                }

                // Check if an attribute references this binding
                if (!dc_params.options.dump_unused_vertex_bindings &&
                    !dc_params.vertex_input_state.IsVertexBindingReferenced(binding_index))
                {
                    continue;
                }

                const uint32_t count =
                    binding_desc.inputRate == VK_VERTEX_INPUT_RATE_VERTEX ? vertex_count : instance_count;
                VkDeviceSize total_size = 0;
                VkDeviceSize binding_stride;

                if (vb_entry.size)
                {
                    // Exact size was provided by vkCmdBindVertexBuffers2
                    total_size     = vb_entry.size;
                    binding_stride = vb_entry.stride;
                }
                else
                {
                    binding_stride = binding_desc.stride;
                    if (binding_stride)
                    {
                        total_size = count * binding_stride;
                    }
                    else
                    {
                        // According to the spec providing a VkVertexInputBindingDescription.stride equal to zero is
                        // valid. In these cases we will assume that information for only 1 vertex will be consumed
                        // (since we can't tell where the next one is located). So calculate the total size of all
                        // attributes that are using that binding and use that as the size of the vertex information
                        // for 1 vertex.
                        for (const auto& [location, input_attrib_desc] :
                             dc_params.vertex_input_state.vertex_input_attribute_map)
                        {
                            if (input_attrib_desc.binding != binding_index)
                            {
                                continue;
                            }

                            const VkDeviceSize input_attrib_size =
                                vkuFormatTexelBlockSize(input_attrib_desc.format) + input_attrib_desc.offset;
                            total_size = std::max(total_size, input_attrib_size);
                        }

                        if (!total_size)
                        {
                            continue;
                        }
                    }
                }

                // Calculate offset including vertexOffset
                VkDeviceSize offset = vb_entry.offset;
                offset +=
                    (binding_desc.inputRate == VK_VERTEX_INPUT_RATE_VERTEX ? min_max_vertex_indices.min + first_vertex
                                                                           : first_instance) *
                    binding_stride;

                GFXRECON_ASSERT(total_size <= vb_entry.buffer_info->size - offset);
                // There is something wrong with the calculations if this is true
                if (total_size > vb_entry.buffer_info->size - offset)
                {
                    total_size = vb_entry.buffer_info->size - offset;
                }

                auto& new_dumped_vertex_buffer = dc_params.dumped_resources.dumped_vertex_index_buffers.emplace_back(
                    dumped_resource_base,
                    DumpResourceType::kVertex,
                    binding_index,
                    vb_entry.buffer_info->handle,
                    vb_entry.buffer_info->capture_id,
                    total_size,
                    offset);

                VulkanDelegateDumpResourceContext res_info = res_info_base;
                res_info.dumped_resource                   = &new_dumped_vertex_buffer;
                res_info.dumped_data                       = VulkanDelegateBufferDumpedData();
                auto& dumped_buffer_data = std::get<VulkanDelegateBufferDumpedData>(res_info.dumped_data);

                VkResult res = DumpBuffer(new_dumped_vertex_buffer.buffer,
                                          dumped_buffer_data.data,
                                          device_info,
                                          device_table_,
                                          instance_table_,
                                          object_info_table_);
                if (res != VK_SUCCESS)
                {
                    GFXRECON_LOG_ERROR("Reading from vertex buffer resource failed (%s).",
                                       util::ToString<VkResult>(res).c_str())

                    dc_params.dumped_resources.dumped_vertex_index_buffers.erase(
                        dc_params.dumped_resources.dumped_vertex_index_buffers.end() - 1);

                    return res;
                }

                delegate_.DumpResource(res_info);
            }
        }
    }

    return VK_SUCCESS;
}

VkResult DrawCallsDumpingContext::BeginCommandBuffer(const VulkanCommandBufferInfo*             orig_cmd_buf_info,
                                                     const graphics::VulkanInjectedDeviceCalls& dev_table,
                                                     const graphics::VulkanInstanceTable*       inst_table)
{
    VkResult res = DumpingContextBase::BeginCommandBuffer(orig_cmd_buf_info, dev_table, inst_table);
    if (res != VK_SUCCESS)
    {
        return res;
    }

    const VulkanDeviceInfo* device_info = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);

    // Allocate auxiliary command buffer
    const VulkanCommandPoolInfo* cb_pool_info = object_info_table_.GetVkCommandPoolInfo(orig_cmd_buf_info->pool_id);

    const VkCommandBufferAllocateInfo ai{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
                                          nullptr,
                                          cb_pool_info->handle,
                                          windows_->IsPrimary() ? VK_COMMAND_BUFFER_LEVEL_PRIMARY
                                                                : VK_COMMAND_BUFFER_LEVEL_SECONDARY,
                                          1 };

    auto injected = dev_table.Open();
    res           = injected->AllocateCommandBuffers(device_info->handle, &ai, &aux_command_buffer_);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("AllocateCommandBuffers failed with %s", util::ToString<VkResult>(res).c_str());
        return res;
    }

    const VkFenceCreateInfo ci = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, 0 };
    res                        = injected->CreateFence(device_info->handle, &ci, nullptr, &aux_fence_);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("CreateFence failed with %s", util::ToString<VkResult>(res).c_str());
        return res;
    }

    return VK_SUCCESS;
}

void DrawCallsDumpingContext::PushDescriptorSet(
    VkShaderStageFlags                                        stage_flags,
    uint32_t                                                  set,
    uint32_t                                                  descriptor_write_count,
    const StructPointerDecoder<Decoded_VkWriteDescriptorSet>* p_descriptor_writes)
{
    const std::vector<VkPipelineBindPoint> pipeline_bind_points =
        graphics::ShaderStageFlagsToPipelineBindPoints(stage_flags);
    if (std::find(pipeline_bind_points.begin(), pipeline_bind_points.end(), VK_PIPELINE_BIND_POINT_GRAPHICS) ==
        pipeline_bind_points.end())
    {
        return;
    }

    auto& bound_desc_set = bound_descriptor_sets_gr_[set];
    HandleDescriptorUpdate(
        object_info_table_, descriptor_write_count, p_descriptor_writes, &bound_desc_set, stage_flags);
}

void DrawCallsDumpingContext::PushDescriptorSetWithTemplate(const VulkanDescriptorUpdateTemplateInfo* template_info,
                                                            uint32_t                                  set,
                                                            const DescriptorUpdateTemplateDecoder*    data)
{
    if (template_info->pipeline_bind_point != VK_PIPELINE_BIND_POINT_GRAPHICS)
    {
        return;
    }

    HandleDescriptorUpdateWithTemplate(object_info_table_,
                                       template_info,
                                       data,
                                       &bound_descriptor_sets_gr_[set],
                                       PipelineBindPointToShaderStageFlags(template_info->pipeline_bind_point));
}

void DrawCallsDumpingContext::BindDescriptorSets(
    VkPipelineBindPoint                                pipeline_bind_point,
    uint32_t                                           first_set,
    const std::vector<const VulkanDescriptorSetInfo*>& descriptor_sets_infos,
    uint32_t                                           dynamicOffsetCount,
    const uint32_t*                                    pDynamicOffsets)
{
    if (pipeline_bind_point != VK_PIPELINE_BIND_POINT_GRAPHICS)
    {
        return;
    }

    uint32_t dynamic_offset_index = 0;
    GFXRECON_CHECK_CONVERSION_DATA_LOSS(uint32_t, (first_set + descriptor_sets_infos.size()));
    for (uint32_t i = 0; i < descriptor_sets_infos.size(); ++i)
    {
        const uint32_t set_index = first_set + i;

        if (descriptor_sets_infos[i] != nullptr)
        {
            bound_descriptor_sets_gr_[set_index] = descriptor_sets_infos[i]->descriptors;

            if (dynamicOffsetCount && pDynamicOffsets != nullptr)
            {
                for (auto& [binding_index, binding] : bound_descriptor_sets_gr_[set_index])
                {
                    if (binding.desc_type == VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC ||
                        binding.desc_type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC)
                    {
                        for (auto& [array_index, buf_info] : binding.buffer_info)
                        {
                            buf_info.offset += pDynamicOffsets[dynamic_offset_index];
                            ++dynamic_offset_index;
                        }
                    }
                }
            }
        }
    }

    assert((dynamic_offset_index == dynamicOffsetCount && pDynamicOffsets != nullptr) || (!dynamic_offset_index));
}

void DrawCallsDumpingContext::BindPipeline(VkPipelineBindPoint pipeline_bind_point, const VulkanPipelineInfo* pipeline)
{
    if (pipeline_bind_point != VK_PIPELINE_BIND_POINT_GRAPHICS)
    {
        return;
    }

    bound_gr_pipeline_ = pipeline;
}

void DrawCallsDumpingContext::BindVertexBuffers(uint64_t                                    index,
                                                uint32_t                                    firstBinding,
                                                const std::vector<const VulkanBufferInfo*>& buffer_infos,
                                                const VkDeviceSize*                         pOffsets)
{
    if (buffer_infos.empty())
    {
        return;
    }

    for (size_t i = 0; i < buffer_infos.size(); ++i)
    {
        const auto binding = static_cast<uint32_t>(firstBinding + i);
        bound_vertex_buffers_.bound_vertex_buffer_per_binding[binding].buffer_info = buffer_infos[i];
        bound_vertex_buffers_.bound_vertex_buffer_per_binding[binding].offset      = pOffsets[i];
        bound_vertex_buffers_.bound_vertex_buffer_per_binding[binding].size        = 0;
        bound_vertex_buffers_.bound_vertex_buffer_per_binding[binding].stride      = 0;
    }
}

void DrawCallsDumpingContext::BindVertexBuffers2(uint64_t                                    index,
                                                 uint32_t                                    first_binding,
                                                 const std::vector<const VulkanBufferInfo*>& buffer_infos,
                                                 const VkDeviceSize*                         pOffsets,
                                                 const VkDeviceSize*                         pSizes,
                                                 const VkDeviceSize*                         pStrides)
{
    if (buffer_infos.empty())
    {
        return;
    }

    for (size_t i = 0; i < buffer_infos.size(); ++i)
    {
        VkDeviceSize buffer_size = 0;
        if (pSizes != nullptr && buffer_infos[i] != nullptr)
        {
            if (pSizes[i] == VK_WHOLE_SIZE)
            {
                assert(buffer_infos[i]->size > pOffsets[i]);
                buffer_size = buffer_infos[i]->size - pOffsets[i];
            }
            else
            {
                buffer_size = pSizes[i];
            }
        }

        const auto binding = static_cast<uint32_t>(first_binding + i);
        bound_vertex_buffers_.bound_vertex_buffer_per_binding[binding].buffer_info = buffer_infos[i];
        bound_vertex_buffers_.bound_vertex_buffer_per_binding[binding].offset      = pOffsets[i];
        bound_vertex_buffers_.bound_vertex_buffer_per_binding[binding].stride = pStrides != nullptr ? pStrides[i] : 0;
        if (pSizes != nullptr)
        {
            bound_vertex_buffers_.bound_vertex_buffer_per_binding[binding].size = buffer_size;
        }
    }
}

void DrawCallsDumpingContext::SetVertexInput(uint32_t                                   vertexBindingDescriptionCount,
                                             const VkVertexInputBindingDescription2EXT* pVertexBindingDescriptions,
                                             uint32_t                                   vertexAttributeDescriptionCount,
                                             const VkVertexInputAttributeDescription2EXT* pVertexAttributeDescriptions)
{
    for (uint32_t i = 0; i < vertexBindingDescriptionCount; ++i)
    {
        const VkVertexInputBindingDescription2EXT& input_binding_description = pVertexBindingDescriptions[i];
        GFXRECON_ASSERT(input_binding_description.stride != 0);
        dynamic_vertex_input_state_.vertex_input_binding_map[input_binding_description.binding].inputRate =
            input_binding_description.inputRate;
        dynamic_vertex_input_state_.vertex_input_binding_map[input_binding_description.binding].stride =
            input_binding_description.stride;
    }

    for (uint32_t i = 0; i < vertexAttributeDescriptionCount; ++i)
    {
        const VkVertexInputAttributeDescription2EXT& attribute_description = pVertexAttributeDescriptions[i];
        dynamic_vertex_input_state_.vertex_input_attribute_map[attribute_description.location].binding =
            attribute_description.binding;
        dynamic_vertex_input_state_.vertex_input_attribute_map[attribute_description.location].format =
            attribute_description.format;
        dynamic_vertex_input_state_.vertex_input_attribute_map[attribute_description.location].offset =
            attribute_description.offset;
    }
}

void DrawCallsDumpingContext::BindIndexBuffer(
    uint64_t index, const VulkanBufferInfo* buffer_info, VkDeviceSize offset, VkIndexType index_type, VkDeviceSize size)
{
    VkDeviceSize index_buffer_size = 0;
    if (size)
    {
        if (size == VK_WHOLE_SIZE && buffer_info != nullptr)
        {
            assert(buffer_info->size > offset);
            index_buffer_size = buffer_info->size - offset;
        }
        else
        {
            index_buffer_size = size;
        }
    }

    bound_index_buffer_.buffer_info = buffer_info;
    bound_index_buffer_.offset      = offset;
    bound_index_buffer_.index_type  = index_type;
    bound_index_buffer_.size        = index_buffer_size;
}

void DrawCallsDumpingContext::ResetFetchedIndirectParams()
{
    for (auto& dc_param_entry : draw_call_params_)
    {
        DrawCallParams& dc_params = *dc_param_entry.second;
        if (IsDrawCallIndirect(dc_params.type))
        {
            if (IsDrawCallIndirectByteCount(dc_params.type))
            {
                DrawCallParams::DrawCallParamsUnion::DrawIndirectByteCountParams& bc_params =
                    dc_params.dc_params_union.draw_indirect_byte_count;

                bc_params.byte_count   = 0;
                bc_params.vertex_count = 0;
            }
            else if (IsDrawCallIndirectCount(dc_params.type))
            {
                DrawCallParams::DrawCallParamsUnion::DrawIndirectCountParams& ic_params =
                    dc_params.dc_params_union.draw_indirect_count;

                if (ic_params.draw_params != nullptr)
                {
                    delete[] ic_params.draw_params;
                    ic_params.draw_params = nullptr;
                }

                if (ic_params.draw_indexed_params != nullptr)
                {
                    delete[] ic_params.draw_indexed_params;
                    ic_params.draw_indexed_params = nullptr;
                }

                ic_params.actual_draw_count = std::numeric_limits<uint32_t>::max();
            }
            else
            {
                DrawCallParams::DrawCallParamsUnion::DrawIndirectParams& i_params =
                    dc_params.dc_params_union.draw_indirect;

                if (i_params.draw_params != nullptr)
                {
                    delete[] i_params.draw_params;
                    i_params.draw_params = nullptr;
                }

                if (i_params.draw_indexed_params != nullptr)
                {
                    delete[] i_params.draw_indexed_params;
                    i_params.draw_indexed_params = nullptr;
                }
            }
        }
    }
}

void DrawCallsDumpingContext::ReleaseIndirectParams()
{
    assert(original_command_buffer_info_);
    assert(original_command_buffer_info_->parent_id != format::kNullHandleId);
    const VulkanDeviceInfo* device_info = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);

    if (device_info == nullptr)
    {
        return;
    }

    auto injected = device_table_.Open();

    for (auto& dc_param_entry : draw_call_params_)
    {
        DrawCallParams& dc_params = *dc_param_entry.second;
        if (IsDrawCallIndirect(dc_params.type))
        {
            if (IsDrawCallIndirectByteCount(dc_params.type))
            {
                DrawCallParams::DrawCallParamsUnion::DrawIndirectByteCountParams& bc_params =
                    dc_params.dc_params_union.draw_indirect_byte_count;

                if (bc_params.new_counter_buffer != VK_NULL_HANDLE)
                {
                    injected->DestroyBuffer(device_info->handle, bc_params.new_counter_buffer, nullptr);
                    bc_params.new_counter_buffer = VK_NULL_HANDLE;
                }

                if (bc_params.new_counter_memory != VK_NULL_HANDLE)
                {
                    injected->FreeMemory(device_info->handle, bc_params.new_counter_memory, nullptr);
                    bc_params.new_counter_memory = VK_NULL_HANDLE;
                }
            }
            else if (IsDrawCallIndirectCount(dc_params.type))
            {
                DrawCallParams::DrawCallParamsUnion::DrawIndirectCountParams& ic_params =
                    dc_params.dc_params_union.draw_indirect_count;

                if (ic_params.draw_params != nullptr)
                {
                    delete[] ic_params.draw_params;
                    ic_params.draw_params = nullptr;
                }

                if (ic_params.draw_indexed_params != nullptr)
                {
                    delete[] ic_params.draw_indexed_params;
                    ic_params.draw_indexed_params = nullptr;
                }

                if (ic_params.new_params_buffer != VK_NULL_HANDLE)
                {
                    injected->DestroyBuffer(device_info->handle, ic_params.new_params_buffer, nullptr);
                    ic_params.new_params_buffer = VK_NULL_HANDLE;
                }

                if (ic_params.new_params_memory != VK_NULL_HANDLE)
                {
                    injected->FreeMemory(device_info->handle, ic_params.new_params_memory, nullptr);
                    ic_params.new_params_memory = VK_NULL_HANDLE;
                }

                if (ic_params.new_count_buffer != VK_NULL_HANDLE)
                {
                    injected->DestroyBuffer(device_info->handle, ic_params.new_count_buffer, nullptr);
                    ic_params.new_count_buffer = VK_NULL_HANDLE;
                }

                if (ic_params.new_count_memory != VK_NULL_HANDLE)
                {
                    injected->FreeMemory(device_info->handle, ic_params.new_count_memory, nullptr);
                    ic_params.new_count_memory = VK_NULL_HANDLE;
                }
            }
            else
            {
                DrawCallParams::DrawCallParamsUnion::DrawIndirectParams& i_params =
                    dc_params.dc_params_union.draw_indirect;

                if (i_params.draw_params != nullptr)
                {
                    delete[] i_params.draw_params;
                    i_params.draw_params = nullptr;
                }

                if (i_params.draw_indexed_params != nullptr)
                {
                    delete[] i_params.draw_indexed_params;
                    i_params.draw_indexed_params = nullptr;
                }

                if (i_params.new_params_buffer != VK_NULL_HANDLE)
                {
                    injected->DestroyBuffer(device_info->handle, i_params.new_params_buffer, nullptr);
                    i_params.new_params_buffer = VK_NULL_HANDLE;
                }

                if (i_params.new_params_memory != VK_NULL_HANDLE)
                {
                    injected->FreeMemory(device_info->handle, i_params.new_params_memory, nullptr);
                    i_params.new_params_memory = VK_NULL_HANDLE;
                }
            }
        }
    }
}

void DrawCallsDumpingContext::DestroyMutableResourceBackups()
{
    assert(original_command_buffer_info_);

    const VulkanDeviceInfo* device_info = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);
    if (device_info == nullptr)
    {
        return;
    }

    VkDevice device = device_info->handle;

    auto injected = device_table_.Open();

    for (const auto& image : mutable_resource_backups_.images)
    {
        injected->DestroyImage(device, image, nullptr);
    }

    for (const auto& image_memory : mutable_resource_backups_.image_memories)
    {
        injected->FreeMemory(device, image_memory, nullptr);
    }

    mutable_resource_backups_.images.clear();
    mutable_resource_backups_.image_memories.clear();
    mutable_resource_backups_.original_images.clear();

    for (const auto& buffer : mutable_resource_backups_.buffers)
    {
        injected->DestroyBuffer(device, buffer, nullptr);
    }

    for (const auto& buffer_memory : mutable_resource_backups_.buffer_memories)
    {
        injected->FreeMemory(device, buffer_memory, nullptr);
    }

    mutable_resource_backups_.buffers.clear();
    mutable_resource_backups_.buffer_memories.clear();
    mutable_resource_backups_.original_buffers.clear();
}

void DrawCallsDumpingContext::PrepareSecondary(DumpingContextBase& secondary_owner)
{
    // The purpose of this function is to transfer rendering context from a primary to its secondaries.
    // This function must be called only for primary command buffer contexes, even if a secondary has secondaries.
    GFXRECON_ASSERT(windows_->IsPrimary());

    auto& secondary_context = static_cast<DrawCallsDumpingContext&>(secondary_owner);
    secondary_context.SecondaryUpdateContextFromPrimary(bound_gr_pipeline_,
                                                        bound_vertex_buffers_,
                                                        bound_index_buffer_,
                                                        dynamic_vertex_input_state_,
                                                        bound_descriptor_sets_gr_);
}

void DrawCallsDumpingContext::ExecuteSecondarySlot(DumpingContextBase& secondary_owner,
                                                   const WindowSlot&   secondary_slot,
                                                   Index               execute_cmd_index,
                                                   Index               command_buffer_execute_index)
{
    GFXRECON_ASSERT(windows_->IsPrimary());
    GFXRECON_ASSERT(secondary_slot.kind == WindowSlot::Kind::kDraw);

    auto&       secondary_context = static_cast<DrawCallsDumpingContext&>(secondary_owner);
    const Index secondary_index   = secondary_slot.index;

    // Copy secondary draw call parameters to primary's list of draw call params.
    // When the draw calls are dumped it's better to have all draw call parameters available in the primary which is
    // submitted.
    const auto secondary_params_entry = secondary_context.draw_call_params_.find(secondary_index);
    GFXRECON_ASSERT(secondary_params_entry != secondary_context.draw_call_params_.end());
    if (secondary_params_entry == secondary_context.draw_call_params_.end())
    {
        GFXRECON_LOG_ERROR("Could not correlate draw call with index %" PRIu64 " from a secondary with its parameters",
                           secondary_index);
        return;
    }
    const std::shared_ptr<DrawCallParams>& secondary_params = secondary_params_entry->second;

    // The identifiers are keyed by the window of the primary that runs this execution of the draw call
    auto entry = draw_call_params_.find(secondary_index);
    if (entry == draw_call_params_.end())
    {
        auto [new_entry, success] = draw_call_params_.insert(std::make_pair(secondary_index, secondary_params));
        GFXRECON_ASSERT(success);

        secondary_identifiers_.emplace(std::piecewise_construct,
                                       std::forward_as_tuple(windows_->GetCurrentWindowIndex()),
                                       std::forward_as_tuple(execute_cmd_index, command_buffer_execute_index));

        FinalizeWindow(secondary_params->options, new_entry->second.get());
        entry = new_entry;
    }
    else
    {
        // This case will happen when a secondary command buffer is executed multiple times from the same primary
        GFXRECON_ASSERT(!secondary_identifiers_.empty());
        secondary_identifiers_.emplace(std::piecewise_construct,
                                       std::forward_as_tuple(windows_->GetCurrentWindowIndex()),
                                       std::forward_as_tuple(execute_cmd_index, command_buffer_execute_index));

        FinalizeWindow(secondary_params->options, entry->second.get());
    }

    // Finalize the command buffer for the before case as well
    if (options_.dump_resources_before)
    {
        secondary_identifiers_.emplace(std::piecewise_construct,
                                       std::forward_as_tuple(windows_->GetCurrentWindowIndex()),
                                       std::forward_as_tuple(execute_cmd_index, command_buffer_execute_index));

        FinalizeWindow(secondary_params->options);
    }
}

void DrawCallsDumpingContext::SecondaryUpdateContextFromPrimary(const VulkanPipelineInfo*     gr_pipeline,
                                                                const BoundVertexBuffersInfo& vertex_buffers,
                                                                const BoundIndexBuffer&       index_buffer,
                                                                const VertexInputState&       dynamic_vertex_input,
                                                                const BoundDescriptorSets&    descriptor_sets)
{
    // This function must be called only for secondary command buffer contexes
    GFXRECON_ASSERT(windows_->GetCommandBufferLevel() == DumpResourcesCommandBufferLevel::kSecondary);

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> secondary_contexts = GetSecondaryContexts();

    // Recursively update secondaries of secondary
    for (const auto& secondary_context : secondary_contexts)
    {
        secondary_context->SecondaryUpdateContextFromPrimary(
            gr_pipeline, vertex_buffers, index_buffer, dynamic_vertex_input, descriptor_sets);
    }

    // Having updated all secondary's context attributes update its dc params.
    // Secondary command buffer can inherit state from the primary. Part of that state that we care about are the bound
    // descriptors and the vertex input state. If that state is missing from the secondary then we get it from the
    // primary. The best time to do this is when vkCmdExecuteCommands is called.
    for (auto& dc : draw_call_params_)
    {
        GFXRECON_ASSERT(dc.second);

        gfxrecon::decode::CopyVertexInputStateInfo(
            *dc.second, gr_pipeline, dynamic_vertex_input, vertex_buffers, index_buffer);
        gfxrecon::decode::SnapshotBoundDescriptors(*dc.second, gr_pipeline, descriptor_sets);
    }

    // Move secondary draw call parameters to primary's list of draw call params.
    // When the draw calls are dumped it's better to have all draw call parameters available in the primary which is
    // submitted.
    for (const auto& secondary_context : secondary_contexts)
    {
        const DrawCallParameters& secondary_dc_params = secondary_context->GetDrawCallParameters();
        for (auto& secondary_dc_param : secondary_dc_params)
        {
            const auto new_entry =
                draw_call_params_.insert(std::make_pair(secondary_dc_param.first, secondary_dc_param.second));
            GFXRECON_ASSERT(new_entry.second);
        }
    }
}

std::vector<std::shared_ptr<DrawCallsDumpingContext>> DrawCallsDumpingContext::GetSecondaryContexts() const
{
    // The secondaries are found through the windows, which hold the hierarchy of the command buffers. Only the ones
    // that dump draw calls have a draw call context.
    std::vector<std::shared_ptr<DrawCallsDumpingContext>> secondary_contexts;
    for (const auto& secondary_windows : windows_->GetSecondaries())
    {
        std::shared_ptr<DrawCallsDumpingContext> secondary_context =
            std::static_pointer_cast<DrawCallsDumpingContext>(secondary_windows->GetSlotOwner(WindowSlot::Kind::kDraw));
        if (secondary_context != nullptr)
        {
            secondary_contexts.push_back(std::move(secondary_context));
        }
    }

    return secondary_contexts;
}

GFXRECON_END_NAMESPACE(gfxrecon)
GFXRECON_END_NAMESPACE(decode)
