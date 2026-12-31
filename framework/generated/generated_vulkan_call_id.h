/*
** Copyright (c) 2018-2023 Valve Corporation
** Copyright (c) 2018-2026 LunarG, Inc.
** Copyright (c) 2023 Advanced Micro Devices, Inc.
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

/*
** This file is generated from the Khronos Vulkan XML API Registry.
**
*/

#ifndef  GFXRECON_GENERATED_VULKAN_CALL_ID_H
#define  GFXRECON_GENERATED_VULKAN_CALL_ID_H

#include "binding/call_id_of.h"
#include "format/api_call_id.h"
#include "generated/generated_vulkan_schema_types.h"
#include "util/defines.h"

#include "vulkan/vulkan.h"
#include "vk_video/vulkan_video_codec_h264std.h"
#include "vk_video/vulkan_video_codec_h264std_decode.h"
#include "vk_video/vulkan_video_codec_h264std_encode.h"
#include "vk_video/vulkan_video_codec_h265std.h"
#include "vk_video/vulkan_video_codec_h265std_decode.h"
#include "vk_video/vulkan_video_codec_h265std_encode.h"
#include "vk_video/vulkan_video_codecs_common.h"

#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(binding)

// binding::CallId for every command with a Schema: its format::ApiCallId enumerator.
template <> struct CallId<schema::vulkan::api_elements::vkCreateInstance> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateInstance; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyInstance> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyInstance; };
template <> struct CallId<schema::vulkan::api_elements::vkEnumeratePhysicalDevices> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkEnumeratePhysicalDevices; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceFeatures> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceFeatures; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceFormatProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceFormatProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceImageFormatProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceImageFormatProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceMemoryProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceMemoryProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDevice> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDevice; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDevice> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDevice; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceQueue> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceQueue; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueSubmit> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueSubmit; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueWaitIdle> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueWaitIdle; };
template <> struct CallId<schema::vulkan::api_elements::vkDeviceWaitIdle> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDeviceWaitIdle; };
template <> struct CallId<schema::vulkan::api_elements::vkAllocateMemory> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAllocateMemory; };
template <> struct CallId<schema::vulkan::api_elements::vkFreeMemory> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkFreeMemory; };
template <> struct CallId<schema::vulkan::api_elements::vkMapMemory> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkMapMemory; };
template <> struct CallId<schema::vulkan::api_elements::vkUnmapMemory> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUnmapMemory; };
template <> struct CallId<schema::vulkan::api_elements::vkFlushMappedMemoryRanges> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkFlushMappedMemoryRanges; };
template <> struct CallId<schema::vulkan::api_elements::vkInvalidateMappedMemoryRanges> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkInvalidateMappedMemoryRanges; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceMemoryCommitment> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceMemoryCommitment; };
template <> struct CallId<schema::vulkan::api_elements::vkBindBufferMemory> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindBufferMemory; };
template <> struct CallId<schema::vulkan::api_elements::vkBindImageMemory> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindImageMemory; };
template <> struct CallId<schema::vulkan::api_elements::vkGetBufferMemoryRequirements> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetBufferMemoryRequirements; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageMemoryRequirements> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageMemoryRequirements; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageSparseMemoryRequirements> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageSparseMemoryRequirements; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSparseImageFormatProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSparseImageFormatProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueBindSparse> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueBindSparse; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateFence> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateFence; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyFence> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyFence; };
template <> struct CallId<schema::vulkan::api_elements::vkResetFences> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkResetFences; };
template <> struct CallId<schema::vulkan::api_elements::vkGetFenceStatus> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetFenceStatus; };
template <> struct CallId<schema::vulkan::api_elements::vkWaitForFences> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWaitForFences; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateSemaphore> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateSemaphore; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroySemaphore> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroySemaphore; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateQueryPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateQueryPool; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyQueryPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyQueryPool; };
template <> struct CallId<schema::vulkan::api_elements::vkGetQueryPoolResults> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetQueryPoolResults; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateImage; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyImage; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageSubresourceLayout> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageSubresourceLayout; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateImageView> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateImageView; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyImageView> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyImageView; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateCommandPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateCommandPool; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyCommandPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyCommandPool; };
template <> struct CallId<schema::vulkan::api_elements::vkResetCommandPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkResetCommandPool; };
template <> struct CallId<schema::vulkan::api_elements::vkAllocateCommandBuffers> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAllocateCommandBuffers; };
template <> struct CallId<schema::vulkan::api_elements::vkFreeCommandBuffers> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkFreeCommandBuffers; };
template <> struct CallId<schema::vulkan::api_elements::vkBeginCommandBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBeginCommandBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkEndCommandBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkEndCommandBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkResetCommandBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkResetCommandBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyImage; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyBufferToImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyBufferToImage; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyImageToBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyImageToBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdUpdateBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdUpdateBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdFillBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdFillBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPipelineBarrier> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPipelineBarrier; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginQuery> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginQuery; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndQuery> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndQuery; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdResetQueryPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdResetQueryPool; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteTimestamp> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteTimestamp; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyQueryPoolResults> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyQueryPoolResults; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdExecuteCommands> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdExecuteCommands; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateEvent> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateEvent; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyEvent> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyEvent; };
template <> struct CallId<schema::vulkan::api_elements::vkGetEventStatus> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetEventStatus; };
template <> struct CallId<schema::vulkan::api_elements::vkSetEvent> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetEvent; };
template <> struct CallId<schema::vulkan::api_elements::vkResetEvent> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkResetEvent; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateBufferView> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateBufferView; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyBufferView> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyBufferView; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateShaderModule> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateShaderModule; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyShaderModule> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyShaderModule; };
template <> struct CallId<schema::vulkan::api_elements::vkCreatePipelineCache> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreatePipelineCache; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyPipelineCache> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyPipelineCache; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPipelineCacheData> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPipelineCacheData; };
template <> struct CallId<schema::vulkan::api_elements::vkMergePipelineCaches> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkMergePipelineCaches; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateComputePipelines> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateComputePipelines; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyPipeline> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyPipeline; };
template <> struct CallId<schema::vulkan::api_elements::vkCreatePipelineLayout> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreatePipelineLayout; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyPipelineLayout> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyPipelineLayout; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateSampler> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateSampler; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroySampler> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroySampler; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDescriptorSetLayout> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDescriptorSetLayout; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDescriptorSetLayout> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDescriptorSetLayout; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDescriptorPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDescriptorPool; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDescriptorPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDescriptorPool; };
template <> struct CallId<schema::vulkan::api_elements::vkResetDescriptorPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkResetDescriptorPool; };
template <> struct CallId<schema::vulkan::api_elements::vkAllocateDescriptorSets> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAllocateDescriptorSets; };
template <> struct CallId<schema::vulkan::api_elements::vkFreeDescriptorSets> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkFreeDescriptorSets; };
template <> struct CallId<schema::vulkan::api_elements::vkUpdateDescriptorSets> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUpdateDescriptorSets; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindPipeline> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindPipeline; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindDescriptorSets> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindDescriptorSets; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdClearColorImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdClearColorImage; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDispatch> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDispatch; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDispatchIndirect> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDispatchIndirect; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetEvent> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetEvent; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdResetEvent> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdResetEvent; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWaitEvents> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWaitEvents; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPushConstants> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPushConstants; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateGraphicsPipelines> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateGraphicsPipelines; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateFramebuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateFramebuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyFramebuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyFramebuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateRenderPass> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateRenderPass; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyRenderPass> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyRenderPass; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRenderAreaGranularity> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRenderAreaGranularity; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetViewport> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetViewport; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetScissor> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetScissor; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetLineWidth> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetLineWidth; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthBias> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthBias; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetBlendConstants> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetBlendConstants; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthBounds> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthBounds; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetStencilCompareMask> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetStencilCompareMask; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetStencilWriteMask> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetStencilWriteMask; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetStencilReference> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetStencilReference; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindIndexBuffer> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindIndexBuffer; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindVertexBuffers> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindVertexBuffers; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDraw> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDraw; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndexed> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndexed; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndirect> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndirect; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndexedIndirect> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirect; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBlitImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBlitImage; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdClearDepthStencilImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdClearDepthStencilImage; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdClearAttachments> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdClearAttachments; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdResolveImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdResolveImage; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginRenderPass> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginRenderPass; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdNextSubpass> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdNextSubpass; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndRenderPass> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndRenderPass; };
template <> struct CallId<schema::vulkan::api_elements::vkBindBufferMemory2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindBufferMemory2; };
template <> struct CallId<schema::vulkan::api_elements::vkBindImageMemory2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindImageMemory2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceGroupPeerMemoryFeatures> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceGroupPeerMemoryFeatures; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDeviceMask> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDeviceMask; };
template <> struct CallId<schema::vulkan::api_elements::vkEnumeratePhysicalDeviceGroups> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkEnumeratePhysicalDeviceGroups; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageMemoryRequirements2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageMemoryRequirements2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetBufferMemoryRequirements2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetBufferMemoryRequirements2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageSparseMemoryRequirements2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageSparseMemoryRequirements2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceFeatures2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceFeatures2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceProperties2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceProperties2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceFormatProperties2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceFormatProperties2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceImageFormatProperties2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceImageFormatProperties2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyProperties2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyProperties2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceMemoryProperties2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceMemoryProperties2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSparseImageFormatProperties2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSparseImageFormatProperties2; };
template <> struct CallId<schema::vulkan::api_elements::vkTrimCommandPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkTrimCommandPool; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceQueue2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceQueue2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceExternalBufferProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalBufferProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceExternalFenceProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalFenceProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceExternalSemaphoreProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalSemaphoreProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDispatchBase> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDispatchBase; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDescriptorUpdateTemplate> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDescriptorUpdateTemplate; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDescriptorUpdateTemplate> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDescriptorUpdateTemplate; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDescriptorSetLayoutSupport> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutSupport; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateSamplerYcbcrConversion> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateSamplerYcbcrConversion; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroySamplerYcbcrConversion> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroySamplerYcbcrConversion; };
template <> struct CallId<schema::vulkan::api_elements::vkResetQueryPool> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkResetQueryPool; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSemaphoreCounterValue> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSemaphoreCounterValue; };
template <> struct CallId<schema::vulkan::api_elements::vkWaitSemaphores> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWaitSemaphores; };
template <> struct CallId<schema::vulkan::api_elements::vkSignalSemaphore> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSignalSemaphore; };
template <> struct CallId<schema::vulkan::api_elements::vkGetBufferDeviceAddress> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetBufferDeviceAddress; };
template <> struct CallId<schema::vulkan::api_elements::vkGetBufferOpaqueCaptureAddress> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetBufferOpaqueCaptureAddress; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceMemoryOpaqueCaptureAddress> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceMemoryOpaqueCaptureAddress; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndirectCount> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndirectCount; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndexedIndirectCount> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirectCount; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateRenderPass2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateRenderPass2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginRenderPass2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginRenderPass2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdNextSubpass2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdNextSubpass2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndRenderPass2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndRenderPass2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceToolProperties> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceToolProperties; };
template <> struct CallId<schema::vulkan::api_elements::vkCreatePrivateDataSlot> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreatePrivateDataSlot; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyPrivateDataSlot> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyPrivateDataSlot; };
template <> struct CallId<schema::vulkan::api_elements::vkSetPrivateData> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetPrivateData; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPrivateData> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPrivateData; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPipelineBarrier2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPipelineBarrier2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteTimestamp2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteTimestamp2; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueSubmit2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueSubmit2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyBuffer2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyBuffer2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyImage2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyImage2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyBufferToImage2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyBufferToImage2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyImageToBuffer2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyImageToBuffer2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceBufferMemoryRequirements> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceBufferMemoryRequirements; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceImageMemoryRequirements> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceImageMemoryRequirements; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceImageSparseMemoryRequirements> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceImageSparseMemoryRequirements; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetEvent2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetEvent2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdResetEvent2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdResetEvent2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWaitEvents2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWaitEvents2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBlitImage2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBlitImage2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdResolveImage2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdResolveImage2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginRendering> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginRendering; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndRendering> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndRendering; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCullMode> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCullMode; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetFrontFace> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetFrontFace; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPrimitiveTopology> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPrimitiveTopology; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetViewportWithCount> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetViewportWithCount; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetScissorWithCount> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetScissorWithCount; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindVertexBuffers2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindVertexBuffers2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthTestEnable> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthTestEnable; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthWriteEnable> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthWriteEnable; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthCompareOp> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthCompareOp; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthBoundsTestEnable> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthBoundsTestEnable; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetStencilTestEnable> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetStencilTestEnable; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetStencilOp> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetStencilOp; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRasterizerDiscardEnable> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRasterizerDiscardEnable; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthBiasEnable> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthBiasEnable; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPrimitiveRestartEnable> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPrimitiveRestartEnable; };
template <> struct CallId<schema::vulkan::api_elements::vkMapMemory2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkMapMemory2; };
template <> struct CallId<schema::vulkan::api_elements::vkUnmapMemory2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUnmapMemory2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceImageSubresourceLayout> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceImageSubresourceLayout; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageSubresourceLayout2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageSubresourceLayout2; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyMemoryToImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyMemoryToImage; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyImageToMemory> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyImageToMemory; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyImageToImage> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyImageToImage; };
template <> struct CallId<schema::vulkan::api_elements::vkTransitionImageLayout> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkTransitionImageLayout; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPushDescriptorSet> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPushDescriptorSet; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindDescriptorSets2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindDescriptorSets2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPushConstants2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPushConstants2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPushDescriptorSet2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPushDescriptorSet2; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetLineStipple> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetLineStipple; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindIndexBuffer2> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindIndexBuffer2; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRenderingAreaGranularity> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRenderingAreaGranularity; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRenderingAttachmentLocations> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRenderingAttachmentLocations; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRenderingInputAttachmentIndices> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRenderingInputAttachmentIndices; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroySurfaceKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroySurfaceKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceSupportKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceSupportKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceCapabilitiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceCapabilitiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceFormatsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceFormatsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSurfacePresentModesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfacePresentModesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateSwapchainKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateSwapchainKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroySwapchainKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroySwapchainKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSwapchainImagesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSwapchainImagesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkAcquireNextImageKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAcquireNextImageKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkQueuePresentKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueuePresentKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceGroupPresentCapabilitiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceGroupPresentCapabilitiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceGroupSurfacePresentModesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceGroupSurfacePresentModesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDevicePresentRectanglesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDevicePresentRectanglesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkAcquireNextImage2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAcquireNextImage2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceDisplayPropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceDisplayPropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceDisplayPlanePropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceDisplayPlanePropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDisplayPlaneSupportedDisplaysKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDisplayPlaneSupportedDisplaysKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDisplayModePropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDisplayModePropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDisplayModeKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDisplayModeKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDisplayPlaneCapabilitiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDisplayPlaneCapabilitiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDisplayPlaneSurfaceKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDisplayPlaneSurfaceKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateSharedSwapchainsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateSharedSwapchainsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateXlibSurfaceKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateXlibSurfaceKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceXlibPresentationSupportKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceXlibPresentationSupportKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateXcbSurfaceKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateXcbSurfaceKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceXcbPresentationSupportKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceXcbPresentationSupportKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateWaylandSurfaceKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateWaylandSurfaceKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceWaylandPresentationSupportKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceWaylandPresentationSupportKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateAndroidSurfaceKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateAndroidSurfaceKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateWin32SurfaceKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateWin32SurfaceKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceWin32PresentationSupportKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceWin32PresentationSupportKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceVideoCapabilitiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceVideoCapabilitiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceVideoFormatPropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceVideoFormatPropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateVideoSessionKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateVideoSessionKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyVideoSessionKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyVideoSessionKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetVideoSessionMemoryRequirementsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetVideoSessionMemoryRequirementsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkBindVideoSessionMemoryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindVideoSessionMemoryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateVideoSessionParametersKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateVideoSessionParametersKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkUpdateVideoSessionParametersKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUpdateVideoSessionParametersKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyVideoSessionParametersKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyVideoSessionParametersKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginVideoCodingKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginVideoCodingKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndVideoCodingKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndVideoCodingKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdControlVideoCodingKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdControlVideoCodingKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDecodeVideoKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDecodeVideoKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginRenderingKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginRenderingKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndRenderingKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndRenderingKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceFeatures2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceFeatures2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceFormatProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceFormatProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceImageFormatProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceImageFormatProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceMemoryProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceMemoryProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSparseImageFormatProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSparseImageFormatProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceGroupPeerMemoryFeaturesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceGroupPeerMemoryFeaturesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDeviceMaskKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDeviceMaskKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDispatchBaseKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDispatchBaseKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkTrimCommandPoolKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkTrimCommandPoolKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkEnumeratePhysicalDeviceGroupsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkEnumeratePhysicalDeviceGroupsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceExternalBufferPropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalBufferPropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryWin32HandleKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryWin32HandleKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryWin32HandlePropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryWin32HandlePropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryFdKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryFdKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryFdPropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryFdPropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceExternalSemaphorePropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalSemaphorePropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkImportSemaphoreWin32HandleKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkImportSemaphoreWin32HandleKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSemaphoreWin32HandleKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSemaphoreWin32HandleKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkImportSemaphoreFdKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkImportSemaphoreFdKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSemaphoreFdKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSemaphoreFdKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPushDescriptorSetKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPushDescriptorSetKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDescriptorUpdateTemplateKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDescriptorUpdateTemplateKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDescriptorUpdateTemplateKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDescriptorUpdateTemplateKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateRenderPass2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateRenderPass2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginRenderPass2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginRenderPass2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdNextSubpass2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdNextSubpass2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndRenderPass2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndRenderPass2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSwapchainStatusKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSwapchainStatusKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceExternalFencePropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalFencePropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkImportFenceWin32HandleKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkImportFenceWin32HandleKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetFenceWin32HandleKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetFenceWin32HandleKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkImportFenceFdKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkImportFenceFdKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetFenceFdKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetFenceFdKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkAcquireProfilingLockKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAcquireProfilingLockKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkReleaseProfilingLockKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkReleaseProfilingLockKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceCapabilities2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceCapabilities2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceFormats2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceFormats2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceDisplayProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceDisplayProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceDisplayPlaneProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceDisplayPlaneProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDisplayModeProperties2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDisplayModeProperties2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDisplayPlaneCapabilities2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDisplayPlaneCapabilities2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageMemoryRequirements2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageMemoryRequirements2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetBufferMemoryRequirements2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetBufferMemoryRequirements2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageSparseMemoryRequirements2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageSparseMemoryRequirements2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateSamplerYcbcrConversionKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateSamplerYcbcrConversionKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroySamplerYcbcrConversionKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroySamplerYcbcrConversionKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkBindBufferMemory2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindBufferMemory2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkBindImageMemory2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindImageMemory2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDescriptorSetLayoutSupportKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutSupportKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndirectCountKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndirectCountKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndexedIndirectCountKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirectCountKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSemaphoreCounterValueKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSemaphoreCounterValueKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkWaitSemaphoresKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWaitSemaphoresKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkSignalSemaphoreKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSignalSemaphoreKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceFragmentShadingRatesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceFragmentShadingRatesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetFragmentShadingRateKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetFragmentShadingRateKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRenderingAttachmentLocationsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRenderingAttachmentLocationsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRenderingInputAttachmentIndicesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRenderingInputAttachmentIndicesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkWaitForPresentKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWaitForPresentKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetBufferDeviceAddressKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetBufferDeviceAddressKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetBufferOpaqueCaptureAddressKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetBufferOpaqueCaptureAddressKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceMemoryOpaqueCaptureAddressKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceMemoryOpaqueCaptureAddressKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDeferredOperationKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDeferredOperationKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDeferredOperationKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDeferredOperationKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeferredOperationMaxConcurrencyKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeferredOperationMaxConcurrencyKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeferredOperationResultKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeferredOperationResultKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDeferredOperationJoinKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDeferredOperationJoinKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPipelineExecutablePropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPipelineExecutablePropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPipelineExecutableStatisticsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPipelineExecutableStatisticsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPipelineExecutableInternalRepresentationsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPipelineExecutableInternalRepresentationsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkMapMemory2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkMapMemory2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkUnmapMemory2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUnmapMemory2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetEncodedVideoSessionParametersKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetEncodedVideoSessionParametersKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEncodeVideoKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEncodeVideoKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetEvent2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetEvent2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdResetEvent2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdResetEvent2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWaitEvents2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWaitEvents2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPipelineBarrier2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPipelineBarrier2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteTimestamp2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteTimestamp2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueSubmit2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueSubmit2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindIndexBuffer3KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindIndexBuffer3KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindVertexBuffers3KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindVertexBuffers3KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndirect2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndirect2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndexedIndirect2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirect2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDispatchIndirect2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDispatchIndirect2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyMemoryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyMemoryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyMemoryToImageKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyMemoryToImageKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyImageToMemoryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyImageToMemoryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdUpdateMemoryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdUpdateMemoryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdFillMemoryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdFillMemoryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyQueryPoolResultsToMemoryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyQueryPoolResultsToMemoryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndirectCount2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndirectCount2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndexedIndirectCount2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirectCount2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginConditionalRendering2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginConditionalRendering2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindTransformFeedbackBuffers2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindTransformFeedbackBuffers2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginTransformFeedback2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginTransformFeedback2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndTransformFeedback2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndTransformFeedback2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndirectByteCount2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndirectByteCount2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirect2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirect2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectCount2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectCount2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteMarkerToMemoryAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteMarkerToMemoryAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateAccelerationStructure2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateAccelerationStructure2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyBuffer2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyBuffer2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyImage2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyImage2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyBufferToImage2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyBufferToImage2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyImageToBuffer2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyImageToBuffer2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBlitImage2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBlitImage2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdResolveImage2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdResolveImage2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdTraceRaysIndirect2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdTraceRaysIndirect2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceBufferMemoryRequirementsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceBufferMemoryRequirementsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceImageMemoryRequirementsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceImageMemoryRequirementsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceImageSparseMemoryRequirementsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceImageSparseMemoryRequirementsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindIndexBuffer2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindIndexBuffer2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRenderingAreaGranularityKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRenderingAreaGranularityKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceImageSubresourceLayoutKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceImageSubresourceLayoutKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageSubresourceLayout2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageSubresourceLayout2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkWaitForPresent2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWaitForPresent2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreatePipelineBinariesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreatePipelineBinariesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyPipelineBinaryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyPipelineBinaryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPipelineKeyKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPipelineKeyKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPipelineBinaryDataKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPipelineBinaryDataKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkReleaseCapturedPipelineDataKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkReleaseCapturedPipelineDataKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkReleaseSwapchainImagesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkReleaseSwapchainImagesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetLineStippleKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetLineStippleKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceCalibrateableTimeDomainsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetCalibratedTimestampsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetCalibratedTimestampsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindDescriptorSets2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindDescriptorSets2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPushConstants2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPushConstants2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPushDescriptorSet2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPushDescriptorSet2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDescriptorBufferOffsets2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDescriptorBufferOffsets2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindDescriptorBufferEmbeddedSamplers2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindDescriptorBufferEmbeddedSamplers2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyMemoryIndirectKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyMemoryIndirectKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyMemoryToImageIndirectKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyMemoryToImageIndirectKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceFaultReportsKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceFaultReportsKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceFaultDebugInfoKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceFaultDebugInfoKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndRendering2KHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndRendering2KHR; };
template <> struct CallId<schema::vulkan::api_elements::vkFrameBoundaryANDROID> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkFrameBoundaryANDROID; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDebugReportCallbackEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDebugReportCallbackEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDebugReportCallbackEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDebugReportCallbackEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDebugReportMessageEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDebugReportMessageEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDebugMarkerSetObjectTagEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDebugMarkerSetObjectTagEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDebugMarkerSetObjectNameEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDebugMarkerSetObjectNameEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDebugMarkerBeginEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDebugMarkerBeginEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDebugMarkerEndEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDebugMarkerEndEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDebugMarkerInsertEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDebugMarkerInsertEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindTransformFeedbackBuffersEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindTransformFeedbackBuffersEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginTransformFeedbackEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginTransformFeedbackEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndTransformFeedbackEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndTransformFeedbackEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginQueryIndexedEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginQueryIndexedEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndQueryIndexedEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndQueryIndexedEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndirectByteCountEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndirectByteCountEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageViewHandleNVX> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageViewHandleNVX; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageViewHandle64NVX> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageViewHandle64NVX; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageViewAddressNVX> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageViewAddressNVX; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceCombinedImageSamplerIndexNVX> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceCombinedImageSamplerIndexNVX; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndirectCountAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndirectCountAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawIndexedIndirectCountAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirectCountAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkGetShaderInfoAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetShaderInfoAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateStreamDescriptorSurfaceGGP> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateStreamDescriptorSurfaceGGP; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceExternalImageFormatPropertiesNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalImageFormatPropertiesNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryWin32HandleNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryWin32HandleNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateViSurfaceNN> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateViSurfaceNN; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginConditionalRenderingEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginConditionalRenderingEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndConditionalRenderingEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndConditionalRenderingEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetViewportWScalingNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetViewportWScalingNV; };
template <> struct CallId<schema::vulkan::api_elements::vkReleaseDisplayEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkReleaseDisplayEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkAcquireXlibDisplayEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAcquireXlibDisplayEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRandROutputDisplayEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRandROutputDisplayEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceCapabilities2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceCapabilities2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDisplayPowerControlEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDisplayPowerControlEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkRegisterDeviceEventEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkRegisterDeviceEventEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkRegisterDisplayEventEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkRegisterDisplayEventEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSwapchainCounterEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSwapchainCounterEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRefreshCycleDurationGOOGLE> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRefreshCycleDurationGOOGLE; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPastPresentationTimingGOOGLE> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPastPresentationTimingGOOGLE; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDiscardRectangleEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDiscardRectangleEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDiscardRectangleEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDiscardRectangleEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDiscardRectangleModeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDiscardRectangleModeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkSetHdrMetadataEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetHdrMetadataEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateIOSSurfaceMVK> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateIOSSurfaceMVK; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateMacOSSurfaceMVK> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateMacOSSurfaceMVK; };
template <> struct CallId<schema::vulkan::api_elements::vkSetDebugUtilsObjectNameEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetDebugUtilsObjectNameEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkSetDebugUtilsObjectTagEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetDebugUtilsObjectTagEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueBeginDebugUtilsLabelEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueBeginDebugUtilsLabelEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueEndDebugUtilsLabelEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueEndDebugUtilsLabelEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueInsertDebugUtilsLabelEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueInsertDebugUtilsLabelEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginDebugUtilsLabelEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginDebugUtilsLabelEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndDebugUtilsLabelEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndDebugUtilsLabelEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdInsertDebugUtilsLabelEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdInsertDebugUtilsLabelEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDebugUtilsMessengerEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDebugUtilsMessengerEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDebugUtilsMessengerEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDebugUtilsMessengerEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkSubmitDebugUtilsMessageEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSubmitDebugUtilsMessageEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetAndroidHardwareBufferPropertiesANDROID> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetAndroidHardwareBufferPropertiesANDROID; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryAndroidHardwareBufferANDROID> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryAndroidHardwareBufferANDROID; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateGpaSessionAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateGpaSessionAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyGpaSessionAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyGpaSessionAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkSetGpaDeviceClockModeAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetGpaDeviceClockModeAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkGetGpaDeviceClockInfoAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetGpaDeviceClockInfoAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginGpaSessionAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginGpaSessionAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndGpaSessionAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndGpaSessionAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginGpaSampleAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginGpaSampleAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndGpaSampleAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndGpaSampleAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkGetGpaSessionStatusAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetGpaSessionStatusAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkGetGpaSessionResultsAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetGpaSessionResultsAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkResetGpaSessionAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkResetGpaSessionAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyGpaSessionResultsAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyGpaSessionResultsAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkWriteSamplerDescriptorsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWriteSamplerDescriptorsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkWriteResourceDescriptorsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWriteResourceDescriptorsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindSamplerHeapEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindSamplerHeapEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindResourceHeapEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindResourceHeapEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPushDataEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPushDataEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceDescriptorSizeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceDescriptorSizeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkRegisterCustomBorderColorEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkRegisterCustomBorderColorEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkUnregisterCustomBorderColorEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUnregisterCustomBorderColorEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetSampleLocationsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetSampleLocationsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceMultisamplePropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceMultisamplePropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageDrmFormatModifierPropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageDrmFormatModifierPropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateValidationCacheEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateValidationCacheEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyValidationCacheEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyValidationCacheEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkMergeValidationCachesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkMergeValidationCachesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetValidationCacheDataEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetValidationCacheDataEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindShadingRateImageNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindShadingRateImageNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetViewportShadingRatePaletteNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetViewportShadingRatePaletteNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCoarseSampleOrderNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCoarseSampleOrderNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateAccelerationStructureNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateAccelerationStructureNV; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyAccelerationStructureNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyAccelerationStructureNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetAccelerationStructureMemoryRequirementsNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetAccelerationStructureMemoryRequirementsNV; };
template <> struct CallId<schema::vulkan::api_elements::vkBindAccelerationStructureMemoryNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindAccelerationStructureMemoryNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBuildAccelerationStructureNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBuildAccelerationStructureNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyAccelerationStructureNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyAccelerationStructureNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdTraceRaysNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdTraceRaysNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateRayTracingPipelinesNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateRayTracingPipelinesNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRayTracingShaderGroupHandlesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRayTracingShaderGroupHandlesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRayTracingShaderGroupHandlesNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRayTracingShaderGroupHandlesNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetAccelerationStructureHandleNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetAccelerationStructureHandleNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteAccelerationStructuresPropertiesNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteAccelerationStructuresPropertiesNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCompileDeferredNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCompileDeferredNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryHostPointerPropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryHostPointerPropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteBufferMarkerAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteBufferMarkerAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteBufferMarker2AMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteBufferMarker2AMD; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceCalibrateableTimeDomainsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceCalibrateableTimeDomainsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetCalibratedTimestampsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetCalibratedTimestampsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMeshTasksNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMeshTasksNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectCountNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectCountNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetExclusiveScissorEnableNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetExclusiveScissorEnableNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetExclusiveScissorNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetExclusiveScissorNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCheckpointNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCheckpointNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetQueueCheckpointDataNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetQueueCheckpointDataNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetQueueCheckpointData2NV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetQueueCheckpointData2NV; };
template <> struct CallId<schema::vulkan::api_elements::vkSetSwapchainPresentTimingQueueSizeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetSwapchainPresentTimingQueueSizeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSwapchainTimingPropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSwapchainTimingPropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSwapchainTimeDomainPropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSwapchainTimeDomainPropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPastPresentationTimingEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPastPresentationTimingEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkInitializePerformanceApiINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkInitializePerformanceApiINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkUninitializePerformanceApiINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUninitializePerformanceApiINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPerformanceMarkerINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPerformanceMarkerINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPerformanceStreamMarkerINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPerformanceStreamMarkerINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPerformanceOverrideINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPerformanceOverrideINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkAcquirePerformanceConfigurationINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAcquirePerformanceConfigurationINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkReleasePerformanceConfigurationINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkReleasePerformanceConfigurationINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueSetPerformanceConfigurationINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueSetPerformanceConfigurationINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPerformanceParameterINTEL> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPerformanceParameterINTEL; };
template <> struct CallId<schema::vulkan::api_elements::vkSetLocalDimmingAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetLocalDimmingAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateImagePipeSurfaceFUCHSIA> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateImagePipeSurfaceFUCHSIA; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateMetalSurfaceEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateMetalSurfaceEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetBufferDeviceAddressEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetBufferDeviceAddressEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceToolPropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceToolPropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeMatrixPropertiesNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeMatrixPropertiesNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceSurfacePresentModes2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfacePresentModes2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkAcquireFullScreenExclusiveModeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAcquireFullScreenExclusiveModeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkReleaseFullScreenExclusiveModeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkReleaseFullScreenExclusiveModeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceGroupSurfacePresentModes2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceGroupSurfacePresentModes2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateHeadlessSurfaceEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateHeadlessSurfaceEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetLineStippleEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetLineStippleEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkResetQueryPoolEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkResetQueryPoolEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCullModeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCullModeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetFrontFaceEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetFrontFaceEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPrimitiveTopologyEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPrimitiveTopologyEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetViewportWithCountEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetViewportWithCountEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetScissorWithCountEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetScissorWithCountEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindVertexBuffers2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindVertexBuffers2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthTestEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthTestEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthWriteEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthWriteEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthCompareOpEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthCompareOpEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthBoundsTestEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthBoundsTestEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetStencilTestEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetStencilTestEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetStencilOpEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetStencilOpEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyMemoryToImageEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyMemoryToImageEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyImageToMemoryEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyImageToMemoryEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyImageToImageEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyImageToImageEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkTransitionImageLayoutEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkTransitionImageLayoutEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetImageSubresourceLayout2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetImageSubresourceLayout2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkReleaseSwapchainImagesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkReleaseSwapchainImagesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetGeneratedCommandsMemoryRequirementsNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetGeneratedCommandsMemoryRequirementsNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPreprocessGeneratedCommandsNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPreprocessGeneratedCommandsNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdExecuteGeneratedCommandsNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdExecuteGeneratedCommandsNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindPipelineShaderGroupNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindPipelineShaderGroupNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateIndirectCommandsLayoutNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateIndirectCommandsLayoutNV; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyIndirectCommandsLayoutNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyIndirectCommandsLayoutNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthBias2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthBias2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkAcquireDrmDisplayEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAcquireDrmDisplayEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDrmDisplayEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDrmDisplayEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreatePrivateDataSlotEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreatePrivateDataSlotEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyPrivateDataSlotEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyPrivateDataSlotEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkSetPrivateDataEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetPrivateDataEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPrivateDataEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPrivateDataEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueSetPerfHintQCOM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueSetPerfHintQCOM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDispatchTileQCOM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDispatchTileQCOM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginPerTileExecutionQCOM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginPerTileExecutionQCOM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndPerTileExecutionQCOM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndPerTileExecutionQCOM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDescriptorSetLayoutSizeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutSizeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDescriptorSetLayoutBindingOffsetEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutBindingOffsetEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDescriptorEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDescriptorEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindDescriptorBuffersEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindDescriptorBuffersEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDescriptorBufferOffsetsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDescriptorBufferOffsetsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindDescriptorBufferEmbeddedSamplersEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindDescriptorBufferEmbeddedSamplersEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetFragmentShadingRateEnumNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetFragmentShadingRateEnumNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceFaultInfoEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceFaultInfoEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkAcquireWinrtDisplayNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAcquireWinrtDisplayNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetWinrtDisplayNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetWinrtDisplayNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDirectFBSurfaceEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDirectFBSurfaceEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceDirectFBPresentationSupportEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceDirectFBPresentationSupportEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetVertexInputEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetVertexInputEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryZirconHandleFUCHSIA> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryZirconHandleFUCHSIA; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryZirconHandlePropertiesFUCHSIA> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryZirconHandlePropertiesFUCHSIA; };
template <> struct CallId<schema::vulkan::api_elements::vkImportSemaphoreZirconHandleFUCHSIA> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkImportSemaphoreZirconHandleFUCHSIA; };
template <> struct CallId<schema::vulkan::api_elements::vkGetSemaphoreZirconHandleFUCHSIA> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetSemaphoreZirconHandleFUCHSIA; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindInvocationMaskHUAWEI> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindInvocationMaskHUAWEI; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryRemoteAddressNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryRemoteAddressNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPatchControlPointsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPatchControlPointsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRasterizerDiscardEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRasterizerDiscardEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthBiasEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthBiasEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetLogicOpEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetLogicOpEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPrimitiveRestartEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPrimitiveRestartEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateScreenSurfaceQNX> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateScreenSurfaceQNX; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceScreenPresentationSupportQNX> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceScreenPresentationSupportQNX; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetColorWriteEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetColorWriteEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMultiEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMultiEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMultiIndexedEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMultiIndexedEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateMicromapEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateMicromapEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyMicromapEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyMicromapEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBuildMicromapsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBuildMicromapsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkBuildMicromapsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBuildMicromapsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyMicromapEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyMicromapEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyMicromapToMemoryEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyMicromapToMemoryEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyMemoryToMicromapEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyMemoryToMicromapEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkWriteMicromapsPropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWriteMicromapsPropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyMicromapEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyMicromapEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyMicromapToMemoryEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyMicromapToMemoryEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyMemoryToMicromapEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyMemoryToMicromapEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteMicromapsPropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteMicromapsPropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceMicromapCompatibilityEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceMicromapCompatibilityEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMicromapBuildSizesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMicromapBuildSizesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawClusterHUAWEI> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawClusterHUAWEI; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawClusterIndirectHUAWEI> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawClusterIndirectHUAWEI; };
template <> struct CallId<schema::vulkan::api_elements::vkSetDeviceMemoryPriorityEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetDeviceMemoryPriorityEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDispatchParametersARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDispatchParametersARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDescriptorSetLayoutHostMappingInfoVALVE> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutHostMappingInfoVALVE; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDescriptorSetHostMappingVALVE> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDescriptorSetHostMappingVALVE; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPipelineIndirectMemoryRequirementsNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPipelineIndirectMemoryRequirementsNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdUpdatePipelineIndirectBufferNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdUpdatePipelineIndirectBufferNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPipelineIndirectDeviceAddressNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPipelineIndirectDeviceAddressNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthClampEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthClampEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPolygonModeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPolygonModeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRasterizationSamplesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRasterizationSamplesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetSampleMaskEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetSampleMaskEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetAlphaToCoverageEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetAlphaToCoverageEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetAlphaToOneEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetAlphaToOneEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetLogicOpEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetLogicOpEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetColorBlendEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetColorBlendEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetColorBlendEquationEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetColorBlendEquationEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetColorWriteMaskEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetColorWriteMaskEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetTessellationDomainOriginEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetTessellationDomainOriginEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRasterizationStreamEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRasterizationStreamEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetConservativeRasterizationModeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetConservativeRasterizationModeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetExtraPrimitiveOverestimationSizeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetExtraPrimitiveOverestimationSizeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthClipEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthClipEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetSampleLocationsEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetSampleLocationsEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetColorBlendAdvancedEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetColorBlendAdvancedEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetProvokingVertexModeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetProvokingVertexModeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetLineRasterizationModeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetLineRasterizationModeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetLineStippleEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetLineStippleEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthClipNegativeOneToOneEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthClipNegativeOneToOneEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetViewportWScalingEnableNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetViewportWScalingEnableNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetViewportSwizzleNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetViewportSwizzleNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCoverageToColorEnableNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCoverageToColorEnableNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCoverageToColorLocationNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCoverageToColorLocationNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCoverageModulationModeNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCoverageModulationModeNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCoverageModulationTableEnableNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCoverageModulationTableEnableNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCoverageModulationTableNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCoverageModulationTableNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetShadingRateImageEnableNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetShadingRateImageEnableNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRepresentativeFragmentTestEnableNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRepresentativeFragmentTestEnableNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetCoverageReductionModeNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetCoverageReductionModeNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateTensorARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateTensorARM; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyTensorARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyTensorARM; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateTensorViewARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateTensorViewARM; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyTensorViewARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyTensorViewARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetTensorMemoryRequirementsARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetTensorMemoryRequirementsARM; };
template <> struct CallId<schema::vulkan::api_elements::vkBindTensorMemoryARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindTensorMemoryARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceTensorMemoryRequirementsARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceTensorMemoryRequirementsARM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyTensorARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyTensorARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceExternalTensorPropertiesARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalTensorPropertiesARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetShaderModuleIdentifierEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetShaderModuleIdentifierEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetShaderModuleCreateInfoIdentifierEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetShaderModuleCreateInfoIdentifierEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceOpticalFlowImageFormatsNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceOpticalFlowImageFormatsNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateOpticalFlowSessionNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateOpticalFlowSessionNV; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyOpticalFlowSessionNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyOpticalFlowSessionNV; };
template <> struct CallId<schema::vulkan::api_elements::vkBindOpticalFlowSessionImageNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindOpticalFlowSessionImageNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdOpticalFlowExecuteNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdOpticalFlowExecuteNV; };
template <> struct CallId<schema::vulkan::api_elements::vkAntiLagUpdateAMD> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkAntiLagUpdateAMD; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateShadersEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateShadersEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyShaderEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyShaderEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetShaderBinaryDataEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetShaderBinaryDataEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindShadersEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindShadersEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetDepthClampRangeEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetDepthClampRangeEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetFramebufferTilePropertiesQCOM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetFramebufferTilePropertiesQCOM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDynamicRenderingTilePropertiesQCOM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDynamicRenderingTilePropertiesQCOM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeVectorPropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeVectorPropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeVectorPropertiesNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeVectorPropertiesNV; };
template <> struct CallId<schema::vulkan::api_elements::vkConvertCooperativeVectorMatrixEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkConvertCooperativeVectorMatrixEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkConvertCooperativeVectorMatrixNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkConvertCooperativeVectorMatrixNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdConvertCooperativeVectorMatrixEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdConvertCooperativeVectorMatrixEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdConvertCooperativeVectorMatrixNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdConvertCooperativeVectorMatrixNV; };
template <> struct CallId<schema::vulkan::api_elements::vkSetLatencySleepModeNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetLatencySleepModeNV; };
template <> struct CallId<schema::vulkan::api_elements::vkLatencySleepNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkLatencySleepNV; };
template <> struct CallId<schema::vulkan::api_elements::vkSetLatencyMarkerNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkSetLatencyMarkerNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetLatencyTimingsNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetLatencyTimingsNV; };
template <> struct CallId<schema::vulkan::api_elements::vkQueueNotifyOutOfBandNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkQueueNotifyOutOfBandNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDataGraphPipelinesARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDataGraphPipelinesARM; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateDataGraphPipelineSessionARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateDataGraphPipelineSessionARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDataGraphPipelineSessionBindPointRequirementsARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDataGraphPipelineSessionBindPointRequirementsARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDataGraphPipelineSessionMemoryRequirementsARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDataGraphPipelineSessionMemoryRequirementsARM; };
template <> struct CallId<schema::vulkan::api_elements::vkBindDataGraphPipelineSessionMemoryARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkBindDataGraphPipelineSessionMemoryARM; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyDataGraphPipelineSessionARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyDataGraphPipelineSessionARM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDispatchDataGraphARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDispatchDataGraphARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDataGraphPipelineAvailablePropertiesARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDataGraphPipelineAvailablePropertiesARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDataGraphPipelinePropertiesARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDataGraphPipelinePropertiesARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetAttachmentFeedbackLoopEnableEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetAttachmentFeedbackLoopEnableEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBindTileMemoryQCOM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBindTileMemoryQCOM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDecompressMemoryEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDecompressMemoryEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDecompressMemoryIndirectCountEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDecompressMemoryIndirectCountEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPartitionedAccelerationStructuresBuildSizesNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPartitionedAccelerationStructuresBuildSizesNV; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBuildPartitionedAccelerationStructuresNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBuildPartitionedAccelerationStructuresNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetGeneratedCommandsMemoryRequirementsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetGeneratedCommandsMemoryRequirementsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdPreprocessGeneratedCommandsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdPreprocessGeneratedCommandsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdExecuteGeneratedCommandsEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdExecuteGeneratedCommandsEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateIndirectCommandsLayoutEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateIndirectCommandsLayoutEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyIndirectCommandsLayoutEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyIndirectCommandsLayoutEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateIndirectExecutionSetEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateIndirectExecutionSetEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyIndirectExecutionSetEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyIndirectExecutionSetEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkUpdateIndirectExecutionSetPipelineEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUpdateIndirectExecutionSetPipelineEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkUpdateIndirectExecutionSetShaderEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkUpdateIndirectExecutionSetShaderEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryMetalHandleEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryMetalHandleEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetMemoryMetalHandlePropertiesEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetMemoryMetalHandlePropertiesEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdEndRendering2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdEndRendering2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBeginCustomResolveEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBeginCustomResolveEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetComputeOccupancyPriorityNV> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetComputeOccupancyPriorityNV; };
template <> struct CallId<schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeMatrixProperties2EXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeMatrixProperties2EXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetPrimitiveRestartIndexEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetPrimitiveRestartIndexEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateAccelerationStructureKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateAccelerationStructureKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkDestroyAccelerationStructureKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkDestroyAccelerationStructureKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBuildAccelerationStructuresKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBuildAccelerationStructuresKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdBuildAccelerationStructuresIndirectKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdBuildAccelerationStructuresIndirectKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyAccelerationStructureToMemoryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyAccelerationStructureToMemoryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCopyMemoryToAccelerationStructureKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCopyMemoryToAccelerationStructureKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkWriteAccelerationStructuresPropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkWriteAccelerationStructuresPropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyAccelerationStructureKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyAccelerationStructureKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyAccelerationStructureToMemoryKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyAccelerationStructureToMemoryKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdCopyMemoryToAccelerationStructureKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdCopyMemoryToAccelerationStructureKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetAccelerationStructureDeviceAddressKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetAccelerationStructureDeviceAddressKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdWriteAccelerationStructuresPropertiesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdWriteAccelerationStructuresPropertiesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetDeviceAccelerationStructureCompatibilityKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetDeviceAccelerationStructureCompatibilityKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetAccelerationStructureBuildSizesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetAccelerationStructureBuildSizesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdTraceRaysKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdTraceRaysKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCreateRayTracingPipelinesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCreateRayTracingPipelinesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRayTracingCaptureReplayShaderGroupHandlesKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRayTracingCaptureReplayShaderGroupHandlesKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdTraceRaysIndirectKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdTraceRaysIndirectKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkGetRayTracingShaderGroupStackSizeKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkGetRayTracingShaderGroupStackSizeKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdSetRayTracingPipelineStackSizeKHR> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdSetRayTracingPipelineStackSizeKHR; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMeshTasksEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMeshTasksEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectEXT; };
template <> struct CallId<schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectCountEXT> { static constexpr format::ApiCallId value = format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectCountEXT; };

