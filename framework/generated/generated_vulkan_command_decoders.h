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

#ifndef  GFXRECON_GENERATED_VULKAN_COMMAND_DECODERS_H
#define  GFXRECON_GENERATED_VULKAN_COMMAND_DECODERS_H

#include "decode/decoded_command_base.h"
#include "decode/vulkan_decoder_args.h"
#include "generated/generated_vulkan_decoder_args.h"
#include "util/defines.h"

#include "vulkan/vulkan.h"
#include "vk_video/vulkan_video_codec_h264std.h"
#include "vk_video/vulkan_video_codec_h264std_decode.h"
#include "vk_video/vulkan_video_codec_h264std_encode.h"
#include "vk_video/vulkan_video_codec_h265std.h"
#include "vk_video/vulkan_video_codec_h265std_decode.h"
#include "vk_video/vulkan_video_codec_h265std_encode.h"
#include "vk_video/vulkan_video_codecs_common.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// The Decoded_ wrapper of every command with a Schema: the store the command decodes into. DecodedCommandBase
// contains the command's args structure as args, which holds the parameters and the returned value, and holds
// decoded_value, which points at the command API element's Arguments, and call_info. The wrapper declares
// decoded_result and one member per parameter that is not a SimpleValueField, each referring to the args member:
// a pointer where a structure's wrapper holds the member as a pointer, and a reference where it holds it by
// value.
// The commands are every command but those framework/generated/khronos_generators/vulkan_generators/
// blacklists.json "functions-all" lists, plus those its "functions-all-except-schema" lists.

struct Decoded_vkCreateInstance : DecodedCommandBase<args::CreateInstance>
{
    VkResult& decoded_result{ args.result };
    StructPointerDecoder<Decoded_VkInstanceCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkInstance>& pInstance{ args.pInstance };
};

struct Decoded_vkDestroyInstance : DecodedCommandBase<args::DestroyInstance>
{
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkEnumeratePhysicalDevices : DecodedCommandBase<args::EnumeratePhysicalDevices>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    PointerDecoder<uint32_t>& pPhysicalDeviceCount{ args.pPhysicalDeviceCount };
    HandlePointerDecoder<VkPhysicalDevice>& pPhysicalDevices{ args.pPhysicalDevices };
};

struct Decoded_vkGetPhysicalDeviceFeatures : DecodedCommandBase<args::GetPhysicalDeviceFeatures>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures>* pFeatures{ &args.pFeatures };
};

struct Decoded_vkGetPhysicalDeviceFormatProperties : DecodedCommandBase<args::GetPhysicalDeviceFormatProperties>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkFormatProperties>* pFormatProperties{ &args.pFormatProperties };
};

struct Decoded_vkGetPhysicalDeviceImageFormatProperties : DecodedCommandBase<args::GetPhysicalDeviceImageFormatProperties>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkImageFormatProperties>* pImageFormatProperties{ &args.pImageFormatProperties };
};

struct Decoded_vkGetPhysicalDeviceProperties : DecodedCommandBase<args::GetPhysicalDeviceProperties>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceQueueFamilyProperties : DecodedCommandBase<args::GetPhysicalDeviceQueueFamilyProperties>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pQueueFamilyPropertyCount{ args.pQueueFamilyPropertyCount };
    StructPointerDecoder<Decoded_VkQueueFamilyProperties>* pQueueFamilyProperties{ &args.pQueueFamilyProperties };
};

struct Decoded_vkGetPhysicalDeviceMemoryProperties : DecodedCommandBase<args::GetPhysicalDeviceMemoryProperties>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties>* pMemoryProperties{ &args.pMemoryProperties };
};

struct Decoded_vkCreateDevice : DecodedCommandBase<args::CreateDevice>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkDeviceCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDevice>& pDevice{ args.pDevice };
};

struct Decoded_vkDestroyDevice : DecodedCommandBase<args::DestroyDevice>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetDeviceQueue : DecodedCommandBase<args::GetDeviceQueue>
{
    format::HandleId& device{ args.device };
    HandlePointerDecoder<VkQueue>& pQueue{ args.pQueue };
};

struct Decoded_vkQueueSubmit : DecodedCommandBase<args::QueueSubmit>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkSubmitInfo>* pSubmits{ &args.pSubmits };
    format::HandleId& fence{ args.fence };
};

struct Decoded_vkQueueWaitIdle : DecodedCommandBase<args::QueueWaitIdle>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& queue{ args.queue };
};

struct Decoded_vkDeviceWaitIdle : DecodedCommandBase<args::DeviceWaitIdle>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
};

struct Decoded_vkAllocateMemory : DecodedCommandBase<args::AllocateMemory>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryAllocateInfo>* pAllocateInfo{ &args.pAllocateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDeviceMemory>& pMemory{ args.pMemory };
};

struct Decoded_vkFreeMemory : DecodedCommandBase<args::FreeMemory>
{
    format::HandleId& device{ args.device };
    format::HandleId& memory{ args.memory };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkMapMemory : DecodedCommandBase<args::MapMemory>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& memory{ args.memory };
    PointerDecoder<uint64_t, void*>& ppData{ args.ppData };
};

struct Decoded_vkUnmapMemory : DecodedCommandBase<args::UnmapMemory>
{
    format::HandleId& device{ args.device };
    format::HandleId& memory{ args.memory };
};

struct Decoded_vkFlushMappedMemoryRanges : DecodedCommandBase<args::FlushMappedMemoryRanges>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMappedMemoryRange>* pMemoryRanges{ &args.pMemoryRanges };
};

struct Decoded_vkInvalidateMappedMemoryRanges : DecodedCommandBase<args::InvalidateMappedMemoryRanges>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMappedMemoryRange>* pMemoryRanges{ &args.pMemoryRanges };
};

struct Decoded_vkGetDeviceMemoryCommitment : DecodedCommandBase<args::GetDeviceMemoryCommitment>
{
    format::HandleId& device{ args.device };
    format::HandleId& memory{ args.memory };
    PointerDecoder<VkDeviceSize>& pCommittedMemoryInBytes{ args.pCommittedMemoryInBytes };
};

struct Decoded_vkBindBufferMemory : DecodedCommandBase<args::BindBufferMemory>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& memory{ args.memory };
};

struct Decoded_vkBindImageMemory : DecodedCommandBase<args::BindImageMemory>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    format::HandleId& memory{ args.memory };
};

struct Decoded_vkGetBufferMemoryRequirements : DecodedCommandBase<args::GetBufferMemoryRequirements>
{
    format::HandleId& device{ args.device };
    format::HandleId& buffer{ args.buffer };
    StructPointerDecoder<Decoded_VkMemoryRequirements>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetImageMemoryRequirements : DecodedCommandBase<args::GetImageMemoryRequirements>
{
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkMemoryRequirements>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetImageSparseMemoryRequirements : DecodedCommandBase<args::GetImageSparseMemoryRequirements>
{
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    PointerDecoder<uint32_t>& pSparseMemoryRequirementCount{ args.pSparseMemoryRequirementCount };
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements>* pSparseMemoryRequirements{ &args.pSparseMemoryRequirements };
};

struct Decoded_vkGetPhysicalDeviceSparseImageFormatProperties : DecodedCommandBase<args::GetPhysicalDeviceSparseImageFormatProperties>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties>* pProperties{ &args.pProperties };
};

struct Decoded_vkQueueBindSparse : DecodedCommandBase<args::QueueBindSparse>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkBindSparseInfo>* pBindInfo{ &args.pBindInfo };
    format::HandleId& fence{ args.fence };
};

struct Decoded_vkCreateFence : DecodedCommandBase<args::CreateFence>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkFenceCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkFence>& pFence{ args.pFence };
};

struct Decoded_vkDestroyFence : DecodedCommandBase<args::DestroyFence>
{
    format::HandleId& device{ args.device };
    format::HandleId& fence{ args.fence };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkResetFences : DecodedCommandBase<args::ResetFences>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    HandlePointerDecoder<VkFence>& pFences{ args.pFences };
};

struct Decoded_vkGetFenceStatus : DecodedCommandBase<args::GetFenceStatus>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& fence{ args.fence };
};

struct Decoded_vkWaitForFences : DecodedCommandBase<args::WaitForFences>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    HandlePointerDecoder<VkFence>& pFences{ args.pFences };
};

struct Decoded_vkCreateSemaphore : DecodedCommandBase<args::CreateSemaphore>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSemaphoreCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSemaphore>& pSemaphore{ args.pSemaphore };
};

struct Decoded_vkDestroySemaphore : DecodedCommandBase<args::DestroySemaphore>
{
    format::HandleId& device{ args.device };
    format::HandleId& semaphore{ args.semaphore };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateQueryPool : DecodedCommandBase<args::CreateQueryPool>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkQueryPoolCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkQueryPool>& pQueryPool{ args.pQueryPool };
};

struct Decoded_vkDestroyQueryPool : DecodedCommandBase<args::DestroyQueryPool>
{
    format::HandleId& device{ args.device };
    format::HandleId& queryPool{ args.queryPool };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetQueryPoolResults : DecodedCommandBase<args::GetQueryPoolResults>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& queryPool{ args.queryPool };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCreateBuffer : DecodedCommandBase<args::CreateBuffer>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkBuffer>& pBuffer{ args.pBuffer };
};

struct Decoded_vkDestroyBuffer : DecodedCommandBase<args::DestroyBuffer>
{
    format::HandleId& device{ args.device };
    format::HandleId& buffer{ args.buffer };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateImage : DecodedCommandBase<args::CreateImage>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImageCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkImage>& pImage{ args.pImage };
};

struct Decoded_vkDestroyImage : DecodedCommandBase<args::DestroyImage>
{
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetImageSubresourceLayout : DecodedCommandBase<args::GetImageSubresourceLayout>
{
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkImageSubresource>* pSubresource{ &args.pSubresource };
    StructPointerDecoder<Decoded_VkSubresourceLayout>* pLayout{ &args.pLayout };
};

struct Decoded_vkCreateImageView : DecodedCommandBase<args::CreateImageView>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImageViewCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkImageView>& pView{ args.pView };
};

struct Decoded_vkDestroyImageView : DecodedCommandBase<args::DestroyImageView>
{
    format::HandleId& device{ args.device };
    format::HandleId& imageView{ args.imageView };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateCommandPool : DecodedCommandBase<args::CreateCommandPool>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCommandPoolCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkCommandPool>& pCommandPool{ args.pCommandPool };
};

struct Decoded_vkDestroyCommandPool : DecodedCommandBase<args::DestroyCommandPool>
{
    format::HandleId& device{ args.device };
    format::HandleId& commandPool{ args.commandPool };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkResetCommandPool : DecodedCommandBase<args::ResetCommandPool>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& commandPool{ args.commandPool };
};

struct Decoded_vkAllocateCommandBuffers : DecodedCommandBase<args::AllocateCommandBuffers>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCommandBufferAllocateInfo>* pAllocateInfo{ &args.pAllocateInfo };
    HandlePointerDecoder<VkCommandBuffer>& pCommandBuffers{ args.pCommandBuffers };
};

struct Decoded_vkFreeCommandBuffers : DecodedCommandBase<args::FreeCommandBuffers>
{
    format::HandleId& device{ args.device };
    format::HandleId& commandPool{ args.commandPool };
    HandlePointerDecoder<VkCommandBuffer>& pCommandBuffers{ args.pCommandBuffers };
};

struct Decoded_vkBeginCommandBuffer : DecodedCommandBase<args::BeginCommandBuffer>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCommandBufferBeginInfo>* pBeginInfo{ &args.pBeginInfo };
};

struct Decoded_vkEndCommandBuffer : DecodedCommandBase<args::EndCommandBuffer>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkResetCommandBuffer : DecodedCommandBase<args::ResetCommandBuffer>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdCopyBuffer : DecodedCommandBase<args::CmdCopyBuffer>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& srcBuffer{ args.srcBuffer };
    format::HandleId& dstBuffer{ args.dstBuffer };
    StructPointerDecoder<Decoded_VkBufferCopy>* pRegions{ &args.pRegions };
};

struct Decoded_vkCmdCopyImage : DecodedCommandBase<args::CmdCopyImage>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& srcImage{ args.srcImage };
    format::HandleId& dstImage{ args.dstImage };
    StructPointerDecoder<Decoded_VkImageCopy>* pRegions{ &args.pRegions };
};

struct Decoded_vkCmdCopyBufferToImage : DecodedCommandBase<args::CmdCopyBufferToImage>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& srcBuffer{ args.srcBuffer };
    format::HandleId& dstImage{ args.dstImage };
    StructPointerDecoder<Decoded_VkBufferImageCopy>* pRegions{ &args.pRegions };
};

struct Decoded_vkCmdCopyImageToBuffer : DecodedCommandBase<args::CmdCopyImageToBuffer>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& srcImage{ args.srcImage };
    format::HandleId& dstBuffer{ args.dstBuffer };
    StructPointerDecoder<Decoded_VkBufferImageCopy>* pRegions{ &args.pRegions };
};

struct Decoded_vkCmdUpdateBuffer : DecodedCommandBase<args::CmdUpdateBuffer>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& dstBuffer{ args.dstBuffer };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdFillBuffer : DecodedCommandBase<args::CmdFillBuffer>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& dstBuffer{ args.dstBuffer };
};

struct Decoded_vkCmdPipelineBarrier : DecodedCommandBase<args::CmdPipelineBarrier>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkMemoryBarrier>* pMemoryBarriers{ &args.pMemoryBarriers };
    StructPointerDecoder<Decoded_VkBufferMemoryBarrier>* pBufferMemoryBarriers{ &args.pBufferMemoryBarriers };
    StructPointerDecoder<Decoded_VkImageMemoryBarrier>* pImageMemoryBarriers{ &args.pImageMemoryBarriers };
};

struct Decoded_vkCmdBeginQuery : DecodedCommandBase<args::CmdBeginQuery>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkCmdEndQuery : DecodedCommandBase<args::CmdEndQuery>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkCmdResetQueryPool : DecodedCommandBase<args::CmdResetQueryPool>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkCmdWriteTimestamp : DecodedCommandBase<args::CmdWriteTimestamp>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkCmdCopyQueryPoolResults : DecodedCommandBase<args::CmdCopyQueryPoolResults>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
    format::HandleId& dstBuffer{ args.dstBuffer };
};

struct Decoded_vkCmdExecuteCommands : DecodedCommandBase<args::CmdExecuteCommands>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkCommandBuffer>& pCommandBuffers{ args.pCommandBuffers };
};

struct Decoded_vkCreateEvent : DecodedCommandBase<args::CreateEvent>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkEventCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkEvent>& pEvent{ args.pEvent };
};

struct Decoded_vkDestroyEvent : DecodedCommandBase<args::DestroyEvent>
{
    format::HandleId& device{ args.device };
    format::HandleId& event{ args.event };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetEventStatus : DecodedCommandBase<args::GetEventStatus>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& event{ args.event };
};

struct Decoded_vkSetEvent : DecodedCommandBase<args::SetEvent>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& event{ args.event };
};

struct Decoded_vkResetEvent : DecodedCommandBase<args::ResetEvent>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& event{ args.event };
};

struct Decoded_vkCreateBufferView : DecodedCommandBase<args::CreateBufferView>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferViewCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkBufferView>& pView{ args.pView };
};

struct Decoded_vkDestroyBufferView : DecodedCommandBase<args::DestroyBufferView>
{
    format::HandleId& device{ args.device };
    format::HandleId& bufferView{ args.bufferView };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateShaderModule : DecodedCommandBase<args::CreateShaderModule>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkShaderModuleCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkShaderModule>& pShaderModule{ args.pShaderModule };
};

struct Decoded_vkDestroyShaderModule : DecodedCommandBase<args::DestroyShaderModule>
{
    format::HandleId& device{ args.device };
    format::HandleId& shaderModule{ args.shaderModule };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreatePipelineCache : DecodedCommandBase<args::CreatePipelineCache>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineCacheCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPipelineCache>& pPipelineCache{ args.pPipelineCache };
};

struct Decoded_vkDestroyPipelineCache : DecodedCommandBase<args::DestroyPipelineCache>
{
    format::HandleId& device{ args.device };
    format::HandleId& pipelineCache{ args.pipelineCache };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetPipelineCacheData : DecodedCommandBase<args::GetPipelineCacheData>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipelineCache{ args.pipelineCache };
    PointerDecoder<size_t>& pDataSize{ args.pDataSize };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkMergePipelineCaches : DecodedCommandBase<args::MergePipelineCaches>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& dstCache{ args.dstCache };
    HandlePointerDecoder<VkPipelineCache>& pSrcCaches{ args.pSrcCaches };
};

struct Decoded_vkCreateComputePipelines : DecodedCommandBase<args::CreateComputePipelines>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipelineCache{ args.pipelineCache };
    StructPointerDecoder<Decoded_VkComputePipelineCreateInfo>* pCreateInfos{ &args.pCreateInfos };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPipeline>& pPipelines{ args.pPipelines };
};

struct Decoded_vkDestroyPipeline : DecodedCommandBase<args::DestroyPipeline>
{
    format::HandleId& device{ args.device };
    format::HandleId& pipeline{ args.pipeline };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreatePipelineLayout : DecodedCommandBase<args::CreatePipelineLayout>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineLayoutCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPipelineLayout>& pPipelineLayout{ args.pPipelineLayout };
};

struct Decoded_vkDestroyPipelineLayout : DecodedCommandBase<args::DestroyPipelineLayout>
{
    format::HandleId& device{ args.device };
    format::HandleId& pipelineLayout{ args.pipelineLayout };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateSampler : DecodedCommandBase<args::CreateSampler>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSamplerCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSampler>& pSampler{ args.pSampler };
};

struct Decoded_vkDestroySampler : DecodedCommandBase<args::DestroySampler>
{
    format::HandleId& device{ args.device };
    format::HandleId& sampler{ args.sampler };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateDescriptorSetLayout : DecodedCommandBase<args::CreateDescriptorSetLayout>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDescriptorSetLayout>& pSetLayout{ args.pSetLayout };
};

struct Decoded_vkDestroyDescriptorSetLayout : DecodedCommandBase<args::DestroyDescriptorSetLayout>
{
    format::HandleId& device{ args.device };
    format::HandleId& descriptorSetLayout{ args.descriptorSetLayout };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateDescriptorPool : DecodedCommandBase<args::CreateDescriptorPool>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorPoolCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDescriptorPool>& pDescriptorPool{ args.pDescriptorPool };
};

struct Decoded_vkDestroyDescriptorPool : DecodedCommandBase<args::DestroyDescriptorPool>
{
    format::HandleId& device{ args.device };
    format::HandleId& descriptorPool{ args.descriptorPool };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkResetDescriptorPool : DecodedCommandBase<args::ResetDescriptorPool>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& descriptorPool{ args.descriptorPool };
};

struct Decoded_vkAllocateDescriptorSets : DecodedCommandBase<args::AllocateDescriptorSets>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorSetAllocateInfo>* pAllocateInfo{ &args.pAllocateInfo };
    HandlePointerDecoder<VkDescriptorSet>& pDescriptorSets{ args.pDescriptorSets };
};

struct Decoded_vkFreeDescriptorSets : DecodedCommandBase<args::FreeDescriptorSets>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& descriptorPool{ args.descriptorPool };
    HandlePointerDecoder<VkDescriptorSet>& pDescriptorSets{ args.pDescriptorSets };
};

struct Decoded_vkUpdateDescriptorSets : DecodedCommandBase<args::UpdateDescriptorSets>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkWriteDescriptorSet>* pDescriptorWrites{ &args.pDescriptorWrites };
    StructPointerDecoder<Decoded_VkCopyDescriptorSet>* pDescriptorCopies{ &args.pDescriptorCopies };
};

struct Decoded_vkCmdBindPipeline : DecodedCommandBase<args::CmdBindPipeline>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& pipeline{ args.pipeline };
};

struct Decoded_vkCmdBindDescriptorSets : DecodedCommandBase<args::CmdBindDescriptorSets>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& layout{ args.layout };
    HandlePointerDecoder<VkDescriptorSet>& pDescriptorSets{ args.pDescriptorSets };
    PointerDecoder<uint32_t>& pDynamicOffsets{ args.pDynamicOffsets };
};

struct Decoded_vkCmdClearColorImage : DecodedCommandBase<args::CmdClearColorImage>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkClearColorValue>* pColor{ &args.pColor };
    StructPointerDecoder<Decoded_VkImageSubresourceRange>* pRanges{ &args.pRanges };
};

struct Decoded_vkCmdDispatch : DecodedCommandBase<args::CmdDispatch>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDispatchIndirect : DecodedCommandBase<args::CmdDispatchIndirect>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkCmdSetEvent : DecodedCommandBase<args::CmdSetEvent>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& event{ args.event };
};

struct Decoded_vkCmdResetEvent : DecodedCommandBase<args::CmdResetEvent>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& event{ args.event };
};

struct Decoded_vkCmdWaitEvents : DecodedCommandBase<args::CmdWaitEvents>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkEvent>& pEvents{ args.pEvents };
    StructPointerDecoder<Decoded_VkMemoryBarrier>* pMemoryBarriers{ &args.pMemoryBarriers };
    StructPointerDecoder<Decoded_VkBufferMemoryBarrier>* pBufferMemoryBarriers{ &args.pBufferMemoryBarriers };
    StructPointerDecoder<Decoded_VkImageMemoryBarrier>* pImageMemoryBarriers{ &args.pImageMemoryBarriers };
};

struct Decoded_vkCmdPushConstants : DecodedCommandBase<args::CmdPushConstants>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& layout{ args.layout };
    PointerDecoder<uint8_t>& pValues{ args.pValues };
};

