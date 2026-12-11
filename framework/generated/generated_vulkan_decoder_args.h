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

#ifndef  GFXRECON_GENERATED_VULKAN_DECODER_ARGS_H
#define  GFXRECON_GENERATED_VULKAN_DECODER_ARGS_H

#include "decode/custom_vulkan_struct_decoders.h"
#include "decode/decode_allocator.h"
#include "decode/handle_pointer_decoder.h"
#include "decode/pointer_decoder.h"
#include "decode/string_array_decoder.h"
#include "decode/string_decoder.h"
#include "decode/struct_pointer_decoder.h"
#include "decode/vulkan_pnext_node.h"
#include "format/format.h"
#include "generated/generated_vulkan_struct_decoders.h"
#include "util/defines.h"
#include "util/monotonic_allocator.h"

#include "vulkan/vulkan.h"
#include "vk_video/vulkan_video_codec_h264std.h"
#include "vk_video/vulkan_video_codec_h264std_decode.h"
#include "vk_video/vulkan_video_codec_h264std_encode.h"
#include "vk_video/vulkan_video_codec_h265std.h"
#include "vk_video/vulkan_video_codec_h265std_decode.h"
#include "vk_video/vulkan_video_codec_h265std_encode.h"
#include "vk_video/vulkan_video_codecs_common.h"

#include <tuple>

#ifdef WIN32
#ifdef CreateEvent
#undef CreateEvent
#endif
#ifdef CreateSemaphore
#undef CreateSemaphore
#endif
#endif

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)
GFXRECON_BEGIN_NAMESPACE(args)

struct CreateInstance
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    StructPointerDecoder<Decoded_VkInstanceCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkInstance> pInstance;

    auto GetTuple() const { return std::tie(result, pCreateInfo, pAllocator, pInstance); }
};


struct DestroyInstance
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(instance, pAllocator); }
};


struct EnumeratePhysicalDevices
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    PointerDecoder<uint32_t> pPhysicalDeviceCount;
    HandlePointerDecoder<VkPhysicalDevice> pPhysicalDevices;

    auto GetTuple() const { return std::tie(result, instance, pPhysicalDeviceCount, pPhysicalDevices); }
};


struct GetPhysicalDeviceFeatures
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures> pFeatures;

    auto GetTuple() const { return std::tie(physicalDevice, pFeatures); }
};


struct GetPhysicalDeviceFormatProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkFormat format;
    StructPointerDecoder<Decoded_VkFormatProperties> pFormatProperties;

    auto GetTuple() const { return std::tie(physicalDevice, format, pFormatProperties); }
};


struct GetPhysicalDeviceImageFormatProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    VkFormat format;
    VkImageType type;
    VkImageTiling tiling;
    VkImageUsageFlags usage;
    VkImageCreateFlags flags;
    StructPointerDecoder<Decoded_VkImageFormatProperties> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, format, type, tiling, usage, flags, pImageFormatProperties); }
};


struct GetPhysicalDeviceProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pProperties); }
};


struct GetPhysicalDeviceQueueFamilyProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pQueueFamilyPropertyCount;
    StructPointerDecoder<Decoded_VkQueueFamilyProperties> pQueueFamilyProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); }
};


struct GetPhysicalDeviceMemoryProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties> pMemoryProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pMemoryProperties); }
};


struct CreateDevice
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkDeviceCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDevice> pDevice;

    auto GetTuple() const { return std::tie(result, physicalDevice, pCreateInfo, pAllocator, pDevice); }
};


struct DestroyDevice
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pAllocator); }
};


struct GetDeviceQueue
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t queueFamilyIndex;
    uint32_t queueIndex;
    HandlePointerDecoder<VkQueue> pQueue;

    auto GetTuple() const { return std::tie(device, queueFamilyIndex, queueIndex, pQueue); }
};


struct QueueSubmit
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    uint32_t submitCount;
    StructPointerDecoder<Decoded_VkSubmitInfo> pSubmits;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, queue, submitCount, pSubmits, fence); }
};


struct QueueWaitIdle
{
    VkResult result;
    format::HandleId queue;

    auto GetTuple() const { return std::tie(result, queue); }
};


struct DeviceWaitIdle
{
    VkResult result;
    format::HandleId device;

    auto GetTuple() const { return std::tie(result, device); }
};


struct AllocateMemory
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryAllocateInfo> pAllocateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDeviceMemory> pMemory;

    auto GetTuple() const { return std::tie(result, device, pAllocateInfo, pAllocator, pMemory); }
};


struct FreeMemory
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId memory;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, memory, pAllocator); }
};


struct MapMemory
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId memory;
    VkDeviceSize offset;
    VkDeviceSize size;
    VkMemoryMapFlags flags;
    PointerDecoder<uint64_t, void*> ppData;

    auto GetTuple() const { return std::tie(result, device, memory, offset, size, flags, ppData); }
};


struct UnmapMemory
{
    format::HandleId device;
    format::HandleId memory;

    auto GetTuple() const { return std::tie(device, memory); }
};


struct FlushMappedMemoryRanges
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t memoryRangeCount;
    StructPointerDecoder<Decoded_VkMappedMemoryRange> pMemoryRanges;

    auto GetTuple() const { return std::tie(result, device, memoryRangeCount, pMemoryRanges); }
};


struct InvalidateMappedMemoryRanges
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t memoryRangeCount;
    StructPointerDecoder<Decoded_VkMappedMemoryRange> pMemoryRanges;

    auto GetTuple() const { return std::tie(result, device, memoryRangeCount, pMemoryRanges); }
};


struct GetDeviceMemoryCommitment
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId memory;
    PointerDecoder<VkDeviceSize> pCommittedMemoryInBytes;

    auto GetTuple() const { return std::tie(device, memory, pCommittedMemoryInBytes); }
};


struct BindBufferMemory
{
    VkResult result;
    format::HandleId device;
    format::HandleId buffer;
    format::HandleId memory;
    VkDeviceSize memoryOffset;

    auto GetTuple() const { return std::tie(result, device, buffer, memory, memoryOffset); }
};


struct BindImageMemory
{
    VkResult result;
    format::HandleId device;
    format::HandleId image;
    format::HandleId memory;
    VkDeviceSize memoryOffset;

    auto GetTuple() const { return std::tie(result, device, image, memory, memoryOffset); }
};


struct GetBufferMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId buffer;
    StructPointerDecoder<Decoded_VkMemoryRequirements> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, buffer, pMemoryRequirements); }
};


struct GetImageMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkMemoryRequirements> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, image, pMemoryRequirements); }
};


struct GetImageSparseMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, image, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};


struct GetPhysicalDeviceSparseImageFormatProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkFormat format;
    VkImageType type;
    VkSampleCountFlagBits samples;
    VkImageUsageFlags usage;
    VkImageTiling tiling;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, format, type, samples, usage, tiling, pPropertyCount, pProperties); }
};


struct QueueBindSparse
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindSparseInfo> pBindInfo;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, queue, bindInfoCount, pBindInfo, fence); }
};


struct CreateFence
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkFenceCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkFence> pFence;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pFence); }
};


struct DestroyFence
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId fence;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, fence, pAllocator); }
};


struct ResetFences
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t fenceCount;
    HandlePointerDecoder<VkFence> pFences;

    auto GetTuple() const { return std::tie(result, device, fenceCount, pFences); }
};


struct GetFenceStatus
{
    VkResult result;
    format::HandleId device;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, device, fence); }
};


struct WaitForFences
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t fenceCount;
    HandlePointerDecoder<VkFence> pFences;
    VkBool32 waitAll;
    uint64_t timeout;

    auto GetTuple() const { return std::tie(result, device, fenceCount, pFences, waitAll, timeout); }
};


struct CreateSemaphore
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSemaphore> pSemaphore;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSemaphore); }
};


struct DestroySemaphore
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId semaphore;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, semaphore, pAllocator); }
};


struct CreateQueryPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkQueryPoolCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkQueryPool> pQueryPool;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pQueryPool); }
};


struct DestroyQueryPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId queryPool;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, queryPool, pAllocator); }
};


struct GetQueryPoolResults
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;
    VkDeviceSize stride;
    VkQueryResultFlags flags;

    auto GetTuple() const { return std::tie(result, device, queryPool, firstQuery, queryCount, dataSize, pData, stride, flags); }
};


struct CreateBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkBuffer> pBuffer;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pBuffer); }
};


struct DestroyBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId buffer;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, buffer, pAllocator); }
};


struct CreateImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkImage> pImage;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pImage); }
};


struct DestroyImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, image, pAllocator); }
};


struct GetImageSubresourceLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageSubresource> pSubresource;
    StructPointerDecoder<Decoded_VkSubresourceLayout> pLayout;

    auto GetTuple() const { return std::tie(device, image, pSubresource, pLayout); }
};


struct CreateImageView
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageViewCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkImageView> pView;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pView); }
};


struct DestroyImageView
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId imageView;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, imageView, pAllocator); }
};


struct CreateCommandPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCommandPoolCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkCommandPool> pCommandPool;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pCommandPool); }
};


struct DestroyCommandPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId commandPool;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, commandPool, pAllocator); }
};


struct ResetCommandPool
{
    VkResult result;
    format::HandleId device;
    format::HandleId commandPool;
    VkCommandPoolResetFlags flags;

    auto GetTuple() const { return std::tie(result, device, commandPool, flags); }
};


struct AllocateCommandBuffers
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCommandBufferAllocateInfo> pAllocateInfo;
    HandlePointerDecoder<VkCommandBuffer> pCommandBuffers;

    auto GetTuple() const { return std::tie(result, device, pAllocateInfo, pCommandBuffers); }
};


struct FreeCommandBuffers
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId commandPool;
    uint32_t commandBufferCount;
    HandlePointerDecoder<VkCommandBuffer> pCommandBuffers;

    auto GetTuple() const { return std::tie(device, commandPool, commandBufferCount, pCommandBuffers); }
};


struct BeginCommandBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCommandBufferBeginInfo> pBeginInfo;

    auto GetTuple() const { return std::tie(result, commandBuffer, pBeginInfo); }
};


struct EndCommandBuffer
{
    VkResult result;
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(result, commandBuffer); }
};


struct ResetCommandBuffer
{
    VkResult result;
    format::HandleId commandBuffer;
    VkCommandBufferResetFlags flags;

    auto GetTuple() const { return std::tie(result, commandBuffer, flags); }
};


struct CmdCopyBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcBuffer;
    format::HandleId dstBuffer;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkBufferCopy> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcBuffer, dstBuffer, regionCount, pRegions); }
};


struct CmdCopyImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcImage;
    VkImageLayout srcImageLayout;
    format::HandleId dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkImageCopy> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions); }
};


struct CmdCopyBufferToImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcBuffer;
    format::HandleId dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkBufferImageCopy> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions); }
};


struct CmdCopyImageToBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcImage;
    VkImageLayout srcImageLayout;
    format::HandleId dstBuffer;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkBufferImageCopy> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions); }
};


struct CmdUpdateBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    VkDeviceSize dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(commandBuffer, dstBuffer, dstOffset, dataSize, pData); }
};


struct CmdFillBuffer
{
    format::HandleId commandBuffer;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    VkDeviceSize size;
    uint32_t data;

    auto GetTuple() const { return std::tie(commandBuffer, dstBuffer, dstOffset, size, data); }
};


struct CmdPipelineBarrier
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineStageFlags srcStageMask;
    VkPipelineStageFlags dstStageMask;
    VkDependencyFlags dependencyFlags;
    uint32_t memoryBarrierCount;
    StructPointerDecoder<Decoded_VkMemoryBarrier> pMemoryBarriers;
    uint32_t bufferMemoryBarrierCount;
    StructPointerDecoder<Decoded_VkBufferMemoryBarrier> pBufferMemoryBarriers;
    uint32_t imageMemoryBarrierCount;
    StructPointerDecoder<Decoded_VkImageMemoryBarrier> pImageMemoryBarriers;

    auto GetTuple() const { return std::tie(commandBuffer, srcStageMask, dstStageMask, dependencyFlags, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers); }
};


struct CmdBeginQuery
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t query;
    VkQueryControlFlags flags;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, query, flags); }
};


struct CmdEndQuery
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t query;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, query); }
};


struct CmdResetQueryPool
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, firstQuery, queryCount); }
};


struct CmdWriteTimestamp
{
    format::HandleId commandBuffer;
    VkPipelineStageFlagBits pipelineStage;
    format::HandleId queryPool;
    uint32_t query;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineStage, queryPool, query); }
};


struct CmdCopyQueryPoolResults
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    VkDeviceSize stride;
    VkQueryResultFlags flags;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, firstQuery, queryCount, dstBuffer, dstOffset, stride, flags); }
};


struct CmdExecuteCommands
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t commandBufferCount;
    HandlePointerDecoder<VkCommandBuffer> pCommandBuffers;

    auto GetTuple() const { return std::tie(commandBuffer, commandBufferCount, pCommandBuffers); }
};


struct CreateEvent
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkEventCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkEvent> pEvent;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pEvent); }
};


struct DestroyEvent
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId event;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, event, pAllocator); }
};


struct GetEventStatus
{
    VkResult result;
    format::HandleId device;
    format::HandleId event;

    auto GetTuple() const { return std::tie(result, device, event); }
};


struct SetEvent
{
    VkResult result;
    format::HandleId device;
    format::HandleId event;

    auto GetTuple() const { return std::tie(result, device, event); }
};


struct ResetEvent
{
    VkResult result;
    format::HandleId device;
    format::HandleId event;

    auto GetTuple() const { return std::tie(result, device, event); }
};


struct CreateBufferView
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferViewCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkBufferView> pView;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pView); }
};


struct DestroyBufferView
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId bufferView;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, bufferView, pAllocator); }
};


struct CreateShaderModule
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkShaderModuleCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkShaderModule> pShaderModule;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pShaderModule); }
};


struct DestroyShaderModule
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId shaderModule;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, shaderModule, pAllocator); }
};


struct CreatePipelineCache
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineCacheCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipelineCache> pPipelineCache;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pPipelineCache); }
};


struct DestroyPipelineCache
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId pipelineCache;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pipelineCache, pAllocator); }
};


struct GetPipelineCacheData
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipelineCache;
    PointerDecoder<size_t> pDataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pipelineCache, pDataSize, pData); }
};


struct MergePipelineCaches
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId dstCache;
    uint32_t srcCacheCount;
    HandlePointerDecoder<VkPipelineCache> pSrcCaches;

    auto GetTuple() const { return std::tie(result, device, dstCache, srcCacheCount, pSrcCaches); }
};


struct CreateComputePipelines
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipelineCache;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkComputePipelineCreateInfo> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipeline> pPipelines;

    auto GetTuple() const { return std::tie(result, device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines); }
};


struct DestroyPipeline
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId pipeline;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pipeline, pAllocator); }
};


struct CreatePipelineLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineLayoutCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipelineLayout> pPipelineLayout;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pPipelineLayout); }
};


struct DestroyPipelineLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId pipelineLayout;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pipelineLayout, pAllocator); }
};


struct CreateSampler
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSamplerCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSampler> pSampler;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSampler); }
};


struct DestroySampler
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId sampler;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, sampler, pAllocator); }
};


struct CreateDescriptorSetLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDescriptorSetLayout> pSetLayout;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSetLayout); }
};


struct DestroyDescriptorSetLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorSetLayout;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, descriptorSetLayout, pAllocator); }
};


struct CreateDescriptorPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorPoolCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDescriptorPool> pDescriptorPool;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pDescriptorPool); }
};


struct DestroyDescriptorPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorPool;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, descriptorPool, pAllocator); }
};


struct ResetDescriptorPool
{
    VkResult result;
    format::HandleId device;
    format::HandleId descriptorPool;
    VkDescriptorPoolResetFlags flags;

    auto GetTuple() const { return std::tie(result, device, descriptorPool, flags); }
};


struct AllocateDescriptorSets
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetAllocateInfo> pAllocateInfo;
    HandlePointerDecoder<VkDescriptorSet> pDescriptorSets;

    auto GetTuple() const { return std::tie(result, device, pAllocateInfo, pDescriptorSets); }
};


struct FreeDescriptorSets
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId descriptorPool;
    uint32_t descriptorSetCount;
    HandlePointerDecoder<VkDescriptorSet> pDescriptorSets;

    auto GetTuple() const { return std::tie(result, device, descriptorPool, descriptorSetCount, pDescriptorSets); }
};


struct UpdateDescriptorSets
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t descriptorWriteCount;
    StructPointerDecoder<Decoded_VkWriteDescriptorSet> pDescriptorWrites;
    uint32_t descriptorCopyCount;
    StructPointerDecoder<Decoded_VkCopyDescriptorSet> pDescriptorCopies;

    auto GetTuple() const { return std::tie(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies); }
};


struct CmdBindPipeline
{
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId pipeline;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, pipeline); }
};


struct CmdBindDescriptorSets
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t firstSet;
    uint32_t descriptorSetCount;
    HandlePointerDecoder<VkDescriptorSet> pDescriptorSets;
    uint32_t dynamicOffsetCount;
    PointerDecoder<uint32_t> pDynamicOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets); }
};


struct CmdClearColorImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId image;
    VkImageLayout imageLayout;
    StructPointerDecoder<Decoded_VkClearColorValue> pColor;
    uint32_t rangeCount;
    StructPointerDecoder<Decoded_VkImageSubresourceRange> pRanges;

    auto GetTuple() const { return std::tie(commandBuffer, image, imageLayout, pColor, rangeCount, pRanges); }
};


