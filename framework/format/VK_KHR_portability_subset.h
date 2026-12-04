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

#ifndef GFXRECON_VK_KHR_PORTABILITY_SUBSET_H
#define GFXRECON_VK_KHR_PORTABILITY_SUBSET_H

#include "vulkan/vulkan.h"

// VK_KHR_portability_subset was removed from the Vulkan headers in 1.4.370. These declarations restore the
// 1.4.368 definitions so that captures which chain these structures can still be captured, decoded, and replayed.

#ifndef VK_KHR_portability_subset

#define VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME "VK_KHR_portability_subset"

constexpr VkStructureType VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PORTABILITY_SUBSET_FEATURES_KHR =
    static_cast<VkStructureType>(1000163000);
constexpr VkStructureType VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PORTABILITY_SUBSET_PROPERTIES_KHR =
    static_cast<VkStructureType>(1000163001);

typedef struct VkPhysicalDevicePortabilitySubsetFeaturesKHR
{
    VkStructureType sType;
    void*           pNext;
    VkBool32        constantAlphaColorBlendFactors;
    VkBool32        events;
    VkBool32        imageViewFormatReinterpretation;
    VkBool32        imageViewFormatSwizzle;
    VkBool32        imageView2DOn3DImage;
    VkBool32        multisampleArrayImage;
    VkBool32        mutableComparisonSamplers;
    VkBool32        pointPolygons;
    VkBool32        samplerMipLodBias;
    VkBool32        separateStencilMaskRef;
    VkBool32        shaderSampleRateInterpolationFunctions;
    VkBool32        tessellationIsolines;
    VkBool32        tessellationPointMode;
    VkBool32        triangleFans;
    VkBool32        vertexAttributeAccessBeyondStride;
} VkPhysicalDevicePortabilitySubsetFeaturesKHR;

typedef struct VkPhysicalDevicePortabilitySubsetPropertiesKHR
{
    VkStructureType sType;
    void*           pNext;
    uint32_t        minVertexInputBindingStrideAlignment;
} VkPhysicalDevicePortabilitySubsetPropertiesKHR;

#endif // VK_KHR_portability_subset

#endif // GFXRECON_VK_KHR_PORTABILITY_SUBSET_H