GFXRECON_BEGIN_NAMESPACE(vulkan)

// Visits the command API element whose call id is call_id: on_find(Command{}, call_id, args...) when a case lists
// the id, on_miss(call_id, args...) when none does. on_find takes the API element as a tag. The two return the
// same type. on_find is instantiated for every case, so its constraint must hold for every command API element.
// The cases are the commands with a command API element: every command but those
// framework/generated/khronos_generators/vulkan_generators/blacklists.json "functions-all" lists, plus those its
// "functions-all-except-schema" and "functions-all-except-api-element" list.
template <typename OnFind, typename OnMiss, typename... Args>
decltype(auto) VisitCommand(format::ApiCallId call_id, OnFind&& on_find, OnMiss&& on_miss, Args&&... args)
{
    switch (call_id)
    {
        case format::ApiCallId::ApiCall_vkCreateInstance:
            return on_find(schema::vulkan::api_elements::vkCreateInstance{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyInstance:
            return on_find(schema::vulkan::api_elements::vkDestroyInstance{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkEnumeratePhysicalDevices:
            return on_find(schema::vulkan::api_elements::vkEnumeratePhysicalDevices{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceFeatures:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceFeatures{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceFormatProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceFormatProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceImageFormatProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceImageFormatProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceMemoryProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceMemoryProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDevice:
            return on_find(schema::vulkan::api_elements::vkCreateDevice{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDevice:
            return on_find(schema::vulkan::api_elements::vkDestroyDevice{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceQueue:
            return on_find(schema::vulkan::api_elements::vkGetDeviceQueue{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueSubmit:
            return on_find(schema::vulkan::api_elements::vkQueueSubmit{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueWaitIdle:
            return on_find(schema::vulkan::api_elements::vkQueueWaitIdle{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDeviceWaitIdle:
            return on_find(schema::vulkan::api_elements::vkDeviceWaitIdle{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAllocateMemory:
            return on_find(schema::vulkan::api_elements::vkAllocateMemory{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkFreeMemory:
            return on_find(schema::vulkan::api_elements::vkFreeMemory{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkMapMemory:
            return on_find(schema::vulkan::api_elements::vkMapMemory{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUnmapMemory:
            return on_find(schema::vulkan::api_elements::vkUnmapMemory{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkFlushMappedMemoryRanges:
            return on_find(schema::vulkan::api_elements::vkFlushMappedMemoryRanges{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkInvalidateMappedMemoryRanges:
            return on_find(schema::vulkan::api_elements::vkInvalidateMappedMemoryRanges{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceMemoryCommitment:
            return on_find(schema::vulkan::api_elements::vkGetDeviceMemoryCommitment{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindBufferMemory:
            return on_find(schema::vulkan::api_elements::vkBindBufferMemory{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindImageMemory:
            return on_find(schema::vulkan::api_elements::vkBindImageMemory{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetBufferMemoryRequirements:
            return on_find(schema::vulkan::api_elements::vkGetBufferMemoryRequirements{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageMemoryRequirements:
            return on_find(schema::vulkan::api_elements::vkGetImageMemoryRequirements{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageSparseMemoryRequirements:
            return on_find(schema::vulkan::api_elements::vkGetImageSparseMemoryRequirements{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSparseImageFormatProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSparseImageFormatProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueBindSparse:
            return on_find(schema::vulkan::api_elements::vkQueueBindSparse{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateFence:
            return on_find(schema::vulkan::api_elements::vkCreateFence{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyFence:
            return on_find(schema::vulkan::api_elements::vkDestroyFence{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkResetFences:
            return on_find(schema::vulkan::api_elements::vkResetFences{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetFenceStatus:
            return on_find(schema::vulkan::api_elements::vkGetFenceStatus{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWaitForFences:
            return on_find(schema::vulkan::api_elements::vkWaitForFences{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateSemaphore:
            return on_find(schema::vulkan::api_elements::vkCreateSemaphore{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroySemaphore:
            return on_find(schema::vulkan::api_elements::vkDestroySemaphore{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateQueryPool:
            return on_find(schema::vulkan::api_elements::vkCreateQueryPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyQueryPool:
            return on_find(schema::vulkan::api_elements::vkDestroyQueryPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetQueryPoolResults:
            return on_find(schema::vulkan::api_elements::vkGetQueryPoolResults{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateBuffer:
            return on_find(schema::vulkan::api_elements::vkCreateBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyBuffer:
            return on_find(schema::vulkan::api_elements::vkDestroyBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateImage:
            return on_find(schema::vulkan::api_elements::vkCreateImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyImage:
            return on_find(schema::vulkan::api_elements::vkDestroyImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageSubresourceLayout:
            return on_find(schema::vulkan::api_elements::vkGetImageSubresourceLayout{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateImageView:
            return on_find(schema::vulkan::api_elements::vkCreateImageView{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyImageView:
            return on_find(schema::vulkan::api_elements::vkDestroyImageView{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateCommandPool:
            return on_find(schema::vulkan::api_elements::vkCreateCommandPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyCommandPool:
            return on_find(schema::vulkan::api_elements::vkDestroyCommandPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkResetCommandPool:
            return on_find(schema::vulkan::api_elements::vkResetCommandPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAllocateCommandBuffers:
            return on_find(schema::vulkan::api_elements::vkAllocateCommandBuffers{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkFreeCommandBuffers:
            return on_find(schema::vulkan::api_elements::vkFreeCommandBuffers{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBeginCommandBuffer:
            return on_find(schema::vulkan::api_elements::vkBeginCommandBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkEndCommandBuffer:
            return on_find(schema::vulkan::api_elements::vkEndCommandBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkResetCommandBuffer:
            return on_find(schema::vulkan::api_elements::vkResetCommandBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyBuffer:
            return on_find(schema::vulkan::api_elements::vkCmdCopyBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyImage:
            return on_find(schema::vulkan::api_elements::vkCmdCopyImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyBufferToImage:
            return on_find(schema::vulkan::api_elements::vkCmdCopyBufferToImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyImageToBuffer:
            return on_find(schema::vulkan::api_elements::vkCmdCopyImageToBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdUpdateBuffer:
            return on_find(schema::vulkan::api_elements::vkCmdUpdateBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdFillBuffer:
            return on_find(schema::vulkan::api_elements::vkCmdFillBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPipelineBarrier:
            return on_find(schema::vulkan::api_elements::vkCmdPipelineBarrier{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginQuery:
            return on_find(schema::vulkan::api_elements::vkCmdBeginQuery{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndQuery:
            return on_find(schema::vulkan::api_elements::vkCmdEndQuery{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdResetQueryPool:
            return on_find(schema::vulkan::api_elements::vkCmdResetQueryPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteTimestamp:
            return on_find(schema::vulkan::api_elements::vkCmdWriteTimestamp{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyQueryPoolResults:
            return on_find(schema::vulkan::api_elements::vkCmdCopyQueryPoolResults{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdExecuteCommands:
            return on_find(schema::vulkan::api_elements::vkCmdExecuteCommands{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateEvent:
            return on_find(schema::vulkan::api_elements::vkCreateEvent{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyEvent:
            return on_find(schema::vulkan::api_elements::vkDestroyEvent{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetEventStatus:
            return on_find(schema::vulkan::api_elements::vkGetEventStatus{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetEvent:
            return on_find(schema::vulkan::api_elements::vkSetEvent{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkResetEvent:
            return on_find(schema::vulkan::api_elements::vkResetEvent{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateBufferView:
            return on_find(schema::vulkan::api_elements::vkCreateBufferView{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyBufferView:
            return on_find(schema::vulkan::api_elements::vkDestroyBufferView{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateShaderModule:
            return on_find(schema::vulkan::api_elements::vkCreateShaderModule{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyShaderModule:
            return on_find(schema::vulkan::api_elements::vkDestroyShaderModule{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreatePipelineCache:
            return on_find(schema::vulkan::api_elements::vkCreatePipelineCache{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyPipelineCache:
            return on_find(schema::vulkan::api_elements::vkDestroyPipelineCache{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPipelineCacheData:
            return on_find(schema::vulkan::api_elements::vkGetPipelineCacheData{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkMergePipelineCaches:
            return on_find(schema::vulkan::api_elements::vkMergePipelineCaches{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateComputePipelines:
            return on_find(schema::vulkan::api_elements::vkCreateComputePipelines{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyPipeline:
            return on_find(schema::vulkan::api_elements::vkDestroyPipeline{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreatePipelineLayout:
            return on_find(schema::vulkan::api_elements::vkCreatePipelineLayout{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyPipelineLayout:
            return on_find(schema::vulkan::api_elements::vkDestroyPipelineLayout{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateSampler:
            return on_find(schema::vulkan::api_elements::vkCreateSampler{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroySampler:
            return on_find(schema::vulkan::api_elements::vkDestroySampler{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDescriptorSetLayout:
            return on_find(schema::vulkan::api_elements::vkCreateDescriptorSetLayout{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDescriptorSetLayout:
            return on_find(schema::vulkan::api_elements::vkDestroyDescriptorSetLayout{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDescriptorPool:
            return on_find(schema::vulkan::api_elements::vkCreateDescriptorPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDescriptorPool:
            return on_find(schema::vulkan::api_elements::vkDestroyDescriptorPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkResetDescriptorPool:
            return on_find(schema::vulkan::api_elements::vkResetDescriptorPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAllocateDescriptorSets:
            return on_find(schema::vulkan::api_elements::vkAllocateDescriptorSets{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkFreeDescriptorSets:
            return on_find(schema::vulkan::api_elements::vkFreeDescriptorSets{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUpdateDescriptorSets:
            return on_find(schema::vulkan::api_elements::vkUpdateDescriptorSets{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindPipeline:
            return on_find(schema::vulkan::api_elements::vkCmdBindPipeline{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindDescriptorSets:
            return on_find(schema::vulkan::api_elements::vkCmdBindDescriptorSets{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdClearColorImage:
            return on_find(schema::vulkan::api_elements::vkCmdClearColorImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDispatch:
            return on_find(schema::vulkan::api_elements::vkCmdDispatch{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDispatchIndirect:
            return on_find(schema::vulkan::api_elements::vkCmdDispatchIndirect{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetEvent:
            return on_find(schema::vulkan::api_elements::vkCmdSetEvent{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdResetEvent:
            return on_find(schema::vulkan::api_elements::vkCmdResetEvent{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWaitEvents:
            return on_find(schema::vulkan::api_elements::vkCmdWaitEvents{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushConstants:
            return on_find(schema::vulkan::api_elements::vkCmdPushConstants{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateGraphicsPipelines:
            return on_find(schema::vulkan::api_elements::vkCreateGraphicsPipelines{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateFramebuffer:
            return on_find(schema::vulkan::api_elements::vkCreateFramebuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyFramebuffer:
            return on_find(schema::vulkan::api_elements::vkDestroyFramebuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateRenderPass:
            return on_find(schema::vulkan::api_elements::vkCreateRenderPass{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyRenderPass:
            return on_find(schema::vulkan::api_elements::vkDestroyRenderPass{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRenderAreaGranularity:
            return on_find(schema::vulkan::api_elements::vkGetRenderAreaGranularity{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetViewport:
            return on_find(schema::vulkan::api_elements::vkCmdSetViewport{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetScissor:
            return on_find(schema::vulkan::api_elements::vkCmdSetScissor{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetLineWidth:
            return on_find(schema::vulkan::api_elements::vkCmdSetLineWidth{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthBias:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthBias{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetBlendConstants:
            return on_find(schema::vulkan::api_elements::vkCmdSetBlendConstants{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthBounds:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthBounds{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetStencilCompareMask:
            return on_find(schema::vulkan::api_elements::vkCmdSetStencilCompareMask{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetStencilWriteMask:
            return on_find(schema::vulkan::api_elements::vkCmdSetStencilWriteMask{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetStencilReference:
            return on_find(schema::vulkan::api_elements::vkCmdSetStencilReference{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindIndexBuffer:
            return on_find(schema::vulkan::api_elements::vkCmdBindIndexBuffer{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindVertexBuffers:
            return on_find(schema::vulkan::api_elements::vkCmdBindVertexBuffers{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDraw:
            return on_find(schema::vulkan::api_elements::vkCmdDraw{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndexed:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndexed{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndirect:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndirect{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirect:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndexedIndirect{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBlitImage:
            return on_find(schema::vulkan::api_elements::vkCmdBlitImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdClearDepthStencilImage:
            return on_find(schema::vulkan::api_elements::vkCmdClearDepthStencilImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdClearAttachments:
            return on_find(schema::vulkan::api_elements::vkCmdClearAttachments{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdResolveImage:
            return on_find(schema::vulkan::api_elements::vkCmdResolveImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginRenderPass:
            return on_find(schema::vulkan::api_elements::vkCmdBeginRenderPass{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdNextSubpass:
            return on_find(schema::vulkan::api_elements::vkCmdNextSubpass{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndRenderPass:
            return on_find(schema::vulkan::api_elements::vkCmdEndRenderPass{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindBufferMemory2:
            return on_find(schema::vulkan::api_elements::vkBindBufferMemory2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindImageMemory2:
            return on_find(schema::vulkan::api_elements::vkBindImageMemory2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceGroupPeerMemoryFeatures:
            return on_find(schema::vulkan::api_elements::vkGetDeviceGroupPeerMemoryFeatures{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDeviceMask:
            return on_find(schema::vulkan::api_elements::vkCmdSetDeviceMask{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkEnumeratePhysicalDeviceGroups:
            return on_find(schema::vulkan::api_elements::vkEnumeratePhysicalDeviceGroups{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageMemoryRequirements2:
            return on_find(schema::vulkan::api_elements::vkGetImageMemoryRequirements2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetBufferMemoryRequirements2:
            return on_find(schema::vulkan::api_elements::vkGetBufferMemoryRequirements2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageSparseMemoryRequirements2:
            return on_find(schema::vulkan::api_elements::vkGetImageSparseMemoryRequirements2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceFeatures2:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceFeatures2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceProperties2:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceProperties2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceFormatProperties2:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceFormatProperties2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceImageFormatProperties2:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceImageFormatProperties2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyProperties2:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyProperties2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceMemoryProperties2:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceMemoryProperties2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSparseImageFormatProperties2:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSparseImageFormatProperties2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkTrimCommandPool:
            return on_find(schema::vulkan::api_elements::vkTrimCommandPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceQueue2:
            return on_find(schema::vulkan::api_elements::vkGetDeviceQueue2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalBufferProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceExternalBufferProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalFenceProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceExternalFenceProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalSemaphoreProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceExternalSemaphoreProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDispatchBase:
            return on_find(schema::vulkan::api_elements::vkCmdDispatchBase{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDescriptorUpdateTemplate:
            return on_find(schema::vulkan::api_elements::vkCreateDescriptorUpdateTemplate{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDescriptorUpdateTemplate:
            return on_find(schema::vulkan::api_elements::vkDestroyDescriptorUpdateTemplate{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUpdateDescriptorSetWithTemplate:
            return on_find(schema::vulkan::api_elements::vkUpdateDescriptorSetWithTemplate{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutSupport:
            return on_find(schema::vulkan::api_elements::vkGetDescriptorSetLayoutSupport{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateSamplerYcbcrConversion:
            return on_find(schema::vulkan::api_elements::vkCreateSamplerYcbcrConversion{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroySamplerYcbcrConversion:
            return on_find(schema::vulkan::api_elements::vkDestroySamplerYcbcrConversion{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkResetQueryPool:
            return on_find(schema::vulkan::api_elements::vkResetQueryPool{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSemaphoreCounterValue:
            return on_find(schema::vulkan::api_elements::vkGetSemaphoreCounterValue{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWaitSemaphores:
            return on_find(schema::vulkan::api_elements::vkWaitSemaphores{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSignalSemaphore:
            return on_find(schema::vulkan::api_elements::vkSignalSemaphore{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetBufferDeviceAddress:
            return on_find(schema::vulkan::api_elements::vkGetBufferDeviceAddress{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetBufferOpaqueCaptureAddress:
            return on_find(schema::vulkan::api_elements::vkGetBufferOpaqueCaptureAddress{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceMemoryOpaqueCaptureAddress:
            return on_find(schema::vulkan::api_elements::vkGetDeviceMemoryOpaqueCaptureAddress{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndirectCount:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndirectCount{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirectCount:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndexedIndirectCount{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateRenderPass2:
            return on_find(schema::vulkan::api_elements::vkCreateRenderPass2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginRenderPass2:
            return on_find(schema::vulkan::api_elements::vkCmdBeginRenderPass2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdNextSubpass2:
            return on_find(schema::vulkan::api_elements::vkCmdNextSubpass2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndRenderPass2:
            return on_find(schema::vulkan::api_elements::vkCmdEndRenderPass2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceToolProperties:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceToolProperties{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreatePrivateDataSlot:
            return on_find(schema::vulkan::api_elements::vkCreatePrivateDataSlot{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyPrivateDataSlot:
            return on_find(schema::vulkan::api_elements::vkDestroyPrivateDataSlot{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetPrivateData:
            return on_find(schema::vulkan::api_elements::vkSetPrivateData{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPrivateData:
            return on_find(schema::vulkan::api_elements::vkGetPrivateData{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPipelineBarrier2:
            return on_find(schema::vulkan::api_elements::vkCmdPipelineBarrier2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteTimestamp2:
            return on_find(schema::vulkan::api_elements::vkCmdWriteTimestamp2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueSubmit2:
            return on_find(schema::vulkan::api_elements::vkQueueSubmit2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyBuffer2:
            return on_find(schema::vulkan::api_elements::vkCmdCopyBuffer2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyImage2:
            return on_find(schema::vulkan::api_elements::vkCmdCopyImage2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyBufferToImage2:
            return on_find(schema::vulkan::api_elements::vkCmdCopyBufferToImage2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyImageToBuffer2:
            return on_find(schema::vulkan::api_elements::vkCmdCopyImageToBuffer2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceBufferMemoryRequirements:
            return on_find(schema::vulkan::api_elements::vkGetDeviceBufferMemoryRequirements{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceImageMemoryRequirements:
            return on_find(schema::vulkan::api_elements::vkGetDeviceImageMemoryRequirements{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceImageSparseMemoryRequirements:
            return on_find(schema::vulkan::api_elements::vkGetDeviceImageSparseMemoryRequirements{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetEvent2:
            return on_find(schema::vulkan::api_elements::vkCmdSetEvent2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdResetEvent2:
            return on_find(schema::vulkan::api_elements::vkCmdResetEvent2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWaitEvents2:
            return on_find(schema::vulkan::api_elements::vkCmdWaitEvents2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBlitImage2:
            return on_find(schema::vulkan::api_elements::vkCmdBlitImage2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdResolveImage2:
            return on_find(schema::vulkan::api_elements::vkCmdResolveImage2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginRendering:
            return on_find(schema::vulkan::api_elements::vkCmdBeginRendering{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndRendering:
            return on_find(schema::vulkan::api_elements::vkCmdEndRendering{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCullMode:
            return on_find(schema::vulkan::api_elements::vkCmdSetCullMode{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetFrontFace:
            return on_find(schema::vulkan::api_elements::vkCmdSetFrontFace{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPrimitiveTopology:
            return on_find(schema::vulkan::api_elements::vkCmdSetPrimitiveTopology{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetViewportWithCount:
            return on_find(schema::vulkan::api_elements::vkCmdSetViewportWithCount{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetScissorWithCount:
            return on_find(schema::vulkan::api_elements::vkCmdSetScissorWithCount{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindVertexBuffers2:
            return on_find(schema::vulkan::api_elements::vkCmdBindVertexBuffers2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthTestEnable:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthTestEnable{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthWriteEnable:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthWriteEnable{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthCompareOp:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthCompareOp{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthBoundsTestEnable:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthBoundsTestEnable{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetStencilTestEnable:
            return on_find(schema::vulkan::api_elements::vkCmdSetStencilTestEnable{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetStencilOp:
            return on_find(schema::vulkan::api_elements::vkCmdSetStencilOp{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRasterizerDiscardEnable:
            return on_find(schema::vulkan::api_elements::vkCmdSetRasterizerDiscardEnable{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthBiasEnable:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthBiasEnable{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPrimitiveRestartEnable:
            return on_find(schema::vulkan::api_elements::vkCmdSetPrimitiveRestartEnable{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkMapMemory2:
            return on_find(schema::vulkan::api_elements::vkMapMemory2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUnmapMemory2:
            return on_find(schema::vulkan::api_elements::vkUnmapMemory2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceImageSubresourceLayout:
            return on_find(schema::vulkan::api_elements::vkGetDeviceImageSubresourceLayout{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageSubresourceLayout2:
            return on_find(schema::vulkan::api_elements::vkGetImageSubresourceLayout2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyMemoryToImage:
            return on_find(schema::vulkan::api_elements::vkCopyMemoryToImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyImageToMemory:
            return on_find(schema::vulkan::api_elements::vkCopyImageToMemory{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyImageToImage:
            return on_find(schema::vulkan::api_elements::vkCopyImageToImage{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkTransitionImageLayout:
            return on_find(schema::vulkan::api_elements::vkTransitionImageLayout{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDescriptorSet:
            return on_find(schema::vulkan::api_elements::vkCmdPushDescriptorSet{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDescriptorSetWithTemplate:
            return on_find(schema::vulkan::api_elements::vkCmdPushDescriptorSetWithTemplate{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindDescriptorSets2:
            return on_find(schema::vulkan::api_elements::vkCmdBindDescriptorSets2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushConstants2:
            return on_find(schema::vulkan::api_elements::vkCmdPushConstants2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDescriptorSet2:
            return on_find(schema::vulkan::api_elements::vkCmdPushDescriptorSet2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDescriptorSetWithTemplate2:
            return on_find(schema::vulkan::api_elements::vkCmdPushDescriptorSetWithTemplate2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetLineStipple:
            return on_find(schema::vulkan::api_elements::vkCmdSetLineStipple{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindIndexBuffer2:
            return on_find(schema::vulkan::api_elements::vkCmdBindIndexBuffer2{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRenderingAreaGranularity:
            return on_find(schema::vulkan::api_elements::vkGetRenderingAreaGranularity{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRenderingAttachmentLocations:
            return on_find(schema::vulkan::api_elements::vkCmdSetRenderingAttachmentLocations{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRenderingInputAttachmentIndices:
            return on_find(schema::vulkan::api_elements::vkCmdSetRenderingInputAttachmentIndices{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroySurfaceKHR:
            return on_find(schema::vulkan::api_elements::vkDestroySurfaceKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceSupportKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceSupportKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceCapabilitiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceCapabilitiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceFormatsKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceFormatsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfacePresentModesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSurfacePresentModesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateSwapchainKHR:
            return on_find(schema::vulkan::api_elements::vkCreateSwapchainKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroySwapchainKHR:
            return on_find(schema::vulkan::api_elements::vkDestroySwapchainKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSwapchainImagesKHR:
            return on_find(schema::vulkan::api_elements::vkGetSwapchainImagesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAcquireNextImageKHR:
            return on_find(schema::vulkan::api_elements::vkAcquireNextImageKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueuePresentKHR:
            return on_find(schema::vulkan::api_elements::vkQueuePresentKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceGroupPresentCapabilitiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceGroupPresentCapabilitiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceGroupSurfacePresentModesKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceGroupSurfacePresentModesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDevicePresentRectanglesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDevicePresentRectanglesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAcquireNextImage2KHR:
            return on_find(schema::vulkan::api_elements::vkAcquireNextImage2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceDisplayPropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceDisplayPropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceDisplayPlanePropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceDisplayPlanePropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDisplayPlaneSupportedDisplaysKHR:
            return on_find(schema::vulkan::api_elements::vkGetDisplayPlaneSupportedDisplaysKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDisplayModePropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetDisplayModePropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDisplayModeKHR:
            return on_find(schema::vulkan::api_elements::vkCreateDisplayModeKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDisplayPlaneCapabilitiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetDisplayPlaneCapabilitiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDisplayPlaneSurfaceKHR:
            return on_find(schema::vulkan::api_elements::vkCreateDisplayPlaneSurfaceKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateSharedSwapchainsKHR:
            return on_find(schema::vulkan::api_elements::vkCreateSharedSwapchainsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateXlibSurfaceKHR:
            return on_find(schema::vulkan::api_elements::vkCreateXlibSurfaceKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceXlibPresentationSupportKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceXlibPresentationSupportKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateXcbSurfaceKHR:
            return on_find(schema::vulkan::api_elements::vkCreateXcbSurfaceKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceXcbPresentationSupportKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceXcbPresentationSupportKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateWaylandSurfaceKHR:
            return on_find(schema::vulkan::api_elements::vkCreateWaylandSurfaceKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceWaylandPresentationSupportKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceWaylandPresentationSupportKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateAndroidSurfaceKHR:
            return on_find(schema::vulkan::api_elements::vkCreateAndroidSurfaceKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateWin32SurfaceKHR:
            return on_find(schema::vulkan::api_elements::vkCreateWin32SurfaceKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceWin32PresentationSupportKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceWin32PresentationSupportKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceVideoCapabilitiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceVideoCapabilitiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceVideoFormatPropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceVideoFormatPropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateVideoSessionKHR:
            return on_find(schema::vulkan::api_elements::vkCreateVideoSessionKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyVideoSessionKHR:
            return on_find(schema::vulkan::api_elements::vkDestroyVideoSessionKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetVideoSessionMemoryRequirementsKHR:
            return on_find(schema::vulkan::api_elements::vkGetVideoSessionMemoryRequirementsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindVideoSessionMemoryKHR:
            return on_find(schema::vulkan::api_elements::vkBindVideoSessionMemoryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateVideoSessionParametersKHR:
            return on_find(schema::vulkan::api_elements::vkCreateVideoSessionParametersKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUpdateVideoSessionParametersKHR:
            return on_find(schema::vulkan::api_elements::vkUpdateVideoSessionParametersKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyVideoSessionParametersKHR:
            return on_find(schema::vulkan::api_elements::vkDestroyVideoSessionParametersKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginVideoCodingKHR:
            return on_find(schema::vulkan::api_elements::vkCmdBeginVideoCodingKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndVideoCodingKHR:
            return on_find(schema::vulkan::api_elements::vkCmdEndVideoCodingKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdControlVideoCodingKHR:
            return on_find(schema::vulkan::api_elements::vkCmdControlVideoCodingKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDecodeVideoKHR:
            return on_find(schema::vulkan::api_elements::vkCmdDecodeVideoKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginRenderingKHR:
            return on_find(schema::vulkan::api_elements::vkCmdBeginRenderingKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndRenderingKHR:
            return on_find(schema::vulkan::api_elements::vkCmdEndRenderingKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceFeatures2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceFeatures2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceFormatProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceFormatProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceImageFormatProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceImageFormatProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceMemoryProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceMemoryProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSparseImageFormatProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSparseImageFormatProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceGroupPeerMemoryFeaturesKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceGroupPeerMemoryFeaturesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDeviceMaskKHR:
            return on_find(schema::vulkan::api_elements::vkCmdSetDeviceMaskKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDispatchBaseKHR:
            return on_find(schema::vulkan::api_elements::vkCmdDispatchBaseKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkTrimCommandPoolKHR:
            return on_find(schema::vulkan::api_elements::vkTrimCommandPoolKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkEnumeratePhysicalDeviceGroupsKHR:
            return on_find(schema::vulkan::api_elements::vkEnumeratePhysicalDeviceGroupsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalBufferPropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceExternalBufferPropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryWin32HandleKHR:
            return on_find(schema::vulkan::api_elements::vkGetMemoryWin32HandleKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryWin32HandlePropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetMemoryWin32HandlePropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryFdKHR:
            return on_find(schema::vulkan::api_elements::vkGetMemoryFdKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryFdPropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetMemoryFdPropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalSemaphorePropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceExternalSemaphorePropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkImportSemaphoreWin32HandleKHR:
            return on_find(schema::vulkan::api_elements::vkImportSemaphoreWin32HandleKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSemaphoreWin32HandleKHR:
            return on_find(schema::vulkan::api_elements::vkGetSemaphoreWin32HandleKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkImportSemaphoreFdKHR:
            return on_find(schema::vulkan::api_elements::vkImportSemaphoreFdKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSemaphoreFdKHR:
            return on_find(schema::vulkan::api_elements::vkGetSemaphoreFdKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDescriptorSetKHR:
            return on_find(schema::vulkan::api_elements::vkCmdPushDescriptorSetKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDescriptorSetWithTemplateKHR:
            return on_find(schema::vulkan::api_elements::vkCmdPushDescriptorSetWithTemplateKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDescriptorUpdateTemplateKHR:
            return on_find(schema::vulkan::api_elements::vkCreateDescriptorUpdateTemplateKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDescriptorUpdateTemplateKHR:
            return on_find(schema::vulkan::api_elements::vkDestroyDescriptorUpdateTemplateKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUpdateDescriptorSetWithTemplateKHR:
            return on_find(schema::vulkan::api_elements::vkUpdateDescriptorSetWithTemplateKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateRenderPass2KHR:
            return on_find(schema::vulkan::api_elements::vkCreateRenderPass2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginRenderPass2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdBeginRenderPass2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdNextSubpass2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdNextSubpass2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndRenderPass2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdEndRenderPass2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSwapchainStatusKHR:
            return on_find(schema::vulkan::api_elements::vkGetSwapchainStatusKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalFencePropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceExternalFencePropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkImportFenceWin32HandleKHR:
            return on_find(schema::vulkan::api_elements::vkImportFenceWin32HandleKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetFenceWin32HandleKHR:
            return on_find(schema::vulkan::api_elements::vkGetFenceWin32HandleKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkImportFenceFdKHR:
            return on_find(schema::vulkan::api_elements::vkImportFenceFdKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetFenceFdKHR:
            return on_find(schema::vulkan::api_elements::vkGetFenceFdKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR:
            return on_find(schema::vulkan::api_elements::vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAcquireProfilingLockKHR:
            return on_find(schema::vulkan::api_elements::vkAcquireProfilingLockKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkReleaseProfilingLockKHR:
            return on_find(schema::vulkan::api_elements::vkReleaseProfilingLockKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceCapabilities2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceCapabilities2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceFormats2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceFormats2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceDisplayProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceDisplayProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceDisplayPlaneProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceDisplayPlaneProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDisplayModeProperties2KHR:
            return on_find(schema::vulkan::api_elements::vkGetDisplayModeProperties2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDisplayPlaneCapabilities2KHR:
            return on_find(schema::vulkan::api_elements::vkGetDisplayPlaneCapabilities2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageMemoryRequirements2KHR:
            return on_find(schema::vulkan::api_elements::vkGetImageMemoryRequirements2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetBufferMemoryRequirements2KHR:
            return on_find(schema::vulkan::api_elements::vkGetBufferMemoryRequirements2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageSparseMemoryRequirements2KHR:
            return on_find(schema::vulkan::api_elements::vkGetImageSparseMemoryRequirements2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateSamplerYcbcrConversionKHR:
            return on_find(schema::vulkan::api_elements::vkCreateSamplerYcbcrConversionKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroySamplerYcbcrConversionKHR:
            return on_find(schema::vulkan::api_elements::vkDestroySamplerYcbcrConversionKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindBufferMemory2KHR:
            return on_find(schema::vulkan::api_elements::vkBindBufferMemory2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindImageMemory2KHR:
            return on_find(schema::vulkan::api_elements::vkBindImageMemory2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutSupportKHR:
            return on_find(schema::vulkan::api_elements::vkGetDescriptorSetLayoutSupportKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndirectCountKHR:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndirectCountKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirectCountKHR:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndexedIndirectCountKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSemaphoreCounterValueKHR:
            return on_find(schema::vulkan::api_elements::vkGetSemaphoreCounterValueKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWaitSemaphoresKHR:
            return on_find(schema::vulkan::api_elements::vkWaitSemaphoresKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSignalSemaphoreKHR:
            return on_find(schema::vulkan::api_elements::vkSignalSemaphoreKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceFragmentShadingRatesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceFragmentShadingRatesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetFragmentShadingRateKHR:
            return on_find(schema::vulkan::api_elements::vkCmdSetFragmentShadingRateKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRenderingAttachmentLocationsKHR:
            return on_find(schema::vulkan::api_elements::vkCmdSetRenderingAttachmentLocationsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRenderingInputAttachmentIndicesKHR:
            return on_find(schema::vulkan::api_elements::vkCmdSetRenderingInputAttachmentIndicesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWaitForPresentKHR:
            return on_find(schema::vulkan::api_elements::vkWaitForPresentKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetBufferDeviceAddressKHR:
            return on_find(schema::vulkan::api_elements::vkGetBufferDeviceAddressKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetBufferOpaqueCaptureAddressKHR:
            return on_find(schema::vulkan::api_elements::vkGetBufferOpaqueCaptureAddressKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceMemoryOpaqueCaptureAddressKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceMemoryOpaqueCaptureAddressKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDeferredOperationKHR:
            return on_find(schema::vulkan::api_elements::vkCreateDeferredOperationKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDeferredOperationKHR:
            return on_find(schema::vulkan::api_elements::vkDestroyDeferredOperationKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeferredOperationMaxConcurrencyKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeferredOperationMaxConcurrencyKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeferredOperationResultKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeferredOperationResultKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDeferredOperationJoinKHR:
            return on_find(schema::vulkan::api_elements::vkDeferredOperationJoinKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPipelineExecutablePropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPipelineExecutablePropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPipelineExecutableStatisticsKHR:
            return on_find(schema::vulkan::api_elements::vkGetPipelineExecutableStatisticsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPipelineExecutableInternalRepresentationsKHR:
            return on_find(schema::vulkan::api_elements::vkGetPipelineExecutableInternalRepresentationsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkMapMemory2KHR:
            return on_find(schema::vulkan::api_elements::vkMapMemory2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUnmapMemory2KHR:
            return on_find(schema::vulkan::api_elements::vkUnmapMemory2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetEncodedVideoSessionParametersKHR:
            return on_find(schema::vulkan::api_elements::vkGetEncodedVideoSessionParametersKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEncodeVideoKHR:
            return on_find(schema::vulkan::api_elements::vkCmdEncodeVideoKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetEvent2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdSetEvent2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdResetEvent2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdResetEvent2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWaitEvents2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdWaitEvents2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPipelineBarrier2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdPipelineBarrier2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteTimestamp2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdWriteTimestamp2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueSubmit2KHR:
            return on_find(schema::vulkan::api_elements::vkQueueSubmit2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindIndexBuffer3KHR:
            return on_find(schema::vulkan::api_elements::vkCmdBindIndexBuffer3KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindVertexBuffers3KHR:
            return on_find(schema::vulkan::api_elements::vkCmdBindVertexBuffers3KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndirect2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndirect2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirect2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndexedIndirect2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDispatchIndirect2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdDispatchIndirect2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyMemoryKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyMemoryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyMemoryToImageKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyMemoryToImageKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyImageToMemoryKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyImageToMemoryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdUpdateMemoryKHR:
            return on_find(schema::vulkan::api_elements::vkCmdUpdateMemoryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdFillMemoryKHR:
            return on_find(schema::vulkan::api_elements::vkCmdFillMemoryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyQueryPoolResultsToMemoryKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyQueryPoolResultsToMemoryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndirectCount2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndirectCount2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirectCount2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndexedIndirectCount2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginConditionalRendering2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdBeginConditionalRendering2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindTransformFeedbackBuffers2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindTransformFeedbackBuffers2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginTransformFeedback2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdBeginTransformFeedback2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndTransformFeedback2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdEndTransformFeedback2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndirectByteCount2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndirectByteCount2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirect2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirect2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectCount2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectCount2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteMarkerToMemoryAMD:
            return on_find(schema::vulkan::api_elements::vkCmdWriteMarkerToMemoryAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateAccelerationStructure2KHR:
            return on_find(schema::vulkan::api_elements::vkCreateAccelerationStructure2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyBuffer2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyBuffer2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyImage2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyImage2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyBufferToImage2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyBufferToImage2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyImageToBuffer2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyImageToBuffer2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBlitImage2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdBlitImage2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdResolveImage2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdResolveImage2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdTraceRaysIndirect2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdTraceRaysIndirect2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceBufferMemoryRequirementsKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceBufferMemoryRequirementsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceImageMemoryRequirementsKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceImageMemoryRequirementsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceImageSparseMemoryRequirementsKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceImageSparseMemoryRequirementsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindIndexBuffer2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdBindIndexBuffer2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRenderingAreaGranularityKHR:
            return on_find(schema::vulkan::api_elements::vkGetRenderingAreaGranularityKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceImageSubresourceLayoutKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceImageSubresourceLayoutKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageSubresourceLayout2KHR:
            return on_find(schema::vulkan::api_elements::vkGetImageSubresourceLayout2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWaitForPresent2KHR:
            return on_find(schema::vulkan::api_elements::vkWaitForPresent2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreatePipelineBinariesKHR:
            return on_find(schema::vulkan::api_elements::vkCreatePipelineBinariesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyPipelineBinaryKHR:
            return on_find(schema::vulkan::api_elements::vkDestroyPipelineBinaryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPipelineKeyKHR:
            return on_find(schema::vulkan::api_elements::vkGetPipelineKeyKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPipelineBinaryDataKHR:
            return on_find(schema::vulkan::api_elements::vkGetPipelineBinaryDataKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkReleaseCapturedPipelineDataKHR:
            return on_find(schema::vulkan::api_elements::vkReleaseCapturedPipelineDataKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkReleaseSwapchainImagesKHR:
            return on_find(schema::vulkan::api_elements::vkReleaseSwapchainImagesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetLineStippleKHR:
            return on_find(schema::vulkan::api_elements::vkCmdSetLineStippleKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceCalibrateableTimeDomainsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetCalibratedTimestampsKHR:
            return on_find(schema::vulkan::api_elements::vkGetCalibratedTimestampsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindDescriptorSets2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdBindDescriptorSets2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushConstants2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdPushConstants2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDescriptorSet2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdPushDescriptorSet2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDescriptorSetWithTemplate2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdPushDescriptorSetWithTemplate2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDescriptorBufferOffsets2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDescriptorBufferOffsets2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindDescriptorBufferEmbeddedSamplers2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindDescriptorBufferEmbeddedSamplers2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyMemoryIndirectKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyMemoryIndirectKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyMemoryToImageIndirectKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyMemoryToImageIndirectKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceFaultReportsKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceFaultReportsKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceFaultDebugInfoKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceFaultDebugInfoKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndRendering2KHR:
            return on_find(schema::vulkan::api_elements::vkCmdEndRendering2KHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkFrameBoundaryANDROID:
            return on_find(schema::vulkan::api_elements::vkFrameBoundaryANDROID{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDebugReportCallbackEXT:
            return on_find(schema::vulkan::api_elements::vkCreateDebugReportCallbackEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDebugReportCallbackEXT:
            return on_find(schema::vulkan::api_elements::vkDestroyDebugReportCallbackEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDebugReportMessageEXT:
            return on_find(schema::vulkan::api_elements::vkDebugReportMessageEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDebugMarkerSetObjectTagEXT:
            return on_find(schema::vulkan::api_elements::vkDebugMarkerSetObjectTagEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDebugMarkerSetObjectNameEXT:
            return on_find(schema::vulkan::api_elements::vkDebugMarkerSetObjectNameEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDebugMarkerBeginEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDebugMarkerBeginEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDebugMarkerEndEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDebugMarkerEndEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDebugMarkerInsertEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDebugMarkerInsertEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindTransformFeedbackBuffersEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindTransformFeedbackBuffersEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginTransformFeedbackEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBeginTransformFeedbackEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndTransformFeedbackEXT:
            return on_find(schema::vulkan::api_elements::vkCmdEndTransformFeedbackEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginQueryIndexedEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBeginQueryIndexedEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndQueryIndexedEXT:
            return on_find(schema::vulkan::api_elements::vkCmdEndQueryIndexedEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndirectByteCountEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndirectByteCountEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageViewHandleNVX:
            return on_find(schema::vulkan::api_elements::vkGetImageViewHandleNVX{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageViewHandle64NVX:
            return on_find(schema::vulkan::api_elements::vkGetImageViewHandle64NVX{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageViewAddressNVX:
            return on_find(schema::vulkan::api_elements::vkGetImageViewAddressNVX{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceCombinedImageSamplerIndexNVX:
            return on_find(schema::vulkan::api_elements::vkGetDeviceCombinedImageSamplerIndexNVX{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndirectCountAMD:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndirectCountAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawIndexedIndirectCountAMD:
            return on_find(schema::vulkan::api_elements::vkCmdDrawIndexedIndirectCountAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetShaderInfoAMD:
            return on_find(schema::vulkan::api_elements::vkGetShaderInfoAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateStreamDescriptorSurfaceGGP:
            return on_find(schema::vulkan::api_elements::vkCreateStreamDescriptorSurfaceGGP{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalImageFormatPropertiesNV:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceExternalImageFormatPropertiesNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryWin32HandleNV:
            return on_find(schema::vulkan::api_elements::vkGetMemoryWin32HandleNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateViSurfaceNN:
            return on_find(schema::vulkan::api_elements::vkCreateViSurfaceNN{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginConditionalRenderingEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBeginConditionalRenderingEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndConditionalRenderingEXT:
            return on_find(schema::vulkan::api_elements::vkCmdEndConditionalRenderingEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetViewportWScalingNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetViewportWScalingNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkReleaseDisplayEXT:
            return on_find(schema::vulkan::api_elements::vkReleaseDisplayEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAcquireXlibDisplayEXT:
            return on_find(schema::vulkan::api_elements::vkAcquireXlibDisplayEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRandROutputDisplayEXT:
            return on_find(schema::vulkan::api_elements::vkGetRandROutputDisplayEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfaceCapabilities2EXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSurfaceCapabilities2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDisplayPowerControlEXT:
            return on_find(schema::vulkan::api_elements::vkDisplayPowerControlEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkRegisterDeviceEventEXT:
            return on_find(schema::vulkan::api_elements::vkRegisterDeviceEventEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkRegisterDisplayEventEXT:
            return on_find(schema::vulkan::api_elements::vkRegisterDisplayEventEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSwapchainCounterEXT:
            return on_find(schema::vulkan::api_elements::vkGetSwapchainCounterEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRefreshCycleDurationGOOGLE:
            return on_find(schema::vulkan::api_elements::vkGetRefreshCycleDurationGOOGLE{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPastPresentationTimingGOOGLE:
            return on_find(schema::vulkan::api_elements::vkGetPastPresentationTimingGOOGLE{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDiscardRectangleEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDiscardRectangleEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDiscardRectangleEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDiscardRectangleEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDiscardRectangleModeEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDiscardRectangleModeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetHdrMetadataEXT:
            return on_find(schema::vulkan::api_elements::vkSetHdrMetadataEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateIOSSurfaceMVK:
            return on_find(schema::vulkan::api_elements::vkCreateIOSSurfaceMVK{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateMacOSSurfaceMVK:
            return on_find(schema::vulkan::api_elements::vkCreateMacOSSurfaceMVK{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetDebugUtilsObjectNameEXT:
            return on_find(schema::vulkan::api_elements::vkSetDebugUtilsObjectNameEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetDebugUtilsObjectTagEXT:
            return on_find(schema::vulkan::api_elements::vkSetDebugUtilsObjectTagEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueBeginDebugUtilsLabelEXT:
            return on_find(schema::vulkan::api_elements::vkQueueBeginDebugUtilsLabelEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueEndDebugUtilsLabelEXT:
            return on_find(schema::vulkan::api_elements::vkQueueEndDebugUtilsLabelEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueInsertDebugUtilsLabelEXT:
            return on_find(schema::vulkan::api_elements::vkQueueInsertDebugUtilsLabelEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginDebugUtilsLabelEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBeginDebugUtilsLabelEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndDebugUtilsLabelEXT:
            return on_find(schema::vulkan::api_elements::vkCmdEndDebugUtilsLabelEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdInsertDebugUtilsLabelEXT:
            return on_find(schema::vulkan::api_elements::vkCmdInsertDebugUtilsLabelEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDebugUtilsMessengerEXT:
            return on_find(schema::vulkan::api_elements::vkCreateDebugUtilsMessengerEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDebugUtilsMessengerEXT:
            return on_find(schema::vulkan::api_elements::vkDestroyDebugUtilsMessengerEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSubmitDebugUtilsMessageEXT:
            return on_find(schema::vulkan::api_elements::vkSubmitDebugUtilsMessageEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetAndroidHardwareBufferPropertiesANDROID:
            return on_find(schema::vulkan::api_elements::vkGetAndroidHardwareBufferPropertiesANDROID{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryAndroidHardwareBufferANDROID:
            return on_find(schema::vulkan::api_elements::vkGetMemoryAndroidHardwareBufferANDROID{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateGpaSessionAMD:
            return on_find(schema::vulkan::api_elements::vkCreateGpaSessionAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyGpaSessionAMD:
            return on_find(schema::vulkan::api_elements::vkDestroyGpaSessionAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetGpaDeviceClockModeAMD:
            return on_find(schema::vulkan::api_elements::vkSetGpaDeviceClockModeAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetGpaDeviceClockInfoAMD:
            return on_find(schema::vulkan::api_elements::vkGetGpaDeviceClockInfoAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginGpaSessionAMD:
            return on_find(schema::vulkan::api_elements::vkCmdBeginGpaSessionAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndGpaSessionAMD:
            return on_find(schema::vulkan::api_elements::vkCmdEndGpaSessionAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginGpaSampleAMD:
            return on_find(schema::vulkan::api_elements::vkCmdBeginGpaSampleAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndGpaSampleAMD:
            return on_find(schema::vulkan::api_elements::vkCmdEndGpaSampleAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetGpaSessionStatusAMD:
            return on_find(schema::vulkan::api_elements::vkGetGpaSessionStatusAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetGpaSessionResultsAMD:
            return on_find(schema::vulkan::api_elements::vkGetGpaSessionResultsAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkResetGpaSessionAMD:
            return on_find(schema::vulkan::api_elements::vkResetGpaSessionAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyGpaSessionResultsAMD:
            return on_find(schema::vulkan::api_elements::vkCmdCopyGpaSessionResultsAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWriteSamplerDescriptorsEXT:
            return on_find(schema::vulkan::api_elements::vkWriteSamplerDescriptorsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWriteResourceDescriptorsEXT:
            return on_find(schema::vulkan::api_elements::vkWriteResourceDescriptorsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindSamplerHeapEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindSamplerHeapEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindResourceHeapEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindResourceHeapEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPushDataEXT:
            return on_find(schema::vulkan::api_elements::vkCmdPushDataEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceDescriptorSizeEXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceDescriptorSizeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkRegisterCustomBorderColorEXT:
            return on_find(schema::vulkan::api_elements::vkRegisterCustomBorderColorEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUnregisterCustomBorderColorEXT:
            return on_find(schema::vulkan::api_elements::vkUnregisterCustomBorderColorEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetSampleLocationsEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetSampleLocationsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceMultisamplePropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceMultisamplePropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageDrmFormatModifierPropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkGetImageDrmFormatModifierPropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateValidationCacheEXT:
            return on_find(schema::vulkan::api_elements::vkCreateValidationCacheEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyValidationCacheEXT:
            return on_find(schema::vulkan::api_elements::vkDestroyValidationCacheEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkMergeValidationCachesEXT:
            return on_find(schema::vulkan::api_elements::vkMergeValidationCachesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetValidationCacheDataEXT:
            return on_find(schema::vulkan::api_elements::vkGetValidationCacheDataEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindShadingRateImageNV:
            return on_find(schema::vulkan::api_elements::vkCmdBindShadingRateImageNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetViewportShadingRatePaletteNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetViewportShadingRatePaletteNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCoarseSampleOrderNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetCoarseSampleOrderNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateAccelerationStructureNV:
            return on_find(schema::vulkan::api_elements::vkCreateAccelerationStructureNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyAccelerationStructureNV:
            return on_find(schema::vulkan::api_elements::vkDestroyAccelerationStructureNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetAccelerationStructureMemoryRequirementsNV:
            return on_find(schema::vulkan::api_elements::vkGetAccelerationStructureMemoryRequirementsNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindAccelerationStructureMemoryNV:
            return on_find(schema::vulkan::api_elements::vkBindAccelerationStructureMemoryNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBuildAccelerationStructureNV:
            return on_find(schema::vulkan::api_elements::vkCmdBuildAccelerationStructureNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyAccelerationStructureNV:
            return on_find(schema::vulkan::api_elements::vkCmdCopyAccelerationStructureNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdTraceRaysNV:
            return on_find(schema::vulkan::api_elements::vkCmdTraceRaysNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateRayTracingPipelinesNV:
            return on_find(schema::vulkan::api_elements::vkCreateRayTracingPipelinesNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRayTracingShaderGroupHandlesKHR:
            return on_find(schema::vulkan::api_elements::vkGetRayTracingShaderGroupHandlesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRayTracingShaderGroupHandlesNV:
            return on_find(schema::vulkan::api_elements::vkGetRayTracingShaderGroupHandlesNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetAccelerationStructureHandleNV:
            return on_find(schema::vulkan::api_elements::vkGetAccelerationStructureHandleNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteAccelerationStructuresPropertiesNV:
            return on_find(schema::vulkan::api_elements::vkCmdWriteAccelerationStructuresPropertiesNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCompileDeferredNV:
            return on_find(schema::vulkan::api_elements::vkCompileDeferredNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryHostPointerPropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkGetMemoryHostPointerPropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteBufferMarkerAMD:
            return on_find(schema::vulkan::api_elements::vkCmdWriteBufferMarkerAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteBufferMarker2AMD:
            return on_find(schema::vulkan::api_elements::vkCmdWriteBufferMarker2AMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceCalibrateableTimeDomainsEXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceCalibrateableTimeDomainsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetCalibratedTimestampsEXT:
            return on_find(schema::vulkan::api_elements::vkGetCalibratedTimestampsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMeshTasksNV:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMeshTasksNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectNV:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectCountNV:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectCountNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetExclusiveScissorEnableNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetExclusiveScissorEnableNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetExclusiveScissorNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetExclusiveScissorNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCheckpointNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetCheckpointNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetQueueCheckpointDataNV:
            return on_find(schema::vulkan::api_elements::vkGetQueueCheckpointDataNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetQueueCheckpointData2NV:
            return on_find(schema::vulkan::api_elements::vkGetQueueCheckpointData2NV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetSwapchainPresentTimingQueueSizeEXT:
            return on_find(schema::vulkan::api_elements::vkSetSwapchainPresentTimingQueueSizeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSwapchainTimingPropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkGetSwapchainTimingPropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSwapchainTimeDomainPropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkGetSwapchainTimeDomainPropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPastPresentationTimingEXT:
            return on_find(schema::vulkan::api_elements::vkGetPastPresentationTimingEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkInitializePerformanceApiINTEL:
            return on_find(schema::vulkan::api_elements::vkInitializePerformanceApiINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUninitializePerformanceApiINTEL:
            return on_find(schema::vulkan::api_elements::vkUninitializePerformanceApiINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPerformanceMarkerINTEL:
            return on_find(schema::vulkan::api_elements::vkCmdSetPerformanceMarkerINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPerformanceStreamMarkerINTEL:
            return on_find(schema::vulkan::api_elements::vkCmdSetPerformanceStreamMarkerINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPerformanceOverrideINTEL:
            return on_find(schema::vulkan::api_elements::vkCmdSetPerformanceOverrideINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAcquirePerformanceConfigurationINTEL:
            return on_find(schema::vulkan::api_elements::vkAcquirePerformanceConfigurationINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkReleasePerformanceConfigurationINTEL:
            return on_find(schema::vulkan::api_elements::vkReleasePerformanceConfigurationINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueSetPerformanceConfigurationINTEL:
            return on_find(schema::vulkan::api_elements::vkQueueSetPerformanceConfigurationINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPerformanceParameterINTEL:
            return on_find(schema::vulkan::api_elements::vkGetPerformanceParameterINTEL{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetLocalDimmingAMD:
            return on_find(schema::vulkan::api_elements::vkSetLocalDimmingAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateImagePipeSurfaceFUCHSIA:
            return on_find(schema::vulkan::api_elements::vkCreateImagePipeSurfaceFUCHSIA{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateMetalSurfaceEXT:
            return on_find(schema::vulkan::api_elements::vkCreateMetalSurfaceEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetBufferDeviceAddressEXT:
            return on_find(schema::vulkan::api_elements::vkGetBufferDeviceAddressEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceToolPropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceToolPropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeMatrixPropertiesNV:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeMatrixPropertiesNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceSurfacePresentModes2EXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceSurfacePresentModes2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAcquireFullScreenExclusiveModeEXT:
            return on_find(schema::vulkan::api_elements::vkAcquireFullScreenExclusiveModeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkReleaseFullScreenExclusiveModeEXT:
            return on_find(schema::vulkan::api_elements::vkReleaseFullScreenExclusiveModeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceGroupSurfacePresentModes2EXT:
            return on_find(schema::vulkan::api_elements::vkGetDeviceGroupSurfacePresentModes2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateHeadlessSurfaceEXT:
            return on_find(schema::vulkan::api_elements::vkCreateHeadlessSurfaceEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetLineStippleEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetLineStippleEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkResetQueryPoolEXT:
            return on_find(schema::vulkan::api_elements::vkResetQueryPoolEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCullModeEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetCullModeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetFrontFaceEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetFrontFaceEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPrimitiveTopologyEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetPrimitiveTopologyEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetViewportWithCountEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetViewportWithCountEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetScissorWithCountEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetScissorWithCountEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindVertexBuffers2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindVertexBuffers2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthTestEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthTestEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthWriteEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthWriteEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthCompareOpEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthCompareOpEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthBoundsTestEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthBoundsTestEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetStencilTestEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetStencilTestEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetStencilOpEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetStencilOpEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyMemoryToImageEXT:
            return on_find(schema::vulkan::api_elements::vkCopyMemoryToImageEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyImageToMemoryEXT:
            return on_find(schema::vulkan::api_elements::vkCopyImageToMemoryEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyImageToImageEXT:
            return on_find(schema::vulkan::api_elements::vkCopyImageToImageEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkTransitionImageLayoutEXT:
            return on_find(schema::vulkan::api_elements::vkTransitionImageLayoutEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetImageSubresourceLayout2EXT:
            return on_find(schema::vulkan::api_elements::vkGetImageSubresourceLayout2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkReleaseSwapchainImagesEXT:
            return on_find(schema::vulkan::api_elements::vkReleaseSwapchainImagesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetGeneratedCommandsMemoryRequirementsNV:
            return on_find(schema::vulkan::api_elements::vkGetGeneratedCommandsMemoryRequirementsNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPreprocessGeneratedCommandsNV:
            return on_find(schema::vulkan::api_elements::vkCmdPreprocessGeneratedCommandsNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdExecuteGeneratedCommandsNV:
            return on_find(schema::vulkan::api_elements::vkCmdExecuteGeneratedCommandsNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindPipelineShaderGroupNV:
            return on_find(schema::vulkan::api_elements::vkCmdBindPipelineShaderGroupNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateIndirectCommandsLayoutNV:
            return on_find(schema::vulkan::api_elements::vkCreateIndirectCommandsLayoutNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyIndirectCommandsLayoutNV:
            return on_find(schema::vulkan::api_elements::vkDestroyIndirectCommandsLayoutNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthBias2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthBias2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAcquireDrmDisplayEXT:
            return on_find(schema::vulkan::api_elements::vkAcquireDrmDisplayEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDrmDisplayEXT:
            return on_find(schema::vulkan::api_elements::vkGetDrmDisplayEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreatePrivateDataSlotEXT:
            return on_find(schema::vulkan::api_elements::vkCreatePrivateDataSlotEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyPrivateDataSlotEXT:
            return on_find(schema::vulkan::api_elements::vkDestroyPrivateDataSlotEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetPrivateDataEXT:
            return on_find(schema::vulkan::api_elements::vkSetPrivateDataEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPrivateDataEXT:
            return on_find(schema::vulkan::api_elements::vkGetPrivateDataEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueSetPerfHintQCOM:
            return on_find(schema::vulkan::api_elements::vkQueueSetPerfHintQCOM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDispatchTileQCOM:
            return on_find(schema::vulkan::api_elements::vkCmdDispatchTileQCOM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginPerTileExecutionQCOM:
            return on_find(schema::vulkan::api_elements::vkCmdBeginPerTileExecutionQCOM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndPerTileExecutionQCOM:
            return on_find(schema::vulkan::api_elements::vkCmdEndPerTileExecutionQCOM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutSizeEXT:
            return on_find(schema::vulkan::api_elements::vkGetDescriptorSetLayoutSizeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutBindingOffsetEXT:
            return on_find(schema::vulkan::api_elements::vkGetDescriptorSetLayoutBindingOffsetEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDescriptorEXT:
            return on_find(schema::vulkan::api_elements::vkGetDescriptorEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindDescriptorBuffersEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindDescriptorBuffersEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDescriptorBufferOffsetsEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDescriptorBufferOffsetsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindDescriptorBufferEmbeddedSamplersEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindDescriptorBufferEmbeddedSamplersEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetFragmentShadingRateEnumNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetFragmentShadingRateEnumNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceFaultInfoEXT:
            return on_find(schema::vulkan::api_elements::vkGetDeviceFaultInfoEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAcquireWinrtDisplayNV:
            return on_find(schema::vulkan::api_elements::vkAcquireWinrtDisplayNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetWinrtDisplayNV:
            return on_find(schema::vulkan::api_elements::vkGetWinrtDisplayNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDirectFBSurfaceEXT:
            return on_find(schema::vulkan::api_elements::vkCreateDirectFBSurfaceEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceDirectFBPresentationSupportEXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceDirectFBPresentationSupportEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetVertexInputEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetVertexInputEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryZirconHandleFUCHSIA:
            return on_find(schema::vulkan::api_elements::vkGetMemoryZirconHandleFUCHSIA{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryZirconHandlePropertiesFUCHSIA:
            return on_find(schema::vulkan::api_elements::vkGetMemoryZirconHandlePropertiesFUCHSIA{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkImportSemaphoreZirconHandleFUCHSIA:
            return on_find(schema::vulkan::api_elements::vkImportSemaphoreZirconHandleFUCHSIA{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetSemaphoreZirconHandleFUCHSIA:
            return on_find(schema::vulkan::api_elements::vkGetSemaphoreZirconHandleFUCHSIA{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindInvocationMaskHUAWEI:
            return on_find(schema::vulkan::api_elements::vkCmdBindInvocationMaskHUAWEI{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryRemoteAddressNV:
            return on_find(schema::vulkan::api_elements::vkGetMemoryRemoteAddressNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPatchControlPointsEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetPatchControlPointsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRasterizerDiscardEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetRasterizerDiscardEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthBiasEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthBiasEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetLogicOpEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetLogicOpEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPrimitiveRestartEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetPrimitiveRestartEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateScreenSurfaceQNX:
            return on_find(schema::vulkan::api_elements::vkCreateScreenSurfaceQNX{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceScreenPresentationSupportQNX:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceScreenPresentationSupportQNX{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetColorWriteEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetColorWriteEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMultiEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMultiEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMultiIndexedEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMultiIndexedEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateMicromapEXT:
            return on_find(schema::vulkan::api_elements::vkCreateMicromapEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyMicromapEXT:
            return on_find(schema::vulkan::api_elements::vkDestroyMicromapEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBuildMicromapsEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBuildMicromapsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBuildMicromapsEXT:
            return on_find(schema::vulkan::api_elements::vkBuildMicromapsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyMicromapEXT:
            return on_find(schema::vulkan::api_elements::vkCopyMicromapEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyMicromapToMemoryEXT:
            return on_find(schema::vulkan::api_elements::vkCopyMicromapToMemoryEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyMemoryToMicromapEXT:
            return on_find(schema::vulkan::api_elements::vkCopyMemoryToMicromapEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWriteMicromapsPropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkWriteMicromapsPropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyMicromapEXT:
            return on_find(schema::vulkan::api_elements::vkCmdCopyMicromapEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyMicromapToMemoryEXT:
            return on_find(schema::vulkan::api_elements::vkCmdCopyMicromapToMemoryEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyMemoryToMicromapEXT:
            return on_find(schema::vulkan::api_elements::vkCmdCopyMemoryToMicromapEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteMicromapsPropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkCmdWriteMicromapsPropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceMicromapCompatibilityEXT:
            return on_find(schema::vulkan::api_elements::vkGetDeviceMicromapCompatibilityEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMicromapBuildSizesEXT:
            return on_find(schema::vulkan::api_elements::vkGetMicromapBuildSizesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawClusterHUAWEI:
            return on_find(schema::vulkan::api_elements::vkCmdDrawClusterHUAWEI{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawClusterIndirectHUAWEI:
            return on_find(schema::vulkan::api_elements::vkCmdDrawClusterIndirectHUAWEI{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetDeviceMemoryPriorityEXT:
            return on_find(schema::vulkan::api_elements::vkSetDeviceMemoryPriorityEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDispatchParametersARM:
            return on_find(schema::vulkan::api_elements::vkCmdSetDispatchParametersARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDescriptorSetLayoutHostMappingInfoVALVE:
            return on_find(schema::vulkan::api_elements::vkGetDescriptorSetLayoutHostMappingInfoVALVE{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDescriptorSetHostMappingVALVE:
            return on_find(schema::vulkan::api_elements::vkGetDescriptorSetHostMappingVALVE{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPipelineIndirectMemoryRequirementsNV:
            return on_find(schema::vulkan::api_elements::vkGetPipelineIndirectMemoryRequirementsNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdUpdatePipelineIndirectBufferNV:
            return on_find(schema::vulkan::api_elements::vkCmdUpdatePipelineIndirectBufferNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPipelineIndirectDeviceAddressNV:
            return on_find(schema::vulkan::api_elements::vkGetPipelineIndirectDeviceAddressNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthClampEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthClampEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPolygonModeEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetPolygonModeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRasterizationSamplesEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetRasterizationSamplesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetSampleMaskEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetSampleMaskEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetAlphaToCoverageEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetAlphaToCoverageEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetAlphaToOneEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetAlphaToOneEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetLogicOpEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetLogicOpEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetColorBlendEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetColorBlendEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetColorBlendEquationEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetColorBlendEquationEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetColorWriteMaskEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetColorWriteMaskEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetTessellationDomainOriginEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetTessellationDomainOriginEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRasterizationStreamEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetRasterizationStreamEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetConservativeRasterizationModeEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetConservativeRasterizationModeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetExtraPrimitiveOverestimationSizeEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetExtraPrimitiveOverestimationSizeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthClipEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthClipEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetSampleLocationsEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetSampleLocationsEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetColorBlendAdvancedEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetColorBlendAdvancedEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetProvokingVertexModeEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetProvokingVertexModeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetLineRasterizationModeEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetLineRasterizationModeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetLineStippleEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetLineStippleEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthClipNegativeOneToOneEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthClipNegativeOneToOneEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetViewportWScalingEnableNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetViewportWScalingEnableNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetViewportSwizzleNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetViewportSwizzleNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCoverageToColorEnableNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetCoverageToColorEnableNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCoverageToColorLocationNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetCoverageToColorLocationNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCoverageModulationModeNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetCoverageModulationModeNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCoverageModulationTableEnableNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetCoverageModulationTableEnableNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCoverageModulationTableNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetCoverageModulationTableNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetShadingRateImageEnableNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetShadingRateImageEnableNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRepresentativeFragmentTestEnableNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetRepresentativeFragmentTestEnableNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetCoverageReductionModeNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetCoverageReductionModeNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateTensorARM:
            return on_find(schema::vulkan::api_elements::vkCreateTensorARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyTensorARM:
            return on_find(schema::vulkan::api_elements::vkDestroyTensorARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateTensorViewARM:
            return on_find(schema::vulkan::api_elements::vkCreateTensorViewARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyTensorViewARM:
            return on_find(schema::vulkan::api_elements::vkDestroyTensorViewARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetTensorMemoryRequirementsARM:
            return on_find(schema::vulkan::api_elements::vkGetTensorMemoryRequirementsARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindTensorMemoryARM:
            return on_find(schema::vulkan::api_elements::vkBindTensorMemoryARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceTensorMemoryRequirementsARM:
            return on_find(schema::vulkan::api_elements::vkGetDeviceTensorMemoryRequirementsARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyTensorARM:
            return on_find(schema::vulkan::api_elements::vkCmdCopyTensorARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceExternalTensorPropertiesARM:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceExternalTensorPropertiesARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetShaderModuleIdentifierEXT:
            return on_find(schema::vulkan::api_elements::vkGetShaderModuleIdentifierEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetShaderModuleCreateInfoIdentifierEXT:
            return on_find(schema::vulkan::api_elements::vkGetShaderModuleCreateInfoIdentifierEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceOpticalFlowImageFormatsNV:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceOpticalFlowImageFormatsNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateOpticalFlowSessionNV:
            return on_find(schema::vulkan::api_elements::vkCreateOpticalFlowSessionNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyOpticalFlowSessionNV:
            return on_find(schema::vulkan::api_elements::vkDestroyOpticalFlowSessionNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindOpticalFlowSessionImageNV:
            return on_find(schema::vulkan::api_elements::vkBindOpticalFlowSessionImageNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdOpticalFlowExecuteNV:
            return on_find(schema::vulkan::api_elements::vkCmdOpticalFlowExecuteNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkAntiLagUpdateAMD:
            return on_find(schema::vulkan::api_elements::vkAntiLagUpdateAMD{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateShadersEXT:
            return on_find(schema::vulkan::api_elements::vkCreateShadersEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyShaderEXT:
            return on_find(schema::vulkan::api_elements::vkDestroyShaderEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetShaderBinaryDataEXT:
            return on_find(schema::vulkan::api_elements::vkGetShaderBinaryDataEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindShadersEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBindShadersEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetDepthClampRangeEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetDepthClampRangeEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetFramebufferTilePropertiesQCOM:
            return on_find(schema::vulkan::api_elements::vkGetFramebufferTilePropertiesQCOM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDynamicRenderingTilePropertiesQCOM:
            return on_find(schema::vulkan::api_elements::vkGetDynamicRenderingTilePropertiesQCOM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeVectorPropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeVectorPropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeVectorPropertiesNV:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeVectorPropertiesNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkConvertCooperativeVectorMatrixEXT:
            return on_find(schema::vulkan::api_elements::vkConvertCooperativeVectorMatrixEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkConvertCooperativeVectorMatrixNV:
            return on_find(schema::vulkan::api_elements::vkConvertCooperativeVectorMatrixNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdConvertCooperativeVectorMatrixEXT:
            return on_find(schema::vulkan::api_elements::vkCmdConvertCooperativeVectorMatrixEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdConvertCooperativeVectorMatrixNV:
            return on_find(schema::vulkan::api_elements::vkCmdConvertCooperativeVectorMatrixNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetLatencySleepModeNV:
            return on_find(schema::vulkan::api_elements::vkSetLatencySleepModeNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkLatencySleepNV:
            return on_find(schema::vulkan::api_elements::vkLatencySleepNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkSetLatencyMarkerNV:
            return on_find(schema::vulkan::api_elements::vkSetLatencyMarkerNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetLatencyTimingsNV:
            return on_find(schema::vulkan::api_elements::vkGetLatencyTimingsNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkQueueNotifyOutOfBandNV:
            return on_find(schema::vulkan::api_elements::vkQueueNotifyOutOfBandNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDataGraphPipelinesARM:
            return on_find(schema::vulkan::api_elements::vkCreateDataGraphPipelinesARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateDataGraphPipelineSessionARM:
            return on_find(schema::vulkan::api_elements::vkCreateDataGraphPipelineSessionARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDataGraphPipelineSessionBindPointRequirementsARM:
            return on_find(schema::vulkan::api_elements::vkGetDataGraphPipelineSessionBindPointRequirementsARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDataGraphPipelineSessionMemoryRequirementsARM:
            return on_find(schema::vulkan::api_elements::vkGetDataGraphPipelineSessionMemoryRequirementsARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkBindDataGraphPipelineSessionMemoryARM:
            return on_find(schema::vulkan::api_elements::vkBindDataGraphPipelineSessionMemoryARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyDataGraphPipelineSessionARM:
            return on_find(schema::vulkan::api_elements::vkDestroyDataGraphPipelineSessionARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDispatchDataGraphARM:
            return on_find(schema::vulkan::api_elements::vkCmdDispatchDataGraphARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDataGraphPipelineAvailablePropertiesARM:
            return on_find(schema::vulkan::api_elements::vkGetDataGraphPipelineAvailablePropertiesARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDataGraphPipelinePropertiesARM:
            return on_find(schema::vulkan::api_elements::vkGetDataGraphPipelinePropertiesARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetAttachmentFeedbackLoopEnableEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetAttachmentFeedbackLoopEnableEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBindTileMemoryQCOM:
            return on_find(schema::vulkan::api_elements::vkCmdBindTileMemoryQCOM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDecompressMemoryEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDecompressMemoryEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDecompressMemoryIndirectCountEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDecompressMemoryIndirectCountEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPartitionedAccelerationStructuresBuildSizesNV:
            return on_find(schema::vulkan::api_elements::vkGetPartitionedAccelerationStructuresBuildSizesNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBuildPartitionedAccelerationStructuresNV:
            return on_find(schema::vulkan::api_elements::vkCmdBuildPartitionedAccelerationStructuresNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetGeneratedCommandsMemoryRequirementsEXT:
            return on_find(schema::vulkan::api_elements::vkGetGeneratedCommandsMemoryRequirementsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdPreprocessGeneratedCommandsEXT:
            return on_find(schema::vulkan::api_elements::vkCmdPreprocessGeneratedCommandsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdExecuteGeneratedCommandsEXT:
            return on_find(schema::vulkan::api_elements::vkCmdExecuteGeneratedCommandsEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateIndirectCommandsLayoutEXT:
            return on_find(schema::vulkan::api_elements::vkCreateIndirectCommandsLayoutEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyIndirectCommandsLayoutEXT:
            return on_find(schema::vulkan::api_elements::vkDestroyIndirectCommandsLayoutEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateIndirectExecutionSetEXT:
            return on_find(schema::vulkan::api_elements::vkCreateIndirectExecutionSetEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyIndirectExecutionSetEXT:
            return on_find(schema::vulkan::api_elements::vkDestroyIndirectExecutionSetEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUpdateIndirectExecutionSetPipelineEXT:
            return on_find(schema::vulkan::api_elements::vkUpdateIndirectExecutionSetPipelineEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkUpdateIndirectExecutionSetShaderEXT:
            return on_find(schema::vulkan::api_elements::vkUpdateIndirectExecutionSetShaderEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryMetalHandleEXT:
            return on_find(schema::vulkan::api_elements::vkGetMemoryMetalHandleEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetMemoryMetalHandlePropertiesEXT:
            return on_find(schema::vulkan::api_elements::vkGetMemoryMetalHandlePropertiesEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM:
            return on_find(schema::vulkan::api_elements::vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdEndRendering2EXT:
            return on_find(schema::vulkan::api_elements::vkCmdEndRendering2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBeginCustomResolveEXT:
            return on_find(schema::vulkan::api_elements::vkCmdBeginCustomResolveEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetComputeOccupancyPriorityNV:
            return on_find(schema::vulkan::api_elements::vkCmdSetComputeOccupancyPriorityNV{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetPhysicalDeviceCooperativeMatrixProperties2EXT:
            return on_find(schema::vulkan::api_elements::vkGetPhysicalDeviceCooperativeMatrixProperties2EXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetPrimitiveRestartIndexEXT:
            return on_find(schema::vulkan::api_elements::vkCmdSetPrimitiveRestartIndexEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateAccelerationStructureKHR:
            return on_find(schema::vulkan::api_elements::vkCreateAccelerationStructureKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkDestroyAccelerationStructureKHR:
            return on_find(schema::vulkan::api_elements::vkDestroyAccelerationStructureKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBuildAccelerationStructuresKHR:
            return on_find(schema::vulkan::api_elements::vkCmdBuildAccelerationStructuresKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdBuildAccelerationStructuresIndirectKHR:
            return on_find(schema::vulkan::api_elements::vkCmdBuildAccelerationStructuresIndirectKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyAccelerationStructureToMemoryKHR:
            return on_find(schema::vulkan::api_elements::vkCopyAccelerationStructureToMemoryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCopyMemoryToAccelerationStructureKHR:
            return on_find(schema::vulkan::api_elements::vkCopyMemoryToAccelerationStructureKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkWriteAccelerationStructuresPropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkWriteAccelerationStructuresPropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyAccelerationStructureKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyAccelerationStructureKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyAccelerationStructureToMemoryKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyAccelerationStructureToMemoryKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdCopyMemoryToAccelerationStructureKHR:
            return on_find(schema::vulkan::api_elements::vkCmdCopyMemoryToAccelerationStructureKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetAccelerationStructureDeviceAddressKHR:
            return on_find(schema::vulkan::api_elements::vkGetAccelerationStructureDeviceAddressKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdWriteAccelerationStructuresPropertiesKHR:
            return on_find(schema::vulkan::api_elements::vkCmdWriteAccelerationStructuresPropertiesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetDeviceAccelerationStructureCompatibilityKHR:
            return on_find(schema::vulkan::api_elements::vkGetDeviceAccelerationStructureCompatibilityKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetAccelerationStructureBuildSizesKHR:
            return on_find(schema::vulkan::api_elements::vkGetAccelerationStructureBuildSizesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdTraceRaysKHR:
            return on_find(schema::vulkan::api_elements::vkCmdTraceRaysKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCreateRayTracingPipelinesKHR:
            return on_find(schema::vulkan::api_elements::vkCreateRayTracingPipelinesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRayTracingCaptureReplayShaderGroupHandlesKHR:
            return on_find(schema::vulkan::api_elements::vkGetRayTracingCaptureReplayShaderGroupHandlesKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdTraceRaysIndirectKHR:
            return on_find(schema::vulkan::api_elements::vkCmdTraceRaysIndirectKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkGetRayTracingShaderGroupStackSizeKHR:
            return on_find(schema::vulkan::api_elements::vkGetRayTracingShaderGroupStackSizeKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdSetRayTracingPipelineStackSizeKHR:
            return on_find(schema::vulkan::api_elements::vkCmdSetRayTracingPipelineStackSizeKHR{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMeshTasksEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMeshTasksEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectEXT{}, call_id, std::forward<Args>(args)...);
        case format::ApiCallId::ApiCall_vkCmdDrawMeshTasksIndirectCountEXT:
            return on_find(schema::vulkan::api_elements::vkCmdDrawMeshTasksIndirectCountEXT{}, call_id, std::forward<Args>(args)...);
        default:
            return on_miss(call_id, std::forward<Args>(args)...);
    }
}

GFXRECON_END_NAMESPACE(vulkan)

GFXRECON_END_NAMESPACE(binding)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_GENERATED_VULKAN_CALL_ID_H
