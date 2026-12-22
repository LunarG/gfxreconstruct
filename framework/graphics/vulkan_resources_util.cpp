/*
** Copyright (c) 2023 LunarG, Inc.
** Copyright (c) 2024 Advanced Micro Devices, Inc. All rights reserved.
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

#include "generated/generated_vulkan_dispatch_table.h"
#include "graphics/vulkan_injected_calls.h"
#include "graphics/vulkan_struct_get_pnext.h"
#include "util/to_string.h"
#include "vulkan_util.h"
#include "Vulkan-Utility-Libraries/vk_format_utils.h"
#include "generated/generated_vulkan_enum_to_string.h"
#include "util/logging.h"
#include "vulkan/vulkan_core.h"

#include <cstdint>
#include <cmath>
#include <chrono>

#include "vulkan_resources_util.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(graphics)

template <typename RegionCopy>
static VkDeviceSize GetBufferSizeFromCopyImage(const RegionCopy& region, uint32_t array_layers, VkFormat format);

// The four fields GetBufferSizeFromCopyImage reads.  The size of a tightly
// packed region needs nothing else, thus it does not need a copy struct of the
// host image copy, which says a host image copy happens when none does.
struct TightCopyRegion
{
    uint32_t                 memoryRowLength{ 0 };
    uint32_t                 memoryImageHeight{ 0 };
    VkImageSubresourceLayers imageSubresource{};
    VkExtent3D               imageExtent{};
};

static constexpr bool IsMemoryCoherent(VkMemoryPropertyFlags property_flags)
{
    return ((property_flags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT) == VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
}

void GetFormatAspects(VkFormat format, std::vector<VkImageAspectFlagBits>* aspects, bool* combined_depth_stencil)
{
    GFXRECON_ASSERT(aspects != nullptr);

    bool combined = false;

    switch (format)
    {
        case VK_FORMAT_D16_UNORM_S8_UINT:
        case VK_FORMAT_D24_UNORM_S8_UINT:
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
            aspects->push_back(VK_IMAGE_ASPECT_DEPTH_BIT);
            aspects->push_back(VK_IMAGE_ASPECT_STENCIL_BIT);
            combined = true;
            break;
        case VK_FORMAT_D16_UNORM:
        case VK_FORMAT_X8_D24_UNORM_PACK32:
        case VK_FORMAT_D32_SFLOAT:
            aspects->push_back(VK_IMAGE_ASPECT_DEPTH_BIT);
            break;
        case VK_FORMAT_S8_UINT:
            aspects->push_back(VK_IMAGE_ASPECT_STENCIL_BIT);
            break;
        case VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM:
        case VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM:
        case VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM:
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16:
        case VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM:
        case VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM:
        case VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM:
            aspects->push_back(VK_IMAGE_ASPECT_PLANE_0_BIT);
            aspects->push_back(VK_IMAGE_ASPECT_PLANE_1_BIT);
            aspects->push_back(VK_IMAGE_ASPECT_PLANE_2_BIT);
            break;
        case VK_FORMAT_G8_B8R8_2PLANE_420_UNORM:
        case VK_FORMAT_G8_B8R8_2PLANE_422_UNORM:
        case VK_FORMAT_G8_B8R8_2PLANE_444_UNORM_EXT:
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16_EXT:
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16_EXT:
        case VK_FORMAT_G16_B16R16_2PLANE_420_UNORM:
        case VK_FORMAT_G16_B16R16_2PLANE_422_UNORM:
        case VK_FORMAT_G16_B16R16_2PLANE_444_UNORM_EXT:
            aspects->push_back(VK_IMAGE_ASPECT_PLANE_0_BIT);
            aspects->push_back(VK_IMAGE_ASPECT_PLANE_1_BIT);
            break;
        default:
            aspects->push_back(VK_IMAGE_ASPECT_COLOR_BIT);
            break;
    }

    if (combined_depth_stencil != nullptr)
    {
        *combined_depth_stencil = combined;
    }
}

void AspectFlagsToFlagBits(VkImageAspectFlags aspect_mask, std::vector<VkImageAspectFlagBits>& aspects)
{
    if ((aspect_mask & VK_IMAGE_ASPECT_COLOR_BIT) == VK_IMAGE_ASPECT_COLOR_BIT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_COLOR_BIT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_DEPTH_BIT) == VK_IMAGE_ASPECT_DEPTH_BIT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_DEPTH_BIT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_STENCIL_BIT) == VK_IMAGE_ASPECT_STENCIL_BIT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_STENCIL_BIT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_METADATA_BIT) == VK_IMAGE_ASPECT_METADATA_BIT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_METADATA_BIT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_PLANE_0_BIT) == VK_IMAGE_ASPECT_PLANE_0_BIT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_PLANE_0_BIT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_PLANE_1_BIT) == VK_IMAGE_ASPECT_PLANE_1_BIT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_PLANE_1_BIT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_PLANE_2_BIT) == VK_IMAGE_ASPECT_PLANE_2_BIT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_PLANE_2_BIT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT) == VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT) == VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT) == VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_MEMORY_PLANE_3_BIT_EXT) == VK_IMAGE_ASPECT_MEMORY_PLANE_3_BIT_EXT)
    {
        aspects.push_back(VK_IMAGE_ASPECT_MEMORY_PLANE_3_BIT_EXT);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_PLANE_0_BIT_KHR) == VK_IMAGE_ASPECT_PLANE_0_BIT_KHR)
    {
        aspects.push_back(VK_IMAGE_ASPECT_PLANE_0_BIT_KHR);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_PLANE_1_BIT_KHR) == VK_IMAGE_ASPECT_PLANE_1_BIT_KHR)
    {
        aspects.push_back(VK_IMAGE_ASPECT_PLANE_1_BIT_KHR);
    }

    if ((aspect_mask & VK_IMAGE_ASPECT_PLANE_2_BIT_KHR) == VK_IMAGE_ASPECT_PLANE_2_BIT_KHR)
    {
        aspects.push_back(VK_IMAGE_ASPECT_PLANE_2_BIT_KHR);
    }
}

VkImageAspectFlags GetFormatAspects(VkFormat format)
{
    VkImageAspectFlags aspects = VK_IMAGE_ASPECT_NONE;

    switch (format)
    {
        case VK_FORMAT_D16_UNORM_S8_UINT:
        case VK_FORMAT_D24_UNORM_S8_UINT:
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
            aspects = VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
            break;
        case VK_FORMAT_D16_UNORM:
        case VK_FORMAT_X8_D24_UNORM_PACK32:
        case VK_FORMAT_D32_SFLOAT:
            aspects = VK_IMAGE_ASPECT_DEPTH_BIT;
            break;
        case VK_FORMAT_S8_UINT:
            aspects = VK_IMAGE_ASPECT_STENCIL_BIT;
            break;
        case VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM:
        case VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM:
        case VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM:
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16:
        case VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM:
        case VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM:
        case VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM:
            aspects = VK_IMAGE_ASPECT_PLANE_0_BIT | VK_IMAGE_ASPECT_PLANE_1_BIT | VK_IMAGE_ASPECT_PLANE_2_BIT;
            break;
        case VK_FORMAT_G8_B8R8_2PLANE_420_UNORM:
        case VK_FORMAT_G8_B8R8_2PLANE_422_UNORM:
        case VK_FORMAT_G8_B8R8_2PLANE_444_UNORM_EXT:
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16_EXT:
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16_EXT:
        case VK_FORMAT_G16_B16R16_2PLANE_420_UNORM:
        case VK_FORMAT_G16_B16R16_2PLANE_422_UNORM:
        case VK_FORMAT_G16_B16R16_2PLANE_444_UNORM_EXT:
            aspects = VK_IMAGE_ASPECT_PLANE_0_BIT | VK_IMAGE_ASPECT_PLANE_1_BIT;
            break;
        default:
            aspects = VK_IMAGE_ASPECT_COLOR_BIT;
            break;
    }

    return aspects;
}

VkFormat GetImageAspectFormat(VkFormat format, VkImageAspectFlagBits aspect)
{
    switch (format)
    {
        // Per-aspect compatible formats as defined by the VkBufferImageCopy documentation.
        case VK_FORMAT_D16_UNORM_S8_UINT:
            if (aspect == VK_IMAGE_ASPECT_DEPTH_BIT)
            {
                return VK_FORMAT_D16_UNORM;
            }
            else
            {
                GFXRECON_ASSERT(aspect == VK_IMAGE_ASPECT_STENCIL_BIT);
                return VK_FORMAT_S8_UINT;
            }
        case VK_FORMAT_D24_UNORM_S8_UINT:
            if (aspect == VK_IMAGE_ASPECT_DEPTH_BIT)
            {
                // Effectively the same format (D24 texels packed into a 32-bit word).
                return VK_FORMAT_D24_UNORM_S8_UINT;
            }
            else
            {
                GFXRECON_ASSERT(aspect == VK_IMAGE_ASPECT_STENCIL_BIT);
                return VK_FORMAT_S8_UINT;
            }
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
            if (aspect == VK_IMAGE_ASPECT_DEPTH_BIT)
            {
                return VK_FORMAT_D32_SFLOAT;
            }
            else
            {
                GFXRECON_ASSERT(aspect == VK_IMAGE_ASPECT_STENCIL_BIT);
                return VK_FORMAT_S8_UINT;
            }
        // Per-aspect/plane compatible formats as defined by the "Plane Format Compatibility Table" from the
        // Vulkan specification.
        case VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM:
        case VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM:
        case VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM:
            // All planes share the same format.
            return VK_FORMAT_R8_UNORM;
        case VK_FORMAT_G8_B8R8_2PLANE_420_UNORM:
        case VK_FORMAT_G8_B8R8_2PLANE_422_UNORM:
        case VK_FORMAT_G8_B8R8_2PLANE_444_UNORM_EXT:
            if (aspect == VK_IMAGE_ASPECT_PLANE_0_BIT)
            {
                return VK_FORMAT_R8_UNORM;
            }
            else
            {
                GFXRECON_ASSERT(aspect == VK_IMAGE_ASPECT_PLANE_1_BIT);
                return VK_FORMAT_R8G8_UNORM;
            }
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16:
            // All planes share the same format.
            return VK_FORMAT_R10X6_UNORM_PACK16;
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16_EXT:
            if (aspect == VK_IMAGE_ASPECT_PLANE_0_BIT)
            {
                return VK_FORMAT_R10X6_UNORM_PACK16;
            }
            else
            {
                GFXRECON_ASSERT(aspect == VK_IMAGE_ASPECT_PLANE_1_BIT);
                return VK_FORMAT_R10X6G10X6_UNORM_2PACK16;
            }
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16:
            // All planes share the same format.
            return VK_FORMAT_R12X4_UNORM_PACK16;
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16:
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16_EXT:
            if (aspect == VK_IMAGE_ASPECT_PLANE_0_BIT)
            {
                return VK_FORMAT_R12X4_UNORM_PACK16;
            }
            else
            {
                GFXRECON_ASSERT(aspect == VK_IMAGE_ASPECT_PLANE_1_BIT);
                return VK_FORMAT_R12X4G12X4_UNORM_2PACK16;
            }
        case VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM:
        case VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM:
        case VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM:
            // All planes share the same format.
            return VK_FORMAT_R16_UNORM;
        case VK_FORMAT_G16_B16R16_2PLANE_420_UNORM:
        case VK_FORMAT_G16_B16R16_2PLANE_422_UNORM:
        case VK_FORMAT_G16_B16R16_2PLANE_444_UNORM_EXT:
            if (aspect == VK_IMAGE_ASPECT_PLANE_0_BIT)
            {
                return VK_FORMAT_R16_UNORM;
            }
            else
            {
                GFXRECON_ASSERT(aspect == VK_IMAGE_ASPECT_PLANE_1_BIT);
                return VK_FORMAT_R16G16_UNORM;
            }
        default:
            GFXRECON_ASSERT((aspect == VK_IMAGE_ASPECT_COLOR_BIT) || (aspect == VK_IMAGE_ASPECT_DEPTH_BIT) ||
                            (aspect == VK_IMAGE_ASPECT_STENCIL_BIT));
            return format;
    }
}

bool FindMemoryTypeIndex(const VkPhysicalDeviceMemoryProperties& memory_properties,
                         uint32_t                                memory_type_bits,
                         VkMemoryPropertyFlags                   desired_flags,
                         uint32_t*                               found_index,
                         VkMemoryPropertyFlags*                  found_flags)
{
    bool found = false;

    GFXRECON_ASSERT(memory_properties.memoryTypeCount > 0);

    for (uint32_t i = 0; i < memory_properties.memoryTypeCount; ++i)
    {
        if ((memory_type_bits & (1 << i)) &&
            ((memory_properties.memoryTypes[i].propertyFlags & desired_flags) == desired_flags))
        {
            found = true;

            if (found_index != nullptr)
            {
                (*found_index) = i;
            }

            if (found_flags != nullptr)
            {
                (*found_flags) = memory_properties.memoryTypes[i].propertyFlags;
            }

            break;
        }
    }

    return found;
}

bool FindTensorStagingMemoryTypeIndex(const VkPhysicalDeviceMemoryProperties& memory_properties,
                                      uint32_t                                memory_type_bits,
                                      uint32_t*                               found_index,
                                      VkMemoryPropertyFlags*                  found_flags)
{
    constexpr VkMemoryPropertyFlags kHostVisibleCached =
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT;
    constexpr VkMemoryPropertyFlags kHostVisibleCoherent =
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

    return FindMemoryTypeIndex(memory_properties, memory_type_bits, kHostVisibleCached, found_index, found_flags) ||
           FindMemoryTypeIndex(memory_properties, memory_type_bits, kHostVisibleCoherent, found_index, found_flags) ||
           FindMemoryTypeIndex(
               memory_properties, memory_type_bits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT, found_index, found_flags);
}

bool TensorFormatHasFeatures(const VkTensorFormatPropertiesARM& tensor_properties,
                             VkTensorTilingARM                  tiling,
                             VkFormatFeatureFlags2              required_features)
{
    VkFormatFeatureFlags2 available_features = 0;
    switch (tiling)
    {
        case VK_TENSOR_TILING_OPTIMAL_ARM:
            available_features = tensor_properties.optimalTilingTensorFeatures;
            break;
        case VK_TENSOR_TILING_LINEAR_ARM:
            available_features = tensor_properties.linearTilingTensorFeatures;
            break;
        default:
            return false;
    }

    return (required_features != 0) && ((available_features & required_features) == required_features);
}

bool TensorFormatSupportsFeatures(const VulkanInstanceTable*    instance_table,
                                  VkPhysicalDevice              physical_device,
                                  const VkTensorDescriptionARM* description,
                                  VkFormatFeatureFlags2         required_features)
{
    if ((instance_table == nullptr) || (physical_device == VK_NULL_HANDLE) || (description == nullptr))
    {
        return false;
    }

    VkTensorFormatPropertiesARM tensor_properties = { VK_STRUCTURE_TYPE_TENSOR_FORMAT_PROPERTIES_ARM };
    VkFormatProperties2         format_properties = { VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2, &tensor_properties };
    instance_table->GetPhysicalDeviceFormatProperties2(physical_device, description->format, &format_properties);

    return TensorFormatHasFeatures(tensor_properties, description->tiling, required_features);
}

// Get the info on target image format. The function returns true if the target format
// is supported, and returns texel size and other info to the corresponding pointer if the
// pointer is not nullptr and the image format is supported.
//
// VkFormat format,
//         The target image format for which the function will return its related info.
//
// VkDeviceSize *texel_size,
//         The texel size of target image format.
//
// bool *is_texel_block_size,
//         For the target format, if the texel size is the size for texel rectangle block.
//
// uint16_t *block_width_pointer,
//         If *is_texel_block_size is true, the width of texel rectangle.
//
// uint16_t *block_height_pointer
//         If *is_texel_block_size is true, the height of texel rectangle.
//
bool GetImageTexelSize(VkFormat      format,
                       VkDeviceSize* texel_size_ptr,
                       bool*         is_texel_block_format_ptr,
                       uint16_t*     block_width_ptr,
                       uint16_t*     block_height_ptr)
{
    if (vkuFormatPlaneCount(format) > 1)
    {
        // multi-planar format is not supported.
        GFXRECON_LOG_WARNING_ONCE("The multi-planar format is not supported for the function GetImageTexelSize!");
        return false;
    }
    else
    {
        const struct VKU_FORMAT_INFO format_info = vkuGetFormatInfo(format);

        if (is_texel_block_format_ptr)
        {
            *is_texel_block_format_ptr = false;
        }

        if (format_info.texels_per_block > 1)
        {
            if (is_texel_block_format_ptr)
            {
                *is_texel_block_format_ptr = true;
            }
        }

        if (texel_size_ptr != nullptr)
        {
            *texel_size_ptr = format_info.texel_block_size;
        }

        if (block_width_ptr != nullptr)
        {
            *block_width_ptr = static_cast<uint16_t>(format_info.block_extent.width);
        }

        if (block_height_ptr != nullptr)
        {
            *block_height_ptr = static_cast<uint16_t>(format_info.block_extent.height);
        }

        return true;
    }
}

// The function gets texel coordinates for a specific location within subresource data range. There are the following
// two cases for the location within subresource data range (The image must be a linear tiling image.):
//
//     1. The location points to a valid image texel. For this case, the coordinate (x,y,z,layer) of this texel will
//        be returned to the corresponding pointer, pointer_offset_in_texel_or_padding will return the offset which is
//        relative to the start of the texel data. For example, assume the texel size is 32 bytes for the image format,
//        if the pointer_offset_in_texel_or_padding return value 6, it means the input parameter
//        offset_to_subresource_data_start points to the texel and at the location within the texel data where the
//        offset is 6 (relative to the start of the 32 bytes texel data). pointer_padding_location will return false.
//        pointer_current_row_left_size returns the size from this location to the end of this row (only texel of this
//        row be calculated, it doesn't include any padding after valid texel data).
//
//     2. The location points to invalid image data which should be padding area within the subresource data range. For
//        this case, the texel coordinates point to the texel of which its texel data is just before the location.
//        pointer_padding_location will return true. pointer_offset_in_texel_or_padding will return the offset which is
//        relative to the start of the padding range.
//
// VkImageType imageType, uint32_t arrayLayers, VkFormat format, VkExtent3D &extent,
//     Image type, format, array layers and extent from the image create info.
//
// const VkSubresourceLayout &subresource_layout,
//     Target subresource layout info, offset_to_subresource_data_start must be in the subresource data range.
//
// VkDeviceSize offset_to_subresource_data_start
//     the location in the subresource for which the function get the corresponding coordinates.
//
// bool *pointer_texel_rectangle_block_coordinates,
//     If true, it indicate the returned coordinate (x ,y) unit is texel rectangle block.
//
// uint32_t *pointer_x, uint32_t *pointer_y, uint32_t *pointer_z, uint32_t *pointer_layer,
//     point to the returned coordinates for location offset_to_subresource_data_start.
//
// VkDeviceSize *pointer_offset_in_texel_or_padding, bool *pointer_padding_location,
//     If returned *pointer_padding_location is false, pointer_offset_in_texel_or_padding point to the returned offset
//     in target texel.
//
// VkDeviceSize *pointer_current_row_remaining_size
//     The remaining size which is the size of the range from offset_to_subresource_data_start to the row end.
//
bool GetTexelCoordinatesFromOffset(VkImageType                imageType,
                                   uint32_t                   arrayLayers,
                                   VkFormat                   format,
                                   const VkExtent3D&          extent,
                                   const VkSubresourceLayout& subresource_layout,
                                   VkDeviceSize               offset_to_subresource_data_start,
                                   bool*                      texel_rectangle_block_coordinates_ptr,
                                   uint32_t*                  x_ptr,
                                   uint32_t*                  y_ptr,
                                   uint32_t*                  z_ptr,
                                   uint32_t*                  layer_ptr,
                                   VkDeviceSize*              offset_in_texel_or_padding_ptr,
                                   bool*                      padding_location_ptr,
                                   VkDeviceSize*              current_row_remaining_size_ptr)
{
    bool         is_texel_block_size = false;
    VkDeviceSize texel_size;
    uint16_t     block_width = 0, block_height = 0;

    if (GetImageTexelSize(format, &texel_size, &is_texel_block_size, &block_width, &block_height))
    {
        // The image format is not supported
        return false;
    }

    bool         padding_location = false;
    uint32_t     x, y, z, layer;
    VkDeviceSize offset_in_texel_or_padding, current_row_remaining_size = 0;
    VkDeviceSize current_offset = offset_to_subresource_data_start;

    if ((arrayLayers > 1) && (subresource_layout.arrayPitch != 0))
    {
        layer          = static_cast<uint32_t>(current_offset / subresource_layout.arrayPitch);
        current_offset = current_offset % subresource_layout.arrayPitch;
        if (layer >= arrayLayers)
        {
            // offset_to_subresource_data_start is beyond the range of subresource data.
            return false;
        }
    }
    else
    {
        // Doc states the value of arrayPitch is undefined for images that were not created as arrays.
        layer = 0;
    }

    switch (imageType)
    {
        case VK_IMAGE_TYPE_3D:
            GFXRECON_ASSERT((extent.depth > 0) && (extent.height > 0) && (extent.width > 0));
            GFXRECON_ASSERT((subresource_layout.depthPitch > 0) && (subresource_layout.rowPitch > 0));

            z = static_cast<uint32_t>(current_offset / subresource_layout.depthPitch);

            if (z >= extent.depth)
            {
                // offset_to_subresource_data_start is beyond the range of subresource data. Because current
                // Vulkan specification doesn't allow VK_IMAGE_TYPE_3D for array image, so no next array layer
                // exist;
                return false;
            }
            else
            {
                current_offset = current_offset % subresource_layout.depthPitch;

                y = static_cast<uint32_t>(current_offset / subresource_layout.rowPitch);

                current_offset = current_offset % subresource_layout.rowPitch;

                x = static_cast<uint32_t>(current_offset / texel_size);
                if (x >= extent.width)
                {
                    x                          = extent.width - 1;
                    offset_in_texel_or_padding = current_offset - static_cast<VkDeviceSize>(extent.width) * texel_size;
                    padding_location           = true;
                    current_row_remaining_size = 0;
                }
                else
                {
                    offset_in_texel_or_padding = current_offset % texel_size;
                    current_row_remaining_size = (extent.width - x) * texel_size - offset_in_texel_or_padding;
                }
            }

            break;

        case VK_IMAGE_TYPE_2D:
            GFXRECON_ASSERT((extent.height > 0) && (extent.width > 0));
            GFXRECON_ASSERT(subresource_layout.rowPitch > 0);

            z = 0; // Doc states depthPitch is defined only for 3D images.

            y              = static_cast<uint32_t>(current_offset / subresource_layout.rowPitch);
            current_offset = current_offset % subresource_layout.rowPitch;

            x = static_cast<uint32_t>(current_offset / texel_size);

            if (x >= extent.width)
            {
                x                          = extent.width - 1;
                offset_in_texel_or_padding = current_offset - static_cast<VkDeviceSize>(extent.width) * texel_size;
                padding_location           = true;
                current_row_remaining_size = 0;
            }
            else
            {
                offset_in_texel_or_padding = current_offset % texel_size;
                current_row_remaining_size = (extent.width - x) * texel_size - offset_in_texel_or_padding;
            }

            break;

        case VK_IMAGE_TYPE_1D:
            GFXRECON_ASSERT((extent.width > 0));
            z = 0;
            y = 0;

            x = static_cast<uint32_t>(current_offset / texel_size);

            if (x >= extent.width)
            {
                x                          = extent.width - 1;
                offset_in_texel_or_padding = current_offset - static_cast<VkDeviceSize>(extent.width) * texel_size;
                padding_location           = true;
                current_row_remaining_size = 0;
            }
            else
            {
                offset_in_texel_or_padding = current_offset % texel_size;
                current_row_remaining_size = (extent.width - x) * texel_size - offset_in_texel_or_padding;
            }

            break;

        default:
            return false;
            break;
    }

    if (x_ptr != nullptr)
    {
        *x_ptr = x;
    }

    if (y_ptr != nullptr)
    {
        *y_ptr = y;
    }

    if (z_ptr != nullptr)
    {
        *z_ptr = z;
    }

    if (layer_ptr != nullptr)
    {
        *layer_ptr = layer;
    }

    if (texel_rectangle_block_coordinates_ptr != nullptr)
    {
        *texel_rectangle_block_coordinates_ptr = is_texel_block_size;
    }

    if (offset_in_texel_or_padding_ptr != nullptr)
    {
        *offset_in_texel_or_padding_ptr = offset_in_texel_or_padding;
    }

    if (padding_location_ptr != nullptr)
    {
        *padding_location_ptr = padding_location;
    }

    if (current_row_remaining_size_ptr != nullptr)
    {
        *current_row_remaining_size_ptr = current_row_remaining_size;
    }

    return true;
}

// Get the offset which is relative to the start of subresource data for a location (pointed by texel
// coordinates and related values) within the subresource. The image must be a linear tiling image.
//
// VkImageType imageType, uint32_t arrayLayers, VkFormat format, VkExtent3D &extent
//     Image type, format, array layers and extent from the image create info.
//
// const VkSubresourceLayout &subresource_layout
//     Target subresource layout info.
//
// bool *pointer_compressed_texel_block_coordinates
//     If true, it indicates the coordinate (x ,y) unit is a compressed texel block otherwise it's texel coordinate.
//
// uint32_t x, y, z, layer
//     The coordinates to specify the target location in subresource data.
//
// VkDeviceSize offset_in_texel_or_padding, bool padding_location,
//     If padding_location is false, offset_in_texel_or_padding is the offset in texel, otherwise, it is the
//     offset from the target location to the start of the padding range.
//
// VkDeviceSize offset_to_subresource_data_start
//     the offset which corresponds to the target location.
//
bool GetOffsetFromTexelCoordinates(VkImageType         imageType,
                                   uint32_t            arrayLayers,
                                   VkFormat            format,
                                   const VkExtent3D&   extent,
                                   VkSubresourceLayout subresource_layout,
                                   bool                compressed_texel_block_coordinates,
                                   uint32_t            x,
                                   uint32_t            y,
                                   uint32_t            z,
                                   uint32_t            layer,
                                   VkDeviceSize        offset_in_texel_or_padding,
                                   bool                padding_location,
                                   VkDeviceSize*       offset_to_subresource_data_start)
{
    VkDeviceSize texel_size = 0;
    bool         is_texel_block_size;
    uint16_t     block_width, block_height;
    bool         is_format_supportted =
        GetImageTexelSize(format, &texel_size, &is_texel_block_size, &block_width, &block_height);

    if (!is_format_supportted)
    {
        return false;
    }

    if (arrayLayers <= 1)
    {
        // Doc states that the value of arrayPitch is undefined for images that were not created as arrays.
        subresource_layout.arrayPitch = 0;
    }

    if (imageType != VK_IMAGE_TYPE_3D)
    {
        // Doc states depthPitch is defined only for 3D images.
        subresource_layout.depthPitch = 0;
    }

    if (is_texel_block_size && (!compressed_texel_block_coordinates))
    {
        // If the image format is compressed format and the input coordinates (x, y, z) is not compressed texel block
        // coordinates, proceed the following convertion.
        x = x / block_width;
        y = y / block_height;
    }

    VkDeviceSize offset = layer * subresource_layout.arrayPitch + z * subresource_layout.depthPitch +
                          y * subresource_layout.rowPitch + static_cast<VkDeviceSize>(x) * texel_size;

    if (padding_location)
    {
        offset += offset_in_texel_or_padding + texel_size;
    }
    else
    {
        offset += offset_in_texel_or_padding;
    }

    if (offset_to_subresource_data_start != nullptr)
    {
        *offset_to_subresource_data_start = offset;
    }

    return is_format_supportted;
}

// Get texel coordinates for next row. The input or output coordinates are texel coordinates.
// The image must be a linear tiling image and the meaning of next row in the following handling is
// defined by the subresource layout. For example, assume the image is 2d array image,
// for the last row in a image in the array, the next row will be the first row of next image in the array.
//
// VkImageType imageType, uint32_t arrayLayers, VkFormat format, VkExtent3D &extent
//     Image type, format, array layers and extent from the image create info.
//
// uint32_t& y, z, layer
//     The coordinates to specify the target location in subresource data, the function gets the next
//     row of the target location and also returns the corresponding next row coordinates to y, z,
//     layer.
//
bool NextRowTexelCoordinates(VkImageType       imageType,
                             uint32_t          arrayLayers,
                             VkFormat          format,
                             const VkExtent3D& extent,
                             uint32_t&         y,
                             uint32_t&         z,
                             uint32_t&         layer)
{
    VkDeviceSize texel_size = 0;
    bool         is_texel_block_size;
    uint16_t     block_width, block_height;
    bool         is_format_supportted =
        GetImageTexelSize(format, &texel_size, &is_texel_block_size, &block_width, &block_height);

    if (!is_format_supportted)
    {
        return false;
    }

    bool result = false;

    switch (imageType)
    {
        case VK_IMAGE_TYPE_1D:

            if ((arrayLayers > 1) && ((layer + 1) < arrayLayers))
            {
                y      = 0;
                z      = 0;
                result = true;
                layer++;
            }
            break;

        case VK_IMAGE_TYPE_2D:

            if ((y + 1) < extent.height)
            {
                y++;
                result = true;
            }
            else if ((arrayLayers > 1) && ((layer + 1) < arrayLayers))
            {
                y = 0;
                layer++;
                result = true;
            }

            break;

        case VK_IMAGE_TYPE_3D:

            if ((y + 1) < extent.height)
            {
                y++;
                result = true;
            }
            else if ((z + 1) < extent.depth)
            {
                y = 0;
                z++;
                result = true;
            }
            else
            {
                // If target app and driver implementation strictly follow Vulkan Doc, arrayLayers must be one
                // for VK_IMAGE_TYPE_3D image.
                if ((layer + 1) < arrayLayers)
                {
                    GFXRECON_LOG_WARNING_ONCE("arrayLayers in create info for the VK_IMAGE_TYPE_3D image used by "
                                              "target application is not one, "
                                              "the case is not strictly following Vulkan doc!");
                    y = 0;
                    z = 0;
                    layer++;
                    result = true;
                }
            }
            break;

        default:
            return false;
            break;
    }

    return result;
}

VulkanResourcesUtil::VulkanResourcesUtil(VkDevice                                device,
                                         VkPhysicalDevice                        physical_device,
                                         const graphics::VulkanDeviceTable&      device_table,
                                         const graphics::VulkanInstanceTable&    instance_table,
                                         const VulkanDevicePropertyFeatureInfo&  physical_device_features_info,
                                         const VulkanDeviceVersionExtensionInfo& device_version_extension_info,
                                         const VulkanQueueFamilyFlags&           queue_family_flags,
                                         const std::optional<VkPhysicalDeviceMemoryProperties>& memory_properties,
                                         QueueLockFn                                            queue_lock_fn) :
    VulkanResourcesUtil(device,
                        physical_device,
                        graphics::VulkanInjectedDeviceCalls(&device_table),
                        instance_table,
                        physical_device_features_info,
                        device_version_extension_info,
                        queue_family_flags,
                        memory_properties,
                        std::move(queue_lock_fn))
{}

VulkanResourcesUtil::VulkanResourcesUtil(VkDevice                                device,
                                         VkPhysicalDevice                        physical_device,
                                         const VulkanInjectedDeviceCalls&        injected_device_calls,
                                         const graphics::VulkanInstanceTable&    instance_table,
                                         const VulkanDevicePropertyFeatureInfo&  physical_device_features_info,
                                         const VulkanDeviceVersionExtensionInfo& device_version_extension_info,
                                         const VulkanQueueFamilyFlags&           queue_family_flags,
                                         const std::optional<VkPhysicalDeviceMemoryProperties>& memory_properties,
                                         QueueLockFn                                            queue_lock_fn) :
    device_(device),
    device_table_(injected_device_calls), physical_device_(physical_device), instance_table_(instance_table),
    memory_properties_(memory_properties), physical_device_features_info_(physical_device_features_info),
    device_version_extension_info_(device_version_extension_info), queue_lock_fn_(std::move(queue_lock_fn)),
    queue_family_flags_(queue_family_flags)

{
    GFXRECON_ASSERT(device != VK_NULL_HANDLE);
    GFXRECON_ASSERT(device_table_.IsValid());
    GFXRECON_ASSERT(!memory_properties || memory_properties->memoryHeapCount <= VK_MAX_MEMORY_HEAPS);
    GFXRECON_ASSERT(!memory_properties || memory_properties->memoryTypeCount <= VK_MAX_MEMORY_TYPES);

    // Buffer and tensor reads only record copies, which a graphics, compute or transfer family can execute.
    transfer_queue_family_index_ = FindTransferQueueFamilyIndex(queue_family_flags);

    // Image reads go to a graphics family. Resolves and blits are graphics-only commands and so are copies of depth
    // and stencil aspects, and a graphics family puts no restrictions on the regions and buffer offsets of a copy.
    image_queue_family_index_ = FindGraphicsQueueFamilyIndex(queue_family_flags);

    if (image_queue_family_index_ == VK_QUEUE_FAMILY_IGNORED)
    {
        // Only plain copies of color images are possible without a graphics family. A compute family is preferred
        // for them, because a transfer-only family can restrict the copy regions (minImageTransferGranularity) and
        // requires buffer offsets that are a multiple of 4.
        image_queue_family_index_ = FindComputeQueueFamilyIndex(queue_family_flags);
        if (image_queue_family_index_ == VK_QUEUE_FAMILY_IGNORED)
        {
            image_queue_family_index_ = transfer_queue_family_index_;
        }
    }

    auto injected                   = device_table_.Open();
    set_debug_utils_object_name_fn_ = reinterpret_cast<PFN_vkSetDebugUtilsObjectNameEXT>(
        injected->GetDeviceProcAddr(device_, "vkSetDebugUtilsObjectNameEXT"));
}

VulkanResourcesUtil::~VulkanResourcesUtil()
{
    auto injected = device_table_.Open();

    DestroyStagingBuffer();
    DestroyStagingTensor();
    DestroyStagingTensorMemory();

    for (const auto& [queue_family_index, command_asset] : command_asset_map_)
    {
        if (command_asset.command_buffer != VK_NULL_HANDLE)
        {
            GFXRECON_ASSERT(command_asset.command_pool != VK_NULL_HANDLE);
            injected->FreeCommandBuffers(device_, command_asset.command_pool, 1, &command_asset.command_buffer);
        }

        if (command_asset.command_pool != VK_NULL_HANDLE)
        {
            injected->DestroyCommandPool(device_, command_asset.command_pool, nullptr);
        }
    }
}

uint64_t VulkanResourcesUtil::GetImageResourceSizesOptimal(VkFormat               format,
                                                           const VkExtent3D&      extent,
                                                           uint32_t               mip_levels,
                                                           uint32_t               array_layers,
                                                           VkImageTiling          tiling,
                                                           VkImageAspectFlagBits  aspect,
                                                           std::vector<uint64_t>* subresource_offsets,
                                                           std::vector<uint64_t>* subresource_sizes)
{
    // Vulkan requires each VkBufferImageCopy::bufferOffset to satisfy format/aspect alignment.
    // Keep one shared alignment value here so all per-subresource offset math follows the same rule.
    const VkDeviceSize copy_alignment = GetBufferImageCopyOffsetAlignment(format, aspect);

    // Check whether the format is supported
    VkFormatProperties format_properties;
    instance_table_.GetPhysicalDeviceFormatProperties(physical_device_, format, &format_properties);
    if ((tiling == VK_IMAGE_TILING_OPTIMAL && format_properties.optimalTilingFeatures == VkFormatFeatureFlags(0)) ||
        (tiling == VK_IMAGE_TILING_LINEAR && format_properties.linearTilingFeatures == VkFormatFeatureFlags(0)))
    {
        GFXRECON_LOG_ERROR("Format %s is not supported by the implementation",
                           util::ToString<VkFormat>(format).c_str());
        return 0;
    }

    if (subresource_sizes != nullptr)
    {
        subresource_sizes->clear();
    }

    if (subresource_offsets != nullptr)
    {
        subresource_offsets->clear();
    }

    uint64_t resource_size   = 0;
    uint32_t subresource_idx = 0;

    for (uint32_t m = 0; m < mip_levels; ++m)
    {
        // Compute exact bytes copied for one tightly-packed region.
        TightCopyRegion copy_region{};
        copy_region.memoryRowLength                 = 0;
        copy_region.memoryImageHeight               = 0;
        copy_region.imageExtent                     = graphics::ScaleToMipLevel(extent, m);
        copy_region.imageSubresource.aspectMask     = aspect;
        copy_region.imageSubresource.baseArrayLayer = 0;
        copy_region.imageSubresource.layerCount     = array_layers;

        const uint64_t tight_copy_size = GetBufferSizeFromCopyImage(copy_region, array_layers, format);

        // Apply Vulkan alignment per subresource region offset.
        resource_size = AlignBufferOffset(resource_size, copy_alignment);

        if (subresource_offsets != nullptr)
        {
            subresource_offsets->push_back(resource_size);
        }

        uint64_t   size_for_output     = tight_copy_size;
        const bool is_last_subresource = (subresource_idx + 1 == mip_levels);
        if (!is_last_subresource)
        {
            const uint64_t next_offset = AlignBufferOffset(resource_size + tight_copy_size, copy_alignment);
            size_for_output            = next_offset - resource_size;
        }

        if (subresource_sizes != nullptr)
        {
            subresource_sizes->push_back(size_for_output);
        }

        resource_size += size_for_output;
        ++subresource_idx;
    }

    return resource_size;
}

uint64_t VulkanResourcesUtil::GetImageSubresourceSizesDumpResources(VkFormat               format,
                                                                    VkImageType            type,
                                                                    const VkExtent3D&      extent,
                                                                    uint32_t               mip_levels,
                                                                    uint32_t               array_layers,
                                                                    VkImageAspectFlagBits  aspect,
                                                                    std::vector<uint64_t>& subresource_offsets,
                                                                    std::vector<uint64_t>& subresource_sizes)
{
    // Calculate linear size for CmdCopyImageToBuffer output (bufferRowLength=0).
    // GetImageMemoryRequirements returns optimal size which can differ on mobile GPUs.
    const VkFormat aspect_format = GetImageAspectFormat(format, aspect);
    VkDeviceSize   texel_size    = 0;
    bool           is_texel_block_size;
    uint16_t       block_width, block_height;

    if (!GetImageTexelSize(aspect_format, &texel_size, &is_texel_block_size, &block_width, &block_height))
    {
        GFXRECON_LOG_ERROR("Format %s is not supported", util::ToString<VkFormat>(aspect_format).c_str());
        return 0;
    }

    const bool is_3d = type == VK_IMAGE_TYPE_3D;
    uint32_t   total_subresources;
    if (is_3d)
    {
        total_subresources = 0;
        for (uint32_t m = 0; m < mip_levels; ++m)
        {
            total_subresources += std::max(1u, extent.depth >> m);
        }
    }
    else
    {
        total_subresources = mip_levels * array_layers;
    }

    subresource_sizes.resize(total_subresources);
    subresource_offsets.resize(total_subresources);

    uint64_t resource_size = 0;
    uint32_t sub           = 0;
    for (uint32_t m = 0; m < mip_levels; ++m)
    {
        VkExtent3D mip_extent = graphics::ScaleToMipLevel(extent, m);

        if (is_texel_block_size)
        {
            mip_extent.width  = (mip_extent.width + block_width - 1) / block_width;
            mip_extent.height = (mip_extent.height + block_height - 1) / block_height;
        }

        const VkDeviceSize mip_size = texel_size * mip_extent.width * mip_extent.height;

        for (uint32_t z = 0; z < (is_3d ? mip_extent.depth : array_layers); ++z)
        {
            subresource_sizes[sub]   = mip_size;
            subresource_offsets[sub] = resource_size;

            ++sub;
            resource_size += mip_size;
        }
    }
    GFXRECON_ASSERT(total_subresources == sub);

    return resource_size;
}

VulkanResourcesUtil::SubresourceLocation VulkanResourcesUtil::GetImageLayerLocationOptimal(VkFormat          format,
                                                                                           const VkExtent3D& extent,
                                                                                           uint32_t          mip_levels,
                                                                                           uint32_t      array_layers,
                                                                                           VkImageTiling tiling,
                                                                                           VkImageAspectFlagBits aspect,
                                                                                           uint32_t              level,
                                                                                           uint32_t              layer)
{
    SubresourceLocation location;

    if ((level >= mip_levels) || (layer >= array_layers))
    {
        GFXRECON_LOG_ERROR("%s: level %u and layer %u are not both inside an image of %u levels and %u layers",
                           __func__,
                           level,
                           layer,
                           mip_levels,
                           array_layers);
        return location;
    }

    std::vector<uint64_t> subresource_offsets;
    if (GetImageResourceSizesOptimal(
            format, extent, mip_levels, array_layers, tiling, aspect, &subresource_offsets, nullptr) == 0)
    {
        return location;
    }
    GFXRECON_ASSERT(subresource_offsets.size() == mip_levels);

    // A copy of more than one layer puts the layers of a level next to each other, each of them the
    // size of one tightly packed layer.
    TightCopyRegion copy_region{};
    copy_region.memoryRowLength                 = 0;
    copy_region.memoryImageHeight               = 0;
    copy_region.imageExtent                     = graphics::ScaleToMipLevel(extent, level);
    copy_region.imageSubresource.aspectMask     = aspect;
    copy_region.imageSubresource.baseArrayLayer = 0;
    copy_region.imageSubresource.layerCount     = 1;

    location.size   = GetBufferSizeFromCopyImage(copy_region, 1, format);
    location.offset = subresource_offsets[level] + (layer * location.size);

    return location;
}

std::span<const uint8_t> VulkanResourcesUtil::GetImageLayerData(std::span<const uint8_t> resource_data,
                                                                VkFormat                 format,
                                                                const VkExtent3D&        extent,
                                                                uint32_t                 mip_levels,
                                                                uint32_t                 array_layers,
                                                                VkImageTiling            tiling,
                                                                VkImageAspectFlagBits    aspect,
                                                                uint32_t                 level,
                                                                uint32_t                 layer)
{
    const SubresourceLocation location =
        GetImageLayerLocationOptimal(format, extent, mip_levels, array_layers, tiling, aspect, level, layer);

    if ((location.size == 0) || ((location.offset + location.size) > resource_data.size()))
    {
        GFXRECON_LOG_ERROR("%s: level %u and layer %u are not inside %zu bytes of image data",
                           __func__,
                           level,
                           layer,
                           resource_data.size());
        return {};
    }

    return resource_data.subspan(location.offset, location.size);
}

VkResult VulkanResourcesUtil::AllocateStagingMemory(const VkMemoryRequirements& requirements, StagingMemoryContext& ctx)
{
    GFXRECON_ASSERT(memory_properties_);

    uint32_t memory_type_index = std::numeric_limits<uint32_t>::max();
    bool     found             = FindMemoryTypeIndex(*memory_properties_,
                                     requirements.memoryTypeBits,
                                     VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT,
                                     &memory_type_index,
                                     &ctx.memory_property_flags);
    if (!found)
    {
        // HOST_CACHED not available, fall back to COHERENT
        found = FindMemoryTypeIndex(*memory_properties_,
                                    requirements.memoryTypeBits,
                                    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                                    &memory_type_index,
                                    &ctx.memory_property_flags);
    }

    if (!found)
    {
        GFXRECON_LOG_ERROR("Failed to find a memory type with host-visible and host-cached or coherent "
                           "properties for resource memory snapshot");
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    VkMemoryAllocateInfo alloc_info = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    alloc_info.allocationSize       = requirements.size;
    alloc_info.memoryTypeIndex      = memory_type_index;

    auto     injected     = device_table_.Open();
    VkResult result       = injected->AllocateMemory(device_, &alloc_info, nullptr, &ctx.memory);
    ctx.memory_type_index = memory_type_index;
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to allocate staging memory for resource memory snapshot");
    }
    return result;
}

VkResult VulkanResourcesUtil::MapStagingMemory(StagingMemoryContext& ctx)
{
    if (ctx.mapped_ptr != nullptr)
    {
        return VK_SUCCESS;
    }

    auto     injected = device_table_.Open();
    VkResult result   = injected->MapMemory(device_, ctx.memory, 0, VK_WHOLE_SIZE, 0, &ctx.mapped_ptr);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to map staging memory");
    }
    return result;
}

void VulkanResourcesUtil::UnmapStagingMemory(StagingMemoryContext& ctx)
{
    if (ctx.mapped_ptr != nullptr)
    {
        auto injected = device_table_.Open();
        injected->UnmapMemory(device_, ctx.memory);
        ctx.mapped_ptr = nullptr;
    }
}

void VulkanResourcesUtil::InvalidateStagingMemory(const StagingMemoryContext& ctx)
{
    if (!IsMemoryCoherent(ctx.memory_property_flags))
    {
        auto injected = device_table_.Open();
        GFXRECON_ASSERT(ctx.mapped_ptr != nullptr);
        const VkMappedMemoryRange range{ VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE, nullptr, ctx.memory, 0, ctx.size };
        injected->InvalidateMappedMemoryRanges(device_, 1, &range);
    }
}

VkResult VulkanResourcesUtil::CreateStagingBuffer(VkDeviceSize size)
{
    GFXRECON_ASSERT(size > 0);

    if (staging_buffer_.buffer != VK_NULL_HANDLE)
    {
        if (staging_buffer_.mem.size < size)
        {
            DestroyStagingBuffer();
        }
        else
        {
            return VK_SUCCESS;
        }
    }

    GFXRECON_ASSERT(staging_buffer_.buffer == VK_NULL_HANDLE && staging_buffer_.mem.size == 0);

    VkBufferCreateInfo create_info    = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
    create_info.size                  = size;
    create_info.usage                 = VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    create_info.sharingMode           = VK_SHARING_MODE_EXCLUSIVE;
    create_info.queueFamilyIndexCount = 0;
    create_info.pQueueFamilyIndices   = nullptr;

    auto     injected = device_table_.Open();
    VkResult result   = injected->CreateBuffer(device_, &create_info, nullptr, &staging_buffer_.buffer);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to create staging buffer for resource memory snapshot");
        return result;
    }

    VkMemoryRequirements memory_requirements;
    injected->GetBufferMemoryRequirements(device_, staging_buffer_.buffer, &memory_requirements);

    result = AllocateStagingMemory(memory_requirements, staging_buffer_.mem);
    if (result != VK_SUCCESS)
    {
        injected->DestroyBuffer(device_, staging_buffer_.buffer, nullptr);
        staging_buffer_.buffer = VK_NULL_HANDLE;
        return result;
    }

    injected->BindBufferMemory(device_, staging_buffer_.buffer, staging_buffer_.mem.memory, 0);
    staging_buffer_.mem.size = size;

    if (set_debug_utils_object_name_fn_ != nullptr)
    {
        VkDebugUtilsObjectNameInfoEXT object_name_info = {};
        object_name_info.sType                         = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
        object_name_info.objectType                    = VK_OBJECT_TYPE_BUFFER;
        object_name_info.objectHandle                  = VK_HANDLE_TO_UINT64(staging_buffer_.buffer);
        object_name_info.pObjectName                   = "VulkanResourcesUtil internal staging-buffer";
        set_debug_utils_object_name_fn_(device_, &object_name_info);
    }

    return VK_SUCCESS;
}

void VulkanResourcesUtil::DestroyStagingBuffer()
{
    UnmapStagingMemory(staging_buffer_.mem);

    auto injected = device_table_.Open();
    if (staging_buffer_.buffer != VK_NULL_HANDLE)
    {
        injected->DestroyBuffer(device_, staging_buffer_.buffer, nullptr);
        staging_buffer_.buffer = VK_NULL_HANDLE;
    }

    if (staging_buffer_.mem.memory != VK_NULL_HANDLE)
    {
        injected->FreeMemory(device_, staging_buffer_.mem.memory, nullptr);
    }

    staging_buffer_.mem = StagingMemoryContext{};
}

VkResult VulkanResourcesUtil::CreateStagingTensor(const VkTensorDescriptionARM* desc)
{
    DestroyStagingTensor();

    VkTensorCreateInfoARM info = { VK_STRUCTURE_TYPE_TENSOR_CREATE_INFO_ARM };
    info.pDescription          = desc;
    info.sharingMode           = VK_SHARING_MODE_EXCLUSIVE;
    info.queueFamilyIndexCount = 0;
    info.pQueueFamilyIndices   = nullptr;

    auto     injected = device_table_.Open();
    VkResult result   = injected->CreateTensorARM(device_, &info, nullptr, &staging_tensor_.tensor);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to create staging tensor for resource memory snapshot");
        return result;
    }

    VkTensorMemoryRequirementsInfoARM mem_req_info = { VK_STRUCTURE_TYPE_TENSOR_MEMORY_REQUIREMENTS_INFO_ARM };
    mem_req_info.tensor                            = staging_tensor_.tensor;
    VkMemoryRequirements2 mem_req2                 = { VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2 };
    injected->GetTensorMemoryRequirementsARM(device_, &mem_req_info, &mem_req2);

    const bool memory_type_is_compatible =
        (staging_tensor_.mem.memory_type_index < VK_MAX_MEMORY_TYPES) &&
        ((mem_req2.memoryRequirements.memoryTypeBits & (1U << staging_tensor_.mem.memory_type_index)) != 0);

    if ((mem_req2.memoryRequirements.size > staging_tensor_.mem.size) || !memory_type_is_compatible)
    {
        DestroyStagingTensorMemory();

        uint32_t memory_type_index = std::numeric_limits<uint32_t>::max();
        bool     found             = FindTensorStagingMemoryTypeIndex(*memory_properties_,
                                                      mem_req2.memoryRequirements.memoryTypeBits,
                                                      &memory_type_index,
                                                      &staging_tensor_.mem.memory_property_flags);
        if (!found)
        {
            GFXRECON_LOG_ERROR("Failed to find host-visible memory for staging tensor");
            DestroyStagingTensor();
            return VK_ERROR_FEATURE_NOT_PRESENT;
        }

        VkMemoryAllocateInfo alloc_info = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
        alloc_info.pNext                = nullptr;
        alloc_info.allocationSize       = mem_req2.memoryRequirements.size;
        alloc_info.memoryTypeIndex      = memory_type_index;

        result = injected->AllocateMemory(device_, &alloc_info, nullptr, &staging_tensor_.mem.memory);
        if (result == VK_SUCCESS)
        {
            staging_tensor_.mem.size              = mem_req2.memoryRequirements.size;
            staging_tensor_.mem.memory_type_index = memory_type_index;
        }
    }

    if (result == VK_SUCCESS)
    {
        VkBindTensorMemoryInfoARM bind_info = { VK_STRUCTURE_TYPE_BIND_TENSOR_MEMORY_INFO_ARM };
        bind_info.tensor                    = staging_tensor_.tensor;
        bind_info.memory                    = staging_tensor_.mem.memory;
        bind_info.memoryOffset              = 0;
        result                              = injected->BindTensorMemoryARM(device_, 1, &bind_info);
    }

    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to allocate or bind staging tensor memory for resource memory snapshot");
        DestroyStagingTensor();
        DestroyStagingTensorMemory();
    }

    return result;
}

void VulkanResourcesUtil::DestroyStagingTensor()
{
    UnmapStagingMemory(staging_tensor_.mem);

    auto injected = device_table_.Open();
    if (staging_tensor_.tensor != VK_NULL_HANDLE)
    {
        injected->DestroyTensorARM(device_, staging_tensor_.tensor, nullptr);
        staging_tensor_.tensor = VK_NULL_HANDLE;
    }
}

void VulkanResourcesUtil::DestroyStagingTensorMemory()
{
    if (staging_tensor_.mem.memory != VK_NULL_HANDLE)
    {
        auto injected = device_table_.Open();
        injected->FreeMemory(device_, staging_tensor_.mem.memory, nullptr);
        staging_tensor_.mem.memory = VK_NULL_HANDLE;
    }

    staging_tensor_.mem.memory_property_flags = VkMemoryPropertyFlags(0);
    staging_tensor_.mem.memory_type_index     = std::numeric_limits<uint32_t>::max();
    staging_tensor_.mem.size                  = 0;
}

VkCommandBuffer VulkanResourcesUtil::CreateCommandBufferAndBegin(uint32_t queue_family_index)
{
    GFXRECON_ASSERT(queue_family_index != VK_QUEUE_FAMILY_IGNORED);

    auto& command_asset = command_asset_map_[queue_family_index];

    auto injected = device_table_.Open();
    if (command_asset.command_pool == VK_NULL_HANDLE)
    {
        VkCommandPoolCreateInfo create_info = { VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
        create_info.pNext                   = nullptr;
        create_info.flags                   = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        create_info.queueFamilyIndex        = queue_family_index;

        VkResult result = injected->CreateCommandPool(device_, &create_info, nullptr, &command_asset.command_pool);

        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Failed to create a command pool for resource memory snapshot");
            return VK_NULL_HANDLE;
        }
    }

    if (command_asset.command_buffer == VK_NULL_HANDLE)
    {
        GFXRECON_ASSERT(command_asset.command_pool != VK_NULL_HANDLE);

        VkCommandBufferAllocateInfo alloc_info = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
        alloc_info.pNext                       = nullptr;
        alloc_info.commandPool                 = command_asset.command_pool;
        alloc_info.level                       = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        alloc_info.commandBufferCount          = 1;

        VkResult result = injected->AllocateCommandBuffers(device_, &alloc_info, &command_asset.command_buffer);

        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Failed to create a command buffer for resource memory snapshot");
            return VK_NULL_HANDLE;
        }

        // Because this command buffer was not allocated through the loader, it must be assigned a dispatch table.
        graphics::copy_dispatch_table_from_device(device_, command_asset.command_buffer);

        if (set_debug_utils_object_name_fn_ != nullptr)
        {
            VkDebugUtilsObjectNameInfoEXT object_name_info = {};
            object_name_info.sType                         = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
            object_name_info.objectType                    = VK_OBJECT_TYPE_COMMAND_BUFFER;

            // NOTE: VK_HANDLE_TO_UINT64 fails here for 32bit (while it does work for VkBuffer), open for suggestions
            object_name_info.objectHandle = (uint64_t)command_asset.command_buffer;
            object_name_info.pObjectName  = "VulkanResourcesUtil internal command-buffer";
            set_debug_utils_object_name_fn_(device_, &object_name_info);
        }
    }

    // begin + return handle
    BeginCommandBuffer(command_asset.command_buffer);
    return command_asset.command_buffer;
}

void VulkanResourcesUtil::ResetCommandBuffer(VkCommandBuffer command_buffer)
{
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);
    auto injected = device_table_.Open();
    injected->ResetCommandBuffer(command_buffer, VkCommandBufferResetFlags(0));
}

VkResult VulkanResourcesUtil::BeginCommandBuffer(VkCommandBuffer command_buffer)
{
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);
    VkCommandBufferBeginInfo begin_info = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
    begin_info.pNext                    = nullptr;
    begin_info.flags                    = 0;
    begin_info.pInheritanceInfo         = nullptr;

    auto     injected = device_table_.Open();
    VkResult result   = injected.BeginCommandBuffer(command_buffer, &begin_info, "VulkanResourcesUtil");

    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to begin a command buffer for resource memory snapshot");
    }
    return result;
}

void VulkanResourcesUtil::TransitionImageToTransferOptimal(VkCommandBuffer    command_buffer,
                                                           VkImage            image,
                                                           VkImageLayout      current_layout,
                                                           VkImageLayout      destination_layout,
                                                           VkImageAspectFlags aspect,
                                                           uint32_t           base_layer,
                                                           uint32_t           layer_count)
{
    GFXRECON_ASSERT(image != VK_NULL_HANDLE);
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);
    GFXRECON_ASSERT(layer_count > 0);

    VkImageMemoryBarrier memory_barrier;
    memory_barrier.sType                           = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    memory_barrier.pNext                           = nullptr;
    memory_barrier.srcAccessMask                   = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    memory_barrier.dstAccessMask                   = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
    memory_barrier.oldLayout                       = current_layout;
    memory_barrier.newLayout                       = destination_layout;
    memory_barrier.srcQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
    memory_barrier.dstQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
    memory_barrier.image                           = image;
    memory_barrier.subresourceRange.aspectMask     = aspect;
    memory_barrier.subresourceRange.baseMipLevel   = 0;
    memory_barrier.subresourceRange.levelCount     = VK_REMAINING_MIP_LEVELS;
    memory_barrier.subresourceRange.baseArrayLayer = base_layer;
    memory_barrier.subresourceRange.layerCount     = layer_count;

    auto injected = device_table_.Open();
    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &memory_barrier);
}

void VulkanResourcesUtil::TransitionImageFromTransferOptimal(VkCommandBuffer    command_buffer,
                                                             VkImage            image,
                                                             VkImageLayout      old_layout,
                                                             VkImageLayout      new_layout,
                                                             VkImageAspectFlags aspect,
                                                             uint32_t           base_layer,
                                                             uint32_t           layer_count)
{
    GFXRECON_ASSERT(image != VK_NULL_HANDLE);
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);
    GFXRECON_ASSERT(layer_count > 0);

    VkImageMemoryBarrier memory_barrier;
    memory_barrier.sType                           = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    memory_barrier.pNext                           = nullptr;
    memory_barrier.srcQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
    memory_barrier.dstQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
    memory_barrier.image                           = image;
    memory_barrier.subresourceRange.aspectMask     = aspect;
    memory_barrier.subresourceRange.baseMipLevel   = 0;
    memory_barrier.subresourceRange.levelCount     = VK_REMAINING_MIP_LEVELS;
    memory_barrier.subresourceRange.baseArrayLayer = base_layer;
    memory_barrier.subresourceRange.layerCount     = layer_count;

    memory_barrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
    memory_barrier.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    memory_barrier.oldLayout     = old_layout;
    memory_barrier.newLayout     = new_layout;

    auto injected = device_table_.Open();
    injected->CmdPipelineBarrier(command_buffer,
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

void VulkanResourcesUtil::CopyImageToBuffer(VkCommandBuffer              command_buffer,
                                            VkImage                      image,
                                            VkFormat                     format,
                                            VkImageType                  type,
                                            VkBuffer                     buffer,
                                            VkDeviceSize                 buffer_offset,
                                            const VkExtent3D&            extent,
                                            uint32_t                     mip_levels,
                                            uint32_t                     array_layers,
                                            VkImageAspectFlags           aspect,
                                            const std::vector<uint64_t>& sizes,
                                            bool                         is_dump_resources,
                                            uint32_t                     base_layer)
{
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);

    // In dump resources we dump each z index of 3D images and each array layer for non 3D images as a separate image
    // subresource so we count subresources differently
    const bool is_3d = (type == VK_IMAGE_TYPE_3D);
    uint32_t   total_subresources;
    if (is_dump_resources)
    {
        if (is_3d)
        {
            total_subresources = 0;
            for (uint32_t m = 0; m < mip_levels; ++m)
            {
                total_subresources += ScaleToMipLevel(extent.depth, m);
            }
        }
        else
        {
            total_subresources = mip_levels * array_layers;
        }
    }
    else
    {
        total_subresources = mip_levels;
    }
    GFXRECON_ASSERT(sizes.size() == total_subresources);

    std::vector<VkBufferImageCopy> copy_regions;

    VkBufferImageCopy copy_region;
    copy_region.bufferRowLength             = 0; // Request tightly packed data.
    copy_region.bufferImageHeight           = 0; // Request tightly packed data.
    copy_region.imageOffset.x               = 0;
    copy_region.imageOffset.y               = 0;
    copy_region.imageOffset.z               = 0;
    copy_region.imageSubresource.aspectMask = aspect;
    copy_region.imageSubresource.layerCount = is_dump_resources ? 1 : array_layers;

    const VkDeviceSize copy_alignment = GetBufferImageCopyOffsetAlignment(format, aspect);
    VkDeviceSize       current_offset = buffer_offset;

    uint32_t sr = 0;
    for (uint32_t m = 0; m < mip_levels; ++m)
    {
        copy_region.imageSubresource.mipLevel = m;
        const auto mip_extent                 = graphics::ScaleToMipLevel(extent, m);
        copy_region.imageExtent               = mip_extent;

        for (uint32_t l = 0; l < array_layers; ++l)
        {
            // Vulkan validates bufferOffset alignment per region. Align each subresource offset,
            // not just the start of the staging buffer.
            current_offset                              = AlignBufferOffset(current_offset, copy_alignment);
            copy_region.bufferOffset                    = current_offset;
            copy_region.imageSubresource.baseArrayLayer = base_layer + l;
            copy_regions.push_back(copy_region);

            if (is_dump_resources)
            {
                current_offset += mip_extent.depth * sizes[sr];
                sr += mip_extent.depth;
            }
            else
            {
                current_offset += sizes[sr];
                ++sr;
                break;
            }
        }
    }
    GFXRECON_ASSERT(sr == total_subresources);

    auto injected = device_table_.Open();
    injected->CmdCopyImageToBuffer(command_buffer,
                                   image,
                                   VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                   buffer,
                                   static_cast<uint32_t>(copy_regions.size()),
                                   copy_regions.data());
}

void VulkanResourcesUtil::CopyBuffer(VkCommandBuffer command_buffer,
                                     VkBuffer        source_buffer,
                                     VkBuffer        destination_buffer,
                                     uint64_t        size,
                                     uint64_t        src_offset,
                                     uint64_t        dst_offset)
{
    GFXRECON_ASSERT(source_buffer != VK_NULL_HANDLE);
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);

    VkBufferCopy copy_region;
    copy_region.srcOffset = src_offset;
    copy_region.dstOffset = dst_offset;
    copy_region.size      = size;

    auto injected = device_table_.Open();
    injected->CmdCopyBuffer(command_buffer, source_buffer, destination_buffer, 1, &copy_region);

    const VkBufferMemoryBarrier barrier = { VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER,
                                            nullptr,
                                            VK_ACCESS_TRANSFER_WRITE_BIT,
                                            VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_HOST_READ_BIT,
                                            VK_QUEUE_FAMILY_IGNORED,
                                            VK_QUEUE_FAMILY_IGNORED,
                                            destination_buffer,
                                            dst_offset,
                                            size };
    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_HOST_BIT,
                                 VkDependencyFlags(0),
                                 0,
                                 nullptr,
                                 1,
                                 &barrier,
                                 0,
                                 nullptr);
}

VkQueue VulkanResourcesUtil::GetQueue(const VulkanDeviceTable*      device_table,
                                      VkDevice                      device,
                                      const VulkanQueueFamilyFlags& families,
                                      uint32_t                      queue_family_index,
                                      uint32_t                      queue_index)
{
    const auto family_entry = families.queue_family_queue_counts.find(queue_family_index);
    GFXRECON_ASSERT(family_entry != families.queue_family_queue_counts.end());

    if (family_entry == families.queue_family_queue_counts.end() || family_entry->second.empty())
    {
        GFXRECON_LOG_ERROR("No queues were created for queue-family %u, returning a null queue.", queue_family_index);
        return VK_NULL_HANDLE;
    }

    // The keys are the create flags of the family in ascending order.
    const auto&                    family_queue_counts = family_entry->second;
    const VkDeviceQueueCreateFlags flags_smallest      = family_queue_counts.begin()->first;
    const VkDeviceQueueCreateFlags flags_largest       = family_queue_counts.rbegin()->first;

    VkQueue queue = VK_NULL_HANDLE;

    if (flags_largest == 0)
    {
        device_table->GetDeviceQueue(device, queue_family_index, queue_index, &queue);
    }
    else
    {
        VkDeviceQueueInfo2 queue_info = { VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2 };
        queue_info.flags              = flags_smallest;
        queue_info.queueFamilyIndex   = queue_family_index;
        queue_info.queueIndex         = queue_index;
        device_table->GetDeviceQueue2(device, &queue_info, &queue);
    }

    return queue;
}

VkQueue VulkanResourcesUtil::GetQueue(uint32_t queue_family_index, uint32_t queue_index)
{
    if (queue_family_index == VK_QUEUE_FAMILY_IGNORED)
    {
        GFXRECON_LOG_ERROR("No queue family that is suitable for a resource memory snapshot is enabled on the device");
        return VK_NULL_HANDLE;
    }

    auto          injected = device_table_.Open();
    const VkQueue queue = GetQueue(injected.GetTable(), device_, queue_family_flags_, queue_family_index, queue_index);

    if (queue != VK_NULL_HANDLE)
    {
        // Because this queue was not allocated through the loader, it must be assigned a dispatch table.
        *reinterpret_cast<void**>(queue) = *reinterpret_cast<void**>(device_);
    }
    else
    {
        GFXRECON_LOG_ERROR("Failed to retrieve a queue for resource memory snapshot");
    }

    return queue;
}

uint32_t VulkanResourcesUtil::SelectBufferQueueFamily(std::span<const uint32_t> queue_family_indices) const
{
    return FindResourceQueueFamilyIndex(queue_family_flags_, queue_family_indices, transfer_queue_family_index_);
}

uint32_t VulkanResourcesUtil::SelectImageQueueFamily(std::span<const uint32_t> queue_family_indices) const
{
    return FindResourceQueueFamilyIndex(queue_family_flags_, queue_family_indices, image_queue_family_index_);
}

VkResult VulkanResourcesUtil::SubmitCommandBuffer(VkCommandBuffer command_buffer, VkQueue queue)
{
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);
    GFXRECON_ASSERT(queue != VK_NULL_HANDLE);

    auto injected = device_table_.Open();
    injected->EndCommandBuffer(command_buffer);

    VkSubmitInfo submit_info         = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    submit_info.pNext                = nullptr;
    submit_info.waitSemaphoreCount   = 0;
    submit_info.pWaitSemaphores      = nullptr;
    submit_info.pWaitDstStageMask    = nullptr;
    submit_info.commandBufferCount   = 1;
    submit_info.pCommandBuffers      = &command_buffer;
    submit_info.signalSemaphoreCount = 0;
    submit_info.pSignalSemaphores    = nullptr;

    VkFence                 fence;
    const VkFenceCreateInfo ci     = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, 0 };
    VkResult                result = injected->CreateFence(device_, &ci, nullptr, &fence);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to create fence (%s)", util::ToString(result).c_str());
        return result;
    }

    {
        // Host access to the queue must be externally synchronized; the owner of the queue may hand out a lock.
        std::unique_lock<std::mutex> queue_lock;
        if (queue_lock_fn_)
        {
            queue_lock = queue_lock_fn_(queue);
        }

        result = injected->QueueSubmit(queue, 1, &submit_info, fence);
    }

    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to submit command buffer for execution while taking a resource memory snapshot");
        return result;
    }

    result = injected->WaitForFences(device_, 1, &fence, VK_TRUE, ~0UL);

    // TODO: re-use fence
    injected->DestroyFence(device_, fence, nullptr);

    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("WaitForFences returned %d while taking a resource memory snapshot", result);
        return result;
    }

    ResetCommandBuffer(command_buffer);

    return result;
}

static std::vector<uint64_t> GetDrmFormatModifiers(const VkImageCreateInfo* create_info)
{
    if (const auto* explicit_info = vulkan_struct_get_pnext<VkImageDrmFormatModifierExplicitCreateInfoEXT>(create_info))
    {
        return { explicit_info->drmFormatModifier };
    }

    if (const auto* list_info = vulkan_struct_get_pnext<VkImageDrmFormatModifierListCreateInfoEXT>(create_info))
    {
        return { list_info->pDrmFormatModifiers, list_info->pDrmFormatModifiers + list_info->drmFormatModifierCount };
    }

    return {};
}

static std::vector<VkDrmFormatModifierPropertiesEXT> GetDrmFormatModifierProperties(
    const VulkanInstanceTable& instance_table, VkPhysicalDevice physical_device, VkFormat format)
{
    PFN_vkGetPhysicalDeviceFormatProperties2 get_format_properties2 = instance_table.GetPhysicalDeviceFormatProperties2;
    if (get_format_properties2 == noop::vkGetPhysicalDeviceFormatProperties2)
    {
        get_format_properties2 = instance_table.GetPhysicalDeviceFormatProperties2KHR;
    }
    if (get_format_properties2 == noop::vkGetPhysicalDeviceFormatProperties2KHR)
    {
        return {};
    }

    VkDrmFormatModifierPropertiesListEXT modifier_list = { VK_STRUCTURE_TYPE_DRM_FORMAT_MODIFIER_PROPERTIES_LIST_EXT };
    VkFormatProperties2                  format_props  = { VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2, &modifier_list };

    // First call to get number of modifiers
    get_format_properties2(physical_device, format, &format_props);

    std::vector<VkDrmFormatModifierPropertiesEXT> modifier_props(modifier_list.drmFormatModifierCount);
    if (!modifier_props.empty())
    {
        modifier_list.pDrmFormatModifierProperties = modifier_props.data();
        get_format_properties2(physical_device, format, &format_props);
    }

    return modifier_props;
}

static bool IsDrmFormatModifiersSupported(const VulkanInstanceTable& instance_table,
                                          VkPhysicalDevice           physical_device,
                                          VkFormat                   format,
                                          VkFormatFeatureFlags       feature_flags,
                                          const VkImageCreateInfo*   create_info)
{
    const std::vector<uint64_t> modifiers = GetDrmFormatModifiers(create_info);
    if (modifiers.empty())
    {
        return false;
    }

    const std::vector<VkDrmFormatModifierPropertiesEXT> modifier_props =
        GetDrmFormatModifierProperties(instance_table, physical_device, format);

    for (uint64_t modifier : modifiers)
    {
        bool supported = false;

        for (const VkDrmFormatModifierPropertiesEXT& props : modifier_props)
        {
            if (props.drmFormatModifier == modifier)
            {
                supported = (props.drmFormatModifierTilingFeatures & feature_flags) == feature_flags;
                break;
            }
        }

        if (!supported)
        {
            return false;
        }
    }

    return true;
}

bool VulkanResourcesUtil::IsFormatSupported(const VulkanInstanceTable& instance_table,
                                            VkPhysicalDevice           physical_device,
                                            VkFormat                   format,
                                            VkImageTiling              tiling,
                                            VkFormatFeatureFlags       feature_flags,
                                            const VkImageCreateInfo*   create_info)
{
    GFXRECON_ASSERT(tiling == VK_IMAGE_TILING_LINEAR || tiling == VK_IMAGE_TILING_OPTIMAL ||
                    tiling == VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT);

    if (tiling == VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT)
    {
        return IsDrmFormatModifiersSupported(instance_table, physical_device, format, feature_flags, create_info);
    }

    VkFormatProperties format_props;
    instance_table.GetPhysicalDeviceFormatProperties(physical_device, format, &format_props);
    const VkFormatFeatureFlags& supported_features =
        tiling == VK_IMAGE_TILING_OPTIMAL ? format_props.optimalTilingFeatures : format_props.linearTilingFeatures;
    if ((supported_features & feature_flags) != feature_flags)
    {
        return false;
    }

    return true;
}

bool VulkanResourcesUtil::IsImageSupported(const VulkanInstanceTable& instance_table,
                                           VkPhysicalDevice           physical_device,
                                           VkFormat                   format,
                                           VkImageType                type,
                                           const VkExtent3D&          extent,
                                           uint32_t                   level_count,
                                           uint32_t                   layer_count,
                                           VkSampleCountFlagBits      sample_count,
                                           VkImageTiling              tiling,
                                           VkImageUsageFlags          usage_flags,
                                           VkFormatFeatureFlags       feature_flags,
                                           VkImageCreateFlags         create_flags)
{
    if (!IsFormatSupported(instance_table, physical_device, format, tiling, feature_flags))
    {
        return false;
    }

    VkImageFormatProperties image_format_props;
    VkResult                res = instance_table.GetPhysicalDeviceImageFormatProperties(
        physical_device, format, type, tiling, usage_flags, create_flags, &image_format_props);
    if (res != VK_SUCCESS)
    {
        return false;
    }

    if ((image_format_props.maxMipLevels < level_count) || (image_format_props.maxArrayLayers < layer_count) ||
        ((image_format_props.sampleCounts & sample_count) != sample_count) ||
        (image_format_props.maxExtent.width < extent.width || image_format_props.maxExtent.height < extent.height ||
         image_format_props.maxExtent.depth < extent.depth))
    {
        return false;
    }

    return true;
}

bool VulkanResourcesUtil::CanRenderPassResolve(
    const VulkanInstanceTable&                       instance_table,
    VkPhysicalDevice                                 physical_device,
    VkFormat                                         format,
    VkImageTiling                                    tiling,
    const graphics::VulkanDevicePropertyFeatureInfo& physical_device_features_info)
{
    // A dynamic-rendering resolve requires the dynamicRendering feature to be enabled.
    if (physical_device_features_info.feature_dynamic_rendering == VK_FALSE)
    {
        return false;
    }

    // The resolve target must be usable as the matching attachment and as a transfer source for the copy-out.
    const VkFormatFeatureFlags feature_flags =
        (vkuFormatIsDepthOrStencil(format) ? VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT
                                           : VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT) |
        VK_FORMAT_FEATURE_TRANSFER_SRC_BIT;
    if (!IsFormatSupported(instance_table, physical_device, format, tiling, feature_flags))
    {
        return false;
    }

    // Depth/stencil resolve additionally needs the depth-stencil-resolve capability. Color resolve via
    // dynamic rendering does not. The resolve modes used (VK_RESOLVE_MODE_SAMPLE_ZERO_BIT for depth/stencil,
    // VK_RESOLVE_MODE_AVERAGE_BIT for color) are guaranteed to be supported by the spec.
    if (vkuFormatIsDepthOrStencil(format) &&
        physical_device_features_info.dynamic_rendering_depth_stencil_resolve != VK_TRUE)
    {
        return false;
    }

    return true;
}

VulkanResourcesUtil::MultisampleResolveMethod VulkanResourcesUtil::SelectResolveMethod(
    const VulkanInstanceTable&                        instance_table,
    VkPhysicalDevice                                  physical_device,
    VkFormat                                          format,
    VkImageTiling                                     tiling,
    const graphics::VulkanDevicePropertyFeatureInfo&  physical_device_features_info,
    const graphics::VulkanDeviceVersionExtensionInfo& device_version_extension_info)
{
    if (CanTransferResolve(
            instance_table, physical_device, format, physical_device_features_info, device_version_extension_info))
    {
        return MultisampleResolveMethod::kTransfer;
    }

    if (CanRenderPassResolve(instance_table, physical_device, format, tiling, physical_device_features_info))
    {
        return MultisampleResolveMethod::kRenderPass;
    }

    return MultisampleResolveMethod::kUnsupported;
}

bool VulkanResourcesUtil::CanTransferResolve(
    const VulkanInstanceTable&                        instance_table,
    VkPhysicalDevice                                  physical_device,
    VkFormat                                          format,
    const graphics::VulkanDevicePropertyFeatureInfo&  physical_device_features_info,
    const graphics::VulkanDeviceVersionExtensionInfo& device_version_extension_info)
{
    // Maintenace10 and depth/stencil formats require vkCmdResolveImage2 and VkResolveImageModeInfoKHR.
    const bool maintenance10_supported = physical_device_features_info.feature_maintenance10 != VK_FALSE;
    const bool is_depth_stencil        = vkuFormatIsDepthOrStencil(format);
    const bool copy_commands_2_available =
        device_version_extension_info.api_version >= VK_API_VERSION_1_3 ||
        device_version_extension_info.IsExtensionAvailable(VK_KHR_COPY_COMMANDS_2_EXTENSION_NAME);
    if (is_depth_stencil && (!maintenance10_supported || !copy_commands_2_available))
    {
        return false;
    }

    VkFormatProperties format_properties{};
    instance_table.GetPhysicalDeviceFormatProperties(physical_device, format, &format_properties);

    // VulkanResourcesUtil creates an image with TILING_OPTIMAL
    const VkFormatFeatureFlags& supported_feature_flags = format_properties.optimalTilingFeatures;
    if ((supported_feature_flags & VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT) == VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT ||
        (maintenance10_supported && (supported_feature_flags & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) ==
                                        VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT))
    {
        return true;
    }

    return false;
}

VkResult VulkanResourcesUtil::RenderPassResolve(VkCommandBuffer       command_buffer,
                                                VkImage               image,
                                                VkFormat              format,
                                                VkImageType           type,
                                                VkImageTiling         tiling,
                                                const VkExtent3D&     extent,
                                                uint32_t              array_layers,
                                                VkImageLayout         current_layout,
                                                VkImageAspectFlagBits aspect,
                                                VkImage*              resolved_image,
                                                VkDeviceMemory*       resolved_image_memory,
                                                VkImageView*          resolved_image_view,
                                                VkImageView*          ms_image_view)
{
    GFXRECON_ASSERT(memory_properties_);
    GFXRECON_ASSERT(resolved_image != nullptr);
    GFXRECON_ASSERT(resolved_image_memory != nullptr);
    GFXRECON_ASSERT(resolved_image_view != nullptr);
    GFXRECON_ASSERT(ms_image_view != nullptr);
    // According to the spec a VK_IMAGE_TYPE_3D image cannot be multisampled
    GFXRECON_ASSERT(type == VK_IMAGE_TYPE_1D || type == VK_IMAGE_TYPE_2D);
    // A single aspect is expected per call. Depth/stencil images are resolved one aspect at a time.
    GFXRECON_ASSERT(aspect == VK_IMAGE_ASPECT_COLOR_BIT || aspect == VK_IMAGE_ASPECT_DEPTH_BIT ||
                    aspect == VK_IMAGE_ASPECT_STENCIL_BIT);

    *resolved_image        = VK_NULL_HANDLE;
    *resolved_image_memory = VK_NULL_HANDLE;
    *resolved_image_view   = VK_NULL_HANDLE;
    *ms_image_view         = VK_NULL_HANDLE;

    const VkImageUsageFlags usage_flags =
        ((vkuFormatIsDepthOrStencil(format) ? VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT
                                            : VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) |
         VK_IMAGE_USAGE_TRANSFER_SRC_BIT);

    if (!IsImageSupported(instance_table_,
                          physical_device_,
                          format,
                          type,
                          extent,
                          1,
                          array_layers,
                          VK_SAMPLE_COUNT_1_BIT,
                          tiling,
                          usage_flags,
                          ((vkuFormatIsDepthOrStencil(format) ? VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT
                                                              : VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT) |
                           VK_FORMAT_FEATURE_TRANSFER_SRC_BIT),
                          0))
    {
        return VK_ERROR_FORMAT_NOT_SUPPORTED;
    }

    // Create resolved image
    const VkImageCreateInfo image_ci = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
                                         nullptr,
                                         0,
                                         type,
                                         format,
                                         extent,
                                         1,
                                         array_layers,
                                         VK_SAMPLE_COUNT_1_BIT,
                                         tiling,
                                         usage_flags,
                                         VK_SHARING_MODE_EXCLUSIVE,
                                         0,
                                         nullptr,
                                         VK_IMAGE_LAYOUT_UNDEFINED };

    auto     injected = device_table_.Open();
    VkResult res      = injected->CreateImage(device_, &image_ci, nullptr, resolved_image);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_WARNING("%s:%u: vkCreateImage failed with %s", __FILE__, __LINE__, util::ToString(res).c_str());
        return res;
    }

    VkMemoryRequirements memory_requirements;
    uint32_t             memory_type_index = std::numeric_limits<uint32_t>::max();
    injected->GetImageMemoryRequirements(device_, *resolved_image, &memory_requirements);
    bool found = FindMemoryTypeIndex(*memory_properties_,
                                     memory_requirements.memoryTypeBits,
                                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                                     &memory_type_index,
                                     nullptr);
    if (!found)
    {
        GFXRECON_LOG_ERROR(
            "Failed to find a device local memory type for multisample resolve temporary image creation");
        injected->DestroyImage(device_, *resolved_image, nullptr);
        *resolved_image = VK_NULL_HANDLE;
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    VkMemoryAllocateInfo alloc_info = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    alloc_info.pNext                = nullptr;
    alloc_info.allocationSize       = memory_requirements.size;
    alloc_info.memoryTypeIndex      = memory_type_index;

    res = injected->AllocateMemory(device_, &alloc_info, nullptr, resolved_image_memory);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to allocate device memory type for multisample resolve temporary image creation");
        injected->DestroyImage(device_, *resolved_image, nullptr);
        *resolved_image = VK_NULL_HANDLE;
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    res = injected->BindImageMemory(device_, *resolved_image, *resolved_image_memory, 0);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_WARNING(
            "%s:%u: vkBindImageMemory failed with %s", __FILE__, __LINE__, util::ToString(res).c_str());
        injected->DestroyImage(device_, *resolved_image, nullptr);
        injected->FreeMemory(device_, *resolved_image_memory, nullptr);
        *resolved_image        = VK_NULL_HANDLE;
        *resolved_image_memory = VK_NULL_HANDLE;
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // Create image view for resolved image
    const VkImageViewType image_view_type =
        type == VK_IMAGE_TYPE_1D ? (array_layers > 1 ? VK_IMAGE_VIEW_TYPE_1D_ARRAY : VK_IMAGE_VIEW_TYPE_1D)
                                 : (array_layers > 1 ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D);

    VkImageViewCreateInfo image_view_ci = {
        VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        nullptr,
        0,
        *resolved_image,
        image_view_type,
        format,
        { VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_G, VK_COMPONENT_SWIZZLE_B, VK_COMPONENT_SWIZZLE_A },
        { static_cast<VkImageAspectFlags>(aspect), 0, 1, 0, array_layers }
    };

    res = injected->CreateImageView(device_, &image_view_ci, nullptr, resolved_image_view);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_WARNING(
            "%s:%u: vkCreateImageView failed with %s", __FILE__, __LINE__, util::ToString(res).c_str());
        injected->DestroyImage(device_, *resolved_image, nullptr);
        injected->FreeMemory(device_, *resolved_image_memory, nullptr);
        *resolved_image        = VK_NULL_HANDLE;
        *resolved_image_memory = VK_NULL_HANDLE;
        *resolved_image_view   = VK_NULL_HANDLE;
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // Create image view for multisampled image
    image_view_ci.image = image;

    res = injected->CreateImageView(device_, &image_view_ci, nullptr, ms_image_view);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_WARNING(
            "%s:%u: vkCreateImageView failed with %s", __FILE__, __LINE__, util::ToString(res).c_str());
        injected->DestroyImageView(device_, *resolved_image_view, nullptr);
        injected->DestroyImage(device_, *resolved_image, nullptr);
        injected->FreeMemory(device_, *resolved_image_memory, nullptr);
        *resolved_image        = VK_NULL_HANDLE;
        *resolved_image_memory = VK_NULL_HANDLE;
        *resolved_image_view   = VK_NULL_HANDLE;
        *ms_image_view         = VK_NULL_HANDLE;
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // Transition new image into appropriate layout. For
    VkImageMemoryBarrier img_barrier = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
                                         nullptr,
                                         0,
                                         VK_ACCESS_MEMORY_WRITE_BIT,
                                         VK_IMAGE_LAYOUT_UNDEFINED,
                                         VK_IMAGE_LAYOUT_GENERAL,
                                         VK_QUEUE_FAMILY_IGNORED,
                                         VK_QUEUE_FAMILY_IGNORED,
                                         *resolved_image,
                                         { graphics::GetFormatAspects(format), 0, 1, 0, VK_REMAINING_ARRAY_LAYERS } };

    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                 VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &img_barrier);

    // Transition multisampled source image into appropriate layout
    img_barrier.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT | VK_ACCESS_TRANSFER_READ_BIT;
    img_barrier.dstAccessMask =
        vkuFormatIsDepthOrStencil(format)
            ? (VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT)
            : (VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT);
    img_barrier.oldLayout = current_layout;
    img_barrier.newLayout = vkuFormatIsDepthOrStencil(format) ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
                                                              : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    img_barrier.image     = image;
    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                 VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &img_barrier);

    VkRenderingInfo rendering_info = { VK_STRUCTURE_TYPE_RENDERING_INFO,
                                       nullptr,
                                       0,
                                       VkRect2D{ { 0, 0 }, { extent.width, extent.height } },
                                       array_layers,
                                       0,
                                       0,
                                       nullptr,
                                       nullptr,
                                       nullptr };

    const VkRenderingAttachmentInfo attachment = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
                                                   nullptr,
                                                   *ms_image_view,
                                                   vkuFormatIsDepthOrStencil(format)
                                                       ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
                                                       : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                                                   vkuFormatIsDepthOrStencil(format) ? VK_RESOLVE_MODE_SAMPLE_ZERO_BIT
                                                                                     : VK_RESOLVE_MODE_AVERAGE_BIT,
                                                   *resolved_image_view,
                                                   VK_IMAGE_LAYOUT_GENERAL,
                                                   VK_ATTACHMENT_LOAD_OP_LOAD,
                                                   VK_ATTACHMENT_STORE_OP_STORE,
                                                   {} };
    if (aspect == VK_IMAGE_ASPECT_COLOR_BIT)
    {
        rendering_info.colorAttachmentCount = 1;
        rendering_info.pColorAttachments    = &attachment;
    }
    else if (aspect == VK_IMAGE_ASPECT_DEPTH_BIT)
    {
        rendering_info.pDepthAttachment = &attachment;
    }
    else if (aspect == VK_IMAGE_ASPECT_STENCIL_BIT)
    {
        rendering_info.pStencilAttachment = &attachment;
    }

    injected->CmdBeginRenderingKHR(command_buffer, &rendering_info);
    injected->CmdEndRenderingKHR(command_buffer);

    // Transition resolved image
    img_barrier.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
    img_barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    img_barrier.oldLayout     = VK_IMAGE_LAYOUT_GENERAL;
    img_barrier.newLayout     = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    img_barrier.image         = *resolved_image;
    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &img_barrier);

    // Transition multisampled image back to original layout
    img_barrier.srcAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    img_barrier.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    img_barrier.oldLayout     = vkuFormatIsDepthOrStencil(format) ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
                                                                  : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    img_barrier.newLayout     = current_layout;
    img_barrier.image         = image;
    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
                                 VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &img_barrier);

    return VK_SUCCESS;
}

VkResult VulkanResourcesUtil::TransferResolve(VkCommandBuffer   command_buffer,
                                              VkImage           image,
                                              VkFormat          format,
                                              VkImageType       type,
                                              VkImageTiling     tiling,
                                              const VkExtent3D& extent,
                                              uint32_t          array_layers,
                                              VkImageLayout     current_layout,
                                              VkImage*          resolved_image,
                                              VkDeviceMemory*   resolved_image_memory)
{
    GFXRECON_ASSERT(memory_properties_);
    GFXRECON_ASSERT((image != VK_NULL_HANDLE) && (resolved_image != nullptr) && (resolved_image_memory != nullptr));

    VkImageCreateInfo create_info     = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    create_info.pNext                 = nullptr;
    create_info.flags                 = 0;
    create_info.imageType             = type;
    create_info.format                = format;
    create_info.extent                = extent;
    create_info.mipLevels             = 1;
    create_info.arrayLayers           = array_layers;
    create_info.samples               = VK_SAMPLE_COUNT_1_BIT;
    create_info.tiling                = VK_IMAGE_TILING_OPTIMAL;
    create_info.usage                 = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    create_info.sharingMode           = VK_SHARING_MODE_EXCLUSIVE;
    create_info.queueFamilyIndexCount = 0;
    create_info.pQueueFamilyIndices   = nullptr;
    create_info.initialLayout         = VK_IMAGE_LAYOUT_UNDEFINED;

    auto     injected = device_table_.Open();
    VkResult result   = injected->CreateImage(device_, &create_info, nullptr, resolved_image);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to create temporary image for multisample resolve.");
        return result;
    }

    uint32_t             memory_type_index = std::numeric_limits<uint32_t>::max();
    VkMemoryRequirements memory_requirements;

    injected->GetImageMemoryRequirements(device_, *resolved_image, &memory_requirements);

    bool found = FindMemoryTypeIndex(*memory_properties_,
                                     memory_requirements.memoryTypeBits,
                                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                                     &memory_type_index,
                                     nullptr);

    if (!found)
    {
        GFXRECON_LOG_ERROR(
            "Failed to find a device local memory type for multisample resolve temporary image creation");
        result = VK_ERROR_INITIALIZATION_FAILED;
        injected->DestroyImage(device_, *resolved_image, nullptr);
        *resolved_image = VK_NULL_HANDLE;
        return result;
    }

    VkMemoryAllocateInfo alloc_info = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    alloc_info.pNext                = nullptr;
    alloc_info.allocationSize       = memory_requirements.size;
    alloc_info.memoryTypeIndex      = memory_type_index;

    result = injected->AllocateMemory(device_, &alloc_info, nullptr, resolved_image_memory);
    if (result == VK_SUCCESS)
    {
        injected->BindImageMemory(device_, *resolved_image, *resolved_image_memory, 0);

        if (command_buffer != VK_NULL_HANDLE)
        {
            VkImageAspectFlags aspect_mask = GetFormatAspects(format);

            uint32_t             num_barriers = 1;
            VkImageMemoryBarrier memory_barriers[2];

            // Destination image
            memory_barriers[0].sType                           = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            memory_barriers[0].pNext                           = nullptr;
            memory_barriers[0].srcAccessMask                   = 0;
            memory_barriers[0].dstAccessMask                   = VK_ACCESS_TRANSFER_WRITE_BIT;
            memory_barriers[0].oldLayout                       = VK_IMAGE_LAYOUT_UNDEFINED;
            memory_barriers[0].newLayout                       = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            memory_barriers[0].srcQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
            memory_barriers[0].dstQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
            memory_barriers[0].image                           = *resolved_image;
            memory_barriers[0].subresourceRange.aspectMask     = aspect_mask;
            memory_barriers[0].subresourceRange.baseMipLevel   = 0;
            memory_barriers[0].subresourceRange.levelCount     = 1;
            memory_barriers[0].subresourceRange.baseArrayLayer = 0;
            memory_barriers[0].subresourceRange.layerCount     = array_layers;

            // Multi-sample source image
            if (current_layout != VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL)
            {
                num_barriers = 2;

                memory_barriers[1].sType                           = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
                memory_barriers[1].pNext                           = nullptr;
                memory_barriers[1].srcAccessMask                   = VK_ACCESS_MEMORY_WRITE_BIT;
                memory_barriers[1].dstAccessMask                   = VK_ACCESS_TRANSFER_READ_BIT;
                memory_barriers[1].oldLayout                       = current_layout;
                memory_barriers[1].newLayout                       = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                memory_barriers[1].srcQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
                memory_barriers[1].dstQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
                memory_barriers[1].image                           = image;
                memory_barriers[1].subresourceRange.aspectMask     = aspect_mask;
                memory_barriers[1].subresourceRange.baseMipLevel   = 0;
                memory_barriers[1].subresourceRange.levelCount     = 1;
                memory_barriers[1].subresourceRange.baseArrayLayer = 0;
                memory_barriers[1].subresourceRange.layerCount     = array_layers;
            }

            injected->CmdPipelineBarrier(command_buffer,
                                         VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                         VK_PIPELINE_STAGE_TRANSFER_BIT,
                                         0,
                                         0,
                                         nullptr,
                                         0,
                                         nullptr,
                                         num_barriers,
                                         memory_barriers);

            bool is_depth_or_stencil = vkuFormatIsDepthOrStencil(format);

            const PFN_vkCmdResolveImage2 resolve_image2_func =
                device_version_extension_info_.SelectApiCallFlavor(VK_API_VERSION_1_3,
                                                                   injected->CmdResolveImage2,
                                                                   VK_KHR_COPY_COMMANDS_2_EXTENSION_NAME,
                                                                   injected->CmdResolveImage2KHR);
            if (resolve_image2_func != nullptr)
            {
                VkImageResolve2 region               = { VK_STRUCTURE_TYPE_IMAGE_RESOLVE_2 };
                region.srcSubresource.aspectMask     = aspect_mask;
                region.srcSubresource.mipLevel       = 0;
                region.srcSubresource.baseArrayLayer = 0;
                region.srcSubresource.layerCount     = array_layers;
                region.srcOffset.x                   = 0;
                region.srcOffset.y                   = 0;
                region.srcOffset.z                   = 0;
                region.dstSubresource.aspectMask     = aspect_mask;
                region.dstSubresource.mipLevel       = 0;
                region.dstSubresource.baseArrayLayer = 0;
                region.dstSubresource.layerCount     = array_layers;
                region.dstOffset.x                   = 0;
                region.dstOffset.y                   = 0;
                region.dstOffset.z                   = 0;
                region.extent.width                  = extent.width;
                region.extent.height                 = extent.height;
                region.extent.depth                  = extent.depth;

                VkResolveImageInfo2 resolve_info = { VK_STRUCTURE_TYPE_RESOLVE_IMAGE_INFO_2 };
                resolve_info.srcImage            = image;
                resolve_info.srcImageLayout      = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                resolve_info.dstImage            = *resolved_image;
                resolve_info.dstImageLayout      = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
                resolve_info.regionCount         = 1;
                resolve_info.pRegions            = &region;

                VkResolveImageModeInfoKHR resolve_mode_info = { VK_STRUCTURE_TYPE_RESOLVE_IMAGE_MODE_INFO_KHR };
                if (is_depth_or_stencil)
                {
                    resolve_mode_info.resolveMode        = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT;
                    resolve_mode_info.stencilResolveMode = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT;
                    resolve_info.pNext                   = &resolve_mode_info;
                }

                resolve_image2_func(command_buffer, &resolve_info);
            }
            else
            {
                // Spec forbids resolving depth/stencil images with vkCmdResolveImage
                GFXRECON_ASSERT(!is_depth_or_stencil);

                VkImageResolve region;
                region.srcSubresource.aspectMask     = aspect_mask;
                region.srcSubresource.mipLevel       = 0;
                region.srcSubresource.baseArrayLayer = 0;
                region.srcSubresource.layerCount     = array_layers;
                region.srcOffset.x                   = 0;
                region.srcOffset.y                   = 0;
                region.srcOffset.z                   = 0;
                region.dstSubresource.aspectMask     = aspect_mask;
                region.dstSubresource.mipLevel       = 0;
                region.dstSubresource.baseArrayLayer = 0;
                region.dstSubresource.layerCount     = array_layers;
                region.dstOffset.x                   = 0;
                region.dstOffset.y                   = 0;
                region.dstOffset.z                   = 0;
                region.extent.width                  = extent.width;
                region.extent.height                 = extent.height;
                region.extent.depth                  = extent.depth;

                injected->CmdResolveImage(command_buffer,
                                          image,
                                          VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                          *resolved_image,
                                          VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                          1,
                                          &region);
            }

            // Prepare the resolved image for the next staging copy.
            memory_barriers[0].srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            memory_barriers[0].dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
            memory_barriers[0].oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            memory_barriers[0].newLayout     = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;

            if (num_barriers == 2)
            {
                memory_barriers[1].srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
                memory_barriers[1].dstAccessMask = 0;
                memory_barriers[1].oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                memory_barriers[1].newLayout     = current_layout;
            }

            injected->CmdPipelineBarrier(command_buffer,
                                         VK_PIPELINE_STAGE_TRANSFER_BIT,
                                         VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                                         0,
                                         0,
                                         nullptr,
                                         0,
                                         nullptr,
                                         num_barriers,
                                         memory_barriers);
        }
    }
    else
    {
        GFXRECON_LOG_ERROR("Failed to allocate temporary image memory for multisample resolve");
        injected->DestroyImage(device_, *resolved_image, nullptr);
        *resolved_image = VK_NULL_HANDLE;
    }
    return result;
}

VkResult VulkanResourcesUtil::ReadImageResources(const std::vector<ImageResource>&   image_resources,
                                                 const ReadImageResourcesCallbackFn& call_back,
                                                 size_t                              staging_buffer_size)
{
    if (image_resources.empty())
    {
        return VK_SUCCESS;
    }
    // aggregate to store temporary data during batch-processing
    struct image_resource_tmp_data_t
    {
        uint64_t                  resource_size       = 0;
        VkDeviceSize              staging_offset      = 0;
        VkImage                   resolve_image       = VK_NULL_HANDLE;
        VkDeviceMemory            resolve_memory      = VK_NULL_HANDLE;
        VkImageView               resolve_image_view  = VK_NULL_HANDLE;
        VkImageView               ms_image_view       = VK_NULL_HANDLE;
        VkImage                   scaled_image        = VK_NULL_HANDLE;
        VkDeviceMemory            scaled_image_memory = VK_NULL_HANDLE;
        bool                      use_blit            = false;
        bool                      scaling_supported   = false;
        VkExtent3D                scaled_extent       = {};
        VkImageAspectFlags        transition_aspect   = VK_IMAGE_ASPECT_NONE;
        std::vector<VkDeviceSize> level_sizes;

        VkDevice                            device = VK_NULL_HANDLE;
        graphics::VulkanInjectedDeviceCalls device_table;

        image_resource_tmp_data_t& operator=(image_resource_tmp_data_t other)
        {
            std::swap(resource_size, other.resource_size);
            std::swap(staging_offset, other.staging_offset);
            std::swap(resolve_image, other.resolve_image);
            std::swap(resolve_memory, other.resolve_memory);
            std::swap(resolve_image_view, other.resolve_image_view);
            std::swap(ms_image_view, other.ms_image_view);
            std::swap(scaled_image, other.scaled_image);
            std::swap(scaled_image_memory, other.scaled_image_memory);
            std::swap(use_blit, other.use_blit);
            std::swap(scaling_supported, other.scaling_supported);
            std::swap(scaled_extent, other.scaled_extent);
            std::swap(transition_aspect, other.transition_aspect);
            std::swap(level_sizes, other.level_sizes);
            std::swap(device, other.device);
            std::swap(device_table, other.device_table);
            return *this;
        }

        ~image_resource_tmp_data_t()
        {
            if (device_table.IsValid() && device != VK_NULL_HANDLE)
            {
                auto injected = device_table.Open();
                if (resolve_image != VK_NULL_HANDLE)
                {
                    injected->DestroyImage(device, resolve_image, nullptr);
                    injected->FreeMemory(device, resolve_memory, nullptr);
                }

                // Image views created by the render-pass resolve path (null for the transfer path).
                if (resolve_image_view != VK_NULL_HANDLE)
                {
                    injected->DestroyImageView(device, resolve_image_view, nullptr);
                }
                if (ms_image_view != VK_NULL_HANDLE)
                {
                    injected->DestroyImageView(device, ms_image_view, nullptr);
                }

                if (scaled_image != VK_NULL_HANDLE)
                {
                    injected->DestroyImage(device, scaled_image, nullptr);
                    injected->FreeMemory(device, scaled_image_memory, nullptr);
                }
            }
        }
    };
    std::vector<image_resource_tmp_data_t> tmp_data(image_resources.size());
    VkDeviceSize                           current_batch_size = 0;

    // start with entire range
    std::vector<std::pair<uint32_t, uint32_t>> batch_ranges = { { 0, static_cast<uint32_t>(image_resources.size()) } };

    // iterate inputs, determine sizes, split into batches
    for (uint32_t i = 0; i < image_resources.size(); ++i)
    {
        const auto& img = image_resources[i];

        // allow temporary data to cleanup after itself
        tmp_data[i].device       = device_;
        tmp_data[i].device_table = device_table_;

        VkFormat dst_format = img.dst_format != VK_FORMAT_UNDEFINED ? img.dst_format : img.format;

        GFXRECON_ASSERT(img.level_count <=
                        1 + floor(log2(std::max(std::max(img.extent.width, img.extent.height), img.extent.depth))));
        GFXRECON_ASSERT((img.aspect == VK_IMAGE_ASPECT_COLOR_BIT) || (img.aspect == VK_IMAGE_ASPECT_DEPTH_BIT) ||
                        (img.aspect == VK_IMAGE_ASPECT_STENCIL_BIT));

        bool blit_supported = IsBlitSupported(img.format, img.tiling, dst_format, nullptr, img.queue_family_indices);
        tmp_data[i].scaling_supported = IsScalingSupported(
            img.format, img.tiling, dst_format, img.type, img.extent, img.scale, img.queue_family_indices);

        const bool scale_requested = (img.scale[0] != 1.0f) || (img.scale[1] != 1.0f);

        tmp_data[i].use_blit =
            (img.format != dst_format && blit_supported) || (scale_requested && tmp_data[i].scaling_supported);
        tmp_data[i].scaled_extent = graphics::ScaleExtent3DNoDepth(img.extent, img.scale);

        uint64_t resource_size = img.resource_size;

        if (img.external_format)
        {
            resource_size = img.size;
            tmp_data[i].level_sizes.push_back(resource_size);
        }
        else if (resource_size == 0 || img.level_sizes == nullptr)
        {
            // GetImageResourceSizesOptimal should not be used by dump resources. For the dump resources code path the
            // subresources' sizes should be already acquired by a call to GetImageSubresourceSizesDumpResources
            GFXRECON_ASSERT(!img.dump_resources);
            resource_size = GetImageResourceSizesOptimal(tmp_data[i].use_blit ? dst_format : img.format,
                                                         tmp_data[i].use_blit ? tmp_data[i].scaled_extent : img.extent,
                                                         img.level_count,
                                                         img.layer_count,
                                                         img.tiling,
                                                         img.aspect,
                                                         nullptr,
                                                         &tmp_data[i].level_sizes);
        }

        VkDeviceSize aligned_batch_offset = current_batch_size;
        if (!img.external_format)
        {
            const VkFormat     copy_format    = tmp_data[i].use_blit ? dst_format : img.format;
            const VkDeviceSize copy_alignment = GetBufferImageCopyOffsetAlignment(copy_format, img.aspect);
            aligned_batch_offset              = AlignBufferOffset(current_batch_size, copy_alignment);
        }

        if (resource_size > staging_buffer_size)
        {
            // we need a bigger boat
            staging_buffer_size = resource_size;
        }

        if (aligned_batch_offset + resource_size > staging_buffer_size)
        {
            // end current batch, start next
            auto& current_batch  = batch_ranges.back();
            current_batch.second = i;

            auto& next_batch   = batch_ranges.emplace_back(i, static_cast<uint32_t>(image_resources.size()));
            current_batch_size = 0;
        }
        else
        {
            current_batch_size = aligned_batch_offset;
        }

        tmp_data[i].resource_size  = resource_size;
        tmp_data[i].staging_offset = current_batch_size;
        current_batch_size += resource_size;
    } // image_resources, 1st batch-splitting pass

    auto injected = device_table_.Open();

    VkResult result = CreateStagingBuffer(staging_buffer_size);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR(
            "%s: could not create a staging-buffer of size: %d kB", __func__, staging_buffer_size >> 10U);
        return result;
    }

    VkResult last_error = VK_SUCCESS;

    // Without a default queue family the device has no suitable one for any image.
    if (GetQueue(image_queue_family_index_, 0) == VK_NULL_HANDLE)
    {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // accumulate timing data
    uint32_t gpu_micros = 0, cpu_micros = 0;

    for (const auto& [start_idx, end_idx] : batch_ranges)
    {
        auto start_time = std::chrono::high_resolution_clock::now();

        // The images of a batch are recorded into one command-buffer for each queue family they are read on. That
        // is a single one, unless an image was created with VK_SHARING_MODE_CONCURRENT without the default family.
        std::unordered_map<uint32_t, VkCommandBuffer> command_buffer_map;

        // iterate over current batch
        for (uint32_t i = start_idx; i < end_idx; ++i)
        {
            const auto& img = image_resources[i];

            const uint32_t queue_family_index = SelectImageQueueFamily(img.queue_family_indices);
            if (queue_family_index == VK_QUEUE_FAMILY_IGNORED)
            {
                GFXRECON_LOG_ERROR_ONCE("Images with concurrent sharing mode cannot be read when none of their queue "
                                        "families is enabled on the device");
                last_error = VK_ERROR_INITIALIZATION_FAILED;

                // free temporary resource, continue
                tmp_data[i] = {};
                continue;
            }

            const bool queue_family_is_graphics = QueueFamilySupportsGraphics(queue_family_flags_, queue_family_index);

            // Blits are graphics-only commands and are never selected without a graphics family (IsBlitSupported),
            // such images are read in their own format instead.
            GFXRECON_ASSERT(queue_family_is_graphics || !tmp_data[i].use_blit);

            // Resolves are graphics-only commands too. Copies of depth and stencil aspects need a graphics queue as
            // well, unless maintenance10 is enabled, which is not relied upon here.
            const bool needs_graphics = (img.sample_count != VK_SAMPLE_COUNT_1_BIT) ||
                                        (img.aspect == VK_IMAGE_ASPECT_DEPTH_BIT) ||
                                        (img.aspect == VK_IMAGE_ASPECT_STENCIL_BIT);

            if (needs_graphics && !queue_family_is_graphics)
            {
                GFXRECON_LOG_ERROR_ONCE("Images that are multisampled or have a depth/stencil aspect cannot be read: "
                                        "the device, or the queue families of an image with concurrent sharing "
                                        "mode, have no enabled graphics queue family");
                last_error = VK_ERROR_FEATURE_NOT_PRESENT;

                // free temporary resource, continue
                tmp_data[i] = {};
                continue;
            }

            VkCommandBuffer command_buffer = VK_NULL_HANDLE;
            if (const auto cmd_buf_it = command_buffer_map.find(queue_family_index);
                cmd_buf_it != command_buffer_map.end())
            {
                command_buffer = cmd_buf_it->second;
            }
            else
            {
                command_buffer = CreateCommandBufferAndBegin(queue_family_index);
                if (command_buffer == VK_NULL_HANDLE)
                {
                    return VK_ERROR_INITIALIZATION_FAILED;
                }
                command_buffer_map[queue_family_index] = command_buffer;
            }

            VkImage copy_image = img.image;

            if (img.sample_count != VK_SAMPLE_COUNT_1_BIT)
            {
                switch (SelectResolveMethod(instance_table_,
                                            physical_device_,
                                            img.format,
                                            img.tiling,
                                            physical_device_features_info_,
                                            device_version_extension_info_))
                {
                    case MultisampleResolveMethod::kTransfer:
                        result = TransferResolve(command_buffer,
                                                 img.image,
                                                 img.format,
                                                 img.type,
                                                 img.tiling,
                                                 img.extent,
                                                 img.layer_count,
                                                 img.layout,
                                                 &tmp_data[i].resolve_image,
                                                 &tmp_data[i].resolve_memory);
                        break;

                    case MultisampleResolveMethod::kRenderPass:
                        result = RenderPassResolve(command_buffer,
                                                   img.image,
                                                   img.format,
                                                   img.type,
                                                   img.tiling,
                                                   img.extent,
                                                   img.layer_count,
                                                   img.layout,
                                                   img.aspect,
                                                   &tmp_data[i].resolve_image,
                                                   &tmp_data[i].resolve_memory,
                                                   &tmp_data[i].resolve_image_view,
                                                   &tmp_data[i].ms_image_view);
                        break;

                    case MultisampleResolveMethod::kUnsupported:
                        GFXRECON_LOG_WARNING_ONCE("Multisampled images with format %s cannot be resolved",
                                                  util::ToString(img.format).c_str());
                        return VK_ERROR_FEATURE_NOT_PRESENT;
                }

                if (result != VK_SUCCESS)
                {
                    last_error = result;

                    // free temporary resource, continue
                    tmp_data[i] = {};
                    continue;
                }

                GFXRECON_ASSERT(tmp_data[i].resolve_image != VK_NULL_HANDLE);
                copy_image = tmp_data[i].resolve_image;
            }

            tmp_data[i].transition_aspect = img.aspect;
            if ((img.aspect == VK_IMAGE_ASPECT_DEPTH_BIT) || (img.aspect == VK_IMAGE_ASPECT_STENCIL_BIT))
            {
                // Depth and stencil aspects need to be transitioned together, so get full aspect
                // mask for image.
                tmp_data[i].transition_aspect = GetFormatAspects(img.format);
            }

            if (img.sample_count == VK_SAMPLE_COUNT_1_BIT && img.layout != VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL)
            {
                TransitionImageToTransferOptimal(command_buffer,
                                                 img.image,
                                                 img.layout,
                                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                                 tmp_data[i].transition_aspect,
                                                 img.base_layer,
                                                 img.layer_count);
            }

            VkFormat dst_format = img.dst_format != VK_FORMAT_UNDEFINED ? img.dst_format : img.format;

            // Blit image to change dimensions or convert format
            if (tmp_data[i].use_blit)
            {
                result = BlitImage(command_buffer,
                                   copy_image,
                                   img.format,
                                   dst_format,
                                   img.type,
                                   img.tiling,
                                   img.extent,
                                   tmp_data[i].scaling_supported ? tmp_data[i].scaled_extent : img.extent,
                                   img.level_count,
                                   img.layer_count,
                                   img.aspect,
                                   tmp_data[i].scaling_supported ? img.scale : std::array<float, 2>{ 1.0f, 1.0f },
                                   img.base_layer,
                                   tmp_data[i].scaled_image,
                                   tmp_data[i].scaled_image_memory);

                if (result != VK_SUCCESS)
                {
                    last_error = result;

                    // free temporary resource, continue
                    tmp_data[i] = {};
                    continue;
                }

                GFXRECON_ASSERT(tmp_data[i].scaled_image != VK_NULL_HANDLE);
                copy_image = tmp_data[i].scaled_image;
            }

            if (!img.external_format)
            {
                CopyImageToBuffer(command_buffer,
                                  copy_image,
                                  tmp_data[i].use_blit ? dst_format : img.format,
                                  img.type,
                                  staging_buffer_.buffer,
                                  tmp_data[i].staging_offset,
                                  tmp_data[i].scaling_supported ? tmp_data[i].scaled_extent : img.extent,
                                  img.level_count,
                                  img.layer_count,
                                  img.aspect,
                                  img.level_sizes != nullptr ? *img.level_sizes : tmp_data[i].level_sizes,
                                  img.dump_resources,
                                  tmp_data[i].use_blit ? 0 : img.base_layer);
            }

            // Cache flushing barrier. Make results visible to host
            VkBufferMemoryBarrier buffer_barrier;
            buffer_barrier.sType               = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
            buffer_barrier.pNext               = nullptr;
            buffer_barrier.srcAccessMask       = VK_ACCESS_TRANSFER_WRITE_BIT;
            buffer_barrier.dstAccessMask       = VK_ACCESS_HOST_READ_BIT;
            buffer_barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            buffer_barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            buffer_barrier.buffer              = staging_buffer_.buffer;
            buffer_barrier.offset              = 0;
            buffer_barrier.size                = VK_WHOLE_SIZE;

            injected->CmdPipelineBarrier(command_buffer,
                                         VK_PIPELINE_STAGE_TRANSFER_BIT,
                                         VK_PIPELINE_STAGE_HOST_BIT,
                                         0,
                                         0,
                                         nullptr,
                                         1,
                                         &buffer_barrier,
                                         0,
                                         nullptr);

            if ((img.sample_count == VK_SAMPLE_COUNT_1_BIT) && (img.layout != VK_IMAGE_LAYOUT_UNDEFINED) &&
                (img.layout != VK_IMAGE_LAYOUT_PREINITIALIZED) && (img.layout != VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL))
            {
                TransitionImageFromTransferOptimal(command_buffer,
                                                   img.image,
                                                   VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                                   img.layout,
                                                   tmp_data[i].transition_aspect,
                                                   img.base_layer,
                                                   img.layer_count);
            }
        } // current batch, record commands

        // submit recorded command-buffer(s)
        for (const auto& [queue_family_index, command_buffer] : command_buffer_map)
        {
            const VkQueue queue = GetQueue(queue_family_index, 0);
            if (queue == VK_NULL_HANDLE)
            {
                return VK_ERROR_INITIALIZATION_FAILED;
            }
            SubmitCommandBuffer(command_buffer, queue);
        }

        result = MapStagingMemory(staging_buffer_.mem);
        if (result != VK_SUCCESS)
        {
            return result;
        }

        // guarantees that all device writes are now visible to host
        InvalidateStagingMemory(staging_buffer_.mem);

        gpu_micros += std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() -
                                                                            start_time)
                          .count();

        // consume staging-buffer, cleanup temporary resources
        for (uint32_t i = start_idx; i < end_idx; ++i)
        {
            const auto& img = image_resources[i];
            auto*       out_ptr =
                tmp_data[i].resource_size > 0
                          ? reinterpret_cast<const uint8_t*>(staging_buffer_.mem.mapped_ptr) + tmp_data[i].staging_offset
                          : nullptr;
            if (call_back)
            {
                call_back(img, out_ptr, tmp_data[i].resource_size);
            }

            // free potential temporary resources
            tmp_data[i] = {};
        } // current batch, consume staging-buffer

        UnmapStagingMemory(staging_buffer_.mem);

        auto batch_micros = std::chrono::duration_cast<std::chrono::microseconds>(
                                std::chrono::high_resolution_clock::now() - start_time)
                                .count();
        cpu_micros += batch_micros - gpu_micros;
    } // batch_ranges
    GFXRECON_LOG_DEBUG("gpu: %d ms - cpu: %d ms", gpu_micros / 1000, cpu_micros / 1000);
    return last_error;
}

VkResult VulkanResourcesUtil::ReadImageResource(const VulkanResourcesUtil::ImageResource& image_resource,
                                                std::vector<uint8_t>&                     out_data)
{
    return ReadImageResources(
        { image_resource },
        [&out_data](const ImageResource& img, const void* data, size_t num_bytes) {
            if (data != nullptr)
            {
                const auto* ptr = reinterpret_cast<const uint8_t*>(data);
                out_data.clear();
                out_data.insert(out_data.end(), ptr, ptr + num_bytes);
            }
        },
        0);
}

VkResult VulkanResourcesUtil::ReadFromBufferResource(VkBuffer                  buffer,
                                                     uint64_t                  size,
                                                     uint64_t                  offset,
                                                     std::vector<uint8_t>&     data,
                                                     std::span<const uint32_t> queue_family_indices)
{
    GFXRECON_ASSERT(buffer != VK_NULL_HANDLE);
    GFXRECON_ASSERT(size);

    // All helper functions called from here Open() scopes to issue api calls. Opening a scope here should avoid
    // triggering multiple callbacks
    util::MarkInjectedCommandsHelper injected_commands_scope;

    const uint32_t queue_family_index = SelectBufferQueueFamily(queue_family_indices);

    VkQueue queue = GetQueue(queue_family_index, 0);
    if (queue == VK_NULL_HANDLE)
    {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    VkResult result = CreateStagingBuffer(static_cast<VkDeviceSize>(size));
    if (result != VK_SUCCESS)
    {
        return result;
    }

    VkCommandBuffer command_buffer = CreateCommandBufferAndBegin(queue_family_index);
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);
    if (command_buffer == VK_NULL_HANDLE)
    {
        return VK_ERROR_UNKNOWN;
    }

    CopyBuffer(command_buffer, buffer, staging_buffer_.buffer, size, offset, 0);

    result = SubmitCommandBuffer(command_buffer, queue);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    result = MapStagingMemory(staging_buffer_.mem);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    data.resize(static_cast<size_t>(size));

    InvalidateStagingMemory(staging_buffer_.mem);
    util::platform::MemoryCopy(data.data(), static_cast<size_t>(size), staging_buffer_.mem.mapped_ptr, size);

    return result;
}

VkResult VulkanResourcesUtil::ReadFromTensorResource(VkTensorARM                   tensor,
                                                     const VkTensorDescriptionARM* desc,
                                                     std::vector<uint8_t>&         data,
                                                     std::span<const uint32_t>     queue_family_indices)
{
    GFXRECON_ASSERT(tensor != VK_NULL_HANDLE);
    GFXRECON_ASSERT(desc != nullptr);

    if (desc == nullptr)
    {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    constexpr VkFormatFeatureFlags2 required_features =
        VK_FORMAT_FEATURE_2_TRANSFER_SRC_BIT | VK_FORMAT_FEATURE_2_TRANSFER_DST_BIT;
    if (!TensorFormatSupportsFeatures(&instance_table_, physical_device_, desc, required_features))
    {
        GFXRECON_LOG_WARNING(
            "Skipping tensor resource snapshot: format does not support tensor transfer source and destination "
            "operations for the requested tiling");
        return VK_ERROR_FEATURE_NOT_PRESENT;
    }

    const uint32_t queue_family_index = SelectBufferQueueFamily(queue_family_indices);

    const VkQueue queue = GetQueue(queue_family_index, 0);
    if (queue == VK_NULL_HANDLE)
    {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    VkTensorDescriptionARM staging_desc = *desc;
    staging_desc.usage                  = VK_TENSOR_USAGE_TRANSFER_DST_BIT_ARM;

    VkResult result = CreateStagingTensor(&staging_desc);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    VkCommandBuffer command_buffer = CreateCommandBufferAndBegin(queue_family_index);
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE);
    if (command_buffer == VK_NULL_HANDLE)
    {
        return VK_ERROR_UNKNOWN;
    }

    VkTensorCopyARM copy_region = { VK_STRUCTURE_TYPE_TENSOR_COPY_ARM };
    copy_region.dimensionCount  = 0;
    copy_region.pSrcOffset      = nullptr;
    copy_region.pDstOffset      = nullptr;
    copy_region.pExtent         = nullptr;

    auto injected = device_table_.Open();

    VkCopyTensorInfoARM copy_info = { VK_STRUCTURE_TYPE_COPY_TENSOR_INFO_ARM };
    copy_info.srcTensor           = tensor;
    copy_info.dstTensor           = staging_tensor_.tensor;
    copy_info.regionCount         = 1;
    copy_info.pRegions            = &copy_region;
    injected->CmdCopyTensorARM(command_buffer, &copy_info);

    // Make the TRANSFER_WRITE to the staging tensor visible to the host before readback.
    VkMemoryBarrier memory_barrier = { VK_STRUCTURE_TYPE_MEMORY_BARRIER };
    memory_barrier.srcAccessMask   = VK_ACCESS_TRANSFER_WRITE_BIT;
    memory_barrier.dstAccessMask   = VK_ACCESS_HOST_READ_BIT;
    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_HOST_BIT,
                                 0,
                                 1,
                                 &memory_barrier,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr);

    result = SubmitCommandBuffer(command_buffer, queue);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    result = MapStagingMemory(staging_tensor_.mem);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    data.resize(static_cast<size_t>(staging_tensor_.mem.size));
    InvalidateStagingMemory(staging_tensor_.mem);
    util::platform::MemoryCopy(
        data.data(), staging_tensor_.mem.size, staging_tensor_.mem.mapped_ptr, staging_tensor_.mem.size);
    return VK_SUCCESS;
}

void VulkanResourcesUtil::ReadBufferResources(const std::vector<BufferResource>& buffer_resources,
                                              const VulkanResourcesUtil::ReadBufferResourcesCallbackFn& callback,
                                              size_t staging_buffer_size)
{
    if (buffer_resources.empty())
    {
        return;
    }
    std::vector<VkDeviceSize> staging_offsets(buffer_resources.size());

    uint32_t current_batch_size = 0;

    // start with entire range
    std::vector<std::pair<uint32_t, uint32_t>> batch_ranges = { { 0, static_cast<uint32_t>(buffer_resources.size()) } };

    for (uint32_t i = 0; i < buffer_resources.size(); ++i)
    {
        const auto& buffer_resource = buffer_resources[i];

        if (buffer_resource.size > staging_buffer_size)
        {
            // we need a bigger boat
            staging_buffer_size = buffer_resource.size;
        }

        if (current_batch_size + buffer_resource.size > staging_buffer_size)
        {
            // end current batch, start next
            auto& current_batch  = batch_ranges.back();
            current_batch.second = i;

            batch_ranges.emplace_back(i, static_cast<uint32_t>(buffer_resources.size()));
            current_batch_size = 0;
        }

        staging_offsets[i] = current_batch_size;
        current_batch_size += buffer_resource.size;
    } // buffer_resources, split into batches

    VkResult result = CreateStagingBuffer(staging_buffer_size);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR(
            "%s: could not create a staging-buffer of size: %d kB", __func__, staging_buffer_size >> 10U);
        return;
    }

    // Without a default queue family the device has no suitable one for any buffer.
    if (GetQueue(transfer_queue_family_index_, 0) == VK_NULL_HANDLE)
    {
        GFXRECON_ASSERT(false);
        return;
    }

    for (const auto& [start_idx, end_idx] : batch_ranges)
    {
        auto start_time = std::chrono::high_resolution_clock::now();

        // The buffers of a batch are recorded into one command-buffer for each queue family they are read on. That
        // is a single one, unless a buffer was created with VK_SHARING_MODE_CONCURRENT without the default family.
        std::unordered_map<uint32_t, VkCommandBuffer> command_buffer_map;

        // iterate over current batch
        for (uint32_t i = start_idx; i < end_idx; ++i)
        {
            const auto& buf = buffer_resources[i];

            const uint32_t queue_family_index = SelectBufferQueueFamily(buf.queue_family_indices);
            if (queue_family_index == VK_QUEUE_FAMILY_IGNORED)
            {
                // Not read, and thus not given to the callback either.
                GFXRECON_LOG_ERROR_ONCE("Buffers with concurrent sharing mode cannot be read when none of their queue "
                                        "families is enabled on the device");
                continue;
            }

            VkCommandBuffer command_buffer = VK_NULL_HANDLE;
            if (const auto cmd_buf_it = command_buffer_map.find(queue_family_index);
                cmd_buf_it != command_buffer_map.end())
            {
                command_buffer = cmd_buf_it->second;
            }
            else
            {
                command_buffer = CreateCommandBufferAndBegin(queue_family_index);
                if (command_buffer == VK_NULL_HANDLE)
                {
                    GFXRECON_ASSERT(false);
                    return;
                }
                command_buffer_map[queue_family_index] = command_buffer;
            }

            CopyBuffer(command_buffer, buf.buffer, staging_buffer_.buffer, buf.size, buf.offset, staging_offsets[i]);
        }

        // submit recorded command-buffer(s)
        for (const auto& [queue_family_index, command_buffer] : command_buffer_map)
        {
            // Cache flushing barrier. Make results visible to host
            VkBufferMemoryBarrier buffer_barrier;
            buffer_barrier.sType               = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
            buffer_barrier.pNext               = nullptr;
            buffer_barrier.srcAccessMask       = VK_ACCESS_TRANSFER_WRITE_BIT;
            buffer_barrier.dstAccessMask       = VK_ACCESS_HOST_READ_BIT;
            buffer_barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            buffer_barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            buffer_barrier.buffer              = staging_buffer_.buffer;
            buffer_barrier.offset              = 0;
            buffer_barrier.size                = VK_WHOLE_SIZE;

            auto injected = device_table_.Open();
            injected->CmdPipelineBarrier(command_buffer,
                                         VK_PIPELINE_STAGE_TRANSFER_BIT,
                                         VK_PIPELINE_STAGE_HOST_BIT,
                                         0,
                                         0,
                                         nullptr,
                                         1,
                                         &buffer_barrier,
                                         0,
                                         nullptr);

            const VkQueue queue = GetQueue(queue_family_index, 0);
            if (queue == VK_NULL_HANDLE)
            {
                GFXRECON_ASSERT(false);
                return;
            }
            SubmitCommandBuffer(command_buffer, queue);
        }

        result = MapStagingMemory(staging_buffer_.mem);
        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("%s: could not map staging-buffer", __func__);
            return;
        }

        // guarantees that all device writes are now visible to host
        InvalidateStagingMemory(staging_buffer_.mem);

        // consume staging-buffer
        for (uint32_t i = start_idx; i < end_idx; ++i)
        {
            const auto& buf     = buffer_resources[i];
            auto*       out_ptr = reinterpret_cast<const uint8_t*>(staging_buffer_.mem.mapped_ptr) + staging_offsets[i];

            // A buffer that could not be read has no data in the staging buffer.
            const bool was_read = (SelectBufferQueueFamily(buf.queue_family_indices) != VK_QUEUE_FAMILY_IGNORED);
            if (callback && was_read)
            {
                callback(buf, out_ptr);
            }
        } // current batch, consume staging-buffer

        GFXRECON_LOG_DEBUG("%s: batch done: %d - %d (%zu)", __func__, start_idx, end_idx, buffer_resources.size());
    }
}

bool GetIntersectForSparseMemoryBind(VkDeviceSize               new_bind_resource_offset,
                                     VkDeviceSize               new_bind_resource_size,
                                     VkDeviceSize               existing_bind_resource_offset,
                                     VkDeviceSize               existing_bind_resource_size,
                                     VkDeviceSize&              intersection_resource_offset,
                                     VkDeviceSize&              intersection_resource_size,
                                     std::vector<VkDeviceSize>& remaining_resource_offsets,
                                     std::vector<VkDeviceSize>& remaining_resource_sizes,
                                     bool&                      new_bind_range_include_existing_bind_tange,
                                     bool&                      existing_bind_range_include_new_bind_tange)
{
    bool         intersection_exist = false;
    VkDeviceSize intersection_start = std::max(new_bind_resource_offset, existing_bind_resource_offset);
    VkDeviceSize intersection_end   = std::min(new_bind_resource_offset + new_bind_resource_size,
                                             existing_bind_resource_offset + existing_bind_resource_size);

    existing_bind_range_include_new_bind_tange = false;
    new_bind_range_include_existing_bind_tange = false;

    if (intersection_start < intersection_end)
    {
        intersection_exist           = true;
        intersection_resource_offset = intersection_start;
        intersection_resource_size   = intersection_end - intersection_start;

        if ((intersection_resource_offset == new_bind_resource_offset) &&
            (intersection_resource_size == new_bind_resource_size))
        {
            existing_bind_range_include_new_bind_tange = true;
        }

        if ((intersection_resource_offset == existing_bind_resource_offset) &&
            (intersection_resource_size == existing_bind_resource_size))
        {
            new_bind_range_include_existing_bind_tange = true;
        }

        if (intersection_resource_offset > existing_bind_resource_offset)
        {
            remaining_resource_offsets.push_back(existing_bind_resource_offset);
            remaining_resource_sizes.push_back(intersection_resource_offset - existing_bind_resource_offset);
        }

        if ((intersection_resource_offset + intersection_resource_size) <
            (existing_bind_resource_offset + existing_bind_resource_size))
        {
            remaining_resource_offsets.push_back(intersection_resource_offset + intersection_resource_size);
            remaining_resource_sizes.push_back((existing_bind_resource_offset + existing_bind_resource_size) -
                                               (intersection_resource_offset + intersection_resource_size));
        }
    }

    return intersection_exist;
}

void UpdateSparseMemoryBindMap(std::map<VkDeviceSize, VkSparseMemoryBind>& sparse_memory_bind_map,
                               const VkSparseMemoryBind&                   new_sparse_memory_bind)
{
    std::vector<VkSparseMemoryBind> all_remaining_existing_bind_ranges{};
    std::vector<VkSparseMemoryBind> delete_existing_bind_ranges{};

    VkDeviceSize search_key = new_sparse_memory_bind.resourceOffset + new_sparse_memory_bind.size;
    auto         iterator   = sparse_memory_bind_map.lower_bound(search_key);
    bool         is_intersected_with_any_existing_bind = false;

    bool ignored = false;

    if ((sparse_memory_bind_map.size() != 0) && (iterator != sparse_memory_bind_map.begin()))
    {
        for (auto item = sparse_memory_bind_map.begin(); item != iterator; item++)
        {
            VkDeviceSize              intersection_resource_offset, intersection_resource_size;
            std::vector<VkDeviceSize> remaining_resource_offsets, remaining_resource_sizes;
            bool new_bind_range_include_existing_bind_tange, existing_bind_range_include_new_bind_tange;

            bool is_intersected = GetIntersectForSparseMemoryBind(new_sparse_memory_bind.resourceOffset,
                                                                  new_sparse_memory_bind.size,
                                                                  item->second.resourceOffset,
                                                                  item->second.size,
                                                                  intersection_resource_offset,
                                                                  intersection_resource_size,
                                                                  remaining_resource_offsets,
                                                                  remaining_resource_sizes,
                                                                  new_bind_range_include_existing_bind_tange,
                                                                  existing_bind_range_include_new_bind_tange);

            if (is_intersected)
            {
                is_intersected_with_any_existing_bind = false;

                VkSparseMemoryBind add_sparse_memory_bind = { 0, 0, item->second.memory, 0, item->second.flags };
                GFXRECON_ASSERT(item->second.flags == new_sparse_memory_bind.flags);

                uint32_t index = 0;
                for (auto& bind_offset : remaining_resource_offsets)
                {
                    add_sparse_memory_bind.resourceOffset = bind_offset;
                    add_sparse_memory_bind.size           = remaining_resource_sizes[index];
                    add_sparse_memory_bind.memoryOffset =
                        item->second.memoryOffset + bind_offset - item->second.resourceOffset;
                    all_remaining_existing_bind_ranges.push_back(add_sparse_memory_bind);

                    index++;
                }

                delete_existing_bind_ranges.push_back(item->second);
            }
        }
    }

    if (is_intersected_with_any_existing_bind)
    {
        for (auto& delete_item : delete_existing_bind_ranges)
        {
            sparse_memory_bind_map.erase(delete_item.resourceOffset);
        }

        size_t index = 0, remaining_range_base = 0;

        for (auto add_item : all_remaining_existing_bind_ranges)
        {
            sparse_memory_bind_map[add_item.resourceOffset] = add_item;
        }
    }

    if (new_sparse_memory_bind.memory != VK_NULL_HANDLE)
    {
        sparse_memory_bind_map[new_sparse_memory_bind.resourceOffset] = new_sparse_memory_bind;
    }
}

void GetIntersectForSparseImageMemoryBind(const VkSparseImageMemoryBind&        old_bind,
                                          const VkSparseImageMemoryBind&        new_bind,
                                          std::vector<VkSparseImageMemoryBind>& new_binds,
                                          std::vector<VkOffset3D>&              removed_binds)
{
    const VkOffset3D& old_offset = old_bind.offset;
    const VkExtent3D& old_extent = old_bind.extent;
    const VkOffset3D& new_offset = new_bind.offset;
    const VkExtent3D& new_extent = new_bind.extent;

    // If there is no intersection, we can stop
    if ((old_offset.x + old_extent.width <= new_offset.x || new_offset.x + new_extent.width <= old_offset.x) ||
        (old_offset.y + old_extent.height <= new_offset.y || new_offset.y + new_extent.height <= old_offset.y) ||
        (old_offset.z + old_extent.depth <= new_offset.z || new_offset.z + new_extent.depth <= old_offset.z))
    {
        return;
    }

    // If there is an intersection, no matter the type, the old binding will have to be removed
    removed_binds.push_back(old_offset);

    // Check for each possible "slice" of the old 3D rectangular binding if the binding is overriden or must be kept.
    // If the binding must be kept, a new bind structure is added

    if (old_offset.x < new_offset.x)
    {
        VkSparseImageMemoryBind bind = old_bind;
        bind.extent.width            = new_offset.x - old_offset.x;
        new_binds.push_back(bind);
    }

    if (old_offset.x + old_extent.width > new_offset.x + new_extent.width)
    {
        VkSparseImageMemoryBind bind = old_bind;
        bind.offset.x                = new_offset.x + new_extent.width;
        bind.extent.width            = old_offset.x + old_extent.width - bind.offset.x;
        new_binds.push_back(bind);
    }

    if (old_offset.y < new_offset.y)
    {
        VkSparseImageMemoryBind bind = old_bind;
        bind.offset.x                = std::max(new_offset.x, old_offset.x);
        bind.extent.width            = std::min(new_extent.width, old_offset.x + old_extent.width - bind.offset.x);
        bind.extent.height           = new_offset.y - old_offset.y;
        new_binds.push_back(bind);
    }

    if (old_offset.y + old_extent.height > new_offset.y + new_extent.height)
    {
        VkSparseImageMemoryBind bind = old_bind;
        bind.offset.x                = std::max(new_offset.x, old_offset.x);
        bind.offset.y                = new_offset.y + new_extent.height;
        bind.extent.width            = std::min(new_extent.width, old_offset.x + old_extent.width - bind.offset.x);
        bind.extent.height           = old_offset.y + old_extent.height - bind.offset.y;
        new_binds.push_back(bind);
    }

    if (old_offset.z < new_offset.z)
    {
        VkSparseImageMemoryBind bind = old_bind;
        bind.offset.x                = std::max(new_offset.x, old_offset.x);
        bind.offset.y                = std::max(new_offset.y, old_offset.y);
        bind.extent.width            = std::min(new_extent.width, old_offset.x + old_extent.width - bind.offset.x);
        bind.extent.height           = std::min(new_extent.height, old_offset.y + old_extent.height - bind.offset.y);
        bind.extent.depth            = new_offset.z - old_offset.z;
        new_binds.push_back(bind);
    }

    if (old_offset.z + old_extent.depth > new_offset.z + new_extent.depth)
    {
        VkSparseImageMemoryBind bind = old_bind;
        bind.offset.x                = std::max(new_offset.x, old_offset.x);
        bind.offset.y                = std::max(new_offset.y, old_offset.y);
        bind.offset.z                = new_offset.z + new_extent.depth;
        bind.extent.width            = std::min(new_extent.width, old_offset.x + old_extent.width - bind.offset.x);
        bind.extent.height           = std::min(new_extent.height, old_offset.y + old_extent.height - bind.offset.y);
        bind.extent.depth            = old_offset.z + old_extent.depth - bind.offset.z;
        new_binds.push_back(bind);
    }
}

void UpdateSparseImageMemoryBindMap(VulkanSubresourceSparseImageMemoryBindMap& sparse_image_memory_bind_map,
                                    const VkSparseImageMemoryBind&             new_bind)
{
    // First we want to search for bound VkImageSubresource that may intersect with the new range
    // (we'll care about <x,y,z> later)
    // The aspect mask is a bit particular as it is a bit field...

    std::vector<VkImageSubresource> intersecting_subresources;

    VkImageSubresource search_key = new_bind.subresource;
    search_key.aspectMask         = 0;

    auto iterator = sparse_image_memory_bind_map.lower_bound(search_key);
    for (; iterator != sparse_image_memory_bind_map.end() && iterator->first.arrayLayer == search_key.arrayLayer &&
           iterator->first.mipLevel == search_key.mipLevel;
         ++iterator)
    {
        if (iterator->first.aspectMask & new_bind.subresource.aspectMask)
        {
            intersecting_subresources.push_back(iterator->first);
        }
    }

    // If there is no intersecting subresource, we can just add the new bind
    if (intersecting_subresources.empty())
    {
        sparse_image_memory_bind_map[new_bind.subresource][new_bind.offset] = new_bind;
        return;
    }

    // Otherwise, go over the subresources that needs to be updated
    for (VkImageSubresource subresource : intersecting_subresources)
    {
        // We may need to split the subresource depending on the aspectMask
        VkImageAspectFlags aspect_mask = (subresource.aspectMask & new_bind.subresource.aspectMask);
        if (aspect_mask != subresource.aspectMask)
        {
            VkImageSubresource subresource_in            = subresource;
            subresource_in.aspectMask                    = aspect_mask;
            sparse_image_memory_bind_map[subresource_in] = sparse_image_memory_bind_map[subresource];

            VkImageSubresource subresource_out            = subresource;
            subresource_out.aspectMask                    = subresource.aspectMask ^ aspect_mask;
            sparse_image_memory_bind_map[subresource_out] = sparse_image_memory_bind_map[subresource];

            subresource.aspectMask = aspect_mask;
        }

        // Update the bound range depending on the offset and size

        VulkanOffset3DSparseImageMemoryBindMap& bind_map = sparse_image_memory_bind_map[subresource];

        std::vector<VkSparseImageMemoryBind> new_binds;
        std::vector<VkOffset3D>              removed_binds;

        for (const auto& elt : bind_map)
        {
            GetIntersectForSparseImageMemoryBind(elt.second, new_bind, new_binds, removed_binds);
        }

        for (const VkOffset3D& offset : removed_binds)
        {
            bind_map.erase(offset);
        }

        for (const VkSparseImageMemoryBind& bind : new_binds)
        {
            bind_map.insert({ bind.offset, bind });
        }
        bind_map.insert({ new_bind.offset, new_bind });
    }
}

bool VulkanResourcesUtil::IsBlitSupported(VkFormat                  src_format,
                                          VkImageTiling             src_image_tiling,
                                          VkFormat                  dst_format,
                                          VkImageTiling*            dst_image_tiling,
                                          std::span<const uint32_t> queue_family_indices) const
{
    // A blit is a graphics-only command and is recorded on the queue family that reads the image. Without a graphics
    // family the image is read in its own format and extent.
    if (!QueueFamilySupportsGraphics(queue_family_flags_, SelectImageQueueFamily(queue_family_indices)))
    {
        return false;
    }

    // According to spec: "Integer formats can only be converted to other integer formats with the same signedness."
    const bool is_src_sint = vkuFormatIsSINT(src_format) || vkuFormatIsSSCALED(src_format);
    const bool is_src_uint = vkuFormatIsUINT(src_format) || vkuFormatIsUSCALED(src_format);
    const bool is_dst_sint = vkuFormatIsSINT(dst_format) || vkuFormatIsSSCALED(dst_format);
    const bool is_dst_uint = vkuFormatIsUINT(dst_format) || vkuFormatIsUSCALED(dst_format);
    if ((is_src_sint != is_dst_sint) || (is_src_uint != is_dst_uint))
    {
        return false;
    }

    // Depth formats must be the same for src and destination images
    if ((vkuFormatIsDepthOrStencil(src_format) != vkuFormatIsDepthOrStencil(dst_format)) ||
        (vkuFormatIsDepthOrStencil(src_format) && src_format != dst_format))
    {
        return false;
    }

    VkFormatProperties src_format_props;
    instance_table_.GetPhysicalDeviceFormatProperties(physical_device_, src_format, &src_format_props);

    if (src_image_tiling == VK_IMAGE_TILING_OPTIMAL &&
        (src_format_props.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_SRC_BIT) != VK_FORMAT_FEATURE_BLIT_SRC_BIT)
    {
        return false;
    }
    else if (src_image_tiling == VK_IMAGE_TILING_LINEAR &&
             (src_format_props.linearTilingFeatures & VK_FORMAT_FEATURE_BLIT_SRC_BIT) != VK_FORMAT_FEATURE_BLIT_SRC_BIT)
    {
        return false;
    }

    VkFormatProperties dst_format_props;
    instance_table_.GetPhysicalDeviceFormatProperties(physical_device_, dst_format, &dst_format_props);
    if ((dst_format_props.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_DST_BIT) == VK_FORMAT_FEATURE_BLIT_DST_BIT)
    {
        if (dst_image_tiling != nullptr)
        {
            *dst_image_tiling = VK_IMAGE_TILING_OPTIMAL;
        }
        return true;
    }
    else if ((dst_format_props.linearTilingFeatures & VK_FORMAT_FEATURE_BLIT_DST_BIT) == VK_FORMAT_FEATURE_BLIT_DST_BIT)
    {
        if (dst_image_tiling != nullptr)
        {
            *dst_image_tiling = VK_IMAGE_TILING_LINEAR;
        }
        return true;
    }

    return false;
}

bool VulkanResourcesUtil::IsScalingSupported(VkFormat                    src_format,
                                             VkImageTiling               src_image_tiling,
                                             VkFormat                    dst_format,
                                             VkImageType                 type,
                                             const VkExtent3D&           extent,
                                             const std::array<float, 2>& scale,
                                             std::span<const uint32_t>   queue_family_indices) const
{
    VkImageTiling dst_image_tiling;
    bool          is_blit_supported =
        IsBlitSupported(src_format, src_image_tiling, dst_format, &dst_image_tiling, queue_family_indices);

    if (is_blit_supported && ((std::abs(scale[0]) > 1.0f) || (std::abs(scale[1]) > 1.0f)))
    {
        VkImageFormatProperties dst_img_format_props;
        instance_table_.GetPhysicalDeviceImageFormatProperties(physical_device_,
                                                               dst_format,
                                                               type,
                                                               dst_image_tiling,
                                                               VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                                                               0,
                                                               &dst_img_format_props);

        const VkExtent3D scaled_extent = graphics::ScaleExtent3DNoDepth(extent, scale);
        if ((dst_img_format_props.maxExtent.width < scaled_extent.width) ||
            (dst_img_format_props.maxExtent.height < scaled_extent.height) ||
            (dst_img_format_props.maxExtent.depth < scaled_extent.depth))
        {
            return false;
        }
    }

    return ((scale[0] == 1.0f) && (scale[1] == 1.0f)) || is_blit_supported;
}

void VulkanResourcesUtil::BlitImage(VkCommandBuffer command_buffer, const blit_image_params_t& blit_image_params)
{
    // transition src-layout
    TransitionImageToTransferOptimal(command_buffer,
                                     blit_image_params.src_img,
                                     blit_image_params.src_layout,
                                     VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                     blit_image_params.aspect);

    // transition dst-layout
    TransitionImageToTransferOptimal(command_buffer,
                                     blit_image_params.dst_img,
                                     blit_image_params.dst_layout,
                                     VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                     blit_image_params.aspect);

    BlitHelper(command_buffer, blit_image_params);

    // transition src-layout
    TransitionImageFromTransferOptimal(command_buffer,
                                       blit_image_params.src_img,
                                       VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                       blit_image_params.src_layout,
                                       blit_image_params.aspect);

    // transition dst-layout
    TransitionImageFromTransferOptimal(command_buffer,
                                       blit_image_params.dst_img,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                       blit_image_params.dst_layout,
                                       blit_image_params.aspect);
}

VkResult VulkanResourcesUtil::BlitImage(VkCommandBuffer             command_buffer,
                                        VkImage                     image,
                                        VkFormat                    format,
                                        VkFormat                    dst_format,
                                        VkImageType                 type,
                                        VkImageTiling               tiling,
                                        const VkExtent3D&           extent,
                                        const VkExtent3D&           scaled_extent,
                                        uint32_t                    mip_levels,
                                        uint32_t                    array_layers,
                                        VkImageAspectFlagBits       aspect,
                                        const std::array<float, 2>& scale,
                                        uint32_t                    src_base_layer,
                                        VkImage&                    scaled_image,
                                        VkDeviceMemory&             scaled_image_mem)
{
    scaled_image     = VK_NULL_HANDLE;
    scaled_image_mem = VK_NULL_HANDLE;
    VkImageTiling dst_img_tiling;

    bool blit_supported = IsBlitSupported(format, tiling, dst_format, &dst_img_tiling);

    // In case of scalling an image up, check if the image resolution is supported by the implementation
    if (blit_supported && ((std::abs(scale[0]) > 1.0f) || (std::abs(scale[1]) > 1.0f)))
    {
        blit_supported = IsScalingSupported(format, tiling, dst_format, type, extent, scale);
        if (!blit_supported)
        {
            blit_supported = false;
        }
    }

    if (!blit_supported)
    {
        return VK_SUCCESS;
    }

    // Create a scaled image and then blit to scaled image
    VkImageCreateInfo create_info = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    create_info.pNext             = nullptr;
    create_info.flags             = 0;
    create_info.imageType         = type;
    create_info.format            = dst_format;
    create_info.extent      = ((std::abs(scale[0]) > 1.0f) || (std::abs(scale[1]) > 1.0f)) ? scaled_extent : extent;
    create_info.mipLevels   = mip_levels;
    create_info.arrayLayers = array_layers;
    create_info.samples     = VK_SAMPLE_COUNT_1_BIT;
    create_info.tiling      = dst_img_tiling;
    create_info.usage       = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    create_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    create_info.queueFamilyIndexCount = 0;
    create_info.pQueueFamilyIndices   = nullptr;
    create_info.initialLayout         = VK_IMAGE_LAYOUT_UNDEFINED;

    auto     injected = device_table_.Open();
    VkResult result   = injected->CreateImage(device_, &create_info, nullptr, &scaled_image);
    if (result != VK_SUCCESS)
    {
        return result;
    }

    // Get image mem requirements, allocate image memory, and bind image memory
    VkMemoryRequirements scaled_image_mem_requirements;
    uint32_t             memory_type_index = std::numeric_limits<uint32_t>::max();
    injected->GetImageMemoryRequirements(device_, scaled_image, &scaled_image_mem_requirements);
    bool found = FindMemoryTypeIndex(*memory_properties_,
                                     scaled_image_mem_requirements.memoryTypeBits,
                                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                                     &memory_type_index,
                                     nullptr);
    if (!found)
    {
        injected->DestroyImage(device_, scaled_image, nullptr);

        GFXRECON_LOG_ERROR("Failed to find a memory type with host visible and host cached or coherent "
                           "properties for resource memory snapshot staging buffer creation");

        return VK_ERROR_UNKNOWN;
    }

    VkMemoryAllocateInfo allocate_info = {
        VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, nullptr, scaled_image_mem_requirements.size, memory_type_index
    };

    result = injected->AllocateMemory(device_, &allocate_info, nullptr, &scaled_image_mem);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("AllocateMemory failed with error: %d", result);
        injected->DestroyImage(device_, scaled_image, nullptr);
        return result;
    }
    result = injected->BindImageMemory(device_, scaled_image, scaled_image_mem, 0);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("BinadImageMemory failed with error: %d", result);
        injected->FreeMemory(device_, scaled_image_mem, nullptr);
        injected->DestroyImage(device_, scaled_image, nullptr);
        return result;
    }

    VkImageAspectFlags aspectMask = aspect;

    // Transition scaled image into TRANSFER_DST_OPTIMAL
    VkImageMemoryBarrier img_barrier;
    img_barrier.sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    img_barrier.pNext               = nullptr;
    img_barrier.srcAccessMask       = 0;
    img_barrier.dstAccessMask       = VK_ACCESS_TRANSFER_WRITE_BIT;
    img_barrier.oldLayout           = VK_IMAGE_LAYOUT_UNDEFINED;
    img_barrier.newLayout           = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    img_barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    img_barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    img_barrier.image               = scaled_image;
    img_barrier.subresourceRange    = { aspectMask, 0, mip_levels, 0, array_layers };

    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &img_barrier);

    VkImageBlit blit_region;
    blit_region.srcOffsets[0] = { 0, 0, 0 };
    blit_region.dstOffsets[0] = { 0, 0, 0 };

    GFXRECON_ASSERT(mip_levels);
    std::vector<VkImageBlit> blit_regions(mip_levels);

    for (uint32_t i = 0; i < mip_levels; ++i)
    {
        blit_region.srcOffsets[1].x = std::max(static_cast<int32_t>(extent.width) >> i, 1);
        blit_region.srcOffsets[1].y = std::max(static_cast<int32_t>(extent.height) >> i, 1);
        blit_region.srcOffsets[1].z = std::max(static_cast<int32_t>(extent.depth) >> i, 1);
        blit_region.srcSubresource  = { aspectMask, i, src_base_layer, array_layers };

        blit_region.dstOffsets[1].x = std::max(static_cast<int32_t>(scaled_extent.width) >> i, 1);
        blit_region.dstOffsets[1].y = std::max(static_cast<int32_t>(scaled_extent.height) >> i, 1);
        blit_region.dstOffsets[1].z = std::max(static_cast<int32_t>(scaled_extent.depth) >> i, 1);
        blit_region.dstSubresource  = { aspectMask, i, 0, array_layers };

        blit_regions[i] = blit_region;

        if (scale[0] < 0.0f)
        {
            std::swap(blit_regions[i].dstOffsets[0].x, blit_regions[i].dstOffsets[1].x);
        }
        if (scale[1] < 0.0f)
        {
            std::swap(blit_regions[i].dstOffsets[0].y, blit_regions[i].dstOffsets[1].y);
        }
    }

    injected->CmdBlitImage(command_buffer,
                           image,
                           VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           scaled_image,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                           static_cast<uint32_t>(blit_regions.size()),
                           blit_regions.data(),
                           VK_FILTER_NEAREST);

    // Make sure blit is complete before copying from the scaled image.
    // Also transition scaled image DST_OPTIMAL -> SRC_OPTIMAL
    img_barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    img_barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    img_barrier.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    img_barrier.newLayout     = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;

    injected->CmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &img_barrier);

    return VK_SUCCESS;
}

void VulkanResourcesUtil::BlitHelper(VkCommandBuffer command_buffer, const blit_image_params_t& blit_image_params) const
{
    VkImageBlit blit_region;
    blit_region.srcOffsets[0] = blit_image_params.src_offset;
    blit_region.dstOffsets[0] = blit_image_params.dst_offset;

    GFXRECON_ASSERT(blit_image_params.mip_levels);
    std::vector<VkImageBlit> blit_regions(blit_image_params.mip_levels);
    const VkImageAspectFlags aspectMask = blit_image_params.aspect;

    for (uint32_t i = 0; i < blit_image_params.mip_levels; ++i)
    {
        blit_region.srcOffsets[1].x = std::max(static_cast<int32_t>(blit_image_params.src_extent.width) >> i, 1);
        blit_region.srcOffsets[1].y = std::max(static_cast<int32_t>(blit_image_params.src_extent.height) >> i, 1);
        blit_region.srcOffsets[1].z = std::max(static_cast<int32_t>(blit_image_params.src_extent.depth) >> i, 1);
        blit_region.srcSubresource  = { aspectMask, i, blit_image_params.src_layer, blit_image_params.layer_count };

        blit_region.dstOffsets[1].x = std::max(static_cast<int32_t>(blit_image_params.dst_extent.width) >> i, 1);
        blit_region.dstOffsets[1].y = std::max(static_cast<int32_t>(blit_image_params.dst_extent.height) >> i, 1);
        blit_region.dstOffsets[1].z = std::max(static_cast<int32_t>(blit_image_params.dst_extent.depth) >> i, 1);
        blit_region.dstSubresource  = { aspectMask, i, blit_image_params.dst_layer, blit_image_params.layer_count };

        blit_regions[i] = blit_region;

        if (blit_image_params.flip_axis[0])
        {
            std::swap(blit_regions[i].dstOffsets[0].x, blit_regions[i].dstOffsets[1].x);
        }
        if (blit_image_params.flip_axis[1])
        {
            std::swap(blit_regions[i].dstOffsets[0].y, blit_regions[i].dstOffsets[1].y);
        }
        if (blit_image_params.flip_axis[2])
        {
            std::swap(blit_regions[i].dstOffsets[0].z, blit_regions[i].dstOffsets[1].z);
        }
    }

    auto injected = device_table_.Open();
    injected->CmdBlitImage(command_buffer,
                           blit_image_params.src_img,
                           VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           blit_image_params.dst_img,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                           static_cast<uint32_t>(blit_regions.size()),
                           blit_regions.data(),
                           VK_FILTER_NEAREST);
}

/**
 * @brief Computes the required byte size of host memory referenced by a structure
 *        for a copy-buffer-to-image or a copy-image-to-buffer operation.
 *
 * @note Origin: Adapted from Vulkan-ValidationLayers/layers/state_tracker/image_stat.cpp.
 *       Mirrors the logic used in the Validation Layers to determine how many bytes are
 *       consumed based on the copy region, image format, and block/texel sizing rules.
 *
 * @param region        The region structure describing the copy (e.g. `VkMemoryToImageCopy`).
 * @param array_layers  The total number of array layers in the destination image (used when
 *                      layerCount is VK_REMAINING_ARRAY_LAYERS).
 * @param format        The VkFormat of the destination image.
 *
 * @return VkDeviceSize The number of bytes that must be available from region.pHostPointer
 *                      to satisfy the copy described by 'region'.
 *
 * @details
 * - Handles depth/stencil special cases per the Vulkan specification.
 * - Accounts for block-compressed formats by converting to texel-block units and rounding up for partial blocks.
 * - Returns 0 for invalid/empty copies; callers should already have guards for those cases.
 */