struct Decoded_vkCreateGraphicsPipelines : DecodedCommandBase<args::CreateGraphicsPipelines>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipelineCache{ args.pipelineCache };
    StructPointerDecoder<Decoded_VkGraphicsPipelineCreateInfo>* pCreateInfos{ &args.pCreateInfos };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPipeline>& pPipelines{ args.pPipelines };
};

struct Decoded_vkCreateFramebuffer : DecodedCommandBase<args::CreateFramebuffer>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkFramebufferCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkFramebuffer>& pFramebuffer{ args.pFramebuffer };
};

struct Decoded_vkDestroyFramebuffer : DecodedCommandBase<args::DestroyFramebuffer>
{
    format::HandleId& device{ args.device };
    format::HandleId& framebuffer{ args.framebuffer };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateRenderPass : DecodedCommandBase<args::CreateRenderPass>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkRenderPass>& pRenderPass{ args.pRenderPass };
};

struct Decoded_vkDestroyRenderPass : DecodedCommandBase<args::DestroyRenderPass>
{
    format::HandleId& device{ args.device };
    format::HandleId& renderPass{ args.renderPass };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetRenderAreaGranularity : DecodedCommandBase<args::GetRenderAreaGranularity>
{
    format::HandleId& device{ args.device };
    format::HandleId& renderPass{ args.renderPass };
    StructPointerDecoder<Decoded_VkExtent2D>* pGranularity{ &args.pGranularity };
};

struct Decoded_vkCmdSetViewport : DecodedCommandBase<args::CmdSetViewport>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkViewport>* pViewports{ &args.pViewports };
};

struct Decoded_vkCmdSetScissor : DecodedCommandBase<args::CmdSetScissor>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRect2D>* pScissors{ &args.pScissors };
};

struct Decoded_vkCmdSetLineWidth : DecodedCommandBase<args::CmdSetLineWidth>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthBias : DecodedCommandBase<args::CmdSetDepthBias>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetBlendConstants : DecodedCommandBase<args::CmdSetBlendConstants>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<float>& blendConstants{ args.blendConstants };
};

struct Decoded_vkCmdSetDepthBounds : DecodedCommandBase<args::CmdSetDepthBounds>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetStencilCompareMask : DecodedCommandBase<args::CmdSetStencilCompareMask>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetStencilWriteMask : DecodedCommandBase<args::CmdSetStencilWriteMask>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetStencilReference : DecodedCommandBase<args::CmdSetStencilReference>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdBindIndexBuffer : DecodedCommandBase<args::CmdBindIndexBuffer>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkCmdBindVertexBuffers : DecodedCommandBase<args::CmdBindVertexBuffers>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkBuffer>& pBuffers{ args.pBuffers };
    PointerDecoder<VkDeviceSize>& pOffsets{ args.pOffsets };
};

struct Decoded_vkCmdDraw : DecodedCommandBase<args::CmdDraw>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDrawIndexed : DecodedCommandBase<args::CmdDrawIndexed>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDrawIndirect : DecodedCommandBase<args::CmdDrawIndirect>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkCmdDrawIndexedIndirect : DecodedCommandBase<args::CmdDrawIndexedIndirect>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkCmdBlitImage : DecodedCommandBase<args::CmdBlitImage>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& srcImage{ args.srcImage };
    format::HandleId& dstImage{ args.dstImage };
    StructPointerDecoder<Decoded_VkImageBlit>* pRegions{ &args.pRegions };
};

struct Decoded_vkCmdClearDepthStencilImage : DecodedCommandBase<args::CmdClearDepthStencilImage>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkClearDepthStencilValue>* pDepthStencil{ &args.pDepthStencil };
    StructPointerDecoder<Decoded_VkImageSubresourceRange>* pRanges{ &args.pRanges };
};

struct Decoded_vkCmdClearAttachments : DecodedCommandBase<args::CmdClearAttachments>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkClearAttachment>* pAttachments{ &args.pAttachments };
    StructPointerDecoder<Decoded_VkClearRect>* pRects{ &args.pRects };
};

struct Decoded_vkCmdResolveImage : DecodedCommandBase<args::CmdResolveImage>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& srcImage{ args.srcImage };
    format::HandleId& dstImage{ args.dstImage };
    StructPointerDecoder<Decoded_VkImageResolve>* pRegions{ &args.pRegions };
};

struct Decoded_vkCmdBeginRenderPass : DecodedCommandBase<args::CmdBeginRenderPass>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* pRenderPassBegin{ &args.pRenderPassBegin };
};

struct Decoded_vkCmdNextSubpass : DecodedCommandBase<args::CmdNextSubpass>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdEndRenderPass : DecodedCommandBase<args::CmdEndRenderPass>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkBindBufferMemory2 : DecodedCommandBase<args::BindBufferMemory2>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBindBufferMemoryInfo>* pBindInfos{ &args.pBindInfos };
};

struct Decoded_vkBindImageMemory2 : DecodedCommandBase<args::BindImageMemory2>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBindImageMemoryInfo>* pBindInfos{ &args.pBindInfos };
};

struct Decoded_vkGetDeviceGroupPeerMemoryFeatures : DecodedCommandBase<args::GetDeviceGroupPeerMemoryFeatures>
{
    format::HandleId& device{ args.device };
    PointerDecoder<VkPeerMemoryFeatureFlags>& pPeerMemoryFeatures{ args.pPeerMemoryFeatures };
};

struct Decoded_vkCmdSetDeviceMask : DecodedCommandBase<args::CmdSetDeviceMask>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkEnumeratePhysicalDeviceGroups : DecodedCommandBase<args::EnumeratePhysicalDeviceGroups>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    PointerDecoder<uint32_t>& pPhysicalDeviceGroupCount{ args.pPhysicalDeviceGroupCount };
    StructPointerDecoder<Decoded_VkPhysicalDeviceGroupProperties>* pPhysicalDeviceGroupProperties{ &args.pPhysicalDeviceGroupProperties };
};

struct Decoded_vkGetImageMemoryRequirements2 : DecodedCommandBase<args::GetImageMemoryRequirements2>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImageMemoryRequirementsInfo2>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetBufferMemoryRequirements2 : DecodedCommandBase<args::GetBufferMemoryRequirements2>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferMemoryRequirementsInfo2>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetImageSparseMemoryRequirements2 : DecodedCommandBase<args::GetImageSparseMemoryRequirements2>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImageSparseMemoryRequirementsInfo2>* pInfo{ &args.pInfo };
    PointerDecoder<uint32_t>& pSparseMemoryRequirementCount{ args.pSparseMemoryRequirementCount };
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2>* pSparseMemoryRequirements{ &args.pSparseMemoryRequirements };
};

struct Decoded_vkGetPhysicalDeviceFeatures2 : DecodedCommandBase<args::GetPhysicalDeviceFeatures2>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures2>* pFeatures{ &args.pFeatures };
};

struct Decoded_vkGetPhysicalDeviceProperties2 : DecodedCommandBase<args::GetPhysicalDeviceProperties2>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties2>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceFormatProperties2 : DecodedCommandBase<args::GetPhysicalDeviceFormatProperties2>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkFormatProperties2>* pFormatProperties{ &args.pFormatProperties };
};

struct Decoded_vkGetPhysicalDeviceImageFormatProperties2 : DecodedCommandBase<args::GetPhysicalDeviceImageFormatProperties2>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceImageFormatInfo2>* pImageFormatInfo{ &args.pImageFormatInfo };
    StructPointerDecoder<Decoded_VkImageFormatProperties2>* pImageFormatProperties{ &args.pImageFormatProperties };
};

struct Decoded_vkGetPhysicalDeviceQueueFamilyProperties2 : DecodedCommandBase<args::GetPhysicalDeviceQueueFamilyProperties2>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pQueueFamilyPropertyCount{ args.pQueueFamilyPropertyCount };
    StructPointerDecoder<Decoded_VkQueueFamilyProperties2>* pQueueFamilyProperties{ &args.pQueueFamilyProperties };
};

struct Decoded_vkGetPhysicalDeviceMemoryProperties2 : DecodedCommandBase<args::GetPhysicalDeviceMemoryProperties2>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties2>* pMemoryProperties{ &args.pMemoryProperties };
};

struct Decoded_vkGetPhysicalDeviceSparseImageFormatProperties2 : DecodedCommandBase<args::GetPhysicalDeviceSparseImageFormatProperties2>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceSparseImageFormatInfo2>* pFormatInfo{ &args.pFormatInfo };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties2>* pProperties{ &args.pProperties };
};

struct Decoded_vkTrimCommandPool : DecodedCommandBase<args::TrimCommandPool>
{
    format::HandleId& device{ args.device };
    format::HandleId& commandPool{ args.commandPool };
};

struct Decoded_vkGetDeviceQueue2 : DecodedCommandBase<args::GetDeviceQueue2>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceQueueInfo2>* pQueueInfo{ &args.pQueueInfo };
    HandlePointerDecoder<VkQueue>& pQueue{ args.pQueue };
};

struct Decoded_vkGetPhysicalDeviceExternalBufferProperties : DecodedCommandBase<args::GetPhysicalDeviceExternalBufferProperties>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalBufferInfo>* pExternalBufferInfo{ &args.pExternalBufferInfo };
    StructPointerDecoder<Decoded_VkExternalBufferProperties>* pExternalBufferProperties{ &args.pExternalBufferProperties };
};

struct Decoded_vkGetPhysicalDeviceExternalFenceProperties : DecodedCommandBase<args::GetPhysicalDeviceExternalFenceProperties>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalFenceInfo>* pExternalFenceInfo{ &args.pExternalFenceInfo };
    StructPointerDecoder<Decoded_VkExternalFenceProperties>* pExternalFenceProperties{ &args.pExternalFenceProperties };
};

struct Decoded_vkGetPhysicalDeviceExternalSemaphoreProperties : DecodedCommandBase<args::GetPhysicalDeviceExternalSemaphoreProperties>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalSemaphoreInfo>* pExternalSemaphoreInfo{ &args.pExternalSemaphoreInfo };
    StructPointerDecoder<Decoded_VkExternalSemaphoreProperties>* pExternalSemaphoreProperties{ &args.pExternalSemaphoreProperties };
};

struct Decoded_vkCmdDispatchBase : DecodedCommandBase<args::CmdDispatchBase>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCreateDescriptorUpdateTemplate : DecodedCommandBase<args::CreateDescriptorUpdateTemplate>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDescriptorUpdateTemplate>& pDescriptorUpdateTemplate{ args.pDescriptorUpdateTemplate };
};

struct Decoded_vkDestroyDescriptorUpdateTemplate : DecodedCommandBase<args::DestroyDescriptorUpdateTemplate>
{
    format::HandleId& device{ args.device };
    format::HandleId& descriptorUpdateTemplate{ args.descriptorUpdateTemplate };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetDescriptorSetLayoutSupport : DecodedCommandBase<args::GetDescriptorSetLayoutSupport>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutSupport>* pSupport{ &args.pSupport };
};

struct Decoded_vkCreateSamplerYcbcrConversion : DecodedCommandBase<args::CreateSamplerYcbcrConversion>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSamplerYcbcrConversion>& pYcbcrConversion{ args.pYcbcrConversion };
};

struct Decoded_vkDestroySamplerYcbcrConversion : DecodedCommandBase<args::DestroySamplerYcbcrConversion>
{
    format::HandleId& device{ args.device };
    format::HandleId& ycbcrConversion{ args.ycbcrConversion };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkResetQueryPool : DecodedCommandBase<args::ResetQueryPool>
{
    format::HandleId& device{ args.device };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkGetSemaphoreCounterValue : DecodedCommandBase<args::GetSemaphoreCounterValue>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& semaphore{ args.semaphore };
    PointerDecoder<uint64_t>& pValue{ args.pValue };
};

struct Decoded_vkWaitSemaphores : DecodedCommandBase<args::WaitSemaphores>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSemaphoreWaitInfo>* pWaitInfo{ &args.pWaitInfo };
};

struct Decoded_vkSignalSemaphore : DecodedCommandBase<args::SignalSemaphore>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSemaphoreSignalInfo>* pSignalInfo{ &args.pSignalInfo };
};

struct Decoded_vkGetBufferDeviceAddress : DecodedCommandBase<args::GetBufferDeviceAddress>
{
    VkDeviceAddress& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetBufferOpaqueCaptureAddress : DecodedCommandBase<args::GetBufferOpaqueCaptureAddress>
{
    uint64_t& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetDeviceMemoryOpaqueCaptureAddress : DecodedCommandBase<args::GetDeviceMemoryOpaqueCaptureAddress>
{
    uint64_t& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdDrawIndirectCount : DecodedCommandBase<args::CmdDrawIndirectCount>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& countBuffer{ args.countBuffer };
};

struct Decoded_vkCmdDrawIndexedIndirectCount : DecodedCommandBase<args::CmdDrawIndexedIndirectCount>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& countBuffer{ args.countBuffer };
};

struct Decoded_vkCreateRenderPass2 : DecodedCommandBase<args::CreateRenderPass2>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo2>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkRenderPass>& pRenderPass{ args.pRenderPass };
};

struct Decoded_vkCmdBeginRenderPass2 : DecodedCommandBase<args::CmdBeginRenderPass2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* pRenderPassBegin{ &args.pRenderPassBegin };
    StructPointerDecoder<Decoded_VkSubpassBeginInfo>* pSubpassBeginInfo{ &args.pSubpassBeginInfo };
};

struct Decoded_vkCmdNextSubpass2 : DecodedCommandBase<args::CmdNextSubpass2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkSubpassBeginInfo>* pSubpassBeginInfo{ &args.pSubpassBeginInfo };
    StructPointerDecoder<Decoded_VkSubpassEndInfo>* pSubpassEndInfo{ &args.pSubpassEndInfo };
};

struct Decoded_vkCmdEndRenderPass2 : DecodedCommandBase<args::CmdEndRenderPass2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkSubpassEndInfo>* pSubpassEndInfo{ &args.pSubpassEndInfo };
};

struct Decoded_vkGetPhysicalDeviceToolProperties : DecodedCommandBase<args::GetPhysicalDeviceToolProperties>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pToolCount{ args.pToolCount };
    StructPointerDecoder<Decoded_VkPhysicalDeviceToolProperties>* pToolProperties{ &args.pToolProperties };
};

struct Decoded_vkCreatePrivateDataSlot : DecodedCommandBase<args::CreatePrivateDataSlot>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPrivateDataSlotCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPrivateDataSlot>& pPrivateDataSlot{ args.pPrivateDataSlot };
};

struct Decoded_vkDestroyPrivateDataSlot : DecodedCommandBase<args::DestroyPrivateDataSlot>
{
    format::HandleId& device{ args.device };
    format::HandleId& privateDataSlot{ args.privateDataSlot };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkSetPrivateData : DecodedCommandBase<args::SetPrivateData>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    uint64_t& objectHandle{ args.objectHandle };
    format::HandleId& privateDataSlot{ args.privateDataSlot };
};

struct Decoded_vkGetPrivateData : DecodedCommandBase<args::GetPrivateData>
{
    format::HandleId& device{ args.device };
    uint64_t& objectHandle{ args.objectHandle };
    format::HandleId& privateDataSlot{ args.privateDataSlot };
    PointerDecoder<uint64_t>& pData{ args.pData };
};

struct Decoded_vkCmdPipelineBarrier2 : DecodedCommandBase<args::CmdPipelineBarrier2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo{ &args.pDependencyInfo };
};

struct Decoded_vkCmdWriteTimestamp2 : DecodedCommandBase<args::CmdWriteTimestamp2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkQueueSubmit2 : DecodedCommandBase<args::QueueSubmit2>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkSubmitInfo2>* pSubmits{ &args.pSubmits };
    format::HandleId& fence{ args.fence };
};

struct Decoded_vkCmdCopyBuffer2 : DecodedCommandBase<args::CmdCopyBuffer2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyBufferInfo2>* pCopyBufferInfo{ &args.pCopyBufferInfo };
};

struct Decoded_vkCmdCopyImage2 : DecodedCommandBase<args::CmdCopyImage2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyImageInfo2>* pCopyImageInfo{ &args.pCopyImageInfo };
};

struct Decoded_vkCmdCopyBufferToImage2 : DecodedCommandBase<args::CmdCopyBufferToImage2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2>* pCopyBufferToImageInfo{ &args.pCopyBufferToImageInfo };
};

struct Decoded_vkCmdCopyImageToBuffer2 : DecodedCommandBase<args::CmdCopyImageToBuffer2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2>* pCopyImageToBufferInfo{ &args.pCopyImageToBufferInfo };
};

struct Decoded_vkGetDeviceBufferMemoryRequirements : DecodedCommandBase<args::GetDeviceBufferMemoryRequirements>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceBufferMemoryRequirements>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetDeviceImageMemoryRequirements : DecodedCommandBase<args::GetDeviceImageMemoryRequirements>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetDeviceImageSparseMemoryRequirements : DecodedCommandBase<args::GetDeviceImageSparseMemoryRequirements>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements>* pInfo{ &args.pInfo };
    PointerDecoder<uint32_t>& pSparseMemoryRequirementCount{ args.pSparseMemoryRequirementCount };
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2>* pSparseMemoryRequirements{ &args.pSparseMemoryRequirements };
};

struct Decoded_vkCmdSetEvent2 : DecodedCommandBase<args::CmdSetEvent2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& event{ args.event };
    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo{ &args.pDependencyInfo };
};

struct Decoded_vkCmdResetEvent2 : DecodedCommandBase<args::CmdResetEvent2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& event{ args.event };
};

struct Decoded_vkCmdWaitEvents2 : DecodedCommandBase<args::CmdWaitEvents2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkEvent>& pEvents{ args.pEvents };
    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfos{ &args.pDependencyInfos };
};

struct Decoded_vkCmdBlitImage2 : DecodedCommandBase<args::CmdBlitImage2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBlitImageInfo2>* pBlitImageInfo{ &args.pBlitImageInfo };
};

struct Decoded_vkCmdResolveImage2 : DecodedCommandBase<args::CmdResolveImage2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkResolveImageInfo2>* pResolveImageInfo{ &args.pResolveImageInfo };
};

struct Decoded_vkCmdBeginRendering : DecodedCommandBase<args::CmdBeginRendering>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderingInfo>* pRenderingInfo{ &args.pRenderingInfo };
};

struct Decoded_vkCmdEndRendering : DecodedCommandBase<args::CmdEndRendering>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetCullMode : DecodedCommandBase<args::CmdSetCullMode>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetFrontFace : DecodedCommandBase<args::CmdSetFrontFace>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetPrimitiveTopology : DecodedCommandBase<args::CmdSetPrimitiveTopology>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetViewportWithCount : DecodedCommandBase<args::CmdSetViewportWithCount>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkViewport>* pViewports{ &args.pViewports };
};

struct Decoded_vkCmdSetScissorWithCount : DecodedCommandBase<args::CmdSetScissorWithCount>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRect2D>* pScissors{ &args.pScissors };
};

struct Decoded_vkCmdBindVertexBuffers2 : DecodedCommandBase<args::CmdBindVertexBuffers2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkBuffer>& pBuffers{ args.pBuffers };
    PointerDecoder<VkDeviceSize>& pOffsets{ args.pOffsets };
    PointerDecoder<VkDeviceSize>& pSizes{ args.pSizes };
    PointerDecoder<VkDeviceSize>& pStrides{ args.pStrides };
};

struct Decoded_vkCmdSetDepthTestEnable : DecodedCommandBase<args::CmdSetDepthTestEnable>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthWriteEnable : DecodedCommandBase<args::CmdSetDepthWriteEnable>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthCompareOp : DecodedCommandBase<args::CmdSetDepthCompareOp>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthBoundsTestEnable : DecodedCommandBase<args::CmdSetDepthBoundsTestEnable>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetStencilTestEnable : DecodedCommandBase<args::CmdSetStencilTestEnable>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetStencilOp : DecodedCommandBase<args::CmdSetStencilOp>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetRasterizerDiscardEnable : DecodedCommandBase<args::CmdSetRasterizerDiscardEnable>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthBiasEnable : DecodedCommandBase<args::CmdSetDepthBiasEnable>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetPrimitiveRestartEnable : DecodedCommandBase<args::CmdSetPrimitiveRestartEnable>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkMapMemory2 : DecodedCommandBase<args::MapMemory2>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryMapInfo>* pMemoryMapInfo{ &args.pMemoryMapInfo };
    PointerDecoder<uint64_t, void*>& ppData{ args.ppData };
};

struct Decoded_vkUnmapMemory2 : DecodedCommandBase<args::UnmapMemory2>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryUnmapInfo>* pMemoryUnmapInfo{ &args.pMemoryUnmapInfo };
};

struct Decoded_vkGetDeviceImageSubresourceLayout : DecodedCommandBase<args::GetDeviceImageSubresourceLayout>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceImageSubresourceInfo>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkSubresourceLayout2>* pLayout{ &args.pLayout };
};

struct Decoded_vkGetImageSubresourceLayout2 : DecodedCommandBase<args::GetImageSubresourceLayout2>
{
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkImageSubresource2>* pSubresource{ &args.pSubresource };
    StructPointerDecoder<Decoded_VkSubresourceLayout2>* pLayout{ &args.pLayout };
};

struct Decoded_vkCopyMemoryToImage : DecodedCommandBase<args::CopyMemoryToImage>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCopyMemoryToImageInfo>* pCopyMemoryToImageInfo{ &args.pCopyMemoryToImageInfo };
};

struct Decoded_vkCopyImageToMemory : DecodedCommandBase<args::CopyImageToMemory>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCopyImageToMemoryInfo>* pCopyImageToMemoryInfo{ &args.pCopyImageToMemoryInfo };
};

