/*
** Copyright (c) 2021-2025 LunarG, Inc.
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

#include "graphics/vulkan_device_util.h"
#include "graphics/vulkan_instance_util.h"
#include "decode/vulkan_object_info.h"
#include "graphics/vulkan_feature_util.h"

#include "util/logging.h"
#include "util/platform.h"
#include <vulkan/vulkan_core.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(graphics)

uint32_t GetMemoryTypeIndex(const VkPhysicalDeviceMemoryProperties& memory_properties,
                            uint32_t                                type_bits,
                            VkMemoryPropertyFlags                   property_flags)
{
    uint32_t memory_type_index = std::numeric_limits<uint32_t>::max();

    for (uint32_t i = 0; i < memory_properties.memoryTypeCount; ++i)
    {
        if ((type_bits & (1 << i)) &&
            ((memory_properties.memoryTypes[i].propertyFlags & property_flags) == property_flags))
        {
            memory_type_index = i;
            break;
        }
    }

    return memory_type_index;
}

// Query specific physical device features struct
// Requires Vulkan version >= 1.1 or VK_KHR_get_physical_device_properties2
// feature_struct sType must be set, pNext must be nullptr
template <typename T>
static void GetPhysicalDeviceFeatures(const VulkanInstanceUtilInfo& instance_info,
                                      const VulkanInstanceTable*    instance_table,
                                      const VkPhysicalDevice        physical_device,
                                      T&                            feature_struct)
{
    assert((feature_struct.sType != 0) && (feature_struct.pNext == nullptr));
    feature_struct.pNext = nullptr;
    VkPhysicalDeviceFeatures2 features2{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    features2.pNext = &feature_struct;
    if (instance_info.api_version >= VK_MAKE_VERSION(1, 1, 0))
    {
        instance_table->GetPhysicalDeviceFeatures2(physical_device, &features2);
    }
    else if (instance_info.IsEnabledExtension(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME))
    {
        instance_table->GetPhysicalDeviceFeatures2KHR(physical_device, &features2);
    }
}

// Query physical device properties struct
// Requires Vulkan version >= 1.1 or VK_KHR_get_physical_device_properties2
// properties_struct sType must be set, pNext must be nullptr
template <typename T>
static void GetPhysicalDeviceProperties(const VulkanInstanceUtilInfo& instance_info,
                                        const VulkanInstanceTable*    instance_table,
                                        const VkPhysicalDevice        physical_device,
                                        T&                            properties_struct)
{
    assert((properties_struct.sType != 0) && (properties_struct.pNext == nullptr));
    properties_struct.pNext = nullptr;
    VkPhysicalDeviceProperties2 properties2{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2 };
    properties2.pNext = &properties_struct;
    if (instance_info.api_version >= VK_MAKE_VERSION(1, 1, 0))
    {
        instance_table->GetPhysicalDeviceProperties2(physical_device, &properties2);
    }
    else if (instance_info.IsEnabledExtension(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME))
    {
        instance_table->GetPhysicalDeviceProperties2KHR(physical_device, &properties2);
    }
}

template <typename T>
VkBool32 VulkanDeviceUtil::EnableRequiredBufferDeviceAddressFeatures(const VulkanInstanceUtilInfo& instance_info,
                                                                     const VulkanInstanceTable*    instance_table,
                                                                     const VkPhysicalDevice        physical_device,
                                                                     T*                            feature_struct)
{
    // Type must be feature struct type that contains bufferDeviceAddress and bufferDeviceAddressCaptureReplay
    static_assert(std::is_same<T, VkPhysicalDeviceVulkan12Features>::value ||
                      std::is_same<T, VkPhysicalDeviceBufferDeviceAddressFeatures>::value,
                  "Unexpected type for EnableRequiredBufferDeviceAddressFeatures");

    // Only one device address feature struct should be present, so bufferDeviceAddressCaptureReplay_ptr should not have
    // been set yet
    assert(bufferDeviceAddressCaptureReplay_ptr == nullptr);
    if (bufferDeviceAddressCaptureReplay_ptr != nullptr)
    {
        return VK_FALSE;
    }

    // Save original application's feature state
    bufferDeviceAddressCaptureReplay_original = feature_struct->bufferDeviceAddressCaptureReplay;
    bufferDeviceAddressCaptureReplay_ptr      = (&feature_struct->bufferDeviceAddressCaptureReplay);

    // Enable the capture replay flag device addresses if bufferDeviceAddress is enabled and the capture replay feature
    // is supported by the device
    if (feature_struct->bufferDeviceAddress && !feature_struct->bufferDeviceAddressCaptureReplay)
    {
        // Get buffer_address properties
        T supported_features{ feature_struct->sType, nullptr };
        GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);

        // Enable bufferDeviceAddressCaptureReplay if it is supported
        if (supported_features.bufferDeviceAddressCaptureReplay)
        {
            feature_struct->bufferDeviceAddressCaptureReplay = VK_TRUE;
        }
    }

    return feature_struct->bufferDeviceAddressCaptureReplay;
}

template <typename T>
VkBool32 VulkanDeviceUtil::EnableSamplerYcbcrConversionFeatures(const VulkanInstanceUtilInfo& instance_info,
                                                                const VulkanInstanceTable*    instance_table,
                                                                const VkPhysicalDevice        physical_device,
                                                                T*                            feature_struct)
{
    // Type must be feature struct type that contains samplerYcbcrConversion
    static_assert(std::is_same<T, VkPhysicalDeviceVulkan11Features>::value ||
                      std::is_same<T, VkPhysicalDeviceSamplerYcbcrConversionFeatures>::value,
                  "Unexpected type for EnableSamplerYcbcrConversionFeatures");

    // Save original application's feature state
    samplerYcbcrConversion_original = feature_struct->samplerYcbcrConversion;
    samplerYcbcrConversion_ptr      = (&feature_struct->samplerYcbcrConversion);

    // Enable the sampler Ycbcr conversion feature if it supported by the device
    if (!feature_struct->samplerYcbcrConversion)
    {
        T supported_features{ feature_struct->sType, nullptr };
        GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);

        if (supported_features.samplerYcbcrConversion)
        {
            feature_struct->samplerYcbcrConversion = VK_TRUE;
        }
    }

    return feature_struct->samplerYcbcrConversion;
}

template <typename T>
VkBool32 VulkanDeviceUtil::EnableDynamicRenderingFeatures(const VulkanInstanceUtilInfo& instance_info,
                                                          const VulkanInstanceTable*    instance_table,
                                                          const VkPhysicalDevice        physical_device,
                                                          T*                            feature_struct)
{
    // Type must be feature struct type that contains dynamicRendering
    static_assert(std::is_same<T, VkPhysicalDeviceVulkan13Features>::value ||
                      std::is_same<T, VkPhysicalDeviceDynamicRenderingFeatures>::value,
                  "Unexpected type for EnableDynamicRenderingFeatures");

    // Enable dynamic rendering feature if it supported by the device
    if (!feature_struct->dynamicRendering)
    {
        T supported_features{ feature_struct->sType, nullptr };
        GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);
        if (supported_features.dynamicRendering)
        {
            feature_struct->dynamicRendering = VK_TRUE;
        }
    }

    return feature_struct->dynamicRendering;
}

template <typename T>
VkBool32 VulkanDeviceUtil::EnableTimelineSemaphoreFeatures(const VulkanInstanceUtilInfo& instance_info,
                                                           const VulkanInstanceTable*    instance_table,
                                                           const VkPhysicalDevice        physical_device,
                                                           T*                            feature_struct)
{
    // Type must be feature struct type that contains timelineSemaphore
    static_assert(std::is_same<T, VkPhysicalDeviceVulkan12Features>::value ||
                      std::is_same<T, VkPhysicalDeviceTimelineSemaphoreFeatures>::value,
                  "Unexpected type for EnableTimelineSemaphoreFeatures");

    // Enable timeline semaphore feature if it supported by the device
    if (!feature_struct->timelineSemaphore)
    {
        T supported_features{ feature_struct->sType, nullptr };
        GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);
        if (supported_features.timelineSemaphore)
        {
            feature_struct->timelineSemaphore = VK_TRUE;
        }
    }

    return feature_struct->timelineSemaphore;
}

VulkanDevicePropertyFeatureInfo
VulkanDeviceUtil::EnableRequiredPhysicalDeviceFeatures(const VulkanInstanceUtilInfo& instance_info,
                                                       const VulkanInstanceTable*    instance_table,
                                                       const VkPhysicalDevice        physical_device,
                                                       const VkDeviceCreateInfo*     create_info)
{
    VulkanDevicePropertyFeatureInfo result;
    GFXRECON_ASSERT(create_info != nullptr);
    VkBaseOutStructure* current_struct =
        const_cast<VkBaseOutStructure*>(reinterpret_cast<const VkBaseOutStructure*>(create_info));

    // If the pNext chain includes a VkPhysicalDeviceVulkan11Features structure, then it must not include a
    // VkPhysicalDeviceSamplerYcbcrConversionFeatures structure
    bool vulkan_1_1_features_found               = false;
    bool vulkan_1_2_features_found               = false;
    bool vulkan_1_3_features_found               = false;
    bool sampler_ycbcr_conversion_features_found = false;
    bool maintenance10_found                     = false;
    bool dynamic_rendering_found                 = false;
    bool timeline_semaphore_found                = false;

    while (current_struct->pNext != nullptr)
    {
        current_struct = current_struct->pNext;
        switch (current_struct->sType)
        {
            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES:
            {
                auto vulkan_1_2_features = reinterpret_cast<VkPhysicalDeviceVulkan12Features*>(current_struct);

                // Enable bufferDeviceAddressCaptureReplay if bufferDeviceAddress feature is enabled
                result.feature_bufferDeviceAddressCaptureReplay = EnableRequiredBufferDeviceAddressFeatures(
                    instance_info, instance_table, physical_device, vulkan_1_2_features);

                // Enable timelineSemaphore if timelineSemaphore feature is enabled
                result.feature_timeline_semaphore = EnableTimelineSemaphoreFeatures(
                    instance_info, instance_table, physical_device, vulkan_1_2_features);

                vulkan_1_2_features_found = true;
            }
            break;

            // samplerYcbcrConversion is required for sampling images with external format
            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_YCBCR_CONVERSION_FEATURES:
            {
                sampler_ycbcr_conversion_features_found = true;
                auto* sampler_ycbcr_conversion_features =
                    reinterpret_cast<VkPhysicalDeviceSamplerYcbcrConversionFeatures*>(current_struct);
                result.feature_samplerYcbcrConversion = EnableSamplerYcbcrConversionFeatures(
                    instance_info, instance_table, physical_device, sampler_ycbcr_conversion_features);
            }
            break;
            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES:
            {
                vulkan_1_1_features_found = true;
                auto* vulkan_1_1_features = reinterpret_cast<VkPhysicalDeviceVulkan11Features*>(current_struct);
                result.feature_samplerYcbcrConversion = EnableSamplerYcbcrConversionFeatures(
                    instance_info, instance_table, physical_device, vulkan_1_1_features);
            }
            break;
            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES:
            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES_EXT: // _not_ an alias of the above
            {
                auto buffer_address_features =
                    reinterpret_cast<VkPhysicalDeviceBufferDeviceAddressFeatures*>(current_struct);
                result.feature_bufferDeviceAddressCaptureReplay = EnableRequiredBufferDeviceAddressFeatures(
                    instance_info, instance_table, physical_device, buffer_address_features);
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR:
            {
                // Enable accelerationStructureCaptureReplay
                auto accel_struct_features =
                    reinterpret_cast<VkPhysicalDeviceAccelerationStructureFeaturesKHR*>(current_struct);

                accelerationStructureCaptureReplay_ptr = (&accel_struct_features->accelerationStructureCaptureReplay);
                accelerationStructureCaptureReplay_original = accel_struct_features->accelerationStructureCaptureReplay;

                if (accel_struct_features->accelerationStructure &&
                    !accel_struct_features->accelerationStructureCaptureReplay)
                {
                    // Get acceleration struct properties
                    VkPhysicalDeviceAccelerationStructureFeaturesKHR supported_features{
                        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR, nullptr
                    };
                    GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);

                    // Enable accelerationStructureCaptureReplay if it is supported
                    if (supported_features.accelerationStructureCaptureReplay)
                    {
                        accel_struct_features->accelerationStructureCaptureReplay = VK_TRUE;
                    }
                }

                result.feature_accelerationStructureCaptureReplay =
                    accel_struct_features->accelerationStructureCaptureReplay;
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR:
            {
                // Enable rayTracingPipelineShaderGroupHandleCaptureReplay
                auto* rt_pipeline_features =
                    reinterpret_cast<VkPhysicalDeviceRayTracingPipelineFeaturesKHR*>(current_struct);

                rayTracingPipelineShaderGroupHandleCaptureReplay_ptr =
                    &rt_pipeline_features->rayTracingPipelineShaderGroupHandleCaptureReplay;
                rayTracingPipelineShaderGroupHandleCaptureReplay_original =
                    rt_pipeline_features->rayTracingPipelineShaderGroupHandleCaptureReplay;

                if (rt_pipeline_features->rayTracingPipeline &&
                    !rt_pipeline_features->rayTracingPipelineShaderGroupHandleCaptureReplay)
                {
                    VkPhysicalDeviceRayTracingPipelineFeaturesKHR supported_features{
                        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR, nullptr
                    };
                    GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);

                    rt_pipeline_features->rayTracingPipelineShaderGroupHandleCaptureReplay =
                        supported_features.rayTracingPipelineShaderGroupHandleCaptureReplay;
                }

                result.feature_rayTracingPipelineShaderGroupHandleCaptureReplay =
                    rt_pipeline_features->rayTracingPipelineShaderGroupHandleCaptureReplay;

                // retrieve raytracing-pipeline-properties
                VkPhysicalDeviceRayTracingPipelinePropertiesKHR rt_properties{
                    VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_PROPERTIES_KHR, nullptr
                };
                GetPhysicalDeviceProperties(instance_info, instance_table, physical_device, rt_properties);
                result.property_shaderGroupHandleSize = rt_properties.shaderGroupHandleSize;

                if (result.feature_rayTracingPipelineShaderGroupHandleCaptureReplay)
                {
                    result.property_shaderGroupHandleCaptureReplaySize =
                        rt_properties.shaderGroupHandleCaptureReplaySize;
                }
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_FEATURES_EXT:
            {
                // Enable descriptorBufferCaptureReplay
                auto* desc_buffer_features =
                    reinterpret_cast<VkPhysicalDeviceDescriptorBufferFeaturesEXT*>(current_struct);

                descriptorBufferCaptureReplay_ptr      = &desc_buffer_features->descriptorBufferCaptureReplay;
                descriptorBufferCaptureReplay_original = desc_buffer_features->descriptorBufferCaptureReplay;

                if (desc_buffer_features->descriptorBuffer && !desc_buffer_features->descriptorBufferCaptureReplay)
                {
                    VkPhysicalDeviceDescriptorBufferFeaturesEXT supported_features{
                        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_FEATURES_EXT, nullptr
                    };
                    GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);

                    desc_buffer_features->descriptorBufferCaptureReplay =
                        supported_features.descriptorBufferCaptureReplay;
                }

                result.feature_descriptorBufferCaptureReplay = desc_buffer_features->descriptorBufferCaptureReplay;

                // retrieve descriptor-buffer-properties
                result.descriptor_buffer_properties = {
                    VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_PROPERTIES_EXT, nullptr
                };
                GetPhysicalDeviceProperties(
                    instance_info, instance_table, physical_device, result.descriptor_buffer_properties);
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT:
            {
                // Enable descriptorHeapCaptureReplay
                auto* desc_heap_features = reinterpret_cast<VkPhysicalDeviceDescriptorHeapFeaturesEXT*>(current_struct);

                descriptorHeapCaptureReplay_ptr      = &desc_heap_features->descriptorHeapCaptureReplay;
                descriptorHeapCaptureReplay_original = desc_heap_features->descriptorHeapCaptureReplay;

                if (desc_heap_features->descriptorHeap && !desc_heap_features->descriptorHeapCaptureReplay)
                {
                    VkPhysicalDeviceDescriptorHeapFeaturesEXT supported_features{
                        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT, nullptr
                    };
                    GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);

                    desc_heap_features->descriptorHeapCaptureReplay = supported_features.descriptorHeapCaptureReplay;
                }

                result.feature_descriptorHeapCaptureReplay = desc_heap_features->descriptorHeapCaptureReplay;

                // retrieve descriptor-heap-properties
                result.descriptor_heap_properties = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_PROPERTIES_EXT,
                                                      nullptr };
                GetPhysicalDeviceProperties(
                    instance_info, instance_table, physical_device, result.descriptor_heap_properties);
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_10_FEATURES_KHR:
            {
                auto* maintenance10_features =
                    reinterpret_cast<VkPhysicalDeviceMaintenance10FeaturesKHR*>(current_struct);
                result.feature_maintenance10 = maintenance10_features->maintenance10;
                if (result.feature_maintenance10 == VK_FALSE &&
                    graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                                 create_info->enabledExtensionCount,
                                                                 VK_KHR_MAINTENANCE_10_EXTENSION_NAME))
                {
                    VkPhysicalDeviceMaintenance10FeaturesKHR supported_features{
                        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_10_FEATURES_KHR, nullptr
                    };
                    GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, supported_features);
                    result.feature_maintenance10          = supported_features.maintenance10;
                    maintenance10_features->maintenance10 = supported_features.maintenance10;
                }
                maintenance10_found = true;
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES:
            {
                auto* vulkan_1_3_features        = reinterpret_cast<VkPhysicalDeviceVulkan13Features*>(current_struct);
                result.feature_synchronization2  = vulkan_1_3_features->synchronization2;
                result.feature_dynamic_rendering = vulkan_1_3_features->dynamicRendering;
                if (result.feature_dynamic_rendering == VK_FALSE &&
                    graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                                 create_info->enabledExtensionCount,
                                                                 VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME))
                {
                    result.feature_dynamic_rendering = EnableDynamicRenderingFeatures(
                        instance_info, instance_table, physical_device, vulkan_1_3_features);
                }
                vulkan_1_3_features_found = true;
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES:
            {
                auto* features = reinterpret_cast<VkPhysicalDeviceSynchronization2Features*>(current_struct);
                result.feature_synchronization2 = features->synchronization2;
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES:
            {
                auto* dynamic_rendering_features =
                    reinterpret_cast<VkPhysicalDeviceDynamicRenderingFeatures*>(current_struct);
                result.feature_dynamic_rendering = dynamic_rendering_features->dynamicRendering;
                if (result.feature_dynamic_rendering == VK_FALSE &&
                    graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                                 create_info->enabledExtensionCount,
                                                                 VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME))
                {
                    result.feature_dynamic_rendering = EnableDynamicRenderingFeatures(
                        instance_info, instance_table, physical_device, dynamic_rendering_features);
                }
                dynamic_rendering_found = true;
            }
            break;

            case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES:
            {
                auto* timeline_semaphore_features =
                    reinterpret_cast<VkPhysicalDeviceTimelineSemaphoreFeatures*>(current_struct);
                result.feature_timeline_semaphore = timeline_semaphore_features->timelineSemaphore;
                if (result.feature_timeline_semaphore == VK_FALSE &&
                    graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                                 create_info->enabledExtensionCount,
                                                                 VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME))
                {
                    result.feature_timeline_semaphore = EnableTimelineSemaphoreFeatures(
                        instance_info, instance_table, physical_device, timeline_semaphore_features);
                }

                timeline_semaphore_found = true;
            }
            break;

            default:
                break;
        }
    }

    if (!vulkan_1_1_features_found && !sampler_ycbcr_conversion_features_found)
    {
        // If the app is not requesting any Vulkan 1.1 feature or sampler YCbCr conversion feature, inject our own.
        static VkPhysicalDeviceSamplerYcbcrConversionFeatures sampler_ycbcr_conversion_features = {
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_YCBCR_CONVERSION_FEATURES
        };
        sampler_ycbcr_conversion_features.pNext = nullptr;

        result.feature_samplerYcbcrConversion = EnableSamplerYcbcrConversionFeatures(
            instance_info, instance_table, physical_device, &sampler_ycbcr_conversion_features);
        if (result.feature_samplerYcbcrConversion == VK_TRUE)
        {
            current_struct->pNext = reinterpret_cast<VkBaseOutStructure*>(&sampler_ycbcr_conversion_features);
            current_struct        = current_struct->pNext;
        }
    }

    if (!maintenance10_found && graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                                             create_info->enabledExtensionCount,
                                                                             VK_KHR_MAINTENANCE_10_EXTENSION_NAME))
    {
        static VkPhysicalDeviceMaintenance10FeaturesKHR feature_maintenance10 = {
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_10_FEATURES_KHR
        };
        feature_maintenance10.pNext = nullptr;

        GetPhysicalDeviceFeatures(instance_info, instance_table, physical_device, feature_maintenance10);
        result.feature_maintenance10 = feature_maintenance10.maintenance10;
        if (feature_maintenance10.maintenance10 == VK_TRUE)
        {
            current_struct->pNext = reinterpret_cast<VkBaseOutStructure*>(&feature_maintenance10);
            current_struct        = current_struct->pNext;
        }
    }

    // Enabling the feature without also enabling the extension can cause the device creation to fail
    if (!vulkan_1_3_features_found && !dynamic_rendering_found &&
        graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                     create_info->enabledExtensionCount,
                                                     VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME))
    {
        static VkPhysicalDeviceDynamicRenderingFeatures dynamic_rendering_features = {
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES
        };
        dynamic_rendering_features.pNext = nullptr;

        result.feature_dynamic_rendering =
            EnableDynamicRenderingFeatures(instance_info, instance_table, physical_device, &dynamic_rendering_features);
        if (dynamic_rendering_features.dynamicRendering == VK_TRUE)
        {
            current_struct->pNext = reinterpret_cast<VkBaseOutStructure*>(&dynamic_rendering_features);
            current_struct        = current_struct->pNext;
        }
    }

    if (!vulkan_1_2_features_found && !timeline_semaphore_found &&
        graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                     create_info->enabledExtensionCount,
                                                     VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME))
    {
        static VkPhysicalDeviceTimelineSemaphoreFeatures timeline_semaphore_features = {
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES
        };
        timeline_semaphore_features.pNext = nullptr;
        result.feature_timeline_semaphore = EnableTimelineSemaphoreFeatures(
            instance_info, instance_table, physical_device, &timeline_semaphore_features);
        if (timeline_semaphore_features.timelineSemaphore == VK_TRUE)
        {
            current_struct->pNext = reinterpret_cast<VkBaseOutStructure*>(&timeline_semaphore_features);
            current_struct        = current_struct->pNext;
        }
    }

    if (instance_info.api_version >= VK_MAKE_VERSION(1, 3, 0))
    {
        // Dynamic rendering is promoted to core in Vulkan 1.3
        result.dynamic_rendering_depth_stencil_resolve = true;
    }
    else if (instance_info.api_version >= VK_MAKE_VERSION(1, 2, 0))
    {
        // In 1.2 VK_KHR_depth_stencil_resolve is moved in core. Need to check only for VK_KHR_dynamic_rendering
        result.dynamic_rendering_depth_stencil_resolve =
            graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                         create_info->enabledExtensionCount,
                                                         VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME);
    }
    else
    {
        // In older version we need to check for both extensions
        result.dynamic_rendering_depth_stencil_resolve =
            graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                         create_info->enabledExtensionCount,
                                                         VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME) &&
            graphics::feature_util::IsSupportedExtension(create_info->ppEnabledExtensionNames,
                                                         create_info->enabledExtensionCount,
                                                         VK_KHR_DEPTH_STENCIL_RESOLVE_EXTENSION_NAME);
    }

    return result;
}

void VulkanDeviceUtil::RestoreModifiedPhysicalDeviceFeatures()
{
    if (bufferDeviceAddressCaptureReplay_ptr != nullptr)
    {
        (*bufferDeviceAddressCaptureReplay_ptr) = bufferDeviceAddressCaptureReplay_original;
        bufferDeviceAddressCaptureReplay_ptr    = nullptr;
    }
    if (accelerationStructureCaptureReplay_ptr != nullptr)
    {
        (*accelerationStructureCaptureReplay_ptr) = accelerationStructureCaptureReplay_original;
        accelerationStructureCaptureReplay_ptr    = nullptr;
    }
    if (rayTracingPipelineShaderGroupHandleCaptureReplay_ptr != nullptr)
    {
        (*rayTracingPipelineShaderGroupHandleCaptureReplay_ptr) =
            rayTracingPipelineShaderGroupHandleCaptureReplay_original;
        rayTracingPipelineShaderGroupHandleCaptureReplay_ptr = nullptr;
    }
    if (descriptorHeapCaptureReplay_ptr != nullptr)
    {
        (*descriptorHeapCaptureReplay_ptr) = descriptorHeapCaptureReplay_original;
        descriptorHeapCaptureReplay_ptr    = nullptr;
    }
}

void VulkanDeviceUtil::GetReplayDeviceProperties(const VulkanInstanceUtilInfo&   instance_info,
                                                 const VulkanInstanceTable*      instance_table,
                                                 VkPhysicalDevice                physical_device,
                                                 decode::VulkanReplayDeviceInfo* replay_device_info)
{
    GFXRECON_ASSERT(instance_table != nullptr);
    GFXRECON_ASSERT(replay_device_info != nullptr);

    VkPhysicalDeviceProperties2 device_properties2;
    device_properties2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;

    if (instance_info.api_version >= VK_MAKE_VERSION(1, 1, 0))
    {
        // properties needs to match VulkanReplayConsumerBase::SetPhysicalDeviceProperties2.
        // pNext-chaining
        VkPhysicalDeviceDriverProperties driver_properties = {};
        driver_properties.sType                            = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES;

        VkPhysicalDeviceRayTracingPipelinePropertiesKHR raytracing_properties = {};
        raytracing_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_PROPERTIES_KHR;

        VkPhysicalDeviceAccelerationStructurePropertiesKHR acc_str_properties = {};
        acc_str_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR;

        driver_properties.pNext     = &acc_str_properties;
        raytracing_properties.pNext = &driver_properties;
        device_properties2.pNext    = &raytracing_properties;

        instance_table->GetPhysicalDeviceProperties2(physical_device, &device_properties2);
        replay_device_info->raytracing_properties             = raytracing_properties;
        replay_device_info->driver_properties                 = driver_properties;
        replay_device_info->acceleration_structure_properties = acc_str_properties;
    }
    else
    {
        instance_table->GetPhysicalDeviceProperties(physical_device, &device_properties2.properties);
    }
    replay_device_info->properties = device_properties2.properties;
}

GFXRECON_END_NAMESPACE(graphics)
GFXRECON_END_NAMESPACE(gfxrecon)
