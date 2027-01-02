/*
** Copyright (c) 2021-2023 LunarG, Inc.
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

#include "decode/vulkan_virtual_swapchain.h"
#include "Vulkan-Utility-Libraries/vk_format_utils.h"
#include "decode/vulkan_resource_allocator.h"
#include "decode/decoder_util.h"
#include "graphics/vulkan_resources_util.h"
#include "decode/vulkan_swapchain_format.h"
#include "decode/vulkan_temporary_objects.h"
#include "generated/generated_vulkan_enum_to_string.h"
#include "util/callbacks.h"
#include "vulkan/vulkan_core.h"
#include <cmath>
#include <sstream>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

void VulkanVirtualSwapchain::CleanDeviceResources(VkDevice                                   device,
                                                  const graphics::VulkanInjectedDeviceCalls* device_table)
{
    GFXRECON_UNREFERENCED_PARAMETER(device_table);
    GFXRECON_ASSERT(device != VK_NULL_HANDLE);

    // AdhocDeviceData releases its swapchains and command-pool
    adhoc_device_data_.erase(device);
}

VulkanVirtualSwapchain::AdhocDeviceData::~AdhocDeviceData()
{
    if (!injected_calls.has_value())
    {
        // Never populated; there is nothing to destroy.
        GFXRECON_ASSERT(swapchains.empty() && (copy_util == nullptr) && (command_pool == VK_NULL_HANDLE));
        return;
    }

    // Keep the injected-commands window open for all cleanup, including
    // copy_util's destructor, which destroys its own staging resources.
    auto injected = injected_calls->Open();

    // free swapchains before command-pool
    swapchains.clear();
    copy_util.reset();

    if (command_pool != VK_NULL_HANDLE)
    {
        GFXRECON_ASSERT(device != VK_NULL_HANDLE);
        injected->DestroyCommandPool(device, command_pool, nullptr);
    }
}

bool VulkanVirtualSwapchain::AddSwapchainResourceData(VkSwapchainKHR swapchain)
{
    auto data = std::make_unique<SwapchainResourceData>();
    if (data == nullptr)
    {
        GFXRECON_LOG_ERROR("Virtual swapchain failed creating swapchain resource data during vkCreateSwapchainKHR");
        return false;
    }
    swapchain_resources_.emplace(swapchain, std::move(data));
    return true;
}

VkResult VulkanVirtualSwapchain::CreateSwapchainKHR(VkResult                                   original_result,
                                                    PFN_vkCreateSwapchainKHR                   func,
                                                    const VulkanDeviceInfo*                    device_info,
                                                    const VkSwapchainCreateInfoKHR*            create_info,
                                                    const VkAllocationCallbacks*               allocator,
                                                    HandlePointerDecoder<VkSwapchainKHR>*      swapchain,
                                                    const graphics::VulkanInjectedDeviceCalls& injected_calls)
{
    VkDevice                 device          = VK_NULL_HANDLE;
    VkPhysicalDevice         physical_device = VK_NULL_HANDLE;
    VkSurfaceCapabilitiesKHR surfCapabilities{};

    if (device_info != nullptr)
    {
        device          = device_info->handle;
        physical_device = device_info->parent;
    }
    injected_calls_ = injected_calls;

    VkSwapchainCreateInfoKHR modified_create_info = *create_info;

    modified_create_info.imageUsage = modified_create_info.imageUsage | VK_IMAGE_USAGE_TRANSFER_DST_BIT;

    VkResult result = instance_table_->GetPhysicalDeviceSurfaceCapabilitiesKHR(
        physical_device, create_info->surface, &surfCapabilities);
    GFXRECON_ASSERT(result == VK_SUCCESS);

    if (modified_create_info.minImageCount < surfCapabilities.minImageCount)
    {
        modified_create_info.minImageCount = surfCapabilities.minImageCount;
    }
    if ((surfCapabilities.maxImageCount > 0) && (modified_create_info.minImageCount > surfCapabilities.maxImageCount))
    {
        modified_create_info.minImageCount = surfCapabilities.maxImageCount;
    }

    modified_create_info.preTransform = surfCapabilities.currentTransform;

    auto replay_swapchain = swapchain->GetHandlePointer();

    result = func(device, &modified_create_info, allocator, replay_swapchain);
    if (result == VK_SUCCESS && *replay_swapchain != VK_NULL_HANDLE)
    {
        if (!AddSwapchainResourceData(*replay_swapchain))
        {
            return VK_ERROR_OUT_OF_HOST_MEMORY;
        }

        swapchain_resources_[*replay_swapchain]->actual_extent    = modified_create_info.imageExtent;
        swapchain_resources_[*replay_swapchain]->forced_offscreen = false;
        swapchain_resources_[*replay_swapchain]->replay_format    = modified_create_info.imageFormat;
    }
    return result;
}

VkFormat VulkanVirtualSwapchain::SelectImageFormat(const VulkanDeviceInfo*         device_info,
                                                   VkFormat                        capture_format,
                                                   const VkSwapchainCreateInfoKHR* create_info)
{
    GFXRECON_ASSERT((device_info != nullptr) && (create_info != nullptr) && (instance_table_ != nullptr));

    const VkFormat replay_format = create_info->imageFormat;
    if (capture_format == replay_format)
    {
        return replay_format;
    }

    // A blit between sRGB and non-sRGB formats changes the encoding of the colors.
    if (vkuFormatIsSRGB(capture_format) != vkuFormatIsSRGB(replay_format))
    {
        return replay_format;
    }

    const VkImageCreateFlags image_flags = ((create_info->flags & VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR) ==
                                            VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR)
                                               ? VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT
                                               : 0;

    // Present blits to convert formats. These queries are not in the capture.
    util::MarkInjectedCommandsHelper mark_injected_commands_helper;

    // vkCmdBlitImage needs a graphics queue.
    uint32_t family_count = 0;
    instance_table_->GetPhysicalDeviceQueueFamilyProperties(device_info->parent, &family_count, nullptr);
    std::vector<VkQueueFamilyProperties> families(family_count);
    instance_table_->GetPhysicalDeviceQueueFamilyProperties(device_info->parent, &family_count, families.data());

    const auto& family_enabled = device_info->enabled_queue_family_flags.queue_family_index_enabled;
    bool        has_graphics   = false;
    for (uint32_t i = 0; (i < family_count) && (i < family_enabled.size()); ++i)
    {
        has_graphics |= family_enabled[i] && ((families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0);
    }
    if (!has_graphics)
    {
        return replay_format;
    }

    const bool virtual_image_supported = graphics::VulkanResourcesUtil::IsImageSupported(
        *instance_table_,
        device_info->parent,
        capture_format,
        VK_IMAGE_TYPE_2D,
        { create_info->imageExtent.width, create_info->imageExtent.height, 1 },
        1,
        create_info->imageArrayLayers,
        VK_SAMPLE_COUNT_1_BIT,
        VK_IMAGE_TILING_OPTIMAL,
        create_info->imageUsage | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
        VK_FORMAT_FEATURE_BLIT_SRC_BIT,
        image_flags);

    const bool blit_dst_supported = graphics::VulkanResourcesUtil::IsFormatSupported(
        *instance_table_, device_info->parent, replay_format, VK_IMAGE_TILING_OPTIMAL, VK_FORMAT_FEATURE_BLIT_DST_BIT);

    return (virtual_image_supported && blit_dst_supported) ? capture_format : replay_format;
}

void VulkanVirtualSwapchain::CleanSwapchainResourceData(const VulkanDeviceInfo*       device_info,
                                                        const VulkanSwapchainKHRInfo* swapchain_info)
{
    VkDevice       device    = VK_NULL_HANDLE;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;

    if ((device_info != nullptr) && (swapchain_info != nullptr))
    {
        device    = device_info->handle;
        swapchain = swapchain_info->handle;

        auto allocator = device_info->allocator.get();
        assert(allocator != nullptr);

        // The cleanup below makes Vulkan API calls that are not in the capture file.
        auto injected = injected_calls_->Open();

        // Delete the virtual swapchain-specific swapchain resource data
        if (swapchain_resources_.find(swapchain) != swapchain_resources_.end())
        {
            const auto& swapchain_resources = swapchain_resources_[swapchain];
            for (const auto& copy_cmd_data : swapchain_resources->copy_cmd_data)
            {
                for (const auto& fence : copy_cmd_data.second.fences)
                {
                    injected->WaitForFences(device, 1, &fence, VK_TRUE, ~0UL);
                }
            }

            for (const VirtualImage& image_info : swapchain_resources->virtual_swapchain_images)
            {
                allocator->DestroyImageDirect(image_info.image, nullptr, image_info.resource_allocator_data);
                allocator->FreeMemoryDirect(image_info.memory, nullptr, image_info.memory_allocator_data);
            }

            for (const auto& copy_cmd_data : swapchain_resources->copy_cmd_data)
            {
                if (copy_cmd_data.second.command_pool != VK_NULL_HANDLE)
                {
                    injected->FreeCommandBuffers(device,
                                                 copy_cmd_data.second.command_pool,
                                                 static_cast<uint32_t>(copy_cmd_data.second.command_buffers.size()),
                                                 copy_cmd_data.second.command_buffers.data());
                    injected->DestroyCommandPool(device, copy_cmd_data.second.command_pool, nullptr);
                }
                for (const auto& semaphore : copy_cmd_data.second.semaphores)
                {
                    injected->DestroySemaphore(device, semaphore, nullptr);
                }
                for (const auto& semaphore : copy_cmd_data.second.release_semaphores)
                {
                    injected->DestroySemaphore(device, semaphore, nullptr);
                }
                for (const auto& fence : copy_cmd_data.second.fences)
                {
                    injected->DestroyFence(device, fence, nullptr);
                }
            }

            swapchain_resources_.erase(swapchain);
        }

        for (const VulkanImageInfo& image_info : swapchain_info->image_infos)
        {
            allocator->DestroyImageDirect(image_info.handle, nullptr, image_info.allocator_data);
            allocator->FreeMemoryDirect(image_info.memory, nullptr, image_info.memory_allocator_data);
        }
    }
}

void VulkanVirtualSwapchain::DestroySwapchainKHR(PFN_vkDestroySwapchainKHR     func,
                                                 const VulkanDeviceInfo*       device_info,
                                                 const VulkanSwapchainKHRInfo* swapchain_info,
                                                 const VkAllocationCallbacks*  allocator)
{
    if ((device_info != nullptr) && (swapchain_info != nullptr))
    {
        CleanSwapchainResourceData(device_info, swapchain_info);

        VkDevice       device    = device_info->handle;
        VkSwapchainKHR swapchain = swapchain_info->handle;
        func(device, swapchain, allocator);
    }
}

// Offscreen only need virtual_swapchain_images. Skip ther other tasks for offscreen.
VkResult VulkanVirtualSwapchain::CreateSwapchainResourceData(const VulkanDeviceInfo*       device_info,
                                                             const VulkanSwapchainKHRInfo* swapchain_info,
                                                             uint32_t                      capture_image_count,
                                                             uint32_t*                     replay_image_count,
                                                             VkImage*                      images)
{
    VkDevice       device    = VK_NULL_HANDLE;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkResult       result    = VK_SUCCESS;

    if (device_info != nullptr)
    {
        device = device_info->handle;
        GFXRECON_ASSERT(device != VK_NULL_HANDLE);
    }
    if (swapchain_info != nullptr)
    {
        swapchain = swapchain_info->handle;
        GFXRECON_ASSERT(swapchain != VK_NULL_HANDLE);
    }

    // Everything below, including the queue-family queries used for copy-queue
    // selection, is synthesized by replay and not in the capture file.
    auto injected = injected_calls_->Open();

    // Determine what queue to use for the initial virtual image setup
    uint32_t                             property_count = 0;
    std::vector<VkQueueFamilyProperties> props;

    instance_table_->GetPhysicalDeviceQueueFamilyProperties(device_info->parent, &property_count, nullptr);
    props.resize(property_count);
    instance_table_->GetPhysicalDeviceQueueFamilyProperties(device_info->parent, &property_count, props.data());

    uint32_t copy_queue_family_index           = VK_QUEUE_FAMILY_IGNORED;
    bool     found_copy_queue_family_index     = false;
    bool     found_transfer_queue_family_index = false;
    uint32_t transfer_queue_family_index       = 0;

    for (uint32_t queue_family_index = 0; queue_family_index < property_count; ++queue_family_index)
    {
        // If we're past the point of enabled queues, then stop looking because we really can't enable
        // a queue that isn't flagged during device creation.
        if (queue_family_index >=
            static_cast<uint32_t>(device_info->enabled_queue_family_flags.queue_family_index_enabled.size()))
        {
            break;
        }

        if (!device_info->enabled_queue_family_flags.queue_family_index_enabled[queue_family_index])
        {
            continue;
        }

        // If we find a graphics queue, we're good, so grab it and bail
        if (props[queue_family_index].queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            copy_queue_family_index       = queue_family_index;
            found_copy_queue_family_index = true;
            break;
        }

        // Find a transfer queue as an alternative, just in case
        if (!found_transfer_queue_family_index && props[queue_family_index].queueFlags & VK_QUEUE_TRANSFER_BIT)
        {
            transfer_queue_family_index       = queue_family_index;
            found_transfer_queue_family_index = true;
        }
    }

    if (!found_copy_queue_family_index)
    {
        if (!found_transfer_queue_family_index)
        {
            GFXRECON_LOG_ERROR("Virtual swapchain failed finding a queue to create initial virtual swapchain "
                               "images for swapchain (ID = %" PRIu64 ")",
                               swapchain_info->capture_id);
            return VK_ERROR_OUT_OF_HOST_MEMORY;
        }
        copy_queue_family_index = transfer_queue_family_index;
        GFXRECON_LOG_INFO("Virtual swapchain using transfer queue %d to create initial virtual swapchain "
                          "images for swapchain (ID = %" PRIu64 ")",
                          transfer_queue_family_index,
                          swapchain_info->capture_id);
    }
    copy_queue_family_index_[device] = copy_queue_family_index;

    VkQueue initial_copy_queue = GetDeviceQueue(injected.GetTable(), device_info, copy_queue_family_index, 0);
    if (initial_copy_queue == VK_NULL_HANDLE)
    {
        GFXRECON_LOG_ERROR("Virtual swapchain failed getting device queue %d to create initial virtual swapchain "
                           "images for swapchain (ID = %" PRIu64 ")",
                           copy_queue_family_index,
                           swapchain_info->capture_id);
        return VK_ERROR_INITIALIZATION_FAILED;
    }
    initial_copy_queue_[device] = initial_copy_queue;

    auto& swapchain_resources = swapchain_resources_[swapchain];
    if (!swapchain_resources->forced_offscreen)
    {
        for (uint32_t queue_family_index = 0; queue_family_index < property_count; ++queue_family_index)
        {
            if (swapchain_resources->copy_cmd_data.find(queue_family_index) == swapchain_resources->copy_cmd_data.end())
            {
                // We only want to look at a given queue if it was enabled during device creation time
                // and if it supports present.  Otherwise, we don't need to create a command pool,
                // command buffers, and semaphores for performing the swapchain copy.
                if (device_info->enabled_queue_family_flags.queue_family_index_enabled.size() <= queue_family_index ||
                    !device_info->enabled_queue_family_flags.queue_family_index_enabled[queue_family_index])
                {
                    GFXRECON_LOG_DEBUG("Virtual swapchain skipping creating blit info for queue family %d because it "
                                       "was not enabled by the device",
                                       queue_family_index);
                    continue;
                }

                VkBool32 supported = VK_FALSE;
                result             = instance_table_->GetPhysicalDeviceSurfaceSupportKHR(
                    device_info->parent, queue_family_index, swapchain_info->surface, &supported);
                if (result != VK_SUCCESS || supported == VK_FALSE)
                {
                    GFXRECON_LOG_DEBUG(
                        "Virtual swapchain skipping queue family %d since present support is not present "
                        "for swapchain (ID = %" PRIu64 ")",
                        queue_family_index,
                        swapchain_info->capture_id);
                    continue;
                }

                // Create one command pool per queue.
                VkCommandPoolCreateInfo command_pool_create_info = {
                    VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,                                             // sType
                    nullptr,                                                                                // pNext
                    VK_COMMAND_POOL_CREATE_TRANSIENT_BIT | VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, // flags
                    static_cast<uint32_t>(queue_family_index) // queueFamilyIndex
                };

                CopyCmdData copy_cmd_data = {};
                copy_cmd_data.queue_flags = props[queue_family_index].queueFlags;
                result                    = injected->CreateCommandPool(
                    device, &command_pool_create_info, nullptr, &copy_cmd_data.command_pool);
                if (result != VK_SUCCESS)
                {
                    GFXRECON_LOG_ERROR("Virtual swapchain failed creating command pool %d for swapchain (ID = %" PRIu64
                                       ")",
                                       queue_family_index,
                                       swapchain_info->capture_id);
                    return result;
                }
                swapchain_resources->copy_cmd_data.emplace(queue_family_index, std::move(copy_cmd_data));
            }

            auto& copy_cmd_data = swapchain_resources->copy_cmd_data[queue_family_index];

            // Make sure we have enough storage for each of our tracked components (Command pools,
            // Command Buffers, Semaphores, etc) as many queue families that are available.
            // This is because at any point, the application may get a Device queue from that family and
            // use it during the present.
            // Create one command buffer per queue per swapchain image so that we don't reset a command buffer that
            // may be in active use.
            uint32_t command_buffer_count = static_cast<uint32_t>(copy_cmd_data.command_buffers.size());
            if (command_buffer_count < *replay_image_count)
            {
                copy_cmd_data.command_buffers.resize(*replay_image_count);

                uint32_t                    new_count     = *replay_image_count - command_buffer_count;
                VkCommandBufferAllocateInfo allocate_info = {
                    VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, // sType
                    nullptr,                                        // pNext
                    copy_cmd_data.command_pool,                     // commandPool
                    VK_COMMAND_BUFFER_LEVEL_PRIMARY,                // level
                    new_count                                       // commandBufferCount
                };

                result = injected->AllocateCommandBuffers(
                    device, &allocate_info, &copy_cmd_data.command_buffers[command_buffer_count]);
                if (result != VK_SUCCESS)
                {
                    GFXRECON_LOG_ERROR("Virtual swapchain failed allocating internal command buffer %d for "
                                       "swapchain (ID = %" PRIu64 ")",
                                       queue_family_index,
                                       swapchain_info->capture_id);
                    return result;
                }
            }
            uint32_t semaphore_count = static_cast<uint32_t>(copy_cmd_data.semaphores.size());
            // Semaphores for signaling to present that copy is finished. Since our presentation of real hardware images
            // waits on these, they should be coordinated with the replay (real) images.
            if (semaphore_count < *replay_image_count)
            {
                copy_cmd_data.semaphores.resize(*replay_image_count);

                for (uint32_t ii = semaphore_count; ii < *replay_image_count; ++ii)
                {
                    VkSemaphoreCreateInfo semaphore_create_info = {
                        VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, // sType
                        nullptr,                                 // pNext
                        0                                        // flags
                    };

                    VkSemaphore semaphore = 0;
                    result = injected->CreateSemaphore(device, &semaphore_create_info, nullptr, &semaphore);
                    if (result != VK_SUCCESS)
                    {
                        GFXRECON_LOG_ERROR("Virtual swapchain failed creating internal copy semaphore for "
                                           "swapchain (ID = %" PRIu64 ")",
                                           swapchain_info->capture_id);
                        return result;
                    }
                    copy_cmd_data.semaphores[ii] = semaphore;
                }
            }

            // Present on this family converts the format on a graphics queue, see QueuePresentKHR.
            const uint32_t release_count = static_cast<uint32_t>(copy_cmd_data.release_semaphores.size());
            if ((swapchain_info->format != swapchain_resources->replay_format) &&
                ((copy_cmd_data.queue_flags & VK_QUEUE_GRAPHICS_BIT) == 0) && (release_count < *replay_image_count))
            {
                copy_cmd_data.release_command_buffers.resize(*replay_image_count);
                copy_cmd_data.release_semaphores.resize(*replay_image_count, VK_NULL_HANDLE);

                VkCommandBufferAllocateInfo allocate_info = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
                allocate_info.commandPool                 = copy_cmd_data.command_pool;
                allocate_info.level                       = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
                allocate_info.commandBufferCount          = *replay_image_count - release_count;

                result = injected->AllocateCommandBuffers(
                    device, &allocate_info, &copy_cmd_data.release_command_buffers[release_count]);

                const VkSemaphoreCreateInfo semaphore_create_info = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
                for (uint32_t ii = release_count; (result == VK_SUCCESS) && (ii < *replay_image_count); ++ii)
                {
                    result = injected->CreateSemaphore(
                        device, &semaphore_create_info, nullptr, &copy_cmd_data.release_semaphores[ii]);
                }

                if (result != VK_SUCCESS)
                {
                    GFXRECON_LOG_ERROR("Virtual swapchain failed creating format conversion resources for "
                                       "swapchain (ID = %" PRIu64 ")",
                                       swapchain_info->capture_id);
                    return result;
                }
            }

            uint32_t fence_count = static_cast<uint32_t>(copy_cmd_data.fences.size());
            if (fence_count < *replay_image_count)
            {
                copy_cmd_data.fences.resize(*replay_image_count);

                for (uint32_t ii = fence_count; ii < *replay_image_count; ++ii)
                {
                    VkFenceCreateInfo fence_create_info = {
                        VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, // sType
                        nullptr,                             // pNext
                        VK_FENCE_CREATE_SIGNALED_BIT         // flags
                    };

                    VkFence fence = VK_NULL_HANDLE;
                    result        = injected->CreateFence(device, &fence_create_info, nullptr, &fence);
                    if (result != VK_SUCCESS)
                    {
                        GFXRECON_LOG_ERROR("Virtual swapchain failed creating internal copy fence for "
                                           "swapchain (ID = %" PRIu64 ")",
                                           swapchain_info->capture_id);
                        return result;
                    }
                    copy_cmd_data.fences[ii] = fence;
                }
            }
        }
    }

    uint32_t virtual_swapchain_count = static_cast<uint32_t>(swapchain_resources->virtual_swapchain_images.size());

    // If the call was made more than once because the first call returned VK_INCOMPLETE, only the new images
    // returned by the second call will have virtual images created and appended to the end of the virtual image
    // array.
    if (virtual_swapchain_count < capture_image_count)
    {
        // TODO: This is the same code used in VulkanReplayConsumerBase::OverrideGetSwapchainImagesKHR, which
        // should be moved to a shared graphics utility function.

        //  Create an image for the virtual swapchain.  Based on vkspec.html#swapchain-wsi-image-create-info.
        VkImageCreateInfo image_create_info = {
            VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,                                // sType,
            nullptr,                                                            // pNext
            0,                                                                  // flags
            VK_IMAGE_TYPE_2D,                                                   // imageType
            swapchain_info->format,                                             // format
            VkExtent3D{ swapchain_info->width, swapchain_info->height, 1 },     // extent
            1,                                                                  // mipLevels
            swapchain_info->image_array_layers,                                 // arrayLayers
            VK_SAMPLE_COUNT_1_BIT,                                              // samples
            VK_IMAGE_TILING_OPTIMAL,                                            // tiling
            swapchain_info->image_usage | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,      // usage
            swapchain_info->image_sharing_mode,                                 // sharingMode
            static_cast<uint32_t>(swapchain_info->queue_family_indices.size()), // queueFamilyIndexCount
            swapchain_info->queue_family_indices.data(),                        // pQueueFamilyIndices
            VK_IMAGE_LAYOUT_UNDEFINED                                           // initialLayout
        };

        // If compression control structure was present, pass it along to the image
        // create info.
        if (swapchain_info->compression_control)
        {
            image_create_info.pNext = swapchain_info->compression_control.get();
        }

        if ((swapchain_info->image_flags & VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR) ==
            VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR)
        {
            image_create_info.flags |= VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT;
        }

        for (uint32_t i = virtual_swapchain_count; i < capture_image_count; ++i)
        {
            VirtualImage image;

            result = CreateVirtualSwapchainImage(device_info, image_create_info, image);
            if (result != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("Failed to create virtual swapchain image for swapchain (ID = %" PRIu64 ")",
                                   swapchain_info->capture_id);
                break;
            }
            swapchain_resources->virtual_swapchain_images.emplace_back(std::move(image));
        }
    }

    for (uint32_t i = 0; i < capture_image_count; ++i)
    {
        images[i] = swapchain_resources->virtual_swapchain_images[i].image;
    }
    return result;
}

VkResult VulkanVirtualSwapchain::TransitionSwapchainImage(VkDevice                                device,
                                                          const VulkanSwapchainKHRInfo*           swapchain_info,
                                                          std::unique_ptr<SwapchainResourceData>& swapchain_resources,
                                                          uint32_t                                image_index,
                                                          uint32_t                                image_count,
                                                          VkSemaphore                             acquire_semaphore,
                                                          VkFence                                 acquire_fence)
{
    VkResult result = VK_SUCCESS;

    GFXRECON_ASSERT(swapchain_info != nullptr);
    VkSwapchainKHR swapchain = swapchain_info->handle;

    // The image transition below makes Vulkan API calls that are not in the capture file.
    auto injected = injected_calls_->Open();

    VkCommandBufferBeginInfo begin_info = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
    begin_info.pNext                    = nullptr;
    begin_info.flags                    = 0;
    begin_info.pInheritanceInfo         = nullptr;

    auto& copy_cmd_data  = swapchain_resources->copy_cmd_data[copy_queue_family_index_[device]];
    auto  command_buffer = copy_cmd_data.command_buffers[image_index];
    auto  copy_fence     = copy_cmd_data.fences[image_index];

    result = injected->WaitForFences(device, 1, &copy_fence, VK_TRUE, ~0UL);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    result = injected->ResetFences(device, 1, &copy_fence);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    result = injected->ResetCommandBuffer(command_buffer, 0);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("TransitionSwapchainImage: Virtual swapchain failed resetting internal command buffer %d "
                           "for swapchain (ID = %" PRIu64 ")",
                           copy_queue_family_index_[device],
                           swapchain_info->capture_id);
        return result;
    }

    result = injected.BeginCommandBuffer(command_buffer, &begin_info, __func__);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("TransitionSwapchainImage: Virtual swapchain failed starting internal command buffer %d for "
                           "swapchain (ID = %" PRIu64 ")",
                           copy_queue_family_index_[device],
                           swapchain_info->capture_id);
        return result;
    }

    VkImageMemoryBarrier barrier = {
        VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER, // sType
        nullptr,                                // pNext
        VK_ACCESS_NONE,                         // srcAccessMask
        VK_ACCESS_NONE,                         // dstAccessMask
        VK_IMAGE_LAYOUT_UNDEFINED,              // oldLayout
        VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,        // newLayout
        VK_QUEUE_FAMILY_IGNORED,                // srcQueueFamilyIndex
        VK_QUEUE_FAMILY_IGNORED,                // dstQueueFamilyIndex
        VK_NULL_HANDLE,                         // image
        VkImageSubresourceRange{
            graphics::GetFormatAspects(swapchain_info->format),
            0,
            1,
            0,
            swapchain_info->image_array_layers,
        }, // subResourceRange
    };

    for (uint32_t i = image_index; i < image_count + image_index; ++i)
    {
        barrier.image = swapchain_resources->replay_swapchain_images[i];
        injected->CmdPipelineBarrier(command_buffer,
                                     VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                     VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                     0,
                                     0,
                                     nullptr,
                                     0,
                                     nullptr,
                                     1,
                                     &barrier);
    }

    result = injected->EndCommandBuffer(command_buffer);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("TransitionSwapchainImage: Virtual swapchain failed ending internal command buffer %d for "
                           "swapchain (ID = %" PRIu64 ")",
                           copy_queue_family_index_[device],
                           swapchain_info->capture_id);
        return result;
    }

    VkSubmitInfo submit_info       = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers    = &command_buffer;

    // synchronize with the acquire-operation, then re-signal its semaphore for the application's own submission
    VkPipelineStageFlags wait_stage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
    if (acquire_semaphore != VK_NULL_HANDLE)
    {
        submit_info.waitSemaphoreCount   = 1;
        submit_info.pWaitSemaphores      = &acquire_semaphore;
        submit_info.pWaitDstStageMask    = &wait_stage;
        submit_info.signalSemaphoreCount = 1;
        submit_info.pSignalSemaphores    = &acquire_semaphore;
    }
    else if (acquire_fence != VK_NULL_HANDLE)
    {
        // wait, but do not reset: the application still owns and waits this fence
        result = injected->WaitForFences(device, 1, &acquire_fence, VK_TRUE, ~0UL);
        if (result != VK_SUCCESS)
        {
            return result;
        }
    }

    result = injected->QueueSubmit(initial_copy_queue_[device], 1, &submit_info, copy_fence);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("TransitionSwapchainImage: Virtual swapchain failed submitting internal command buffer %d "
                           "for swapchain (ID = %" PRIu64 ")",
                           copy_queue_family_index_[device],
                           swapchain_info->capture_id);
        return result;
    }

    result = injected->WaitForFences(device, 1, &copy_fence, VK_TRUE, UINT64_MAX);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("TransitionSwapchainImage: Virtual swapchain failed waiting for internal command buffer %d "
                           "for swapchain (ID = %" PRIu64 ")",
                           copy_queue_family_index_[device],
                           swapchain_info->capture_id);
        return result;
    }

    // Save the list of transitioned images
    if (swapchain_resources->image_index_transitioned.size() < (image_count + image_index))
    {
        size_t old_size = swapchain_resources->image_index_transitioned.size();
        size_t new_size = image_count + image_index;
        swapchain_resources->image_index_transitioned.resize(image_count + image_index);

        // Any images from the old end to the new start should be labeled as not having been transitioned
        for (uint32_t i = old_size; i < image_index; ++i)
        {
            swapchain_resources->image_index_transitioned[i] = false;
        }
    }
    for (uint32_t i = image_index; i < image_count + image_index; ++i)
    {
        swapchain_resources->image_index_transitioned[i] = true;
    }
    return result;
}

VkResult VulkanVirtualSwapchain::GetSwapchainImagesKHR(VkResult                    original_result,
                                                       PFN_vkGetSwapchainImagesKHR func,
                                                       const VulkanDeviceInfo*     device_info,
                                                       VulkanSwapchainKHRInfo*     swapchain_info,
                                                       uint32_t                    capture_image_count,
                                                       uint32_t*                   image_count,
                                                       VkImage*                    images)
{
    VkDevice       device             = VK_NULL_HANDLE;
    VkSwapchainKHR swapchain          = VK_NULL_HANDLE;
    uint32_t*      replay_image_count = nullptr;
    VkResult       result;
    VkImage*       replay_images = images;

    if (device_info != nullptr)
    {
        device = device_info->handle;
    }

    if (swapchain_info != nullptr)
    {
        swapchain          = swapchain_info->handle;
        replay_image_count = &swapchain_info->replay_image_count;
    }

    // Get the swapchain resource data so we have access to the virtual swapchain-specific information.
    if (swapchain == VK_NULL_HANDLE || swapchain_resources_.find(swapchain) == swapchain_resources_.end())
    {
        GFXRECON_LOG_ERROR(
            "Virtual swapchain vkGetSwapchainImagesKHR missing swapchain resource data for swapchain (ID = %" PRIu64
            ")",
            swapchain_info->capture_id);
    }
    else if (images != nullptr)
    {
        auto& swapchain_resources = swapchain_resources_[swapchain];
        swapchain_resources->replay_swapchain_images.resize(*replay_image_count);

        // Use the resized replay images vector to contain the replay device swapchain images.
        replay_images = swapchain_resources->replay_swapchain_images.data();
    }

    result = func(device, swapchain, replay_image_count, replay_images);

    if ((result == VK_SUCCESS) && (image_count != nullptr))
    {
        // Return the capture count.  The virtual swapchain will create a number of virtual images equal to the capture
        // count.  The virtual images will be returned to the caller in place of the real swapchain images.
        (*image_count) = capture_image_count;

        if (images == nullptr || device_info == nullptr || swapchain_info == nullptr)
        {
            return result;
        }

        result =
            CreateSwapchainResourceData(device_info, swapchain_info, capture_image_count, replay_image_count, images);
    }

    return result;
}

VkResult VulkanVirtualSwapchain::AcquireNextImageKHR(VkResult                  original_result,
                                                     PFN_vkAcquireNextImageKHR func,
                                                     const VulkanDeviceInfo*   device_info,
                                                     VulkanSwapchainKHRInfo*   swapchain_info,
                                                     uint64_t                  timeout,
                                                     VkSemaphore               semaphore,
                                                     VkFence                   fence,
                                                     uint32_t                  capture_image_index,
                                                     uint32_t*                 image_index)
{
    VkDevice       device    = VK_NULL_HANDLE;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkResult       result    = VK_NOT_READY;

    if (device_info != nullptr)
    {
        device = device_info->handle;
    }

    if (swapchain_info != nullptr)
    {
        swapchain = swapchain_info->handle;
    }

    result = func(device, swapchain, timeout, semaphore, fence, image_index);
    if ((result != VK_SUCCESS) && (result != VK_SUBOPTIMAL_KHR))
    {
        // TODO: Add some handling of optimization with VK_SUBOPTIMAL_KHR.
        GFXRECON_LOG_ERROR("Virtual swapchain failed AcquireNextImageKHR 0x%08x for swapchain (ID = %" PRIu64 ")",
                           result,
                           swapchain_info->capture_id);
    }

    if ((result == VK_SUCCESS || result == VK_SUBOPTIMAL_KHR) &&
        (swapchain_resources_[swapchain]->image_index_transitioned.size() <= *image_index ||
         !swapchain_resources_[swapchain]->image_index_transitioned[*image_index]))
    {
        GFXRECON_LOG_DEBUG("Virtual swapchain transitioning image index %u on first acquire during AcquireNextImageKHR",
                           *image_index);

        VkResult transition_result = TransitionSwapchainImage(
            device, swapchain_info, swapchain_resources_[swapchain], *image_index, 1, semaphore, fence);

        if (transition_result != VK_SUCCESS)
        {
            result = transition_result;
        }
    }

    return result;
}

VkResult VulkanVirtualSwapchain::AcquireNextImage2KHR(VkResult                         original_result,
                                                      PFN_vkAcquireNextImage2KHR       func,
                                                      const VulkanDeviceInfo*          device_info,
                                                      VulkanSwapchainKHRInfo*          swapchain_info,
                                                      const VkAcquireNextImageInfoKHR* acquire_info,
                                                      uint32_t                         capture_image_index,
                                                      uint32_t*                        image_index)
{
    VkDevice       device    = VK_NULL_HANDLE;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;

    if (device_info != nullptr)
    {
        device = device_info->handle;
    }

    if (swapchain_info != nullptr)
    {
        swapchain = swapchain_info->handle;
    }

    VkResult result = func(device, acquire_info, image_index);
    if ((result != VK_SUCCESS) && (result != VK_SUBOPTIMAL_KHR))
    {
        // TODO: Add some handling of optimization with VK_SUBOPTIMAL_KHR.
        GFXRECON_LOG_ERROR("Virtual swapchain failed AcquireNextImage2KHR 0x%08x for swapchain (ID = %" PRIu64 ")",
                           result,
                           swapchain_info->capture_id);
    }

    if ((result == VK_SUCCESS || result == VK_SUBOPTIMAL_KHR) &&
        (swapchain_resources_[swapchain]->image_index_transitioned.size() <= *image_index ||
         !swapchain_resources_[swapchain]->image_index_transitioned[*image_index]))
    {
        GFXRECON_LOG_DEBUG(
            "Virtual swapchain transitioning image index %u on first acquire during AcquireNextImage2KHR",
            *image_index);

        VkResult transition_result = TransitionSwapchainImage(device,
                                                              swapchain_info,
                                                              swapchain_resources_[swapchain],
                                                              *image_index,
                                                              1,
                                                              acquire_info->semaphore,
                                                              acquire_info->fence);

        if (transition_result != VK_SUCCESS)
        {
            result = transition_result;
        }
    }

    return result;
}

VkResult VulkanVirtualSwapchain::SubmitImageBarriers(const graphics::VulkanInjectedDeviceCalls::Scope& injected,
                                                     VkQueue                                           queue,
                                                     VkCommandBuffer                                   command_buffer,
                                                     const std::vector<VkImageMemoryBarrier>&          barriers,
                                                     const std::vector<VkSemaphore>&                   wait_semaphores,
                                                     const std::vector<VkSemaphore>& signal_semaphores,
                                                     VkFence                         fence)
{
    const VkCommandBufferBeginInfo begin_info = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };

    VkResult result = injected->ResetCommandBuffer(command_buffer, 0);
    if (result == VK_SUCCESS)
    {
        result = injected.BeginCommandBuffer(command_buffer, &begin_info, __func__);
    }
    if (result != VK_SUCCESS)
    {
        return result;
    }

    if (!barriers.empty())
    {
        injected->CmdPipelineBarrier(command_buffer,
                                     VK_PIPELINE_STAGE_TRANSFER_BIT,
                                     VK_PIPELINE_STAGE_TRANSFER_BIT,
                                     0,
                                     0,
                                     nullptr,
                                     0,
                                     nullptr,
                                     static_cast<uint32_t>(barriers.size()),
                                     barriers.data());
    }

    result = injected->EndCommandBuffer(command_buffer);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    const std::vector<VkPipelineStageFlags> wait_stages(wait_semaphores.size(), VK_PIPELINE_STAGE_TRANSFER_BIT);

    VkSubmitInfo submit_info         = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    submit_info.waitSemaphoreCount   = static_cast<uint32_t>(wait_semaphores.size());
    submit_info.pWaitSemaphores      = wait_semaphores.data();
    submit_info.pWaitDstStageMask    = wait_stages.data();
    submit_info.commandBufferCount   = 1;
    submit_info.pCommandBuffers      = &command_buffer;
    submit_info.signalSemaphoreCount = static_cast<uint32_t>(signal_semaphores.size());
    submit_info.pSignalSemaphores    = signal_semaphores.data();

    return injected->QueueSubmit(queue, 1, &submit_info, fence);
}

VkResult VulkanVirtualSwapchain::QueuePresentKHR(VkResult                                    original_result,
                                                 PFN_vkQueuePresentKHR                       func,
                                                 const std::vector<uint32_t>&                capture_image_indices,
                                                 const std::vector<VulkanSwapchainKHRInfo*>& swapchain_infos,
                                                 const VulkanQueueInfo*                      queue_info,
                                                 const VkPresentInfoKHR*                     present_info)
{
    VkResult result = VK_ERROR_UNKNOWN;
    if (queue_info == nullptr)
    {
        return VK_ERROR_FEATURE_NOT_PRESENT;
    }
    else if (swapchain_options_.virtual_swapchain_skip_blit)
    {
        // If we're to skip the BLT, just go ahead and perform the present even thought it won't
        // produce the valid image to the screen.  The intent for this path is mostly for performance
        // evaluation.
        return func(queue_info->handle, present_info);
    }

    VkDevice device             = queue_info->parent;
    VkQueue  queue              = queue_info->handle;
    uint32_t queue_family_index = queue_info->family_index;

    // TODO: Note that this copy could also be used to scale the image, which would allow replay to support an option
    // for changing the window/swapchain size when the virtual swapchain mode is active.  The virtual image would
    // continue to use the captured swapchain image size, and be scaled to the replay swapchain image size with
    // vkCmdBlitImage.

    VkCommandBufferBeginInfo begin_info = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, nullptr, 0, nullptr };

    VkImageMemoryBarrier initial_barrier_virtual_image;
    VkImageMemoryBarrier initial_barrier_swapchain_image;
    VkImageMemoryBarrier final_barrier_virtual_image;
    VkImageMemoryBarrier final_barrier_swapchain_image;

    initial_barrier_virtual_image = {
        VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
        nullptr,
        VK_ACCESS_NONE,
        VK_ACCESS_TRANSFER_READ_BIT,
        VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
        VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        VK_QUEUE_FAMILY_IGNORED,
        VK_QUEUE_FAMILY_IGNORED,
        VK_NULL_HANDLE,
        VkImageSubresourceRange{
            VK_IMAGE_ASPECT_COLOR_BIT,
            0,
            1,
            0,
            0,
        },
    };

    final_barrier_virtual_image               = initial_barrier_virtual_image;
    final_barrier_virtual_image.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    final_barrier_virtual_image.dstAccessMask = VK_ACCESS_NONE;
    final_barrier_virtual_image.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    final_barrier_virtual_image.newLayout     = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    initial_barrier_swapchain_image               = initial_barrier_virtual_image;
    initial_barrier_swapchain_image.srcAccessMask = VK_ACCESS_NONE;
    initial_barrier_swapchain_image.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    initial_barrier_swapchain_image.oldLayout     = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
    initial_barrier_swapchain_image.newLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;

    final_barrier_swapchain_image               = initial_barrier_virtual_image;
    final_barrier_swapchain_image.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    final_barrier_swapchain_image.dstAccessMask = VK_ACCESS_NONE;
    final_barrier_swapchain_image.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    final_barrier_swapchain_image.newLayout     = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkImageSubresourceLayers subresource    = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 0 };
    VkOffset3D               offset         = { 0, 0, 0 };
    auto                     swapchainCount = present_info->swapchainCount;
    std::vector<VkSemaphore> present_wait_semaphores;

    {
        // The blit work below is made by replay and is not in the capture file. The scope closes
        // before the call to the replayed vkQueuePresentKHR so that the present is not reported
        // as injected.
        auto injected = injected_calls_->Open();

        // TODO: There is a potential issue here where a vkQueuePresent comes in on a queue (let's call
        // it QueueX) which does not support vkCmdCopyImage (i.e. a video-only queue).  In that case,
        // we would need to insert an emtpy command buffer into the command stream of QueueX which
        // triggers a semaphore (let's say SemA), then we would need to submit the vkCmdCopyImage in a
        // command buffer on a queue that supports it (let's say QueueY) which will wait on SemA to
        // start and signaling another semaphore (SemB) when it is done.  Then, we need to add the
        // QueuePresent to QueueX, but waiting on SemB before it executes.  And that is assuming that
        // the buffer image is even accessible on both Queues!

        for (uint32_t i = 0; i < swapchainCount; ++i)
        {
            const auto* swapchain_info      = swapchain_infos[i];
            uint32_t    capture_image_index = capture_image_indices[i];
            uint32_t    replay_image_index  = present_info->pImageIndices[i];

            auto aspect_mask       = graphics::GetFormatAspects(swapchain_info->format);
            subresource.aspectMask = aspect_mask;
            initial_barrier_virtual_image.subresourceRange.aspectMask   = aspect_mask;
            final_barrier_virtual_image.subresourceRange.aspectMask     = aspect_mask;
            initial_barrier_swapchain_image.subresourceRange.aspectMask = aspect_mask;
            final_barrier_swapchain_image.subresourceRange.aspectMask   = aspect_mask;

            // Get the per swapchain resource data so we have access to the virtual swapchain-specific information.
            if (swapchain_resources_.find(swapchain_info->handle) == swapchain_resources_.end())
            {
                GFXRECON_LOG_ERROR(
                    "Virtual swapchain vkQueuePresentKHR missing swapchain resource data for swapchain (ID = %" PRIu64
                    ")",
                    swapchain_info->capture_id);
                continue;
            }

            auto& swapchain_resources = swapchain_resources_[swapchain_info->handle];
            assert(swapchain_resources != nullptr);

            // Find the appropriate CommandCopyData struct for this queue family
            if (swapchain_resources->copy_cmd_data.find(queue_family_index) == swapchain_resources->copy_cmd_data.end())
            {
                GFXRECON_LOG_ERROR(
                    "Virtual swapchain vkQueuePresentKHR missing swapchain resource copy command data for "
                    "queue (Handle %" PRIu64 ") in swapchain (ID = %" PRIu64 ")",
                    queue,
                    swapchain_info->capture_id);
                continue;
            }

            const auto& virtual_image = swapchain_resources->virtual_swapchain_images[capture_image_index];
            const auto& replay_image  = swapchain_resources->replay_swapchain_images[replay_image_index];

            const VkFormat virtual_format = swapchain_info->format;
            const VkFormat replay_format  = swapchain_resources->replay_format;
            const bool     convert_format = (virtual_format != replay_format);

            // vkCmdBlitImage needs a graphics queue. If the present queue is not one, the blit runs on another queue:
            // release on the present queue -> blit on the graphics queue -> acquire on the present queue.
            auto&      present_cmd_data = swapchain_resources->copy_cmd_data[queue_family_index];
            const bool use_blit_queue = convert_format && ((present_cmd_data.queue_flags & VK_QUEUE_GRAPHICS_BIT) == 0);
            const uint32_t copy_family = use_blit_queue ? copy_queue_family_index_[device] : queue_family_index;
            const VkQueue  copy_queue  = use_blit_queue ? initial_copy_queue_[device] : queue;

            // Images with concurrent sharing need no ownership transfer.
            const bool transfer_ownership =
                use_blit_queue && (swapchain_info->image_sharing_mode == VK_SHARING_MODE_EXCLUSIVE);
            const uint32_t present_owner = transfer_ownership ? queue_family_index : VK_QUEUE_FAMILY_IGNORED;
            const uint32_t copy_owner    = transfer_ownership ? copy_family : VK_QUEUE_FAMILY_IGNORED;

            // Use copy resources from the same queue index
            auto& copy_cmd_data = swapchain_resources->copy_cmd_data[copy_family];
            // Copy resources should be associated to the frames in flight, which is our real images
            auto command_buffer = copy_cmd_data.command_buffers[replay_image_index];
            auto copy_semaphore = copy_cmd_data.semaphores[replay_image_index];
            auto copy_fence     = copy_cmd_data.fences[replay_image_index];

            std::vector<VkSemaphore> wait_semaphores;
            std::vector<VkSemaphore> signal_semaphores;

            // Only wait for the present semaphore dependencies on the first copy command buffer.
            // The others will automatically inherit that dependency because of their order in the
            // command buffer.
            if (i == 0 && present_info->waitSemaphoreCount > 0)
            {
                wait_semaphores.assign(present_info->pWaitSemaphores,
                                       present_info->pWaitSemaphores + present_info->waitSemaphoreCount);
            }

            // Only trigger a semaphore on the last copy
            if (i == swapchainCount - 1)
            {
                const VkSemaphore present_semaphore = present_cmd_data.semaphores[replay_image_index];
                signal_semaphores.push_back(present_semaphore);
                present_wait_semaphores.emplace_back(present_semaphore);
            }

            result = injected->WaitForFences(device, 1, &copy_fence, VK_TRUE, ~0UL);
            if (result != VK_SUCCESS)
            {
                return result;
            }
            result = injected->ResetFences(device, 1, &copy_fence);
            if (result != VK_SUCCESS)
            {
                return result;
            }
            result = injected->ResetCommandBuffer(command_buffer, 0);
            if (result != VK_SUCCESS)
            {
                return result;
            }

            initial_barrier_virtual_image.srcQueueFamilyIndex = present_owner;
            initial_barrier_virtual_image.dstQueueFamilyIndex = copy_owner;
            final_barrier_virtual_image.srcQueueFamilyIndex   = copy_owner;
            final_barrier_virtual_image.dstQueueFamilyIndex   = present_owner;
            final_barrier_swapchain_image.srcQueueFamilyIndex = copy_owner;
            final_barrier_swapchain_image.dstQueueFamilyIndex = present_owner;

            // The copy overwrites the swapchain image, so its old content needs no ownership transfer.
            initial_barrier_swapchain_image.oldLayout =
                transfer_ownership ? VK_IMAGE_LAYOUT_UNDEFINED : VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

            // The blit waits for the release on the present queue in the transfer stage.
            const VkPipelineStageFlags initial_stage =
                use_blit_queue ? VK_PIPELINE_STAGE_TRANSFER_BIT : VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;

            std::vector<VkSemaphore> acquire_signal_semaphores;
            if (use_blit_queue)
            {
                const VkFence present_fence = present_cmd_data.fences[replay_image_index];
                result                      = injected->WaitForFences(device, 1, &present_fence, VK_TRUE, ~0UL);
                if (result != VK_SUCCESS)
                {
                    return result;
                }
                result = injected->ResetFences(device, 1, &present_fence);
                if (result != VK_SUCCESS)
                {
                    return result;
                }

                std::vector<VkImageMemoryBarrier> release_barriers;
                if (transfer_ownership)
                {
                    release_barriers                                = { initial_barrier_virtual_image };
                    release_barriers[0].image                       = virtual_image.image;
                    release_barriers[0].subresourceRange.layerCount = swapchain_info->image_array_layers;
                    release_barriers[0].dstAccessMask               = VK_ACCESS_NONE;
                }

                const VkSemaphore release_semaphore = present_cmd_data.release_semaphores[replay_image_index];
                result                              = SubmitImageBarriers(injected,
                                             queue,
                                             present_cmd_data.release_command_buffers[replay_image_index],
                                             release_barriers,
                                             wait_semaphores,
                                             { release_semaphore },
                                             VK_NULL_HANDLE);
                if (result != VK_SUCCESS)
                {
                    return result;
                }

                // The acquire on the present queue signals the semaphore for present.
                acquire_signal_semaphores = std::move(signal_semaphores);
                wait_semaphores           = { release_semaphore };
                signal_semaphores         = { copy_semaphore };
            }

            result = injected.BeginCommandBuffer(command_buffer, &begin_info, __func__);
            if (result != VK_SUCCESS)
            {
                return result;
            }

            {
                auto blit_region =
                    injected_calls_->Label(injected, command_buffer, "Blit virtual image into swapchain image");

                initial_barrier_virtual_image.image                         = virtual_image.image;
                initial_barrier_virtual_image.subresourceRange.layerCount   = swapchain_info->image_array_layers;
                initial_barrier_swapchain_image.image                       = replay_image;
                initial_barrier_swapchain_image.subresourceRange.layerCount = swapchain_info->image_array_layers;

                injected->CmdPipelineBarrier(command_buffer,
                                             initial_stage,
                                             VK_PIPELINE_STAGE_TRANSFER_BIT,
                                             0,
                                             0,
                                             nullptr,
                                             0,
                                             nullptr,
                                             1,
                                             &initial_barrier_virtual_image);

                injected->CmdPipelineBarrier(command_buffer,
                                             initial_stage,
                                             VK_PIPELINE_STAGE_TRANSFER_BIT,
                                             0,
                                             0,
                                             nullptr,
                                             0,
                                             nullptr,
                                             1,
                                             &initial_barrier_swapchain_image);

                subresource.layerCount   = swapchain_info->image_array_layers;
                VkExtent3D  image_extent = { std::min(swapchain_resources->actual_extent.width, swapchain_info->width),
                                             std::min(swapchain_resources->actual_extent.height, swapchain_info->height),
                                             1 };

                if (convert_format)
                {
                    // Blit converts the captured format to the replay format.
                    const VkOffset3D blit_end = { static_cast<int32_t>(image_extent.width),
                                                  static_cast<int32_t>(image_extent.height),
                                                  1 };

                    VkImageBlit image_blit    = {};
                    image_blit.srcSubresource = subresource;
                    image_blit.srcOffsets[0]  = offset;
                    image_blit.srcOffsets[1]  = blit_end;
                    image_blit.dstSubresource = subresource;
                    image_blit.dstOffsets[0]  = offset;
                    image_blit.dstOffsets[1]  = blit_end;

                    injected->CmdBlitImage(command_buffer,
                                           virtual_image.image,
                                           VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                           replay_image,
                                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                           1,
                                           &image_blit,
                                           VK_FILTER_NEAREST);
                }
                else
                {
                    VkImageCopy image_copy = { subresource, offset, subresource, offset, image_extent };

                    // NOTE: vkCmdCopyImage works on Queues of types including Graphics, Compute
                    //       and Transfer.  So should work on any queues we get a vkQueuePresentKHR from.
                    injected->CmdCopyImage(command_buffer,
                                           virtual_image.image,
                                           VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                           replay_image,
                                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                           1,
                                           &image_copy);
                }

                final_barrier_virtual_image.image                         = virtual_image.image;
                final_barrier_virtual_image.subresourceRange.layerCount   = swapchain_info->image_array_layers;
                final_barrier_swapchain_image.image                       = replay_image;
                final_barrier_swapchain_image.subresourceRange.layerCount = swapchain_info->image_array_layers;

                injected->CmdPipelineBarrier(command_buffer,
                                             VK_PIPELINE_STAGE_TRANSFER_BIT,
                                             VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                                             0,
                                             0,
                                             nullptr,
                                             0,
                                             nullptr,
                                             1,
                                             &final_barrier_virtual_image);

                injected->CmdPipelineBarrier(command_buffer,
                                             VK_PIPELINE_STAGE_TRANSFER_BIT,
                                             VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                                             0,
                                             0,
                                             nullptr,
                                             0,
                                             nullptr,
                                             1,
                                             &final_barrier_swapchain_image);
            }

            result = injected->EndCommandBuffer(command_buffer);
            if (result != VK_SUCCESS)
            {
                return result;
            }

            // pWaitDstStageMask needs one entry for each wait semaphore.
            const std::vector<VkPipelineStageFlags> wait_stages(wait_semaphores.size(), VK_PIPELINE_STAGE_TRANSFER_BIT);

            VkSubmitInfo submit_info       = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
            submit_info.waitSemaphoreCount = static_cast<uint32_t>(wait_semaphores.size());
            submit_info.pWaitSemaphores      = wait_semaphores.data();
            submit_info.pWaitDstStageMask    = wait_stages.data();
            submit_info.signalSemaphoreCount = static_cast<uint32_t>(signal_semaphores.size());
            submit_info.pSignalSemaphores    = signal_semaphores.data();
            submit_info.commandBufferCount   = 1;
            submit_info.pCommandBuffers      = &command_buffer;

            result = injected->QueueSubmit(copy_queue, 1, &submit_info, copy_fence);

            if (result != VK_SUCCESS)
            {
                return result;
            }

            if (use_blit_queue)
            {
                std::vector<VkImageMemoryBarrier> acquire_barriers;
                if (transfer_ownership)
                {
                    acquire_barriers = { final_barrier_virtual_image, final_barrier_swapchain_image };
                    for (auto& barrier : acquire_barriers)
                    {
                        barrier.srcAccessMask = VK_ACCESS_NONE;
                    }
                }

                result = SubmitImageBarriers(injected,
                                             queue,
                                             present_cmd_data.command_buffers[replay_image_index],
                                             acquire_barriers,
                                             { copy_semaphore },
                                             acquire_signal_semaphores,
                                             present_cmd_data.fences[replay_image_index]);
                if (result != VK_SUCCESS)
                {
                    return result;
                }
            }
        }
    }

    VkPresentInfoKHR modified_present_info   = *present_info;
    modified_present_info.waitSemaphoreCount = static_cast<uint32_t>(present_wait_semaphores.size());
    modified_present_info.pWaitSemaphores    = present_wait_semaphores.data();
    return func(queue, &modified_present_info);
}

void VulkanVirtualSwapchain::ProcessSetSwapchainImageStateCommand(
    const VulkanDeviceInfo*                             device_info,
    VulkanSwapchainKHRInfo*                             swapchain_info,
    uint32_t                                            last_presented_image,
    const std::vector<format::SwapchainImageStateInfo>& image_infos,
    const CommonObjectInfoTable&                        object_info_table,
    SwapchainImageTracker&                              swapchain_image_tracker,
    const graphics::VulkanInjectedDeviceCalls&          injected_calls)
{
    GFXRECON_UNREFERENCED_PARAMETER(last_presented_image);
    GFXRECON_UNREFERENCED_PARAMETER(swapchain_image_tracker);

    // injected_calls_ is not used here: it is only set by CreateSwapchainKHR, which is never called for a swapchain
    // backed by a disabled surface (--surface-index). The images of such a swapchain still need their layouts restored.
    GFXRECON_ASSERT(injected_calls.IsValid());

    uint32_t queue_family_index = swapchain_info->queue_family_indices[0];

    // trim-state setup has already run, so mark as injected from here
    auto injected = injected_calls.Open();

    TemporaryCommandBuffer transition_command_buffer(*device_info, injected_calls);

    VkResult result = transition_command_buffer.CreateAndBegin(queue_family_index);

    if (result == VK_SUCCESS)
    {
        // Transition virtual images to captured layouts.
        // actual swapchain images are transitioned separately on first acquire.
        VkImageMemoryBarrier image_barrier            = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
        image_barrier.srcAccessMask                   = VK_ACCESS_NONE;
        image_barrier.dstAccessMask                   = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
        image_barrier.oldLayout                       = VK_IMAGE_LAYOUT_UNDEFINED;
        image_barrier.srcQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
        image_barrier.dstQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
        image_barrier.subresourceRange.baseMipLevel   = 0;
        image_barrier.subresourceRange.levelCount     = VK_REMAINING_MIP_LEVELS;
        image_barrier.subresourceRange.baseArrayLayer = 0;
        image_barrier.subresourceRange.layerCount     = VK_REMAINING_ARRAY_LAYERS;

        uint32_t barrier_count = 0;

        for (const auto& entry : image_infos)
        {
            const VulkanImageInfo* image_info = object_info_table.GetVkImageInfo(entry.image_id);
            if (image_info == nullptr)
            {
                GFXRECON_LOG_WARNING("Skipping layout restore for unrecognized VkImage object (ID = %" PRIu64 ")",
                                     entry.image_id);
                continue;
            }

            auto image_layout = static_cast<VkImageLayout>(entry.image_layout);
            if (image_layout == VK_IMAGE_LAYOUT_UNDEFINED)
            {
                continue;
            }

            image_barrier.newLayout                   = image_layout;
            image_barrier.image                       = image_info->handle;
            image_barrier.subresourceRange.aspectMask = graphics::GetFormatAspects(image_info->format);

            injected->CmdPipelineBarrier(transition_command_buffer.command_buffer,
                                         VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                         VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                                         0,
                                         0,
                                         nullptr,
                                         0,
                                         nullptr,
                                         1,
                                         &image_barrier);
            ++barrier_count;
        }

        if (barrier_count > 0)
        {
            result = transition_command_buffer.SubmitAndDestroy();
        }
    }

    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_WARNING("Failed image layout restore for VkSwapchainKHR object (ID = %" PRIu64 ")",
                             swapchain_info->capture_id);
    }
}

VkResult VulkanVirtualSwapchain::CreateRenderPass(VkResult                      original_result,
                                                  PFN_vkCreateRenderPass        func,
                                                  const VulkanDeviceInfo*       device_info,
                                                  const VkRenderPassCreateInfo* create_info,
                                                  const VkAllocationCallbacks*  allocator,
                                                  VkRenderPass*                 render_pass)
{
    VkDevice device = VK_NULL_HANDLE;

    if (device_info != nullptr)
    {
        device = device_info->handle;
    }

    return func(device, create_info, allocator, render_pass);
}

VkResult VulkanVirtualSwapchain::CreateRenderPass2(VkResult                       original_result,
                                                   PFN_vkCreateRenderPass2        func,
                                                   const VulkanDeviceInfo*        device_info,
                                                   const VkRenderPassCreateInfo2* create_info,
                                                   const VkAllocationCallbacks*   allocator,
                                                   VkRenderPass*                  render_pass)
{
    VkDevice device = VK_NULL_HANDLE;

    if (device_info != nullptr)
    {
        device = device_info->handle;
    }

    return func(device, create_info, allocator, render_pass);
}

void VulkanVirtualSwapchain::CmdPipelineBarrier(PFN_vkCmdPipelineBarrier       func,
                                                const VulkanCommandBufferInfo* command_buffer_info,
                                                VkPipelineStageFlags           src_stage_mask,
                                                VkPipelineStageFlags           dst_stage_mask,
                                                VkDependencyFlags              dependency_flags,
                                                uint32_t                       memory_barrier_count,
                                                const VkMemoryBarrier*         memory_barriers,
                                                uint32_t                       buffer_memory_barrier_count,
                                                const VkBufferMemoryBarrier*   buffer_memory_barriers,
                                                uint32_t                       image_memory_barrier_count,
                                                const VkImageMemoryBarrier*    image_memory_barriers)
{
    VkCommandBuffer command_buffer = VK_NULL_HANDLE;

    if (command_buffer_info != nullptr)
    {
        command_buffer = command_buffer_info->handle;
    }

    func(command_buffer,
         src_stage_mask,
         dst_stage_mask,
         dependency_flags,
         memory_barrier_count,
         memory_barriers,
         buffer_memory_barrier_count,
         buffer_memory_barriers,
         image_memory_barrier_count,
         image_memory_barriers);
}

void VulkanVirtualSwapchain::CmdPipelineBarrier2(PFN_vkCmdPipelineBarrier2 func,
                                                 VulkanCommandBufferInfo*  command_buffer_info,
                                                 const VkDependencyInfo*   pDependencyInfo)
{

    VkCommandBuffer command_buffer = VK_NULL_HANDLE;

    if (command_buffer_info != nullptr)
    {
        command_buffer = command_buffer_info->handle;
    }

    func(command_buffer, pDependencyInfo);
}

void VulkanVirtualSwapchain::AdhocSwapChain::DestroySwapchain()
{
    if (handle != VK_NULL_HANDLE)
    {
        GFXRECON_ASSERT(injected_calls.has_value());
        auto injected = injected_calls->Open();

        if (queue != VK_NULL_HANDLE)
        {
            injected->QueueWaitIdle(queue);
        }

        for (auto& [cmd_buf, fence, acquire_semaphore] : frame_data)
        {
            if (cmd_buf != VK_NULL_HANDLE)
            {
                injected->FreeCommandBuffers(device, command_pool, 1, &cmd_buf);
            }
            if (fence != VK_NULL_HANDLE)
            {
                injected->DestroyFence(device, fence, nullptr);
            }
            if (acquire_semaphore != VK_NULL_HANDLE)
            {
                injected->DestroySemaphore(device, acquire_semaphore, nullptr);
            }
        }
        frame_data.clear();

        for (const auto& img_data : image_data)
        {
            if (img_data.semaphore != VK_NULL_HANDLE)
            {
                injected->DestroySemaphore(device, img_data.semaphore, nullptr);
            }
        }
        image_data.clear();

        injected->DestroySwapchainKHR(device, handle, nullptr);
        handle = VK_NULL_HANDLE;
    }
}

VulkanVirtualSwapchain::AdhocSwapChain::~AdhocSwapChain()
{
    if (device != VK_NULL_HANDLE)
    {
        DestroySwapchain();

        if (surface_info.handle != VK_NULL_HANDLE)
        {
            owner->DestroySurface(nullptr, instance_info, &surface_info, nullptr);
        }
    }
}

bool VulkanVirtualSwapchain::PresentImageAdHoc(const VulkanDeviceInfo*                    device_info,
                                               const VulkanSemaphoreInfo*                 semaphore_info,
                                               const VulkanImageInfo*                     image_info,
                                               VulkanInstanceInfo*                        instance_info,
                                               const graphics::VulkanInstanceTable*       instance_table,
                                               const graphics::VulkanInjectedDeviceCalls& injected_calls,
                                               application::Application*                  application,
                                               const std::optional<std::array<float, 2>>& scale)
{
    GFXRECON_ASSERT(instance_info != nullptr && instance_table != nullptr && device_info != nullptr &&
                    application != nullptr);

    VkResult    result    = VK_SUCCESS;
    VkDevice    device    = device_info->handle;
    VkImage     image     = image_info == nullptr ? VK_NULL_HANDLE : image_info->handle;
    VkSemaphore semaphore = semaphore_info == nullptr ? VK_NULL_HANDLE : semaphore_info->handle;

    // If there is no image to present, do nothing
    if (image == VK_NULL_HANDLE || disable_adhoc_presentation_)
    {
        return false;
    }

    // we need to blit from the image, which requires VK_IMAGE_USAGE_TRANSFER_SRC_BIT.
    if ((image_info->usage & VK_IMAGE_USAGE_TRANSFER_SRC_BIT) == 0)
    {
        GFXRECON_LOG_ERROR_ONCE("%s: image '%s' was created without VK_IMAGE_USAGE_TRANSFER_SRC_BIT, unable to present",
                                __func__,
                                image_info->debug_utils_name.c_str());
        return false;
    }

    // Everything below, including the ad-hoc present itself, is made by replay and is not in the
    // capture file.
    auto injected = injected_calls.Open();

    // retrieve device-context, create if necessary
    GFXRECON_ASSERT(device != VK_NULL_HANDLE);
    auto& ofb_data = adhoc_device_data_[device];

    // init OFBData
    if (ofb_data.command_pool == VK_NULL_HANDLE)
    {
        ofb_data.device         = device;
        ofb_data.injected_calls = injected_calls;

        // Retrieve the queue that will be used for presentation/image copy and create a command pool
        injected->GetDeviceQueue(device, 0, 0, &ofb_data.queue);

        VkCommandPoolCreateInfo command_pool_create_info;
        command_pool_create_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        command_pool_create_info.pNext = nullptr;
        command_pool_create_info.flags =
            VK_COMMAND_POOL_CREATE_TRANSIENT_BIT | VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        command_pool_create_info.queueFamilyIndex = 0;

        result = injected->CreateCommandPool(device, &command_pool_create_info, nullptr, &ofb_data.command_pool);
        GFXRECON_ASSERT(result == VK_SUCCESS);

        // create a copy-util, used for image-transitions and blits (leave out memory-properties, no allocation needed)
        ofb_data.copy_util = std::make_unique<graphics::VulkanResourcesUtil>(device,
                                                                             device_info->parent,
                                                                             *injected.GetTable(),
                                                                             *instance_table,
                                                                             device_info->property_feature_info,
                                                                             device_info->version_extension_info,
                                                                             device_info->enabled_queue_family_flags);
    }

    // derive output-size and orientation from provided scale
    uint32_t tile_width  = image_info->extent.width;
    uint32_t tile_height = image_info->extent.height;
    bool     flip_x      = false;
    bool     flip_y      = false;

    if (scale)
    {
        // scales can be negative, use absolute values
        tile_width  = static_cast<uint32_t>(static_cast<float>(tile_width) * std::abs(scale.value()[0]));
        tile_height = static_cast<uint32_t>(static_cast<float>(tile_height) * std::abs(scale.value()[1]));
        flip_x      = scale.value()[0] < 0.f;
        flip_y      = scale.value()[1] < 0.f;
    }

    // avoid: wl_surface#63: error 2: Buffer size (902x451) must be an integer multiple of the buffer_scale (2).
    // rounding the tile-size keeps all tile-offsets even, so the composed window-size stays even as well.
    tile_width += tile_width % 2;
    tile_height += tile_height % 2;

    const uint32_t layer_count = image_info->layer_count;

    // nothing to present
    if (layer_count == 0)
    {
        return false;
    }

    // all image-layers are tiled into a single window. one window per array-layer would rely on
    // Window::SetPosition, which is a no-op on wayland, headless and display-wsi, so the layers can end up
    // overlapping and hidden there. a near-square tile-grid degenerates to a single row for 2 layers,
    // which is what stereo/VR content wants.
    const uint32_t num_cols = static_cast<uint32_t>(std::ceil(std::sqrt(static_cast<float>(layer_count))));
    const uint32_t num_rows = (layer_count + num_cols - 1) / num_cols;

    const uint32_t window_width  = num_cols * tile_width;
    const uint32_t window_height = num_rows * tile_height;

    // a non-rectangular layer-count leaves unused tiles, those need to be cleared once to avoid showing garbage
    const bool clear_unused_tiles = num_cols * num_rows != layer_count;

    ofb_data.swapchains.resize(1);

    auto& swapchain = ofb_data.swapchains[0];

    if (swapchain.surface_info.handle == VK_NULL_HANDLE)
    {
        swapchain.device         = device;
        swapchain.injected_calls = injected_calls;
        swapchain.instance_info  = instance_info;
        swapchain.owner          = this;
        swapchain.command_pool   = ofb_data.command_pool;
        swapchain.queue          = ofb_data.queue;

        // Create a window and surface
        swapchain.surface_ptr.SetHandleLength(1);
        swapchain.surface_ptr.SetConsumerData(0, &swapchain.surface_info);

        // empty -> automatic wsi deduction
        std::string wsi_extension;

        // must bypass VulkanVirtualSwapchain::CreateSurface here, it would destroy the swapchain in use
        result = VulkanSwapchain::CreateSurface(
            VK_SUCCESS, instance_info, wsi_extension, 0, &swapchain.surface_ptr, instance_table, application);
        GFXRECON_ASSERT(result == VK_SUCCESS);

        swapchain.surface_info.handle = *swapchain.surface_ptr.GetHandlePointer();

        // query available surface formats
        uint32_t format_count = 0;
        instance_table->GetPhysicalDeviceSurfaceFormatsKHR(
            device_info->parent, swapchain.surface_info.handle, &format_count, nullptr);
        std::vector<VkSurfaceFormatKHR> surface_formats(format_count);
        instance_table->GetPhysicalDeviceSurfaceFormatsKHR(
            device_info->parent, swapchain.surface_info.handle, &format_count, surface_formats.data());
        for (const auto& [format, colorspace] : surface_formats)
        {
            swapchain.surface_formats.insert(format);
        }
    }

    // only request a resize when the desired size actually changed, resizing is expensive and can block
    if (window_width != swapchain.requested_size.width || window_height != swapchain.requested_size.height)
    {
        {
            std::stringstream title_ss;
            title_ss << image_info->debug_utils_name;
            title_ss << " - " << window_width << " x " << window_height;
            if (layer_count > 1)
            {
                title_ss << " - " << layer_count << " layers";
            }
            swapchain.surface_info.window->SetTitle(title_ss.str());
        }

        swapchain.surface_info.window->SetSize(window_width, window_height);
        swapchain.requested_size = { window_width, window_height };
    }

    const VkExtent2D current_window_size = swapchain.surface_info.window->GetSize();

    // Create/Re-create a swapchain if necessary
    if (swapchain.handle == VK_NULL_HANDLE || swapchain.image_extent.width != current_window_size.width ||
        swapchain.image_extent.height != current_window_size.height)
    {
        VkFormat surface_format = image_info->format;

        if (!swapchain.surface_formats.contains(image_info->format))
        {
            GFXRECON_LOG_WARNING(
                "%s: surface-format not available: %s", __func__, util::ToString<VkFormat>(image_info->format).c_str());

            surface_format =
                SelectFallbackSurfaceFormat(swapchain.surface_formats, vkuFormatIsSRGB(image_info->format));
        }

        // NOTE: min/maxImageExtent track the current window-size, they must not be cached
        VkSurfaceCapabilitiesKHR surface_capabilities = {};
        result                                        = instance_table->GetPhysicalDeviceSurfaceCapabilitiesKHR(
            device_info->parent, swapchain.surface_info.handle, &surface_capabilities);
        GFXRECON_ASSERT(result == VK_SUCCESS);

        const VkExtent2D image_extent = { std::clamp(current_window_size.width,
                                                     surface_capabilities.minImageExtent.width,
                                                     surface_capabilities.maxImageExtent.width),
                                          std::clamp(current_window_size.height,
                                                     surface_capabilities.minImageExtent.height,
                                                     surface_capabilities.maxImageExtent.height) };

        VkSwapchainCreateInfoKHR swapchain_create_info;
        swapchain_create_info.sType                 = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        swapchain_create_info.pNext                 = nullptr;
        swapchain_create_info.flags                 = 0;
        swapchain_create_info.surface               = swapchain.surface_info.handle;
        swapchain_create_info.minImageCount         = 3;
        swapchain_create_info.imageFormat           = surface_format;
        swapchain_create_info.imageColorSpace       = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
        swapchain_create_info.imageExtent           = image_extent;
        swapchain_create_info.imageArrayLayers      = 1;
        swapchain_create_info.imageUsage            = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        swapchain_create_info.imageSharingMode      = VK_SHARING_MODE_EXCLUSIVE;
        swapchain_create_info.queueFamilyIndexCount = 0;
        swapchain_create_info.pQueueFamilyIndices   = nullptr;
        swapchain_create_info.preTransform          = surface_capabilities.currentTransform;
        swapchain_create_info.compositeAlpha        = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        swapchain_create_info.clipped               = VK_TRUE;
        swapchain_create_info.oldSwapchain          = swapchain.handle;

        switch (swapchain_options_.present_mode_option)
        {
            case util::PresentModeOption::kCapture:
                // There is no corresponding present-mode for "capture", so we fall back to FIFO.
                swapchain_create_info.presentMode = VK_PRESENT_MODE_FIFO_KHR;
                break;
            case util::PresentModeOption::kImmediate:
                swapchain_create_info.presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR;
                break;
            case util::PresentModeOption::kMailbox:
                swapchain_create_info.presentMode = VK_PRESENT_MODE_MAILBOX_KHR;
                break;
            case util::PresentModeOption::kFifo:
                swapchain_create_info.presentMode = VK_PRESENT_MODE_FIFO_KHR;
                break;
            case util::PresentModeOption::kFifoRelaxed:
                swapchain_create_info.presentMode = VK_PRESENT_MODE_FIFO_RELAXED_KHR;
                break;
            default:
                // Falling here means a case has been forgotten, it is an implementation error.
                assert(false);
                break;
        }

        VkSwapchainKHR swapchain_handle;
        result = injected->CreateSwapchainKHR(device, &swapchain_create_info, nullptr, &swapchain_handle);
        GFXRECON_ASSERT(result == VK_SUCCESS);

        // Destroy old swapchain resources if necessary
        swapchain.DestroySwapchain();

        swapchain.handle       = swapchain_handle;
        swapchain.image_extent = swapchain_create_info.imageExtent;

        // Get swapchain images and create swapchain resources
        uint32_t image_count = 0;
        result               = injected->GetSwapchainImagesKHR(device, swapchain.handle, &image_count, nullptr);
        GFXRECON_ASSERT(result == VK_SUCCESS);

        std::vector<VkImage> swapchain_images(image_count, VK_NULL_HANDLE);
        result = injected->GetSwapchainImagesKHR(device, swapchain.handle, &image_count, swapchain_images.data());
        GFXRECON_ASSERT((result == VK_SUCCESS) && (swapchain_images.size() == image_count));

        swapchain.frame_data.resize(image_count);
        swapchain.image_data.resize(image_count);

        VkSemaphoreCreateInfo semaphore_create_info;
        semaphore_create_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        semaphore_create_info.pNext = nullptr;
        semaphore_create_info.flags = 0;

        VkFenceCreateInfo fence_create_info;
        fence_create_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fence_create_info.pNext = nullptr;
        fence_create_info.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        VkCommandBufferAllocateInfo command_buffer_alloc_info;
        command_buffer_alloc_info.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        command_buffer_alloc_info.pNext              = nullptr;
        command_buffer_alloc_info.commandPool        = ofb_data.command_pool;
        command_buffer_alloc_info.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        command_buffer_alloc_info.commandBufferCount = 1;

        for (uint32_t i = 0; i < image_count; ++i)
        {
            swapchain.image_data[i].image = swapchain_images[i];

            result = injected->CreateFence(device, &fence_create_info, nullptr, &swapchain.frame_data[i].fence);
            GFXRECON_ASSERT(result == VK_SUCCESS);

            result = injected->CreateSemaphore(
                device, &semaphore_create_info, nullptr, &swapchain.frame_data[i].acquire_semaphore);
            GFXRECON_ASSERT(result == VK_SUCCESS);

            result =
                injected->CreateSemaphore(device, &semaphore_create_info, nullptr, &swapchain.image_data[i].semaphore);
            GFXRECON_ASSERT(result == VK_SUCCESS);

            result = injected->AllocateCommandBuffers(
                device, &command_buffer_alloc_info, &swapchain.frame_data[i].command_buffer);
            GFXRECON_ASSERT(result == VK_SUCCESS);
        }
    }

    // wait for previous frame
    const auto& frame_data = swapchain.frame_data[swapchain.acquire_index];
    result = injected->WaitForFences(device, 1, &frame_data.fence, true, std::numeric_limits<uint64_t>::max());
    GFXRECON_ASSERT(result == VK_SUCCESS);
    result = injected->ResetFences(device, 1, &frame_data.fence);
    GFXRECON_ASSERT(result == VK_SUCCESS);

    // Acquire next image from the swapchain
    VkSemaphore acquire_semaphore     = frame_data.acquire_semaphore;
    uint32_t    swapchain_image_index = 0;

    result = injected->AcquireNextImageKHR(
        device, swapchain.handle, UINT64_MAX, acquire_semaphore, VK_NULL_HANDLE, &swapchain_image_index);

    auto& image_data = swapchain.image_data[swapchain_image_index];

    swapchain.acquire_index = (swapchain.acquire_index + 1) % swapchain.frame_data.size();

    std::vector<VkSemaphore> submit_wait_semaphores = { acquire_semaphore };
    if (semaphore != VK_NULL_HANDLE)
    {
        submit_wait_semaphores.push_back(semaphore);
    }

    // Record command buffer for copy
    result = injected->ResetCommandBuffer(frame_data.command_buffer, 0);
    GFXRECON_ASSERT(result == VK_SUCCESS);

    VkCommandBufferBeginInfo command_buffer_begin_info;
    command_buffer_begin_info.sType            = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    command_buffer_begin_info.pNext            = nullptr;
    command_buffer_begin_info.flags            = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    command_buffer_begin_info.pInheritanceInfo = nullptr;

    result = injected.BeginCommandBuffer(frame_data.command_buffer, &command_buffer_begin_info, __func__);
    GFXRECON_ASSERT(result == VK_SUCCESS);

    constexpr VkImageAspectFlags aspect_color = VK_IMAGE_ASPECT_COLOR_BIT;

    // initial layout-transition
    if (image_data.image_layout == VK_IMAGE_LAYOUT_UNDEFINED)
    {
        image_data.image_layout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkImageMemoryBarrier memory_barrier{};
        memory_barrier.sType                           = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        memory_barrier.pNext                           = nullptr;
        memory_barrier.srcAccessMask                   = VK_ACCESS_NONE;
        memory_barrier.dstAccessMask                   = VK_ACCESS_MEMORY_READ_BIT;
        memory_barrier.oldLayout                       = VK_IMAGE_LAYOUT_UNDEFINED;
        memory_barrier.newLayout                       = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        memory_barrier.srcQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
        memory_barrier.dstQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
        memory_barrier.image                           = image_data.image;
        memory_barrier.subresourceRange.aspectMask     = aspect_color;
        memory_barrier.subresourceRange.baseMipLevel   = 0;
        memory_barrier.subresourceRange.levelCount     = VK_REMAINING_MIP_LEVELS;
        memory_barrier.subresourceRange.baseArrayLayer = 0;
        memory_barrier.subresourceRange.layerCount     = VK_REMAINING_ARRAY_LAYERS;

        if (clear_unused_tiles)
        {
            memory_barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            memory_barrier.newLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        }

        // NOTE: VK_PIPELINE_STAGE_NONE is only legal as a srcStageMask when synchronization2 is enabled
        injected->CmdPipelineBarrier(frame_data.command_buffer,
                                     VK_PIPELINE_STAGE_TRANSFER_BIT,
                                     VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                     0,
                                     0,
                                     nullptr,
                                     0,
                                     nullptr,
                                     1,
                                     &memory_barrier);

        if (clear_unused_tiles)
        {
            // tiles not covered by a layer are never touched by a blit, so clearing them once is enough
            constexpr VkClearColorValue clear_color = {};

            injected->CmdClearColorImage(frame_data.command_buffer,
                                         image_data.image,
                                         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                         &clear_color,
                                         1,
                                         &memory_barrier.subresourceRange);

            memory_barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            memory_barrier.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT;
            memory_barrier.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            memory_barrier.newLayout     = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

            injected->CmdPipelineBarrier(frame_data.command_buffer,
                                         VK_PIPELINE_STAGE_TRANSFER_BIT,
                                         VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                         0,
                                         0,
                                         nullptr,
                                         0,
                                         nullptr,
                                         1,
                                         &memory_barrier);
        }
    }

    // blit image into swapchain-image
    if (!swapchain_options_.virtual_swapchain_skip_blit)
    {
        const VkImageLayout current_layout =
            image_info->subresource_layouts.GetSubresourceLayout(VK_IMAGE_ASPECT_COLOR_BIT, 0, 0);
        auto src_layout =
            (current_layout != VK_IMAGE_LAYOUT_UNDEFINED) ? current_layout : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

        graphics::VulkanResourcesUtil::blit_image_params_t blit_params = {};
        blit_params.src_img                                            = image;
        blit_params.dst_img                                            = image_data.image;
        blit_params.src_extent                                         = image_info->extent;
        blit_params.src_layout                                         = src_layout;
        blit_params.dst_layout                                         = image_data.image_layout;
        blit_params.dst_layer                                          = 0;
        blit_params.flip_axis                                          = { flip_x, flip_y, false };

        // derive tile-size from the swapchain-images, they can differ from the requested window-size
        const uint32_t dst_tile_width  = swapchain.image_extent.width / num_cols;
        const uint32_t dst_tile_height = swapchain.image_extent.height / num_rows;

        for (uint32_t i = 0; i < layer_count; ++i)
        {
            const uint32_t col = i % num_cols;
            const uint32_t row = i / num_cols;

            // let the last column/row absorb the rounding-remainder, so the window is covered entirely
            const uint32_t max_x = (col + 1 == num_cols) ? swapchain.image_extent.width : (col + 1) * dst_tile_width;
            const uint32_t max_y = (row + 1 == num_rows) ? swapchain.image_extent.height : (row + 1) * dst_tile_height;

            // NOTE: dst_offset/dst_extent are used as min/max corners of the destination-rect
            blit_params.src_layer  = i;
            blit_params.dst_offset = { static_cast<int32_t>(col * dst_tile_width),
                                       static_cast<int32_t>(row * dst_tile_height),
                                       0 };
            blit_params.dst_extent = { max_x, max_y, 1 };

            ofb_data.copy_util->BlitImage(frame_data.command_buffer, blit_params);
        }
    }

    result = injected->EndCommandBuffer(frame_data.command_buffer);
    GFXRECON_ASSERT(result == VK_SUCCESS);

    // Submit copy command buffer
    std::vector<VkPipelineStageFlags> submit_wait_stages(submit_wait_semaphores.size(), VK_PIPELINE_STAGE_TRANSFER_BIT);

    VkSubmitInfo submit_info;
    submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_info.pNext = nullptr;
    GFXRECON_NARROWING_ASSIGN(submit_info.waitSemaphoreCount, submit_wait_semaphores.size());
    submit_info.pWaitSemaphores      = submit_wait_semaphores.data();
    submit_info.pWaitDstStageMask    = submit_wait_stages.data();
    submit_info.commandBufferCount   = 1;
    submit_info.pCommandBuffers      = &frame_data.command_buffer;
    submit_info.signalSemaphoreCount = 1;
    submit_info.pSignalSemaphores    = &image_data.semaphore;

    result = injected->QueueSubmit(ofb_data.queue, 1, &submit_info, frame_data.fence);
    GFXRECON_ASSERT(result == VK_SUCCESS);

    // Present image
    VkPresentInfoKHR present_info;
    present_info.sType          = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    present_info.pNext          = nullptr;
    present_info.swapchainCount = 1;
    present_info.pSwapchains    = &swapchain.handle;
    present_info.pImageIndices  = &swapchain_image_index;
    present_info.pResults       = nullptr;

    present_info.waitSemaphoreCount = 1;
    present_info.pWaitSemaphores    = &image_data.semaphore;

    result = injected->QueuePresentKHR(ofb_data.queue, &present_info);
    GFXRECON_ASSERT(result == VK_SUCCESS || result == VK_SUBOPTIMAL_KHR);

    return true;
}

VkResult VulkanVirtualSwapchain::CreateVirtualSwapchainImage(const VulkanDeviceInfo*  device_info,
                                                             const VkImageCreateInfo& image_create_info,
                                                             VirtualImage&            image)
{
    // TODO: This is the same code used in VulkanReplayConsumerBase::CreateSwapchainImage, which
    // should be moved to a shared graphics utility function.

    VulkanResourceAllocator* allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VkResult result =
        allocator->CreateImageDirect(&image_create_info, nullptr, &image.image, &image.resource_allocator_data);

    if (result == VK_SUCCESS)
    {
        if ((instance_table_ == nullptr) || !injected_calls_.has_value())
        {
            return VK_ERROR_FEATURE_NOT_PRESENT;
        }

        auto injected = injected_calls_->Open();

        VkMemoryRequirements memory_reqs;
        injected->GetImageMemoryRequirements(device_info->handle, image.image, &memory_reqs);

        VkMemoryPropertyFlags property_flags    = VK_QUEUE_FLAG_BITS_MAX_ENUM;
        uint32_t              memory_type_index = std::numeric_limits<uint32_t>::max();
        {
            VkPhysicalDeviceMemoryProperties properties;
            instance_table_->GetPhysicalDeviceMemoryProperties(device_info->parent, &properties);

            for (uint32_t i = 0; i < properties.memoryTypeCount; i++)
            {
                if ((memory_reqs.memoryTypeBits & (1 << i)) &&
                    ((properties.memoryTypes[i].propertyFlags & property_flags) != 0))
                {
                    memory_type_index = i;
                    break;
                }
            }
            assert(memory_type_index != std::numeric_limits<uint32_t>::max());
        }

        VkMemoryAllocateInfo alloc_info = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
        alloc_info.pNext                = nullptr;
        alloc_info.memoryTypeIndex      = memory_type_index;
        alloc_info.allocationSize       = memory_reqs.size;

        result = allocator->AllocateMemoryDirect(&alloc_info, nullptr, &image.memory, &image.memory_allocator_data);

        if (result == VK_SUCCESS)
        {
            VkMemoryPropertyFlags flags;
            result = allocator->BindImageMemoryDirect(
                image.image, image.memory, 0, image.resource_allocator_data, image.memory_allocator_data, &flags);
        }

        if (result != VK_SUCCESS)
        {
            if (image.memory != VK_NULL_HANDLE)
            {
                allocator->FreeMemoryDirect(image.memory, nullptr, image.memory_allocator_data);
                image.memory = VK_NULL_HANDLE;
            }

            allocator->DestroyImageDirect(image.image, nullptr, image.resource_allocator_data);
            image.image = VK_NULL_HANDLE;
        }
    }
    return result;
}

VkResult VulkanVirtualSwapchain::CreateSurface(VkResult                             original_result,
                                               VulkanInstanceInfo*                  instance_info,
                                               const std::string&                   wsi_extension,
                                               VkFlags                              flags,
                                               HandlePointerDecoder<VkSurfaceKHR>*  surface,
                                               const graphics::VulkanInstanceTable* instance_table,
                                               application::Application*            application)
{
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
    // The application trace is attempting to create a genuine Surface, so it will need to attach to
    // the single ANativeWindow. If we have used an AdHoc surface to bypass android splash screens,
    // we must destroy that surface immediately so we release the NativeWindow cleanly before the trace tries.
    //
    // Android-only: every AndroidWindowFactory::Create() hands out the same ANativeWindow, so the two
    // surfaces collide. Desktop WSIs create independent windows, where AdHoc presentation
    // (--present-override, vkFrameBoundary) is expected to keep working alongside the application's own
    // swapchain.
    disable_adhoc_presentation_ = true;
    adhoc_device_data_.clear();
#endif

    return VulkanSwapchain::CreateSurface(
        original_result, instance_info, wsi_extension, flags, surface, instance_table, application);
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