struct Decoded_vkCopyImageToImage : DecodedCommandBase<args::CopyImageToImage>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCopyImageToImageInfo>* pCopyImageToImageInfo{ &args.pCopyImageToImageInfo };
};

struct Decoded_vkTransitionImageLayout : DecodedCommandBase<args::TransitionImageLayout>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkHostImageLayoutTransitionInfo>* pTransitions{ &args.pTransitions };
};

struct Decoded_vkCmdPushDescriptorSet : DecodedCommandBase<args::CmdPushDescriptorSet>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& layout{ args.layout };
    StructPointerDecoder<Decoded_VkWriteDescriptorSet>* pDescriptorWrites{ &args.pDescriptorWrites };
};

struct Decoded_vkCmdBindDescriptorSets2 : DecodedCommandBase<args::CmdBindDescriptorSets2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo>* pBindDescriptorSetsInfo{ &args.pBindDescriptorSetsInfo };
};

struct Decoded_vkCmdPushConstants2 : DecodedCommandBase<args::CmdPushConstants2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPushConstantsInfo>* pPushConstantsInfo{ &args.pPushConstantsInfo };
};

struct Decoded_vkCmdPushDescriptorSet2 : DecodedCommandBase<args::CmdPushDescriptorSet2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPushDescriptorSetInfo>* pPushDescriptorSetInfo{ &args.pPushDescriptorSetInfo };
};

struct Decoded_vkCmdSetLineStipple : DecodedCommandBase<args::CmdSetLineStipple>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdBindIndexBuffer2 : DecodedCommandBase<args::CmdBindIndexBuffer2>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkGetRenderingAreaGranularity : DecodedCommandBase<args::GetRenderingAreaGranularity>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkRenderingAreaInfo>* pRenderingAreaInfo{ &args.pRenderingAreaInfo };
    StructPointerDecoder<Decoded_VkExtent2D>* pGranularity{ &args.pGranularity };
};

struct Decoded_vkCmdSetRenderingAttachmentLocations : DecodedCommandBase<args::CmdSetRenderingAttachmentLocations>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderingAttachmentLocationInfo>* pLocationInfo{ &args.pLocationInfo };
};

struct Decoded_vkCmdSetRenderingInputAttachmentIndices : DecodedCommandBase<args::CmdSetRenderingInputAttachmentIndices>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderingInputAttachmentIndexInfo>* pInputAttachmentIndexInfo{ &args.pInputAttachmentIndexInfo };
};

struct Decoded_vkDestroySurfaceKHR : DecodedCommandBase<args::DestroySurfaceKHR>
{
    format::HandleId& instance{ args.instance };
    format::HandleId& surface{ args.surface };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetPhysicalDeviceSurfaceSupportKHR : DecodedCommandBase<args::GetPhysicalDeviceSurfaceSupportKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& surface{ args.surface };
    PointerDecoder<VkBool32>& pSupported{ args.pSupported };
};

struct Decoded_vkGetPhysicalDeviceSurfaceCapabilitiesKHR : DecodedCommandBase<args::GetPhysicalDeviceSurfaceCapabilitiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& surface{ args.surface };
    StructPointerDecoder<Decoded_VkSurfaceCapabilitiesKHR>* pSurfaceCapabilities{ &args.pSurfaceCapabilities };
};

struct Decoded_vkGetPhysicalDeviceSurfaceFormatsKHR : DecodedCommandBase<args::GetPhysicalDeviceSurfaceFormatsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& surface{ args.surface };
    PointerDecoder<uint32_t>& pSurfaceFormatCount{ args.pSurfaceFormatCount };
    StructPointerDecoder<Decoded_VkSurfaceFormatKHR>* pSurfaceFormats{ &args.pSurfaceFormats };
};

struct Decoded_vkGetPhysicalDeviceSurfacePresentModesKHR : DecodedCommandBase<args::GetPhysicalDeviceSurfacePresentModesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& surface{ args.surface };
    PointerDecoder<uint32_t>& pPresentModeCount{ args.pPresentModeCount };
    PointerDecoder<VkPresentModeKHR>& pPresentModes{ args.pPresentModes };
};

struct Decoded_vkCreateSwapchainKHR : DecodedCommandBase<args::CreateSwapchainKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSwapchainKHR>& pSwapchain{ args.pSwapchain };
};

struct Decoded_vkDestroySwapchainKHR : DecodedCommandBase<args::DestroySwapchainKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetSwapchainImagesKHR : DecodedCommandBase<args::GetSwapchainImagesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    PointerDecoder<uint32_t>& pSwapchainImageCount{ args.pSwapchainImageCount };
    HandlePointerDecoder<VkImage>& pSwapchainImages{ args.pSwapchainImages };
};

struct Decoded_vkAcquireNextImageKHR : DecodedCommandBase<args::AcquireNextImageKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    format::HandleId& semaphore{ args.semaphore };
    format::HandleId& fence{ args.fence };
    PointerDecoder<uint32_t>& pImageIndex{ args.pImageIndex };
};

struct Decoded_vkQueuePresentKHR : DecodedCommandBase<args::QueuePresentKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkPresentInfoKHR>* pPresentInfo{ &args.pPresentInfo };
};

struct Decoded_vkGetDeviceGroupPresentCapabilitiesKHR : DecodedCommandBase<args::GetDeviceGroupPresentCapabilitiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceGroupPresentCapabilitiesKHR>* pDeviceGroupPresentCapabilities{ &args.pDeviceGroupPresentCapabilities };
};

struct Decoded_vkGetDeviceGroupSurfacePresentModesKHR : DecodedCommandBase<args::GetDeviceGroupSurfacePresentModesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& surface{ args.surface };
    PointerDecoder<VkDeviceGroupPresentModeFlagsKHR>& pModes{ args.pModes };
};

struct Decoded_vkGetPhysicalDevicePresentRectanglesKHR : DecodedCommandBase<args::GetPhysicalDevicePresentRectanglesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& surface{ args.surface };
    PointerDecoder<uint32_t>& pRectCount{ args.pRectCount };
    StructPointerDecoder<Decoded_VkRect2D>* pRects{ &args.pRects };
};

struct Decoded_vkAcquireNextImage2KHR : DecodedCommandBase<args::AcquireNextImage2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAcquireNextImageInfoKHR>* pAcquireInfo{ &args.pAcquireInfo };
    PointerDecoder<uint32_t>& pImageIndex{ args.pImageIndex };
};

struct Decoded_vkGetPhysicalDeviceDisplayPropertiesKHR : DecodedCommandBase<args::GetPhysicalDeviceDisplayPropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkDisplayPropertiesKHR>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceDisplayPlanePropertiesKHR : DecodedCommandBase<args::GetPhysicalDeviceDisplayPlanePropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkDisplayPlanePropertiesKHR>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetDisplayPlaneSupportedDisplaysKHR : DecodedCommandBase<args::GetDisplayPlaneSupportedDisplaysKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pDisplayCount{ args.pDisplayCount };
    HandlePointerDecoder<VkDisplayKHR>& pDisplays{ args.pDisplays };
};

struct Decoded_vkGetDisplayModePropertiesKHR : DecodedCommandBase<args::GetDisplayModePropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& display{ args.display };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkDisplayModePropertiesKHR>* pProperties{ &args.pProperties };
};

struct Decoded_vkCreateDisplayModeKHR : DecodedCommandBase<args::CreateDisplayModeKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& display{ args.display };
    StructPointerDecoder<Decoded_VkDisplayModeCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDisplayModeKHR>& pMode{ args.pMode };
};

struct Decoded_vkGetDisplayPlaneCapabilitiesKHR : DecodedCommandBase<args::GetDisplayPlaneCapabilitiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& mode{ args.mode };
    StructPointerDecoder<Decoded_VkDisplayPlaneCapabilitiesKHR>* pCapabilities{ &args.pCapabilities };
};

struct Decoded_vkCreateDisplayPlaneSurfaceKHR : DecodedCommandBase<args::CreateDisplayPlaneSurfaceKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkDisplaySurfaceCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkCreateSharedSwapchainsKHR : DecodedCommandBase<args::CreateSharedSwapchainsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR>* pCreateInfos{ &args.pCreateInfos };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSwapchainKHR>& pSwapchains{ args.pSwapchains };
};

struct Decoded_vkCreateXlibSurfaceKHR : DecodedCommandBase<args::CreateXlibSurfaceKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkXlibSurfaceCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkGetPhysicalDeviceXlibPresentationSupportKHR : DecodedCommandBase<args::GetPhysicalDeviceXlibPresentationSupportKHR>
{
    VkBool32& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    uint64_t& dpy{ args.dpy };
};

struct Decoded_vkCreateXcbSurfaceKHR : DecodedCommandBase<args::CreateXcbSurfaceKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkXcbSurfaceCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkGetPhysicalDeviceXcbPresentationSupportKHR : DecodedCommandBase<args::GetPhysicalDeviceXcbPresentationSupportKHR>
{
    VkBool32& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    uint64_t& connection{ args.connection };
};

struct Decoded_vkCreateWaylandSurfaceKHR : DecodedCommandBase<args::CreateWaylandSurfaceKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkWaylandSurfaceCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkGetPhysicalDeviceWaylandPresentationSupportKHR : DecodedCommandBase<args::GetPhysicalDeviceWaylandPresentationSupportKHR>
{
    VkBool32& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    uint64_t& display{ args.display };
};

struct Decoded_vkCreateAndroidSurfaceKHR : DecodedCommandBase<args::CreateAndroidSurfaceKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkAndroidSurfaceCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkCreateWin32SurfaceKHR : DecodedCommandBase<args::CreateWin32SurfaceKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkWin32SurfaceCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkGetPhysicalDeviceWin32PresentationSupportKHR : DecodedCommandBase<args::GetPhysicalDeviceWin32PresentationSupportKHR>
{
    VkBool32& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
};

struct Decoded_vkGetPhysicalDeviceVideoCapabilitiesKHR : DecodedCommandBase<args::GetPhysicalDeviceVideoCapabilitiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkVideoProfileInfoKHR>* pVideoProfile{ &args.pVideoProfile };
    StructPointerDecoder<Decoded_VkVideoCapabilitiesKHR>* pCapabilities{ &args.pCapabilities };
};

struct Decoded_vkGetPhysicalDeviceVideoFormatPropertiesKHR : DecodedCommandBase<args::GetPhysicalDeviceVideoFormatPropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceVideoFormatInfoKHR>* pVideoFormatInfo{ &args.pVideoFormatInfo };
    PointerDecoder<uint32_t>& pVideoFormatPropertyCount{ args.pVideoFormatPropertyCount };
    StructPointerDecoder<Decoded_VkVideoFormatPropertiesKHR>* pVideoFormatProperties{ &args.pVideoFormatProperties };
};

struct Decoded_vkCreateVideoSessionKHR : DecodedCommandBase<args::CreateVideoSessionKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkVideoSessionCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkVideoSessionKHR>& pVideoSession{ args.pVideoSession };
};

struct Decoded_vkDestroyVideoSessionKHR : DecodedCommandBase<args::DestroyVideoSessionKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& videoSession{ args.videoSession };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetVideoSessionMemoryRequirementsKHR : DecodedCommandBase<args::GetVideoSessionMemoryRequirementsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& videoSession{ args.videoSession };
    PointerDecoder<uint32_t>& pMemoryRequirementsCount{ args.pMemoryRequirementsCount };
    StructPointerDecoder<Decoded_VkVideoSessionMemoryRequirementsKHR>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkBindVideoSessionMemoryKHR : DecodedCommandBase<args::BindVideoSessionMemoryKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& videoSession{ args.videoSession };
    StructPointerDecoder<Decoded_VkBindVideoSessionMemoryInfoKHR>* pBindSessionMemoryInfos{ &args.pBindSessionMemoryInfos };
};

struct Decoded_vkCreateVideoSessionParametersKHR : DecodedCommandBase<args::CreateVideoSessionParametersKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkVideoSessionParametersCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkVideoSessionParametersKHR>& pVideoSessionParameters{ args.pVideoSessionParameters };
};

struct Decoded_vkUpdateVideoSessionParametersKHR : DecodedCommandBase<args::UpdateVideoSessionParametersKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& videoSessionParameters{ args.videoSessionParameters };
    StructPointerDecoder<Decoded_VkVideoSessionParametersUpdateInfoKHR>* pUpdateInfo{ &args.pUpdateInfo };
};

struct Decoded_vkDestroyVideoSessionParametersKHR : DecodedCommandBase<args::DestroyVideoSessionParametersKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& videoSessionParameters{ args.videoSessionParameters };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCmdBeginVideoCodingKHR : DecodedCommandBase<args::CmdBeginVideoCodingKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkVideoBeginCodingInfoKHR>* pBeginInfo{ &args.pBeginInfo };
};

struct Decoded_vkCmdEndVideoCodingKHR : DecodedCommandBase<args::CmdEndVideoCodingKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkVideoEndCodingInfoKHR>* pEndCodingInfo{ &args.pEndCodingInfo };
};

struct Decoded_vkCmdControlVideoCodingKHR : DecodedCommandBase<args::CmdControlVideoCodingKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkVideoCodingControlInfoKHR>* pCodingControlInfo{ &args.pCodingControlInfo };
};

struct Decoded_vkCmdDecodeVideoKHR : DecodedCommandBase<args::CmdDecodeVideoKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkVideoDecodeInfoKHR>* pDecodeInfo{ &args.pDecodeInfo };
};

struct Decoded_vkCmdBeginRenderingKHR : DecodedCommandBase<args::CmdBeginRenderingKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderingInfo>* pRenderingInfo{ &args.pRenderingInfo };
};

struct Decoded_vkCmdEndRenderingKHR : DecodedCommandBase<args::CmdEndRenderingKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkGetPhysicalDeviceFeatures2KHR : DecodedCommandBase<args::GetPhysicalDeviceFeatures2KHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures2>* pFeatures{ &args.pFeatures };
};

struct Decoded_vkGetPhysicalDeviceProperties2KHR : DecodedCommandBase<args::GetPhysicalDeviceProperties2KHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties2>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceFormatProperties2KHR : DecodedCommandBase<args::GetPhysicalDeviceFormatProperties2KHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkFormatProperties2>* pFormatProperties{ &args.pFormatProperties };
};

struct Decoded_vkGetPhysicalDeviceImageFormatProperties2KHR : DecodedCommandBase<args::GetPhysicalDeviceImageFormatProperties2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceImageFormatInfo2>* pImageFormatInfo{ &args.pImageFormatInfo };
    StructPointerDecoder<Decoded_VkImageFormatProperties2>* pImageFormatProperties{ &args.pImageFormatProperties };
};

struct Decoded_vkGetPhysicalDeviceQueueFamilyProperties2KHR : DecodedCommandBase<args::GetPhysicalDeviceQueueFamilyProperties2KHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pQueueFamilyPropertyCount{ args.pQueueFamilyPropertyCount };
    StructPointerDecoder<Decoded_VkQueueFamilyProperties2>* pQueueFamilyProperties{ &args.pQueueFamilyProperties };
};

struct Decoded_vkGetPhysicalDeviceMemoryProperties2KHR : DecodedCommandBase<args::GetPhysicalDeviceMemoryProperties2KHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties2>* pMemoryProperties{ &args.pMemoryProperties };
};

struct Decoded_vkGetPhysicalDeviceSparseImageFormatProperties2KHR : DecodedCommandBase<args::GetPhysicalDeviceSparseImageFormatProperties2KHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceSparseImageFormatInfo2>* pFormatInfo{ &args.pFormatInfo };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties2>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetDeviceGroupPeerMemoryFeaturesKHR : DecodedCommandBase<args::GetDeviceGroupPeerMemoryFeaturesKHR>
{
    format::HandleId& device{ args.device };
    PointerDecoder<VkPeerMemoryFeatureFlags>& pPeerMemoryFeatures{ args.pPeerMemoryFeatures };
};

struct Decoded_vkCmdSetDeviceMaskKHR : DecodedCommandBase<args::CmdSetDeviceMaskKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDispatchBaseKHR : DecodedCommandBase<args::CmdDispatchBaseKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkTrimCommandPoolKHR : DecodedCommandBase<args::TrimCommandPoolKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& commandPool{ args.commandPool };
};

struct Decoded_vkEnumeratePhysicalDeviceGroupsKHR : DecodedCommandBase<args::EnumeratePhysicalDeviceGroupsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    PointerDecoder<uint32_t>& pPhysicalDeviceGroupCount{ args.pPhysicalDeviceGroupCount };
    StructPointerDecoder<Decoded_VkPhysicalDeviceGroupProperties>* pPhysicalDeviceGroupProperties{ &args.pPhysicalDeviceGroupProperties };
};

struct Decoded_vkGetPhysicalDeviceExternalBufferPropertiesKHR : DecodedCommandBase<args::GetPhysicalDeviceExternalBufferPropertiesKHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalBufferInfo>* pExternalBufferInfo{ &args.pExternalBufferInfo };
    StructPointerDecoder<Decoded_VkExternalBufferProperties>* pExternalBufferProperties{ &args.pExternalBufferProperties };
};

struct Decoded_vkGetMemoryWin32HandleKHR : DecodedCommandBase<args::GetMemoryWin32HandleKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryGetWin32HandleInfoKHR>* pGetWin32HandleInfo{ &args.pGetWin32HandleInfo };
    PointerDecoder<uint64_t, void*>& pHandle{ args.pHandle };
};

struct Decoded_vkGetMemoryWin32HandlePropertiesKHR : DecodedCommandBase<args::GetMemoryWin32HandlePropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    uint64_t& handle{ args.handle };
    StructPointerDecoder<Decoded_VkMemoryWin32HandlePropertiesKHR>* pMemoryWin32HandleProperties{ &args.pMemoryWin32HandleProperties };
};

struct Decoded_vkGetMemoryFdKHR : DecodedCommandBase<args::GetMemoryFdKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryGetFdInfoKHR>* pGetFdInfo{ &args.pGetFdInfo };
    PointerDecoder<int>& pFd{ args.pFd };
};

struct Decoded_vkGetMemoryFdPropertiesKHR : DecodedCommandBase<args::GetMemoryFdPropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryFdPropertiesKHR>* pMemoryFdProperties{ &args.pMemoryFdProperties };
};

struct Decoded_vkGetPhysicalDeviceExternalSemaphorePropertiesKHR : DecodedCommandBase<args::GetPhysicalDeviceExternalSemaphorePropertiesKHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalSemaphoreInfo>* pExternalSemaphoreInfo{ &args.pExternalSemaphoreInfo };
    StructPointerDecoder<Decoded_VkExternalSemaphoreProperties>* pExternalSemaphoreProperties{ &args.pExternalSemaphoreProperties };
};

struct Decoded_vkImportSemaphoreWin32HandleKHR : DecodedCommandBase<args::ImportSemaphoreWin32HandleKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImportSemaphoreWin32HandleInfoKHR>* pImportSemaphoreWin32HandleInfo{ &args.pImportSemaphoreWin32HandleInfo };
};

struct Decoded_vkGetSemaphoreWin32HandleKHR : DecodedCommandBase<args::GetSemaphoreWin32HandleKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSemaphoreGetWin32HandleInfoKHR>* pGetWin32HandleInfo{ &args.pGetWin32HandleInfo };
    PointerDecoder<uint64_t, void*>& pHandle{ args.pHandle };
};

struct Decoded_vkImportSemaphoreFdKHR : DecodedCommandBase<args::ImportSemaphoreFdKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImportSemaphoreFdInfoKHR>* pImportSemaphoreFdInfo{ &args.pImportSemaphoreFdInfo };
};

struct Decoded_vkGetSemaphoreFdKHR : DecodedCommandBase<args::GetSemaphoreFdKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSemaphoreGetFdInfoKHR>* pGetFdInfo{ &args.pGetFdInfo };
    PointerDecoder<int>& pFd{ args.pFd };
};

struct Decoded_vkCmdPushDescriptorSetKHR : DecodedCommandBase<args::CmdPushDescriptorSetKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& layout{ args.layout };
    StructPointerDecoder<Decoded_VkWriteDescriptorSet>* pDescriptorWrites{ &args.pDescriptorWrites };
};

struct Decoded_vkCreateDescriptorUpdateTemplateKHR : DecodedCommandBase<args::CreateDescriptorUpdateTemplateKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDescriptorUpdateTemplate>& pDescriptorUpdateTemplate{ args.pDescriptorUpdateTemplate };
};

struct Decoded_vkDestroyDescriptorUpdateTemplateKHR : DecodedCommandBase<args::DestroyDescriptorUpdateTemplateKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& descriptorUpdateTemplate{ args.descriptorUpdateTemplate };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateRenderPass2KHR : DecodedCommandBase<args::CreateRenderPass2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo2>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkRenderPass>& pRenderPass{ args.pRenderPass };
};

struct Decoded_vkCmdBeginRenderPass2KHR : DecodedCommandBase<args::CmdBeginRenderPass2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* pRenderPassBegin{ &args.pRenderPassBegin };
    StructPointerDecoder<Decoded_VkSubpassBeginInfo>* pSubpassBeginInfo{ &args.pSubpassBeginInfo };
};

struct Decoded_vkCmdNextSubpass2KHR : DecodedCommandBase<args::CmdNextSubpass2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkSubpassBeginInfo>* pSubpassBeginInfo{ &args.pSubpassBeginInfo };
    StructPointerDecoder<Decoded_VkSubpassEndInfo>* pSubpassEndInfo{ &args.pSubpassEndInfo };
};

struct Decoded_vkCmdEndRenderPass2KHR : DecodedCommandBase<args::CmdEndRenderPass2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkSubpassEndInfo>* pSubpassEndInfo{ &args.pSubpassEndInfo };
};

struct Decoded_vkGetSwapchainStatusKHR : DecodedCommandBase<args::GetSwapchainStatusKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
};