struct CmdDispatch
{
    format::HandleId commandBuffer;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, groupCountX, groupCountY, groupCountZ); }
};


struct CmdDispatchIndirect
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset); }
};


struct CmdSetEvent
{
    format::HandleId commandBuffer;
    format::HandleId event;
    VkPipelineStageFlags stageMask;

    auto GetTuple() const { return std::tie(commandBuffer, event, stageMask); }
};


struct CmdResetEvent
{
    format::HandleId commandBuffer;
    format::HandleId event;
    VkPipelineStageFlags stageMask;

    auto GetTuple() const { return std::tie(commandBuffer, event, stageMask); }
};


struct CmdWaitEvents
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t eventCount;
    HandlePointerDecoder<VkEvent> pEvents;
    VkPipelineStageFlags srcStageMask;
    VkPipelineStageFlags dstStageMask;
    uint32_t memoryBarrierCount;
    StructPointerDecoder<Decoded_VkMemoryBarrier> pMemoryBarriers;
    uint32_t bufferMemoryBarrierCount;
    StructPointerDecoder<Decoded_VkBufferMemoryBarrier> pBufferMemoryBarriers;
    uint32_t imageMemoryBarrierCount;
    StructPointerDecoder<Decoded_VkImageMemoryBarrier> pImageMemoryBarriers;

    auto GetTuple() const { return std::tie(commandBuffer, eventCount, pEvents, srcStageMask, dstStageMask, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers); }
};


struct CmdPushConstants
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId layout;
    VkShaderStageFlags stageFlags;
    uint32_t offset;
    uint32_t size;
    PointerDecoder<uint8_t> pValues;

    auto GetTuple() const { return std::tie(commandBuffer, layout, stageFlags, offset, size, pValues); }
};


struct CreateGraphicsPipelines
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipelineCache;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkGraphicsPipelineCreateInfo> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipeline> pPipelines;

    auto GetTuple() const { return std::tie(result, device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines); }
};


struct CreateFramebuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkFramebufferCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkFramebuffer> pFramebuffer;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pFramebuffer); }
};


struct DestroyFramebuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId framebuffer;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, framebuffer, pAllocator); }
};


struct CreateRenderPass
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkRenderPass> pRenderPass;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pRenderPass); }
};


struct DestroyRenderPass
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId renderPass;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, renderPass, pAllocator); }
};


struct GetRenderAreaGranularity
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId renderPass;
    StructPointerDecoder<Decoded_VkExtent2D> pGranularity;

    auto GetTuple() const { return std::tie(device, renderPass, pGranularity); }
};


struct CmdSetViewport
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstViewport;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewport> pViewports;

    auto GetTuple() const { return std::tie(commandBuffer, firstViewport, viewportCount, pViewports); }
};


struct CmdSetScissor
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstScissor;
    uint32_t scissorCount;
    StructPointerDecoder<Decoded_VkRect2D> pScissors;

    auto GetTuple() const { return std::tie(commandBuffer, firstScissor, scissorCount, pScissors); }
};


struct CmdSetLineWidth
{
    format::HandleId commandBuffer;
    float lineWidth;

    auto GetTuple() const { return std::tie(commandBuffer, lineWidth); }
};


struct CmdSetDepthBias
{
    format::HandleId commandBuffer;
    float depthBiasConstantFactor;
    float depthBiasClamp;
    float depthBiasSlopeFactor;

    auto GetTuple() const { return std::tie(commandBuffer, depthBiasConstantFactor, depthBiasClamp, depthBiasSlopeFactor); }
};


struct CmdSetBlendConstants
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    PointerDecoder<float> blendConstants;

    auto GetTuple() const { return std::tie(commandBuffer, blendConstants); }
};


struct CmdSetDepthBounds
{
    format::HandleId commandBuffer;
    float minDepthBounds;
    float maxDepthBounds;

    auto GetTuple() const { return std::tie(commandBuffer, minDepthBounds, maxDepthBounds); }
};


struct CmdSetStencilCompareMask
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    uint32_t compareMask;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, compareMask); }
};


struct CmdSetStencilWriteMask
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    uint32_t writeMask;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, writeMask); }
};


struct CmdSetStencilReference
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    uint32_t reference;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, reference); }
};


struct CmdBindIndexBuffer
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    VkIndexType indexType;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, indexType); }
};


struct CmdBindVertexBuffers
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<VkDeviceSize> pOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets); }
};


struct CmdDraw
{
    format::HandleId commandBuffer;
    uint32_t vertexCount;
    uint32_t instanceCount;
    uint32_t firstVertex;
    uint32_t firstInstance;

    auto GetTuple() const { return std::tie(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance); }
};


struct CmdDrawIndexed
{
    format::HandleId commandBuffer;
    uint32_t indexCount;
    uint32_t instanceCount;
    uint32_t firstIndex;
    int32_t vertexOffset;
    uint32_t firstInstance;

    auto GetTuple() const { return std::tie(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance); }
};


struct CmdDrawIndirect
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    uint32_t drawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, drawCount, stride); }
};


struct CmdDrawIndexedIndirect
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    uint32_t drawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, drawCount, stride); }
};


struct CmdBlitImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcImage;
    VkImageLayout srcImageLayout;
    format::HandleId dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkImageBlit> pRegions;
    VkFilter filter;

    auto GetTuple() const { return std::tie(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions, filter); }
};


struct CmdClearDepthStencilImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId image;
    VkImageLayout imageLayout;
    StructPointerDecoder<Decoded_VkClearDepthStencilValue> pDepthStencil;
    uint32_t rangeCount;
    StructPointerDecoder<Decoded_VkImageSubresourceRange> pRanges;

    auto GetTuple() const { return std::tie(commandBuffer, image, imageLayout, pDepthStencil, rangeCount, pRanges); }
};


struct CmdClearAttachments
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t attachmentCount;
    StructPointerDecoder<Decoded_VkClearAttachment> pAttachments;
    uint32_t rectCount;
    StructPointerDecoder<Decoded_VkClearRect> pRects;

    auto GetTuple() const { return std::tie(commandBuffer, attachmentCount, pAttachments, rectCount, pRects); }
};


struct CmdResolveImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcImage;
    VkImageLayout srcImageLayout;
    format::HandleId dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkImageResolve> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions); }
};


struct CmdBeginRenderPass
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo> pRenderPassBegin;
    VkSubpassContents contents;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderPassBegin, contents); }
};


struct CmdNextSubpass
{
    format::HandleId commandBuffer;
    VkSubpassContents contents;

    auto GetTuple() const { return std::tie(commandBuffer, contents); }
};


struct CmdEndRenderPass
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};


struct BindBufferMemory2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindBufferMemoryInfo> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};


struct BindImageMemory2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindImageMemoryInfo> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};


struct GetDeviceGroupPeerMemoryFeatures
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t heapIndex;
    uint32_t localDeviceIndex;
    uint32_t remoteDeviceIndex;
    PointerDecoder<VkPeerMemoryFeatureFlags> pPeerMemoryFeatures;

    auto GetTuple() const { return std::tie(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures); }
};


struct CmdSetDeviceMask
{
    format::HandleId commandBuffer;
    uint32_t deviceMask;

    auto GetTuple() const { return std::tie(commandBuffer, deviceMask); }
};


struct EnumeratePhysicalDeviceGroups
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    PointerDecoder<uint32_t> pPhysicalDeviceGroupCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceGroupProperties> pPhysicalDeviceGroupProperties;

    auto GetTuple() const { return std::tie(result, instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties); }
};


struct GetImageMemoryRequirements2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageMemoryRequirementsInfo2> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct GetBufferMemoryRequirements2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferMemoryRequirementsInfo2> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct GetImageSparseMemoryRequirements2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageSparseMemoryRequirementsInfo2> pInfo;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};


struct GetPhysicalDeviceFeatures2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures2> pFeatures;

    auto GetTuple() const { return std::tie(physicalDevice, pFeatures); }
};


struct GetPhysicalDeviceProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties2> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pProperties); }
};


struct GetPhysicalDeviceFormatProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkFormat format;
    StructPointerDecoder<Decoded_VkFormatProperties2> pFormatProperties;

    auto GetTuple() const { return std::tie(physicalDevice, format, pFormatProperties); }
};


struct GetPhysicalDeviceImageFormatProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceImageFormatInfo2> pImageFormatInfo;
    StructPointerDecoder<Decoded_VkImageFormatProperties2> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pImageFormatInfo, pImageFormatProperties); }
};


struct GetPhysicalDeviceQueueFamilyProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pQueueFamilyPropertyCount;
    StructPointerDecoder<Decoded_VkQueueFamilyProperties2> pQueueFamilyProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); }
};


struct GetPhysicalDeviceMemoryProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties2> pMemoryProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pMemoryProperties); }
};


struct GetPhysicalDeviceSparseImageFormatProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSparseImageFormatInfo2> pFormatInfo;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties2> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pFormatInfo, pPropertyCount, pProperties); }
};


struct TrimCommandPool
{
    format::HandleId device;
    format::HandleId commandPool;
    VkCommandPoolTrimFlags flags;

    auto GetTuple() const { return std::tie(device, commandPool, flags); }
};


struct GetDeviceQueue2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceQueueInfo2> pQueueInfo;
    HandlePointerDecoder<VkQueue> pQueue;

    auto GetTuple() const { return std::tie(device, pQueueInfo, pQueue); }
};


struct GetPhysicalDeviceExternalBufferProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalBufferInfo> pExternalBufferInfo;
    StructPointerDecoder<Decoded_VkExternalBufferProperties> pExternalBufferProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalBufferInfo, pExternalBufferProperties); }
};


struct GetPhysicalDeviceExternalFenceProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalFenceInfo> pExternalFenceInfo;
    StructPointerDecoder<Decoded_VkExternalFenceProperties> pExternalFenceProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalFenceInfo, pExternalFenceProperties); }
};


struct GetPhysicalDeviceExternalSemaphoreProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalSemaphoreInfo> pExternalSemaphoreInfo;
    StructPointerDecoder<Decoded_VkExternalSemaphoreProperties> pExternalSemaphoreProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalSemaphoreInfo, pExternalSemaphoreProperties); }
};


struct CmdDispatchBase
{
    format::HandleId commandBuffer;
    uint32_t baseGroupX;
    uint32_t baseGroupY;
    uint32_t baseGroupZ;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ); }
};


struct CreateDescriptorUpdateTemplate
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDescriptorUpdateTemplate> pDescriptorUpdateTemplate;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate); }
};


struct DestroyDescriptorUpdateTemplate
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorUpdateTemplate;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, descriptorUpdateTemplate, pAllocator); }
};


struct GetDescriptorSetLayoutSupport
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutSupport> pSupport;

    auto GetTuple() const { return std::tie(device, pCreateInfo, pSupport); }
};


struct CreateSamplerYcbcrConversion
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSamplerYcbcrConversion> pYcbcrConversion;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pYcbcrConversion); }
};


struct DestroySamplerYcbcrConversion
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId ycbcrConversion;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, ycbcrConversion, pAllocator); }
};


struct ResetQueryPool
{
    format::HandleId device;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;

    auto GetTuple() const { return std::tie(device, queryPool, firstQuery, queryCount); }
};


struct GetSemaphoreCounterValue
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId semaphore;
    PointerDecoder<uint64_t> pValue;

    auto GetTuple() const { return std::tie(result, device, semaphore, pValue); }
};


struct WaitSemaphores
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreWaitInfo> pWaitInfo;
    uint64_t timeout;

    auto GetTuple() const { return std::tie(result, device, pWaitInfo, timeout); }
};


struct SignalSemaphore
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreSignalInfo> pSignalInfo;

    auto GetTuple() const { return std::tie(result, device, pSignalInfo); }
};


struct GetBufferDeviceAddress
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct GetBufferOpaqueCaptureAddress
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct GetDeviceMemoryOpaqueCaptureAddress
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct CmdDrawIndirectCount
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};


struct CmdDrawIndexedIndirectCount
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};


struct CreateRenderPass2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo2> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkRenderPass> pRenderPass;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pRenderPass); }
};


struct CmdBeginRenderPass2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo> pRenderPassBegin;
    StructPointerDecoder<Decoded_VkSubpassBeginInfo> pSubpassBeginInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderPassBegin, pSubpassBeginInfo); }
};


struct CmdNextSubpass2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSubpassBeginInfo> pSubpassBeginInfo;
    StructPointerDecoder<Decoded_VkSubpassEndInfo> pSubpassEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSubpassBeginInfo, pSubpassEndInfo); }
};


struct CmdEndRenderPass2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSubpassEndInfo> pSubpassEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSubpassEndInfo); }
};


struct GetPhysicalDeviceToolProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pToolCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceToolProperties> pToolProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pToolCount, pToolProperties); }
};


struct CreatePrivateDataSlot
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPrivateDataSlotCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPrivateDataSlot> pPrivateDataSlot;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pPrivateDataSlot); }
};


struct DestroyPrivateDataSlot
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId privateDataSlot;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, privateDataSlot, pAllocator); }
};


struct SetPrivateData
{
    VkResult result;
    format::HandleId device;
    VkObjectType objectType;
    uint64_t objectHandle;
    format::HandleId privateDataSlot;
    uint64_t data;

    auto GetTuple() const { return std::tie(result, device, objectType, objectHandle, privateDataSlot, data); }
};


struct GetPrivateData
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    VkObjectType objectType;
    uint64_t objectHandle;
    format::HandleId privateDataSlot;
    PointerDecoder<uint64_t> pData;

    auto GetTuple() const { return std::tie(device, objectType, objectHandle, privateDataSlot, pData); }
};


struct CmdPipelineBarrier2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDependencyInfo); }
};


struct CmdWriteTimestamp2
{
    format::HandleId commandBuffer;
    VkPipelineStageFlags2 stage;
    format::HandleId queryPool;
    uint32_t query;

    auto GetTuple() const { return std::tie(commandBuffer, stage, queryPool, query); }
};


struct QueueSubmit2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    uint32_t submitCount;
    StructPointerDecoder<Decoded_VkSubmitInfo2> pSubmits;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, queue, submitCount, pSubmits, fence); }
};


struct CmdCopyBuffer2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyBufferInfo2> pCopyBufferInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyBufferInfo); }
};


struct CmdCopyImage2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyImageInfo2> pCopyImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyImageInfo); }
};


struct CmdCopyBufferToImage2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2> pCopyBufferToImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyBufferToImageInfo); }
};


struct CmdCopyImageToBuffer2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2> pCopyImageToBufferInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyImageToBufferInfo); }
};


struct GetDeviceBufferMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceBufferMemoryRequirements> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct GetDeviceImageMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct GetDeviceImageSparseMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements> pInfo;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};


struct CmdSetEvent2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId event;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfo;

    auto GetTuple() const { return std::tie(commandBuffer, event, pDependencyInfo); }
};


struct CmdResetEvent2
{
    format::HandleId commandBuffer;
    format::HandleId event;
    VkPipelineStageFlags2 stageMask;

    auto GetTuple() const { return std::tie(commandBuffer, event, stageMask); }
};


struct CmdWaitEvents2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t eventCount;
    HandlePointerDecoder<VkEvent> pEvents;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfos;

    auto GetTuple() const { return std::tie(commandBuffer, eventCount, pEvents, pDependencyInfos); }
};


struct CmdBlitImage2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBlitImageInfo2> pBlitImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBlitImageInfo); }
};


struct CmdResolveImage2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkResolveImageInfo2> pResolveImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pResolveImageInfo); }
};


struct CmdBeginRendering
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingInfo> pRenderingInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderingInfo); }
};


struct CmdEndRendering
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};


struct CmdSetCullMode
{
    format::HandleId commandBuffer;
    VkCullModeFlags cullMode;

    auto GetTuple() const { return std::tie(commandBuffer, cullMode); }
};


struct CmdSetFrontFace
{
    format::HandleId commandBuffer;
    VkFrontFace frontFace;

    auto GetTuple() const { return std::tie(commandBuffer, frontFace); }
};


struct CmdSetPrimitiveTopology
{
    format::HandleId commandBuffer;
    VkPrimitiveTopology primitiveTopology;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveTopology); }
};


struct CmdSetViewportWithCount
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewport> pViewports;

    auto GetTuple() const { return std::tie(commandBuffer, viewportCount, pViewports); }
};


struct CmdSetScissorWithCount
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t scissorCount;
    StructPointerDecoder<Decoded_VkRect2D> pScissors;

    auto GetTuple() const { return std::tie(commandBuffer, scissorCount, pScissors); }
};


struct CmdBindVertexBuffers2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<VkDeviceSize> pOffsets;
    PointerDecoder<VkDeviceSize> pSizes;
    PointerDecoder<VkDeviceSize> pStrides;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides); }
};


struct CmdSetDepthTestEnable
{
    format::HandleId commandBuffer;
    VkBool32 depthTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthTestEnable); }
};


struct CmdSetDepthWriteEnable
{
    format::HandleId commandBuffer;
    VkBool32 depthWriteEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthWriteEnable); }
};


struct CmdSetDepthCompareOp
{
    format::HandleId commandBuffer;
    VkCompareOp depthCompareOp;

    auto GetTuple() const { return std::tie(commandBuffer, depthCompareOp); }
};


struct CmdSetDepthBoundsTestEnable
{
    format::HandleId commandBuffer;
    VkBool32 depthBoundsTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthBoundsTestEnable); }
};