template <typename RegionCopy>
static VkDeviceSize GetBufferSizeFromCopyImage(const RegionCopy& region, uint32_t array_layers, VkFormat format)
{
    VkDeviceSize buffer_size   = 0;
    VkExtent3D   copy_extent   = region.imageExtent;
    VkDeviceSize buffer_width  = (0 == region.memoryRowLength ? copy_extent.width : region.memoryRowLength);
    VkDeviceSize buffer_height = (0 == region.memoryImageHeight ? copy_extent.height : region.memoryImageHeight);
    uint32_t     layer_count   = region.imageSubresource.layerCount != VK_REMAINING_ARRAY_LAYERS
                                     ? region.imageSubresource.layerCount
                                     : array_layers - region.imageSubresource.baseArrayLayer;
    // VUID-VkImageCreateInfo-imageType-00961 prevents having both depth and layerCount ever both be greater than 1
    // together. Take max to logic simple. This is the number of 'slices' to copy.
    const uint32_t z_copies = std::max(copy_extent.depth, layer_count);

    // Invalid if copy size is 0 and other validation checks will catch it. Returns zero as the caller should have
    // fallback already to ignore.
    if (copy_extent.width == 0 || copy_extent.height == 0 || copy_extent.depth == 0 || z_copies == 0)
    {
        return 0;
    }

    VkDeviceSize unit_size = 0;
    if (region.imageSubresource.aspectMask & (VK_IMAGE_ASPECT_STENCIL_BIT | VK_IMAGE_ASPECT_DEPTH_BIT))
    {
        // Spec in VkBufferImageCopy section list special cases for each format
        if (region.imageSubresource.aspectMask & VK_IMAGE_ASPECT_STENCIL_BIT)
        {
            unit_size = 1;
        }
        else
        {
            // VK_IMAGE_ASPECT_DEPTH_BIT
            switch (format)
            {
                case VK_FORMAT_D16_UNORM:
                case VK_FORMAT_D16_UNORM_S8_UINT:
                    unit_size = 2;
                    break;
                case VK_FORMAT_D32_SFLOAT:
                case VK_FORMAT_D32_SFLOAT_S8_UINT:
                // packed with the D24 value in the LSBs of the word, and undefined values in the eight MSBs
                case VK_FORMAT_X8_D24_UNORM_PACK32:
                case VK_FORMAT_D24_UNORM_S8_UINT:
                    unit_size = 4;
                    break;
                default:
                    // Any misuse of formats vs aspect mask should be caught before here
                    return 0;
            }
        }
    }
    else
    {
        // size (bytes) of texel or block
        unit_size = GetFormatElementSizeWithAspect(
            format, static_cast<VkImageAspectFlagBits>(region.imageSubresource.aspectMask));
    }

    if (vkuFormatIsBlockedImage(format))
    {
        // Switch to texel block units, rounding up for any partially-used blocks
        const VkExtent3D block_extent = vkuFormatTexelBlockExtent(format);
        buffer_width                  = (buffer_width + block_extent.width - 1) / block_extent.width;
        buffer_height                 = (buffer_height + block_extent.height - 1) / block_extent.height;

        copy_extent.width  = (copy_extent.width + block_extent.width - 1) / block_extent.width;
        copy_extent.height = (copy_extent.height + block_extent.height - 1) / block_extent.height;
        copy_extent.depth  = (copy_extent.depth + block_extent.depth - 1) / block_extent.depth;
    }

    // Calculate buffer offset of final copied byte, + 1.
    buffer_size = (z_copies - 1) * buffer_height * buffer_width;                  // offset to slice
    buffer_size += ((copy_extent.height - 1) * buffer_width) + copy_extent.width; // add row,col
    buffer_size *= unit_size;                                                     // convert to bytes
    return buffer_size;
}

VkDeviceSize GetBufferSizeFromCopyImage(const VkMemoryToImageCopy& region, uint32_t array_layers, VkFormat format)
{
    return GetBufferSizeFromCopyImage<VkMemoryToImageCopy>(region, array_layers, format);
}

VkDeviceSize GetBufferSizeFromCopyImage(const VkImageToMemoryCopy& region, uint32_t array_layers, VkFormat format)
{
    return GetBufferSizeFromCopyImage<VkImageToMemoryCopy>(region, array_layers, format);
}

GFXRECON_END_NAMESPACE(gfxrecon)
GFXRECON_END_NAMESPACE(encode)