struct Decoded_vkGetPhysicalDeviceExternalFencePropertiesKHR : DecodedCommandBase<args::GetPhysicalDeviceExternalFencePropertiesKHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalFenceInfo>* pExternalFenceInfo{ &args.pExternalFenceInfo };
    StructPointerDecoder<Decoded_VkExternalFenceProperties>* pExternalFenceProperties{ &args.pExternalFenceProperties };
};

struct Decoded_vkImportFenceWin32HandleKHR : DecodedCommandBase<args::ImportFenceWin32HandleKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImportFenceWin32HandleInfoKHR>* pImportFenceWin32HandleInfo{ &args.pImportFenceWin32HandleInfo };
};

struct Decoded_vkGetFenceWin32HandleKHR : DecodedCommandBase<args::GetFenceWin32HandleKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkFenceGetWin32HandleInfoKHR>* pGetWin32HandleInfo{ &args.pGetWin32HandleInfo };
    PointerDecoder<uint64_t, void*>& pHandle{ args.pHandle };
};

struct Decoded_vkImportFenceFdKHR : DecodedCommandBase<args::ImportFenceFdKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImportFenceFdInfoKHR>* pImportFenceFdInfo{ &args.pImportFenceFdInfo };
};

struct Decoded_vkGetFenceFdKHR : DecodedCommandBase<args::GetFenceFdKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkFenceGetFdInfoKHR>* pGetFdInfo{ &args.pGetFdInfo };
    PointerDecoder<int>& pFd{ args.pFd };
};

struct Decoded_vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR : DecodedCommandBase<args::EnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pCounterCount{ args.pCounterCount };
    StructPointerDecoder<Decoded_VkPerformanceCounterKHR>* pCounters{ &args.pCounters };
    StructPointerDecoder<Decoded_VkPerformanceCounterDescriptionKHR>* pCounterDescriptions{ &args.pCounterDescriptions };
};

struct Decoded_vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR : DecodedCommandBase<args::GetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkQueryPoolPerformanceCreateInfoKHR>* pPerformanceQueryCreateInfo{ &args.pPerformanceQueryCreateInfo };
    PointerDecoder<uint32_t>& pNumPasses{ args.pNumPasses };
};

struct Decoded_vkAcquireProfilingLockKHR : DecodedCommandBase<args::AcquireProfilingLockKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAcquireProfilingLockInfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkReleaseProfilingLockKHR : DecodedCommandBase<args::ReleaseProfilingLockKHR>
{
    format::HandleId& device{ args.device };
};

struct Decoded_vkGetPhysicalDeviceSurfaceCapabilities2KHR : DecodedCommandBase<args::GetPhysicalDeviceSurfaceCapabilities2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR>* pSurfaceInfo{ &args.pSurfaceInfo };
    StructPointerDecoder<Decoded_VkSurfaceCapabilities2KHR>* pSurfaceCapabilities{ &args.pSurfaceCapabilities };
};

struct Decoded_vkGetPhysicalDeviceSurfaceFormats2KHR : DecodedCommandBase<args::GetPhysicalDeviceSurfaceFormats2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR>* pSurfaceInfo{ &args.pSurfaceInfo };
    PointerDecoder<uint32_t>& pSurfaceFormatCount{ args.pSurfaceFormatCount };
    StructPointerDecoder<Decoded_VkSurfaceFormat2KHR>* pSurfaceFormats{ &args.pSurfaceFormats };
};

struct Decoded_vkGetPhysicalDeviceDisplayProperties2KHR : DecodedCommandBase<args::GetPhysicalDeviceDisplayProperties2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkDisplayProperties2KHR>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceDisplayPlaneProperties2KHR : DecodedCommandBase<args::GetPhysicalDeviceDisplayPlaneProperties2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkDisplayPlaneProperties2KHR>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetDisplayModeProperties2KHR : DecodedCommandBase<args::GetDisplayModeProperties2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& display{ args.display };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkDisplayModeProperties2KHR>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetDisplayPlaneCapabilities2KHR : DecodedCommandBase<args::GetDisplayPlaneCapabilities2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkDisplayPlaneInfo2KHR>* pDisplayPlaneInfo{ &args.pDisplayPlaneInfo };
    StructPointerDecoder<Decoded_VkDisplayPlaneCapabilities2KHR>* pCapabilities{ &args.pCapabilities };
};

struct Decoded_vkGetImageMemoryRequirements2KHR : DecodedCommandBase<args::GetImageMemoryRequirements2KHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImageMemoryRequirementsInfo2>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetBufferMemoryRequirements2KHR : DecodedCommandBase<args::GetBufferMemoryRequirements2KHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferMemoryRequirementsInfo2>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetImageSparseMemoryRequirements2KHR : DecodedCommandBase<args::GetImageSparseMemoryRequirements2KHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImageSparseMemoryRequirementsInfo2>* pInfo{ &args.pInfo };
    PointerDecoder<uint32_t>& pSparseMemoryRequirementCount{ args.pSparseMemoryRequirementCount };
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2>* pSparseMemoryRequirements{ &args.pSparseMemoryRequirements };
};

struct Decoded_vkCreateSamplerYcbcrConversionKHR : DecodedCommandBase<args::CreateSamplerYcbcrConversionKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSamplerYcbcrConversion>& pYcbcrConversion{ args.pYcbcrConversion };
};

struct Decoded_vkDestroySamplerYcbcrConversionKHR : DecodedCommandBase<args::DestroySamplerYcbcrConversionKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& ycbcrConversion{ args.ycbcrConversion };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkBindBufferMemory2KHR : DecodedCommandBase<args::BindBufferMemory2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBindBufferMemoryInfo>* pBindInfos{ &args.pBindInfos };
};

struct Decoded_vkBindImageMemory2KHR : DecodedCommandBase<args::BindImageMemory2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBindImageMemoryInfo>* pBindInfos{ &args.pBindInfos };
};

struct Decoded_vkGetDescriptorSetLayoutSupportKHR : DecodedCommandBase<args::GetDescriptorSetLayoutSupportKHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutSupport>* pSupport{ &args.pSupport };
};

struct Decoded_vkCmdDrawIndirectCountKHR : DecodedCommandBase<args::CmdDrawIndirectCountKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& countBuffer{ args.countBuffer };
};

struct Decoded_vkCmdDrawIndexedIndirectCountKHR : DecodedCommandBase<args::CmdDrawIndexedIndirectCountKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& countBuffer{ args.countBuffer };
};

struct Decoded_vkGetSemaphoreCounterValueKHR : DecodedCommandBase<args::GetSemaphoreCounterValueKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& semaphore{ args.semaphore };
    PointerDecoder<uint64_t>& pValue{ args.pValue };
};

struct Decoded_vkWaitSemaphoresKHR : DecodedCommandBase<args::WaitSemaphoresKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSemaphoreWaitInfo>* pWaitInfo{ &args.pWaitInfo };
};

struct Decoded_vkSignalSemaphoreKHR : DecodedCommandBase<args::SignalSemaphoreKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSemaphoreSignalInfo>* pSignalInfo{ &args.pSignalInfo };
};

struct Decoded_vkGetPhysicalDeviceFragmentShadingRatesKHR : DecodedCommandBase<args::GetPhysicalDeviceFragmentShadingRatesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pFragmentShadingRateCount{ args.pFragmentShadingRateCount };
    StructPointerDecoder<Decoded_VkPhysicalDeviceFragmentShadingRateKHR>* pFragmentShadingRates{ &args.pFragmentShadingRates };
};

struct Decoded_vkCmdSetFragmentShadingRateKHR : DecodedCommandBase<args::CmdSetFragmentShadingRateKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkExtent2D>* pFragmentSize{ &args.pFragmentSize };
    PointerDecoder<VkFragmentShadingRateCombinerOpKHR>& combinerOps{ args.combinerOps };
};

struct Decoded_vkCmdSetRenderingAttachmentLocationsKHR : DecodedCommandBase<args::CmdSetRenderingAttachmentLocationsKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderingAttachmentLocationInfo>* pLocationInfo{ &args.pLocationInfo };
};

struct Decoded_vkCmdSetRenderingInputAttachmentIndicesKHR : DecodedCommandBase<args::CmdSetRenderingInputAttachmentIndicesKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderingInputAttachmentIndexInfo>* pInputAttachmentIndexInfo{ &args.pInputAttachmentIndexInfo };
};

struct Decoded_vkWaitForPresentKHR : DecodedCommandBase<args::WaitForPresentKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
};

struct Decoded_vkGetBufferDeviceAddressKHR : DecodedCommandBase<args::GetBufferDeviceAddressKHR>
{
    VkDeviceAddress& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetBufferOpaqueCaptureAddressKHR : DecodedCommandBase<args::GetBufferOpaqueCaptureAddressKHR>
{
    uint64_t& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetDeviceMemoryOpaqueCaptureAddressKHR : DecodedCommandBase<args::GetDeviceMemoryOpaqueCaptureAddressKHR>
{
    uint64_t& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo>* pInfo{ &args.pInfo };
};

struct Decoded_vkCreateDeferredOperationKHR : DecodedCommandBase<args::CreateDeferredOperationKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDeferredOperationKHR>& pDeferredOperation{ args.pDeferredOperation };
};

struct Decoded_vkDestroyDeferredOperationKHR : DecodedCommandBase<args::DestroyDeferredOperationKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& operation{ args.operation };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetDeferredOperationMaxConcurrencyKHR : DecodedCommandBase<args::GetDeferredOperationMaxConcurrencyKHR>
{
    uint32_t& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& operation{ args.operation };
};

struct Decoded_vkGetDeferredOperationResultKHR : DecodedCommandBase<args::GetDeferredOperationResultKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& operation{ args.operation };
};

struct Decoded_vkDeferredOperationJoinKHR : DecodedCommandBase<args::DeferredOperationJoinKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& operation{ args.operation };
};

struct Decoded_vkGetPipelineExecutablePropertiesKHR : DecodedCommandBase<args::GetPipelineExecutablePropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineInfoKHR>* pPipelineInfo{ &args.pPipelineInfo };
    PointerDecoder<uint32_t>& pExecutableCount{ args.pExecutableCount };
    StructPointerDecoder<Decoded_VkPipelineExecutablePropertiesKHR>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPipelineExecutableStatisticsKHR : DecodedCommandBase<args::GetPipelineExecutableStatisticsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineExecutableInfoKHR>* pExecutableInfo{ &args.pExecutableInfo };
    PointerDecoder<uint32_t>& pStatisticCount{ args.pStatisticCount };
    StructPointerDecoder<Decoded_VkPipelineExecutableStatisticKHR>* pStatistics{ &args.pStatistics };
};

struct Decoded_vkGetPipelineExecutableInternalRepresentationsKHR : DecodedCommandBase<args::GetPipelineExecutableInternalRepresentationsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineExecutableInfoKHR>* pExecutableInfo{ &args.pExecutableInfo };
    PointerDecoder<uint32_t>& pInternalRepresentationCount{ args.pInternalRepresentationCount };
    StructPointerDecoder<Decoded_VkPipelineExecutableInternalRepresentationKHR>* pInternalRepresentations{ &args.pInternalRepresentations };
};

struct Decoded_vkMapMemory2KHR : DecodedCommandBase<args::MapMemory2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryMapInfo>* pMemoryMapInfo{ &args.pMemoryMapInfo };
    PointerDecoder<uint64_t, void*>& ppData{ args.ppData };
};

struct Decoded_vkUnmapMemory2KHR : DecodedCommandBase<args::UnmapMemory2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryUnmapInfo>* pMemoryUnmapInfo{ &args.pMemoryUnmapInfo };
};

struct Decoded_vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR : DecodedCommandBase<args::GetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR>* pQualityLevelInfo{ &args.pQualityLevelInfo };
    StructPointerDecoder<Decoded_VkVideoEncodeQualityLevelPropertiesKHR>* pQualityLevelProperties{ &args.pQualityLevelProperties };
};

struct Decoded_vkGetEncodedVideoSessionParametersKHR : DecodedCommandBase<args::GetEncodedVideoSessionParametersKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkVideoEncodeSessionParametersGetInfoKHR>* pVideoSessionParametersInfo{ &args.pVideoSessionParametersInfo };
    StructPointerDecoder<Decoded_VkVideoEncodeSessionParametersFeedbackInfoKHR>* pFeedbackInfo{ &args.pFeedbackInfo };
    PointerDecoder<size_t>& pDataSize{ args.pDataSize };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdEncodeVideoKHR : DecodedCommandBase<args::CmdEncodeVideoKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkVideoEncodeInfoKHR>* pEncodeInfo{ &args.pEncodeInfo };
};

struct Decoded_vkCmdSetEvent2KHR : DecodedCommandBase<args::CmdSetEvent2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& event{ args.event };
    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo{ &args.pDependencyInfo };
};

struct Decoded_vkCmdResetEvent2KHR : DecodedCommandBase<args::CmdResetEvent2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& event{ args.event };
};

struct Decoded_vkCmdWaitEvents2KHR : DecodedCommandBase<args::CmdWaitEvents2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkEvent>& pEvents{ args.pEvents };
    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfos{ &args.pDependencyInfos };
};

struct Decoded_vkCmdPipelineBarrier2KHR : DecodedCommandBase<args::CmdPipelineBarrier2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo{ &args.pDependencyInfo };
};

struct Decoded_vkCmdWriteTimestamp2KHR : DecodedCommandBase<args::CmdWriteTimestamp2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkQueueSubmit2KHR : DecodedCommandBase<args::QueueSubmit2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkSubmitInfo2>* pSubmits{ &args.pSubmits };
    format::HandleId& fence{ args.fence };
};

struct Decoded_vkCmdBindIndexBuffer3KHR : DecodedCommandBase<args::CmdBindIndexBuffer3KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindIndexBuffer3InfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdBindVertexBuffers3KHR : DecodedCommandBase<args::CmdBindVertexBuffers3KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindVertexBuffer3InfoKHR>* pBindingInfos{ &args.pBindingInfos };
};

struct Decoded_vkCmdDrawIndirect2KHR : DecodedCommandBase<args::CmdDrawIndirect2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdDrawIndexedIndirect2KHR : DecodedCommandBase<args::CmdDrawIndexedIndirect2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdDispatchIndirect2KHR : DecodedCommandBase<args::CmdDispatchIndirect2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDispatchIndirect2InfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdCopyMemoryKHR : DecodedCommandBase<args::CmdCopyMemoryKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryInfoKHR>* pCopyMemoryInfo{ &args.pCopyMemoryInfo };
};

struct Decoded_vkCmdCopyMemoryToImageKHR : DecodedCommandBase<args::CmdCopyMemoryToImageKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryImageInfoKHR>* pCopyMemoryInfo{ &args.pCopyMemoryInfo };
};

struct Decoded_vkCmdCopyImageToMemoryKHR : DecodedCommandBase<args::CmdCopyImageToMemoryKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryImageInfoKHR>* pCopyMemoryInfo{ &args.pCopyMemoryInfo };
};

struct Decoded_vkCmdUpdateMemoryKHR : DecodedCommandBase<args::CmdUpdateMemoryKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDeviceAddressRangeKHR>* pDstRange{ &args.pDstRange };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdFillMemoryKHR : DecodedCommandBase<args::CmdFillMemoryKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDeviceAddressRangeKHR>* pDstRange{ &args.pDstRange };
};

struct Decoded_vkCmdCopyQueryPoolResultsToMemoryKHR : DecodedCommandBase<args::CmdCopyQueryPoolResultsToMemoryKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRangeKHR>* pDstRange{ &args.pDstRange };
};

struct Decoded_vkCmdDrawIndirectCount2KHR : DecodedCommandBase<args::CmdDrawIndirectCount2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdDrawIndexedIndirectCount2KHR : DecodedCommandBase<args::CmdDrawIndexedIndirectCount2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdBeginConditionalRendering2EXT : DecodedCommandBase<args::CmdBeginConditionalRendering2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkConditionalRenderingBeginInfo2EXT>* pConditionalRenderingBegin{ &args.pConditionalRenderingBegin };
};

struct Decoded_vkCmdBindTransformFeedbackBuffers2EXT : DecodedCommandBase<args::CmdBindTransformFeedbackBuffers2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT>* pBindingInfos{ &args.pBindingInfos };
};

struct Decoded_vkCmdBeginTransformFeedback2EXT : DecodedCommandBase<args::CmdBeginTransformFeedback2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT>* pCounterInfos{ &args.pCounterInfos };
};

struct Decoded_vkCmdEndTransformFeedback2EXT : DecodedCommandBase<args::CmdEndTransformFeedback2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT>* pCounterInfos{ &args.pCounterInfos };
};

struct Decoded_vkCmdDrawIndirectByteCount2EXT : DecodedCommandBase<args::CmdDrawIndirectByteCount2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT>* pCounterInfo{ &args.pCounterInfo };
};

struct Decoded_vkCmdDrawMeshTasksIndirect2EXT : DecodedCommandBase<args::CmdDrawMeshTasksIndirect2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdDrawMeshTasksIndirectCount2EXT : DecodedCommandBase<args::CmdDrawMeshTasksIndirectCount2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdWriteMarkerToMemoryAMD : DecodedCommandBase<args::CmdWriteMarkerToMemoryAMD>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkMemoryMarkerInfoAMD>* pInfo{ &args.pInfo };
};

struct Decoded_vkCreateAccelerationStructure2KHR : DecodedCommandBase<args::CreateAccelerationStructure2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfo2KHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkAccelerationStructureKHR>& pAccelerationStructure{ args.pAccelerationStructure };
};

struct Decoded_vkCmdCopyBuffer2KHR : DecodedCommandBase<args::CmdCopyBuffer2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyBufferInfo2>* pCopyBufferInfo{ &args.pCopyBufferInfo };
};

struct Decoded_vkCmdCopyImage2KHR : DecodedCommandBase<args::CmdCopyImage2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyImageInfo2>* pCopyImageInfo{ &args.pCopyImageInfo };
};

struct Decoded_vkCmdCopyBufferToImage2KHR : DecodedCommandBase<args::CmdCopyBufferToImage2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2>* pCopyBufferToImageInfo{ &args.pCopyBufferToImageInfo };
};

struct Decoded_vkCmdCopyImageToBuffer2KHR : DecodedCommandBase<args::CmdCopyImageToBuffer2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2>* pCopyImageToBufferInfo{ &args.pCopyImageToBufferInfo };
};

struct Decoded_vkCmdBlitImage2KHR : DecodedCommandBase<args::CmdBlitImage2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBlitImageInfo2>* pBlitImageInfo{ &args.pBlitImageInfo };
};

struct Decoded_vkCmdResolveImage2KHR : DecodedCommandBase<args::CmdResolveImage2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkResolveImageInfo2>* pResolveImageInfo{ &args.pResolveImageInfo };
};

struct Decoded_vkCmdTraceRaysIndirect2KHR : DecodedCommandBase<args::CmdTraceRaysIndirect2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkGetDeviceBufferMemoryRequirementsKHR : DecodedCommandBase<args::GetDeviceBufferMemoryRequirementsKHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceBufferMemoryRequirements>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetDeviceImageMemoryRequirementsKHR : DecodedCommandBase<args::GetDeviceImageMemoryRequirementsKHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkGetDeviceImageSparseMemoryRequirementsKHR : DecodedCommandBase<args::GetDeviceImageSparseMemoryRequirementsKHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements>* pInfo{ &args.pInfo };
    PointerDecoder<uint32_t>& pSparseMemoryRequirementCount{ args.pSparseMemoryRequirementCount };
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2>* pSparseMemoryRequirements{ &args.pSparseMemoryRequirements };
};

struct Decoded_vkCmdBindIndexBuffer2KHR : DecodedCommandBase<args::CmdBindIndexBuffer2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkGetRenderingAreaGranularityKHR : DecodedCommandBase<args::GetRenderingAreaGranularityKHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkRenderingAreaInfo>* pRenderingAreaInfo{ &args.pRenderingAreaInfo };
    StructPointerDecoder<Decoded_VkExtent2D>* pGranularity{ &args.pGranularity };
};

struct Decoded_vkGetDeviceImageSubresourceLayoutKHR : DecodedCommandBase<args::GetDeviceImageSubresourceLayoutKHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceImageSubresourceInfo>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkSubresourceLayout2>* pLayout{ &args.pLayout };
};

struct Decoded_vkGetImageSubresourceLayout2KHR : DecodedCommandBase<args::GetImageSubresourceLayout2KHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkImageSubresource2>* pSubresource{ &args.pSubresource };
    StructPointerDecoder<Decoded_VkSubresourceLayout2>* pLayout{ &args.pLayout };
};

struct Decoded_vkWaitForPresent2KHR : DecodedCommandBase<args::WaitForPresent2KHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkPresentWait2InfoKHR>* pPresentWait2Info{ &args.pPresentWait2Info };
};

struct Decoded_vkCreatePipelineBinariesKHR : DecodedCommandBase<args::CreatePipelineBinariesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineBinaryCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    StructPointerDecoder<Decoded_VkPipelineBinaryHandlesInfoKHR>* pBinaries{ &args.pBinaries };
};

struct Decoded_vkDestroyPipelineBinaryKHR : DecodedCommandBase<args::DestroyPipelineBinaryKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& pipelineBinary{ args.pipelineBinary };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetPipelineKeyKHR : DecodedCommandBase<args::GetPipelineKeyKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineCreateInfoKHR>* pPipelineCreateInfo{ &args.pPipelineCreateInfo };
    StructPointerDecoder<Decoded_VkPipelineBinaryKeyKHR>* pPipelineKey{ &args.pPipelineKey };
};