struct CmdSetStencilTestEnable
{
    format::HandleId commandBuffer;
    VkBool32 stencilTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, stencilTestEnable); }
};


struct CmdSetStencilOp
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    VkStencilOp failOp;
    VkStencilOp passOp;
    VkStencilOp depthFailOp;
    VkCompareOp compareOp;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp); }
};


struct CmdSetRasterizerDiscardEnable
{
    format::HandleId commandBuffer;
    VkBool32 rasterizerDiscardEnable;

    auto GetTuple() const { return std::tie(commandBuffer, rasterizerDiscardEnable); }
};


struct CmdSetDepthBiasEnable
{
    format::HandleId commandBuffer;
    VkBool32 depthBiasEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthBiasEnable); }
};


struct CmdSetPrimitiveRestartEnable
{
    format::HandleId commandBuffer;
    VkBool32 primitiveRestartEnable;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveRestartEnable); }
};


struct MapMemory2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryMapInfo> pMemoryMapInfo;
    PointerDecoder<uint64_t, void*> ppData;

    auto GetTuple() const { return std::tie(result, device, pMemoryMapInfo, ppData); }
};


struct UnmapMemory2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryUnmapInfo> pMemoryUnmapInfo;

    auto GetTuple() const { return std::tie(result, device, pMemoryUnmapInfo); }
};


struct GetDeviceImageSubresourceLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageSubresourceInfo> pInfo;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, pInfo, pLayout); }
};


struct GetImageSubresourceLayout2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageSubresource2> pSubresource;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, image, pSubresource, pLayout); }
};


struct CopyMemoryToImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyMemoryToImageInfo> pCopyMemoryToImageInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyMemoryToImageInfo); }
};


struct CopyImageToMemory
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyImageToMemoryInfo> pCopyImageToMemoryInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyImageToMemoryInfo); }
};


struct CopyImageToImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyImageToImageInfo> pCopyImageToImageInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyImageToImageInfo); }
};


struct TransitionImageLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t transitionCount;
    StructPointerDecoder<Decoded_VkHostImageLayoutTransitionInfo> pTransitions;

    auto GetTuple() const { return std::tie(result, device, transitionCount, pTransitions); }
};


struct CmdPushDescriptorSet
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t set;
    uint32_t descriptorWriteCount;
    StructPointerDecoder<Decoded_VkWriteDescriptorSet> pDescriptorWrites;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites); }
};


struct CmdBindDescriptorSets2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo> pBindDescriptorSetsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindDescriptorSetsInfo); }
};


struct CmdPushConstants2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushConstantsInfo> pPushConstantsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushConstantsInfo); }
};


struct CmdPushDescriptorSet2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushDescriptorSetInfo> pPushDescriptorSetInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushDescriptorSetInfo); }
};


struct CmdSetLineStipple
{
    format::HandleId commandBuffer;
    uint32_t lineStippleFactor;
    uint16_t lineStipplePattern;

    auto GetTuple() const { return std::tie(commandBuffer, lineStippleFactor, lineStipplePattern); }
};


struct CmdBindIndexBuffer2
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    VkDeviceSize size;
    VkIndexType indexType;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, size, indexType); }
};


struct GetRenderingAreaGranularity
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderingAreaInfo> pRenderingAreaInfo;
    StructPointerDecoder<Decoded_VkExtent2D> pGranularity;

    auto GetTuple() const { return std::tie(device, pRenderingAreaInfo, pGranularity); }
};


struct CmdSetRenderingAttachmentLocations
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingAttachmentLocationInfo> pLocationInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pLocationInfo); }
};


struct CmdSetRenderingInputAttachmentIndices
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingInputAttachmentIndexInfo> pInputAttachmentIndexInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInputAttachmentIndexInfo); }
};


struct DestroySurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    format::HandleId surface;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(instance, surface, pAllocator); }
};


struct GetPhysicalDeviceSurfaceSupportKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    format::HandleId surface;
    PointerDecoder<VkBool32> pSupported;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, surface, pSupported); }
};


struct GetPhysicalDeviceSurfaceCapabilitiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    StructPointerDecoder<Decoded_VkSurfaceCapabilitiesKHR> pSurfaceCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pSurfaceCapabilities); }
};


struct GetPhysicalDeviceSurfaceFormatsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    PointerDecoder<uint32_t> pSurfaceFormatCount;
    StructPointerDecoder<Decoded_VkSurfaceFormatKHR> pSurfaceFormats;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pSurfaceFormatCount, pSurfaceFormats); }
};


struct GetPhysicalDeviceSurfacePresentModesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    PointerDecoder<uint32_t> pPresentModeCount;
    PointerDecoder<VkPresentModeKHR> pPresentModes;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pPresentModeCount, pPresentModes); }
};


struct CreateSwapchainKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSwapchainKHR> pSwapchain;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSwapchain); }
};


struct DestroySwapchainKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, swapchain, pAllocator); }
};


struct GetSwapchainImagesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    PointerDecoder<uint32_t> pSwapchainImageCount;
    HandlePointerDecoder<VkImage> pSwapchainImages;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSwapchainImageCount, pSwapchainImages); }
};


struct AcquireNextImageKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    uint64_t timeout;
    format::HandleId semaphore;
    format::HandleId fence;
    PointerDecoder<uint32_t> pImageIndex;

    auto GetTuple() const { return std::tie(result, device, swapchain, timeout, semaphore, fence, pImageIndex); }
};


struct QueuePresentKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkPresentInfoKHR> pPresentInfo;

    auto GetTuple() const { return std::tie(result, queue, pPresentInfo); }
};


struct GetDeviceGroupPresentCapabilitiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceGroupPresentCapabilitiesKHR> pDeviceGroupPresentCapabilities;

    auto GetTuple() const { return std::tie(result, device, pDeviceGroupPresentCapabilities); }
};


struct GetDeviceGroupSurfacePresentModesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId surface;
    PointerDecoder<VkDeviceGroupPresentModeFlagsKHR> pModes;

    auto GetTuple() const { return std::tie(result, device, surface, pModes); }
};


struct GetPhysicalDevicePresentRectanglesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    PointerDecoder<uint32_t> pRectCount;
    StructPointerDecoder<Decoded_VkRect2D> pRects;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pRectCount, pRects); }
};


struct AcquireNextImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAcquireNextImageInfoKHR> pAcquireInfo;
    PointerDecoder<uint32_t> pImageIndex;

    auto GetTuple() const { return std::tie(result, device, pAcquireInfo, pImageIndex); }
};


struct GetPhysicalDeviceDisplayPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayPropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct GetPhysicalDeviceDisplayPlanePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayPlanePropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct GetDisplayPlaneSupportedDisplaysKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t planeIndex;
    PointerDecoder<uint32_t> pDisplayCount;
    HandlePointerDecoder<VkDisplayKHR> pDisplays;

    auto GetTuple() const { return std::tie(result, physicalDevice, planeIndex, pDisplayCount, pDisplays); }
};


struct GetDisplayModePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayModePropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, display, pPropertyCount, pProperties); }
};


struct CreateDisplayModeKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;
    StructPointerDecoder<Decoded_VkDisplayModeCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDisplayModeKHR> pMode;

    auto GetTuple() const { return std::tie(result, physicalDevice, display, pCreateInfo, pAllocator, pMode); }
};


struct GetDisplayPlaneCapabilitiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId mode;
    uint32_t planeIndex;
    StructPointerDecoder<Decoded_VkDisplayPlaneCapabilitiesKHR> pCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, mode, planeIndex, pCapabilities); }
};


struct CreateDisplayPlaneSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkDisplaySurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct CreateSharedSwapchainsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t swapchainCount;
    StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSwapchainKHR> pSwapchains;

    auto GetTuple() const { return std::tie(result, device, swapchainCount, pCreateInfos, pAllocator, pSwapchains); }
};


struct CreateXlibSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkXlibSurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct GetPhysicalDeviceXlibPresentationSupportKHR
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t dpy;
    size_t visualID;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, dpy, visualID); }
};


struct CreateXcbSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkXcbSurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct GetPhysicalDeviceXcbPresentationSupportKHR
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t connection;
    uint32_t visual_id;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, connection, visual_id); }
};


struct CreateWaylandSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkWaylandSurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct GetPhysicalDeviceWaylandPresentationSupportKHR
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t display;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, display); }
};


struct CreateAndroidSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkAndroidSurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct CreateWin32SurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkWin32SurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct GetPhysicalDeviceWin32PresentationSupportKHR
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex); }
};


struct GetPhysicalDeviceVideoCapabilitiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkVideoProfileInfoKHR> pVideoProfile;
    StructPointerDecoder<Decoded_VkVideoCapabilitiesKHR> pCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, pVideoProfile, pCapabilities); }
};


struct GetPhysicalDeviceVideoFormatPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceVideoFormatInfoKHR> pVideoFormatInfo;
    PointerDecoder<uint32_t> pVideoFormatPropertyCount;
    StructPointerDecoder<Decoded_VkVideoFormatPropertiesKHR> pVideoFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pVideoFormatInfo, pVideoFormatPropertyCount, pVideoFormatProperties); }
};


struct CreateVideoSessionKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkVideoSessionCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkVideoSessionKHR> pVideoSession;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pVideoSession); }
};


struct DestroyVideoSessionKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId videoSession;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, videoSession, pAllocator); }
};


struct GetVideoSessionMemoryRequirementsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId videoSession;
    PointerDecoder<uint32_t> pMemoryRequirementsCount;
    StructPointerDecoder<Decoded_VkVideoSessionMemoryRequirementsKHR> pMemoryRequirements;

    auto GetTuple() const { return std::tie(result, device, videoSession, pMemoryRequirementsCount, pMemoryRequirements); }
};


struct BindVideoSessionMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId videoSession;
    uint32_t bindSessionMemoryInfoCount;
    StructPointerDecoder<Decoded_VkBindVideoSessionMemoryInfoKHR> pBindSessionMemoryInfos;

    auto GetTuple() const { return std::tie(result, device, videoSession, bindSessionMemoryInfoCount, pBindSessionMemoryInfos); }
};


struct CreateVideoSessionParametersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkVideoSessionParametersCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkVideoSessionParametersKHR> pVideoSessionParameters;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pVideoSessionParameters); }
};


struct UpdateVideoSessionParametersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId videoSessionParameters;
    StructPointerDecoder<Decoded_VkVideoSessionParametersUpdateInfoKHR> pUpdateInfo;

    auto GetTuple() const { return std::tie(result, device, videoSessionParameters, pUpdateInfo); }
};


struct DestroyVideoSessionParametersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId videoSessionParameters;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, videoSessionParameters, pAllocator); }
};


struct CmdBeginVideoCodingKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoBeginCodingInfoKHR> pBeginInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBeginInfo); }
};


struct CmdEndVideoCodingKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoEndCodingInfoKHR> pEndCodingInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pEndCodingInfo); }
};


struct CmdControlVideoCodingKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoCodingControlInfoKHR> pCodingControlInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCodingControlInfo); }
};


struct CmdDecodeVideoKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoDecodeInfoKHR> pDecodeInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDecodeInfo); }
};


struct CmdBeginRenderingKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingInfo> pRenderingInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderingInfo); }
};


struct CmdEndRenderingKHR
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};


struct GetPhysicalDeviceFeatures2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures2> pFeatures;

    auto GetTuple() const { return std::tie(physicalDevice, pFeatures); }
};


struct GetPhysicalDeviceProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties2> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pProperties); }
};


struct GetPhysicalDeviceFormatProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkFormat format;
    StructPointerDecoder<Decoded_VkFormatProperties2> pFormatProperties;

    auto GetTuple() const { return std::tie(physicalDevice, format, pFormatProperties); }
};


struct GetPhysicalDeviceImageFormatProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceImageFormatInfo2> pImageFormatInfo;
    StructPointerDecoder<Decoded_VkImageFormatProperties2> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pImageFormatInfo, pImageFormatProperties); }
};


struct GetPhysicalDeviceQueueFamilyProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pQueueFamilyPropertyCount;
    StructPointerDecoder<Decoded_VkQueueFamilyProperties2> pQueueFamilyProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); }
};


struct GetPhysicalDeviceMemoryProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties2> pMemoryProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pMemoryProperties); }
};


struct GetPhysicalDeviceSparseImageFormatProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSparseImageFormatInfo2> pFormatInfo;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties2> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pFormatInfo, pPropertyCount, pProperties); }
};


struct GetDeviceGroupPeerMemoryFeaturesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t heapIndex;
    uint32_t localDeviceIndex;
    uint32_t remoteDeviceIndex;
    PointerDecoder<VkPeerMemoryFeatureFlags> pPeerMemoryFeatures;

    auto GetTuple() const { return std::tie(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures); }
};


struct CmdSetDeviceMaskKHR
{
    format::HandleId commandBuffer;
    uint32_t deviceMask;

    auto GetTuple() const { return std::tie(commandBuffer, deviceMask); }
};


struct CmdDispatchBaseKHR
{
    format::HandleId commandBuffer;
    uint32_t baseGroupX;
    uint32_t baseGroupY;
    uint32_t baseGroupZ;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ); }
};


struct TrimCommandPoolKHR
{
    format::HandleId device;
    format::HandleId commandPool;
    VkCommandPoolTrimFlags flags;

    auto GetTuple() const { return std::tie(device, commandPool, flags); }
};


struct EnumeratePhysicalDeviceGroupsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    PointerDecoder<uint32_t> pPhysicalDeviceGroupCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceGroupProperties> pPhysicalDeviceGroupProperties;

    auto GetTuple() const { return std::tie(result, instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties); }
};


struct GetPhysicalDeviceExternalBufferPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalBufferInfo> pExternalBufferInfo;
    StructPointerDecoder<Decoded_VkExternalBufferProperties> pExternalBufferProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalBufferInfo, pExternalBufferProperties); }
};


struct GetMemoryWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetWin32HandleInfoKHR> pGetWin32HandleInfo;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, pGetWin32HandleInfo, pHandle); }
};


struct GetMemoryWin32HandlePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    uint64_t handle;
    StructPointerDecoder<Decoded_VkMemoryWin32HandlePropertiesKHR> pMemoryWin32HandleProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, handle, pMemoryWin32HandleProperties); }
};


struct GetMemoryFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetFdInfoKHR> pGetFdInfo;
    PointerDecoder<int> pFd;

    auto GetTuple() const { return std::tie(result, device, pGetFdInfo, pFd); }
};


struct GetMemoryFdPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    int fd;
    StructPointerDecoder<Decoded_VkMemoryFdPropertiesKHR> pMemoryFdProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, fd, pMemoryFdProperties); }
};


struct GetPhysicalDeviceExternalSemaphorePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalSemaphoreInfo> pExternalSemaphoreInfo;
    StructPointerDecoder<Decoded_VkExternalSemaphoreProperties> pExternalSemaphoreProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalSemaphoreInfo, pExternalSemaphoreProperties); }
};


struct ImportSemaphoreWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportSemaphoreWin32HandleInfoKHR> pImportSemaphoreWin32HandleInfo;

    auto GetTuple() const { return std::tie(result, device, pImportSemaphoreWin32HandleInfo); }
};


struct GetSemaphoreWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreGetWin32HandleInfoKHR> pGetWin32HandleInfo;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, pGetWin32HandleInfo, pHandle); }
};


struct ImportSemaphoreFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportSemaphoreFdInfoKHR> pImportSemaphoreFdInfo;

    auto GetTuple() const { return std::tie(result, device, pImportSemaphoreFdInfo); }
};


struct GetSemaphoreFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreGetFdInfoKHR> pGetFdInfo;
    PointerDecoder<int> pFd;

    auto GetTuple() const { return std::tie(result, device, pGetFdInfo, pFd); }
};


struct CmdPushDescriptorSetKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t set;
    uint32_t descriptorWriteCount;
    StructPointerDecoder<Decoded_VkWriteDescriptorSet> pDescriptorWrites;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites); }
};


struct CreateDescriptorUpdateTemplateKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDescriptorUpdateTemplate> pDescriptorUpdateTemplate;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate); }
};


struct DestroyDescriptorUpdateTemplateKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorUpdateTemplate;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, descriptorUpdateTemplate, pAllocator); }
};


struct CreateRenderPass2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo2> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkRenderPass> pRenderPass;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pRenderPass); }
};


struct CmdBeginRenderPass2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo> pRenderPassBegin;
    StructPointerDecoder<Decoded_VkSubpassBeginInfo> pSubpassBeginInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderPassBegin, pSubpassBeginInfo); }
};


struct CmdNextSubpass2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSubpassBeginInfo> pSubpassBeginInfo;
    StructPointerDecoder<Decoded_VkSubpassEndInfo> pSubpassEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSubpassBeginInfo, pSubpassEndInfo); }
};


struct CmdEndRenderPass2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSubpassEndInfo> pSubpassEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSubpassEndInfo); }
};


struct GetSwapchainStatusKHR
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;

    auto GetTuple() const { return std::tie(result, device, swapchain); }
};


struct GetPhysicalDeviceExternalFencePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalFenceInfo> pExternalFenceInfo;
    StructPointerDecoder<Decoded_VkExternalFenceProperties> pExternalFenceProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalFenceInfo, pExternalFenceProperties); }
};


struct ImportFenceWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportFenceWin32HandleInfoKHR> pImportFenceWin32HandleInfo;

    auto GetTuple() const { return std::tie(result, device, pImportFenceWin32HandleInfo); }
};


struct GetFenceWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkFenceGetWin32HandleInfoKHR> pGetWin32HandleInfo;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, pGetWin32HandleInfo, pHandle); }
};


