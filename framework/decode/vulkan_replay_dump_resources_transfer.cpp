/*
** Copyright (c) 2025 LunarG, Inc.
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

#include "decode/vulkan_object_info.h"
#include "decode/vulkan_replay_dump_resources_delegate.h"
#include "decode/vulkan_replay_dump_resources_common.h"
#include "decode/vulkan_replay_dump_resources_delegate_dumped_resources.h"
#include "decode/vulkan_replay_dump_resources_windows.h"
#include "format/format.h"
#include "graphics/vulkan_resources_util.h"
#include "generated/generated_vulkan_enum_to_string.h"
#include "generated/generated_vulkan_struct_decoders.h"
#include "decode/vulkan_replay_dump_resources_transfer.h"
#include "util/logging.h"
#include "Vulkan-Utility-Libraries/vk_format_utils.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <tuple>
#include <utility>
#include <vector>
#include <vulkan/vulkan_core.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

TransferDumpingContext::TransferDumpingContext(
    std::shared_ptr<DumpingContextWindows>            windows,
    decode::Index                                     bcb_index,
    decode::Index                                     qs_index,
    CommonObjectInfoTable&                            object_info_table,
    const VulkanReplayOptions&                        options,
    VulkanDumpResourcesDelegate&                      delegate,
    const util::Compressor*                           compressor,
    const DumpResourcesAccelerationStructuresContext& acceleration_structures_context,
    const DumpResourcesAccelerationStructuresContext& replaced_acceleration_structures_context,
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
    replaced_acceleration_structures_context_(replaced_acceleration_structures_context), device_info_(nullptr)
{}

void TransferDumpingContext::Release()
{
    transfer_params_.clear();
    original_command_buffer_info_ = nullptr;
}

VkResult TransferDumpingContext::BeginCommandBuffer(const VulkanCommandBufferInfo*             orig_cmd_buf_info,
                                                    const graphics::VulkanInjectedDeviceCalls& dev_table,
                                                    const graphics::VulkanInstanceTable*       inst_table)
{
    // The windows' clones are the only execution of this command buffer, so there is nothing to allocate here
    const VkResult res = DumpingContextBase::BeginCommandBuffer(orig_cmd_buf_info, dev_table, inst_table);
    if (res != VK_SUCCESS)
    {
        return res;
    }

    device_info_ = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);
    GFXRECON_ASSERT(device_info_ != nullptr);

    return VK_SUCCESS;
}

DumpResourcesCommandBufferLevel TransferDumpingContext::GetCommandBufferLevel() const
{
    return windows_->GetCommandBufferLevel();
}

bool TransferDumpingContext::MustDumpTransfer(Index index) const
{
    return windows_->IsNextSlot(index, WindowSlot::Kind::kTransfer);
}

// Every dumped transfer command is a slot of the windows: the command ends the clone taking work (window), so that
// its destination can be dumped right after that window executed, before the next one runs. With
// --dump-resources-before the window that ends right before the command is finalized as well.
//
// The command itself is recorded by VulkanReplayDumpResourcesBase, between Before*() and After*().
void TransferDumpingContext::FinalizeBeforeWindow()
{
    if (options_.dump_resources_before)
    {
        windows_->FinalizeWindow();
    }
}

void TransferDumpingContext::AfterTransfer(Index index)
{
    if (MustDumpTransfer(index))
    {
        windows_->FinalizeWindow();
    }
}

void TransferDumpingContext::BeforeCopyBuffer(Index                   index,
                                              const VulkanBufferInfo* srcBuffer,
                                              const VulkanBufferInfo* dstBuffer,
                                              uint32_t                regionCount,
                                              const VkBufferCopy*     pRegions)
{
    if (MustDumpTransfer(index))
    {
        GFXRECON_ASSERT(srcBuffer != nullptr);
        GFXRECON_ASSERT(dstBuffer != nullptr);

        TransferParams& params = InsertNewTransferParams(index,
                                                         srcBuffer->capture_id,
                                                         *dstBuffer,
                                                         device_info_,
                                                         options_.dump_resources_before,
                                                         TransferCommandTypes::kCmdCopyBuffer);

        auto* copy_buffer_params = static_cast<TransferParams::CopyBuffer*>(params.params.get());
        copy_buffer_params->regions.assign(pRegions, pRegions + regionCount);

        FinalizeBeforeWindow();
    }
}

void TransferDumpingContext::BeforeCopyBuffer2(Index                                            index,
                                               StructPointerDecoder<Decoded_VkCopyBufferInfo2>* pCopyBufferInfo)
{
    const auto*               p_copy_info = pCopyBufferInfo->GetPointer();
    std::vector<VkBufferCopy> regions(p_copy_info->regionCount);
    for (uint32_t i = 0; i < p_copy_info->regionCount; ++i)
    {
        regions[i].srcOffset = p_copy_info->pRegions[i].srcOffset;
        regions[i].dstOffset = p_copy_info->pRegions[i].dstOffset;
        regions[i].size      = p_copy_info->pRegions[i].size;
    }

    const auto* p_copy_info_meta = pCopyBufferInfo->GetMetaStructPointer();
    const auto* src_buffer_info  = object_info_table_.GetVkBufferInfo(p_copy_info_meta->srcBuffer);
    const auto* dst_buffer_info  = object_info_table_.GetVkBufferInfo(p_copy_info_meta->dstBuffer);
    BeforeCopyBuffer(index, src_buffer_info, dst_buffer_info, p_copy_info->regionCount, regions.data());
}

void TransferDumpingContext::BeforeCopyBufferToImage(Index                    index,
                                                     const VulkanBufferInfo*  srcBuffer,
                                                     const VulkanImageInfo*   dstImage,
                                                     VkImageLayout            dstImageLayout,
                                                     uint32_t                 regionCount,
                                                     const VkBufferImageCopy* pRegions)
{
    if (MustDumpTransfer(index))
    {
        GFXRECON_ASSERT(srcBuffer != nullptr);
        GFXRECON_ASSERT(dstImage != nullptr);

        TransferParams& params = InsertNewTransferParams(index,
                                                         srcBuffer->capture_id,
                                                         *dstImage,
                                                         dstImageLayout,
                                                         device_info_,
                                                         options_.dump_resources_before,
                                                         TransferCommandTypes::kCmdCopyBufferToImage);

        auto* copy_buffer_to_image_params = static_cast<TransferParams::CopyBufferToImage*>(params.params.get());
        copy_buffer_to_image_params->regions.assign(pRegions, pRegions + regionCount);

        FinalizeBeforeWindow();
    }
}

void TransferDumpingContext::BeforeCopyBufferToImage2(
    Index index, StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2>* pCopyBufferToImageInfo)
{
    const auto* info_meta       = pCopyBufferToImageInfo->GetMetaStructPointer();
    const auto* src_buffer_info = object_info_table_.GetVkBufferInfo(info_meta->srcBuffer);
    const auto* dst_img_info    = object_info_table_.GetVkImageInfo(info_meta->dstImage);

    const auto*                    pInfo = info_meta->decoded_value;
    std::vector<VkBufferImageCopy> buffer_image_copy(pInfo->regionCount);
    for (uint32_t i = 0; i < pInfo->regionCount; ++i)
    {
        buffer_image_copy[i].bufferOffset      = pInfo->pRegions[i].bufferOffset;
        buffer_image_copy[i].bufferRowLength   = pInfo->pRegions[i].bufferRowLength;
        buffer_image_copy[i].bufferImageHeight = pInfo->pRegions[i].bufferImageHeight;
        buffer_image_copy[i].imageSubresource  = pInfo->pRegions[i].imageSubresource;
        buffer_image_copy[i].imageOffset       = pInfo->pRegions[i].imageOffset;
        buffer_image_copy[i].imageExtent       = pInfo->pRegions[i].imageExtent;
    }

    BeforeCopyBufferToImage(
        index, src_buffer_info, dst_img_info, pInfo->dstImageLayout, pInfo->regionCount, buffer_image_copy.data());
}

void TransferDumpingContext::BeforeCopyImage(Index                  index,
                                             const VulkanImageInfo* srcImage,
                                             VkImageLayout          srcImageLayout,
                                             const VulkanImageInfo* dstImage,
                                             VkImageLayout          dstImageLayout,
                                             uint32_t               regionCount,
                                             const VkImageCopy*     pRegions)
{
    if (MustDumpTransfer(index))
    {
        GFXRECON_ASSERT(srcImage != nullptr);
        GFXRECON_ASSERT(dstImage != nullptr);

        TransferParams& params = InsertNewTransferParams(index,
                                                         *srcImage,
                                                         srcImageLayout,
                                                         *dstImage,
                                                         dstImageLayout,
                                                         device_info_,
                                                         options_.dump_resources_before,
                                                         TransferCommandTypes::kCmdCopyImage);

        auto* copy_image_params = static_cast<TransferParams::CopyImage*>(params.params.get());
        copy_image_params->regions.assign(pRegions, pRegions + regionCount);

        FinalizeBeforeWindow();
    }
}

void TransferDumpingContext::BeforeCopyImage2(Index                                           index,
                                              StructPointerDecoder<Decoded_VkCopyImageInfo2>* pCopyImageInfo)
{
    const auto*              p_info = pCopyImageInfo->GetPointer();
    std::vector<VkImageCopy> regions(p_info->regionCount);
    for (uint32_t i = 0; i < p_info->regionCount; ++i)
    {
        regions[i].srcSubresource = p_info->pRegions[i].srcSubresource;
        regions[i].srcOffset      = p_info->pRegions[i].srcOffset;
        regions[i].dstSubresource = p_info->pRegions[i].dstSubresource;
        regions[i].dstOffset      = p_info->pRegions[i].dstOffset;
        regions[i].extent         = p_info->pRegions[i].extent;
    }

    const auto* p_info_meta    = pCopyImageInfo->GetMetaStructPointer();
    const auto* src_image_info = object_info_table_.GetVkImageInfo(p_info_meta->srcImage);
    const auto* dst_image_info = object_info_table_.GetVkImageInfo(p_info_meta->dstImage);

    BeforeCopyImage(index,
                    src_image_info,
                    p_info->srcImageLayout,
                    dst_image_info,
                    p_info->dstImageLayout,
                    p_info->regionCount,
                    regions.data());
}

void TransferDumpingContext::BeforeCopyImageToBuffer(Index                    index,
                                                     const VulkanImageInfo*   srcImage,
                                                     VkImageLayout            srcImageLayout,
                                                     const VulkanBufferInfo*  dstBuffer,
                                                     uint32_t                 regionCount,
                                                     const VkBufferImageCopy* pRegions)
{
    if (MustDumpTransfer(index))
    {
        GFXRECON_ASSERT(srcImage != nullptr);
        GFXRECON_ASSERT(dstBuffer != nullptr);

        TransferParams& params = InsertNewTransferParams(index,
                                                         *srcImage,
                                                         srcImageLayout,
                                                         *dstBuffer,
                                                         device_info_,
                                                         options_.dump_resources_before,
                                                         TransferCommandTypes::kCmdCopyImageToBuffer);

        auto* copy_image_to_buffer_params = static_cast<TransferParams::CopyImageToBuffer*>(params.params.get());

        const VKU_FORMAT_INFO img_format_info = vkuGetFormatInfo(srcImage->format);
        for (uint32_t i = 0; i < regionCount; ++i)
        {
            // Calculations are based on §22.3. Copying Data Between Buffers and Images
            const uint32_t row_extent = std::ceil(std::max(pRegions[i].bufferRowLength, pRegions[i].imageExtent.width) /
                                                  img_format_info.block_extent.width) *
                                        img_format_info.texel_block_size;

            const uint32_t slice_extent =
                std::ceil(std::max(pRegions[i].bufferImageHeight, pRegions[i].imageExtent.height) /
                          img_format_info.block_extent.height) *
                row_extent;

            const uint32_t layer_extent =
                std::ceil(pRegions[i].imageExtent.depth / img_format_info.block_extent.depth) * slice_extent;

            const uint32_t region_buffer_size = layer_extent * pRegions[i].imageSubresource.layerCount;
            GFXRECON_ASSERT(static_cast<VkDeviceSize>(region_buffer_size) <= dstBuffer->size - pRegions[i].bufferOffset)

            copy_image_to_buffer_params->regions.emplace_back(pRegions[i], region_buffer_size);
        }

        FinalizeBeforeWindow();
    }
}

void TransferDumpingContext::BeforeCopyImageToBuffer2(
    Index index, StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2>* pCopyImageToBufferInfo)
{
    const auto* info_meta       = pCopyImageToBufferInfo->GetMetaStructPointer();
    const auto* src_img_info    = object_info_table_.GetVkImageInfo(info_meta->srcImage);
    const auto* dst_buffer_info = object_info_table_.GetVkBufferInfo(info_meta->dstBuffer);

    const auto*                    info = info_meta->decoded_value;
    std::vector<VkBufferImageCopy> regions(info->regionCount);
    for (uint32_t i = 0; i < info->regionCount; ++i)
    {
        regions[i].bufferImageHeight = info->pRegions[i].bufferImageHeight;
        regions[i].bufferRowLength   = info->pRegions[i].bufferRowLength;
        regions[i].bufferOffset      = info->pRegions[i].bufferOffset;

        regions[i].imageOffset      = info->pRegions[i].imageOffset;
        regions[i].imageExtent      = info->pRegions[i].imageExtent;
        regions[i].imageSubresource = info->pRegions[i].imageSubresource;
    }

    BeforeCopyImageToBuffer(
        index, src_img_info, info->srcImageLayout, dst_buffer_info, info->regionCount, regions.data());
}

void TransferDumpingContext::BeforeBlitImage(Index                  index,
                                             const VulkanImageInfo* srcImage,
                                             VkImageLayout          srcImageLayout,
                                             const VulkanImageInfo* dstImage,
                                             VkImageLayout          dstImageLayout,
                                             uint32_t               regionCount,
                                             const VkImageBlit*     pRegions,
                                             VkFilter               filter)
{
    if (MustDumpTransfer(index))
    {
        GFXRECON_ASSERT(srcImage != nullptr);
        GFXRECON_ASSERT(dstImage != nullptr);

        TransferParams& params = InsertNewTransferParams(index,
                                                         *srcImage,
                                                         srcImageLayout,
                                                         *dstImage,
                                                         dstImageLayout,
                                                         filter,
                                                         device_info_,
                                                         options_.dump_resources_before,
                                                         TransferCommandTypes::kCmdBlitImage);

        auto* blit_image_params = static_cast<TransferParams::BlitImage*>(params.params.get());
        blit_image_params->regions.assign(pRegions, pRegions + regionCount);

        FinalizeBeforeWindow();
    }
}

void TransferDumpingContext::BeforeBlitImage2(Index                                           index,
                                              StructPointerDecoder<Decoded_VkBlitImageInfo2>* pBlitImageInfo)
{
    const auto blit_image_info_meta = pBlitImageInfo->GetMetaStructPointer();
    const auto blit_image_info      = pBlitImageInfo->GetPointer();

    std::vector<VkImageBlit> blit_regions(blit_image_info->regionCount);
    for (uint32_t i = 0; i < blit_image_info->regionCount; ++i)
    {
        blit_regions[i].srcOffsets[0]  = blit_image_info->pRegions[i].srcOffsets[0];
        blit_regions[i].srcOffsets[1]  = blit_image_info->pRegions[i].srcOffsets[1];
        blit_regions[i].srcSubresource = blit_image_info->pRegions[i].srcSubresource;

        blit_regions[i].dstOffsets[0]  = blit_image_info->pRegions[i].dstOffsets[0];
        blit_regions[i].dstOffsets[1]  = blit_image_info->pRegions[i].dstOffsets[1];
        blit_regions[i].dstSubresource = blit_image_info->pRegions[i].dstSubresource;
    }

    BeforeBlitImage(index,
                    object_info_table_.GetVkImageInfo(blit_image_info_meta->srcImage),
                    blit_image_info->srcImageLayout,
                    object_info_table_.GetVkImageInfo(blit_image_info_meta->dstImage),
                    blit_image_info->dstImageLayout,
                    blit_image_info->regionCount,
                    blit_regions.data(),
                    blit_image_info->filter);
}

std::shared_ptr<AccelerationStructureDumpResourcesContext>
TransferDumpingContext::FindAccelerationStructureContext(const VulkanAccelerationStructureKHRInfo* as_info) const
{
    const auto entry = acceleration_structures_context_.find(as_info);
    return entry != acceleration_structures_context_.end() ? entry->second : nullptr;
}

std::shared_ptr<AccelerationStructureDumpResourcesContext>
TransferDumpingContext::FindPreviousAccelerationStructureContext(
    const VulkanAccelerationStructureKHRInfo* as_info) const
{
    // By the time this context is told about an acceleration structure command the shared context has been updated
    // for it. An entry that the command replaced is kept here until the command has been handled.
    const auto replaced_entry = replaced_acceleration_structures_context_.find(as_info);
    if (replaced_entry != replaced_acceleration_structures_context_.end())
    {
        return replaced_entry->second;
    }

    return FindAccelerationStructureContext(as_info);
}

std::shared_ptr<AccelerationStructureDumpResourcesContext>
TransferDumpingContext::NewAccelerationStructureContext(const VulkanAccelerationStructureKHRInfo* as_info) const
{
    return std::make_shared<AccelerationStructureDumpResourcesContext>(
        as_info, device_table_, object_info_table_, device_contexts_);
}

void TransferDumpingContext::BeforeBuildAccelerationStructures(
    Index                                                                      index,
    uint32_t                                                                   infoCount,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos)
{
    GFXRECON_UNREFERENCED_PARAMETER(ppBuildRangeInfos);

    if (!MustDumpTransfer(index))
    {
        return;
    }

    TransferParams& params = InsertNewTransferParams(
        index, device_info_, options_.dump_resources_before, TransferCommandTypes::kCmdBuildAccelerationStructures);

    if (!options_.dump_resources_before)
    {
        return;
    }

    auto* build_params = static_cast<TransferParams::BuildAccelerationStructure*>(params.before_params.get());
    GFXRECON_ASSERT(build_params != nullptr);

    const auto*                                        p_infos_meta = pInfos->GetMetaStructPointer();
    const VkAccelerationStructureBuildGeometryInfoKHR* p_infos      = pInfos->GetPointer();

    build_params->build_infos.reserve(infoCount);

    for (uint32_t i = 0; i < infoCount; ++i)
    {
        const auto* dst_as =
            object_info_table_.GetVkAccelerationStructureKHRInfo(p_infos_meta[i].dstAccelerationStructure);
        const auto* src_as =
            object_info_table_.GetVkAccelerationStructureKHRInfo(p_infos_meta[i].srcAccelerationStructure);
        GFXRECON_ASSERT(dst_as != nullptr);

        auto& new_build_info = build_params->build_infos.emplace_back(src_as, dst_as, p_infos[i].mode);

        // Before the command the destination is what its previous build left, so it is dumped with the input
        // buffers of that build. Their copies were taken when it was recorded and are in the entry that this build
        // has replaced in the shared context. Holding on to that entry is enough, nothing has to be copied again.
        //
        // No entry means that the destination has not been built yet: there is nothing to dump before the command.
        new_build_info.vk_objects.as_context = FindPreviousAccelerationStructureContext(dst_as);
    }

    windows_->FinalizeWindow();
}

void TransferDumpingContext::AfterBuildAccelerationStructures(
    Index                                                                      index,
    uint32_t                                                                   infoCount,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos)
{
    if (!MustDumpTransfer(index))
    {
        return;
    }

    const auto params_entry = transfer_params_.find(index);
    GFXRECON_ASSERT(params_entry != transfer_params_.end());
    if (params_entry != transfer_params_.end())
    {
        auto* build_params =
            static_cast<TransferParams::BuildAccelerationStructure*>(params_entry->second->params.get());
        GFXRECON_ASSERT(build_params != nullptr);

        const auto*                                            p_infos_meta  = pInfos->GetMetaStructPointer();
        const VkAccelerationStructureBuildGeometryInfoKHR*     p_infos       = pInfos->GetPointer();
        const VkAccelerationStructureBuildRangeInfoKHR* const* p_range_infos = ppBuildRangeInfos->GetPointer();

        // The build has just been recorded into this clone
        const VkCommandBuffer command_buffer = windows_->GetWorkCommandBuffer();

        build_params->build_infos.reserve(infoCount);

        for (uint32_t i = 0; i < infoCount; ++i)
        {
            const auto* dst_as =
                object_info_table_.GetVkAccelerationStructureKHRInfo(p_infos_meta[i].dstAccelerationStructure);
            const auto* src_as =
                object_info_table_.GetVkAccelerationStructureKHRInfo(p_infos_meta[i].srcAccelerationStructure);
            GFXRECON_ASSERT(dst_as != nullptr);

            auto& new_build_info = build_params->build_infos.emplace_back(src_as, dst_as, p_infos[i].mode);

            // The destination is dumped with the input buffers of this build, which can be overwritten by what
            // follows in the command buffer. So they are copied, right after the build, into a context of this
            // command's own. The destination's entry in the shared context holds copies too, but those were taken
            // before the address replacer ran: the instance buffer of a top level acceleration structure holds
            // capture addresses there, and what is dumped for a build holds the replay ones. By now the address
            // replacer has run, so the build infos hold replay addresses.
            new_build_info.vk_objects.as_context = NewAccelerationStructureContext(dst_as);

            const VkResult res = new_build_info.vk_objects.as_context->CloneBuildAccelerationStructuresInputBuffers(
                { command_buffer },
                p_infos[i],
                p_range_infos[i],
                options_.dump_resources_dump_build_AS_input_buffers,
                true);
            if (res != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("Cloning the build input buffers of acceleration structure %" PRIu64 " failed (%s)",
                                   dst_as->capture_id,
                                   util::ToString<VkResult>(res).c_str());
            }
        }
    }

    windows_->FinalizeWindow();
}

void TransferDumpingContext::BeforeCopyAccelerationStructure(
    Index index, StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* pInfo)
{
    if (!MustDumpTransfer(index))
    {
        return;
    }

    const auto* p_info_meta = pInfo->GetMetaStructPointer();
    const auto* src_as      = object_info_table_.GetVkAccelerationStructureKHRInfo(p_info_meta->src);
    const auto* dst_as      = object_info_table_.GetVkAccelerationStructureKHRInfo(p_info_meta->dst);
    GFXRECON_ASSERT(src_as != nullptr);
    GFXRECON_ASSERT(dst_as != nullptr);

    TransferParams& params = InsertNewTransferParams(index,
                                                     src_as->capture_id,
                                                     dst_as,
                                                     p_info_meta->decoded_value->mode,
                                                     device_info_,
                                                     options_.dump_resources_before,
                                                     TransferCommandTypes::kCmdCopyAccelerationStructure);

    if (!options_.dump_resources_before)
    {
        return;
    }

    auto* copy_as_params = static_cast<TransferParams::CopyAccelerationStructure*>(params.before_params.get());
    GFXRECON_ASSERT(copy_as_params != nullptr);

    // Before the command the destination is dumped with what it was built from until now: the entry that this copy
    // has replaced in the shared context.
    //
    // No entry means that the destination has not been built or copied to yet (the usual target of a compaction or
    // of a clone): there is nothing to dump before the command, and serializing it would read an acceleration
    // structure that was never built.
    copy_as_params->vk_objects.as_context = FindPreviousAccelerationStructureContext(dst_as);

    windows_->FinalizeWindow();
}

void TransferDumpingContext::AfterCopyAccelerationStructure(
    Index index, StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* pInfo)
{
    if (!MustDumpTransfer(index))
    {
        return;
    }

    const auto params_entry = transfer_params_.find(index);
    GFXRECON_ASSERT(params_entry != transfer_params_.end());
    if (params_entry != transfer_params_.end())
    {
        auto* copy_as_params =
            static_cast<TransferParams::CopyAccelerationStructure*>(params_entry->second->params.get());
        GFXRECON_ASSERT(copy_as_params != nullptr);

        const auto* p_info_meta = pInfo->GetMetaStructPointer();
        const auto* dst_as      = object_info_table_.GetVkAccelerationStructureKHRInfo(p_info_meta->dst);
        GFXRECON_ASSERT(dst_as != nullptr);

        // By now the destination's entry in the shared context is the new one: copies of what the source was built
        // from, taken where the copy was recorded. They are this command's alone until the destination is built or
        // copied to again, and the entry is kept alive from here after that. Without one (the source has none
        // either) there are no build input buffers to dump, but the destination itself is still serialized.
        copy_as_params->vk_objects.as_context = FindAccelerationStructureContext(dst_as);
        if (copy_as_params->vk_objects.as_context == nullptr)
        {
            copy_as_params->vk_objects.as_context = NewAccelerationStructureContext(dst_as);
        }
    }

    windows_->FinalizeWindow();
}

VkResult TransferDumpingContext::DumpDestinationBufferRegion(VkBuffer        buffer,
                                                             VkDeviceSize    offset,
                                                             VkDeviceSize    size,
                                                             DumpedHostData& data)
{
    // The file a region is written to holds the region alone, so what describes the file (see the DumpedBuffer of
    // the region) has no offset. This one says where to read from.
    const DumpedBuffer region_in_destination(buffer, format::kNullHandleId, offset, size);

    const VkResult res =
        DumpBuffer(region_in_destination, data, device_info_, device_table_, instance_table_, object_info_table_);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Error dumping buffer of transfer command (%s)", util::ToString(res).c_str());
    }

    return res;
}

VkResult TransferDumpingContext::DumpDestinationImage(DumpedImage&                       dumped_image,
                                                      const TransferedImageInfo&         dst_image,
                                                      ImageDumpResult                    can_dump_image,
                                                      VulkanDelegateDumpResourceContext& res_info)
{
    if (can_dump_image != ImageDumpResult::kCanDump)
    {
        return VK_SUCCESS;
    }

    auto& host_data              = std::get<VulkanDelegateTransferCommandDumpedData>(res_info.dumped_data);
    host_data.dumped_data        = VulkanDelegateImageDumpedData();
    auto& dumped_image_host_data = std::get<VulkanDelegateImageDumpedData>(host_data.dumped_data);

    const ImageSubresourceRanges subresource_range = {
        graphics::GetFormatAspects(dst_image.image_info.format),
        0,
        options_.dump_resources_dump_all_image_subresources ? VK_REMAINING_MIP_LEVELS : 1,
        0,
        options_.dump_resources_dump_all_image_subresources ? VK_REMAINING_ARRAY_LAYERS : 1,
        0,
        options_.dump_resources_dump_all_image_subresources ? REMAINING_Z_INDICES : 1
    };

    // The command expects the whole destination in this layout. The window that has just executed ends with the
    // command or right before it, so that is the layout the image is in.
    const VkResult res = DumpImage(dumped_image,
                                   dst_image.layout,
                                   options_.dump_resources_scale,
                                   options_.dump_resources_dump_raw_images,
                                   subresource_range,
                                   dumped_image_host_data.data,
                                   device_info_,
                                   device_table_,
                                   instance_table_,
                                   object_info_table_);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Error dumping image of transfer command (%s)", util::ToString(res).c_str());
        return res;
    }

    delegate_.DumpResource(res_info);

    return VK_SUCCESS;
}

VkResult TransferDumpingContext::DumpSlot(const WindowSlot& slot,
                                          size_t            window_index,
                                          VkQueue           queue,
                                          Index             submit_info_index,
                                          Index             submit_info_cmd_buf_index)
{
    GFXRECON_UNREFERENCED_PARAMETER(queue);
    GFXRECON_ASSERT(slot.kind == WindowSlot::Kind::kTransfer);

    const Index cmd_index = slot.index;

    // With --dump-resources-before the even windows end right before their command
    const bool is_before_window = options_.dump_resources_before && !(window_index % 2);

    // What is set up once per command is set up on its first window: the only one, or the "before" one with
    // --dump-resources-before. The command's info goes out on its last window, once everything is in place.
    const bool first_window = !options_.dump_resources_before || is_before_window;
    const bool last_window  = !options_.dump_resources_before || !is_before_window;

    const auto entry = transfer_params_.find(cmd_index);
    if (entry == transfer_params_.end())
    {
        GFXRECON_LOG_ERROR("Could not correlate transfer command with index %" PRIu64 " with its parameters",
                           cmd_index);
        GFXRECON_ASSERT(0);
        return VK_ERROR_UNKNOWN;
    }

    TransferParams&                     cmd               = *entry->second;
    TransferParams::TransferParamsBase* base_transfer_cmd = cmd.params.get();
    DumpedResourcesInfo&                dumped_resources  = base_transfer_cmd->dumped_resources;

    SecondaryIdentifiers secondary_indices;
    if (cmd.command_buffer_level == DumpResourcesCommandBufferLevel::kSecondary)
    {
        // This map is filled in by MergeSecondaryCommand, keyed by the primary's window
        const auto identifiers_entry = secondary_identifiers_.find(window_index);
        GFXRECON_ASSERT(identifiers_entry != secondary_identifiers_.end());
        if (identifiers_entry != secondary_identifiers_.end())
        {
            secondary_indices = identifiers_entry->second;
            GFXRECON_ASSERT(secondary_indices.execute_cmds_index != UNDEFINED_INDEX);
            GFXRECON_ASSERT(secondary_indices.execute_cmds_cmd_buf_index != UNDEFINED_INDEX);
        }
    }

    const DumpedResourceBase dumped_resource_base(DumpResourcesPipelineStage::kTransfer,
                                                  bcb_index_,
                                                  cmd_index,
                                                  qs_index_,
                                                  submit_info_index,
                                                  submit_info_cmd_buf_index,
                                                  secondary_indices.execute_cmds_index,
                                                  secondary_indices.execute_cmds_cmd_buf_index);

    // The parameters of a command recorded in a secondary are shared by every execution of that secondary, so what
    // was dumped for a previous execution must not leak into this slot. Reset once per slot: with
    // --dump-resources-before the "after" window adds to what the "before" window created.
    if (first_window)
    {
        dumped_resources.Reset();
        dumped_resources.SetLocation(dumped_resource_base);
    }

    VulkanDelegateDumpResourceContext res_info(instance_table_, device_table_, compressor_, is_before_window);
    res_info.command_parameters = &cmd;
    res_info.dumped_data        = VulkanDelegateTransferCommandDumpedData();
    auto& host_data      = std::get<VulkanDelegateTransferCommandDumpedData>(res_info.dumped_data);

    // The window that has just executed ends with the command or, when is_before_window is true, right before it.
    // Either way the destination of the command holds what must be dumped, so it is read as it is.
    switch (base_transfer_cmd->type)
    {
        case kCmdCopyBuffer:
        {
            const auto* copy_buffer = static_cast<TransferParams::CopyBuffer*>(base_transfer_cmd);
            if (first_window)
            {
                dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kCopyBuffer,
                                                            copy_buffer->src_buffer,
                                                            copy_buffer->dst_buffer,
                                                            copy_buffer->has_before_command);
            }

            DumpedTransferCommand& dumped_transfer_cmd = *dumped_resources.dumped_transfer_command;
            auto&                  dumped_copy_buffer  = std::get<DumpedCopyBuffer>(
                is_before_window ? dumped_transfer_cmd.dumped_resource_before : dumped_transfer_cmd.dumped_resource);

            res_info.dumped_resource = &dumped_transfer_cmd;
            host_data.dumped_data    = VulkanDelegateDumpedCopyBufferRegions();

            auto& dumped_regions_host_data = std::get<VulkanDelegateDumpedCopyBufferRegions>(host_data.dumped_data);
            for (const VkBufferCopy& region : copy_buffer->regions)
            {
                dumped_copy_buffer.regions.emplace_back(region, copy_buffer->dst_buffer_handle, region.size);

                const VkResult res = DumpDestinationBufferRegion(copy_buffer->dst_buffer_handle,
                                                                 region.dstOffset,
                                                                 region.size,
                                                                 dumped_regions_host_data.regions_data.emplace_back());
                if (res != VK_SUCCESS)
                {
                    return res;
                }
            }

            delegate_.DumpResource(res_info);
        }
        break;

        case kCmdCopyBufferToImage:
        {
            const auto* copy_buffer_to_image      = static_cast<TransferParams::CopyBufferToImage*>(base_transfer_cmd);
            const VulkanImageInfo* image_info     = &copy_buffer_to_image->dst_image.image_info;
            const ImageDumpResult  can_dump_image = CanDumpImage(instance_table_,
                                                                device_info_->parent,
                                                                image_info,
                                                                device_info_->property_feature_info,
                                                                device_info_->version_extension_info,
                                                                device_info_->enabled_queue_family_flags);

            if (first_window)
            {
                dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kCopyBufferToImage,
                                                            copy_buffer_to_image->src_buffer,
                                                            copy_buffer_to_image->dst_image,
                                                            image_info,
                                                            can_dump_image,
                                                            copy_buffer_to_image->has_before_command);
            }

            DumpedTransferCommand& dumped_transfer_cmd         = *dumped_resources.dumped_transfer_command;
            auto&                  dumped_copy_buffer_to_image = std::get<DumpedCopyBufferToImage>(
                is_before_window ? dumped_transfer_cmd.dumped_resource_before : dumped_transfer_cmd.dumped_resource);
            dumped_copy_buffer_to_image.regions = copy_buffer_to_image->regions;

            res_info.dumped_resource = &dumped_transfer_cmd;

            const VkResult res = DumpDestinationImage(
                dumped_copy_buffer_to_image.dumped_image, copy_buffer_to_image->dst_image, can_dump_image, res_info);
            if (res != VK_SUCCESS)
            {
                return res;
            }
        }
        break;

        case kCmdCopyImage:
        {
            const auto*            copy_image     = static_cast<TransferParams::CopyImage*>(base_transfer_cmd);
            const VulkanImageInfo* image_info     = &copy_image->dst_image.image_info;
            const ImageDumpResult  can_dump_image = CanDumpImage(instance_table_,
                                                                device_info_->parent,
                                                                image_info,
                                                                device_info_->property_feature_info,
                                                                device_info_->version_extension_info,
                                                                device_info_->enabled_queue_family_flags);

            if (first_window)
            {
                dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kCopyImage,
                                                            copy_image->src_image,
                                                            copy_image->dst_image,
                                                            image_info,
                                                            can_dump_image,
                                                            copy_image->has_before_command);
            }

            DumpedTransferCommand& dumped_transfer_cmd = *dumped_resources.dumped_transfer_command;
            auto&                  dumped_copy_image   = std::get<DumpedCopyImage>(
                is_before_window ? dumped_transfer_cmd.dumped_resource_before : dumped_transfer_cmd.dumped_resource);
            dumped_copy_image.regions = copy_image->regions;

            res_info.dumped_resource = &dumped_transfer_cmd;

            const VkResult res =
                DumpDestinationImage(dumped_copy_image.dumped_image, copy_image->dst_image, can_dump_image, res_info);
            if (res != VK_SUCCESS)
            {
                return res;
            }
        }
        break;

        case kCmdCopyImageToBuffer:
        {
            const auto* copy_image_to_buffer = static_cast<TransferParams::CopyImageToBuffer*>(base_transfer_cmd);
            if (first_window)
            {
                dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kCopyImageToBuffer,
                                                            copy_image_to_buffer->src_image,
                                                            copy_image_to_buffer->dst_buffer,
                                                            copy_image_to_buffer->has_before_command);
            }

            DumpedTransferCommand& dumped_transfer_cmd         = *dumped_resources.dumped_transfer_command;
            auto&                  dumped_copy_image_to_buffer = std::get<DumpedCopyImageToBuffer>(
                is_before_window ? dumped_transfer_cmd.dumped_resource_before : dumped_transfer_cmd.dumped_resource);

            res_info.dumped_resource = &dumped_transfer_cmd;
            host_data.dumped_data    = VulkanDelegateDumpedCopyBufferRegions();

            auto& dumped_regions_host_data = std::get<VulkanDelegateDumpedCopyBufferRegions>(host_data.dumped_data);
            for (const auto& region : copy_image_to_buffer->regions)
            {
                dumped_copy_image_to_buffer.regions.emplace_back(
                    region.region, copy_image_to_buffer->dst_buffer_handle, region.size);

                const VkResult res = DumpDestinationBufferRegion(copy_image_to_buffer->dst_buffer_handle,
                                                                 region.region.bufferOffset,
                                                                 region.size,
                                                                 dumped_regions_host_data.regions_data.emplace_back());
                if (res != VK_SUCCESS)
                {
                    return res;
                }
            }

            delegate_.DumpResource(res_info);
        }
        break;

        case kCmdBlitImage:
        {
            const auto*            blit_image     = static_cast<TransferParams::BlitImage*>(base_transfer_cmd);
            const VulkanImageInfo* image_info     = &blit_image->dst_image.image_info;
            const ImageDumpResult  can_dump_image = CanDumpImage(instance_table_,
                                                                device_info_->parent,
                                                                image_info,
                                                                device_info_->property_feature_info,
                                                                device_info_->version_extension_info,
                                                                device_info_->enabled_queue_family_flags);

            if (first_window)
            {
                dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kBlitImage,
                                                            blit_image->src_image,
                                                            blit_image->dst_image,
                                                            image_info,
                                                            can_dump_image,
                                                            blit_image->filter,
                                                            blit_image->has_before_command);
            }

            DumpedTransferCommand& dumped_transfer_cmd = *dumped_resources.dumped_transfer_command;
            auto&                  dumped_blit_image   = std::get<DumpedBlitImage>(
                is_before_window ? dumped_transfer_cmd.dumped_resource_before : dumped_transfer_cmd.dumped_resource);
            dumped_blit_image.regions = blit_image->regions;

            res_info.dumped_resource = &dumped_transfer_cmd;

            const VkResult res =
                DumpDestinationImage(dumped_blit_image.dumped_image, blit_image->dst_image, can_dump_image, res_info);
            if (res != VK_SUCCESS)
            {
                return res;
            }
        }
        break;

        case kCmdBuildAccelerationStructures:
        {
            // What the destinations are built from at this point. The destinations themselves are serialized as the
            // window that has just executed left them.
            auto* build_as = static_cast<TransferParams::BuildAccelerationStructure*>(
                is_before_window ? cmd.before_params.get() : cmd.params.get());
            GFXRECON_ASSERT(build_as != nullptr);

            if (first_window)
            {
                dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kBuildAccelerationStructure,
                                                            base_transfer_cmd->has_before_command);
            }

            DumpedTransferCommand& dumped_transfer_cmd = *dumped_resources.dumped_transfer_command;
            auto&                  dumped_build_as     = std::get<DumpedBuildAccelerationStructure>(
                is_before_window ? dumped_transfer_cmd.dumped_resource_before : dumped_transfer_cmd.dumped_resource);

            res_info.dumped_resource = &dumped_transfer_cmd;
            host_data.dumped_data    = VulkanDelegateDumpedBuildAccelerationStructures();

            auto& host_dumped_build_infos =
                std::get<VulkanDelegateDumpedBuildAccelerationStructures>(host_data.dumped_data);

            dumped_build_as.dumped_build_infos.reserve(build_as->build_infos.size());
            for (auto& build_info : build_as->build_infos)
            {
                // A destination that had not been built before the command: there is nothing to dump before it
                if (build_info.vk_objects.as_context == nullptr)
                {
                    GFXRECON_ASSERT(is_before_window);
                    continue;
                }

                auto& new_dumped_build_info = dumped_build_as.dumped_build_infos.emplace_back(
                    build_info.src_as,
                    build_info.dst_as,
                    build_info.mode,
                    build_info.vk_objects.as_info,
                    options_.dump_resources_dump_build_AS_input_buffers);
                auto& new_host_data_build_info = host_dumped_build_infos.data.emplace_back();

                const VkResult res = DumpAccelerationStructure(new_dumped_build_info.dumped_as,
                                                               new_host_data_build_info,
                                                               build_info.vk_objects.as_context.get(),
                                                               acceleration_structures_context_,
                                                               device_info_,
                                                               device_table_,
                                                               object_info_table_,
                                                               *instance_table_,
                                                               device_contexts_);
                if (res != VK_SUCCESS)
                {
                    GFXRECON_LOG_ERROR("Error dumping build acceleration structure command (%s)",
                                       util::ToString(res).c_str());
                    return res;
                }
            }

            delegate_.DumpResource(res_info);
        }
        break;

        case kCmdCopyAccelerationStructure:
        {
            const auto* copy_as_info = static_cast<TransferParams::CopyAccelerationStructure*>(base_transfer_cmd);

            // What the destination is built from at this point. The destination itself is serialized as the window
            // that has just executed left it.
            auto* copy_as = static_cast<TransferParams::CopyAccelerationStructure*>(
                is_before_window ? cmd.before_params.get() : cmd.params.get());
            GFXRECON_ASSERT(copy_as != nullptr);

            if (first_window)
            {
                dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kCopyAccelerationStructure,
                                                            copy_as_info->src_as,
                                                            copy_as_info->dst_as,
                                                            copy_as_info->mode,
                                                            copy_as_info->vk_objects.as_info,
                                                            options_.dump_resources_dump_build_AS_input_buffers,
                                                            copy_as_info->has_before_command);
            }

            // A destination that had not been built or copied to before the command: there is nothing to dump
            // before it. What the command leaves in it is dumped by the next window.
            if (copy_as->vk_objects.as_context == nullptr)
            {
                GFXRECON_ASSERT(is_before_window);
                break;
            }

            DumpedTransferCommand& dumped_transfer_cmd = *dumped_resources.dumped_transfer_command;
            auto&                  dumped_copy_as      = std::get<DumpedCopyAccelerationStructure>(
                is_before_window ? dumped_transfer_cmd.dumped_resource_before : dumped_transfer_cmd.dumped_resource);

            res_info.dumped_resource = &dumped_transfer_cmd;
            host_data.dumped_data    = VulkanDelegateDumpedCopyAccelerationStructure();

            auto& host_dumped_copy_info =
                std::get<VulkanDelegateDumpedCopyAccelerationStructure>(host_data.dumped_data);

            const VkResult res = DumpAccelerationStructure(dumped_copy_as.dumped_copy_info.dumped_as,
                                                           host_dumped_copy_info.data,
                                                           copy_as->vk_objects.as_context.get(),
                                                           acceleration_structures_context_,
                                                           device_info_,
                                                           device_table_,
                                                           object_info_table_,
                                                           *instance_table_,
                                                           device_contexts_,
                                                           true);
            if (res != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("Error dumping build acceleration structure command (%s)",
                                   util::ToString(res).c_str());
                return res;
            }

            delegate_.DumpResource(res_info);
        }
        break;

        default:
            GFXRECON_LOG_ERROR("%s() Unhandled dump resources type", __func__)
            GFXRECON_ASSERT(0);
    }

    if (last_window)
    {
        const VulkanDelegateDumpDrawCallContext transfer_info{
            DumpResourcesPipelineStage::kTransfer, instance_table_, device_table_, &cmd
        };

        delegate_.DumpDrawCallInfo(transfer_info);

        DumpResourcesProgress::Advance();
    }

    return VK_SUCCESS;
}

void TransferDumpingContext::ResetDumpedResources()
{
    for (auto& [cmd_index, cmd] : transfer_params_)
    {
        if (cmd->params)
        {
            cmd->params->dumped_resources.Reset();
        }

        if (cmd->before_params)
        {
            cmd->before_params->dumped_resources.Reset();
        }
    }
}

void TransferDumpingContext::PrepareSecondary(DumpingContextBase& secondary_owner)
{
    // A transfer command depends on no state of its command buffer, so a secondary inherits nothing from its primary
    GFXRECON_UNREFERENCED_PARAMETER(secondary_owner);
}

void TransferDumpingContext::ExecuteSecondarySlot(DumpingContextBase& secondary_owner,
                                                  const WindowSlot&   secondary_slot,
                                                  Index               execute_cmd_index,
                                                  Index               command_buffer_execute_index)
{
    GFXRECON_ASSERT(secondary_slot.kind == WindowSlot::Kind::kTransfer);

    auto& secondary_context = static_cast<TransferDumpingContext&>(secondary_owner);

    // The identifiers are keyed by the window of the primary that runs this execution of the command
    MergeSecondaryCommand(secondary_context,
                          secondary_slot.index,
                          windows_->GetCurrentWindowIndex(),
                          execute_cmd_index,
                          command_buffer_execute_index);
    windows_->FinalizeWindow();

    // Finalize the command buffer for the before case as well
    if (options_.dump_resources_before)
    {
        MergeSecondaryCommand(secondary_context,
                              secondary_slot.index,
                              windows_->GetCurrentWindowIndex(),
                              execute_cmd_index,
                              command_buffer_execute_index);
        windows_->FinalizeWindow();
    }
}

void TransferDumpingContext::MergeSecondaryCommand(TransferDumpingContext& secondary_context,
                                                   Index                   cmd_index,
                                                   Index                   window_index,
                                                   Index                   execute_cmd_index,
                                                   Index                   command_buffer_execute_index)
{
    GFXRECON_ASSERT(windows_->GetCommandBufferLevel() == DumpResourcesCommandBufferLevel::kPrimary);

    // Share the secondary's parameters of the command with the primary, which is the one submitted and dumped, and
    // remember under which of its windows and which vkCmdExecuteCommands this execution of the command runs.
    const auto secondary_entry = secondary_context.transfer_params_.find(cmd_index);
    if (secondary_entry == secondary_context.transfer_params_.end())
    {
        GFXRECON_LOG_ERROR("Could not correlate transfer command with index %" PRIu64
                           " from a secondary with its parameters",
                           cmd_index);
        GFXRECON_ASSERT(0);
        return;
    }

    auto entry = transfer_params_.find(cmd_index);
    if (entry == transfer_params_.end())
    {
        auto [new_entry, success] = transfer_params_.insert(std::make_pair(cmd_index, secondary_entry->second));
        GFXRECON_ASSERT(success);
        entry = new_entry;
    }
    else
    {
        // This case will happen when a secondary command buffer is executed multiple times from the same primary
        GFXRECON_ASSERT(!secondary_identifiers_.empty());
    }

    // Kept in this context and not with the parameters: another primary that executes the same secondary shares
    // them, and its windows have the same indices.
    secondary_identifiers_.emplace(std::piecewise_construct,
                                   std::forward_as_tuple(window_index),
                                   std::forward_as_tuple(execute_cmd_index, command_buffer_execute_index));
}

StateSetupTransferDumpingContext::StateSetupTransferDumpingContext(
    const CommandIndices*                             transfer_indices,
    CommonObjectInfoTable&                            object_info_table,
    const graphics::InstanceDispatchTablesMap&        instance_tables,
    const graphics::DeviceDispatchTablesMap&          device_tables,
    const VulkanReplayOptions&                        options,
    VulkanDumpResourcesDelegate&                      delegate,
    const VulkanPerDeviceContexts&                    device_contexts,
    const DumpResourcesAccelerationStructuresContext& acceleration_structures_context,
    const util::Compressor*                           compressor) :
    object_info_table_(object_info_table),
    instance_tables_(instance_tables), device_tables_(device_tables), options_(options), delegate_(delegate),
    compressor_(compressor), device_contexts_(device_contexts),
    acceleration_structures_context_(acceleration_structures_context), instance_table_(nullptr), device_info_(nullptr)
{
    if (transfer_indices != nullptr)
    {
        transfer_indices_ = *transfer_indices;
    }
}

bool StateSetupTransferDumpingContext::MustDumpTransfer(Index index) const
{
    return std::find(transfer_indices_.begin(), transfer_indices_.end(), index) != transfer_indices_.end();
}

void StateSetupTransferDumpingContext::GetDispatchTables(format::HandleId device_id)
{
    device_info_ = object_info_table_.GetVkDeviceInfo(device_id);
    GFXRECON_ASSERT(device_info_ != nullptr);

    auto dev_table = device_tables_.find(graphics::GetVulkanDispatchKey(device_info_->handle));
    GFXRECON_ASSERT(dev_table != device_tables_.end());
    device_table_ = graphics::VulkanInjectedDeviceCalls(&dev_table->second);

    const VulkanPhysicalDeviceInfo* phys_dev_info = object_info_table_.GetVkPhysicalDeviceInfo(device_info_->parent_id);
    GFXRECON_ASSERT(phys_dev_info);

    auto inst_table = instance_tables_.find(graphics::GetVulkanDispatchKey(phys_dev_info->handle));
    GFXRECON_ASSERT(inst_table != instance_tables_.end());
    instance_table_ = &inst_table->second;
}

VkResult StateSetupTransferDumpingContext::HandleInitBufferCommand(
    Index cmd_index, format::HandleId device_id, format::HandleId buffer_id, uint64_t data_size, const uint8_t* data)
{
    if (MustDumpTransfer(cmd_index))
    {
        GetDispatchTables(device_id);

        auto [new_entry, success] = transfer_params_.emplace(
            std::piecewise_construct,
            std::forward_as_tuple(cmd_index),
            std::forward_as_tuple(buffer_id, data, data_size, device_info_, TransferCommandTypes::kCmdInitBuffer));
        GFXRECON_ASSERT(success);
    }

    return VK_SUCCESS;
}

VkResult StateSetupTransferDumpingContext::HandleInitImageCommand(Index                 cmd_index,
                                                                  format::HandleId      device_id,
                                                                  format::HandleId      image_id,
                                                                  VkImageAspectFlagBits aspect,
                                                                  VkImageLayout         layout)
{
    if (!MustDumpTransfer(cmd_index))
    {
        return VK_SUCCESS;
    }

    // Images with multiple aspects have each aspect initialized by a different kInitImageCommand, one right after
    // the other. When more than one of them is requested for the same image, they share the entry of the first.
    GFXRECON_ASSERT(cmd_index);
    const auto previous_entry = transfer_params_.find(cmd_index - 1);
    if (previous_entry != transfer_params_.end() &&
        previous_entry->second.params->type == TransferCommandTypes::kCmdInitImage)
    {
        const auto* previous_init_image =
            static_cast<const TransferParams::InitImageMetaCommand*>(previous_entry->second.params.get());
        if (previous_init_image->dst_image.image_info.capture_id == image_id)
        {
            return VK_SUCCESS;
        }
    }

    const auto* img_info = object_info_table_.GetVkImageInfo(image_id);
    GFXRECON_ASSERT(img_info != nullptr);
    if (img_info == nullptr)
    {
        return VK_ERROR_UNKNOWN;
    }

    GetDispatchTables(device_id);

    auto [new_entry, success] = transfer_params_.emplace(
        std::piecewise_construct,
        std::forward_as_tuple(cmd_index),
        std::forward_as_tuple(*img_info, aspect, layout, device_info_, TransferCommandTypes::kCmdInitImage));
    GFXRECON_ASSERT(success);

    return VK_SUCCESS;
}

VkResult StateSetupTransferDumpingContext::HandleBuildAccelerationStructures(
    Index                                                                      cmd_index,
    uint32_t                                                                   infoCount,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos)
{
    if (!MustDumpTransfer(cmd_index) || !infoCount)
    {
        return VK_SUCCESS;
    }

    const auto*                                            p_infos_meta  = pInfos->GetMetaStructPointer();
    const VkAccelerationStructureBuildGeometryInfoKHR*     p_infos       = pInfos->GetPointer();
    const VkAccelerationStructureBuildRangeInfoKHR* const* p_range_infos = ppBuildRangeInfos->GetPointer();

    // Need to grab a device_info, device_table pair
    const auto* first_dst_as =
        object_info_table_.GetVkAccelerationStructureKHRInfo(p_infos_meta[0].dstAccelerationStructure);
    GFXRECON_ASSERT(first_dst_as != nullptr);
    GetDispatchTables(first_dst_as->parent_id);

    // There is no "before" in the state setup section: the destinations are read once, when the section ends.
    auto [new_entry, success] = transfer_params_.emplace(
        std::piecewise_construct,
        std::forward_as_tuple(cmd_index),
        std::forward_as_tuple(device_info_, false, TransferCommandTypes::kCmdBuildAccelerationStructures));
    GFXRECON_ASSERT(success);

    auto* build_params = static_cast<TransferParams::BuildAccelerationStructure*>(new_entry->second.params.get());
    GFXRECON_ASSERT(build_params != nullptr);

    build_params->build_infos.reserve(infoCount);

    for (uint32_t i = 0; i < infoCount; ++i)
    {
        const auto* dst_as =
            object_info_table_.GetVkAccelerationStructureKHRInfo(p_infos_meta[i].dstAccelerationStructure);
        const auto* src_as =
            object_info_table_.GetVkAccelerationStructureKHRInfo(p_infos_meta[i].srcAccelerationStructure);
        GFXRECON_ASSERT(dst_as != nullptr);

        auto& new_build_info = build_params->build_infos.emplace_back(src_as, dst_as, p_infos[i].mode);

        // The acceleration structure itself is serialized when the section ends. Its build input buffers are copied
        // now, into a context of this command's own.
        new_build_info.vk_objects.as_context = std::make_shared<AccelerationStructureDumpResourcesContext>(
            dst_as, device_table_, object_info_table_, device_contexts_);

        // The build has been executed and the address replacer has run, so the build infos hold replay addresses.
        // With no command buffer the copies are recorded into a temporary one, submitted before this returns.
        VkResult res = new_build_info.vk_objects.as_context->CloneBuildAccelerationStructuresInputBuffers(
            {}, p_infos[i], p_range_infos[i], options_.dump_resources_dump_build_AS_input_buffers, true);
        if (res != VK_SUCCESS)
        {
            return res;
        }
    }

    return VK_SUCCESS;
}

VkResult StateSetupTransferDumpingContext::Dump()
{
    // Both indices of the (BeginCommandBuffer, QueueSubmit) pair are zero for the state setup section, and there is
    // no submit info to index into either
    constexpr Index bcb_index                 = 0;
    constexpr Index qs_index                  = 0;
    constexpr Index submit_info_index         = 0;
    constexpr Index submit_info_cmd_buf_index = 0;

    if (!options_.dump_resources_json_per_command)
    {
        delegate_.DumpStart();
    }

    for (auto& [cmd_index, cmd] : transfer_params_)
    {
        TransferParams::TransferParamsBase* base_transfer_cmd = cmd.params.get();
        GetDispatchTables(base_transfer_cmd->parent_device_info_->capture_id);

        const DumpedResourceBase dumped_resource_base(DumpResourcesPipelineStage::kTransfer,
                                                      bcb_index,
                                                      cmd_index,
                                                      qs_index,
                                                      submit_info_index,
                                                      submit_info_cmd_buf_index,
                                                      UNDEFINED_INDEX,
                                                      UNDEFINED_INDEX);

        VulkanDelegateDumpResourceContext res_info(instance_table_, device_table_, compressor_);
        res_info.command_parameters = &cmd;
        res_info.dumped_data        = VulkanDelegateTransferCommandDumpedData();
        auto& host_data      = std::get<VulkanDelegateTransferCommandDumpedData>(res_info.dumped_data);

        base_transfer_cmd->dumped_resources.SetLocation(dumped_resource_base);

        switch (base_transfer_cmd->type)
        {
            case TransferCommandTypes::kCmdInitBuffer:
            {
                auto* init_buffer             = static_cast<TransferParams::InitBufferMetaCommand*>(base_transfer_cmd);
                auto& new_dumped_transfer_cmd = init_buffer->dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kInitBufferMetaCommand,
                                                            init_buffer->dst_buffer,
                                                            init_buffer->data.size());

                res_info.dumped_resource = new_dumped_transfer_cmd.get();
                host_data.dumped_data    = VulkanDelegateBufferDumpedData();

                auto& dumped_host_data = std::get<VulkanDelegateBufferDumpedData>(host_data.dumped_data);
                dumped_host_data.data  = init_buffer->data;
                delegate_.DumpResource(res_info);
            }
            break;

            case TransferCommandTypes::kCmdInitImage:
            {
                auto* init_image = static_cast<TransferParams::InitImageMetaCommand*>(base_transfer_cmd);

                // The image itself is read, in the layout the command left it in
                const VulkanImageInfo* image_info = &init_image->dst_image.image_info;

                auto& new_dumped_transfer_cmd = init_image->dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(dumped_resource_base,
                                                            DumpResourceType::kInitImageMetaCommand,
                                                            init_image->dst_image,
                                                            image_info);

                res_info.dumped_resource = new_dumped_transfer_cmd.get();
                host_data.dumped_data    = VulkanDelegateImageDumpedData();

                // Images initialized in the state setup block should be dumpable, otherwise it wouldn't have been
                // possible to be dumped in the capture file in the first place.
                GFXRECON_ASSERT(CanDumpImage(instance_table_,
                                             device_info_->parent,
                                             image_info,
                                             device_info_->property_feature_info,
                                             device_info_->version_extension_info,
                                             device_info_->enabled_queue_family_flags) == ImageDumpResult::kCanDump);

                auto& new_dumped_init_image =
                    std::get<DumpedInitImageMetaCommand>(new_dumped_transfer_cmd->dumped_resource);
                auto& dumped_image_host_data = std::get<VulkanDelegateImageDumpedData>(host_data.dumped_data);

                const ImageSubresourceRanges subresource_range = {
                    static_cast<VkImageAspectFlags>(init_image->aspect),
                    0,
                    options_.dump_resources_dump_all_image_subresources ? VK_REMAINING_MIP_LEVELS : 1,
                    0,
                    options_.dump_resources_dump_all_image_subresources ? VK_REMAINING_ARRAY_LAYERS : 1,
                    0,
                    options_.dump_resources_dump_all_image_subresources ? REMAINING_Z_INDICES : 1
                };

                VkResult res = DumpImage(new_dumped_init_image.dumped_image,
                                         init_image->dst_image.layout,
                                         options_.dump_resources_scale,
                                         options_.dump_resources_dump_raw_images,
                                         subresource_range,
                                         dumped_image_host_data.data,
                                         device_info_,
                                         device_table_,
                                         instance_table_,
                                         object_info_table_);
                if (res != VK_SUCCESS)
                {
                    GFXRECON_LOG_ERROR("Error dumping image of transfer command (%s)", util::ToString(res).c_str());
                    return res;
                }

                delegate_.DumpResource(res_info);
            }
            break;

            case TransferCommandTypes::kCmdBuildAccelerationStructures:
            {
                auto* build_as = static_cast<TransferParams::BuildAccelerationStructure*>(base_transfer_cmd);
                auto& new_dumped_transfer_cmd = build_as->dumped_resources.dumped_transfer_command =
                    std::make_unique<DumpedTransferCommand>(
                        dumped_resource_base, DumpResourceType::kBuildAccelerationStructure, false);
                auto& new_dumped_build_as =
                    std::get<DumpedBuildAccelerationStructure>(new_dumped_transfer_cmd->dumped_resource);

                res_info.dumped_resource = new_dumped_transfer_cmd.get();
                host_data.dumped_data    = VulkanDelegateDumpedBuildAccelerationStructures();

                auto& host_dumped_build_infos =
                    std::get<VulkanDelegateDumpedBuildAccelerationStructures>(host_data.dumped_data);

                for (auto& build_info : build_as->build_infos)
                {
                    auto& new_dumped_build_info = new_dumped_build_as.dumped_build_infos.emplace_back(
                        build_info.src_as,
                        build_info.dst_as,
                        build_info.mode,
                        build_info.vk_objects.as_info,
                        options_.dump_resources_dump_build_AS_input_buffers);
                    auto& new_host_data_build_info = host_dumped_build_infos.data.emplace_back();

                    // Serializes the acceleration structure the context refers to, which is the original
                    VkResult res = DumpAccelerationStructure(new_dumped_build_info.dumped_as,
                                                             new_host_data_build_info,
                                                             build_info.vk_objects.as_context.get(),
                                                             acceleration_structures_context_,
                                                             device_info_,
                                                             device_table_,
                                                             object_info_table_,
                                                             *instance_table_,
                                                             device_contexts_);
                    if (res != VK_SUCCESS)
                    {
                        GFXRECON_LOG_ERROR("Error dumping build acceleration structure command (%s)",
                                           util::ToString(res).c_str());
                        return res;
                    }
                }

                delegate_.DumpResource(res_info);
            }
            break;

            default:
                GFXRECON_LOG_ERROR("%s() Unhandled dump resources type", __func__)
                GFXRECON_ASSERT(0);
        }

        const VulkanDelegateDumpDrawCallContext transfer_info{
            DumpResourcesPipelineStage::kTransfer, instance_table_, device_table_, &cmd
        };

        delegate_.DumpDrawCallInfo(transfer_info);

        DumpResourcesProgress::Advance();
    }

    if (!options_.dump_resources_json_per_command)
    {
        delegate_.DumpEnd();
    }

    transfer_params_.clear();

    return VK_SUCCESS;
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