struct Decoded_vkGetPipelineBinaryDataKHR : DecodedCommandBase<args::GetPipelineBinaryDataKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineBinaryDataInfoKHR>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkPipelineBinaryKeyKHR>* pPipelineBinaryKey{ &args.pPipelineBinaryKey };
    PointerDecoder<size_t>& pPipelineBinaryDataSize{ args.pPipelineBinaryDataSize };
    PointerDecoder<uint8_t>& pPipelineBinaryData{ args.pPipelineBinaryData };
};

struct Decoded_vkReleaseCapturedPipelineDataKHR : DecodedCommandBase<args::ReleaseCapturedPipelineDataKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkReleaseCapturedPipelineDataInfoKHR>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkReleaseSwapchainImagesKHR : DecodedCommandBase<args::ReleaseSwapchainImagesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkReleaseSwapchainImagesInfoKHR>* pReleaseInfo{ &args.pReleaseInfo };
};

struct Decoded_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR : DecodedCommandBase<args::GetPhysicalDeviceCooperativeMatrixPropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkCooperativeMatrixPropertiesKHR>* pProperties{ &args.pProperties };
};

struct Decoded_vkCmdSetLineStippleKHR : DecodedCommandBase<args::CmdSetLineStippleKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR : DecodedCommandBase<args::GetPhysicalDeviceCalibrateableTimeDomainsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pTimeDomainCount{ args.pTimeDomainCount };
    PointerDecoder<VkTimeDomainKHR>& pTimeDomains{ args.pTimeDomains };
};

struct Decoded_vkGetCalibratedTimestampsKHR : DecodedCommandBase<args::GetCalibratedTimestampsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCalibratedTimestampInfoKHR>* pTimestampInfos{ &args.pTimestampInfos };
    PointerDecoder<uint64_t>& pTimestamps{ args.pTimestamps };
    PointerDecoder<uint64_t>& pMaxDeviation{ args.pMaxDeviation };
};

struct Decoded_vkCmdBindDescriptorSets2KHR : DecodedCommandBase<args::CmdBindDescriptorSets2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo>* pBindDescriptorSetsInfo{ &args.pBindDescriptorSetsInfo };
};

struct Decoded_vkCmdPushConstants2KHR : DecodedCommandBase<args::CmdPushConstants2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPushConstantsInfo>* pPushConstantsInfo{ &args.pPushConstantsInfo };
};

struct Decoded_vkCmdPushDescriptorSet2KHR : DecodedCommandBase<args::CmdPushDescriptorSet2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPushDescriptorSetInfo>* pPushDescriptorSetInfo{ &args.pPushDescriptorSetInfo };
};

struct Decoded_vkCmdSetDescriptorBufferOffsets2EXT : DecodedCommandBase<args::CmdSetDescriptorBufferOffsets2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkSetDescriptorBufferOffsetsInfoEXT>* pSetDescriptorBufferOffsetsInfo{ &args.pSetDescriptorBufferOffsetsInfo };
};

struct Decoded_vkCmdBindDescriptorBufferEmbeddedSamplers2EXT : DecodedCommandBase<args::CmdBindDescriptorBufferEmbeddedSamplers2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindDescriptorBufferEmbeddedSamplersInfoEXT>* pBindDescriptorBufferEmbeddedSamplersInfo{ &args.pBindDescriptorBufferEmbeddedSamplersInfo };
};

struct Decoded_vkCmdCopyMemoryIndirectKHR : DecodedCommandBase<args::CmdCopyMemoryIndirectKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyMemoryIndirectInfoKHR>* pCopyMemoryIndirectInfo{ &args.pCopyMemoryIndirectInfo };
};

struct Decoded_vkCmdCopyMemoryToImageIndirectKHR : DecodedCommandBase<args::CmdCopyMemoryToImageIndirectKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyMemoryToImageIndirectInfoKHR>* pCopyMemoryToImageIndirectInfo{ &args.pCopyMemoryToImageIndirectInfo };
};

struct Decoded_vkGetDeviceFaultReportsKHR : DecodedCommandBase<args::GetDeviceFaultReportsKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    PointerDecoder<uint32_t>& pFaultCounts{ args.pFaultCounts };
    StructPointerDecoder<Decoded_VkDeviceFaultInfoKHR>* pFaultInfo{ &args.pFaultInfo };
};

struct Decoded_vkGetDeviceFaultDebugInfoKHR : DecodedCommandBase<args::GetDeviceFaultDebugInfoKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceFaultDebugInfoKHR>* pDebugInfo{ &args.pDebugInfo };
};

struct Decoded_vkCmdEndRendering2KHR : DecodedCommandBase<args::CmdEndRendering2KHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderingEndInfoKHR>* pRenderingEndInfo{ &args.pRenderingEndInfo };
};

struct Decoded_vkFrameBoundaryANDROID : DecodedCommandBase<args::FrameBoundaryANDROID>
{
    format::HandleId& device{ args.device };
    format::HandleId& semaphore{ args.semaphore };
    format::HandleId& image{ args.image };
};

struct Decoded_vkCreateDebugReportCallbackEXT : DecodedCommandBase<args::CreateDebugReportCallbackEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkDebugReportCallbackCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDebugReportCallbackEXT>& pCallback{ args.pCallback };
};

struct Decoded_vkDestroyDebugReportCallbackEXT : DecodedCommandBase<args::DestroyDebugReportCallbackEXT>
{
    format::HandleId& instance{ args.instance };
    format::HandleId& callback{ args.callback };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkDebugReportMessageEXT : DecodedCommandBase<args::DebugReportMessageEXT>
{
    format::HandleId& instance{ args.instance };
    uint64_t& object{ args.object };
    StringDecoder& pLayerPrefix{ args.pLayerPrefix };
    StringDecoder& pMessage{ args.pMessage };
};

struct Decoded_vkDebugMarkerSetObjectTagEXT : DecodedCommandBase<args::DebugMarkerSetObjectTagEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDebugMarkerObjectTagInfoEXT>* pTagInfo{ &args.pTagInfo };
};

struct Decoded_vkDebugMarkerSetObjectNameEXT : DecodedCommandBase<args::DebugMarkerSetObjectNameEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDebugMarkerObjectNameInfoEXT>* pNameInfo{ &args.pNameInfo };
};

struct Decoded_vkCmdDebugMarkerBeginEXT : DecodedCommandBase<args::CmdDebugMarkerBeginEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDebugMarkerMarkerInfoEXT>* pMarkerInfo{ &args.pMarkerInfo };
};

struct Decoded_vkCmdDebugMarkerEndEXT : DecodedCommandBase<args::CmdDebugMarkerEndEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDebugMarkerInsertEXT : DecodedCommandBase<args::CmdDebugMarkerInsertEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDebugMarkerMarkerInfoEXT>* pMarkerInfo{ &args.pMarkerInfo };
};

struct Decoded_vkCmdBindTransformFeedbackBuffersEXT : DecodedCommandBase<args::CmdBindTransformFeedbackBuffersEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkBuffer>& pBuffers{ args.pBuffers };
    PointerDecoder<VkDeviceSize>& pOffsets{ args.pOffsets };
    PointerDecoder<VkDeviceSize>& pSizes{ args.pSizes };
};

struct Decoded_vkCmdBeginTransformFeedbackEXT : DecodedCommandBase<args::CmdBeginTransformFeedbackEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkBuffer>& pCounterBuffers{ args.pCounterBuffers };
    PointerDecoder<VkDeviceSize>& pCounterBufferOffsets{ args.pCounterBufferOffsets };
};

struct Decoded_vkCmdEndTransformFeedbackEXT : DecodedCommandBase<args::CmdEndTransformFeedbackEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkBuffer>& pCounterBuffers{ args.pCounterBuffers };
    PointerDecoder<VkDeviceSize>& pCounterBufferOffsets{ args.pCounterBufferOffsets };
};

struct Decoded_vkCmdBeginQueryIndexedEXT : DecodedCommandBase<args::CmdBeginQueryIndexedEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkCmdEndQueryIndexedEXT : DecodedCommandBase<args::CmdEndQueryIndexedEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkCmdDrawIndirectByteCountEXT : DecodedCommandBase<args::CmdDrawIndirectByteCountEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& counterBuffer{ args.counterBuffer };
};

struct Decoded_vkGetImageViewHandleNVX : DecodedCommandBase<args::GetImageViewHandleNVX>
{
    uint32_t& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImageViewHandleInfoNVX>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetImageViewHandle64NVX : DecodedCommandBase<args::GetImageViewHandle64NVX>
{
    uint64_t& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImageViewHandleInfoNVX>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetImageViewAddressNVX : DecodedCommandBase<args::GetImageViewAddressNVX>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& imageView{ args.imageView };
    StructPointerDecoder<Decoded_VkImageViewAddressPropertiesNVX>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetDeviceCombinedImageSamplerIndexNVX : DecodedCommandBase<args::GetDeviceCombinedImageSamplerIndexNVX>
{
    uint64_t& decoded_result{ args.result };
    format::HandleId& device{ args.device };
};

struct Decoded_vkCmdDrawIndirectCountAMD : DecodedCommandBase<args::CmdDrawIndirectCountAMD>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& countBuffer{ args.countBuffer };
};

struct Decoded_vkCmdDrawIndexedIndirectCountAMD : DecodedCommandBase<args::CmdDrawIndexedIndirectCountAMD>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& countBuffer{ args.countBuffer };
};

struct Decoded_vkGetShaderInfoAMD : DecodedCommandBase<args::GetShaderInfoAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipeline{ args.pipeline };
    PointerDecoder<size_t>& pInfoSize{ args.pInfoSize };
    PointerDecoder<uint8_t>& pInfo{ args.pInfo };
};

struct Decoded_vkCreateStreamDescriptorSurfaceGGP : DecodedCommandBase<args::CreateStreamDescriptorSurfaceGGP>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkStreamDescriptorSurfaceCreateInfoGGP>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkGetPhysicalDeviceExternalImageFormatPropertiesNV : DecodedCommandBase<args::GetPhysicalDeviceExternalImageFormatPropertiesNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkExternalImageFormatPropertiesNV>* pExternalImageFormatProperties{ &args.pExternalImageFormatProperties };
};

struct Decoded_vkGetMemoryWin32HandleNV : DecodedCommandBase<args::GetMemoryWin32HandleNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& memory{ args.memory };
    PointerDecoder<uint64_t, void*>& pHandle{ args.pHandle };
};

struct Decoded_vkCreateViSurfaceNN : DecodedCommandBase<args::CreateViSurfaceNN>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkViSurfaceCreateInfoNN>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkCmdBeginConditionalRenderingEXT : DecodedCommandBase<args::CmdBeginConditionalRenderingEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkConditionalRenderingBeginInfoEXT>* pConditionalRenderingBegin{ &args.pConditionalRenderingBegin };
};

struct Decoded_vkCmdEndConditionalRenderingEXT : DecodedCommandBase<args::CmdEndConditionalRenderingEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetViewportWScalingNV : DecodedCommandBase<args::CmdSetViewportWScalingNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkViewportWScalingNV>* pViewportWScalings{ &args.pViewportWScalings };
};

struct Decoded_vkReleaseDisplayEXT : DecodedCommandBase<args::ReleaseDisplayEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& display{ args.display };
};

struct Decoded_vkAcquireXlibDisplayEXT : DecodedCommandBase<args::AcquireXlibDisplayEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    uint64_t& dpy{ args.dpy };
    format::HandleId& display{ args.display };
};

struct Decoded_vkGetRandROutputDisplayEXT : DecodedCommandBase<args::GetRandROutputDisplayEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    uint64_t& dpy{ args.dpy };
    HandlePointerDecoder<VkDisplayKHR>& pDisplay{ args.pDisplay };
};

struct Decoded_vkGetPhysicalDeviceSurfaceCapabilities2EXT : DecodedCommandBase<args::GetPhysicalDeviceSurfaceCapabilities2EXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& surface{ args.surface };
    StructPointerDecoder<Decoded_VkSurfaceCapabilities2EXT>* pSurfaceCapabilities{ &args.pSurfaceCapabilities };
};

struct Decoded_vkDisplayPowerControlEXT : DecodedCommandBase<args::DisplayPowerControlEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& display{ args.display };
    StructPointerDecoder<Decoded_VkDisplayPowerInfoEXT>* pDisplayPowerInfo{ &args.pDisplayPowerInfo };
};

struct Decoded_vkRegisterDeviceEventEXT : DecodedCommandBase<args::RegisterDeviceEventEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceEventInfoEXT>* pDeviceEventInfo{ &args.pDeviceEventInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkFence>& pFence{ args.pFence };
};

struct Decoded_vkRegisterDisplayEventEXT : DecodedCommandBase<args::RegisterDisplayEventEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& display{ args.display };
    StructPointerDecoder<Decoded_VkDisplayEventInfoEXT>* pDisplayEventInfo{ &args.pDisplayEventInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkFence>& pFence{ args.pFence };
};

struct Decoded_vkGetSwapchainCounterEXT : DecodedCommandBase<args::GetSwapchainCounterEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    PointerDecoder<uint64_t>& pCounterValue{ args.pCounterValue };
};

struct Decoded_vkGetRefreshCycleDurationGOOGLE : DecodedCommandBase<args::GetRefreshCycleDurationGOOGLE>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkRefreshCycleDurationGOOGLE>* pDisplayTimingProperties{ &args.pDisplayTimingProperties };
};

struct Decoded_vkGetPastPresentationTimingGOOGLE : DecodedCommandBase<args::GetPastPresentationTimingGOOGLE>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    PointerDecoder<uint32_t>& pPresentationTimingCount{ args.pPresentationTimingCount };
    StructPointerDecoder<Decoded_VkPastPresentationTimingGOOGLE>* pPresentationTimings{ &args.pPresentationTimings };
};

struct Decoded_vkCmdSetDiscardRectangleEXT : DecodedCommandBase<args::CmdSetDiscardRectangleEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRect2D>* pDiscardRectangles{ &args.pDiscardRectangles };
};

struct Decoded_vkCmdSetDiscardRectangleEnableEXT : DecodedCommandBase<args::CmdSetDiscardRectangleEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDiscardRectangleModeEXT : DecodedCommandBase<args::CmdSetDiscardRectangleModeEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkSetHdrMetadataEXT : DecodedCommandBase<args::SetHdrMetadataEXT>
{
    format::HandleId& device{ args.device };
    HandlePointerDecoder<VkSwapchainKHR>& pSwapchains{ args.pSwapchains };
    StructPointerDecoder<Decoded_VkHdrMetadataEXT>* pMetadata{ &args.pMetadata };
};

struct Decoded_vkCreateIOSSurfaceMVK : DecodedCommandBase<args::CreateIOSSurfaceMVK>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkIOSSurfaceCreateInfoMVK>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkCreateMacOSSurfaceMVK : DecodedCommandBase<args::CreateMacOSSurfaceMVK>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkMacOSSurfaceCreateInfoMVK>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkSetDebugUtilsObjectNameEXT : DecodedCommandBase<args::SetDebugUtilsObjectNameEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDebugUtilsObjectNameInfoEXT>* pNameInfo{ &args.pNameInfo };
};

struct Decoded_vkSetDebugUtilsObjectTagEXT : DecodedCommandBase<args::SetDebugUtilsObjectTagEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDebugUtilsObjectTagInfoEXT>* pTagInfo{ &args.pTagInfo };
};

struct Decoded_vkQueueBeginDebugUtilsLabelEXT : DecodedCommandBase<args::QueueBeginDebugUtilsLabelEXT>
{
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT>* pLabelInfo{ &args.pLabelInfo };
};

struct Decoded_vkQueueEndDebugUtilsLabelEXT : DecodedCommandBase<args::QueueEndDebugUtilsLabelEXT>
{
    format::HandleId& queue{ args.queue };
};

struct Decoded_vkQueueInsertDebugUtilsLabelEXT : DecodedCommandBase<args::QueueInsertDebugUtilsLabelEXT>
{
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT>* pLabelInfo{ &args.pLabelInfo };
};

struct Decoded_vkCmdBeginDebugUtilsLabelEXT : DecodedCommandBase<args::CmdBeginDebugUtilsLabelEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT>* pLabelInfo{ &args.pLabelInfo };
};

struct Decoded_vkCmdEndDebugUtilsLabelEXT : DecodedCommandBase<args::CmdEndDebugUtilsLabelEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdInsertDebugUtilsLabelEXT : DecodedCommandBase<args::CmdInsertDebugUtilsLabelEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT>* pLabelInfo{ &args.pLabelInfo };
};

struct Decoded_vkCreateDebugUtilsMessengerEXT : DecodedCommandBase<args::CreateDebugUtilsMessengerEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkDebugUtilsMessengerCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDebugUtilsMessengerEXT>& pMessenger{ args.pMessenger };
};

struct Decoded_vkDestroyDebugUtilsMessengerEXT : DecodedCommandBase<args::DestroyDebugUtilsMessengerEXT>
{
    format::HandleId& instance{ args.instance };
    format::HandleId& messenger{ args.messenger };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkSubmitDebugUtilsMessageEXT : DecodedCommandBase<args::SubmitDebugUtilsMessageEXT>
{
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkDebugUtilsMessengerCallbackDataEXT>* pCallbackData{ &args.pCallbackData };
};

struct Decoded_vkGetAndroidHardwareBufferPropertiesANDROID : DecodedCommandBase<args::GetAndroidHardwareBufferPropertiesANDROID>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    uint64_t& buffer{ args.buffer };
    StructPointerDecoder<Decoded_VkAndroidHardwareBufferPropertiesANDROID>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetMemoryAndroidHardwareBufferANDROID : DecodedCommandBase<args::GetMemoryAndroidHardwareBufferANDROID>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryGetAndroidHardwareBufferInfoANDROID>* pInfo{ &args.pInfo };
    PointerDecoder<uint64_t, void*>& pBuffer{ args.pBuffer };
};

struct Decoded_vkCreateGpaSessionAMD : DecodedCommandBase<args::CreateGpaSessionAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkGpaSessionCreateInfoAMD>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkGpaSessionAMD>& pGpaSession{ args.pGpaSession };
};

struct Decoded_vkDestroyGpaSessionAMD : DecodedCommandBase<args::DestroyGpaSessionAMD>
{
    format::HandleId& device{ args.device };
    format::HandleId& gpaSession{ args.gpaSession };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkSetGpaDeviceClockModeAMD : DecodedCommandBase<args::SetGpaDeviceClockModeAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkGpaDeviceClockModeInfoAMD>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetGpaDeviceClockInfoAMD : DecodedCommandBase<args::GetGpaDeviceClockInfoAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkGpaDeviceGetClockInfoAMD>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdBeginGpaSessionAMD : DecodedCommandBase<args::CmdBeginGpaSessionAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& gpaSession{ args.gpaSession };
};

struct Decoded_vkCmdEndGpaSessionAMD : DecodedCommandBase<args::CmdEndGpaSessionAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& gpaSession{ args.gpaSession };
};

struct Decoded_vkCmdBeginGpaSampleAMD : DecodedCommandBase<args::CmdBeginGpaSampleAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& gpaSession{ args.gpaSession };
    StructPointerDecoder<Decoded_VkGpaSampleBeginInfoAMD>* pGpaSampleBeginInfo{ &args.pGpaSampleBeginInfo };
    PointerDecoder<uint32_t>& pSampleID{ args.pSampleID };
};

struct Decoded_vkCmdEndGpaSampleAMD : DecodedCommandBase<args::CmdEndGpaSampleAMD>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& gpaSession{ args.gpaSession };
};

struct Decoded_vkGetGpaSessionStatusAMD : DecodedCommandBase<args::GetGpaSessionStatusAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& gpaSession{ args.gpaSession };
};

struct Decoded_vkGetGpaSessionResultsAMD : DecodedCommandBase<args::GetGpaSessionResultsAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& gpaSession{ args.gpaSession };
    PointerDecoder<size_t>& pSizeInBytes{ args.pSizeInBytes };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkResetGpaSessionAMD : DecodedCommandBase<args::ResetGpaSessionAMD>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& gpaSession{ args.gpaSession };
};

struct Decoded_vkCmdCopyGpaSessionResultsAMD : DecodedCommandBase<args::CmdCopyGpaSessionResultsAMD>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& gpaSession{ args.gpaSession };
};

struct Decoded_vkWriteSamplerDescriptorsEXT : DecodedCommandBase<args::WriteSamplerDescriptorsEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSamplerCreateInfo>* pSamplers{ &args.pSamplers };
    StructPointerDecoder<Decoded_VkHostAddressRangeEXT>* pDescriptors{ &args.pDescriptors };
};

struct Decoded_vkWriteResourceDescriptorsEXT : DecodedCommandBase<args::WriteResourceDescriptorsEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkResourceDescriptorInfoEXT>* pResources{ &args.pResources };
    StructPointerDecoder<Decoded_VkHostAddressRangeEXT>* pDescriptors{ &args.pDescriptors };
};

struct Decoded_vkCmdBindSamplerHeapEXT : DecodedCommandBase<args::CmdBindSamplerHeapEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindHeapInfoEXT>* pBindInfo{ &args.pBindInfo };
};

struct Decoded_vkCmdBindResourceHeapEXT : DecodedCommandBase<args::CmdBindResourceHeapEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBindHeapInfoEXT>* pBindInfo{ &args.pBindInfo };
};

struct Decoded_vkCmdPushDataEXT : DecodedCommandBase<args::CmdPushDataEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPushDataInfoEXT>* pPushDataInfo{ &args.pPushDataInfo };
};

struct Decoded_vkGetPhysicalDeviceDescriptorSizeEXT : DecodedCommandBase<args::GetPhysicalDeviceDescriptorSizeEXT>
{
    VkDeviceSize& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
};