struct ImportFenceFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportFenceFdInfoKHR> pImportFenceFdInfo;

    auto GetTuple() const { return std::tie(result, device, pImportFenceFdInfo); }
};


struct GetFenceFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkFenceGetFdInfoKHR> pGetFdInfo;
    PointerDecoder<int> pFd;

    auto GetTuple() const { return std::tie(result, device, pGetFdInfo, pFd); }
};


struct EnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    PointerDecoder<uint32_t> pCounterCount;
    StructPointerDecoder<Decoded_VkPerformanceCounterKHR> pCounters;
    StructPointerDecoder<Decoded_VkPerformanceCounterDescriptionKHR> pCounterDescriptions;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions); }
};


struct GetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkQueryPoolPerformanceCreateInfoKHR> pPerformanceQueryCreateInfo;
    PointerDecoder<uint32_t> pNumPasses;

    auto GetTuple() const { return std::tie(physicalDevice, pPerformanceQueryCreateInfo, pNumPasses); }
};


struct AcquireProfilingLockKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAcquireProfilingLockInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct ReleaseProfilingLockKHR
{
    format::HandleId device;

    auto GetTuple() const { return std::tie(device); }
};


struct GetPhysicalDeviceSurfaceCapabilities2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR> pSurfaceInfo;
    StructPointerDecoder<Decoded_VkSurfaceCapabilities2KHR> pSurfaceCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, pSurfaceInfo, pSurfaceCapabilities); }
};


struct GetPhysicalDeviceSurfaceFormats2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR> pSurfaceInfo;
    PointerDecoder<uint32_t> pSurfaceFormatCount;
    StructPointerDecoder<Decoded_VkSurfaceFormat2KHR> pSurfaceFormats;

    auto GetTuple() const { return std::tie(result, physicalDevice, pSurfaceInfo, pSurfaceFormatCount, pSurfaceFormats); }
};


struct GetPhysicalDeviceDisplayProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayProperties2KHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct GetPhysicalDeviceDisplayPlaneProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayPlaneProperties2KHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct GetDisplayModeProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayModeProperties2KHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, display, pPropertyCount, pProperties); }
};


struct GetDisplayPlaneCapabilities2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkDisplayPlaneInfo2KHR> pDisplayPlaneInfo;
    StructPointerDecoder<Decoded_VkDisplayPlaneCapabilities2KHR> pCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, pDisplayPlaneInfo, pCapabilities); }
};


struct GetImageMemoryRequirements2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageMemoryRequirementsInfo2> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct GetBufferMemoryRequirements2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferMemoryRequirementsInfo2> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct GetImageSparseMemoryRequirements2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageSparseMemoryRequirementsInfo2> pInfo;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};


struct CreateSamplerYcbcrConversionKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSamplerYcbcrConversion> pYcbcrConversion;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pYcbcrConversion); }
};


struct DestroySamplerYcbcrConversionKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId ycbcrConversion;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, ycbcrConversion, pAllocator); }
};


struct BindBufferMemory2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindBufferMemoryInfo> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};


struct BindImageMemory2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindImageMemoryInfo> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};


struct GetDescriptorSetLayoutSupportKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutSupport> pSupport;

    auto GetTuple() const { return std::tie(device, pCreateInfo, pSupport); }
};


struct CmdDrawIndirectCountKHR
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};


struct CmdDrawIndexedIndirectCountKHR
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};


struct GetSemaphoreCounterValueKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId semaphore;
    PointerDecoder<uint64_t> pValue;

    auto GetTuple() const { return std::tie(result, device, semaphore, pValue); }
};


struct WaitSemaphoresKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreWaitInfo> pWaitInfo;
    uint64_t timeout;

    auto GetTuple() const { return std::tie(result, device, pWaitInfo, timeout); }
};


struct SignalSemaphoreKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreSignalInfo> pSignalInfo;

    auto GetTuple() const { return std::tie(result, device, pSignalInfo); }
};


struct GetPhysicalDeviceFragmentShadingRatesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pFragmentShadingRateCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFragmentShadingRateKHR> pFragmentShadingRates;

    auto GetTuple() const { return std::tie(result, physicalDevice, pFragmentShadingRateCount, pFragmentShadingRates); }
};


struct CmdSetFragmentShadingRateKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkExtent2D> pFragmentSize;
    PointerDecoder<VkFragmentShadingRateCombinerOpKHR> combinerOps;

    auto GetTuple() const { return std::tie(commandBuffer, pFragmentSize, combinerOps); }
};


struct CmdSetRenderingAttachmentLocationsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingAttachmentLocationInfo> pLocationInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pLocationInfo); }
};


struct CmdSetRenderingInputAttachmentIndicesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingInputAttachmentIndexInfo> pInputAttachmentIndexInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInputAttachmentIndexInfo); }
};


struct WaitForPresentKHR
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    uint64_t presentId;
    uint64_t timeout;

    auto GetTuple() const { return std::tie(result, device, swapchain, presentId, timeout); }
};


struct GetBufferDeviceAddressKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct GetBufferOpaqueCaptureAddressKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct GetDeviceMemoryOpaqueCaptureAddressKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct CreateDeferredOperationKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDeferredOperationKHR> pDeferredOperation;

    auto GetTuple() const { return std::tie(result, device, pAllocator, pDeferredOperation); }
};


struct DestroyDeferredOperationKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId operation;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, operation, pAllocator); }
};


struct GetDeferredOperationMaxConcurrencyKHR
{
    uint32_t result;
    format::HandleId device;
    format::HandleId operation;

    auto GetTuple() const { return std::tie(result, device, operation); }
};


struct GetDeferredOperationResultKHR
{
    VkResult result;
    format::HandleId device;
    format::HandleId operation;

    auto GetTuple() const { return std::tie(result, device, operation); }
};


struct GetPipelineExecutablePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineInfoKHR> pPipelineInfo;
    PointerDecoder<uint32_t> pExecutableCount;
    StructPointerDecoder<Decoded_VkPipelineExecutablePropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, device, pPipelineInfo, pExecutableCount, pProperties); }
};


struct GetPipelineExecutableStatisticsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineExecutableInfoKHR> pExecutableInfo;
    PointerDecoder<uint32_t> pStatisticCount;
    StructPointerDecoder<Decoded_VkPipelineExecutableStatisticKHR> pStatistics;

    auto GetTuple() const { return std::tie(result, device, pExecutableInfo, pStatisticCount, pStatistics); }
};


struct GetPipelineExecutableInternalRepresentationsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineExecutableInfoKHR> pExecutableInfo;
    PointerDecoder<uint32_t> pInternalRepresentationCount;
    StructPointerDecoder<Decoded_VkPipelineExecutableInternalRepresentationKHR> pInternalRepresentations;

    auto GetTuple() const { return std::tie(result, device, pExecutableInfo, pInternalRepresentationCount, pInternalRepresentations); }
};


struct MapMemory2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryMapInfo> pMemoryMapInfo;
    PointerDecoder<uint64_t, void*> ppData;

    auto GetTuple() const { return std::tie(result, device, pMemoryMapInfo, ppData); }
};


struct UnmapMemory2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryUnmapInfo> pMemoryUnmapInfo;

    auto GetTuple() const { return std::tie(result, device, pMemoryUnmapInfo); }
};


struct GetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR> pQualityLevelInfo;
    StructPointerDecoder<Decoded_VkVideoEncodeQualityLevelPropertiesKHR> pQualityLevelProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pQualityLevelInfo, pQualityLevelProperties); }
};


struct GetEncodedVideoSessionParametersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkVideoEncodeSessionParametersGetInfoKHR> pVideoSessionParametersInfo;
    StructPointerDecoder<Decoded_VkVideoEncodeSessionParametersFeedbackInfoKHR> pFeedbackInfo;
    PointerDecoder<size_t> pDataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pVideoSessionParametersInfo, pFeedbackInfo, pDataSize, pData); }
};


struct CmdEncodeVideoKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoEncodeInfoKHR> pEncodeInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pEncodeInfo); }
};


struct CmdSetEvent2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId event;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfo;

    auto GetTuple() const { return std::tie(commandBuffer, event, pDependencyInfo); }
};


struct CmdResetEvent2KHR
{
    format::HandleId commandBuffer;
    format::HandleId event;
    VkPipelineStageFlags2 stageMask;

    auto GetTuple() const { return std::tie(commandBuffer, event, stageMask); }
};


struct CmdWaitEvents2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t eventCount;
    HandlePointerDecoder<VkEvent> pEvents;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfos;

    auto GetTuple() const { return std::tie(commandBuffer, eventCount, pEvents, pDependencyInfos); }
};


struct CmdPipelineBarrier2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDependencyInfo); }
};


struct CmdWriteTimestamp2KHR
{
    format::HandleId commandBuffer;
    VkPipelineStageFlags2 stage;
    format::HandleId queryPool;
    uint32_t query;

    auto GetTuple() const { return std::tie(commandBuffer, stage, queryPool, query); }
};


struct QueueSubmit2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    uint32_t submitCount;
    StructPointerDecoder<Decoded_VkSubmitInfo2> pSubmits;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, queue, submitCount, pSubmits, fence); }
};


struct CmdBindIndexBuffer3KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindIndexBuffer3InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdBindVertexBuffers3KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    StructPointerDecoder<Decoded_VkBindVertexBuffer3InfoKHR> pBindingInfos;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBindingInfos); }
};


struct CmdDrawIndirect2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdDrawIndexedIndirect2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdDispatchIndirect2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDispatchIndirect2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdCopyMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryInfoKHR> pCopyMemoryInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryInfo); }
};


struct CmdCopyMemoryToImageKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryImageInfoKHR> pCopyMemoryInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryInfo); }
};


struct CmdCopyImageToMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryImageInfoKHR> pCopyMemoryInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryInfo); }
};


struct CmdUpdateMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDeviceAddressRangeKHR> pDstRange;
    VkAddressCommandFlagsKHR dstFlags;
    VkDeviceSize dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(commandBuffer, pDstRange, dstFlags, dataSize, pData); }
};


struct CmdFillMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDeviceAddressRangeKHR> pDstRange;
    VkAddressCommandFlagsKHR dstFlags;
    uint32_t data;

    auto GetTuple() const { return std::tie(commandBuffer, pDstRange, dstFlags, data); }
};


struct CmdCopyQueryPoolResultsToMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRangeKHR> pDstRange;
    VkAddressCommandFlagsKHR dstFlags;
    VkQueryResultFlags queryResultFlags;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, firstQuery, queryCount, pDstRange, dstFlags, queryResultFlags); }
};


struct CmdDrawIndirectCount2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdDrawIndexedIndirectCount2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdBeginConditionalRendering2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkConditionalRenderingBeginInfo2EXT> pConditionalRenderingBegin;

    auto GetTuple() const { return std::tie(commandBuffer, pConditionalRenderingBegin); }
};


struct CmdBindTransformFeedbackBuffers2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT> pBindingInfos;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBindingInfos); }
};


struct CmdBeginTransformFeedback2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstCounterRange;
    uint32_t counterRangeCount;
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT> pCounterInfos;

    auto GetTuple() const { return std::tie(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos); }
};


struct CmdEndTransformFeedback2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstCounterRange;
    uint32_t counterRangeCount;
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT> pCounterInfos;

    auto GetTuple() const { return std::tie(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos); }
};


struct CmdDrawIndirectByteCount2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t instanceCount;
    uint32_t firstInstance;
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT> pCounterInfo;
    uint32_t counterOffset;
    uint32_t vertexStride;

    auto GetTuple() const { return std::tie(commandBuffer, instanceCount, firstInstance, pCounterInfo, counterOffset, vertexStride); }
};


struct CmdDrawMeshTasksIndirect2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdDrawMeshTasksIndirectCount2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdWriteMarkerToMemoryAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkMemoryMarkerInfoAMD> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CreateAccelerationStructure2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfo2KHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructure;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pAccelerationStructure); }
};


struct CmdCopyBuffer2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyBufferInfo2> pCopyBufferInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyBufferInfo); }
};


struct CmdCopyImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyImageInfo2> pCopyImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyImageInfo); }
};


struct CmdCopyBufferToImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2> pCopyBufferToImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyBufferToImageInfo); }
};


struct CmdCopyImageToBuffer2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2> pCopyImageToBufferInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyImageToBufferInfo); }
};


struct CmdBlitImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBlitImageInfo2> pBlitImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBlitImageInfo); }
};


struct CmdResolveImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkResolveImageInfo2> pResolveImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pResolveImageInfo); }
};


struct CmdTraceRaysIndirect2KHR
{
    format::HandleId commandBuffer;
    VkDeviceAddress indirectDeviceAddress;

    auto GetTuple() const { return std::tie(commandBuffer, indirectDeviceAddress); }
};


struct GetDeviceBufferMemoryRequirementsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceBufferMemoryRequirements> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct GetDeviceImageMemoryRequirementsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct GetDeviceImageSparseMemoryRequirementsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements> pInfo;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};


struct CmdBindIndexBuffer2KHR
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    VkDeviceSize size;
    VkIndexType indexType;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, size, indexType); }
};


struct GetRenderingAreaGranularityKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderingAreaInfo> pRenderingAreaInfo;
    StructPointerDecoder<Decoded_VkExtent2D> pGranularity;

    auto GetTuple() const { return std::tie(device, pRenderingAreaInfo, pGranularity); }
};


struct GetDeviceImageSubresourceLayoutKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageSubresourceInfo> pInfo;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, pInfo, pLayout); }
};


struct GetImageSubresourceLayout2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageSubresource2> pSubresource;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, image, pSubresource, pLayout); }
};


struct WaitForPresent2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkPresentWait2InfoKHR> pPresentWait2Info;

    auto GetTuple() const { return std::tie(result, device, swapchain, pPresentWait2Info); }
};


struct CreatePipelineBinariesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineBinaryCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    StructPointerDecoder<Decoded_VkPipelineBinaryHandlesInfoKHR> pBinaries;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pBinaries); }
};


struct DestroyPipelineBinaryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId pipelineBinary;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pipelineBinary, pAllocator); }
};


struct GetPipelineKeyKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineCreateInfoKHR> pPipelineCreateInfo;
    StructPointerDecoder<Decoded_VkPipelineBinaryKeyKHR> pPipelineKey;

    auto GetTuple() const { return std::tie(result, device, pPipelineCreateInfo, pPipelineKey); }
};


struct GetPipelineBinaryDataKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineBinaryDataInfoKHR> pInfo;
    StructPointerDecoder<Decoded_VkPipelineBinaryKeyKHR> pPipelineBinaryKey;
    PointerDecoder<size_t> pPipelineBinaryDataSize;
    PointerDecoder<uint8_t> pPipelineBinaryData;

    auto GetTuple() const { return std::tie(result, device, pInfo, pPipelineBinaryKey, pPipelineBinaryDataSize, pPipelineBinaryData); }
};


struct ReleaseCapturedPipelineDataKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkReleaseCapturedPipelineDataInfoKHR> pInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(result, device, pInfo, pAllocator); }
};


struct ReleaseSwapchainImagesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkReleaseSwapchainImagesInfoKHR> pReleaseInfo;

    auto GetTuple() const { return std::tie(result, device, pReleaseInfo); }
};


struct GetPhysicalDeviceCooperativeMatrixPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeMatrixPropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct CmdSetLineStippleKHR
{
    format::HandleId commandBuffer;
    uint32_t lineStippleFactor;
    uint16_t lineStipplePattern;

    auto GetTuple() const { return std::tie(commandBuffer, lineStippleFactor, lineStipplePattern); }
};


struct GetPhysicalDeviceCalibrateableTimeDomainsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pTimeDomainCount;
    PointerDecoder<VkTimeDomainKHR> pTimeDomains;

    auto GetTuple() const { return std::tie(result, physicalDevice, pTimeDomainCount, pTimeDomains); }
};


struct GetCalibratedTimestampsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t timestampCount;
    StructPointerDecoder<Decoded_VkCalibratedTimestampInfoKHR> pTimestampInfos;
    PointerDecoder<uint64_t> pTimestamps;
    PointerDecoder<uint64_t> pMaxDeviation;

    auto GetTuple() const { return std::tie(result, device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation); }
};


struct CmdBindDescriptorSets2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo> pBindDescriptorSetsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindDescriptorSetsInfo); }
};


struct CmdPushConstants2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushConstantsInfo> pPushConstantsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushConstantsInfo); }
};


struct CmdPushDescriptorSet2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushDescriptorSetInfo> pPushDescriptorSetInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushDescriptorSetInfo); }
};


struct CmdSetDescriptorBufferOffsets2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSetDescriptorBufferOffsetsInfoEXT> pSetDescriptorBufferOffsetsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSetDescriptorBufferOffsetsInfo); }
};


struct CmdBindDescriptorBufferEmbeddedSamplers2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindDescriptorBufferEmbeddedSamplersInfoEXT> pBindDescriptorBufferEmbeddedSamplersInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindDescriptorBufferEmbeddedSamplersInfo); }
};


struct CmdCopyMemoryIndirectKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMemoryIndirectInfoKHR> pCopyMemoryIndirectInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryIndirectInfo); }
};


struct CmdCopyMemoryToImageIndirectKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMemoryToImageIndirectInfoKHR> pCopyMemoryToImageIndirectInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryToImageIndirectInfo); }
};


