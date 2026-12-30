/*
** Copyright (c) 2020 LunarG, Inc.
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

#include "decode/vulkan_default_allocator.h"

#include "decode/custom_vulkan_struct_decoders.h"
#include "decode/vulkan_object_info.h"
#include "decode/vulkan_resource_allocator.h"
#include "generated/generated_vulkan_dispatch_table.h"
#include "generated/generated_vulkan_enum_to_string.h"
#include "generated/generated_vulkan_struct_decoders.h"
#include "graphics/vulkan_struct_get_pnext.h"
#include "util/logging.h"
#include "util/platform.h"

#include <algorithm>
#include <cassert>
#include <vulkan/vulkan_core.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

VulkanDefaultAllocator::VulkanDefaultAllocator() : VulkanResourceAllocator() {}

VulkanDefaultAllocator::VulkanDefaultAllocator(const std::string& custom_error_string) :
    VulkanResourceAllocator(), custom_error_string_(custom_error_string)
{}

VulkanDefaultAllocator::VulkanDefaultAllocator(std::string&& custom_error_string) :
    VulkanResourceAllocator(), custom_error_string_(std::move(custom_error_string))
{}

void VulkanDefaultAllocator::Destroy()
{
    device_ = VK_NULL_HANDLE;
}

VkResult VulkanDefaultAllocator::CreateBuffer(const VkBufferCreateInfo*    create_info,
                                              const VkAllocationCallbacks* allocation_callbacks,
                                              format::HandleId             capture_id,
                                              VkBuffer*                    buffer,
                                              ResourceData*                allocator_data)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (allocator_data != nullptr)
    {
        auto resource_alloc_info         = new ResourceAllocInfo;
        resource_alloc_info->object_type = VK_OBJECT_TYPE_BUFFER;
        resource_alloc_info->capture_id  = capture_id;
        (*allocator_data)                = reinterpret_cast<ResourceData>(resource_alloc_info);

        result = functions_.create_buffer(device_, create_info, allocation_callbacks, buffer);
    }

    return result;
}

void VulkanDefaultAllocator::DestroyBuffer(VkBuffer                     buffer,
                                           const VkAllocationCallbacks* allocation_callbacks,
                                           ResourceData                 allocator_data)
{
    if (allocator_data != 0)
    {
        auto resource_alloc_info = reinterpret_cast<ResourceAllocInfo*>(allocator_data);
        delete resource_alloc_info;
    }

    functions_.destroy_buffer(device_, buffer, allocation_callbacks);
}

VkResult VulkanDefaultAllocator::CreateImage(const VkImageCreateInfo*     create_info,
                                             const VkAllocationCallbacks* allocation_callbacks,
                                             format::HandleId             capture_id,
                                             VkImage*                     image,
                                             ResourceData*                allocator_data)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (allocator_data != nullptr)
    {
        auto resource_alloc_info         = new ResourceAllocInfo;
        resource_alloc_info->object_type = VK_OBJECT_TYPE_IMAGE;
        resource_alloc_info->capture_id  = capture_id;
        (*allocator_data)                = reinterpret_cast<ResourceData>(resource_alloc_info);

        result = functions_.create_image(device_, create_info, allocation_callbacks, image);
    }

    return result;
}

void VulkanDefaultAllocator::DestroyImage(VkImage                      image,
                                          const VkAllocationCallbacks* allocation_callbacks,
                                          ResourceData                 allocator_data)
{
    if (allocator_data != 0)
    {
        auto resource_alloc_info = reinterpret_cast<ResourceAllocInfo*>(allocator_data);
        delete resource_alloc_info;
    }

    functions_.destroy_image(device_, image, allocation_callbacks);
}

VkResult VulkanDefaultAllocator::CreateVideoSession(const VkVideoSessionCreateInfoKHR* create_info,
                                                    const VkAllocationCallbacks*       allocation_callbacks,
                                                    format::HandleId                   capture_id,
                                                    VkVideoSessionKHR*                 session,
                                                    ResourceData*                      allocator_data)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (allocator_data != nullptr)
    {
        auto resource_alloc_info         = new ResourceAllocInfo;
        resource_alloc_info->object_type = VK_OBJECT_TYPE_VIDEO_SESSION_KHR;
        resource_alloc_info->capture_id  = capture_id;
        (*allocator_data)                = reinterpret_cast<ResourceData>(resource_alloc_info);

        result = functions_.create_video_session(device_, create_info, allocation_callbacks, session);
    }

    return result;
}

void VulkanDefaultAllocator::DestroyVideoSession(VkVideoSessionKHR            session,
                                                 const VkAllocationCallbacks* allocation_callbacks,
                                                 ResourceData                 allocator_data)
{
    if (allocator_data != 0)
    {
        auto resource_alloc_info = reinterpret_cast<ResourceAllocInfo*>(allocator_data);
        delete resource_alloc_info;
    }

    functions_.destroy_video_session(device_, session, allocation_callbacks);
}

void VulkanDefaultAllocator::GetBufferMemoryRequirements(VkBuffer              buffer,
                                                         VkMemoryRequirements* memory_requirements,
                                                         ResourceData          allocator_data)
{
    functions_.get_buffer_memory_requirements(device_, buffer, memory_requirements);
}

void VulkanDefaultAllocator::GetBufferMemoryRequirements2(const VkBufferMemoryRequirementsInfo2* info,
                                                          VkMemoryRequirements2*                 memory_requirements,
                                                          ResourceData                           allocator_data)
{
    functions_.get_buffer_memory_requirements2(device_, info, memory_requirements);
}

void VulkanDefaultAllocator::GetImageSubresourceLayout(VkImage                    image,
                                                       const VkImageSubresource*  subresource,
                                                       VkSubresourceLayout*       layout,
                                                       const VkSubresourceLayout* original_layout,
                                                       ResourceData               allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_layout);
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);
    functions_.get_image_subresource_layout(device_, image, subresource, layout);
}

void VulkanDefaultAllocator::GetImageMemoryRequirements(VkImage               image,
                                                        VkMemoryRequirements* memory_requirements,
                                                        ResourceData          allocator_data)
{
    functions_.get_image_memory_requirements(device_, image, memory_requirements);
}

void VulkanDefaultAllocator::GetImageMemoryRequirements2(const VkImageMemoryRequirementsInfo2* info,
                                                         VkMemoryRequirements2*                memory_requirements,
                                                         ResourceData                          allocator_data)
{
    functions_.get_image_memory_requirements2(device_, info, memory_requirements);
}

VkResult
VulkanDefaultAllocator::GetVideoSessionMemoryRequirementsKHR(VkVideoSessionKHR video_session,
                                                             uint32_t*         memory_requirements_count,
                                                             VkVideoSessionMemoryRequirementsKHR* memory_requirements,
                                                             ResourceData                         allocator_datas)
{
    return functions_.get_video_session_memory_requirements(
        device_, video_session, memory_requirements_count, memory_requirements);
}

VkResult VulkanDefaultAllocator::AllocateMemory(const VkMemoryAllocateInfo*  allocate_info,
                                                const VkAllocationCallbacks* allocation_callbacks,
                                                format::HandleId             capture_id,
                                                VkDeviceMemory*              memory,
                                                MemoryData*                  allocator_data)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if ((allocate_info != nullptr) && (allocator_data != nullptr) &&
        (allocate_info->memoryTypeIndex < replay_memory_properties_.memoryTypeCount))
    {
        result = Allocate(allocate_info, allocation_callbacks, capture_id, memory, allocator_data);
    }

    return result;
}

void VulkanDefaultAllocator::FreeMemory(VkDeviceMemory               memory,
                                        const VkAllocationCallbacks* allocation_callbacks,
                                        MemoryData                   allocator_data)
{
    if (allocator_data != 0)
    {
        auto memory_alloc_info = reinterpret_cast<MemoryAllocInfo*>(allocator_data);
        delete memory_alloc_info;
    }
    else if (memory != VK_NULL_HANDLE)
    {
        GFXRECON_LOG_WARNING("VulkanDefaultAllocator freeing a VkDeviceMemory object without allocator data");
    }

    functions_.free_memory(device_, memory, allocation_callbacks);
}

void VulkanDefaultAllocator::GetDeviceMemoryCommitment(VkDeviceMemory memory,
                                                       VkDeviceSize*  committed_memory_in_bytes,
                                                       MemoryData     allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);
    functions_.get_device_memory_commitment(device_, memory, committed_memory_in_bytes);
}

bool VulkanDefaultAllocator::UpdateAllocInfo(ResourceData           allocator_resource_data,
                                             MemoryInfoType         memory_info_type,
                                             VkDeviceMemory         memory,
                                             VkDeviceSize           memory_offset,
                                             MemoryData             allocator_memory_data,
                                             VkMemoryPropertyFlags* bind_memory_property)
{
    if ((allocator_resource_data != 0) && (allocator_memory_data != 0))
    {
        auto resource_alloc_info              = reinterpret_cast<ResourceAllocInfo*>(allocator_resource_data);
        resource_alloc_info->memory_info_type = memory_info_type;

        switch (memory_info_type)
        {
            case MemoryInfoType::kBasic:
            {
                if (resource_alloc_info->bound_memory_infos.empty())
                {
                    resource_alloc_info->bound_memory_infos.resize(1);
                }
                resource_alloc_info->bound_memory_infos[0].memory = memory;
                resource_alloc_info->bound_memory_infos[0].offset = memory_offset;
                break;
            }
            case MemoryInfoType::kSparse:
            case MemoryInfoType::kVideoSession:
            {
                BoundMemoryInfo info{};
                info.memory = memory;
                info.offset = memory_offset;
                resource_alloc_info->bound_memory_infos.emplace_back(info);
                break;
            }
            default:
                return false;
        }

        auto memory_alloc_info  = reinterpret_cast<MemoryAllocInfo*>(allocator_memory_data);
        (*bind_memory_property) = memory_alloc_info->property_flags;

        return true;
    }
    return false;
}

VkResult VulkanDefaultAllocator::BindBufferMemory(VkBuffer               buffer,
                                                  VkDeviceMemory         memory,
                                                  VkDeviceSize           memory_offset,
                                                  ResourceData           allocator_buffer_data,
                                                  MemoryData             allocator_memory_data,
                                                  VkMemoryPropertyFlags* bind_memory_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (bind_memory_properties != nullptr)
    {
        result = functions_.bind_buffer_memory(device_, buffer, memory, memory_offset);

        if (result == VK_SUCCESS)
        {
            if (!UpdateAllocInfo(allocator_buffer_data,
                                 MemoryInfoType::kBasic,
                                 memory,
                                 memory_offset,
                                 allocator_memory_data,
                                 bind_memory_properties))
            {
                GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkBuffer object to a VkDeviceMemory object "
                                     "without allocator data");
            }
        }
    }

    return result;
}

VkResult VulkanDefaultAllocator::BindBufferMemory2(uint32_t                      bind_info_count,
                                                   const VkBindBufferMemoryInfo* bind_infos,
                                                   const ResourceData*           allocator_buffer_datas,
                                                   const MemoryData*             allocator_memory_datas,
                                                   VkMemoryPropertyFlags*        bind_memory_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if ((bind_infos != nullptr) && (allocator_buffer_datas != nullptr) && (allocator_memory_datas != nullptr) &&
        (bind_memory_properties != nullptr))
    {
        result = functions_.bind_buffer_memory2(device_, bind_info_count, bind_infos);

        if (result == VK_SUCCESS)
        {
            for (uint32_t i = 0; i < bind_info_count; ++i)
            {
                auto allocator_buffer_data = allocator_buffer_datas[i];
                auto allocator_memory_data = allocator_memory_datas[i];

                if (!UpdateAllocInfo(allocator_buffer_data,
                                     MemoryInfoType::kBasic,
                                     bind_infos[i].memory,
                                     bind_infos[i].memoryOffset,
                                     allocator_memory_data,
                                     &bind_memory_properties[i]))
                {
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkBuffer object to a VkDeviceMemory object "
                                         "without allocator data");
                }
            }
        }
    }

    return result;
}

VkResult VulkanDefaultAllocator::BindImageMemory(VkImage                image,
                                                 VkDeviceMemory         memory,
                                                 VkDeviceSize           memory_offset,
                                                 ResourceData           allocator_image_data,
                                                 MemoryData             allocator_memory_data,
                                                 VkMemoryPropertyFlags* bind_memory_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (bind_memory_properties != nullptr)
    {
        result = functions_.bind_image_memory(device_, image, memory, memory_offset);

        if (result == VK_SUCCESS)
        {
            if (!UpdateAllocInfo(allocator_image_data,
                                 MemoryInfoType::kBasic,
                                 memory,
                                 memory_offset,
                                 allocator_memory_data,
                                 bind_memory_properties))
            {
                GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkImage object to a VkDeviceMemory object "
                                     "without allocator data");
            }
        }
    }

    return result;
}

VkResult VulkanDefaultAllocator::BindImageMemory2(uint32_t                     bind_info_count,
                                                  const VkBindImageMemoryInfo* bind_infos,
                                                  const ResourceData*          allocator_image_datas,
                                                  const MemoryData*            allocator_memory_datas,
                                                  VkMemoryPropertyFlags*       bind_memory_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if ((bind_infos != nullptr) && (allocator_image_datas != nullptr) && (allocator_memory_datas != nullptr) &&
        (bind_memory_properties != nullptr))
    {
        result = functions_.bind_image_memory2(device_, bind_info_count, bind_infos);

        if (result == VK_SUCCESS)
        {
            for (uint32_t i = 0; i < bind_info_count; ++i)
            {
                auto allocator_image_data  = allocator_image_datas[i];
                auto allocator_memory_data = allocator_memory_datas[i];

                if (!UpdateAllocInfo(allocator_image_data,
                                     MemoryInfoType::kBasic,
                                     bind_infos[i].memory,
                                     bind_infos[i].memoryOffset,
                                     allocator_memory_data,
                                     &bind_memory_properties[i]))
                {
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkImage object to a VkDeviceMemory object "
                                         "without allocator data");
                }
            }
        }
    }

    return result;
}

VkResult VulkanDefaultAllocator::BindVideoSessionMemory(VkVideoSessionKHR                      video_session,
                                                        uint32_t                               bind_info_count,
                                                        const VkBindVideoSessionMemoryInfoKHR* bind_infos,
                                                        const ResourceData                     allocator_session_data,
                                                        const MemoryData*                      allocator_memory_datas,
                                                        VkMemoryPropertyFlags*                 bind_memory_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if ((bind_infos != nullptr) && (allocator_session_data != 0) && (allocator_memory_datas != nullptr) &&
        (bind_memory_properties != nullptr))
    {
        result = functions_.bind_video_session_memory(device_, video_session, bind_info_count, bind_infos);

        if (result == VK_SUCCESS)
        {
            for (uint32_t i = 0; i < bind_info_count; ++i)
            {
                auto allocator_memory_data = allocator_memory_datas[i];

                if (!UpdateAllocInfo(allocator_session_data,
                                     MemoryInfoType::kVideoSession,
                                     bind_infos[i].memory,
                                     bind_infos[i].memoryOffset,
                                     allocator_memory_data,
                                     &bind_memory_properties[i]))
                {
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkVideoSessionKHR object to a "
                                         "VkDeviceMemory object without allocator data");
                }
            }
        }
    }

    return result;
}

VkResult VulkanDefaultAllocator::MapMemory(VkDeviceMemory   memory,
                                           VkDeviceSize     offset,
                                           VkDeviceSize     size,
                                           VkMemoryMapFlags flags,
                                           void**           data,
                                           MemoryData       allocator_data)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (data != nullptr)
    {
        result = functions_.map_memory(device_, memory, offset, size, flags, data);

        if (result >= 0)
        {
            if (allocator_data != 0)
            {
                auto memory_alloc_info            = reinterpret_cast<MemoryAllocInfo*>(allocator_data);
                memory_alloc_info->mapped_pointer = static_cast<uint8_t*>(*data);
                memory_alloc_info->mapped_offset  = offset;
                memory_alloc_info->mapped_end     = GetMappedEnd(memory_alloc_info, offset, size);
            }
            else
            {
                GFXRECON_LOG_WARNING("VulkanDefaultAllocator mapping a VkDeviceMemory object without allocator data");
            }
        }
    }

    return result;
}

VkResult
VulkanDefaultAllocator::MapMemory2(const VkMemoryMapInfo* memory_map_info, void** data, MemoryData allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);

    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (data != nullptr)
    {
        result = functions_.map_memory2(device_, memory_map_info, data);

        if (result >= 0)
        {
            if (allocator_data != 0)
            {
                auto memory_alloc_info            = reinterpret_cast<MemoryAllocInfo*>(allocator_data);
                memory_alloc_info->mapped_pointer = static_cast<uint8_t*>(*data);
                memory_alloc_info->mapped_offset  = memory_map_info->offset;
                memory_alloc_info->mapped_end =
                    GetMappedEnd(memory_alloc_info, memory_map_info->offset, memory_map_info->size);
            }
            else
            {
                GFXRECON_LOG_WARNING("VulkanDefaultAllocator mapping a VkDeviceMemory object without allocator data");
            }
        }
    }

    return result;
}

void VulkanDefaultAllocator::UnmapMemory(VkDeviceMemory memory, MemoryData allocator_data)
{
    if (allocator_data != 0)
    {
        auto memory_alloc_info            = reinterpret_cast<MemoryAllocInfo*>(allocator_data);
        memory_alloc_info->mapped_pointer = nullptr;
        memory_alloc_info->mapped_offset  = 0;
        memory_alloc_info->mapped_end     = 0;
    }

    functions_.unmap_memory(device_, memory);
}

VkResult VulkanDefaultAllocator::UnmapMemory2(const VkMemoryUnmapInfo* memory_unmap_info, MemoryData allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);

    if (allocator_data != 0)
    {
        auto memory_alloc_info            = reinterpret_cast<MemoryAllocInfo*>(allocator_data);
        memory_alloc_info->mapped_pointer = nullptr;
        memory_alloc_info->mapped_offset  = 0;
        memory_alloc_info->mapped_end     = 0;
    }

    return functions_.unmap_memory2(device_, memory_unmap_info);
}

VkResult VulkanDefaultAllocator::FlushMappedMemoryRanges(uint32_t                   memory_range_count,
                                                         const VkMappedMemoryRange* memory_ranges,
                                                         const MemoryData*          allocator_datas)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_datas);
    return functions_.flush_memory_ranges(device_, memory_range_count, memory_ranges);
}

VkResult VulkanDefaultAllocator::InvalidateMappedMemoryRanges(uint32_t                   memory_range_count,
                                                              const VkMappedMemoryRange* memory_ranges,
                                                              const MemoryData*          allocator_datas)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_datas);
    return functions_.invalidate_memory_ranges(device_, memory_range_count, memory_ranges);
}

VkResult VulkanDefaultAllocator::SetDebugUtilsObjectNameEXT(VkDevice                       device,
                                                            VkDebugUtilsObjectNameInfoEXT* name_info,
                                                            uintptr_t                      allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);
    return functions_.set_debug_utils_object_name(device, name_info);
}

VkResult VulkanDefaultAllocator::SetDebugUtilsObjectTagEXT(VkDevice                      device,
                                                           VkDebugUtilsObjectTagInfoEXT* tag_info,
                                                           uintptr_t                     allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);
    return functions_.set_debug_utils_object_tag(device, tag_info);
}

VkResult VulkanDefaultAllocator::WriteMappedMemoryRange(MemoryData     allocator_data,
                                                        uint64_t       offset,
                                                        uint64_t       size,
                                                        const uint8_t* data)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (allocator_data != 0)
    {
        auto memory_alloc_info = reinterpret_cast<MemoryAllocInfo*>(allocator_data);

        if (memory_alloc_info->mapped_pointer != nullptr)
        {
            GFXRECON_CHECK_CONVERSION_DATA_LOSS(size_t, size);

            size_t copy_size = static_cast<size_t>(size);

            util::platform::MemoryCopy(memory_alloc_info->mapped_pointer + offset, copy_size, data, copy_size);

            // Make the write visible to the device
            if ((memory_alloc_info->property_flags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT) == 0)
            {
                result = FlushWrittenRange(memory_alloc_info, offset, size);
            }
            else
            {
                result = VK_SUCCESS;
            }
        }
        else
        {
            result = VK_ERROR_MEMORY_MAP_FAILED;
        }
    }

    return result;
}

VkDeviceSize
VulkanDefaultAllocator::GetMappedEnd(const MemoryAllocInfo* memory_alloc_info, VkDeviceSize offset, VkDeviceSize size)
{
    GFXRECON_ASSERT(memory_alloc_info != nullptr);

    // An allocation size of 0 is not known, thus the mapped range has no known end.
    const VkDeviceSize allocation_end = (memory_alloc_info->allocation_size != 0)
                                            ? memory_alloc_info->allocation_size
                                            : std::numeric_limits<VkDeviceSize>::max();

    if ((size == VK_WHOLE_SIZE) || (size > (allocation_end - std::min(offset, allocation_end))))
    {
        return allocation_end;
    }

    return offset + size;
}

VkResult
VulkanDefaultAllocator::FlushWrittenRange(const MemoryAllocInfo* memory_alloc_info, uint64_t offset, uint64_t size)
{
    GFXRECON_ASSERT(memory_alloc_info != nullptr);

    if (memory_alloc_info->memory == VK_NULL_HANDLE)
    {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    if (size == 0)
    {
        return VK_SUCCESS;
    }

    // Offset must be a multiple of nonCoherentAtomSize. The range must be in the mapped range, and its size must be a
    // multiple of nonCoherentAtomSize or reach the end of the allocation. nonCoherentAtomSize is not guaranteed to be
    // a power of two.
    const VkDeviceSize atom_size    = std::max<VkDeviceSize>(replay_non_coherent_atom_size_, 1);
    const VkDeviceSize mapped_begin = memory_alloc_info->mapped_offset;
    const VkDeviceSize mapped_end   = memory_alloc_info->mapped_end;

    VkDeviceSize start = mapped_begin + offset;
    VkDeviceSize end   = start + size;

    start -= start % atom_size;
    end = ((end + atom_size - 1) / atom_size) * atom_size;

    if (start < mapped_begin)
    {
        // The map offset is not a multiple of nonCoherentAtomSize, thus no valid range covers the first bytes of the
        // mapped range. Flush from the map offset, which is the nearest range.
        GFXRECON_LOG_WARNING_ONCE("Flushing a write to memory mapped at offset %" PRIu64
                                  ", which is not a multiple of nonCoherentAtomSize %" PRIu64,
                                  mapped_begin,
                                  atom_size);
        start = mapped_begin;
    }

    // VK_WHOLE_SIZE flushes to the end of the mapped range, which can be an end that is not a multiple of
    // nonCoherentAtomSize.
    const VkDeviceSize range_size = (end < mapped_end) ? (end - start) : VK_WHOLE_SIZE;

    const VkMappedMemoryRange range = {
        VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE, nullptr, memory_alloc_info->memory, start, range_size
    };

    // The flush has no block in the capture file.
    auto injected = device_table_.Open();
    return injected->FlushMappedMemoryRanges(device_, 1, &range);
}

void VulkanDefaultAllocator::ReportAllocateMemoryIncompatibility(const VkMemoryAllocateInfo* allocate_info)
{
    if ((allocate_info != nullptr) && (allocate_info->memoryTypeIndex >= replay_memory_properties_.memoryTypeCount))
    {
        GFXRECON_LOG_FATAL(
            "Memory allocation failed: specified memory type index exceeds number of available memory types.");

        if (!custom_error_string_.empty())
        {
            GFXRECON_LOG_FATAL("%s", custom_error_string_.c_str());
        }
    }
}

void VulkanDefaultAllocator::ReportBindBufferIncompatibility(VkBuffer     buffer,
                                                             ResourceData allocator_resource_data,
                                                             MemoryData   allocator_memory_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_resource_data);

    if (allocator_memory_data != 0)
    {
        auto injected = device_table_.Open();

        VkMemoryRequirements requirements;
        injected->GetBufferMemoryRequirements(device_, buffer, &requirements);
        ReportBindIncompatibility(&requirements, &allocator_memory_data, 1);
    }
}

void VulkanDefaultAllocator::ReportBindBuffer2Incompatibility(uint32_t                      bind_info_count,
                                                              const VkBindBufferMemoryInfo* bind_infos,
                                                              const ResourceData*           allocator_resource_datas,
                                                              const MemoryData*             allocator_memory_datas)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_resource_datas);

    if ((bind_infos != nullptr) && (allocator_memory_datas != nullptr))
    {
        auto injected = device_table_.Open();

        std::vector<VkMemoryRequirements> requirements(bind_info_count);

        for (uint32_t i = 0; i < bind_info_count; ++i)
        {
            injected->GetBufferMemoryRequirements(device_, bind_infos[i].buffer, &requirements[i]);
        }

        ReportBindIncompatibility(requirements.data(), allocator_memory_datas, bind_info_count);
    }
}

void VulkanDefaultAllocator::ReportBindImageIncompatibility(VkImage      image,
                                                            ResourceData allocator_resource_data,
                                                            MemoryData   allocator_memory_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_resource_data);

    if (allocator_memory_data != 0)
    {
        auto injected = device_table_.Open();

        VkMemoryRequirements requirements;
        injected->GetImageMemoryRequirements(device_, image, &requirements);
        ReportBindIncompatibility(&requirements, &allocator_memory_data, 1);
    }
}

void VulkanDefaultAllocator::ReportBindImage2Incompatibility(uint32_t                     bind_info_count,
                                                             const VkBindImageMemoryInfo* bind_infos,
                                                             const ResourceData*          allocator_resource_datas,
                                                             const MemoryData*            allocator_memory_datas)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_resource_datas);

    if ((bind_infos != nullptr) && (allocator_memory_datas != nullptr))
    {
        auto injected = device_table_.Open();

        std::vector<VkMemoryRequirements> requirements(bind_info_count);

        for (uint32_t i = 0; i < bind_info_count; ++i)
        {
            injected->GetImageMemoryRequirements(device_, bind_infos[i].image, &requirements[i]);
        }

        ReportBindIncompatibility(requirements.data(), allocator_memory_datas, bind_info_count);
    }
}

void VulkanDefaultAllocator::ReportBindVideoSessionIncompatibility(VkVideoSessionKHR video_session,
                                                                   uint32_t          bind_info_count,
                                                                   const VkBindVideoSessionMemoryInfoKHR* bind_infos,
                                                                   const ResourceData allocator_resource_data,
                                                                   const MemoryData*  allocator_memory_datas)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_resource_data);

    if ((bind_infos != nullptr) && (allocator_memory_datas != nullptr))
    {
        auto injected = device_table_.Open();

        uint32_t session_requirements_count = 0;
        injected->GetVideoSessionMemoryRequirementsKHR(device_, video_session, &session_requirements_count, nullptr);

        VkVideoSessionMemoryRequirementsKHR reqs = {};
        reqs.sType                               = VK_STRUCTURE_TYPE_VIDEO_SESSION_MEMORY_REQUIREMENTS_KHR;
        std::vector<VkVideoSessionMemoryRequirementsKHR> session_requirements(session_requirements_count, reqs);
        injected->GetVideoSessionMemoryRequirementsKHR(
            device_, video_session, &session_requirements_count, session_requirements.data());

        std::vector<VkMemoryRequirements> requirements;
        for (uint32_t i = 0; i < bind_info_count; ++i)
        {
            auto mem_index = bind_infos[i].memoryBindIndex;
            requirements.emplace_back(session_requirements[mem_index].memoryRequirements);
        }

        ReportBindIncompatibility(requirements.data(), allocator_memory_datas, bind_info_count);
    }
}

void VulkanDefaultAllocator::ReportBindAccelerationStructureMemoryNVIncompatibility(
    uint32_t                                       bind_info_count,
    const VkBindAccelerationStructureMemoryInfoNV* bind_infos,
    const ResourceData*                            allocator_acc_datas,
    const MemoryData*                              allocator_memory_datas)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_acc_datas);

    if ((bind_infos != nullptr) && (allocator_memory_datas != nullptr))
    {
        auto injected = device_table_.Open();

        std::vector<VkMemoryRequirements>     reqs(bind_info_count);
        std::vector<VkMemoryRequirements2KHR> reqs2(bind_info_count);

        VkAccelerationStructureMemoryRequirementsInfoNV acc_reqs_info{};
        acc_reqs_info.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_INFO_NV;

        for (uint32_t i = 0; i < bind_info_count; ++i)
        {
            acc_reqs_info.accelerationStructure = bind_infos[i].accelerationStructure;

            reqs2[i]       = {};
            reqs2[i].sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2;

            injected->GetAccelerationStructureMemoryRequirementsNV(device_, &acc_reqs_info, &reqs2[i]);

            reqs[i] = reqs2[i].memoryRequirements;
        }

        ReportBindIncompatibility(reqs.data(), allocator_memory_datas, bind_info_count);
    }
}

void VulkanDefaultAllocator::ReportQueueBindSparseIncompatibility(VkQueue                 queue,
                                                                  uint32_t                bind_info_count,
                                                                  const VkBindSparseInfo* bind_infos,
                                                                  VkFence                 fence,
                                                                  const ResourceData*     allocator_buf_datas,
                                                                  const MemoryData*       allocator_buf_mem_datas,
                                                                  const ResourceData*     allocator_img_op_datas,
                                                                  const MemoryData*       allocator_img_op_mem_datas,
                                                                  const ResourceData*     allocator_img_datas,
                                                                  const MemoryData*       allocator_img_mem_datas)
{
    uint32_t alc_buf_i    = 0;
    uint32_t alc_img_op_i = 0;
    uint32_t alc_img_i    = 0;

    uint32_t alc_buf_mem_i    = 0;
    uint32_t alc_img_op_mem_i = 0;
    uint32_t alc_img_mem_i    = 0;

    for (uint32_t i = 0; i < bind_info_count; ++i)
    {
        const auto* bind_info = &bind_infos[i];

        for (uint32_t buf_i = 0; buf_i < bind_info->bufferBindCount; ++buf_i)
        {
            for (uint32_t mem_i = 0; mem_i < bind_info->pBufferBinds[buf_i].bindCount; ++mem_i)
            {
                ReportBindBufferIncompatibility(bind_info->pBufferBinds[buf_i].buffer,
                                                allocator_buf_datas[alc_buf_i],
                                                allocator_buf_mem_datas[alc_buf_mem_i]);
                ++alc_buf_mem_i;
            }
            ++alc_buf_i;
        }

        for (uint32_t img_op_i = 0; img_op_i < bind_info->imageOpaqueBindCount; ++img_op_i)
        {
            for (uint32_t mem_i = 0; mem_i < bind_info->pImageOpaqueBinds[img_op_i].bindCount; ++mem_i)
            {
                ReportBindImageIncompatibility(bind_info->pImageOpaqueBinds[img_op_i].image,
                                               allocator_img_op_datas[alc_img_op_i],
                                               allocator_img_op_mem_datas[alc_img_op_mem_i]);
                ++alc_img_op_mem_i;
            }
            ++alc_img_op_i;
        }

        for (uint32_t img_i = 0; img_i < bind_info->imageBindCount; ++img_i)
        {
            for (uint32_t mem_i = 0; mem_i < bind_info->pImageBinds[img_i].bindCount; ++mem_i)
            {
                ReportBindImageIncompatibility(bind_info->pImageBinds[img_i].image,
                                               allocator_img_datas[alc_img_i],
                                               allocator_img_mem_datas[alc_img_mem_i]);
                ++alc_img_mem_i;
            }
            ++alc_img_i;
        }
    }
}

void VulkanDefaultAllocator::ReportBindIncompatibility(const VkMemoryRequirements* requirements,
                                                       const MemoryData*           allocator_memory_datas,
                                                       uint32_t                    resource_count)
{
    assert((requirements != nullptr) && (allocator_memory_datas != nullptr));

    for (uint32_t i = 0; i < resource_count; ++i)
    {
        auto allocator_memory_data = allocator_memory_datas[i];

        if (allocator_memory_data != 0)
        {
            auto     memory_alloc_info = reinterpret_cast<MemoryAllocInfo*>(allocator_memory_data);
            uint32_t memory_type_index = memory_alloc_info->memory_type_index;

            if ((requirements[i].memoryTypeBits & (1 << memory_type_index)) == 0)
            {
                GFXRECON_LOG_FATAL(
                    "Resource memory bind failed: resource is not compatible with the specified memory type.");

                if (!custom_error_string_.empty())
                {
                    GFXRECON_LOG_FATAL("%s", custom_error_string_.c_str());
                }

                break;
            }
        }
    }
}

VkResult VulkanDefaultAllocator::MapResourceMemoryDirectImpl(VkDeviceSize     size,
                                                             VkMemoryMapFlags flags,
                                                             void**           data,
                                                             ResourceData     allocator_data)
{
    VkResult result = VK_ERROR_MEMORY_MAP_FAILED;

    if (allocator_data != 0)
    {
        auto resource_alloc_info = reinterpret_cast<ResourceAllocInfo*>(allocator_data);

        if (!resource_alloc_info->bound_memory_infos.empty() &&
            resource_alloc_info->bound_memory_infos[0].memory != VK_NULL_HANDLE)
        {
            auto injected = device_table_.Open();
            result        = injected->MapMemory(device_,
                                         resource_alloc_info->bound_memory_infos[0].memory,
                                         resource_alloc_info->bound_memory_infos[0].offset,
                                         size,
                                         flags,
                                         data);
        }

        // TODO: Implement it when it's necessary.
        if (resource_alloc_info->bound_memory_infos.size() > 1)
        {
            switch (resource_alloc_info->memory_info_type)
            {
                case MemoryInfoType::kSparse:
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator::MapResourceMemoryDirect map only the first memory of "
                                         "sparse memories.");
                    break;
                case MemoryInfoType::kVideoSession:
                    GFXRECON_LOG_WARNING(
                        "VulkanDefaultAllocator::MapResourceMemoryDirect map only the first memory of VideoSession.");
                    break;
                default:
                    break;
            }
        }
    }

    return result;
}

void VulkanDefaultAllocator::UnmapResourceMemoryDirectImpl(ResourceData allocator_data)
{
    if (allocator_data != 0)
    {
        auto resource_alloc_info = reinterpret_cast<ResourceAllocInfo*>(allocator_data);

        if (!resource_alloc_info->bound_memory_infos.empty() &&
            resource_alloc_info->bound_memory_infos[0].memory != VK_NULL_HANDLE)
        {
            auto injected = device_table_.Open();
            injected->UnmapMemory(device_, resource_alloc_info->bound_memory_infos[0].memory);
        }

        // TODO: Implement it when it's necessary.
        if (resource_alloc_info->bound_memory_infos.size() > 1)
        {
            switch (resource_alloc_info->memory_info_type)
            {
                case MemoryInfoType::kSparse:
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator::UnmapResourceMemoryDirect unmap only the first "
                                         "memory of sparse memories.");
                    break;
                case MemoryInfoType::kVideoSession:
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator::UnmapResourceMemoryDirect unmap only the first "
                                         "memory of VideoSession.");
                    break;
                default:
                    break;
            }
        }
    }
}

VkResult VulkanDefaultAllocator::Allocate(const VkMemoryAllocateInfo*  allocate_info,
                                          const VkAllocationCallbacks* allocation_callbacks,
                                          format::HandleId             capture_id,
                                          VkDeviceMemory*              memory,
                                          MemoryData*                  allocator_data)
{
    assert((allocate_info != nullptr) && (allocator_data != nullptr));

    const auto* import_fd_info = graphics::vulkan_struct_get_pnext<VkImportMemoryFdInfoKHR>(allocate_info);

    VkResult result = VK_SUCCESS;
    if ((import_fd_info != nullptr) && (import_fd_info->handleType != 0))
    {
        result = AllocateImportedMemory(allocate_info, allocation_callbacks, memory);
    }
    else
    {
        result = functions_.allocate_memory(device_, allocate_info, allocation_callbacks, memory);
    }

    if (result >= 0)
    {
        assert(allocate_info->memoryTypeIndex < replay_memory_properties_.memoryTypeCount);

        auto memory_alloc_info               = new MemoryAllocInfo;
        memory_alloc_info->capture_id        = capture_id;
        memory_alloc_info->memory            = *memory;
        memory_alloc_info->allocation_size   = allocate_info->allocationSize;
        memory_alloc_info->memory_type_index = allocate_info->memoryTypeIndex;
        memory_alloc_info->property_flags =
            replay_memory_properties_.memoryTypes[allocate_info->memoryTypeIndex].propertyFlags;
        (*allocator_data) = reinterpret_cast<MemoryData>(memory_alloc_info);
    }

    return result;
}

VkResult VulkanDefaultAllocator::AllocateImportedMemory(const VkMemoryAllocateInfo*  allocate_info,
                                                        const VkAllocationCallbacks* allocation_callbacks,
                                                        VkDeviceMemory*              memory)
{
    VkMemoryAllocateInfo replay_allocate_info = *allocate_info;
    auto* import_fd_info = graphics::vulkan_struct_get_pnext<VkImportMemoryFdInfoKHR>(&replay_allocate_info);
    assert(import_fd_info != nullptr);

    VkDeviceMemory export_memory = VK_NULL_HANDLE;
    int            import_fd     = -1;
    VkResult       export_result = VK_SUCCESS;

    {
        auto injected = device_table_.Open();

        VkExportMemoryAllocateInfo export_info = { VK_STRUCTURE_TYPE_EXPORT_MEMORY_ALLOCATE_INFO };
        export_info.handleTypes                = import_fd_info->handleType;

        VkMemoryAllocateInfo export_allocate_info = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
        export_allocate_info.pNext                = &export_info;
        export_allocate_info.memoryTypeIndex      = replay_allocate_info.memoryTypeIndex;

        // Since external memory is commonly dedicated
        VkMemoryDedicatedAllocateInfo export_dedicated_info = { VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO };
        if (const auto* dedicated_info =
                graphics::vulkan_struct_get_pnext<VkMemoryDedicatedAllocateInfo>(&replay_allocate_info))
        {
            export_dedicated_info.image  = dedicated_info->image;
            export_dedicated_info.buffer = dedicated_info->buffer;
            export_dedicated_info.pNext  = &export_info;
            export_allocate_info.pNext   = &export_dedicated_info;

            // Choose the larger size.
            VkMemoryRequirements replay_requirements = {};
            if (dedicated_info->image != VK_NULL_HANDLE)
            {
                injected->GetImageMemoryRequirements(device_, dedicated_info->image, &replay_requirements);
            }
            else if (dedicated_info->buffer != VK_NULL_HANDLE)
            {
                injected->GetBufferMemoryRequirements(device_, dedicated_info->buffer, &replay_requirements);
            }

            if (replay_requirements.size > replay_allocate_info.allocationSize)
            {
                GFXRECON_LOG_DEBUG("Increasing imported dedicated allocation size from %" PRIu64 " to %" PRIu64
                                   " to match replay memory requirements.",
                                   replay_allocate_info.allocationSize,
                                   replay_requirements.size);
                replay_allocate_info.allocationSize = replay_requirements.size;
            }
        }

        // For VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT, the import must use the same allocationSize and
        // memoryTypeIndex as the exported allocation (VUID-VkMemoryAllocateInfo-allocationSize-01742).
        export_allocate_info.allocationSize = replay_allocate_info.allocationSize;

        export_result = injected->AllocateMemory(device_, &export_allocate_info, nullptr, &export_memory);

        if (export_result == VK_SUCCESS)
        {
            VkMemoryGetFdInfoKHR get_fd_info = { VK_STRUCTURE_TYPE_MEMORY_GET_FD_INFO_KHR };
            get_fd_info.memory               = export_memory;
            get_fd_info.handleType           = import_fd_info->handleType;

            export_result = injected->GetMemoryFdKHR(device_, &get_fd_info, &import_fd);
            if (export_result != VK_SUCCESS)
            {
                import_fd = -1;
            }
        }
    }

    VkResult result = VK_SUCCESS;
    if (export_result == VK_SUCCESS)
    {
        import_fd_info->fd = import_fd;

        result = functions_.allocate_memory(device_, &replay_allocate_info, allocation_callbacks, memory);
        if (result == VK_SUCCESS)
        {
            // A successful import transfers the ownership of the fd to the implementation.
            import_fd = -1;
        }
    }
    else
    {
        // Strip the external memory struct if we could not create a new FD
        GFXRECON_LOG_WARNING("Could not synthesize a replacement import FD for vkAllocateMemory (%s); stripping "
                             "VkImportMemoryFdInfoKHR and allocating non-external memory instead.",
                             util::ToString<VkResult>(export_result).c_str());

        graphics::vulkan_struct_remove_pnext<VkImportMemoryFdInfoKHR>(&replay_allocate_info);
        result = functions_.allocate_memory(device_, &replay_allocate_info, allocation_callbacks, memory);
    }

    // The imported memory holds its own reference to the payload.
    if (export_memory != VK_NULL_HANDLE)
    {
        auto injected = device_table_.Open();
        injected->FreeMemory(device_, export_memory, nullptr);
    }

    // On failure the import did not consume the fd, so close it to avoid a leak.
    if (import_fd >= 0)
    {
        util::platform::FileClose(import_fd);
    }

    return result;
}

VkResult
VulkanDefaultAllocator::CreateDataGraphPipelineSession(const VkDataGraphPipelineSessionCreateInfoARM* create_info,
                                                       const VkAllocationCallbacks*   allocation_callbacks,
                                                       format::HandleId               capture_id,
                                                       VkDataGraphPipelineSessionARM* data_graph_pipeline_session,
                                                       ResourceData*                  allocator_data)
{
    if (allocator_data != nullptr)
    {
        VkResult result = functions_.create_data_graph_pipeline_session(
            device_, create_info, allocation_callbacks, data_graph_pipeline_session);

        if (result >= 0)
        {
            auto resource_alloc_info        = new ResourceAllocInfo;
            resource_alloc_info->capture_id = capture_id;
            *allocator_data                 = reinterpret_cast<ResourceData>(resource_alloc_info);
        }
        return result;
    }
    return VK_ERROR_INITIALIZATION_FAILED;
}

void VulkanDefaultAllocator::DestroyDataGraphPipelineSession(VkDataGraphPipelineSessionARM data_graph_pipeline_session,
                                                             const VkAllocationCallbacks*  allocation_callbacks,
                                                             ResourceData                  allocator_data)
{
    if (allocator_data != 0)
    {
        auto resource_alloc_info = reinterpret_cast<ResourceAllocInfo*>(allocator_data);
        delete resource_alloc_info;
    }
    functions_.destroy_data_graph_pipeline_session(device_, data_graph_pipeline_session, allocation_callbacks);
}

VkResult VulkanDefaultAllocator::CreateTensor(const VkTensorCreateInfoARM* create_info,
                                              const VkAllocationCallbacks* allocation_callbacks,
                                              format::HandleId             capture_id,
                                              VkTensorARM*                 tensor,
                                              ResourceData*                allocator_data)
{
    if (allocator_data != nullptr)
    {
        VkResult result = functions_.create_tensor(device_, create_info, allocation_callbacks, tensor);

        if (result >= 0)
        {
            auto resource_alloc_info        = new ResourceAllocInfo;
            resource_alloc_info->capture_id = capture_id;
            *allocator_data                 = reinterpret_cast<ResourceData>(resource_alloc_info);
        }
        return result;
    }
    return VK_ERROR_INITIALIZATION_FAILED;
}

void VulkanDefaultAllocator::DestroyTensor(VkTensorARM                  tensor,
                                           const VkAllocationCallbacks* allocation_callbacks,
                                           ResourceData                 allocator_data)
{
    if (allocator_data != 0)
    {
        auto resource_alloc_info = reinterpret_cast<ResourceAllocInfo*>(allocator_data);
        delete resource_alloc_info;
    }
    functions_.destroy_tensor(device_, tensor, allocation_callbacks);
}

VkResult VulkanDefaultAllocator::BindDataGraphPipelineSessionMemory(
    uint32_t                                           bind_info_count,
    const VkBindDataGraphPipelineSessionMemoryInfoARM* bind_infos,
    const ResourceData*                                allocator_session_datas,
    const MemoryData*                                  allocator_memory_datas,
    VkMemoryPropertyFlags*                             bind_memory_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;
    if ((bind_infos != nullptr) && (allocator_session_datas != nullptr) && (allocator_memory_datas != nullptr) &&
        (bind_memory_properties != nullptr))
    {
        result = functions_.bind_data_graph_pipeline_session_memory(device_, bind_info_count, bind_infos);
        if (result == VK_SUCCESS)
        {
            for (uint32_t i = 0; i < bind_info_count; ++i)
            {
                if (!UpdateAllocInfo(allocator_session_datas[i],
                                     MemoryInfoType::kBasic,
                                     bind_infos[i].memory,
                                     bind_infos[i].memoryOffset,
                                     allocator_memory_datas[i],
                                     &bind_memory_properties[i]))
                {
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkDataGraphPipelineSessionARM object to a "
                                         "VkDeviceMemory object without allocator data");
                }
            }
        }
    }
    return result;
}

VkResult VulkanDefaultAllocator::BindTensorMemory(uint32_t                         bind_info_count,
                                                  const VkBindTensorMemoryInfoARM* bind_infos,
                                                  const ResourceData*              allocator_tensor_datas,
                                                  const MemoryData*                allocator_memory_datas,
                                                  VkMemoryPropertyFlags*           bind_memory_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;
    if ((bind_infos != nullptr) && (allocator_tensor_datas != nullptr) && (allocator_memory_datas != nullptr) &&
        (bind_memory_properties != nullptr))
    {
        result = functions_.bind_tensor_memory(device_, bind_info_count, bind_infos);
        if (result == VK_SUCCESS)
        {
            for (uint32_t i = 0; i < bind_info_count; ++i)
            {
                if (!UpdateAllocInfo(allocator_tensor_datas[i],
                                     MemoryInfoType::kBasic,
                                     bind_infos[i].memory,
                                     bind_infos[i].memoryOffset,
                                     allocator_memory_datas[i],
                                     &bind_memory_properties[i]))
                {
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkTensorARM object to a VkDeviceMemory "
                                         "object without allocator data");
                }
            }
        }
    }
    return result;
}

void VulkanDefaultAllocator::GetTensorMemoryRequirementsARM(
    VkTensorMemoryRequirementsInfoARM* tensor_memory_requirements,
    VkMemoryRequirements2*             memory_requirements,
    ResourceData                       allocator_data)
{
    functions_.get_tensor_memory_requirements(device_, tensor_memory_requirements, memory_requirements);
}

void VulkanDefaultAllocator::SetDeviceMemoryPriority(VkDeviceMemory memory, float priority, MemoryData allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);
    functions_.set_device_memory_priority(device_, memory, priority);
}

VkResult
VulkanDefaultAllocator::GetMemoryRemoteAddressNV(const VkMemoryGetRemoteAddressInfoNV* memory_get_remote_address_info,
                                                 VkRemoteAddressNV*                    address,
                                                 MemoryData                            allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);
    return functions_.get_memory_remote_address_nv(device_, memory_get_remote_address_info, address);
}

VkResult VulkanDefaultAllocator::CreateAccelerationStructureNV(const VkAccelerationStructureCreateInfoNV* create_info,
                                                               const VkAllocationCallbacks* allocation_callbacks,
                                                               format::HandleId             capture_id,
                                                               VkAccelerationStructureNV*   acc_str,
                                                               ResourceData*                allocator_data)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if (allocator_data != nullptr)
    {
        auto resource_alloc_info         = new ResourceAllocInfo;
        resource_alloc_info->object_type = VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_NV;
        resource_alloc_info->capture_id  = capture_id;
        (*allocator_data)                = reinterpret_cast<ResourceData>(resource_alloc_info);

        result = functions_.create_acceleration_structure_nv(device_, create_info, allocation_callbacks, acc_str);
    }

    return result;
}

void VulkanDefaultAllocator::DestroyAccelerationStructureNV(VkAccelerationStructureNV    acc_str,
                                                            const VkAllocationCallbacks* allocation_callbacks,
                                                            ResourceData                 allocator_data)
{
    if (allocator_data != 0)
    {
        auto resource_alloc_info = reinterpret_cast<ResourceAllocInfo*>(allocator_data);
        delete resource_alloc_info;
    }

    functions_.destroy_acceleration_structure_nv(device_, acc_str, allocation_callbacks);
}

void VulkanDefaultAllocator::GetAccelerationStructureMemoryRequirementsNV(
    const VkAccelerationStructureMemoryRequirementsInfoNV* info,
    VkMemoryRequirements2KHR*                              memory_requirements,
    ResourceData                                           allocator_data)
{
    functions_.get_acceleration_structure_memory_requirements_nv(device_, info, memory_requirements);
}

VkResult
VulkanDefaultAllocator::BindAccelerationStructureMemoryNV(uint32_t bind_info_count,
                                                          const VkBindAccelerationStructureMemoryInfoNV* bind_infos,
                                                          const ResourceData*    allocator_acc_datas,
                                                          const MemoryData*      allocator_memory_datas,
                                                          VkMemoryPropertyFlags* bind_memory_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if ((bind_infos != nullptr) && (allocator_acc_datas != nullptr) && (allocator_memory_datas != nullptr) &&
        (bind_memory_properties != nullptr))
    {
        result = functions_.bind_acceleration_structure_memory_nv(device_, bind_info_count, bind_infos);

        if (result == VK_SUCCESS)
        {
            for (uint32_t i = 0; i < bind_info_count; ++i)
            {
                auto allocator_acc_data    = allocator_acc_datas[i];
                auto allocator_memory_data = allocator_memory_datas[i];

                if (!UpdateAllocInfo(allocator_acc_data,
                                     MemoryInfoType::kBasic,
                                     bind_infos[i].memory,
                                     bind_infos[i].memoryOffset,
                                     allocator_memory_data,
                                     &bind_memory_properties[i]))
                {
                    GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkAccelerationStructureNV object to a "
                                         "VkDeviceMemory object without allocator data");
                }
            }
        }
    }

    return result;
}

VkResult
VulkanDefaultAllocator::GetMemoryFd(const VkMemoryGetFdInfoKHR* get_fd_info, int* pFd, MemoryData allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);
    return functions_.get_memory_fd(device_, get_fd_info, pFd);
}

VkResult VulkanDefaultAllocator::QueueBindSparse(VkQueue                 queue,
                                                 uint32_t                bind_info_count,
                                                 const VkBindSparseInfo* bind_infos,
                                                 VkFence                 fence,
                                                 ResourceData*           allocator_buf_datas,
                                                 const MemoryData*       allocator_buf_mem_datas,
                                                 VkMemoryPropertyFlags*  bind_buf_mem_properties,
                                                 ResourceData*           allocator_img_op_datas,
                                                 const MemoryData*       allocator_img_op_mem_datas,
                                                 VkMemoryPropertyFlags*  bind_img_op_mem_properties,
                                                 ResourceData*           allocator_img_datas,
                                                 const MemoryData*       allocator_img_mem_datas,
                                                 VkMemoryPropertyFlags*  bind_img_mem_properties)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    if ((bind_infos != nullptr) || (bind_info_count == 0))
    {
        result = functions_.queue_bind_sparse(queue, bind_info_count, bind_infos, fence);

        if (result == VK_SUCCESS)
        {
            uint32_t alc_buf_i    = 0;
            uint32_t alc_img_op_i = 0;
            uint32_t alc_img_i    = 0;

            uint32_t alc_buf_mem_i    = 0;
            uint32_t alc_img_op_mem_i = 0;
            uint32_t alc_img_mem_i    = 0;

            for (uint32_t i = 0; i < bind_info_count; ++i)
            {
                const auto* bind_info = &bind_infos[i];

                for (uint32_t buf_i = 0; buf_i < bind_info->bufferBindCount; ++buf_i)
                {
                    auto bind         = bind_info->pBufferBinds[buf_i];
                    auto alc_buf_data = allocator_buf_datas[alc_buf_i];

                    for (uint32_t mem_i = 0; mem_i < bind.bindCount; ++mem_i)
                    {
                        auto alc_buf_mem_data = allocator_buf_mem_datas[alc_buf_mem_i];

                        if (bind.pBinds[mem_i].memory != VK_NULL_HANDLE &&
                            !UpdateAllocInfo(alc_buf_data,
                                             MemoryInfoType::kSparse,
                                             bind.pBinds[mem_i].memory,
                                             bind.pBinds[mem_i].memoryOffset,
                                             alc_buf_mem_data,
                                             &bind_buf_mem_properties[alc_buf_mem_i]))
                        {
                            GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkBuffer object to a "
                                                 "VkDeviceMemory object on QueueBindSparse without allocator data");
                        }
                        ++alc_buf_mem_i;
                    }
                    ++alc_buf_i;
                }

                for (uint32_t img_op_i = 0; img_op_i < bind_info->imageOpaqueBindCount; ++img_op_i)
                {
                    auto bind            = bind_info->pImageOpaqueBinds[img_op_i];
                    auto alc_img_op_data = allocator_img_op_datas[alc_img_op_i];

                    for (uint32_t mem_i = 0; mem_i < bind.bindCount; ++mem_i)
                    {
                        auto alc_img_op_mem_data = allocator_img_op_mem_datas[alc_img_op_mem_i];

                        if (bind.pBinds[mem_i].memory != VK_NULL_HANDLE &&
                            !UpdateAllocInfo(alc_img_op_data,
                                             MemoryInfoType::kSparse,
                                             bind.pBinds[mem_i].memory,
                                             bind.pBinds[mem_i].memoryOffset,
                                             alc_img_op_mem_data,
                                             &bind_img_op_mem_properties[alc_img_op_mem_i]))
                        {
                            GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a opaque VkImage object to a "
                                                 "VkDeviceMemory object on QueueBindSparse without allocator data");
                        }
                        ++alc_img_op_mem_i;
                    }
                    ++alc_img_op_i;
                }

                for (uint32_t img_i = 0; img_i < bind_info->imageBindCount; ++img_i)
                {
                    auto bind         = bind_info->pImageBinds[img_i];
                    auto alc_img_data = allocator_img_datas[alc_img_i];

                    for (uint32_t mem_i = 0; mem_i < bind.bindCount; ++mem_i)
                    {
                        auto alc_img_mem_data = allocator_img_mem_datas[alc_img_mem_i];

                        if (bind.pBinds[mem_i].memory != VK_NULL_HANDLE &&
                            !UpdateAllocInfo(alc_img_data,
                                             MemoryInfoType::kSparse,
                                             bind.pBinds[mem_i].memory,
                                             bind.pBinds[mem_i].memoryOffset,
                                             alc_img_mem_data,
                                             &bind_img_mem_properties[alc_img_mem_i]))
                        {
                            GFXRECON_LOG_WARNING("VulkanDefaultAllocator binding a VkImage object to a "
                                                 "VkDeviceMemory object on QueueBindSparse without allocator data");
                        }
                        ++alc_img_mem_i;
                    }
                    ++alc_img_i;
                }
            }
        }
    }
    return result;
}

uint64_t VulkanDefaultAllocator::GetDeviceMemoryOpaqueCaptureAddress(const VkDeviceMemoryOpaqueCaptureAddressInfo* info,
                                                                     MemoryData allocator_data)
{
    GFXRECON_UNREFERENCED_PARAMETER(allocator_data);
    return functions_.get_device_memory_opaque_capture_address(device_, info);
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