struct Decoded_vkRegisterCustomBorderColorEXT : DecodedCommandBase<args::RegisterCustomBorderColorEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSamplerCustomBorderColorCreateInfoEXT>* pBorderColor{ &args.pBorderColor };
    PointerDecoder<uint32_t>& pIndex{ args.pIndex };
};

struct Decoded_vkUnregisterCustomBorderColorEXT : DecodedCommandBase<args::UnregisterCustomBorderColorEXT>
{
    format::HandleId& device{ args.device };
};

struct Decoded_vkCmdSetSampleLocationsEXT : DecodedCommandBase<args::CmdSetSampleLocationsEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkSampleLocationsInfoEXT>* pSampleLocationsInfo{ &args.pSampleLocationsInfo };
};

struct Decoded_vkGetPhysicalDeviceMultisamplePropertiesEXT : DecodedCommandBase<args::GetPhysicalDeviceMultisamplePropertiesEXT>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkMultisamplePropertiesEXT>* pMultisampleProperties{ &args.pMultisampleProperties };
};

struct Decoded_vkGetImageDrmFormatModifierPropertiesEXT : DecodedCommandBase<args::GetImageDrmFormatModifierPropertiesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkImageDrmFormatModifierPropertiesEXT>* pProperties{ &args.pProperties };
};

struct Decoded_vkCreateValidationCacheEXT : DecodedCommandBase<args::CreateValidationCacheEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkValidationCacheCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkValidationCacheEXT>& pValidationCache{ args.pValidationCache };
};

struct Decoded_vkDestroyValidationCacheEXT : DecodedCommandBase<args::DestroyValidationCacheEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& validationCache{ args.validationCache };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkMergeValidationCachesEXT : DecodedCommandBase<args::MergeValidationCachesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& dstCache{ args.dstCache };
    HandlePointerDecoder<VkValidationCacheEXT>& pSrcCaches{ args.pSrcCaches };
};

struct Decoded_vkGetValidationCacheDataEXT : DecodedCommandBase<args::GetValidationCacheDataEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& validationCache{ args.validationCache };
    PointerDecoder<size_t>& pDataSize{ args.pDataSize };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdBindShadingRateImageNV : DecodedCommandBase<args::CmdBindShadingRateImageNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& imageView{ args.imageView };
};

struct Decoded_vkCmdSetViewportShadingRatePaletteNV : DecodedCommandBase<args::CmdSetViewportShadingRatePaletteNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkShadingRatePaletteNV>* pShadingRatePalettes{ &args.pShadingRatePalettes };
};

struct Decoded_vkCmdSetCoarseSampleOrderNV : DecodedCommandBase<args::CmdSetCoarseSampleOrderNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCoarseSampleOrderCustomNV>* pCustomSampleOrders{ &args.pCustomSampleOrders };
};

struct Decoded_vkCreateAccelerationStructureNV : DecodedCommandBase<args::CreateAccelerationStructureNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoNV>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkAccelerationStructureNV>& pAccelerationStructure{ args.pAccelerationStructure };
};

struct Decoded_vkDestroyAccelerationStructureNV : DecodedCommandBase<args::DestroyAccelerationStructureNV>
{
    format::HandleId& device{ args.device };
    format::HandleId& accelerationStructure{ args.accelerationStructure };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetAccelerationStructureMemoryRequirementsNV : DecodedCommandBase<args::GetAccelerationStructureMemoryRequirementsNV>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAccelerationStructureMemoryRequirementsInfoNV>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkBindAccelerationStructureMemoryNV : DecodedCommandBase<args::BindAccelerationStructureMemoryNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBindAccelerationStructureMemoryInfoNV>* pBindInfos{ &args.pBindInfos };
};

struct Decoded_vkCmdBuildAccelerationStructureNV : DecodedCommandBase<args::CmdBuildAccelerationStructureNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkAccelerationStructureInfoNV>* pInfo{ &args.pInfo };
    format::HandleId& instanceData{ args.instanceData };
    format::HandleId& dst{ args.dst };
    format::HandleId& src{ args.src };
    format::HandleId& scratch{ args.scratch };
};

struct Decoded_vkCmdCopyAccelerationStructureNV : DecodedCommandBase<args::CmdCopyAccelerationStructureNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& dst{ args.dst };
    format::HandleId& src{ args.src };
};

struct Decoded_vkCmdTraceRaysNV : DecodedCommandBase<args::CmdTraceRaysNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& raygenShaderBindingTableBuffer{ args.raygenShaderBindingTableBuffer };
    format::HandleId& missShaderBindingTableBuffer{ args.missShaderBindingTableBuffer };
    format::HandleId& hitShaderBindingTableBuffer{ args.hitShaderBindingTableBuffer };
    format::HandleId& callableShaderBindingTableBuffer{ args.callableShaderBindingTableBuffer };
};

struct Decoded_vkCreateRayTracingPipelinesNV : DecodedCommandBase<args::CreateRayTracingPipelinesNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipelineCache{ args.pipelineCache };
    StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoNV>* pCreateInfos{ &args.pCreateInfos };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPipeline>& pPipelines{ args.pPipelines };
};

struct Decoded_vkGetRayTracingShaderGroupHandlesKHR : DecodedCommandBase<args::GetRayTracingShaderGroupHandlesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipeline{ args.pipeline };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkGetRayTracingShaderGroupHandlesNV : DecodedCommandBase<args::GetRayTracingShaderGroupHandlesNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipeline{ args.pipeline };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkGetAccelerationStructureHandleNV : DecodedCommandBase<args::GetAccelerationStructureHandleNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& accelerationStructure{ args.accelerationStructure };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdWriteAccelerationStructuresPropertiesNV : DecodedCommandBase<args::CmdWriteAccelerationStructuresPropertiesNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkAccelerationStructureNV>& pAccelerationStructures{ args.pAccelerationStructures };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkCompileDeferredNV : DecodedCommandBase<args::CompileDeferredNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipeline{ args.pipeline };
};

struct Decoded_vkGetMemoryHostPointerPropertiesEXT : DecodedCommandBase<args::GetMemoryHostPointerPropertiesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    uint64_t& pHostPointer{ args.pHostPointer };
    StructPointerDecoder<Decoded_VkMemoryHostPointerPropertiesEXT>* pMemoryHostPointerProperties{ &args.pMemoryHostPointerProperties };
};

struct Decoded_vkCmdWriteBufferMarkerAMD : DecodedCommandBase<args::CmdWriteBufferMarkerAMD>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& dstBuffer{ args.dstBuffer };
};

struct Decoded_vkCmdWriteBufferMarker2AMD : DecodedCommandBase<args::CmdWriteBufferMarker2AMD>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& dstBuffer{ args.dstBuffer };
};

struct Decoded_vkGetPhysicalDeviceCalibrateableTimeDomainsEXT : DecodedCommandBase<args::GetPhysicalDeviceCalibrateableTimeDomainsEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pTimeDomainCount{ args.pTimeDomainCount };
    PointerDecoder<VkTimeDomainKHR>& pTimeDomains{ args.pTimeDomains };
};

struct Decoded_vkGetCalibratedTimestampsEXT : DecodedCommandBase<args::GetCalibratedTimestampsEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCalibratedTimestampInfoKHR>* pTimestampInfos{ &args.pTimestampInfos };
    PointerDecoder<uint64_t>& pTimestamps{ args.pTimestamps };
    PointerDecoder<uint64_t>& pMaxDeviation{ args.pMaxDeviation };
};

struct Decoded_vkCmdDrawMeshTasksNV : DecodedCommandBase<args::CmdDrawMeshTasksNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDrawMeshTasksIndirectNV : DecodedCommandBase<args::CmdDrawMeshTasksIndirectNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkCmdDrawMeshTasksIndirectCountNV : DecodedCommandBase<args::CmdDrawMeshTasksIndirectCountNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& countBuffer{ args.countBuffer };
};

struct Decoded_vkCmdSetExclusiveScissorEnableNV : DecodedCommandBase<args::CmdSetExclusiveScissorEnableNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<VkBool32>& pExclusiveScissorEnables{ args.pExclusiveScissorEnables };
};

struct Decoded_vkCmdSetExclusiveScissorNV : DecodedCommandBase<args::CmdSetExclusiveScissorNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRect2D>* pExclusiveScissors{ &args.pExclusiveScissors };
};

struct Decoded_vkCmdSetCheckpointNV : DecodedCommandBase<args::CmdSetCheckpointNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    uint64_t& pCheckpointMarker{ args.pCheckpointMarker };
};

struct Decoded_vkGetQueueCheckpointDataNV : DecodedCommandBase<args::GetQueueCheckpointDataNV>
{
    format::HandleId& queue{ args.queue };
    PointerDecoder<uint32_t>& pCheckpointDataCount{ args.pCheckpointDataCount };
    StructPointerDecoder<Decoded_VkCheckpointDataNV>* pCheckpointData{ &args.pCheckpointData };
};

struct Decoded_vkGetQueueCheckpointData2NV : DecodedCommandBase<args::GetQueueCheckpointData2NV>
{
    format::HandleId& queue{ args.queue };
    PointerDecoder<uint32_t>& pCheckpointDataCount{ args.pCheckpointDataCount };
    StructPointerDecoder<Decoded_VkCheckpointData2NV>* pCheckpointData{ &args.pCheckpointData };
};

struct Decoded_vkSetSwapchainPresentTimingQueueSizeEXT : DecodedCommandBase<args::SetSwapchainPresentTimingQueueSizeEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
};

struct Decoded_vkGetSwapchainTimingPropertiesEXT : DecodedCommandBase<args::GetSwapchainTimingPropertiesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkSwapchainTimingPropertiesEXT>* pSwapchainTimingProperties{ &args.pSwapchainTimingProperties };
    PointerDecoder<uint64_t>& pSwapchainTimingPropertiesCounter{ args.pSwapchainTimingPropertiesCounter };
};

struct Decoded_vkGetSwapchainTimeDomainPropertiesEXT : DecodedCommandBase<args::GetSwapchainTimeDomainPropertiesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkSwapchainTimeDomainPropertiesEXT>* pSwapchainTimeDomainProperties{ &args.pSwapchainTimeDomainProperties };
    PointerDecoder<uint64_t>& pTimeDomainsCounter{ args.pTimeDomainsCounter };
};

struct Decoded_vkGetPastPresentationTimingEXT : DecodedCommandBase<args::GetPastPresentationTimingEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPastPresentationTimingInfoEXT>* pPastPresentationTimingInfo{ &args.pPastPresentationTimingInfo };
    StructPointerDecoder<Decoded_VkPastPresentationTimingPropertiesEXT>* pPastPresentationTimingProperties{ &args.pPastPresentationTimingProperties };
};

struct Decoded_vkInitializePerformanceApiINTEL : DecodedCommandBase<args::InitializePerformanceApiINTEL>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkInitializePerformanceApiInfoINTEL>* pInitializeInfo{ &args.pInitializeInfo };
};

struct Decoded_vkUninitializePerformanceApiINTEL : DecodedCommandBase<args::UninitializePerformanceApiINTEL>
{
    format::HandleId& device{ args.device };
};

struct Decoded_vkCmdSetPerformanceMarkerINTEL : DecodedCommandBase<args::CmdSetPerformanceMarkerINTEL>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPerformanceMarkerInfoINTEL>* pMarkerInfo{ &args.pMarkerInfo };
};

struct Decoded_vkCmdSetPerformanceStreamMarkerINTEL : DecodedCommandBase<args::CmdSetPerformanceStreamMarkerINTEL>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPerformanceStreamMarkerInfoINTEL>* pMarkerInfo{ &args.pMarkerInfo };
};

struct Decoded_vkCmdSetPerformanceOverrideINTEL : DecodedCommandBase<args::CmdSetPerformanceOverrideINTEL>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPerformanceOverrideInfoINTEL>* pOverrideInfo{ &args.pOverrideInfo };
};

struct Decoded_vkAcquirePerformanceConfigurationINTEL : DecodedCommandBase<args::AcquirePerformanceConfigurationINTEL>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPerformanceConfigurationAcquireInfoINTEL>* pAcquireInfo{ &args.pAcquireInfo };
    HandlePointerDecoder<VkPerformanceConfigurationINTEL>& pConfiguration{ args.pConfiguration };
};

struct Decoded_vkReleasePerformanceConfigurationINTEL : DecodedCommandBase<args::ReleasePerformanceConfigurationINTEL>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& configuration{ args.configuration };
};

struct Decoded_vkQueueSetPerformanceConfigurationINTEL : DecodedCommandBase<args::QueueSetPerformanceConfigurationINTEL>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& queue{ args.queue };
    format::HandleId& configuration{ args.configuration };
};

struct Decoded_vkGetPerformanceParameterINTEL : DecodedCommandBase<args::GetPerformanceParameterINTEL>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPerformanceValueINTEL>* pValue{ &args.pValue };
};

struct Decoded_vkSetLocalDimmingAMD : DecodedCommandBase<args::SetLocalDimmingAMD>
{
    format::HandleId& device{ args.device };
    format::HandleId& swapChain{ args.swapChain };
};

struct Decoded_vkCreateImagePipeSurfaceFUCHSIA : DecodedCommandBase<args::CreateImagePipeSurfaceFUCHSIA>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkImagePipeSurfaceCreateInfoFUCHSIA>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkCreateMetalSurfaceEXT : DecodedCommandBase<args::CreateMetalSurfaceEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkMetalSurfaceCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkGetBufferDeviceAddressEXT : DecodedCommandBase<args::GetBufferDeviceAddressEXT>
{
    VkDeviceAddress& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetPhysicalDeviceToolPropertiesEXT : DecodedCommandBase<args::GetPhysicalDeviceToolPropertiesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pToolCount{ args.pToolCount };
    StructPointerDecoder<Decoded_VkPhysicalDeviceToolProperties>* pToolProperties{ &args.pToolProperties };
};

struct Decoded_vkGetPhysicalDeviceCooperativeMatrixPropertiesNV : DecodedCommandBase<args::GetPhysicalDeviceCooperativeMatrixPropertiesNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkCooperativeMatrixPropertiesNV>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV : DecodedCommandBase<args::GetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pCombinationCount{ args.pCombinationCount };
    StructPointerDecoder<Decoded_VkFramebufferMixedSamplesCombinationNV>* pCombinations{ &args.pCombinations };
};

struct Decoded_vkGetPhysicalDeviceSurfacePresentModes2EXT : DecodedCommandBase<args::GetPhysicalDeviceSurfacePresentModes2EXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR>* pSurfaceInfo{ &args.pSurfaceInfo };
    PointerDecoder<uint32_t>& pPresentModeCount{ args.pPresentModeCount };
    PointerDecoder<VkPresentModeKHR>& pPresentModes{ args.pPresentModes };
};

struct Decoded_vkAcquireFullScreenExclusiveModeEXT : DecodedCommandBase<args::AcquireFullScreenExclusiveModeEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
};

struct Decoded_vkReleaseFullScreenExclusiveModeEXT : DecodedCommandBase<args::ReleaseFullScreenExclusiveModeEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
};

struct Decoded_vkGetDeviceGroupSurfacePresentModes2EXT : DecodedCommandBase<args::GetDeviceGroupSurfacePresentModes2EXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR>* pSurfaceInfo{ &args.pSurfaceInfo };
    PointerDecoder<VkDeviceGroupPresentModeFlagsKHR>& pModes{ args.pModes };
};

struct Decoded_vkCreateHeadlessSurfaceEXT : DecodedCommandBase<args::CreateHeadlessSurfaceEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkHeadlessSurfaceCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkCmdSetLineStippleEXT : DecodedCommandBase<args::CmdSetLineStippleEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkResetQueryPoolEXT : DecodedCommandBase<args::ResetQueryPoolEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkCmdSetCullModeEXT : DecodedCommandBase<args::CmdSetCullModeEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetFrontFaceEXT : DecodedCommandBase<args::CmdSetFrontFaceEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetPrimitiveTopologyEXT : DecodedCommandBase<args::CmdSetPrimitiveTopologyEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetViewportWithCountEXT : DecodedCommandBase<args::CmdSetViewportWithCountEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkViewport>* pViewports{ &args.pViewports };
};

struct Decoded_vkCmdSetScissorWithCountEXT : DecodedCommandBase<args::CmdSetScissorWithCountEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRect2D>* pScissors{ &args.pScissors };
};

struct Decoded_vkCmdBindVertexBuffers2EXT : DecodedCommandBase<args::CmdBindVertexBuffers2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkBuffer>& pBuffers{ args.pBuffers };
    PointerDecoder<VkDeviceSize>& pOffsets{ args.pOffsets };
    PointerDecoder<VkDeviceSize>& pSizes{ args.pSizes };
    PointerDecoder<VkDeviceSize>& pStrides{ args.pStrides };
};

struct Decoded_vkCmdSetDepthTestEnableEXT : DecodedCommandBase<args::CmdSetDepthTestEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthWriteEnableEXT : DecodedCommandBase<args::CmdSetDepthWriteEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthCompareOpEXT : DecodedCommandBase<args::CmdSetDepthCompareOpEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthBoundsTestEnableEXT : DecodedCommandBase<args::CmdSetDepthBoundsTestEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetStencilTestEnableEXT : DecodedCommandBase<args::CmdSetStencilTestEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetStencilOpEXT : DecodedCommandBase<args::CmdSetStencilOpEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCopyMemoryToImageEXT : DecodedCommandBase<args::CopyMemoryToImageEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCopyMemoryToImageInfo>* pCopyMemoryToImageInfo{ &args.pCopyMemoryToImageInfo };
};

struct Decoded_vkCopyImageToMemoryEXT : DecodedCommandBase<args::CopyImageToMemoryEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCopyImageToMemoryInfo>* pCopyImageToMemoryInfo{ &args.pCopyImageToMemoryInfo };
};

struct Decoded_vkCopyImageToImageEXT : DecodedCommandBase<args::CopyImageToImageEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkCopyImageToImageInfo>* pCopyImageToImageInfo{ &args.pCopyImageToImageInfo };
};

struct Decoded_vkTransitionImageLayoutEXT : DecodedCommandBase<args::TransitionImageLayoutEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkHostImageLayoutTransitionInfo>* pTransitions{ &args.pTransitions };
};

struct Decoded_vkGetImageSubresourceLayout2EXT : DecodedCommandBase<args::GetImageSubresourceLayout2EXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& image{ args.image };
    StructPointerDecoder<Decoded_VkImageSubresource2>* pSubresource{ &args.pSubresource };
    StructPointerDecoder<Decoded_VkSubresourceLayout2>* pLayout{ &args.pLayout };
};

struct Decoded_vkReleaseSwapchainImagesEXT : DecodedCommandBase<args::ReleaseSwapchainImagesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkReleaseSwapchainImagesInfoKHR>* pReleaseInfo{ &args.pReleaseInfo };
};

struct Decoded_vkGetGeneratedCommandsMemoryRequirementsNV : DecodedCommandBase<args::GetGeneratedCommandsMemoryRequirementsNV>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkGeneratedCommandsMemoryRequirementsInfoNV>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkCmdPreprocessGeneratedCommandsNV : DecodedCommandBase<args::CmdPreprocessGeneratedCommandsNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoNV>* pGeneratedCommandsInfo{ &args.pGeneratedCommandsInfo };
};

struct Decoded_vkCmdExecuteGeneratedCommandsNV : DecodedCommandBase<args::CmdExecuteGeneratedCommandsNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoNV>* pGeneratedCommandsInfo{ &args.pGeneratedCommandsInfo };
};

struct Decoded_vkCmdBindPipelineShaderGroupNV : DecodedCommandBase<args::CmdBindPipelineShaderGroupNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& pipeline{ args.pipeline };
};

struct Decoded_vkCreateIndirectCommandsLayoutNV : DecodedCommandBase<args::CreateIndirectCommandsLayoutNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkIndirectCommandsLayoutCreateInfoNV>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkIndirectCommandsLayoutNV>& pIndirectCommandsLayout{ args.pIndirectCommandsLayout };
};

struct Decoded_vkDestroyIndirectCommandsLayoutNV : DecodedCommandBase<args::DestroyIndirectCommandsLayoutNV>
{
    format::HandleId& device{ args.device };
    format::HandleId& indirectCommandsLayout{ args.indirectCommandsLayout };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCmdSetDepthBias2EXT : DecodedCommandBase<args::CmdSetDepthBias2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDepthBiasInfoEXT>* pDepthBiasInfo{ &args.pDepthBiasInfo };
};

struct Decoded_vkAcquireDrmDisplayEXT : DecodedCommandBase<args::AcquireDrmDisplayEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& display{ args.display };
};

struct Decoded_vkGetDrmDisplayEXT : DecodedCommandBase<args::GetDrmDisplayEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    HandlePointerDecoder<VkDisplayKHR>& display{ args.display };
};

struct Decoded_vkCreatePrivateDataSlotEXT : DecodedCommandBase<args::CreatePrivateDataSlotEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPrivateDataSlotCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPrivateDataSlot>& pPrivateDataSlot{ args.pPrivateDataSlot };
};

struct Decoded_vkDestroyPrivateDataSlotEXT : DecodedCommandBase<args::DestroyPrivateDataSlotEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& privateDataSlot{ args.privateDataSlot };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkSetPrivateDataEXT : DecodedCommandBase<args::SetPrivateDataEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    uint64_t& objectHandle{ args.objectHandle };
    format::HandleId& privateDataSlot{ args.privateDataSlot };
};

struct Decoded_vkGetPrivateDataEXT : DecodedCommandBase<args::GetPrivateDataEXT>
{
    format::HandleId& device{ args.device };
    uint64_t& objectHandle{ args.objectHandle };
    format::HandleId& privateDataSlot{ args.privateDataSlot };
    PointerDecoder<uint64_t>& pData{ args.pData };
};