struct GetDeviceFaultReportsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint64_t timeout;
    PointerDecoder<uint32_t> pFaultCounts;
    StructPointerDecoder<Decoded_VkDeviceFaultInfoKHR> pFaultInfo;

    auto GetTuple() const { return std::tie(result, device, timeout, pFaultCounts, pFaultInfo); }
};


struct GetDeviceFaultDebugInfoKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceFaultDebugInfoKHR> pDebugInfo;

    auto GetTuple() const { return std::tie(result, device, pDebugInfo); }
};


struct CmdEndRendering2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingEndInfoKHR> pRenderingEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderingEndInfo); }
};


struct FrameBoundaryANDROID
{
    format::HandleId device;
    format::HandleId semaphore;
    format::HandleId image;

    auto GetTuple() const { return std::tie(device, semaphore, image); }
};


struct CreateDebugReportCallbackEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkDebugReportCallbackCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDebugReportCallbackEXT> pCallback;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pCallback); }
};


struct DestroyDebugReportCallbackEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    format::HandleId callback;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(instance, callback, pAllocator); }
};


struct DebugReportMessageEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    VkDebugReportFlagsEXT flags;
    VkDebugReportObjectTypeEXT objectType;
    uint64_t object;
    size_t location;
    int32_t messageCode;
    StringDecoder pLayerPrefix;
    StringDecoder pMessage;

    auto GetTuple() const { return std::tie(instance, flags, objectType, object, location, messageCode, pLayerPrefix, pMessage); }
};


struct DebugMarkerSetObjectTagEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDebugMarkerObjectTagInfoEXT> pTagInfo;

    auto GetTuple() const { return std::tie(result, device, pTagInfo); }
};


struct DebugMarkerSetObjectNameEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDebugMarkerObjectNameInfoEXT> pNameInfo;

    auto GetTuple() const { return std::tie(result, device, pNameInfo); }
};


struct CmdDebugMarkerBeginEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDebugMarkerMarkerInfoEXT> pMarkerInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pMarkerInfo); }
};


struct CmdDebugMarkerEndEXT
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};


struct CmdDebugMarkerInsertEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDebugMarkerMarkerInfoEXT> pMarkerInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pMarkerInfo); }
};


struct CmdBindTransformFeedbackBuffersEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<VkDeviceSize> pOffsets;
    PointerDecoder<VkDeviceSize> pSizes;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes); }
};


struct CmdBeginTransformFeedbackEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstCounterBuffer;
    uint32_t counterBufferCount;
    HandlePointerDecoder<VkBuffer> pCounterBuffers;
    PointerDecoder<VkDeviceSize> pCounterBufferOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, firstCounterBuffer, counterBufferCount, pCounterBuffers, pCounterBufferOffsets); }
};


struct CmdEndTransformFeedbackEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstCounterBuffer;
    uint32_t counterBufferCount;
    HandlePointerDecoder<VkBuffer> pCounterBuffers;
    PointerDecoder<VkDeviceSize> pCounterBufferOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, firstCounterBuffer, counterBufferCount, pCounterBuffers, pCounterBufferOffsets); }
};


struct CmdBeginQueryIndexedEXT
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t query;
    VkQueryControlFlags flags;
    uint32_t index;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, query, flags, index); }
};


struct CmdEndQueryIndexedEXT
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t query;
    uint32_t index;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, query, index); }
};


struct CmdDrawIndirectByteCountEXT
{
    format::HandleId commandBuffer;
    uint32_t instanceCount;
    uint32_t firstInstance;
    format::HandleId counterBuffer;
    VkDeviceSize counterBufferOffset;
    uint32_t counterOffset;
    uint32_t vertexStride;

    auto GetTuple() const { return std::tie(commandBuffer, instanceCount, firstInstance, counterBuffer, counterBufferOffset, counterOffset, vertexStride); }
};


struct GetImageViewHandleNVX
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint32_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageViewHandleInfoNVX> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct GetImageViewHandle64NVX
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageViewHandleInfoNVX> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct GetImageViewAddressNVX
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId imageView;
    StructPointerDecoder<Decoded_VkImageViewAddressPropertiesNVX> pProperties;

    auto GetTuple() const { return std::tie(result, device, imageView, pProperties); }
};


struct GetDeviceCombinedImageSamplerIndexNVX
{
    uint64_t result;
    format::HandleId device;
    uint64_t imageViewIndex;
    uint64_t samplerIndex;

    auto GetTuple() const { return std::tie(result, device, imageViewIndex, samplerIndex); }
};


struct CmdDrawIndirectCountAMD
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};


struct CmdDrawIndexedIndirectCountAMD
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};


struct GetShaderInfoAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    VkShaderStageFlagBits shaderStage;
    VkShaderInfoTypeAMD infoType;
    PointerDecoder<size_t> pInfoSize;
    PointerDecoder<uint8_t> pInfo;

    auto GetTuple() const { return std::tie(result, device, pipeline, shaderStage, infoType, pInfoSize, pInfo); }
};


struct CreateStreamDescriptorSurfaceGGP
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkStreamDescriptorSurfaceCreateInfoGGP> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct GetPhysicalDeviceExternalImageFormatPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    VkFormat format;
    VkImageType type;
    VkImageTiling tiling;
    VkImageUsageFlags usage;
    VkImageCreateFlags flags;
    VkExternalMemoryHandleTypeFlagsNV externalHandleType;
    StructPointerDecoder<Decoded_VkExternalImageFormatPropertiesNV> pExternalImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, format, type, tiling, usage, flags, externalHandleType, pExternalImageFormatProperties); }
};


struct GetMemoryWin32HandleNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId memory;
    VkExternalMemoryHandleTypeFlagsNV handleType;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, memory, handleType, pHandle); }
};


struct CreateViSurfaceNN
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkViSurfaceCreateInfoNN> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct CmdBeginConditionalRenderingEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkConditionalRenderingBeginInfoEXT> pConditionalRenderingBegin;

    auto GetTuple() const { return std::tie(commandBuffer, pConditionalRenderingBegin); }
};


struct CmdEndConditionalRenderingEXT
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};


struct CmdSetViewportWScalingNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstViewport;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewportWScalingNV> pViewportWScalings;

    auto GetTuple() const { return std::tie(commandBuffer, firstViewport, viewportCount, pViewportWScalings); }
};


struct ReleaseDisplayEXT
{
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;

    auto GetTuple() const { return std::tie(result, physicalDevice, display); }
};


struct AcquireXlibDisplayEXT
{
    VkResult result;
    format::HandleId physicalDevice;
    uint64_t dpy;
    format::HandleId display;

    auto GetTuple() const { return std::tie(result, physicalDevice, dpy, display); }
};


struct GetRandROutputDisplayEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint64_t dpy;
    size_t rrOutput;
    HandlePointerDecoder<VkDisplayKHR> pDisplay;

    auto GetTuple() const { return std::tie(result, physicalDevice, dpy, rrOutput, pDisplay); }
};


struct GetPhysicalDeviceSurfaceCapabilities2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    StructPointerDecoder<Decoded_VkSurfaceCapabilities2EXT> pSurfaceCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pSurfaceCapabilities); }
};


struct DisplayPowerControlEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId display;
    StructPointerDecoder<Decoded_VkDisplayPowerInfoEXT> pDisplayPowerInfo;

    auto GetTuple() const { return std::tie(result, device, display, pDisplayPowerInfo); }
};


struct RegisterDeviceEventEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceEventInfoEXT> pDeviceEventInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkFence> pFence;

    auto GetTuple() const { return std::tie(result, device, pDeviceEventInfo, pAllocator, pFence); }
};


struct RegisterDisplayEventEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId display;
    StructPointerDecoder<Decoded_VkDisplayEventInfoEXT> pDisplayEventInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkFence> pFence;

    auto GetTuple() const { return std::tie(result, device, display, pDisplayEventInfo, pAllocator, pFence); }
};


struct GetSwapchainCounterEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    VkSurfaceCounterFlagBitsEXT counter;
    PointerDecoder<uint64_t> pCounterValue;

    auto GetTuple() const { return std::tie(result, device, swapchain, counter, pCounterValue); }
};


struct GetRefreshCycleDurationGOOGLE
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkRefreshCycleDurationGOOGLE> pDisplayTimingProperties;

    auto GetTuple() const { return std::tie(result, device, swapchain, pDisplayTimingProperties); }
};


struct GetPastPresentationTimingGOOGLE
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    PointerDecoder<uint32_t> pPresentationTimingCount;
    StructPointerDecoder<Decoded_VkPastPresentationTimingGOOGLE> pPresentationTimings;

    auto GetTuple() const { return std::tie(result, device, swapchain, pPresentationTimingCount, pPresentationTimings); }
};


struct CmdSetDiscardRectangleEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstDiscardRectangle;
    uint32_t discardRectangleCount;
    StructPointerDecoder<Decoded_VkRect2D> pDiscardRectangles;

    auto GetTuple() const { return std::tie(commandBuffer, firstDiscardRectangle, discardRectangleCount, pDiscardRectangles); }
};


struct CmdSetDiscardRectangleEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 discardRectangleEnable;

    auto GetTuple() const { return std::tie(commandBuffer, discardRectangleEnable); }
};


struct CmdSetDiscardRectangleModeEXT
{
    format::HandleId commandBuffer;
    VkDiscardRectangleModeEXT discardRectangleMode;

    auto GetTuple() const { return std::tie(commandBuffer, discardRectangleMode); }
};


struct SetHdrMetadataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t swapchainCount;
    HandlePointerDecoder<VkSwapchainKHR> pSwapchains;
    StructPointerDecoder<Decoded_VkHdrMetadataEXT> pMetadata;

    auto GetTuple() const { return std::tie(device, swapchainCount, pSwapchains, pMetadata); }
};


struct CreateIOSSurfaceMVK
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkIOSSurfaceCreateInfoMVK> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct CreateMacOSSurfaceMVK
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkMacOSSurfaceCreateInfoMVK> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct SetDebugUtilsObjectNameEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDebugUtilsObjectNameInfoEXT> pNameInfo;

    auto GetTuple() const { return std::tie(result, device, pNameInfo); }
};


struct SetDebugUtilsObjectTagEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDebugUtilsObjectTagInfoEXT> pTagInfo;

    auto GetTuple() const { return std::tie(result, device, pTagInfo); }
};


struct QueueBeginDebugUtilsLabelEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT> pLabelInfo;

    auto GetTuple() const { return std::tie(queue, pLabelInfo); }
};


struct QueueEndDebugUtilsLabelEXT
{
    format::HandleId queue;

    auto GetTuple() const { return std::tie(queue); }
};


struct QueueInsertDebugUtilsLabelEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT> pLabelInfo;

    auto GetTuple() const { return std::tie(queue, pLabelInfo); }
};


struct CmdBeginDebugUtilsLabelEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT> pLabelInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pLabelInfo); }
};


struct CmdEndDebugUtilsLabelEXT
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};


struct CmdInsertDebugUtilsLabelEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT> pLabelInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pLabelInfo); }
};


struct CreateDebugUtilsMessengerEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkDebugUtilsMessengerCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDebugUtilsMessengerEXT> pMessenger;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pMessenger); }
};


struct DestroyDebugUtilsMessengerEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    format::HandleId messenger;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(instance, messenger, pAllocator); }
};


struct SubmitDebugUtilsMessageEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity;
    VkDebugUtilsMessageTypeFlagsEXT messageTypes;
    StructPointerDecoder<Decoded_VkDebugUtilsMessengerCallbackDataEXT> pCallbackData;

    auto GetTuple() const { return std::tie(instance, messageSeverity, messageTypes, pCallbackData); }
};


struct GetAndroidHardwareBufferPropertiesANDROID
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint64_t buffer;
    StructPointerDecoder<Decoded_VkAndroidHardwareBufferPropertiesANDROID> pProperties;

    auto GetTuple() const { return std::tie(result, device, buffer, pProperties); }
};


struct GetMemoryAndroidHardwareBufferANDROID
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetAndroidHardwareBufferInfoANDROID> pInfo;
    PointerDecoder<uint64_t, void*> pBuffer;

    auto GetTuple() const { return std::tie(result, device, pInfo, pBuffer); }
};


struct CreateGpaSessionAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGpaSessionCreateInfoAMD> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkGpaSessionAMD> pGpaSession;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pGpaSession); }
};


struct DestroyGpaSessionAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId gpaSession;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, gpaSession, pAllocator); }
};


struct SetGpaDeviceClockModeAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGpaDeviceClockModeInfoAMD> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct GetGpaDeviceClockInfoAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGpaDeviceGetClockInfoAMD> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct CmdBeginGpaSessionAMD
{
    VkResult result;
    format::HandleId commandBuffer;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(result, commandBuffer, gpaSession); }
};


struct CmdEndGpaSessionAMD
{
    VkResult result;
    format::HandleId commandBuffer;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(result, commandBuffer, gpaSession); }
};


struct CmdBeginGpaSampleAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    format::HandleId gpaSession;
    StructPointerDecoder<Decoded_VkGpaSampleBeginInfoAMD> pGpaSampleBeginInfo;
    PointerDecoder<uint32_t> pSampleID;

    auto GetTuple() const { return std::tie(result, commandBuffer, gpaSession, pGpaSampleBeginInfo, pSampleID); }
};


struct CmdEndGpaSampleAMD
{
    format::HandleId commandBuffer;
    format::HandleId gpaSession;
    uint32_t sampleID;

    auto GetTuple() const { return std::tie(commandBuffer, gpaSession, sampleID); }
};


struct GetGpaSessionStatusAMD
{
    VkResult result;
    format::HandleId device;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(result, device, gpaSession); }
};


struct GetGpaSessionResultsAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId gpaSession;
    uint32_t sampleID;
    PointerDecoder<size_t> pSizeInBytes;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, gpaSession, sampleID, pSizeInBytes, pData); }
};


struct ResetGpaSessionAMD
{
    VkResult result;
    format::HandleId device;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(result, device, gpaSession); }
};


struct CmdCopyGpaSessionResultsAMD
{
    format::HandleId commandBuffer;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(commandBuffer, gpaSession); }
};


struct WriteSamplerDescriptorsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t samplerCount;
    StructPointerDecoder<Decoded_VkSamplerCreateInfo> pSamplers;
    StructPointerDecoder<Decoded_VkHostAddressRangeEXT> pDescriptors;

    auto GetTuple() const { return std::tie(result, device, samplerCount, pSamplers, pDescriptors); }
};


struct WriteResourceDescriptorsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t resourceCount;
    StructPointerDecoder<Decoded_VkResourceDescriptorInfoEXT> pResources;
    StructPointerDecoder<Decoded_VkHostAddressRangeEXT> pDescriptors;

    auto GetTuple() const { return std::tie(result, device, resourceCount, pResources, pDescriptors); }
};


struct CmdBindSamplerHeapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindHeapInfoEXT> pBindInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindInfo); }
};


struct CmdBindResourceHeapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindHeapInfoEXT> pBindInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindInfo); }
};


struct CmdPushDataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushDataInfoEXT> pPushDataInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushDataInfo); }
};


struct GetPhysicalDeviceDescriptorSizeEXT
{
    VkDeviceSize result;
    format::HandleId physicalDevice;
    VkDescriptorType descriptorType;

    auto GetTuple() const { return std::tie(result, physicalDevice, descriptorType); }
};


struct RegisterCustomBorderColorEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSamplerCustomBorderColorCreateInfoEXT> pBorderColor;
    VkBool32 requestIndex;
    PointerDecoder<uint32_t> pIndex;

    auto GetTuple() const { return std::tie(result, device, pBorderColor, requestIndex, pIndex); }
};


struct UnregisterCustomBorderColorEXT
{
    format::HandleId device;
    uint32_t index;

    auto GetTuple() const { return std::tie(device, index); }
};


struct CmdSetSampleLocationsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSampleLocationsInfoEXT> pSampleLocationsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSampleLocationsInfo); }
};


struct GetPhysicalDeviceMultisamplePropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkSampleCountFlagBits samples;
    StructPointerDecoder<Decoded_VkMultisamplePropertiesEXT> pMultisampleProperties;

    auto GetTuple() const { return std::tie(physicalDevice, samples, pMultisampleProperties); }
};


struct GetImageDrmFormatModifierPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageDrmFormatModifierPropertiesEXT> pProperties;

    auto GetTuple() const { return std::tie(result, device, image, pProperties); }
};


struct CreateValidationCacheEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkValidationCacheCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkValidationCacheEXT> pValidationCache;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pValidationCache); }
};


struct DestroyValidationCacheEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId validationCache;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, validationCache, pAllocator); }
};


struct MergeValidationCachesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId dstCache;
    uint32_t srcCacheCount;
    HandlePointerDecoder<VkValidationCacheEXT> pSrcCaches;

    auto GetTuple() const { return std::tie(result, device, dstCache, srcCacheCount, pSrcCaches); }
};


struct GetValidationCacheDataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId validationCache;
    PointerDecoder<size_t> pDataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, validationCache, pDataSize, pData); }
};


struct CmdBindShadingRateImageNV
{
    format::HandleId commandBuffer;
    format::HandleId imageView;
    VkImageLayout imageLayout;

    auto GetTuple() const { return std::tie(commandBuffer, imageView, imageLayout); }
};


struct CmdSetViewportShadingRatePaletteNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstViewport;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkShadingRatePaletteNV> pShadingRatePalettes;

    auto GetTuple() const { return std::tie(commandBuffer, firstViewport, viewportCount, pShadingRatePalettes); }
};


struct CmdSetCoarseSampleOrderNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkCoarseSampleOrderTypeNV sampleOrderType;
    uint32_t customSampleOrderCount;
    StructPointerDecoder<Decoded_VkCoarseSampleOrderCustomNV> pCustomSampleOrders;

    auto GetTuple() const { return std::tie(commandBuffer, sampleOrderType, customSampleOrderCount, pCustomSampleOrders); }
};


struct CreateAccelerationStructureNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoNV> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkAccelerationStructureNV> pAccelerationStructure;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pAccelerationStructure); }
};


struct DestroyAccelerationStructureNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId accelerationStructure;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, accelerationStructure, pAllocator); }
};


struct GetAccelerationStructureMemoryRequirementsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureMemoryRequirementsInfoNV> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct BindAccelerationStructureMemoryNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindAccelerationStructureMemoryInfoNV> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};


struct CmdBuildAccelerationStructureNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkAccelerationStructureInfoNV> pInfo;
    format::HandleId instanceData;
    VkDeviceSize instanceOffset;
    VkBool32 update;
    format::HandleId dst;
    format::HandleId src;
    format::HandleId scratch;
    VkDeviceSize scratchOffset;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo, instanceData, instanceOffset, update, dst, src, scratch, scratchOffset); }
};


struct CmdCopyAccelerationStructureNV
{
    format::HandleId commandBuffer;
    format::HandleId dst;
    format::HandleId src;
    VkCopyAccelerationStructureModeKHR mode;

    auto GetTuple() const { return std::tie(commandBuffer, dst, src, mode); }
};


struct CmdTraceRaysNV
{
    format::HandleId commandBuffer;
    format::HandleId raygenShaderBindingTableBuffer;
    VkDeviceSize raygenShaderBindingOffset;
    format::HandleId missShaderBindingTableBuffer;
    VkDeviceSize missShaderBindingOffset;
    VkDeviceSize missShaderBindingStride;
    format::HandleId hitShaderBindingTableBuffer;
    VkDeviceSize hitShaderBindingOffset;
    VkDeviceSize hitShaderBindingStride;
    format::HandleId callableShaderBindingTableBuffer;
    VkDeviceSize callableShaderBindingOffset;
    VkDeviceSize callableShaderBindingStride;
    uint32_t width;
    uint32_t height;
    uint32_t depth;

    auto GetTuple() const { return std::tie(commandBuffer, raygenShaderBindingTableBuffer, raygenShaderBindingOffset, missShaderBindingTableBuffer, missShaderBindingOffset, missShaderBindingStride, hitShaderBindingTableBuffer, hitShaderBindingOffset, hitShaderBindingStride, callableShaderBindingTableBuffer, callableShaderBindingOffset, callableShaderBindingStride, width, height, depth); }
};


struct CreateRayTracingPipelinesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipelineCache;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoNV> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipeline> pPipelines;

    auto GetTuple() const { return std::tie(result, device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines); }
};


struct GetRayTracingShaderGroupHandlesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t firstGroup;
    uint32_t groupCount;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pipeline, firstGroup, groupCount, dataSize, pData); }
};


struct GetRayTracingShaderGroupHandlesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t firstGroup;
    uint32_t groupCount;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pipeline, firstGroup, groupCount, dataSize, pData); }
};


struct GetAccelerationStructureHandleNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId accelerationStructure;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, accelerationStructure, dataSize, pData); }
};


struct CmdWriteAccelerationStructuresPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t accelerationStructureCount;
    HandlePointerDecoder<VkAccelerationStructureNV> pAccelerationStructures;
    VkQueryType queryType;
    format::HandleId queryPool;
    uint32_t firstQuery;

    auto GetTuple() const { return std::tie(commandBuffer, accelerationStructureCount, pAccelerationStructures, queryType, queryPool, firstQuery); }
};


struct CompileDeferredNV
{
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t shader;

    auto GetTuple() const { return std::tie(result, device, pipeline, shader); }
};


struct GetMemoryHostPointerPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    uint64_t pHostPointer;
    StructPointerDecoder<Decoded_VkMemoryHostPointerPropertiesEXT> pMemoryHostPointerProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, pHostPointer, pMemoryHostPointerProperties); }
};


struct CmdWriteBufferMarkerAMD
{
    format::HandleId commandBuffer;
    VkPipelineStageFlagBits pipelineStage;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    uint32_t marker;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineStage, dstBuffer, dstOffset, marker); }
};


struct CmdWriteBufferMarker2AMD
{
    format::HandleId commandBuffer;
    VkPipelineStageFlags2 stage;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    uint32_t marker;

    auto GetTuple() const { return std::tie(commandBuffer, stage, dstBuffer, dstOffset, marker); }
};


struct GetPhysicalDeviceCalibrateableTimeDomainsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pTimeDomainCount;
    PointerDecoder<VkTimeDomainKHR> pTimeDomains;

    auto GetTuple() const { return std::tie(result, physicalDevice, pTimeDomainCount, pTimeDomains); }
};


struct GetCalibratedTimestampsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t timestampCount;
    StructPointerDecoder<Decoded_VkCalibratedTimestampInfoKHR> pTimestampInfos;
    PointerDecoder<uint64_t> pTimestamps;
    PointerDecoder<uint64_t> pMaxDeviation;

    auto GetTuple() const { return std::tie(result, device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation); }
};


struct CmdDrawMeshTasksNV
{
    format::HandleId commandBuffer;
    uint32_t taskCount;
    uint32_t firstTask;

    auto GetTuple() const { return std::tie(commandBuffer, taskCount, firstTask); }
};


struct CmdDrawMeshTasksIndirectNV
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    uint32_t drawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, drawCount, stride); }
};


struct CmdDrawMeshTasksIndirectCountNV
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};


struct CmdSetExclusiveScissorEnableNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstExclusiveScissor;
    uint32_t exclusiveScissorCount;
    PointerDecoder<VkBool32> pExclusiveScissorEnables;

    auto GetTuple() const { return std::tie(commandBuffer, firstExclusiveScissor, exclusiveScissorCount, pExclusiveScissorEnables); }
};


struct CmdSetExclusiveScissorNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstExclusiveScissor;
    uint32_t exclusiveScissorCount;
    StructPointerDecoder<Decoded_VkRect2D> pExclusiveScissors;

    auto GetTuple() const { return std::tie(commandBuffer, firstExclusiveScissor, exclusiveScissorCount, pExclusiveScissors); }
};


struct CmdSetCheckpointNV
{
    format::HandleId commandBuffer;
    uint64_t pCheckpointMarker;

    auto GetTuple() const { return std::tie(commandBuffer, pCheckpointMarker); }
};


struct GetQueueCheckpointDataNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    PointerDecoder<uint32_t> pCheckpointDataCount;
    StructPointerDecoder<Decoded_VkCheckpointDataNV> pCheckpointData;

    auto GetTuple() const { return std::tie(queue, pCheckpointDataCount, pCheckpointData); }
};


struct GetQueueCheckpointData2NV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    PointerDecoder<uint32_t> pCheckpointDataCount;
    StructPointerDecoder<Decoded_VkCheckpointData2NV> pCheckpointData;

    auto GetTuple() const { return std::tie(queue, pCheckpointDataCount, pCheckpointData); }
};


struct SetSwapchainPresentTimingQueueSizeEXT
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    uint32_t size;

    auto GetTuple() const { return std::tie(result, device, swapchain, size); }
};


struct GetSwapchainTimingPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkSwapchainTimingPropertiesEXT> pSwapchainTimingProperties;
    PointerDecoder<uint64_t> pSwapchainTimingPropertiesCounter;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSwapchainTimingProperties, pSwapchainTimingPropertiesCounter); }
};


struct GetSwapchainTimeDomainPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkSwapchainTimeDomainPropertiesEXT> pSwapchainTimeDomainProperties;
    PointerDecoder<uint64_t> pTimeDomainsCounter;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSwapchainTimeDomainProperties, pTimeDomainsCounter); }
};


struct GetPastPresentationTimingEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPastPresentationTimingInfoEXT> pPastPresentationTimingInfo;
    StructPointerDecoder<Decoded_VkPastPresentationTimingPropertiesEXT> pPastPresentationTimingProperties;

    auto GetTuple() const { return std::tie(result, device, pPastPresentationTimingInfo, pPastPresentationTimingProperties); }
};


struct InitializePerformanceApiINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkInitializePerformanceApiInfoINTEL> pInitializeInfo;

    auto GetTuple() const { return std::tie(result, device, pInitializeInfo); }
};


struct UninitializePerformanceApiINTEL
{
    format::HandleId device;

    auto GetTuple() const { return std::tie(device); }
};


struct CmdSetPerformanceMarkerINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerformanceMarkerInfoINTEL> pMarkerInfo;

    auto GetTuple() const { return std::tie(result, commandBuffer, pMarkerInfo); }
};


struct CmdSetPerformanceStreamMarkerINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerformanceStreamMarkerInfoINTEL> pMarkerInfo;

    auto GetTuple() const { return std::tie(result, commandBuffer, pMarkerInfo); }
};


struct CmdSetPerformanceOverrideINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerformanceOverrideInfoINTEL> pOverrideInfo;

    auto GetTuple() const { return std::tie(result, commandBuffer, pOverrideInfo); }
};


struct AcquirePerformanceConfigurationINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPerformanceConfigurationAcquireInfoINTEL> pAcquireInfo;
    HandlePointerDecoder<VkPerformanceConfigurationINTEL> pConfiguration;

    auto GetTuple() const { return std::tie(result, device, pAcquireInfo, pConfiguration); }
};


struct ReleasePerformanceConfigurationINTEL
{
    VkResult result;
    format::HandleId device;
    format::HandleId configuration;

    auto GetTuple() const { return std::tie(result, device, configuration); }
};


struct QueueSetPerformanceConfigurationINTEL
{
    VkResult result;
    format::HandleId queue;
    format::HandleId configuration;

    auto GetTuple() const { return std::tie(result, queue, configuration); }
};


struct GetPerformanceParameterINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkPerformanceParameterTypeINTEL parameter;
    StructPointerDecoder<Decoded_VkPerformanceValueINTEL> pValue;

    auto GetTuple() const { return std::tie(result, device, parameter, pValue); }
};


struct SetLocalDimmingAMD
{
    format::HandleId device;
    format::HandleId swapChain;
    VkBool32 localDimmingEnable;

    auto GetTuple() const { return std::tie(device, swapChain, localDimmingEnable); }
};


struct CreateImagePipeSurfaceFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkImagePipeSurfaceCreateInfoFUCHSIA> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct CreateMetalSurfaceEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkMetalSurfaceCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct GetBufferDeviceAddressEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct GetPhysicalDeviceToolPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pToolCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceToolProperties> pToolProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pToolCount, pToolProperties); }
};


struct GetPhysicalDeviceCooperativeMatrixPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeMatrixPropertiesNV> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct GetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pCombinationCount;
    StructPointerDecoder<Decoded_VkFramebufferMixedSamplesCombinationNV> pCombinations;

    auto GetTuple() const { return std::tie(result, physicalDevice, pCombinationCount, pCombinations); }
};


struct GetPhysicalDeviceSurfacePresentModes2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR> pSurfaceInfo;
    PointerDecoder<uint32_t> pPresentModeCount;
    PointerDecoder<VkPresentModeKHR> pPresentModes;

    auto GetTuple() const { return std::tie(result, physicalDevice, pSurfaceInfo, pPresentModeCount, pPresentModes); }
};


struct AcquireFullScreenExclusiveModeEXT
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;

    auto GetTuple() const { return std::tie(result, device, swapchain); }
};


struct ReleaseFullScreenExclusiveModeEXT
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;

    auto GetTuple() const { return std::tie(result, device, swapchain); }
};


struct GetDeviceGroupSurfacePresentModes2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR> pSurfaceInfo;
    PointerDecoder<VkDeviceGroupPresentModeFlagsKHR> pModes;

    auto GetTuple() const { return std::tie(result, device, pSurfaceInfo, pModes); }
};


struct CreateHeadlessSurfaceEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkHeadlessSurfaceCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct CmdSetLineStippleEXT
{
    format::HandleId commandBuffer;
    uint32_t lineStippleFactor;
    uint16_t lineStipplePattern;

    auto GetTuple() const { return std::tie(commandBuffer, lineStippleFactor, lineStipplePattern); }
};


struct ResetQueryPoolEXT
{
    format::HandleId device;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;

    auto GetTuple() const { return std::tie(device, queryPool, firstQuery, queryCount); }
};


struct CmdSetCullModeEXT
{
    format::HandleId commandBuffer;
    VkCullModeFlags cullMode;

    auto GetTuple() const { return std::tie(commandBuffer, cullMode); }
};


struct CmdSetFrontFaceEXT
{
    format::HandleId commandBuffer;
    VkFrontFace frontFace;

    auto GetTuple() const { return std::tie(commandBuffer, frontFace); }
};


struct CmdSetPrimitiveTopologyEXT
{
    format::HandleId commandBuffer;
    VkPrimitiveTopology primitiveTopology;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveTopology); }
};


struct CmdSetViewportWithCountEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewport> pViewports;

    auto GetTuple() const { return std::tie(commandBuffer, viewportCount, pViewports); }
};


struct CmdSetScissorWithCountEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t scissorCount;
    StructPointerDecoder<Decoded_VkRect2D> pScissors;

    auto GetTuple() const { return std::tie(commandBuffer, scissorCount, pScissors); }
};


struct CmdBindVertexBuffers2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<VkDeviceSize> pOffsets;
    PointerDecoder<VkDeviceSize> pSizes;
    PointerDecoder<VkDeviceSize> pStrides;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides); }
};


struct CmdSetDepthTestEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthTestEnable); }
};


struct CmdSetDepthWriteEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthWriteEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthWriteEnable); }
};


struct CmdSetDepthCompareOpEXT
{
    format::HandleId commandBuffer;
    VkCompareOp depthCompareOp;

    auto GetTuple() const { return std::tie(commandBuffer, depthCompareOp); }
};


struct CmdSetDepthBoundsTestEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthBoundsTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthBoundsTestEnable); }
};


struct CmdSetStencilTestEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 stencilTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, stencilTestEnable); }
};


struct CmdSetStencilOpEXT
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    VkStencilOp failOp;
    VkStencilOp passOp;
    VkStencilOp depthFailOp;
    VkCompareOp compareOp;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp); }
};


struct CopyMemoryToImageEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyMemoryToImageInfo> pCopyMemoryToImageInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyMemoryToImageInfo); }
};


struct CopyImageToMemoryEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyImageToMemoryInfo> pCopyImageToMemoryInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyImageToMemoryInfo); }
};


struct CopyImageToImageEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyImageToImageInfo> pCopyImageToImageInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyImageToImageInfo); }
};


struct TransitionImageLayoutEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t transitionCount;
    StructPointerDecoder<Decoded_VkHostImageLayoutTransitionInfo> pTransitions;

    auto GetTuple() const { return std::tie(result, device, transitionCount, pTransitions); }
};


struct GetImageSubresourceLayout2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageSubresource2> pSubresource;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, image, pSubresource, pLayout); }
};


struct ReleaseSwapchainImagesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkReleaseSwapchainImagesInfoKHR> pReleaseInfo;

    auto GetTuple() const { return std::tie(result, device, pReleaseInfo); }
};


struct GetGeneratedCommandsMemoryRequirementsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGeneratedCommandsMemoryRequirementsInfoNV> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct CmdPreprocessGeneratedCommandsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoNV> pGeneratedCommandsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pGeneratedCommandsInfo); }
};


struct CmdExecuteGeneratedCommandsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkBool32 isPreprocessed;
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoNV> pGeneratedCommandsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, isPreprocessed, pGeneratedCommandsInfo); }
};


struct CmdBindPipelineShaderGroupNV
{
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId pipeline;
    uint32_t groupIndex;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, pipeline, groupIndex); }
};


struct CreateIndirectCommandsLayoutNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkIndirectCommandsLayoutCreateInfoNV> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkIndirectCommandsLayoutNV> pIndirectCommandsLayout;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pIndirectCommandsLayout); }
};


struct DestroyIndirectCommandsLayoutNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectCommandsLayout;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, indirectCommandsLayout, pAllocator); }
};


struct CmdSetDepthBias2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDepthBiasInfoEXT> pDepthBiasInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDepthBiasInfo); }
};


struct AcquireDrmDisplayEXT
{
    VkResult result;
    format::HandleId physicalDevice;
    int32_t drmFd;
    format::HandleId display;

    auto GetTuple() const { return std::tie(result, physicalDevice, drmFd, display); }
};


struct GetDrmDisplayEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    int32_t drmFd;
    uint32_t connectorId;
    HandlePointerDecoder<VkDisplayKHR> display;

    auto GetTuple() const { return std::tie(result, physicalDevice, drmFd, connectorId, display); }
};


struct CreatePrivateDataSlotEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPrivateDataSlotCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPrivateDataSlot> pPrivateDataSlot;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pPrivateDataSlot); }
};


struct DestroyPrivateDataSlotEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId privateDataSlot;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, privateDataSlot, pAllocator); }
};


struct SetPrivateDataEXT
{
    VkResult result;
    format::HandleId device;
    VkObjectType objectType;
    uint64_t objectHandle;
    format::HandleId privateDataSlot;
    uint64_t data;

    auto GetTuple() const { return std::tie(result, device, objectType, objectHandle, privateDataSlot, data); }
};


struct GetPrivateDataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    VkObjectType objectType;
    uint64_t objectHandle;
    format::HandleId privateDataSlot;
    PointerDecoder<uint64_t> pData;

    auto GetTuple() const { return std::tie(device, objectType, objectHandle, privateDataSlot, pData); }
};


struct QueueSetPerfHintQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkPerfHintInfoQCOM> pPerfHintInfo;

    auto GetTuple() const { return std::tie(result, queue, pPerfHintInfo); }
};


struct CmdDispatchTileQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDispatchTileInfoQCOM> pDispatchTileInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDispatchTileInfo); }
};


struct CmdBeginPerTileExecutionQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerTileBeginInfoQCOM> pPerTileBeginInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPerTileBeginInfo); }
};


struct CmdEndPerTileExecutionQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerTileEndInfoQCOM> pPerTileEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPerTileEndInfo); }
};


struct GetDescriptorSetLayoutSizeEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId layout;
    PointerDecoder<VkDeviceSize> pLayoutSizeInBytes;

    auto GetTuple() const { return std::tie(device, layout, pLayoutSizeInBytes); }
};


struct GetDescriptorSetLayoutBindingOffsetEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId layout;
    uint32_t binding;
    PointerDecoder<VkDeviceSize> pOffset;

    auto GetTuple() const { return std::tie(device, layout, binding, pOffset); }
};


struct GetDescriptorEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorGetInfoEXT> pDescriptorInfo;
    size_t dataSize;
    PointerDecoder<uint8_t> pDescriptor;

    auto GetTuple() const { return std::tie(device, pDescriptorInfo, dataSize, pDescriptor); }
};


struct CmdBindDescriptorBuffersEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t bufferCount;
    StructPointerDecoder<Decoded_VkDescriptorBufferBindingInfoEXT> pBindingInfos;

    auto GetTuple() const { return std::tie(commandBuffer, bufferCount, pBindingInfos); }
};


struct CmdSetDescriptorBufferOffsetsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t firstSet;
    uint32_t setCount;
    PointerDecoder<uint32_t> pBufferIndices;
    PointerDecoder<VkDeviceSize> pOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, firstSet, setCount, pBufferIndices, pOffsets); }
};


struct CmdBindDescriptorBufferEmbeddedSamplersEXT
{
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t set;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, set); }
};


struct CmdSetFragmentShadingRateEnumNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkFragmentShadingRateNV shadingRate;
    PointerDecoder<VkFragmentShadingRateCombinerOpKHR> combinerOps;

    auto GetTuple() const { return std::tie(commandBuffer, shadingRate, combinerOps); }
};


struct GetDeviceFaultInfoEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceFaultCountsEXT> pFaultCounts;
    StructPointerDecoder<Decoded_VkDeviceFaultInfoEXT> pFaultInfo;

    auto GetTuple() const { return std::tie(result, device, pFaultCounts, pFaultInfo); }
};


struct AcquireWinrtDisplayNV
{
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;

    auto GetTuple() const { return std::tie(result, physicalDevice, display); }
};


struct GetWinrtDisplayNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t deviceRelativeId;
    HandlePointerDecoder<VkDisplayKHR> pDisplay;

    auto GetTuple() const { return std::tie(result, physicalDevice, deviceRelativeId, pDisplay); }
};


struct CreateDirectFBSurfaceEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkDirectFBSurfaceCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct GetPhysicalDeviceDirectFBPresentationSupportEXT
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t dfb;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, dfb); }
};


struct CmdSetVertexInputEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t vertexBindingDescriptionCount;
    StructPointerDecoder<Decoded_VkVertexInputBindingDescription2EXT> pVertexBindingDescriptions;
    uint32_t vertexAttributeDescriptionCount;
    StructPointerDecoder<Decoded_VkVertexInputAttributeDescription2EXT> pVertexAttributeDescriptions;

    auto GetTuple() const { return std::tie(commandBuffer, vertexBindingDescriptionCount, pVertexBindingDescriptions, vertexAttributeDescriptionCount, pVertexAttributeDescriptions); }
};


struct GetMemoryZirconHandleFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetZirconHandleInfoFUCHSIA> pGetZirconHandleInfo;
    PointerDecoder<uint32_t> pZirconHandle;

    auto GetTuple() const { return std::tie(result, device, pGetZirconHandleInfo, pZirconHandle); }
};


struct GetMemoryZirconHandlePropertiesFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    uint32_t zirconHandle;
    StructPointerDecoder<Decoded_VkMemoryZirconHandlePropertiesFUCHSIA> pMemoryZirconHandleProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, zirconHandle, pMemoryZirconHandleProperties); }
};


struct ImportSemaphoreZirconHandleFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportSemaphoreZirconHandleInfoFUCHSIA> pImportSemaphoreZirconHandleInfo;

    auto GetTuple() const { return std::tie(result, device, pImportSemaphoreZirconHandleInfo); }
};


struct GetSemaphoreZirconHandleFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreGetZirconHandleInfoFUCHSIA> pGetZirconHandleInfo;
    PointerDecoder<uint32_t> pZirconHandle;

    auto GetTuple() const { return std::tie(result, device, pGetZirconHandleInfo, pZirconHandle); }
};


struct CmdBindInvocationMaskHUAWEI
{
    format::HandleId commandBuffer;
    format::HandleId imageView;
    VkImageLayout imageLayout;

    auto GetTuple() const { return std::tie(commandBuffer, imageView, imageLayout); }
};


struct GetMemoryRemoteAddressNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetRemoteAddressInfoNV> pMemoryGetRemoteAddressInfo;
    PointerDecoder<uint64_t, void*> pAddress;

    auto GetTuple() const { return std::tie(result, device, pMemoryGetRemoteAddressInfo, pAddress); }
};


struct CmdSetPatchControlPointsEXT
{
    format::HandleId commandBuffer;
    uint32_t patchControlPoints;

    auto GetTuple() const { return std::tie(commandBuffer, patchControlPoints); }
};


struct CmdSetRasterizerDiscardEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 rasterizerDiscardEnable;

    auto GetTuple() const { return std::tie(commandBuffer, rasterizerDiscardEnable); }
};


struct CmdSetDepthBiasEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthBiasEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthBiasEnable); }
};


struct CmdSetLogicOpEXT
{
    format::HandleId commandBuffer;
    VkLogicOp logicOp;

    auto GetTuple() const { return std::tie(commandBuffer, logicOp); }
};


struct CmdSetPrimitiveRestartEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 primitiveRestartEnable;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveRestartEnable); }
};


struct CreateScreenSurfaceQNX
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkScreenSurfaceCreateInfoQNX> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};


struct GetPhysicalDeviceScreenPresentationSupportQNX
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t window;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, window); }
};


struct CmdSetColorWriteEnableEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t attachmentCount;
    PointerDecoder<VkBool32> pColorWriteEnables;

    auto GetTuple() const { return std::tie(commandBuffer, attachmentCount, pColorWriteEnables); }
};


struct CmdDrawMultiEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t drawCount;
    StructPointerDecoder<Decoded_VkMultiDrawInfoEXT> pVertexInfo;
    uint32_t instanceCount;
    uint32_t firstInstance;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, drawCount, pVertexInfo, instanceCount, firstInstance, stride); }
};


struct CmdDrawMultiIndexedEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t drawCount;
    StructPointerDecoder<Decoded_VkMultiDrawIndexedInfoEXT> pIndexInfo;
    uint32_t instanceCount;
    uint32_t firstInstance;
    uint32_t stride;
    PointerDecoder<int32_t> pVertexOffset;

    auto GetTuple() const { return std::tie(commandBuffer, drawCount, pIndexInfo, instanceCount, firstInstance, stride, pVertexOffset); }
};


struct CreateMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMicromapCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkMicromapEXT> pMicromap;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pMicromap); }
};


struct DestroyMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId micromap;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, micromap, pAllocator); }
};


struct CmdBuildMicromapsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT> pInfos;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos); }
};


struct BuildMicromapsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT> pInfos;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, infoCount, pInfos); }
};


struct CopyMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyMicromapInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};


struct CopyMicromapToMemoryEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyMicromapToMemoryInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};


struct CopyMemoryToMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyMemoryToMicromapInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};


struct WriteMicromapsPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t micromapCount;
    HandlePointerDecoder<VkMicromapEXT> pMicromaps;
    VkQueryType queryType;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;
    size_t stride;

    auto GetTuple() const { return std::tie(result, device, micromapCount, pMicromaps, queryType, dataSize, pData, stride); }
};


struct CmdCopyMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMicromapInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdCopyMicromapToMemoryEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMicromapToMemoryInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdCopyMemoryToMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMemoryToMicromapInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdWriteMicromapsPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t micromapCount;
    HandlePointerDecoder<VkMicromapEXT> pMicromaps;
    VkQueryType queryType;
    format::HandleId queryPool;
    uint32_t firstQuery;

    auto GetTuple() const { return std::tie(commandBuffer, micromapCount, pMicromaps, queryType, queryPool, firstQuery); }
};


struct GetDeviceMicromapCompatibilityEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMicromapVersionInfoEXT> pVersionInfo;
    PointerDecoder<VkAccelerationStructureCompatibilityKHR> pCompatibility;

    auto GetTuple() const { return std::tie(device, pVersionInfo, pCompatibility); }
};


struct GetMicromapBuildSizesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    VkAccelerationStructureBuildTypeKHR buildType;
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT> pBuildInfo;
    StructPointerDecoder<Decoded_VkMicromapBuildSizesInfoEXT> pSizeInfo;

    auto GetTuple() const { return std::tie(device, buildType, pBuildInfo, pSizeInfo); }
};


struct CmdDrawClusterHUAWEI
{
    format::HandleId commandBuffer;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, groupCountX, groupCountY, groupCountZ); }
};


struct CmdDrawClusterIndirectHUAWEI
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset); }
};


struct SetDeviceMemoryPriorityEXT
{
    format::HandleId device;
    format::HandleId memory;
    float priority;

    auto GetTuple() const { return std::tie(device, memory, priority); }
};


struct CmdSetDispatchParametersARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDispatchParametersARM> pDispatchParameters;

    auto GetTuple() const { return std::tie(commandBuffer, pDispatchParameters); }
};


struct GetDescriptorSetLayoutHostMappingInfoVALVE
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetBindingReferenceVALVE> pBindingReference;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutHostMappingInfoVALVE> pHostMapping;

    auto GetTuple() const { return std::tie(device, pBindingReference, pHostMapping); }
};


struct GetDescriptorSetHostMappingVALVE
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorSet;
    PointerDecoder<uint64_t, void*> ppData;

    auto GetTuple() const { return std::tie(device, descriptorSet, ppData); }
};


struct GetPipelineIndirectMemoryRequirementsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkComputePipelineCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pCreateInfo, pMemoryRequirements); }
};


struct CmdUpdatePipelineIndirectBufferNV
{
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId pipeline;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, pipeline); }
};


struct GetPipelineIndirectDeviceAddressNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineIndirectDeviceAddressInfoNV> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct CmdSetDepthClampEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthClampEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthClampEnable); }
};


struct CmdSetPolygonModeEXT
{
    format::HandleId commandBuffer;
    VkPolygonMode polygonMode;

    auto GetTuple() const { return std::tie(commandBuffer, polygonMode); }
};


struct CmdSetRasterizationSamplesEXT
{
    format::HandleId commandBuffer;
    VkSampleCountFlagBits rasterizationSamples;

    auto GetTuple() const { return std::tie(commandBuffer, rasterizationSamples); }
};


struct CmdSetSampleMaskEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkSampleCountFlagBits samples;
    PointerDecoder<VkSampleMask> pSampleMask;

    auto GetTuple() const { return std::tie(commandBuffer, samples, pSampleMask); }
};


struct CmdSetAlphaToCoverageEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 alphaToCoverageEnable;

    auto GetTuple() const { return std::tie(commandBuffer, alphaToCoverageEnable); }
};


struct CmdSetAlphaToOneEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 alphaToOneEnable;

    auto GetTuple() const { return std::tie(commandBuffer, alphaToOneEnable); }
};


struct CmdSetLogicOpEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 logicOpEnable;

    auto GetTuple() const { return std::tie(commandBuffer, logicOpEnable); }
};


struct CmdSetColorBlendEnableEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstAttachment;
    uint32_t attachmentCount;
    PointerDecoder<VkBool32> pColorBlendEnables;

    auto GetTuple() const { return std::tie(commandBuffer, firstAttachment, attachmentCount, pColorBlendEnables); }
};


struct CmdSetColorBlendEquationEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstAttachment;
    uint32_t attachmentCount;
    StructPointerDecoder<Decoded_VkColorBlendEquationEXT> pColorBlendEquations;

    auto GetTuple() const { return std::tie(commandBuffer, firstAttachment, attachmentCount, pColorBlendEquations); }
};


struct CmdSetColorWriteMaskEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstAttachment;
    uint32_t attachmentCount;
    PointerDecoder<VkColorComponentFlags> pColorWriteMasks;

    auto GetTuple() const { return std::tie(commandBuffer, firstAttachment, attachmentCount, pColorWriteMasks); }
};


struct CmdSetTessellationDomainOriginEXT
{
    format::HandleId commandBuffer;
    VkTessellationDomainOrigin domainOrigin;

    auto GetTuple() const { return std::tie(commandBuffer, domainOrigin); }
};


struct CmdSetRasterizationStreamEXT
{
    format::HandleId commandBuffer;
    uint32_t rasterizationStream;

    auto GetTuple() const { return std::tie(commandBuffer, rasterizationStream); }
};


struct CmdSetConservativeRasterizationModeEXT
{
    format::HandleId commandBuffer;
    VkConservativeRasterizationModeEXT conservativeRasterizationMode;

    auto GetTuple() const { return std::tie(commandBuffer, conservativeRasterizationMode); }
};


struct CmdSetExtraPrimitiveOverestimationSizeEXT
{
    format::HandleId commandBuffer;
    float extraPrimitiveOverestimationSize;

    auto GetTuple() const { return std::tie(commandBuffer, extraPrimitiveOverestimationSize); }
};


struct CmdSetDepthClipEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthClipEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthClipEnable); }
};


struct CmdSetSampleLocationsEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 sampleLocationsEnable;

    auto GetTuple() const { return std::tie(commandBuffer, sampleLocationsEnable); }
};


struct CmdSetColorBlendAdvancedEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstAttachment;
    uint32_t attachmentCount;
    StructPointerDecoder<Decoded_VkColorBlendAdvancedEXT> pColorBlendAdvanced;

    auto GetTuple() const { return std::tie(commandBuffer, firstAttachment, attachmentCount, pColorBlendAdvanced); }
};


struct CmdSetProvokingVertexModeEXT
{
    format::HandleId commandBuffer;
    VkProvokingVertexModeEXT provokingVertexMode;

    auto GetTuple() const { return std::tie(commandBuffer, provokingVertexMode); }
};


struct CmdSetLineRasterizationModeEXT
{
    format::HandleId commandBuffer;
    VkLineRasterizationModeEXT lineRasterizationMode;

    auto GetTuple() const { return std::tie(commandBuffer, lineRasterizationMode); }
};


struct CmdSetLineStippleEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 stippledLineEnable;

    auto GetTuple() const { return std::tie(commandBuffer, stippledLineEnable); }
};


struct CmdSetDepthClipNegativeOneToOneEXT
{
    format::HandleId commandBuffer;
    VkBool32 negativeOneToOne;

    auto GetTuple() const { return std::tie(commandBuffer, negativeOneToOne); }
};


struct CmdSetViewportWScalingEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 viewportWScalingEnable;

    auto GetTuple() const { return std::tie(commandBuffer, viewportWScalingEnable); }
};


struct CmdSetViewportSwizzleNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstViewport;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewportSwizzleNV> pViewportSwizzles;

    auto GetTuple() const { return std::tie(commandBuffer, firstViewport, viewportCount, pViewportSwizzles); }
};


struct CmdSetCoverageToColorEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 coverageToColorEnable;

    auto GetTuple() const { return std::tie(commandBuffer, coverageToColorEnable); }
};


struct CmdSetCoverageToColorLocationNV
{
    format::HandleId commandBuffer;
    uint32_t coverageToColorLocation;

    auto GetTuple() const { return std::tie(commandBuffer, coverageToColorLocation); }
};


struct CmdSetCoverageModulationModeNV
{
    format::HandleId commandBuffer;
    VkCoverageModulationModeNV coverageModulationMode;

    auto GetTuple() const { return std::tie(commandBuffer, coverageModulationMode); }
};


struct CmdSetCoverageModulationTableEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 coverageModulationTableEnable;

    auto GetTuple() const { return std::tie(commandBuffer, coverageModulationTableEnable); }
};


struct CmdSetCoverageModulationTableNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t coverageModulationTableCount;
    PointerDecoder<float> pCoverageModulationTable;

    auto GetTuple() const { return std::tie(commandBuffer, coverageModulationTableCount, pCoverageModulationTable); }
};


struct CmdSetShadingRateImageEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 shadingRateImageEnable;

    auto GetTuple() const { return std::tie(commandBuffer, shadingRateImageEnable); }
};


struct CmdSetRepresentativeFragmentTestEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 representativeFragmentTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, representativeFragmentTestEnable); }
};


struct CmdSetCoverageReductionModeNV
{
    format::HandleId commandBuffer;
    VkCoverageReductionModeNV coverageReductionMode;

    auto GetTuple() const { return std::tie(commandBuffer, coverageReductionMode); }
};


struct CreateTensorARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkTensorCreateInfoARM> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkTensorARM> pTensor;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pTensor); }
};


struct DestroyTensorARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId tensor;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, tensor, pAllocator); }
};


struct CreateTensorViewARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkTensorViewCreateInfoARM> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkTensorViewARM> pView;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pView); }
};


struct DestroyTensorViewARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId tensorView;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, tensorView, pAllocator); }
};


struct GetTensorMemoryRequirementsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkTensorMemoryRequirementsInfoARM> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct BindTensorMemoryARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindTensorMemoryInfoARM> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};


struct GetDeviceTensorMemoryRequirementsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceTensorMemoryRequirementsARM> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct CmdCopyTensorARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyTensorInfoARM> pCopyTensorInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyTensorInfo); }
};


struct GetPhysicalDeviceExternalTensorPropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalTensorInfoARM> pExternalTensorInfo;
    StructPointerDecoder<Decoded_VkExternalTensorPropertiesARM> pExternalTensorProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalTensorInfo, pExternalTensorProperties); }
};


struct GetShaderModuleIdentifierEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId shaderModule;
    StructPointerDecoder<Decoded_VkShaderModuleIdentifierEXT> pIdentifier;

    auto GetTuple() const { return std::tie(device, shaderModule, pIdentifier); }
};


struct GetShaderModuleCreateInfoIdentifierEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkShaderModuleCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkShaderModuleIdentifierEXT> pIdentifier;

    auto GetTuple() const { return std::tie(device, pCreateInfo, pIdentifier); }
};


struct GetPhysicalDeviceOpticalFlowImageFormatsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkOpticalFlowImageFormatInfoNV> pOpticalFlowImageFormatInfo;
    PointerDecoder<uint32_t> pFormatCount;
    StructPointerDecoder<Decoded_VkOpticalFlowImageFormatPropertiesNV> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties); }
};


struct CreateOpticalFlowSessionNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkOpticalFlowSessionCreateInfoNV> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkOpticalFlowSessionNV> pSession;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSession); }
};


struct DestroyOpticalFlowSessionNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId session;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, session, pAllocator); }
};


struct BindOpticalFlowSessionImageNV
{
    VkResult result;
    format::HandleId device;
    format::HandleId session;
    VkOpticalFlowSessionBindingPointNV bindingPoint;
    format::HandleId view;
    VkImageLayout layout;

    auto GetTuple() const { return std::tie(result, device, session, bindingPoint, view, layout); }
};


struct CmdOpticalFlowExecuteNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId session;
    StructPointerDecoder<Decoded_VkOpticalFlowExecuteInfoNV> pExecuteInfo;

    auto GetTuple() const { return std::tie(commandBuffer, session, pExecuteInfo); }
};


struct AntiLagUpdateAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAntiLagDataAMD> pData;

    auto GetTuple() const { return std::tie(device, pData); }
};


struct CreateShadersEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkShaderCreateInfoEXT> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkShaderEXT> pShaders;

    auto GetTuple() const { return std::tie(result, device, createInfoCount, pCreateInfos, pAllocator, pShaders); }
};


struct DestroyShaderEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId shader;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, shader, pAllocator); }
};


struct GetShaderBinaryDataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId shader;
    PointerDecoder<size_t> pDataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, shader, pDataSize, pData); }
};


struct CmdBindShadersEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t stageCount;
    PointerDecoder<VkShaderStageFlagBits> pStages;
    HandlePointerDecoder<VkShaderEXT> pShaders;

    auto GetTuple() const { return std::tie(commandBuffer, stageCount, pStages, pShaders); }
};


struct CmdSetDepthClampRangeEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkDepthClampModeEXT depthClampMode;
    StructPointerDecoder<Decoded_VkDepthClampRangeEXT> pDepthClampRange;

    auto GetTuple() const { return std::tie(commandBuffer, depthClampMode, pDepthClampRange); }
};


struct GetFramebufferTilePropertiesQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId framebuffer;
    PointerDecoder<uint32_t> pPropertiesCount;
    StructPointerDecoder<Decoded_VkTilePropertiesQCOM> pProperties;

    auto GetTuple() const { return std::tie(result, device, framebuffer, pPropertiesCount, pProperties); }
};


struct GetDynamicRenderingTilePropertiesQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderingInfo> pRenderingInfo;
    StructPointerDecoder<Decoded_VkTilePropertiesQCOM> pProperties;

    auto GetTuple() const { return std::tie(result, device, pRenderingInfo, pProperties); }
};


struct GetPhysicalDeviceCooperativeVectorPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeVectorPropertiesEXT> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct GetPhysicalDeviceCooperativeVectorPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeVectorPropertiesEXT> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct ConvertCooperativeVectorMatrixEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct ConvertCooperativeVectorMatrixNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct CmdConvertCooperativeVectorMatrixEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT> pInfos;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos); }
};


struct CmdConvertCooperativeVectorMatrixNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT> pInfos;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos); }
};


struct SetLatencySleepModeNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkLatencySleepModeInfoNV> pSleepModeInfo;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSleepModeInfo); }
};


struct LatencySleepNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkLatencySleepInfoNV> pSleepInfo;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSleepInfo); }
};


struct SetLatencyMarkerNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkSetLatencyMarkerInfoNV> pLatencyMarkerInfo;

    auto GetTuple() const { return std::tie(device, swapchain, pLatencyMarkerInfo); }
};


struct GetLatencyTimingsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkGetLatencyMarkerInfoNV> pLatencyMarkerInfo;

    auto GetTuple() const { return std::tie(device, swapchain, pLatencyMarkerInfo); }
};


struct QueueNotifyOutOfBandNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkOutOfBandQueueTypeInfoNV> pQueueTypeInfo;

    auto GetTuple() const { return std::tie(queue, pQueueTypeInfo); }
};


struct CreateDataGraphPipelinesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    format::HandleId pipelineCache;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkDataGraphPipelineCreateInfoARM> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipeline> pPipelines;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines); }
};


struct CreateDataGraphPipelineSessionARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionCreateInfoARM> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDataGraphPipelineSessionARM> pSession;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSession); }
};


struct GetDataGraphPipelineSessionBindPointRequirementsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionBindPointRequirementsInfoARM> pInfo;
    PointerDecoder<uint32_t> pBindPointRequirementCount;
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionBindPointRequirementARM> pBindPointRequirements;

    auto GetTuple() const { return std::tie(result, device, pInfo, pBindPointRequirementCount, pBindPointRequirements); }
};


struct GetDataGraphPipelineSessionMemoryRequirementsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionMemoryRequirementsInfoARM> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct BindDataGraphPipelineSessionMemoryARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindDataGraphPipelineSessionMemoryInfoARM> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};


struct DestroyDataGraphPipelineSessionARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId session;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, session, pAllocator); }
};


struct CmdDispatchDataGraphARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId session;
    StructPointerDecoder<Decoded_VkDataGraphPipelineDispatchInfoARM> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, session, pInfo); }
};


struct GetDataGraphPipelineAvailablePropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineInfoARM> pPipelineInfo;
    PointerDecoder<uint32_t> pPropertiesCount;
    PointerDecoder<VkDataGraphPipelinePropertyARM> pProperties;

    auto GetTuple() const { return std::tie(result, device, pPipelineInfo, pPropertiesCount, pProperties); }
};


struct GetDataGraphPipelinePropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineInfoARM> pPipelineInfo;
    uint32_t propertiesCount;
    StructPointerDecoder<Decoded_VkDataGraphPipelinePropertyQueryResultARM> pProperties;

    auto GetTuple() const { return std::tie(result, device, pPipelineInfo, propertiesCount, pProperties); }
};


struct GetPhysicalDeviceQueueFamilyDataGraphPropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    PointerDecoder<uint32_t> pQueueFamilyDataGraphPropertyCount;
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM> pQueueFamilyDataGraphProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphPropertyCount, pQueueFamilyDataGraphProperties); }
};


struct GetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM> pQueueFamilyDataGraphProcessingEngineInfo;
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphProcessingEnginePropertiesARM> pQueueFamilyDataGraphProcessingEngineProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pQueueFamilyDataGraphProcessingEngineInfo, pQueueFamilyDataGraphProcessingEngineProperties); }
};


struct CmdSetAttachmentFeedbackLoopEnableEXT
{
    format::HandleId commandBuffer;
    VkImageAspectFlags aspectMask;

    auto GetTuple() const { return std::tie(commandBuffer, aspectMask); }
};


struct CmdBindTileMemoryQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkTileMemoryBindInfoQCOM> pTileMemoryBindInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pTileMemoryBindInfo); }
};


struct CmdDecompressMemoryEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDecompressMemoryInfoEXT> pDecompressMemoryInfoEXT;

    auto GetTuple() const { return std::tie(commandBuffer, pDecompressMemoryInfoEXT); }
};


struct CmdDecompressMemoryIndirectCountEXT
{
    format::HandleId commandBuffer;
    VkMemoryDecompressionMethodFlagsEXT decompressionMethod;
    VkDeviceAddress indirectCommandsAddress;
    VkDeviceAddress indirectCommandsCountAddress;
    uint32_t maxDecompressionCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, decompressionMethod, indirectCommandsAddress, indirectCommandsCountAddress, maxDecompressionCount, stride); }
};


struct GetPartitionedAccelerationStructuresBuildSizesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPartitionedAccelerationStructureInstancesInputNV> pInfo;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildSizesInfoKHR> pSizeInfo;

    auto GetTuple() const { return std::tie(device, pInfo, pSizeInfo); }
};


struct CmdBuildPartitionedAccelerationStructuresNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBuildPartitionedAccelerationStructureInfoNV> pBuildInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBuildInfo); }
};


struct GetGeneratedCommandsMemoryRequirementsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGeneratedCommandsMemoryRequirementsInfoEXT> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};


struct CmdPreprocessGeneratedCommandsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT> pGeneratedCommandsInfo;
    format::HandleId stateCommandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer, pGeneratedCommandsInfo, stateCommandBuffer); }
};


struct CmdExecuteGeneratedCommandsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkBool32 isPreprocessed;
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT> pGeneratedCommandsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, isPreprocessed, pGeneratedCommandsInfo); }
};


struct CreateIndirectCommandsLayoutEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkIndirectCommandsLayoutCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkIndirectCommandsLayoutEXT> pIndirectCommandsLayout;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pIndirectCommandsLayout); }
};


struct DestroyIndirectCommandsLayoutEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectCommandsLayout;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, indirectCommandsLayout, pAllocator); }
};


struct CreateIndirectExecutionSetEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkIndirectExecutionSetCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkIndirectExecutionSetEXT> pIndirectExecutionSet;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pIndirectExecutionSet); }
};


struct DestroyIndirectExecutionSetEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectExecutionSet;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, indirectExecutionSet, pAllocator); }
};


struct UpdateIndirectExecutionSetPipelineEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectExecutionSet;
    uint32_t executionSetWriteCount;
    StructPointerDecoder<Decoded_VkWriteIndirectExecutionSetPipelineEXT> pExecutionSetWrites;

    auto GetTuple() const { return std::tie(device, indirectExecutionSet, executionSetWriteCount, pExecutionSetWrites); }
};


struct UpdateIndirectExecutionSetShaderEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectExecutionSet;
    uint32_t executionSetWriteCount;
    StructPointerDecoder<Decoded_VkWriteIndirectExecutionSetShaderEXT> pExecutionSetWrites;

    auto GetTuple() const { return std::tie(device, indirectExecutionSet, executionSetWriteCount, pExecutionSetWrites); }
};


struct GetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeMatrixFlexibleDimensionsPropertiesNV> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};


struct GetMemoryMetalHandleEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetMetalHandleInfoEXT> pGetMetalHandleInfo;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, pGetMetalHandleInfo, pHandle); }
};


struct GetMemoryMetalHandlePropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    uint64_t pHandle;
    StructPointerDecoder<Decoded_VkMemoryMetalHandlePropertiesEXT> pMemoryMetalHandleProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, pHandle, pMemoryMetalHandleProperties); }
};


struct EnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    PointerDecoder<uint32_t> pCounterCount;
    StructPointerDecoder<Decoded_VkPerformanceCounterARM> pCounters;
    StructPointerDecoder<Decoded_VkPerformanceCounterDescriptionARM> pCounterDescriptions;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions); }
};


struct CmdEndRendering2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingEndInfoKHR> pRenderingEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderingEndInfo); }
};


struct CmdBeginCustomResolveEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBeginCustomResolveInfoEXT> pBeginCustomResolveInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBeginCustomResolveInfo); }
};


struct GetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM> pQueueFamilyDataGraphProperties;
    StructPointerDecoder<Decoded_VkDataGraphOpticalFlowImageFormatInfoARM> pOpticalFlowImageFormatInfo;
    PointerDecoder<uint32_t> pFormatCount;
    StructPointerDecoder<Decoded_VkDataGraphOpticalFlowImageFormatPropertiesARM> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphProperties, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties); }
};


struct GetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM> pQueueFamilyDataGraphProperties;
    StructPointerDecoder<Decoded_VkBaseOutStructure> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphProperties, pProperties); }
};


struct CmdSetComputeOccupancyPriorityNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkComputeOccupancyPriorityParametersNV> pParameters;

    auto GetTuple() const { return std::tie(commandBuffer, pParameters); }
};


struct GetPhysicalDeviceCooperativeMatrixProperties2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceCooperativeMatrixInfo2EXT> pCooperativeMatrixInfo;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeMatrixProperties2EXT> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pCooperativeMatrixInfo, pPropertyCount, pProperties); }
};


struct CmdSetPrimitiveRestartIndexEXT
{
    format::HandleId commandBuffer;
    uint32_t primitiveRestartIndex;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveRestartIndex); }
};


struct CreateAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructure;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pAccelerationStructure); }
};


struct DestroyAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId accelerationStructure;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, accelerationStructure, pAllocator); }
};


struct CmdBuildAccelerationStructuresKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR> pInfos;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*> ppBuildRangeInfos;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos, ppBuildRangeInfos); }
};


struct CmdBuildAccelerationStructuresIndirectKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR> pInfos;
    PointerDecoder<VkDeviceAddress> pIndirectDeviceAddresses;
    PointerDecoder<uint32_t> pIndirectStrides;
    PointerDecoder<uint32_t*> ppMaxPrimitiveCounts;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos, pIndirectDeviceAddresses, pIndirectStrides, ppMaxPrimitiveCounts); }
};


struct CopyAccelerationStructureToMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureToMemoryInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};


struct CopyMemoryToAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyMemoryToAccelerationStructureInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};


struct WriteAccelerationStructuresPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t accelerationStructureCount;
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructures;
    VkQueryType queryType;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;
    size_t stride;

    auto GetTuple() const { return std::tie(result, device, accelerationStructureCount, pAccelerationStructures, queryType, dataSize, pData, stride); }
};


struct CmdCopyAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdCopyAccelerationStructureToMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureToMemoryInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct CmdCopyMemoryToAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMemoryToAccelerationStructureInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};


struct GetAccelerationStructureDeviceAddressKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureDeviceAddressInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};


struct CmdWriteAccelerationStructuresPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t accelerationStructureCount;
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructures;
    VkQueryType queryType;
    format::HandleId queryPool;
    uint32_t firstQuery;

    auto GetTuple() const { return std::tie(commandBuffer, accelerationStructureCount, pAccelerationStructures, queryType, queryPool, firstQuery); }
};


struct GetDeviceAccelerationStructureCompatibilityKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureVersionInfoKHR> pVersionInfo;
    PointerDecoder<VkAccelerationStructureCompatibilityKHR> pCompatibility;

    auto GetTuple() const { return std::tie(device, pVersionInfo, pCompatibility); }
};


struct GetAccelerationStructureBuildSizesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    VkAccelerationStructureBuildTypeKHR buildType;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR> pBuildInfo;
    PointerDecoder<uint32_t> pMaxPrimitiveCounts;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildSizesInfoKHR> pSizeInfo;

    auto GetTuple() const { return std::tie(device, buildType, pBuildInfo, pMaxPrimitiveCounts, pSizeInfo); }
};


struct CmdTraceRaysKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pRaygenShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pMissShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pHitShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pCallableShaderBindingTable;
    uint32_t width;
    uint32_t height;
    uint32_t depth;

    auto GetTuple() const { return std::tie(commandBuffer, pRaygenShaderBindingTable, pMissShaderBindingTable, pHitShaderBindingTable, pCallableShaderBindingTable, width, height, depth); }
};


struct GetRayTracingCaptureReplayShaderGroupHandlesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t firstGroup;
    uint32_t groupCount;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pipeline, firstGroup, groupCount, dataSize, pData); }
};


struct CmdTraceRaysIndirectKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pRaygenShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pMissShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pHitShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pCallableShaderBindingTable;
    VkDeviceAddress indirectDeviceAddress;

    auto GetTuple() const { return std::tie(commandBuffer, pRaygenShaderBindingTable, pMissShaderBindingTable, pHitShaderBindingTable, pCallableShaderBindingTable, indirectDeviceAddress); }
};


struct GetRayTracingShaderGroupStackSizeKHR
{
    VkDeviceSize result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t group;
    VkShaderGroupShaderKHR groupShader;

    auto GetTuple() const { return std::tie(result, device, pipeline, group, groupShader); }
};


struct CmdSetRayTracingPipelineStackSizeKHR
{
    format::HandleId commandBuffer;
    uint32_t pipelineStackSize;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineStackSize); }
};


struct CmdDrawMeshTasksEXT
{
    format::HandleId commandBuffer;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, groupCountX, groupCountY, groupCountZ); }
};


struct CmdDrawMeshTasksIndirectEXT
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    uint32_t drawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, drawCount, stride); }
};


struct CmdDrawMeshTasksIndirectCountEXT
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};


GFXRECON_END_NAMESPACE(args)
GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_GENERATED_VULKAN_DECODER_ARGS_H