struct Decoded_vkQueueSetPerfHintQCOM : DecodedCommandBase<args::QueueSetPerfHintQCOM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkPerfHintInfoQCOM>* pPerfHintInfo{ &args.pPerfHintInfo };
};

struct Decoded_vkCmdDispatchTileQCOM : DecodedCommandBase<args::CmdDispatchTileQCOM>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDispatchTileInfoQCOM>* pDispatchTileInfo{ &args.pDispatchTileInfo };
};

struct Decoded_vkCmdBeginPerTileExecutionQCOM : DecodedCommandBase<args::CmdBeginPerTileExecutionQCOM>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPerTileBeginInfoQCOM>* pPerTileBeginInfo{ &args.pPerTileBeginInfo };
};

struct Decoded_vkCmdEndPerTileExecutionQCOM : DecodedCommandBase<args::CmdEndPerTileExecutionQCOM>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPerTileEndInfoQCOM>* pPerTileEndInfo{ &args.pPerTileEndInfo };
};

struct Decoded_vkGetDescriptorSetLayoutSizeEXT : DecodedCommandBase<args::GetDescriptorSetLayoutSizeEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& layout{ args.layout };
    PointerDecoder<VkDeviceSize>& pLayoutSizeInBytes{ args.pLayoutSizeInBytes };
};

struct Decoded_vkGetDescriptorSetLayoutBindingOffsetEXT : DecodedCommandBase<args::GetDescriptorSetLayoutBindingOffsetEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& layout{ args.layout };
    PointerDecoder<VkDeviceSize>& pOffset{ args.pOffset };
};

struct Decoded_vkGetDescriptorEXT : DecodedCommandBase<args::GetDescriptorEXT>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorGetInfoEXT>* pDescriptorInfo{ &args.pDescriptorInfo };
    PointerDecoder<uint8_t>& pDescriptor{ args.pDescriptor };
};

struct Decoded_vkCmdBindDescriptorBuffersEXT : DecodedCommandBase<args::CmdBindDescriptorBuffersEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDescriptorBufferBindingInfoEXT>* pBindingInfos{ &args.pBindingInfos };
};

struct Decoded_vkCmdSetDescriptorBufferOffsetsEXT : DecodedCommandBase<args::CmdSetDescriptorBufferOffsetsEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& layout{ args.layout };
    PointerDecoder<uint32_t>& pBufferIndices{ args.pBufferIndices };
    PointerDecoder<VkDeviceSize>& pOffsets{ args.pOffsets };
};

struct Decoded_vkCmdBindDescriptorBufferEmbeddedSamplersEXT : DecodedCommandBase<args::CmdBindDescriptorBufferEmbeddedSamplersEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& layout{ args.layout };
};

struct Decoded_vkCmdSetFragmentShadingRateEnumNV : DecodedCommandBase<args::CmdSetFragmentShadingRateEnumNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<VkFragmentShadingRateCombinerOpKHR>& combinerOps{ args.combinerOps };
};

struct Decoded_vkGetDeviceFaultInfoEXT : DecodedCommandBase<args::GetDeviceFaultInfoEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceFaultCountsEXT>* pFaultCounts{ &args.pFaultCounts };
    StructPointerDecoder<Decoded_VkDeviceFaultInfoEXT>* pFaultInfo{ &args.pFaultInfo };
};

struct Decoded_vkAcquireWinrtDisplayNV : DecodedCommandBase<args::AcquireWinrtDisplayNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    format::HandleId& display{ args.display };
};

struct Decoded_vkGetWinrtDisplayNV : DecodedCommandBase<args::GetWinrtDisplayNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    HandlePointerDecoder<VkDisplayKHR>& pDisplay{ args.pDisplay };
};

struct Decoded_vkCreateDirectFBSurfaceEXT : DecodedCommandBase<args::CreateDirectFBSurfaceEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkDirectFBSurfaceCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkGetPhysicalDeviceDirectFBPresentationSupportEXT : DecodedCommandBase<args::GetPhysicalDeviceDirectFBPresentationSupportEXT>
{
    VkBool32& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    uint64_t& dfb{ args.dfb };
};

struct Decoded_vkCmdSetVertexInputEXT : DecodedCommandBase<args::CmdSetVertexInputEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkVertexInputBindingDescription2EXT>* pVertexBindingDescriptions{ &args.pVertexBindingDescriptions };
    StructPointerDecoder<Decoded_VkVertexInputAttributeDescription2EXT>* pVertexAttributeDescriptions{ &args.pVertexAttributeDescriptions };
};

struct Decoded_vkGetMemoryZirconHandleFUCHSIA : DecodedCommandBase<args::GetMemoryZirconHandleFUCHSIA>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryGetZirconHandleInfoFUCHSIA>* pGetZirconHandleInfo{ &args.pGetZirconHandleInfo };
    PointerDecoder<uint32_t>& pZirconHandle{ args.pZirconHandle };
};

struct Decoded_vkGetMemoryZirconHandlePropertiesFUCHSIA : DecodedCommandBase<args::GetMemoryZirconHandlePropertiesFUCHSIA>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryZirconHandlePropertiesFUCHSIA>* pMemoryZirconHandleProperties{ &args.pMemoryZirconHandleProperties };
};

struct Decoded_vkImportSemaphoreZirconHandleFUCHSIA : DecodedCommandBase<args::ImportSemaphoreZirconHandleFUCHSIA>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkImportSemaphoreZirconHandleInfoFUCHSIA>* pImportSemaphoreZirconHandleInfo{ &args.pImportSemaphoreZirconHandleInfo };
};

struct Decoded_vkGetSemaphoreZirconHandleFUCHSIA : DecodedCommandBase<args::GetSemaphoreZirconHandleFUCHSIA>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkSemaphoreGetZirconHandleInfoFUCHSIA>* pGetZirconHandleInfo{ &args.pGetZirconHandleInfo };
    PointerDecoder<uint32_t>& pZirconHandle{ args.pZirconHandle };
};

struct Decoded_vkCmdBindInvocationMaskHUAWEI : DecodedCommandBase<args::CmdBindInvocationMaskHUAWEI>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& imageView{ args.imageView };
};

struct Decoded_vkGetMemoryRemoteAddressNV : DecodedCommandBase<args::GetMemoryRemoteAddressNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryGetRemoteAddressInfoNV>* pMemoryGetRemoteAddressInfo{ &args.pMemoryGetRemoteAddressInfo };
    PointerDecoder<uint64_t, void*>& pAddress{ args.pAddress };
};

struct Decoded_vkCmdSetPatchControlPointsEXT : DecodedCommandBase<args::CmdSetPatchControlPointsEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetRasterizerDiscardEnableEXT : DecodedCommandBase<args::CmdSetRasterizerDiscardEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthBiasEnableEXT : DecodedCommandBase<args::CmdSetDepthBiasEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetLogicOpEXT : DecodedCommandBase<args::CmdSetLogicOpEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetPrimitiveRestartEnableEXT : DecodedCommandBase<args::CmdSetPrimitiveRestartEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCreateScreenSurfaceQNX : DecodedCommandBase<args::CreateScreenSurfaceQNX>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& instance{ args.instance };
    StructPointerDecoder<Decoded_VkScreenSurfaceCreateInfoQNX>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkSurfaceKHR>& pSurface{ args.pSurface };
};

struct Decoded_vkGetPhysicalDeviceScreenPresentationSupportQNX : DecodedCommandBase<args::GetPhysicalDeviceScreenPresentationSupportQNX>
{
    VkBool32& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    uint64_t& window{ args.window };
};

struct Decoded_vkCmdSetColorWriteEnableEXT : DecodedCommandBase<args::CmdSetColorWriteEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<VkBool32>& pColorWriteEnables{ args.pColorWriteEnables };
};

struct Decoded_vkCmdDrawMultiEXT : DecodedCommandBase<args::CmdDrawMultiEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkMultiDrawInfoEXT>* pVertexInfo{ &args.pVertexInfo };
};

struct Decoded_vkCmdDrawMultiIndexedEXT : DecodedCommandBase<args::CmdDrawMultiIndexedEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkMultiDrawIndexedInfoEXT>* pIndexInfo{ &args.pIndexInfo };
    PointerDecoder<int32_t>& pVertexOffset{ args.pVertexOffset };
};

struct Decoded_vkCreateMicromapEXT : DecodedCommandBase<args::CreateMicromapEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMicromapCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkMicromapEXT>& pMicromap{ args.pMicromap };
};

struct Decoded_vkDestroyMicromapEXT : DecodedCommandBase<args::DestroyMicromapEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& micromap{ args.micromap };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCmdBuildMicromapsEXT : DecodedCommandBase<args::CmdBuildMicromapsEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT>* pInfos{ &args.pInfos };
};

struct Decoded_vkBuildMicromapsEXT : DecodedCommandBase<args::BuildMicromapsEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& deferredOperation{ args.deferredOperation };
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT>* pInfos{ &args.pInfos };
};

struct Decoded_vkCopyMicromapEXT : DecodedCommandBase<args::CopyMicromapEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& deferredOperation{ args.deferredOperation };
    StructPointerDecoder<Decoded_VkCopyMicromapInfoEXT>* pInfo{ &args.pInfo };
};

struct Decoded_vkCopyMicromapToMemoryEXT : DecodedCommandBase<args::CopyMicromapToMemoryEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& deferredOperation{ args.deferredOperation };
    StructPointerDecoder<Decoded_VkCopyMicromapToMemoryInfoEXT>* pInfo{ &args.pInfo };
};

struct Decoded_vkCopyMemoryToMicromapEXT : DecodedCommandBase<args::CopyMemoryToMicromapEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& deferredOperation{ args.deferredOperation };
    StructPointerDecoder<Decoded_VkCopyMemoryToMicromapInfoEXT>* pInfo{ &args.pInfo };
};

struct Decoded_vkWriteMicromapsPropertiesEXT : DecodedCommandBase<args::WriteMicromapsPropertiesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    HandlePointerDecoder<VkMicromapEXT>& pMicromaps{ args.pMicromaps };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdCopyMicromapEXT : DecodedCommandBase<args::CmdCopyMicromapEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyMicromapInfoEXT>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdCopyMicromapToMemoryEXT : DecodedCommandBase<args::CmdCopyMicromapToMemoryEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyMicromapToMemoryInfoEXT>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdCopyMemoryToMicromapEXT : DecodedCommandBase<args::CmdCopyMemoryToMicromapEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyMemoryToMicromapInfoEXT>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdWriteMicromapsPropertiesEXT : DecodedCommandBase<args::CmdWriteMicromapsPropertiesEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkMicromapEXT>& pMicromaps{ args.pMicromaps };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkGetDeviceMicromapCompatibilityEXT : DecodedCommandBase<args::GetDeviceMicromapCompatibilityEXT>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMicromapVersionInfoEXT>* pVersionInfo{ &args.pVersionInfo };
    PointerDecoder<VkAccelerationStructureCompatibilityKHR>& pCompatibility{ args.pCompatibility };
};

struct Decoded_vkGetMicromapBuildSizesEXT : DecodedCommandBase<args::GetMicromapBuildSizesEXT>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT>* pBuildInfo{ &args.pBuildInfo };
    StructPointerDecoder<Decoded_VkMicromapBuildSizesInfoEXT>* pSizeInfo{ &args.pSizeInfo };
};

struct Decoded_vkCmdDrawClusterHUAWEI : DecodedCommandBase<args::CmdDrawClusterHUAWEI>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDrawClusterIndirectHUAWEI : DecodedCommandBase<args::CmdDrawClusterIndirectHUAWEI>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkSetDeviceMemoryPriorityEXT : DecodedCommandBase<args::SetDeviceMemoryPriorityEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& memory{ args.memory };
};

struct Decoded_vkCmdSetDispatchParametersARM : DecodedCommandBase<args::CmdSetDispatchParametersARM>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDispatchParametersARM>* pDispatchParameters{ &args.pDispatchParameters };
};

struct Decoded_vkGetDescriptorSetLayoutHostMappingInfoVALVE : DecodedCommandBase<args::GetDescriptorSetLayoutHostMappingInfoVALVE>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDescriptorSetBindingReferenceVALVE>* pBindingReference{ &args.pBindingReference };
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutHostMappingInfoVALVE>* pHostMapping{ &args.pHostMapping };
};

struct Decoded_vkGetDescriptorSetHostMappingVALVE : DecodedCommandBase<args::GetDescriptorSetHostMappingVALVE>
{
    format::HandleId& device{ args.device };
    format::HandleId& descriptorSet{ args.descriptorSet };
    PointerDecoder<uint64_t, void*>& ppData{ args.ppData };
};

struct Decoded_vkGetPipelineIndirectMemoryRequirementsNV : DecodedCommandBase<args::GetPipelineIndirectMemoryRequirementsNV>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkComputePipelineCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkCmdUpdatePipelineIndirectBufferNV : DecodedCommandBase<args::CmdUpdatePipelineIndirectBufferNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& pipeline{ args.pipeline };
};

struct Decoded_vkGetPipelineIndirectDeviceAddressNV : DecodedCommandBase<args::GetPipelineIndirectDeviceAddressNV>
{
    VkDeviceAddress& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPipelineIndirectDeviceAddressInfoNV>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdSetDepthClampEnableEXT : DecodedCommandBase<args::CmdSetDepthClampEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetPolygonModeEXT : DecodedCommandBase<args::CmdSetPolygonModeEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetRasterizationSamplesEXT : DecodedCommandBase<args::CmdSetRasterizationSamplesEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetSampleMaskEXT : DecodedCommandBase<args::CmdSetSampleMaskEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<VkSampleMask>& pSampleMask{ args.pSampleMask };
};

struct Decoded_vkCmdSetAlphaToCoverageEnableEXT : DecodedCommandBase<args::CmdSetAlphaToCoverageEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetAlphaToOneEnableEXT : DecodedCommandBase<args::CmdSetAlphaToOneEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetLogicOpEnableEXT : DecodedCommandBase<args::CmdSetLogicOpEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetColorBlendEnableEXT : DecodedCommandBase<args::CmdSetColorBlendEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<VkBool32>& pColorBlendEnables{ args.pColorBlendEnables };
};

struct Decoded_vkCmdSetColorBlendEquationEXT : DecodedCommandBase<args::CmdSetColorBlendEquationEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkColorBlendEquationEXT>* pColorBlendEquations{ &args.pColorBlendEquations };
};

struct Decoded_vkCmdSetColorWriteMaskEXT : DecodedCommandBase<args::CmdSetColorWriteMaskEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<VkColorComponentFlags>& pColorWriteMasks{ args.pColorWriteMasks };
};

struct Decoded_vkCmdSetTessellationDomainOriginEXT : DecodedCommandBase<args::CmdSetTessellationDomainOriginEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetRasterizationStreamEXT : DecodedCommandBase<args::CmdSetRasterizationStreamEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetConservativeRasterizationModeEXT : DecodedCommandBase<args::CmdSetConservativeRasterizationModeEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetExtraPrimitiveOverestimationSizeEXT : DecodedCommandBase<args::CmdSetExtraPrimitiveOverestimationSizeEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthClipEnableEXT : DecodedCommandBase<args::CmdSetDepthClipEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetSampleLocationsEnableEXT : DecodedCommandBase<args::CmdSetSampleLocationsEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetColorBlendAdvancedEXT : DecodedCommandBase<args::CmdSetColorBlendAdvancedEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkColorBlendAdvancedEXT>* pColorBlendAdvanced{ &args.pColorBlendAdvanced };
};

struct Decoded_vkCmdSetProvokingVertexModeEXT : DecodedCommandBase<args::CmdSetProvokingVertexModeEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetLineRasterizationModeEXT : DecodedCommandBase<args::CmdSetLineRasterizationModeEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetLineStippleEnableEXT : DecodedCommandBase<args::CmdSetLineStippleEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetDepthClipNegativeOneToOneEXT : DecodedCommandBase<args::CmdSetDepthClipNegativeOneToOneEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetViewportWScalingEnableNV : DecodedCommandBase<args::CmdSetViewportWScalingEnableNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetViewportSwizzleNV : DecodedCommandBase<args::CmdSetViewportSwizzleNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkViewportSwizzleNV>* pViewportSwizzles{ &args.pViewportSwizzles };
};

struct Decoded_vkCmdSetCoverageToColorEnableNV : DecodedCommandBase<args::CmdSetCoverageToColorEnableNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetCoverageToColorLocationNV : DecodedCommandBase<args::CmdSetCoverageToColorLocationNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetCoverageModulationModeNV : DecodedCommandBase<args::CmdSetCoverageModulationModeNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetCoverageModulationTableEnableNV : DecodedCommandBase<args::CmdSetCoverageModulationTableEnableNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetCoverageModulationTableNV : DecodedCommandBase<args::CmdSetCoverageModulationTableNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<float>& pCoverageModulationTable{ args.pCoverageModulationTable };
};

struct Decoded_vkCmdSetShadingRateImageEnableNV : DecodedCommandBase<args::CmdSetShadingRateImageEnableNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetRepresentativeFragmentTestEnableNV : DecodedCommandBase<args::CmdSetRepresentativeFragmentTestEnableNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdSetCoverageReductionModeNV : DecodedCommandBase<args::CmdSetCoverageReductionModeNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCreateTensorARM : DecodedCommandBase<args::CreateTensorARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkTensorCreateInfoARM>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkTensorARM>& pTensor{ args.pTensor };
};

struct Decoded_vkDestroyTensorARM : DecodedCommandBase<args::DestroyTensorARM>
{
    format::HandleId& device{ args.device };
    format::HandleId& tensor{ args.tensor };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateTensorViewARM : DecodedCommandBase<args::CreateTensorViewARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkTensorViewCreateInfoARM>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkTensorViewARM>& pView{ args.pView };
};

struct Decoded_vkDestroyTensorViewARM : DecodedCommandBase<args::DestroyTensorViewARM>
{
    format::HandleId& device{ args.device };
    format::HandleId& tensorView{ args.tensorView };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetTensorMemoryRequirementsARM : DecodedCommandBase<args::GetTensorMemoryRequirementsARM>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkTensorMemoryRequirementsInfoARM>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkBindTensorMemoryARM : DecodedCommandBase<args::BindTensorMemoryARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBindTensorMemoryInfoARM>* pBindInfos{ &args.pBindInfos };
};

struct Decoded_vkGetDeviceTensorMemoryRequirementsARM : DecodedCommandBase<args::GetDeviceTensorMemoryRequirementsARM>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDeviceTensorMemoryRequirementsARM>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkCmdCopyTensorARM : DecodedCommandBase<args::CmdCopyTensorARM>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyTensorInfoARM>* pCopyTensorInfo{ &args.pCopyTensorInfo };
};

struct Decoded_vkGetPhysicalDeviceExternalTensorPropertiesARM : DecodedCommandBase<args::GetPhysicalDeviceExternalTensorPropertiesARM>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalTensorInfoARM>* pExternalTensorInfo{ &args.pExternalTensorInfo };
    StructPointerDecoder<Decoded_VkExternalTensorPropertiesARM>* pExternalTensorProperties{ &args.pExternalTensorProperties };
};

struct Decoded_vkGetShaderModuleIdentifierEXT : DecodedCommandBase<args::GetShaderModuleIdentifierEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& shaderModule{ args.shaderModule };
    StructPointerDecoder<Decoded_VkShaderModuleIdentifierEXT>* pIdentifier{ &args.pIdentifier };
};

struct Decoded_vkGetShaderModuleCreateInfoIdentifierEXT : DecodedCommandBase<args::GetShaderModuleCreateInfoIdentifierEXT>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkShaderModuleCreateInfo>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkShaderModuleIdentifierEXT>* pIdentifier{ &args.pIdentifier };
};

struct Decoded_vkGetPhysicalDeviceOpticalFlowImageFormatsNV : DecodedCommandBase<args::GetPhysicalDeviceOpticalFlowImageFormatsNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkOpticalFlowImageFormatInfoNV>* pOpticalFlowImageFormatInfo{ &args.pOpticalFlowImageFormatInfo };
    PointerDecoder<uint32_t>& pFormatCount{ args.pFormatCount };
    StructPointerDecoder<Decoded_VkOpticalFlowImageFormatPropertiesNV>* pImageFormatProperties{ &args.pImageFormatProperties };
};

struct Decoded_vkCreateOpticalFlowSessionNV : DecodedCommandBase<args::CreateOpticalFlowSessionNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkOpticalFlowSessionCreateInfoNV>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkOpticalFlowSessionNV>& pSession{ args.pSession };
};

struct Decoded_vkDestroyOpticalFlowSessionNV : DecodedCommandBase<args::DestroyOpticalFlowSessionNV>
{
    format::HandleId& device{ args.device };
    format::HandleId& session{ args.session };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkBindOpticalFlowSessionImageNV : DecodedCommandBase<args::BindOpticalFlowSessionImageNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& session{ args.session };
    format::HandleId& view{ args.view };
};

struct Decoded_vkCmdOpticalFlowExecuteNV : DecodedCommandBase<args::CmdOpticalFlowExecuteNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& session{ args.session };
    StructPointerDecoder<Decoded_VkOpticalFlowExecuteInfoNV>* pExecuteInfo{ &args.pExecuteInfo };
};

struct Decoded_vkAntiLagUpdateAMD : DecodedCommandBase<args::AntiLagUpdateAMD>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAntiLagDataAMD>* pData{ &args.pData };
};

struct Decoded_vkCreateShadersEXT : DecodedCommandBase<args::CreateShadersEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkShaderCreateInfoEXT>* pCreateInfos{ &args.pCreateInfos };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkShaderEXT>& pShaders{ args.pShaders };
};

struct Decoded_vkDestroyShaderEXT : DecodedCommandBase<args::DestroyShaderEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& shader{ args.shader };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkGetShaderBinaryDataEXT : DecodedCommandBase<args::GetShaderBinaryDataEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& shader{ args.shader };
    PointerDecoder<size_t>& pDataSize{ args.pDataSize };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdBindShadersEXT : DecodedCommandBase<args::CmdBindShadersEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    PointerDecoder<VkShaderStageFlagBits>& pStages{ args.pStages };
    HandlePointerDecoder<VkShaderEXT>& pShaders{ args.pShaders };
};

struct Decoded_vkCmdSetDepthClampRangeEXT : DecodedCommandBase<args::CmdSetDepthClampRangeEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDepthClampRangeEXT>* pDepthClampRange{ &args.pDepthClampRange };
};

struct Decoded_vkGetFramebufferTilePropertiesQCOM : DecodedCommandBase<args::GetFramebufferTilePropertiesQCOM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& framebuffer{ args.framebuffer };
    PointerDecoder<uint32_t>& pPropertiesCount{ args.pPropertiesCount };
    StructPointerDecoder<Decoded_VkTilePropertiesQCOM>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetDynamicRenderingTilePropertiesQCOM : DecodedCommandBase<args::GetDynamicRenderingTilePropertiesQCOM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkRenderingInfo>* pRenderingInfo{ &args.pRenderingInfo };
    StructPointerDecoder<Decoded_VkTilePropertiesQCOM>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceCooperativeVectorPropertiesEXT : DecodedCommandBase<args::GetPhysicalDeviceCooperativeVectorPropertiesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkCooperativeVectorPropertiesEXT>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceCooperativeVectorPropertiesNV : DecodedCommandBase<args::GetPhysicalDeviceCooperativeVectorPropertiesNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkCooperativeVectorPropertiesEXT>* pProperties{ &args.pProperties };
};

struct Decoded_vkConvertCooperativeVectorMatrixEXT : DecodedCommandBase<args::ConvertCooperativeVectorMatrixEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT>* pInfo{ &args.pInfo };
};

struct Decoded_vkConvertCooperativeVectorMatrixNV : DecodedCommandBase<args::ConvertCooperativeVectorMatrixNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdConvertCooperativeVectorMatrixEXT : DecodedCommandBase<args::CmdConvertCooperativeVectorMatrixEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT>* pInfos{ &args.pInfos };
};

struct Decoded_vkCmdConvertCooperativeVectorMatrixNV : DecodedCommandBase<args::CmdConvertCooperativeVectorMatrixNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT>* pInfos{ &args.pInfos };
};

struct Decoded_vkSetLatencySleepModeNV : DecodedCommandBase<args::SetLatencySleepModeNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkLatencySleepModeInfoNV>* pSleepModeInfo{ &args.pSleepModeInfo };
};

struct Decoded_vkLatencySleepNV : DecodedCommandBase<args::LatencySleepNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkLatencySleepInfoNV>* pSleepInfo{ &args.pSleepInfo };
};

struct Decoded_vkSetLatencyMarkerNV : DecodedCommandBase<args::SetLatencyMarkerNV>
{
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkSetLatencyMarkerInfoNV>* pLatencyMarkerInfo{ &args.pLatencyMarkerInfo };
};

struct Decoded_vkGetLatencyTimingsNV : DecodedCommandBase<args::GetLatencyTimingsNV>
{
    format::HandleId& device{ args.device };
    format::HandleId& swapchain{ args.swapchain };
    StructPointerDecoder<Decoded_VkGetLatencyMarkerInfoNV>* pLatencyMarkerInfo{ &args.pLatencyMarkerInfo };
};

struct Decoded_vkQueueNotifyOutOfBandNV : DecodedCommandBase<args::QueueNotifyOutOfBandNV>
{
    format::HandleId& queue{ args.queue };
    StructPointerDecoder<Decoded_VkOutOfBandQueueTypeInfoNV>* pQueueTypeInfo{ &args.pQueueTypeInfo };
};

struct Decoded_vkCreateDataGraphPipelinesARM : DecodedCommandBase<args::CreateDataGraphPipelinesARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& deferredOperation{ args.deferredOperation };
    format::HandleId& pipelineCache{ args.pipelineCache };
    StructPointerDecoder<Decoded_VkDataGraphPipelineCreateInfoARM>* pCreateInfos{ &args.pCreateInfos };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPipeline>& pPipelines{ args.pPipelines };
};

struct Decoded_vkCreateDataGraphPipelineSessionARM : DecodedCommandBase<args::CreateDataGraphPipelineSessionARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionCreateInfoARM>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkDataGraphPipelineSessionARM>& pSession{ args.pSession };
};

struct Decoded_vkGetDataGraphPipelineSessionBindPointRequirementsARM : DecodedCommandBase<args::GetDataGraphPipelineSessionBindPointRequirementsARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionBindPointRequirementsInfoARM>* pInfo{ &args.pInfo };
    PointerDecoder<uint32_t>& pBindPointRequirementCount{ args.pBindPointRequirementCount };
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionBindPointRequirementARM>* pBindPointRequirements{ &args.pBindPointRequirements };
};

struct Decoded_vkGetDataGraphPipelineSessionMemoryRequirementsARM : DecodedCommandBase<args::GetDataGraphPipelineSessionMemoryRequirementsARM>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionMemoryRequirementsInfoARM>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkBindDataGraphPipelineSessionMemoryARM : DecodedCommandBase<args::BindDataGraphPipelineSessionMemoryARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkBindDataGraphPipelineSessionMemoryInfoARM>* pBindInfos{ &args.pBindInfos };
};

struct Decoded_vkDestroyDataGraphPipelineSessionARM : DecodedCommandBase<args::DestroyDataGraphPipelineSessionARM>
{
    format::HandleId& device{ args.device };
    format::HandleId& session{ args.session };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCmdDispatchDataGraphARM : DecodedCommandBase<args::CmdDispatchDataGraphARM>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& session{ args.session };
    StructPointerDecoder<Decoded_VkDataGraphPipelineDispatchInfoARM>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetDataGraphPipelineAvailablePropertiesARM : DecodedCommandBase<args::GetDataGraphPipelineAvailablePropertiesARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDataGraphPipelineInfoARM>* pPipelineInfo{ &args.pPipelineInfo };
    PointerDecoder<uint32_t>& pPropertiesCount{ args.pPropertiesCount };
    PointerDecoder<VkDataGraphPipelinePropertyARM>& pProperties{ args.pProperties };
};

struct Decoded_vkGetDataGraphPipelinePropertiesARM : DecodedCommandBase<args::GetDataGraphPipelinePropertiesARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkDataGraphPipelineInfoARM>* pPipelineInfo{ &args.pPipelineInfo };
    StructPointerDecoder<Decoded_VkDataGraphPipelinePropertyQueryResultARM>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM : DecodedCommandBase<args::GetPhysicalDeviceQueueFamilyDataGraphPropertiesARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pQueueFamilyDataGraphPropertyCount{ args.pQueueFamilyDataGraphPropertyCount };
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM>* pQueueFamilyDataGraphProperties{ &args.pQueueFamilyDataGraphProperties };
};

struct Decoded_vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM : DecodedCommandBase<args::GetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM>
{
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM>* pQueueFamilyDataGraphProcessingEngineInfo{ &args.pQueueFamilyDataGraphProcessingEngineInfo };
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphProcessingEnginePropertiesARM>* pQueueFamilyDataGraphProcessingEngineProperties{ &args.pQueueFamilyDataGraphProcessingEngineProperties };
};

struct Decoded_vkCmdSetAttachmentFeedbackLoopEnableEXT : DecodedCommandBase<args::CmdSetAttachmentFeedbackLoopEnableEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdBindTileMemoryQCOM : DecodedCommandBase<args::CmdBindTileMemoryQCOM>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkTileMemoryBindInfoQCOM>* pTileMemoryBindInfo{ &args.pTileMemoryBindInfo };
};

struct Decoded_vkCmdDecompressMemoryEXT : DecodedCommandBase<args::CmdDecompressMemoryEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkDecompressMemoryInfoEXT>* pDecompressMemoryInfoEXT{ &args.pDecompressMemoryInfoEXT };
};

struct Decoded_vkCmdDecompressMemoryIndirectCountEXT : DecodedCommandBase<args::CmdDecompressMemoryIndirectCountEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkGetPartitionedAccelerationStructuresBuildSizesNV : DecodedCommandBase<args::GetPartitionedAccelerationStructuresBuildSizesNV>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkPartitionedAccelerationStructureInstancesInputNV>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildSizesInfoKHR>* pSizeInfo{ &args.pSizeInfo };
};

struct Decoded_vkCmdBuildPartitionedAccelerationStructuresNV : DecodedCommandBase<args::CmdBuildPartitionedAccelerationStructuresNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBuildPartitionedAccelerationStructureInfoNV>* pBuildInfo{ &args.pBuildInfo };
};

struct Decoded_vkGetGeneratedCommandsMemoryRequirementsEXT : DecodedCommandBase<args::GetGeneratedCommandsMemoryRequirementsEXT>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkGeneratedCommandsMemoryRequirementsInfoEXT>* pInfo{ &args.pInfo };
    StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements{ &args.pMemoryRequirements };
};

struct Decoded_vkCmdPreprocessGeneratedCommandsEXT : DecodedCommandBase<args::CmdPreprocessGeneratedCommandsEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT>* pGeneratedCommandsInfo{ &args.pGeneratedCommandsInfo };
    format::HandleId& stateCommandBuffer{ args.stateCommandBuffer };
};

struct Decoded_vkCmdExecuteGeneratedCommandsEXT : DecodedCommandBase<args::CmdExecuteGeneratedCommandsEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT>* pGeneratedCommandsInfo{ &args.pGeneratedCommandsInfo };
};

struct Decoded_vkCreateIndirectCommandsLayoutEXT : DecodedCommandBase<args::CreateIndirectCommandsLayoutEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkIndirectCommandsLayoutCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkIndirectCommandsLayoutEXT>& pIndirectCommandsLayout{ args.pIndirectCommandsLayout };
};

struct Decoded_vkDestroyIndirectCommandsLayoutEXT : DecodedCommandBase<args::DestroyIndirectCommandsLayoutEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& indirectCommandsLayout{ args.indirectCommandsLayout };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCreateIndirectExecutionSetEXT : DecodedCommandBase<args::CreateIndirectExecutionSetEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkIndirectExecutionSetCreateInfoEXT>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkIndirectExecutionSetEXT>& pIndirectExecutionSet{ args.pIndirectExecutionSet };
};

struct Decoded_vkDestroyIndirectExecutionSetEXT : DecodedCommandBase<args::DestroyIndirectExecutionSetEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& indirectExecutionSet{ args.indirectExecutionSet };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkUpdateIndirectExecutionSetPipelineEXT : DecodedCommandBase<args::UpdateIndirectExecutionSetPipelineEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& indirectExecutionSet{ args.indirectExecutionSet };
    StructPointerDecoder<Decoded_VkWriteIndirectExecutionSetPipelineEXT>* pExecutionSetWrites{ &args.pExecutionSetWrites };
};

struct Decoded_vkUpdateIndirectExecutionSetShaderEXT : DecodedCommandBase<args::UpdateIndirectExecutionSetShaderEXT>
{
    format::HandleId& device{ args.device };
    format::HandleId& indirectExecutionSet{ args.indirectExecutionSet };
    StructPointerDecoder<Decoded_VkWriteIndirectExecutionSetShaderEXT>* pExecutionSetWrites{ &args.pExecutionSetWrites };
};

struct Decoded_vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV : DecodedCommandBase<args::GetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkCooperativeMatrixFlexibleDimensionsPropertiesNV>* pProperties{ &args.pProperties };
};

struct Decoded_vkGetMemoryMetalHandleEXT : DecodedCommandBase<args::GetMemoryMetalHandleEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkMemoryGetMetalHandleInfoEXT>* pGetMetalHandleInfo{ &args.pGetMetalHandleInfo };
    PointerDecoder<uint64_t, void*>& pHandle{ args.pHandle };
};

struct Decoded_vkGetMemoryMetalHandlePropertiesEXT : DecodedCommandBase<args::GetMemoryMetalHandlePropertiesEXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    uint64_t& pHandle{ args.pHandle };
    StructPointerDecoder<Decoded_VkMemoryMetalHandlePropertiesEXT>* pMemoryMetalHandleProperties{ &args.pMemoryMetalHandleProperties };
};

struct Decoded_vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM : DecodedCommandBase<args::EnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    PointerDecoder<uint32_t>& pCounterCount{ args.pCounterCount };
    StructPointerDecoder<Decoded_VkPerformanceCounterARM>* pCounters{ &args.pCounters };
    StructPointerDecoder<Decoded_VkPerformanceCounterDescriptionARM>* pCounterDescriptions{ &args.pCounterDescriptions };
};

struct Decoded_vkCmdEndRendering2EXT : DecodedCommandBase<args::CmdEndRendering2EXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkRenderingEndInfoKHR>* pRenderingEndInfo{ &args.pRenderingEndInfo };
};

struct Decoded_vkCmdBeginCustomResolveEXT : DecodedCommandBase<args::CmdBeginCustomResolveEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkBeginCustomResolveInfoEXT>* pBeginCustomResolveInfo{ &args.pBeginCustomResolveInfo };
};

struct Decoded_vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM : DecodedCommandBase<args::GetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM>* pQueueFamilyDataGraphProperties{ &args.pQueueFamilyDataGraphProperties };
    StructPointerDecoder<Decoded_VkDataGraphOpticalFlowImageFormatInfoARM>* pOpticalFlowImageFormatInfo{ &args.pOpticalFlowImageFormatInfo };
    PointerDecoder<uint32_t>& pFormatCount{ args.pFormatCount };
    StructPointerDecoder<Decoded_VkDataGraphOpticalFlowImageFormatPropertiesARM>* pImageFormatProperties{ &args.pImageFormatProperties };
};

struct Decoded_vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM : DecodedCommandBase<args::GetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM>* pQueueFamilyDataGraphProperties{ &args.pQueueFamilyDataGraphProperties };
    StructPointerDecoder<Decoded_VkBaseOutStructure>* pProperties{ &args.pProperties };
};

struct Decoded_vkCmdSetComputeOccupancyPriorityNV : DecodedCommandBase<args::CmdSetComputeOccupancyPriorityNV>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkComputeOccupancyPriorityParametersNV>* pParameters{ &args.pParameters };
};

struct Decoded_vkGetPhysicalDeviceCooperativeMatrixProperties2EXT : DecodedCommandBase<args::GetPhysicalDeviceCooperativeMatrixProperties2EXT>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& physicalDevice{ args.physicalDevice };
    StructPointerDecoder<Decoded_VkPhysicalDeviceCooperativeMatrixInfo2EXT>* pCooperativeMatrixInfo{ &args.pCooperativeMatrixInfo };
    PointerDecoder<uint32_t>& pPropertyCount{ args.pPropertyCount };
    StructPointerDecoder<Decoded_VkCooperativeMatrixProperties2EXT>* pProperties{ &args.pProperties };
};

struct Decoded_vkCmdSetPrimitiveRestartIndexEXT : DecodedCommandBase<args::CmdSetPrimitiveRestartIndexEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCreateAccelerationStructureKHR : DecodedCommandBase<args::CreateAccelerationStructureKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoKHR>* pCreateInfo{ &args.pCreateInfo };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkAccelerationStructureKHR>& pAccelerationStructure{ args.pAccelerationStructure };
};

struct Decoded_vkDestroyAccelerationStructureKHR : DecodedCommandBase<args::DestroyAccelerationStructureKHR>
{
    format::HandleId& device{ args.device };
    format::HandleId& accelerationStructure{ args.accelerationStructure };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
};

struct Decoded_vkCmdBuildAccelerationStructuresKHR : DecodedCommandBase<args::CmdBuildAccelerationStructuresKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos{ &args.pInfos };
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>* ppBuildRangeInfos{ &args.ppBuildRangeInfos };
};

struct Decoded_vkCmdBuildAccelerationStructuresIndirectKHR : DecodedCommandBase<args::CmdBuildAccelerationStructuresIndirectKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos{ &args.pInfos };
    PointerDecoder<VkDeviceAddress>& pIndirectDeviceAddresses{ args.pIndirectDeviceAddresses };
    PointerDecoder<uint32_t>& pIndirectStrides{ args.pIndirectStrides };
    PointerDecoder<uint32_t*>& ppMaxPrimitiveCounts{ args.ppMaxPrimitiveCounts };
};

struct Decoded_vkCopyAccelerationStructureToMemoryKHR : DecodedCommandBase<args::CopyAccelerationStructureToMemoryKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& deferredOperation{ args.deferredOperation };
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureToMemoryInfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCopyMemoryToAccelerationStructureKHR : DecodedCommandBase<args::CopyMemoryToAccelerationStructureKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& deferredOperation{ args.deferredOperation };
    StructPointerDecoder<Decoded_VkCopyMemoryToAccelerationStructureInfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkWriteAccelerationStructuresPropertiesKHR : DecodedCommandBase<args::WriteAccelerationStructuresPropertiesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    HandlePointerDecoder<VkAccelerationStructureKHR>& pAccelerationStructures{ args.pAccelerationStructures };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdCopyAccelerationStructureKHR : DecodedCommandBase<args::CmdCopyAccelerationStructureKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdCopyAccelerationStructureToMemoryKHR : DecodedCommandBase<args::CmdCopyAccelerationStructureToMemoryKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureToMemoryInfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdCopyMemoryToAccelerationStructureKHR : DecodedCommandBase<args::CmdCopyMemoryToAccelerationStructureKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkCopyMemoryToAccelerationStructureInfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkGetAccelerationStructureDeviceAddressKHR : DecodedCommandBase<args::GetAccelerationStructureDeviceAddressKHR>
{
    VkDeviceAddress& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAccelerationStructureDeviceAddressInfoKHR>* pInfo{ &args.pInfo };
};

struct Decoded_vkCmdWriteAccelerationStructuresPropertiesKHR : DecodedCommandBase<args::CmdWriteAccelerationStructuresPropertiesKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    HandlePointerDecoder<VkAccelerationStructureKHR>& pAccelerationStructures{ args.pAccelerationStructures };
    format::HandleId& queryPool{ args.queryPool };
};

struct Decoded_vkGetDeviceAccelerationStructureCompatibilityKHR : DecodedCommandBase<args::GetDeviceAccelerationStructureCompatibilityKHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAccelerationStructureVersionInfoKHR>* pVersionInfo{ &args.pVersionInfo };
    PointerDecoder<VkAccelerationStructureCompatibilityKHR>& pCompatibility{ args.pCompatibility };
};

struct Decoded_vkGetAccelerationStructureBuildSizesKHR : DecodedCommandBase<args::GetAccelerationStructureBuildSizesKHR>
{
    format::HandleId& device{ args.device };
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pBuildInfo{ &args.pBuildInfo };
    PointerDecoder<uint32_t>& pMaxPrimitiveCounts{ args.pMaxPrimitiveCounts };
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildSizesInfoKHR>* pSizeInfo{ &args.pSizeInfo };
};

struct Decoded_vkCmdTraceRaysKHR : DecodedCommandBase<args::CmdTraceRaysKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pRaygenShaderBindingTable{ &args.pRaygenShaderBindingTable };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pMissShaderBindingTable{ &args.pMissShaderBindingTable };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pHitShaderBindingTable{ &args.pHitShaderBindingTable };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pCallableShaderBindingTable{ &args.pCallableShaderBindingTable };
};

struct Decoded_vkCreateRayTracingPipelinesKHR : DecodedCommandBase<args::CreateRayTracingPipelinesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& deferredOperation{ args.deferredOperation };
    format::HandleId& pipelineCache{ args.pipelineCache };
    StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoKHR>* pCreateInfos{ &args.pCreateInfos };
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator{ &args.pAllocator };
    HandlePointerDecoder<VkPipeline>& pPipelines{ args.pPipelines };
};

struct Decoded_vkGetRayTracingCaptureReplayShaderGroupHandlesKHR : DecodedCommandBase<args::GetRayTracingCaptureReplayShaderGroupHandlesKHR>
{
    VkResult& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipeline{ args.pipeline };
    PointerDecoder<uint8_t>& pData{ args.pData };
};

struct Decoded_vkCmdTraceRaysIndirectKHR : DecodedCommandBase<args::CmdTraceRaysIndirectKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pRaygenShaderBindingTable{ &args.pRaygenShaderBindingTable };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pMissShaderBindingTable{ &args.pMissShaderBindingTable };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pHitShaderBindingTable{ &args.pHitShaderBindingTable };
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pCallableShaderBindingTable{ &args.pCallableShaderBindingTable };
};

struct Decoded_vkGetRayTracingShaderGroupStackSizeKHR : DecodedCommandBase<args::GetRayTracingShaderGroupStackSizeKHR>
{
    VkDeviceSize& decoded_result{ args.result };
    format::HandleId& device{ args.device };
    format::HandleId& pipeline{ args.pipeline };
};

struct Decoded_vkCmdSetRayTracingPipelineStackSizeKHR : DecodedCommandBase<args::CmdSetRayTracingPipelineStackSizeKHR>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDrawMeshTasksEXT : DecodedCommandBase<args::CmdDrawMeshTasksEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
};

struct Decoded_vkCmdDrawMeshTasksIndirectEXT : DecodedCommandBase<args::CmdDrawMeshTasksIndirectEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
};

struct Decoded_vkCmdDrawMeshTasksIndirectCountEXT : DecodedCommandBase<args::CmdDrawMeshTasksIndirectCountEXT>
{
    format::HandleId& commandBuffer{ args.commandBuffer };
    format::HandleId& buffer{ args.buffer };
    format::HandleId& countBuffer{ args.countBuffer };
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_GENERATED_VULKAN_COMMAND_DECODERS_H
