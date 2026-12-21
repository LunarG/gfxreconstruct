/*
** Copyright (c) 2018-2020 Valve Corporation
** Copyright (c) 2018-2025 LunarG, Inc.
** Copyright (c) 2023-2025 Advanced Micro Devices, Inc. All rights reserved.
** Copyright (c) 2026 Arm Limited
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

#include "decode/vulkan_replay_consumer_base.h"
#include "decode/custom_vulkan_struct_handle_mappers.h"
#include "decode/descriptor_update_template_decoder.h"
#include "decode/resource_util.h"
#include "decode/vulkan_captured_swapchain.h"
#include "decode/vulkan_device_address_tracker.h"
#include "decode/vulkan_object_info.h"
#include "decode/vulkan_virtual_swapchain.h"
#include "decode/vulkan_offscreen_swapchain.h"
#include "decode/vulkan_address_replacer.h"
#include "decode/vulkan_enum_util.h"
#include "encode/capture_manager.h"
#include "graphics/vulkan_injected_calls.h"

#if defined(GFXRECON_ENABLE_VULKAN)
#include "encode/vulkan_capture_manager.h"
#endif

#include "graphics/vulkan_feature_util.h"
#include "decode/vulkan_descriptor_utils.h"
#include "decode/vulkan_object_cleanup_util.h"
#include "decode/vulkan_submit_job.h"
#include "decode/vulkan_swapchain_format.h"
#include "format/format.h"
#include "format/format_util.h"
#include "generated/generated_vulkan_struct_decoders.h"
#include "generated/generated_vulkan_struct_handle_mappers.h"
#include "generated/generated_vulkan_constant_maps.h"
#include "graphics/vulkan_check_buffer_references.h"
#include "graphics/vulkan_device_util.h"
#include "graphics/vulkan_util.h"
#include "graphics/vulkan_struct_get_pnext.h"
#include "graphics/vulkan_struct_deep_copy.h"
#include "graphics/vulkan_struct_extract_handles.h"
#include "util/file_path.h"
#include "util/hash.h"
#include "util/platform.h"
#include "util/logging.h"
#include "util/callbacks.h"

#include "generated/generated_vulkan_enum_to_string.h"
#include "util/to_string.h"
#include "vulkan/vulkan_core.h"
#include "Vulkan-Utility-Libraries/vk_format_utils.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <limits>
#include <numeric>
#include <thread>
#include <unordered_set>
#include <future>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

constexpr char kUnknownDeviceLabel[]  = "<Unknown>";
constexpr char kValidationLayerName[] = "VK_LAYER_KHRONOS_validation";

// vkGetEventStatus 'can' be used for synchronization, but cannot be (host-)waited on.
// we poll until receiving VK_EVENT_SET, when the capture returned it.
constexpr auto kGetEventStatusPollInterval = std::chrono::microseconds(100);

const std::unordered_set<std::string> kSurfaceExtensions = {
    VK_KHR_ANDROID_SURFACE_EXTENSION_NAME,  VK_MVK_IOS_SURFACE_EXTENSION_NAME,
    VK_MVK_MACOS_SURFACE_EXTENSION_NAME,    VK_KHR_MIR_SURFACE_EXTENSION_NAME,
    VK_NN_VI_SURFACE_EXTENSION_NAME,        VK_KHR_WAYLAND_SURFACE_EXTENSION_NAME,
    VK_KHR_WIN32_SURFACE_EXTENSION_NAME,    VK_KHR_XCB_SURFACE_EXTENSION_NAME,
    VK_KHR_XLIB_SURFACE_EXTENSION_NAME,     VK_EXT_METAL_SURFACE_EXTENSION_NAME,
    VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME,
};

// Device extensions to enable for trimming state setup, when available.
const std::unordered_set<std::string> kTrimStateSetupDeviceExtensions = { VK_EXT_SHADER_STENCIL_EXPORT_EXTENSION_NAME };

const std::unordered_set<std::string> kFunctionsAllowedToReturnDifferentCodeThanCapture = {
    "vkSetDebugUtilsObjectNameEXT", "vkSetDebugUtilsObjectTagEXT"
};

// LUT of allowed differing Vulkan return-types caused by replay-timing (mapping: capture -> replay)
const std::unordered_map<VkResult, VkResult> kResultValuesAllowedByReplayTiming = { { VK_TIMEOUT, VK_SUCCESS },
                                                                                    { VK_NOT_READY, VK_SUCCESS },
                                                                                    { VK_EVENT_RESET, VK_EVENT_SET } };

// LUT of allowed differing Vulkan return-types caused by the replay-environment (mapping: capture -> replay)
const std::unordered_map<VkResult, VkResult> kResultValuesAllowedByReplayEnvironment = {
    { VK_ERROR_OUT_OF_DATE_KHR, VK_SUCCESS },
    { VK_SUBOPTIMAL_KHR, VK_SUCCESS },
    { VK_INCOMPLETE, VK_SUCCESS },
    { VK_ERROR_FORMAT_NOT_SUPPORTED, VK_SUCCESS },
    { VK_ERROR_OUT_OF_POOL_MEMORY, VK_SUCCESS }
};

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugReportCallback(VkDebugReportFlagsEXT      flags,
                                                          VkDebugReportObjectTypeEXT objectType,
                                                          uint64_t                   object,
                                                          size_t                     location,
                                                          int32_t                    messageCode,
                                                          const char*                pLayerPrefix,
                                                          const char*                pMessage,
                                                          void*                      pUserData)
{
    GFXRECON_UNREFERENCED_PARAMETER(objectType);
    GFXRECON_UNREFERENCED_PARAMETER(object);
    GFXRECON_UNREFERENCED_PARAMETER(location);
    GFXRECON_UNREFERENCED_PARAMETER(messageCode);
    GFXRECON_UNREFERENCED_PARAMETER(pUserData);

    if ((pLayerPrefix != nullptr) && (pMessage != nullptr) &&
        ((flags & VK_DEBUG_REPORT_ERROR_BIT_EXT) == VK_DEBUG_REPORT_ERROR_BIT_EXT))
    {
        GFXRECON_WRITE_CONSOLE("DEBUG REPORT: %s: %s", pLayerPrefix, pMessage);
    }

    return VK_FALSE;
}

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugUtilsCallback(VkDebugUtilsMessageSeverityFlagBitsEXT      messageSeverity,
                                                         VkDebugUtilsMessageTypeFlagsEXT             messageTypes,
                                                         const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                                                         void*                                       pUserData)
{
    VulkanReplayConsumerBase* replay_consumer = static_cast<VulkanReplayConsumerBase*>(pUserData);
    uint64_t                  frame_number    = replay_consumer->GetFrameNumber();

    // Allow pCallbackData->pMessageIdName to be nullptr by defining a default string for message id name
    const char* message_id_name = "(nullptr)";
    if ((pCallbackData != nullptr) && (pCallbackData->pMessageIdName != nullptr))
    {
        message_id_name = pCallbackData->pMessageIdName;
    }

    if ((pCallbackData != nullptr) && (pCallbackData->pMessage != nullptr))
    {
        if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
        {
            GFXRECON_LOG_ERROR(
                "DEBUG MESSENGER: Frame #%i: %s: %s", frame_number, message_id_name, pCallbackData->pMessage);
        }
        else if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
        {
            GFXRECON_LOG_WARNING(
                "DEBUG MESSENGER: Frame #%i: %s: %s", frame_number, message_id_name, pCallbackData->pMessage);
        }
        else if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT)
        {
            GFXRECON_LOG_INFO(
                "DEBUG MESSENGER: Frame #%i: %s: %s", frame_number, message_id_name, pCallbackData->pMessage);
        }
        else
        {
            GFXRECON_LOG_DEBUG(
                "DEBUG MESSENGER: Frame #%i: %s: %s", frame_number, message_id_name, pCallbackData->pMessage);
        }
    }

    return VK_FALSE;
}

#if defined(VK_USE_PLATFORM_ANDROID_KHR)
static uint32_t GetHardwareBufferFormatBpp(uint32_t format)
{
    switch (format)
    {
        case AHARDWAREBUFFER_FORMAT_BLOB:
        case AHARDWAREBUFFER_FORMAT_S8_UINT: // VK_FORMAT_S8_UINT
            return 1;
        case AHARDWAREBUFFER_FORMAT_R5G6B5_UNORM: // VK_FORMAT_R5G6B5_UNORM_PACK16
        case AHARDWAREBUFFER_FORMAT_D16_UNORM:    // VK_FORMAT_D16_UNORM
            return 2;
        case AHARDWAREBUFFER_FORMAT_R8G8B8_UNORM: // VK_FORMAT_R8G8B8_UNORM
            return 3;
        case AHARDWAREBUFFER_FORMAT_R8G8B8A8_UNORM:    // VK_FORMAT_R8G8B8A8_UNORM
        case AHARDWAREBUFFER_FORMAT_R8G8B8X8_UNORM:    // VK_FORMAT_R8G8B8A8_UNORM
        case AHARDWAREBUFFER_FORMAT_R10G10B10A2_UNORM: // VK_FORMAT_A2B10G10R10_UNORM_PACK32
        case AHARDWAREBUFFER_FORMAT_D24_UNORM:         // VK_FORMAT_X8_D24_UNORM_PACK32
        case AHARDWAREBUFFER_FORMAT_D24_UNORM_S8_UINT: // VK_FORMAT_D24_UNORM_S8_UINT
        case AHARDWAREBUFFER_FORMAT_D32_FLOAT:         // VK_FORMAT_D32_SFLOAT
            return 4;
        case AHARDWAREBUFFER_FORMAT_R16G16B16A16_FLOAT: // VK_FORMAT_R16G16B16A16_SFLOAT
        case AHARDWAREBUFFER_FORMAT_D32_FLOAT_S8_UINT:  // VK_FORMAT_D32_SFLOAT_S8_UINT
            return 8;
        default:
            break;
    }

    return 0;
}
#endif

VulkanReplayConsumerBase::VulkanReplayConsumerBase(std::shared_ptr<application::Application> application,
                                                   const VulkanReplayOptions&                options) :
    options_(options),
    loader_handle_(nullptr), get_instance_proc_addr_(nullptr), create_instance_proc_(nullptr),
    application_(application), loading_trim_state_(false), replaying_trimmed_capture_(false), fps_info_(nullptr),
    have_imported_semaphores_(false), omitted_pipeline_cache_data_(false),
    save_pipeline_caches_to_file(!options.save_pipeline_cache_filename.empty()),
    load_pipeline_caches_from_file(!options.load_pipeline_cache_filename.empty()),
    load_save_caches_in_same_file(!options.save_pipeline_cache_filename.empty() &&
                                  options.save_pipeline_cache_filename == options.load_pipeline_cache_filename)
{
    object_info_table_ = CommonObjectInfoTable::GetSingleton();
    assert(object_info_table_);

    assert(application_ != nullptr);
    assert(options.create_resource_allocator != nullptr);

    if (!options.screenshot_ranges.empty())
    {
        screenshot_controller_ = std::make_unique<ScreenshotController>(options);

        if (options.screenshot_results)
        {
            screenshot_json_ = std::make_unique<VulkanScreenshotJson>(options, *screenshot_controller_);
        }
    }

    switch (options.swapchain_option)
    {
        case util::SwapchainOption::kCaptured:
            swapchain_ = std::make_unique<VulkanCapturedSwapchain>();
            break;
        case util::SwapchainOption::kOffscreen:
            swapchain_ = std::make_unique<VulkanOffscreenSwapchain>();
            break;
        default:
            swapchain_ = std::make_unique<VulkanVirtualSwapchain>();
    }

    VulkanSwapchainOptions swapchain_options;
    swapchain_options.force_windowed                     = options_.force_windowed;
    swapchain_options.windowed_width                     = options_.windowed_width;
    swapchain_options.windowed_height                    = options_.windowed_height;
    swapchain_options.force_windowed_origin              = options_.force_windowed_origin;
    swapchain_options.window_topleft_x                   = options_.window_topleft_x;
    swapchain_options.window_topleft_y                   = options_.window_topleft_y;
    swapchain_options.virtual_swapchain_skip_blit        = options_.virtual_swapchain_skip_blit;
    swapchain_options.surface_index                      = options_.surface_index;
    swapchain_options.offscreen_swapchain_frame_boundary = options_.offscreen_swapchain_frame_boundary;
    swapchain_options.present_mode_option                = options_.present_mode_option;
    swapchain_->SetOptions(swapchain_options);

    // Enable/disable debug-utils labels around replay-injected commands (--annotate-injected-commands).
    // This is a process-wide flag read by VulkanInjectedDeviceCalls at each injection site.
    graphics::SetAnnotateInjectedCommands(options_.annotate_injected_commands);

    if (options_.enable_debug_device_lost)
    {
        GFXRECON_LOG_WARNING("This debugging feature has not been implemented for Vulkan.");
    }

    if (UseAsyncOperations())
    {
        int32_t num_threads = options_.num_pipeline_creation_jobs;
        if (num_threads < 0)
        {
            num_threads += (int32_t)std::thread::hardware_concurrency();
        }
        background_queue_.set_num_threads(std::clamp<uint32_t>(num_threads, 0, std::thread::hardware_concurrency()));
    }

    if (save_pipeline_caches_to_file)
    {
        FILE*      file = nullptr;
        const bool file_exists =
            (util::platform::FileOpen(&file, options_.save_pipeline_cache_filename.c_str(), "r") == 0);
        if (file_exists)
        {
            util::platform::FileClose(file);
        }

        // Empty file if --load-pipeline-cache and --save-pipeline-cache do not point to the same file or when only
        // --save is requested.
        // Create an empty file when load_save_caches_in_same_file is true but the file does not exist. This should
        // prevent warnings about the failures to open the file when --load will attempt to read caches, before --save
        // gets a chance to store them in the same file
        if ((!load_save_caches_in_same_file || !load_pipeline_caches_from_file) ||
            (load_pipeline_caches_from_file && !file_exists))
        {
            const auto error = util::platform::FileOpen(&file, options_.save_pipeline_cache_filename.c_str(), "w");
            if (error)
            {
                GFXRECON_LOG_FATAL("Could not open pipeline cache file '%s'. Error: '%s'",
                                   options_.save_pipeline_cache_filename.c_str(),
                                   strerror(error));
            }
            util::platform::FileClose(file);
        }
    }
}

void VulkanReplayConsumerBase::SavePipelineCachesToFile()
{
    for (const auto& [handle_id, cache] : tracked_pipeline_caches_)
    {
        SavePipelineCache(handle_id, cache);
    }

    tracked_pipeline_caches_.clear();
}

VulkanReplayConsumerBase::~VulkanReplayConsumerBase()
{
    if (save_pipeline_caches_to_file)
    {
        SavePipelineCachesToFile();
    }

    // Idle all devices before destroying other resources.
    VulkanReplayConsumerBase::WaitDevicesIdle();

    // No block follows the last one that was replayed: take the snapshots of the resources that were requested after
    // it, while the per-device replay resources they use still exist. A snapshot requested after a block that the
    // replay never got to is not taken.
    if (options_.dumping_resources && resource_dumper_ != nullptr && resource_dumper_->HasPendingBlockSnapshots())
    {
        resource_dumper_->ProcessBlockBoundary(block_index_ + 1);
    }

    // free per-device replay resources: replacers, command buffer utils, frame warm up, injected timeline semaphores
    device_contexts_.clear();

    // process queued async tasks
    background_queue_.join_all();
    main_thread_queue_.poll();

    // This will call the destructor for dump resources.
    // This needs to be done before parent devices are destroyed
    resource_dumper_ = nullptr;

    // Cleanup screenshot resources before destroying device.
    object_info_table_->VisitVkDeviceInfo([this](const VulkanDeviceInfo* info) {
        assert(info != nullptr);
        VkDevice device = info->handle;
    });

    object_cleanup::FreeAllLiveObjects(
        object_info_table_,
        false,
        true,
        [this](const void* handle) { return GetInstanceTable(handle); },
        [this](const void* handle) { return GetInjectedDeviceCalls(handle); },
        swapchain_.get());

    swapchain_->Clean();

    // Cleanup internal instance resources before destroying instances
    object_info_table_->VisitVkInstanceInfo(
        [this](const VulkanInstanceInfo* info) { DestroyInternalInstanceResources(info); });

    // Finally destroy vkInstances
    object_cleanup::FreeAllLiveInstances(
        object_info_table_, false, true, [this](const void* handle) { return GetInstanceTable(handle); });

    if (loader_handle_ != nullptr)
    {
        graphics::ReleaseLoader(loader_handle_);
    }

    CommonObjectInfoTable::ReleaseSingleton();
    object_info_table_ = nullptr;
}

void VulkanReplayConsumerBase::WaitDevicesIdle()
{
    object_info_table_->VisitVkDeviceInfo([this](const VulkanDeviceInfo* info) {
        assert(info != nullptr);
        VkDevice device = info->handle;

        auto device_table = GetInjectedDeviceCalls(device);
        auto injected     = device_table.Open();
        injected->DeviceWaitIdle(device);
    });
}

void VulkanReplayConsumerBase::ProcessStateBeginMarker(uint64_t frame_number)
{
    GFXRECON_UNREFERENCED_PARAMETER(frame_number);
    loading_trim_state_ = true;

    application_->GetReplayEventSink()->StateSetupBegin();

    // If a trace file has the state begin marker, it must be a trim trace file.
    replaying_trimmed_capture_ = true;
}

void VulkanReplayConsumerBase::ProcessStateEndMarker(uint64_t frame_number)
{
    GFXRECON_UNREFERENCED_PARAMETER(frame_number);
    loading_trim_state_ = false;
    if (fps_info_ != nullptr)
    {
        fps_info_->ProcessStateEndMarker(frame_number);
    }

    if (options_.dumping_resources)
    {
        resource_dumper_->ProcessStateEndMarker();
    }

    application_->GetReplayEventSink()->StateSetupEnd();
}

void VulkanReplayConsumerBase::ProcessDisplayMessageCommand(const std::string& message)
{
    GFXRECON_LOG_INFO("Vulkan Trace Message: %s", message.c_str());
}

void VulkanReplayConsumerBase::ProcessFillMemoryCommand(uint64_t       memory_id,
                                                        uint64_t       offset,
                                                        uint64_t       size,
                                                        const uint8_t* data)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

    // We need to find the device memory associated with this ID, and then lookup its mapped pointer.
    const VulkanDeviceMemoryInfo* memory_info = object_info_table_->GetVkDeviceMemoryInfo(memory_id);

    if (memory_info != nullptr)
    {
        auto allocator = memory_info->allocator;

        if (allocator != nullptr)
        {
            result = allocator->WriteMappedMemoryRange(memory_info->allocator_data, offset, size, data);
        }
        else
        {
            GFXRECON_LOG_WARNING("Skipping memory fill for VkDeviceMemory object (ID = %" PRIu64
                                 ") that is not associated with a resource allocator",
                                 memory_id);
        }
    }
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
    else
    {
        auto entry = hardware_buffer_memory_info_.find(memory_id);
        if (entry != hardware_buffer_memory_info_.end())
        {
            result = VK_SUCCESS;

            void*                           buffer_data = nullptr;
            const HardwareBufferMemoryInfo& buffer_info = entry->second;

            AHardwareBuffer_Desc desc;
            AHardwareBuffer_describe(buffer_info.hardware_buffer, &desc);

            if ((desc.usage & AHARDWAREBUFFER_USAGE_CPU_READ_MASK) != 0)
            {

                int lock_result = AHardwareBuffer_lock(
                    buffer_info.hardware_buffer, AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN, -1, nullptr, &buffer_data);

                if (lock_result == 0)
                {
                    assert(buffer_data != nullptr);

                    if (buffer_info.plane_info.size() == 1)
                    {
                        GFXRECON_CHECK_CONVERSION_DATA_LOSS(size_t, size);
                        GFXRECON_CHECK_CONVERSION_DATA_LOSS(size_t, offset);

                        size_t   data_size         = static_cast<size_t>(size);
                        size_t   data_offset       = static_cast<size_t>(offset);
                        size_t   capture_row_pitch = buffer_info.plane_info[0].capture_row_pitch;
                        size_t   replay_row_pitch  = buffer_info.plane_info[0].replay_row_pitch;
                        uint32_t height            = buffer_info.plane_info[0].height;

                        resource::CopyImageSubresourceMemory(static_cast<uint8_t*>(buffer_data),
                                                             data,
                                                             data_offset,
                                                             data_size,
                                                             replay_row_pitch,
                                                             capture_row_pitch,
                                                             height);
                    }
                    else
                    {
                        // TODO: multi-plane image format support when strides do not match.
                        GFXRECON_LOG_WARNING(
                            "Ignoring fill memory command for AHardwareBuffer with multi-plane format and "
                            "mismatched capture/replay strides (Memory ID = %" PRIu64 "): support not yet implemented",
                            memory_id);
                    }

                    lock_result = AHardwareBuffer_unlock(buffer_info.hardware_buffer, nullptr);
                    if (lock_result != 0)
                    {
                        GFXRECON_LOG_WARNING(
                            "AHardwareBuffer_unlock failed for AHardwareBuffer object (Memory ID = %" PRIu64 ")",
                            memory_id);
                    }
                }
                else
                {
                    GFXRECON_LOG_WARNING(
                        "AHardwareBuffer_lock failed for AHardwareBuffer object (Memory ID = %" PRIu64 ")", memory_id);
                }
            }
            else if (buffer_info.device_id != 0)
            {
                // Need to fill AHB memory from Vulkan.

                VkResult vk_result = VK_SUCCESS;

                VulkanDeviceInfo* device_info  = object_info_table_->GetVkDeviceInfo(buffer_info.device_id);
                VkDevice          device       = device_info->handle;
                auto              device_table = GetInjectedDeviceCalls(device);
                auto              injected     = device_table.Open();
                auto physical_device_info      = object_info_table_->GetVkPhysicalDeviceInfo(device_info->parent_id);
                auto memory_properties         = &physical_device_info->capture_memory_properties;

                VkAndroidHardwareBufferFormatPropertiesANDROID format_properties;
                format_properties.sType = VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_PROPERTIES_ANDROID;
                format_properties.pNext = nullptr;

                VkAndroidHardwareBufferPropertiesANDROID properties;
                properties.sType = VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_PROPERTIES_ANDROID;
                properties.pNext = &format_properties;

                if (vk_result == VK_SUCCESS)
                    vk_result = injected->GetAndroidHardwareBufferPropertiesANDROID(
                        device, buffer_info.hardware_buffer, &properties);

                // External format data cannot be refilled at replay time, therefore we expect format to be defined.
                if (format_properties.format == VK_FORMAT_UNDEFINED)
                {
                    GFXRECON_LOG_ERROR("Can not fill GPU AHB with unknown Vulkan format.");
                    if (format_properties.externalFormat != 0)
                    {
                        GFXRECON_LOG_ERROR("Replaying GPU AHB with external format is not supported.");
                    }
                    return;
                }

                const VkDeviceSize ahb_size = properties.allocationSize;
                GFXRECON_ASSERT(ahb_size != 0);

                VkExternalMemoryImageCreateInfo external_memory_image_create_info;
                external_memory_image_create_info.sType = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO;
                external_memory_image_create_info.pNext = nullptr;
                external_memory_image_create_info.handleTypes =
                    VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID;

                VkImageUsageFlags image_usage  = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
                VkImageLayout     final_layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
                if (desc.usage & AHARDWAREBUFFER_USAGE_GPU_SAMPLED_IMAGE)
                {
                    final_layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
                    image_usage |= VK_IMAGE_USAGE_SAMPLED_BIT;
                }
                if (desc.usage & AHARDWAREBUFFER_USAGE_GPU_COLOR_OUTPUT)
                {
                    final_layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
                    image_usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
                }

                VkImageCreateInfo image_info;
                image_info.sType                 = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
                image_info.pNext                 = &external_memory_image_create_info;
                image_info.flags                 = 0u;
                image_info.imageType             = VK_IMAGE_TYPE_2D;
                image_info.format                = format_properties.format;
                image_info.extent                = { desc.width, desc.height, 1u };
                image_info.mipLevels             = 1u;
                image_info.arrayLayers           = 1u;
                image_info.samples               = VK_SAMPLE_COUNT_1_BIT;
                image_info.tiling                = VK_IMAGE_TILING_OPTIMAL;
                image_info.usage                 = image_usage;
                image_info.sharingMode           = VK_SHARING_MODE_EXCLUSIVE;
                image_info.queueFamilyIndexCount = 0u;
                image_info.pQueueFamilyIndices   = nullptr;
                image_info.initialLayout         = VK_IMAGE_LAYOUT_UNDEFINED;

                VkImage ahb_image = VK_NULL_HANDLE;
                if (vk_result == VK_SUCCESS)
                    vk_result = injected->CreateImage(device, &image_info, nullptr, &ahb_image);

                VkImportAndroidHardwareBufferInfoANDROID import_ahb_info = {};
                import_ahb_info.sType  = VK_STRUCTURE_TYPE_IMPORT_ANDROID_HARDWARE_BUFFER_INFO_ANDROID;
                import_ahb_info.pNext  = nullptr;
                import_ahb_info.buffer = buffer_info.hardware_buffer;

                VkMemoryDedicatedAllocateInfo memory_dedicated_allocate_info = {};
                memory_dedicated_allocate_info.sType  = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO;
                memory_dedicated_allocate_info.pNext  = &import_ahb_info;
                memory_dedicated_allocate_info.image  = ahb_image;
                memory_dedicated_allocate_info.buffer = VK_NULL_HANDLE;

                VkMemoryAllocateInfo memory_allocate_info = {};
                memory_allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
                memory_allocate_info.pNext                = &memory_dedicated_allocate_info;
                memory_allocate_info.allocationSize       = ahb_size;

                uint32_t memory_index = memory_properties->memoryTypeCount;
                for (uint32_t i = 0; i < memory_properties->memoryTypeCount; ++i)
                {
                    if ((properties.memoryTypeBits & (1 << i)) &&
                        (memory_properties->memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT) > 0)
                    {
                        memory_index = i;
                        break;
                    }
                }
                GFXRECON_ASSERT(memory_index < memory_properties->memoryTypeCount);
                memory_allocate_info.memoryTypeIndex = memory_index;

                VkDeviceMemory image_memory = VK_NULL_HANDLE;
                if (vk_result == VK_SUCCESS)
                    vk_result = injected->AllocateMemory(device, &memory_allocate_info, nullptr, &image_memory);

                if (vk_result == VK_SUCCESS)
                    vk_result = injected->BindImageMemory(device, ahb_image, image_memory, 0);

                ProcessBeginResourceInitCommand(buffer_info.device_id, size, size);

                VulkanResourceInitializer* initializer = GetDeviceResourceInitializer(device_info);

                std::vector<VkImageAspectFlagBits> aspects;
                graphics::GetFormatAspects(image_info.format, &aspects);

                for (auto aspect : aspects)
                {
                    VkImageAspectFlags aspect_flags = aspect;

                    VkBufferImageCopy copy_region = {};
                    copy_region.imageSubresource  = { aspect_flags, 0, 0, 1 };
                    copy_region.imageExtent       = { desc.width, desc.height, 1 };

                    initializer->InitializeImage(size,
                                                 data,
                                                 0,
                                                 ahb_image,
                                                 image_info.imageType,
                                                 image_info.format,
                                                 image_info.extent,
                                                 aspect,
                                                 image_info.samples,
                                                 image_info.usage,
                                                 image_info.initialLayout,
                                                 final_layout,
                                                 image_info.arrayLayers,
                                                 1,
                                                 &copy_region);
                }

                ProcessEndResourceInitCommand(buffer_info.device_id);

                injected->FreeMemory(device, image_memory, nullptr);
                injected->DestroyImage(device, ahb_image, nullptr);

                if (vk_result != VK_SUCCESS)
                    GFXRECON_LOG_ERROR("Failed to copy data to AHardwareBuffer that is not cpu readable");
            }
        }
    }
#endif

    if (result == VK_ERROR_MEMORY_MAP_FAILED)
    {
        GFXRECON_LOG_WARNING("Skipping memory fill for VkDeviceMemory object (ID = %" PRIu64 ") that is not mapped",
                             memory_id);
    }
    else if (result == VK_ERROR_INITIALIZATION_FAILED)
    {
        GFXRECON_LOG_WARNING("Skipping memory fill for unrecognized VkDeviceMemory object (ID = %" PRIu64 ")",
                             memory_id);
    }
}

void VulkanReplayConsumerBase::ProcessResizeWindowCommand(format::HandleId surface_id, uint32_t width, uint32_t height)
{
    // We need to find the surface associated with this ID, and then lookup its window.
    const VulkanSurfaceKHRInfo* surface_info = object_info_table_->GetVkSurfaceKHRInfo(surface_id);

    if (surface_info != nullptr)
    {
        Window* window = surface_info->window;

        if (window != nullptr)
        {
            window->SetSize(width, height);
        }
        else
        {
            if (options_.swapchain_option == util::SwapchainOption::kOffscreen)
            {
                GFXRECON_LOG_DEBUG("Skipping window resize for VkSurface object (ID = %" PRIu64
                                   ") without an associated window",
                                   surface_id);
            }
            else
            {
                GFXRECON_LOG_WARNING("Skipping window resize for VkSurface object (ID = %" PRIu64
                                     ") without an associated window",
                                     surface_id);
            }
        }
    }
    else
    {
        GFXRECON_LOG_WARNING("Skipping window resize for unrecognized VkSurface object (ID = %" PRIu64 ")", surface_id);
    }
}

void VulkanReplayConsumerBase::ProcessResizeWindowCommand2(format::HandleId surface_id,
                                                           uint32_t         width,
                                                           uint32_t         height,
                                                           uint32_t         pre_transform)
{
    // We need to find the surface associated with this ID, and then lookup its window.
    const VulkanSurfaceKHRInfo* surface_info = object_info_table_->GetVkSurfaceKHRInfo(surface_id);

    if (surface_info != nullptr)
    {
        Window* window = surface_info->window;

        if (window != nullptr)
        {
            window->SetSizePreTransform(width, height, pre_transform);
        }
        else
        {
            if (options_.swapchain_option == util::SwapchainOption::kOffscreen)
            {
                GFXRECON_LOG_DEBUG("Skipping window resize for VkSurface object (ID = %" PRIu64
                                   ") without an associated window",
                                   surface_id);
            }
            else
            {
                GFXRECON_LOG_WARNING("Skipping window resize for VkSurface object (ID = %" PRIu64
                                     ") without an associated window",
                                     surface_id);
            }
        }
    }
    else
    {
        GFXRECON_LOG_WARNING("Skipping window resize for unrecognized VkSurface object (ID = %" PRIu64 ")", surface_id);
    }
}

void VulkanReplayConsumerBase::ProcessCreateHardwareBufferCommand(
    format::HandleId                                    device_id,
    format::HandleId                                    memory_id,
    uint64_t                                            buffer_id,
    uint32_t                                            format,
    uint32_t                                            width,
    uint32_t                                            height,
    uint32_t                                            stride,
    uint64_t                                            usage,
    uint32_t                                            layers,
    const std::vector<format::HardwareBufferPlaneInfo>& plane_info)
{
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
    assert(hardware_buffers_.find(buffer_id) == hardware_buffers_.end());

    // In case of a AHB GPU visible only, we could not capture data in its external format.
    // Data was sampled in RGBA format, so we override format and stride.
    if ((usage & AHARDWAREBUFFER_USAGE_CPU_WRITE_MASK) == 0)
    {
        format = AHARDWAREBUFFER_FORMAT_R8G8B8A8_UNORM;
        stride = width;
    }

    AHardwareBuffer_Desc desc = {};
    desc.format               = format;
    desc.height               = height;
    desc.layers               = layers;
    desc.usage                = usage;
    desc.width                = width;

    AHardwareBuffer* buffer = nullptr;
    int              result = AHardwareBuffer_allocate(&desc, &buffer);
    if ((result == 0) && (buffer != nullptr))
    {
        hardware_buffers_[buffer_id] = memory_id;

        result = -1;

        std::vector<format::HardwareBufferPlaneInfo> replay_plane_info;

        // The multi-plane functions are declared for API 26, but are only available to link with API 29.  So, this
        // could be turned into a run-time check dependent on dlsym returning a valid pointer for
        // AHardwareBuffer_lockPlanes.
#if __ANDROID_API__ >= 29
        if (desc.usage & AHARDWAREBUFFER_USAGE_CPU_WRITE_MASK)
        {
            AHardwareBuffer_Planes ahb_planes;
            result =
                AHardwareBuffer_lockPlanes(buffer, AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN, -1, nullptr, &ahb_planes);
            if (result == 0)
            {
                void* data = ahb_planes.planes[0].data;

                for (uint32_t i = 0; i < ahb_planes.planeCount; ++i)
                {
                    format::HardwareBufferPlaneInfo ahb_plane_info;
                    ahb_plane_info.offset =
                        reinterpret_cast<uint8_t*>(ahb_planes.planes[i].data) - reinterpret_cast<uint8_t*>(data);
                    ahb_plane_info.pixel_stride = ahb_planes.planes[i].pixelStride;
                    ahb_plane_info.row_pitch    = ahb_planes.planes[i].rowStride;
                    replay_plane_info.emplace_back(std::move(ahb_plane_info));
                }

                if (AHardwareBuffer_unlock(buffer, nullptr) != 0)
                {
                    GFXRECON_LOG_ERROR("AHardwareBuffer_unlock failed for AHardwareBuffer object (Buffer ID = %" PRIu64
                                       ", Memory ID = %" PRIu64 ")",
                                       buffer_id,
                                       memory_id);
                }
            }
            else
            {
                GFXRECON_LOG_WARNING("AHardwareBuffer_lockPlanes failed.");
            }
        }
#endif

        HardwareBufferMemoryInfo& memory_info = hardware_buffer_memory_info_[memory_id];
        memory_info.hardware_buffer           = buffer;
        memory_info.device_id                 = device_id;
        memory_info.compatible_strides        = true;

        // Check for matching strides.
        if (plane_info.empty() || replay_plane_info.empty())
        {
            uint32_t bpp = GetHardwareBufferFormatBpp(format);

            AHardwareBuffer_describe(buffer, &desc);
            if (stride != desc.stride)
            {
                memory_info.compatible_strides = false;
            }

            memory_info.plane_info.resize(1);
            memory_info.plane_info[0].capture_offset    = 0;
            memory_info.plane_info[0].replay_offset     = 0;
            memory_info.plane_info[0].capture_row_pitch = bpp * stride;
            memory_info.plane_info[0].replay_row_pitch  = bpp * desc.stride;
            memory_info.plane_info[0].height            = height;
        }
        else
        {
            assert(plane_info.size() == replay_plane_info.size());

            size_t layer_count = plane_info.size();

            memory_info.plane_info.resize(layer_count);

            for (size_t i = 0; i < layer_count; ++i)
            {
                memory_info.plane_info[i].capture_offset    = plane_info[i].offset;
                memory_info.plane_info[i].replay_offset     = replay_plane_info[i].offset;
                memory_info.plane_info[i].capture_row_pitch = plane_info[i].row_pitch;
                memory_info.plane_info[i].replay_row_pitch  = replay_plane_info[i].row_pitch;
                memory_info.plane_info[i].height            = height;

                if ((plane_info[i].offset != replay_plane_info[i].offset) ||
                    (plane_info[i].row_pitch != replay_plane_info[i].row_pitch))
                {
                    memory_info.compatible_strides = false;
                }
            }
        }
    }
    else
    {
        GFXRECON_LOG_ERROR("AHardwareBuffer_allocate failed for AHardwareBuffer object (Buffer ID = %" PRIu64
                           ", Memory ID = %" PRIu64 ")",
                           buffer_id,
                           memory_id);
    }
#else
    GFXRECON_UNREFERENCED_PARAMETER(memory_id);
    GFXRECON_UNREFERENCED_PARAMETER(buffer_id);
    GFXRECON_UNREFERENCED_PARAMETER(format);
    GFXRECON_UNREFERENCED_PARAMETER(width);
    GFXRECON_UNREFERENCED_PARAMETER(height);
    GFXRECON_UNREFERENCED_PARAMETER(stride);
    GFXRECON_UNREFERENCED_PARAMETER(usage);
    GFXRECON_UNREFERENCED_PARAMETER(layers);
    GFXRECON_UNREFERENCED_PARAMETER(plane_info);
#endif
}

void VulkanReplayConsumerBase::ProcessDestroyHardwareBufferCommand(uint64_t buffer_id)
{
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
    auto entry = hardware_buffers_.find(buffer_id);
    if (entry != hardware_buffers_.end())
    {
        auto memory_info = hardware_buffer_memory_info_.find(entry->second);
        if (memory_info != hardware_buffer_memory_info_.end())
        {
            AHardwareBuffer_release(memory_info->second.hardware_buffer);
            hardware_buffer_memory_info_.erase(memory_info);
        }
        hardware_buffers_.erase(entry);
    }
    else
    {
        GFXRECON_LOG_WARNING("Skipping destroy for unrecognized AHardwareBuffer object (Buffer ID = %" PRIu64 ")",
                             buffer_id);
    }
#else
    GFXRECON_UNREFERENCED_PARAMETER(buffer_id);
#endif
}

AHardwareBuffer* VulkanReplayConsumerBase::GetHardwareBuffer(uint64_t buffer_id) const
{
    auto entry = hardware_buffers_.find(buffer_id);
    if (entry == hardware_buffers_.end())
    {
        return nullptr;
    }

    auto memory_info = hardware_buffer_memory_info_.find(entry->second);
    return (memory_info != hardware_buffer_memory_info_.end()) ? memory_info->second.hardware_buffer : nullptr;
}

void VulkanReplayConsumerBase::ProcessSetDevicePropertiesCommand(format::HandleId physical_device_id,
                                                                 uint32_t         api_version,
                                                                 uint32_t         driver_version,
                                                                 uint32_t         vendor_id,
                                                                 uint32_t         device_id,
                                                                 uint32_t         device_type,
                                                                 const uint8_t pipeline_cache_uuid[format::kUuidSize],
                                                                 const std::string& device_name)
{
    VulkanPhysicalDeviceInfo* physical_device_info = object_info_table_->GetVkPhysicalDeviceInfo(physical_device_id);

    if (physical_device_info != nullptr)
    {
        physical_device_info->capture_api_version    = api_version;
        physical_device_info->capture_driver_version = driver_version;
        physical_device_info->capture_vendor_id      = vendor_id;
        physical_device_info->capture_device_id      = device_id;
        physical_device_info->capture_device_type    = static_cast<VkPhysicalDeviceType>(device_type);
        physical_device_info->capture_device_name    = device_name;

        util::platform::MemoryCopy(physical_device_info->capture_pipeline_cache_uuid,
                                   format::kUuidSize,
                                   pipeline_cache_uuid,
                                   format::kUuidSize);
    }
}

void VulkanReplayConsumerBase::ProcessSetDeviceMemoryPropertiesCommand(
    format::HandleId                             physical_device_id,
    const std::vector<format::DeviceMemoryType>& memory_types,
    const std::vector<format::DeviceMemoryHeap>& memory_heaps)
{
    VulkanPhysicalDeviceInfo* physical_device_info = object_info_table_->GetVkPhysicalDeviceInfo(physical_device_id);

    if (physical_device_info != nullptr)
    {
        VkPhysicalDeviceMemoryProperties* memory_properties = &physical_device_info->capture_memory_properties;

        memory_properties->memoryTypeCount = static_cast<uint32_t>(memory_types.size());
        memory_properties->memoryHeapCount = static_cast<uint32_t>(memory_heaps.size());

        for (uint32_t i = 0; i < memory_properties->memoryTypeCount; ++i)
        {
            memory_properties->memoryTypes[i].propertyFlags = memory_types[i].property_flags;
            memory_properties->memoryTypes[i].heapIndex     = memory_types[i].heap_index;
        }

        for (uint32_t i = 0; i < memory_properties->memoryHeapCount; ++i)
        {
            memory_properties->memoryHeaps[i].size  = memory_heaps[i].size;
            memory_properties->memoryHeaps[i].flags = memory_heaps[i].flags;
        }
    }
}

void VulkanReplayConsumerBase::ProcessSetOpaqueAddressCommand(format::HandleId device_id,
                                                              format::HandleId object_id,
                                                              uint64_t         address)
{
    VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(device_id);

    if (device_info != nullptr)
    {
        // Store the opaque address to use at object creation.
        device_info->opaque_addresses[object_id] = address;
    }
}

void VulkanReplayConsumerBase::ProcessSetOpaqueDescriptorDataCommand(format::HandleId device_id,
                                                                     format::HandleId object_id,
                                                                     uint32_t         data_size,
                                                                     const uint8_t*   data)
{
    VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(device_id);

    if (device_info != nullptr && data != nullptr && data_size > 0)
    {
        // Store the opaque data (VK_EXT_descriptor_buffer or VK_EXT_descriptor_heap) to use at object creation.
        device_info->opaque_descriptor_data[object_id] = { data, data + data_size };
    }
}

void VulkanReplayConsumerBase::ProcessSetRayTracingShaderGroupHandlesCommand(format::HandleId device_id,
                                                                             format::HandleId pipeline_id,
                                                                             size_t           data_size,
                                                                             const uint8_t*   data)
{
    VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(device_id);
    if (device_info != nullptr)
    {
        // There should only be one dataset per pipeline. But if we are doing frame looping,
        // pipeline_id may already have a dataset associated with it from a prior frame
        // iteration. We check to see if pipeline_id has a dataset and skip adding the
        // dataset if that is the case.
        if (device_info->shader_group_handles.find(pipeline_id) == device_info->shader_group_handles.end())
        {
            // Store the ray tracing shader group handle data to use at ray tracing pipeline creation.
            device_info->shader_group_handles.emplace(pipeline_id, std::vector<uint8_t>(data, data + data_size));
        }
    }
}

void VulkanReplayConsumerBase::ProcessSetSwapchainImageStateCommand(
    format::HandleId                                    device_id,
    format::HandleId                                    swapchain_id,
    uint32_t                                            last_presented_image,
    const std::vector<format::SwapchainImageStateInfo>& image_info)
{
    const VulkanDeviceInfo* device_info    = object_info_table_->GetVkDeviceInfo(device_id);
    VulkanSwapchainKHRInfo* swapchain_info = object_info_table_->GetVkSwapchainKHRInfo(swapchain_id);

    if ((device_info != nullptr) && (swapchain_info != nullptr))
    {
        assert((device_info->handle != VK_NULL_HANDLE) && (swapchain_info->handle != VK_NULL_HANDLE));
        swapchain_->ProcessSetSwapchainImageStateCommand(device_info,
                                                         swapchain_info,
                                                         last_presented_image,
                                                         image_info,
                                                         *object_info_table_,
                                                         swapchain_image_tracker_,
                                                         GetInjectedDeviceCalls(device_info->handle));
    }
    else
    {
        if (device_info != nullptr)
        {
            GFXRECON_LOG_WARNING("Skipping image acquire for unrecognized VkSwapchainKHR object (ID = %" PRIu64 ")",
                                 swapchain_id);
        }
        else if (swapchain_info != nullptr)
        {
            GFXRECON_LOG_WARNING("Skipping image acquire for unrecognized VkDevice object (ID = %" PRIu64 ")",
                                 device_id);
        }
        else
        {
            GFXRECON_LOG_WARNING("Skipping image acquire for unrecognized VkDevice (ID = %" PRIu64
                                 ") and VkSwapchainKHR (ID = %" PRIu64 ") objects",
                                 device_id,
                                 swapchain_id);
        }
    }
}

void VulkanReplayConsumerBase::ProcessBeginResourceInitCommand(format::HandleId device_id,
                                                               uint64_t         total_copy_size,
                                                               uint64_t         max_copy_size)
{
    VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(device_id);

    if (device_info != nullptr)
    {
        GFXRECON_ASSERT(device_info->handle != VK_NULL_HANDLE);

        VkResult       result = VK_SUCCESS;
        VkDevice       device = device_info->handle;
        VkBuffer       buffer = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;

        auto allocator = device_info->allocator.get();
        GFXRECON_ASSERT(allocator != nullptr);

        VkPhysicalDevice physical_device = device_info->parent;
        GFXRECON_ASSERT(physical_device != VK_NULL_HANDLE);

        VkPhysicalDeviceProperties       properties;
        VkPhysicalDeviceMemoryProperties memory_properties;
        auto                             instance_table = GetInstanceTable(physical_device);
        GFXRECON_ASSERT(instance_table != nullptr);

        instance_table->GetPhysicalDeviceProperties(physical_device, &properties);
        instance_table->GetPhysicalDeviceMemoryProperties(physical_device, &memory_properties);

        const auto& available_extensions      = device_info->extensions;
        bool        have_shader_stencil_write = false;

        if (std::find(available_extensions.begin(),
                      available_extensions.end(),
                      VK_EXT_SHADER_STENCIL_EXPORT_EXTENSION_NAME) != available_extensions.end())
        {
            have_shader_stencil_write = true;
        }

        device_contexts_[device_info].resource_initializer.emplace(device_info,
                                                                   total_copy_size,
                                                                   max_copy_size,
                                                                   properties,
                                                                   memory_properties,
                                                                   have_shader_stencil_write,
                                                                   allocator,
                                                                   GetInjectedDeviceCalls(device));
    }
}

void VulkanReplayConsumerBase::ProcessEndResourceInitCommand(format::HandleId device_id)
{
    VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(device_id);

    if (auto it = device_contexts_.find(device_info); it != device_contexts_.end())
    {
        it->second.resource_initializer.reset();
    }
}

void VulkanReplayConsumerBase::ProcessInitBufferCommand(format::HandleId device_id,
                                                        format::HandleId buffer_id,
                                                        uint64_t         data_size,
                                                        const uint8_t*   data)
{
    VulkanDeviceInfo*       device_info = object_info_table_->GetVkDeviceInfo(device_id);
    const VulkanBufferInfo* buffer_info = object_info_table_->GetVkBufferInfo(buffer_id);

    if ((device_info != nullptr) && (buffer_info != nullptr))
    {
        VkResult                   result      = VK_SUCCESS;
        VkDevice                   device      = device_info->handle;
        VkBuffer                   buffer      = buffer_info->handle;
        VulkanResourceInitializer* initializer = GetDeviceResourceInitializer(device_info);

        assert((device != VK_NULL_HANDLE) && (buffer != VK_NULL_HANDLE));

        if (initializer != nullptr)
        {
            if ((buffer_info->memory_property_flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) ==
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
            {
                result = initializer->LoadData(data_size, data, buffer_info->allocator_data);

                if (result != VK_SUCCESS)
                {
                    GFXRECON_LOG_WARNING("State snapshot mapped memory copy failed for VkBuffer object (ID = %" PRIu64
                                         ", handle = 0x%" PRIx64 ")",
                                         buffer_id,
                                         buffer);
                }
            }
            else
            {
                VkBufferCopy copy_region;
                copy_region.srcOffset = 0;
                copy_region.dstOffset = 0;
                copy_region.size      = data_size;

                result = initializer->InitializeBuffer(
                    data_size, data, buffer_info->queue_family_index, buffer, buffer_info->usage, 1, &copy_region);

                if (result != VK_SUCCESS)
                {
                    GFXRECON_LOG_WARNING("State snapshot staging buffer copy failed for VkBuffer object (ID = %" PRIu64
                                         ", handle = 0x%" PRIx64 ")",
                                         buffer_id,
                                         buffer);
                }
            }
        }

        if (options_.dumping_resources)
        {
            resource_dumper_->ProcessInitBufferCommand(block_index_, device_id, buffer_id, data_size, data);
        }
    }
    else
    {
        if (device_info != nullptr)
        {
            GFXRECON_LOG_WARNING(
                "Skipping state snapshot buffer upload for unrecognized VkBuffer object (ID = %" PRIu64 ")", buffer_id);
        }
        else if (buffer_info != nullptr)
        {
            GFXRECON_LOG_WARNING(
                "Skipping state snapshot buffer upload for unrecognized VkDevice object (ID = %" PRIu64 ")", device_id);
        }
        else
        {
            GFXRECON_LOG_WARNING("Skipping state snapshot buffer upload for unrecognized VkDevice (ID = %" PRIu64
                                 ") and VkBuffer (ID = %" PRIu64 ") objects",
                                 device_id,
                                 buffer_id);
        }
    }
}

void VulkanReplayConsumerBase::ProcessInitTensorCommand(format::HandleId device_id,
                                                        format::HandleId tensor_id,
                                                        uint64_t         data_size,
                                                        const uint8_t*   data)
{
    VulkanDeviceInfo*          device_info = object_info_table_->GetVkDeviceInfo(device_id);
    const VulkanTensorARMInfo* tensor_info = object_info_table_->GetVkTensorARMInfo(tensor_id);

    if ((device_info != nullptr) && (tensor_info != nullptr))
    {
        GFXRECON_ASSERT((device_info->handle != VK_NULL_HANDLE) && (tensor_info->handle != VK_NULL_HANDLE));

        VulkanResourceInitializer* initializer = GetDeviceResourceInitializer(device_info);
        if (initializer != nullptr)
        {
            VkResult result = initializer->LoadData(data_size, data, tensor_info->allocator_data);
            if (result != VK_SUCCESS)
            {
                GFXRECON_LOG_WARNING("State snapshot tensor upload failed for VkTensorARM object (ID = %" PRIu64 ")",
                                     tensor_id);
            }
        }
        else
        {
            GFXRECON_LOG_WARNING("Skipping state snapshot tensor upload for tensor %" PRIu64
                                 ": resource initializer was not created",
                                 tensor_id);
        }
    }
    else
    {
        if (device_info == nullptr)
        {
            GFXRECON_LOG_WARNING(
                "Skipping state snapshot tensor upload for unrecognized VkDevice object (ID = %" PRIu64 ")", device_id);
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "Skipping state snapshot tensor upload for unrecognized VkTensorARM object (ID = %" PRIu64 ")",
                tensor_id);
        }
    }
}

void VulkanReplayConsumerBase::ProcessInitImageCommand(format::HandleId             device_id,
                                                       format::HandleId             image_id,
                                                       uint64_t                     data_size,
                                                       uint32_t                     aspect,
                                                       uint32_t                     layout,
                                                       const std::vector<uint64_t>& level_sizes,
                                                       const uint8_t*               data)
{
    VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(device_id);
    VulkanImageInfo*  image_info  = object_info_table_->GetVkImageInfo(image_id);

    if ((device_info != nullptr) && (image_info != nullptr))
    {
        VkResult                   result      = VK_SUCCESS;
        VkDevice                   device      = device_info->handle;
        VkImage                    image       = image_info->handle;
        VulkanResourceInitializer* initializer = GetDeviceResourceInitializer(device_info);

        assert((device != VK_NULL_HANDLE) && (image != VK_NULL_HANDLE));

        if (initializer != nullptr)
        {
            std::vector<VkBufferImageCopy> copy_regions;

            if (data_size > 0)
            {
                if ((image_info->tiling == VK_IMAGE_TILING_LINEAR) &&
                    (image_info->memory_property_flags &
                     (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT)) ==
                        (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT))
                {
                    result = initializer->LoadData(data_size, data, image_info->allocator_data);

                    if (result != VK_SUCCESS)
                    {
                        GFXRECON_LOG_WARNING(
                            "State snapshot mapped memory copy failed for VkImage object (ID = %" PRIu64
                            ", handle = 0x%" PRIx64 ")",
                            image_id,
                            image);
                    }
                }
                else
                {
                    // Create one copy region per mip-level.
                    VkBufferImageCopy copy_region;
                    copy_region.bufferRowLength                 = 0; // Request tightly packed data.
                    copy_region.bufferImageHeight               = 0; // Request tightly packed data.
                    copy_region.bufferOffset                    = 0;
                    copy_region.imageOffset.x                   = 0;
                    copy_region.imageOffset.y                   = 0;
                    copy_region.imageOffset.z                   = 0;
                    copy_region.imageSubresource.aspectMask     = aspect;
                    copy_region.imageSubresource.baseArrayLayer = 0;
                    copy_region.imageSubresource.layerCount     = image_info->layer_count;

                    const VkDeviceSize copy_alignment =
                        graphics::GetBufferImageCopyOffsetAlignment(image_info->format, aspect);
                    VkDeviceSize current_offset = 0;
                    VkDeviceSize required_size  = 0;

                    assert(image_info->level_count == level_sizes.size());

                    for (uint32_t i = 0; i < image_info->level_count; ++i)
                    {
                        copy_region.imageSubresource.mipLevel = i;
                        copy_region.imageExtent.width         = std::max(1u, (image_info->extent.width >> i));
                        copy_region.imageExtent.height        = std::max(1u, (image_info->extent.height >> i));
                        copy_region.imageExtent.depth         = std::max(1u, (image_info->extent.depth >> i));

                        // Keep per-mip offsets valid even when level_sizes are tightly packed or
                        // use non-power-of-two format alignments.
                        //
                        // For backward compatibility with older captures, this may be switched to
                        // contiguous (legacy) offsets below when aligned offsets would exceed payload size.
                        current_offset           = graphics::AlignBufferOffset(current_offset, copy_alignment);
                        copy_region.bufferOffset = current_offset;

                        copy_regions.push_back(copy_region);
                        required_size = std::max(required_size, current_offset + level_sizes[i]);
                        current_offset += level_sizes[i];
                    }

                    if ((copy_alignment > 1) && (image_info->level_count > 1) && (required_size > data_size))
                    {
                        GFXRECON_LOG_WARNING(
                            "InitImageCommand payload may use legacy capture mip packing incompatible "
                            "with aligned replay offsets for image (ID = %" PRIu64 ", handle = 0x%" PRIx64
                            ", format = %s, aspect = 0x%x): payload size = %" PRIu64
                            ", aligned bytes required = %" PRIu64 ". Falling back to legacy contiguous mip offsets.",
                            image_id,
                            image,
                            util::ToString<VkFormat>(image_info->format).c_str(),
                            aspect,
                            data_size,
                            required_size);

                        copy_regions.clear();
                        current_offset = 0;

                        for (uint32_t i = 0; i < image_info->level_count; ++i)
                        {
                            copy_region.imageSubresource.mipLevel = i;
                            copy_region.imageExtent.width         = std::max(1u, (image_info->extent.width >> i));
                            copy_region.imageExtent.height        = std::max(1u, (image_info->extent.height >> i));
                            copy_region.imageExtent.depth         = std::max(1u, (image_info->extent.depth >> i));

                            copy_region.bufferOffset = current_offset;
                            copy_regions.push_back(copy_region);
                            current_offset += level_sizes[i];
                        }
                    }
                }
            }

            if (!copy_regions.empty())
            {
                result = initializer->InitializeImage(data_size,
                                                      data,
                                                      image_info->queue_family_index,
                                                      image,
                                                      image_info->type,
                                                      image_info->format,
                                                      image_info->extent,
                                                      static_cast<VkImageAspectFlagBits>(aspect),
                                                      image_info->sample_count,
                                                      image_info->usage,
                                                      static_cast<VkImageLayout>(image_info->initial_layout),
                                                      static_cast<VkImageLayout>(layout),
                                                      image_info->layer_count,
                                                      static_cast<uint32_t>(copy_regions.size()),
                                                      copy_regions.data());
            }
            else if ((layout != VK_IMAGE_LAYOUT_UNDEFINED) && (layout != VK_IMAGE_LAYOUT_PREINITIALIZED))
            {
                // Only transition to the final layout when a staging copy is not required for image data upload.
                result = initializer->TransitionImage(image_info->queue_family_index,
                                                      image,
                                                      image_info->format,
                                                      static_cast<VkImageAspectFlagBits>(aspect),
                                                      static_cast<VkImageLayout>(image_info->initial_layout),
                                                      static_cast<VkImageLayout>(layout),
                                                      image_info->layer_count,
                                                      image_info->level_count);
            }

            image_info->intermediate_layout = static_cast<VkImageLayout>(layout);

            // This runs per aspect.
            const VkImageSubresourceRange aspect_range = {
                static_cast<VkImageAspectFlags>(aspect), 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS
            };
            image_info->subresource_layouts.SetLayout(aspect_range, static_cast<VkImageLayout>(layout));

            if (result != VK_SUCCESS)
            {
                GFXRECON_LOG_WARNING(
                    "State snapshot image upload/layout transition failed for VkImage object (ID = %" PRIu64
                    ", handle = 0x%" PRIx64 ")",
                    image_id,
                    image);
            }

            if (options_.dumping_resources)
            {
                resource_dumper_->ProcessInitImageCommand(
                    block_index_, device_id, image_id, data_size, aspect, layout, level_sizes, data);
            }
        }
    }
    else
    {
        if (device_info != nullptr)
        {
            GFXRECON_LOG_WARNING(
                "Skipping state snapshot image upload for unrecognized VkImage object (ID = %" PRIu64 ")", image_id);
        }
        else if (image_info != nullptr)
        {
            GFXRECON_LOG_WARNING(
                "Skipping state snapshot image upload for unrecognized VkDevice object (ID = %" PRIu64 ")", device_id);
        }
        else
        {
            GFXRECON_LOG_WARNING("Skipping state snapshot image upload for unrecognized VkDevice (ID = %" PRIu64
                                 ") and VkImage (ID = %" PRIu64 ") objects",
                                 device_id,
                                 image_id);
        }
    }
}

void VulkanReplayConsumerBase::SetupForRecapture(PFN_vkGetInstanceProcAddr get_instance_proc_addr,
                                                 PFN_vkCreateInstance      create_instance,
                                                 PFN_vkCreateDevice        create_device)
{
    GFXRECON_ASSERT(options_.capture);

    GFXRECON_ASSERT((get_instance_proc_addr_ == nullptr) &&
                    "SetupForRecapture should be called before InitializeLoader().")
    get_instance_proc_addr_ = get_instance_proc_addr;

#if defined(GFXRECON_ENABLE_VULKAN)
    gfxrecon::encode::VulkanCaptureManager::SetLayerFuncs(create_instance, create_device);

    // Logger is already initialized by replay, so inform capture manager not to initialize it again.
    gfxrecon::encode::CommonCaptureManager::SetInitializeLog(false);

    gfxrecon::encode::CommonCaptureManager::SetDefaultUniqueIdOffset(kRecaptureHandleIdOffset);
#endif // GFXRECON_ENABLE_VULKAN
}

void VulkanReplayConsumerBase::PushRecaptureHandleId(const format::HandleId* id)
{
    if (options_.capture && id != nullptr && *id < kRecaptureHandleIdOffset)
    {
        encode::CommonCaptureManager::PushUniqueId(*id);
    }
}

void VulkanReplayConsumerBase::PushRecaptureHandleIds(const format::HandleId* id_array, uint64_t id_count)
{
    if (options_.capture && id_array != nullptr)
    {
        if (id_array != nullptr)
        {
            for (uint64_t i = 0; i < id_count; ++i)
            {
                auto id = id_array[id_count - i - 1];
                if (id != format::kNullHandleId && id < kRecaptureHandleIdOffset)
                {
                    encode::CommonCaptureManager::PushUniqueId(id);
                }
            }
        }
    }
}

void VulkanReplayConsumerBase::ClearRecaptureHandleIds()
{
    if (options_.capture)
    {
        encode::CommonCaptureManager::ClearUniqueIds();
    }
}

void VulkanReplayConsumerBase::InitializeLoader()
{
    loader_handle_ = graphics::InitializeLoader(getenv("GFXRECON_VULKAN_LIBRARY_PATH"));

    // Only get get_instance_proc_addr_ from the loader if it wasn't already set via SetupForRecapture()
    if ((loader_handle_ != nullptr) && (get_instance_proc_addr_ == nullptr))
    {
        get_instance_proc_addr_ = reinterpret_cast<PFN_vkGetInstanceProcAddr>(
            util::platform::GetProcAddress(loader_handle_, "vkGetInstanceProcAddr"));
    }

    if (get_instance_proc_addr_ != nullptr)
    {
        create_instance_proc_ =
            reinterpret_cast<PFN_vkCreateInstance>(get_instance_proc_addr_(nullptr, "vkCreateInstance"));
    }

    if (create_instance_proc_ == nullptr)
    {
        GFXRECON_LOG_FATAL("Failed to load Vulkan runtime library; please ensure that the path to the Vulkan "
                           "loader (eg. %s) has been added to the appropriate system path",
                           graphics::kLoaderLibNames[0].c_str());
    }
}

void VulkanReplayConsumerBase::AddInstanceTable(VkInstance instance)
{
    graphics::VulkanDispatchKey dispatch_key = graphics::GetVulkanDispatchKey(instance);

    get_device_proc_addrs_[dispatch_key] =
        reinterpret_cast<PFN_vkGetDeviceProcAddr>(get_instance_proc_addr_(instance, "vkGetDeviceProcAddr"));
    create_device_procs_[dispatch_key] =
        reinterpret_cast<PFN_vkCreateDevice>(get_instance_proc_addr_(instance, "vkCreateDevice"));

    graphics::VulkanInstanceTable& table = instance_tables_[dispatch_key];
    graphics::LoadVulkanInstanceTable(get_instance_proc_addr_, instance, &table);
}

void VulkanReplayConsumerBase::AddDeviceTable(VkDevice device, PFN_vkGetDeviceProcAddr gpa)
{
    graphics::VulkanDeviceTable& table = device_tables_[graphics::GetVulkanDispatchKey(device)];
    graphics::LoadVulkanDeviceTable(gpa, device, &table);
}

PFN_vkGetDeviceProcAddr VulkanReplayConsumerBase::GetDeviceAddrProc(VkPhysicalDevice physical_device)
{
    return get_device_proc_addrs_[graphics::GetVulkanDispatchKey(physical_device)];
}

PFN_vkCreateDevice VulkanReplayConsumerBase::GetCreateDeviceProc(VkPhysicalDevice physical_device)
{
    return create_device_procs_[graphics::GetVulkanDispatchKey(physical_device)];
}

const graphics::VulkanInstanceTable* VulkanReplayConsumerBase::GetInstanceTable(const void* handle) const
{
    auto table = instance_tables_.find(graphics::GetVulkanDispatchKey(handle));
    assert(table != instance_tables_.end());
    return (table != instance_tables_.end()) ? &table->second : nullptr;
}

const graphics::VulkanDeviceTable* VulkanReplayConsumerBase::GetDeviceTable(const void* handle) const
{
    auto table = device_tables_.find(graphics::GetVulkanDispatchKey(handle));
    assert(table != device_tables_.end());
    return (table != device_tables_.end()) ? &table->second : nullptr;
}

graphics::VulkanInjectedDeviceCalls VulkanReplayConsumerBase::GetInjectedDeviceCalls(const void* handle) const
{
    const graphics::VulkanDeviceTable* raw_table = GetDeviceTable(handle);
    if (raw_table == nullptr)
    {
        GFXRECON_LOG_FATAL("Could not find device table for object %p", handle);
    }

    return graphics::VulkanInjectedDeviceCalls(raw_table);
}

void* VulkanReplayConsumerBase::PreProcessExternalObject(uint64_t          object_id,
                                                         format::ApiCallId call_id,
                                                         const char*       call_name)
{
    void* object = nullptr;

    if ((call_id == format::ApiCallId::ApiCall_vkGetPhysicalDeviceXlibPresentationSupportKHR) ||
        (call_id == format::ApiCallId::ApiCall_vkGetPhysicalDeviceXcbPresentationSupportKHR) ||
        (call_id == format::ApiCallId::ApiCall_vkGetPhysicalDeviceWaylandPresentationSupportKHR) ||
        (call_id == format::ApiCallId::ApiCall_vkGetRandROutputDisplayEXT) ||
        (call_id == format::ApiCallId::ApiCall_vkCmdSetCheckpointNV))
    {
        // The window system related handles are ignored by replay.
        // The checkpoint marker is ignored by replay.
    }
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
    else if (call_id == format::ApiCallId::ApiCall_vkGetAndroidHardwareBufferPropertiesANDROID)
    {
        // Get the hardware buffer from the decoded buffer id.
        AHardwareBuffer* hardware_buffer = GetHardwareBuffer(object_id);
        if (hardware_buffer != nullptr)
        {
            object = hardware_buffer;
        }
        else
        {
            GFXRECON_LOG_WARNING_ONCE("Failed to find a valid AHardwareBuffer handle for a call to %s", call_name);
        }
    }
#endif
    else
    {
        GFXRECON_LOG_WARNING("Skipping object handle mapping for unsupported external object type processed by %s",
                             call_name);
    }

    return object;
}

void VulkanReplayConsumerBase::PostProcessExternalObject(
    VkResult replay_result, uint64_t object_id, void* object, format::ApiCallId call_id, const char* call_name)
{
    GFXRECON_UNREFERENCED_PARAMETER(replay_result);
    GFXRECON_UNREFERENCED_PARAMETER(object_id);
    GFXRECON_UNREFERENCED_PARAMETER(object);

    if (call_id == format::ApiCallId::ApiCall_vkMapMemory || call_id == format::ApiCallId::ApiCall_vkMapMemory2 ||
        call_id == format::ApiCallId::ApiCall_vkMapMemory2KHR)
    {
        // Mapped memory tracking is handled by mapping the VkDeviceMemory handle to the mapped pointer, rather than
        // mapping the captured pointer address to the pointer mapped on replay.  The memory needs to be tracked by
        // handle so that it can be removed from the unordered_map when memory is unmapped or freed.
    }
    else
    {
        GFXRECON_LOG_WARNING("Skipping object handle mapping for unsupported external object type processed by %s",
                             call_name);
    }
}

const VkAllocationCallbacks* VulkanReplayConsumerBase::GetAllocationCallbacks(
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* original_callbacks)
{
    // Replay does not currently attempt emulate the captured application's use of VkAllocationCallbacks.
    GFXRECON_UNREFERENCED_PARAMETER(original_callbacks);
    return nullptr;
}

void VulkanReplayConsumerBase::CheckResult(const char*                func_name,
                                           VkResult                   original,
                                           VkResult                   replay,
                                           const decode::ApiCallInfo& call_info)
{
    if (original != replay)
    {
        // a poll or wait landing on the other side is caused by replay-timing alone, nothing to report
        if (const auto it = kResultValuesAllowedByReplayTiming.find(original);
            it != kResultValuesAllowedByReplayTiming.end() && replay == it->second)
        {
            return;
        }

        // check allow-listed functions
        bool accept_return_code = kFunctionsAllowedToReturnDifferentCodeThanCapture.contains(func_name);

        // check allow-listed capture/replay VkResult-values
        if (const auto it = kResultValuesAllowedByReplayEnvironment.find(original);
            it != kResultValuesAllowedByReplayEnvironment.end())
        {
            accept_return_code = accept_return_code || replay == it->second;
        }

        // common log-string for fatal/warning/debug severities
        constexpr size_t buf_size = 512;
        char             log_str[buf_size];
        snprintf(log_str,
                 buf_size,
                 "API call at index: %" PRIu64 " thread: %" PRIu64 " %s returned error value %s that does not match "
                 "the result from the capture file: %s",
                 call_info.index,
                 call_info.thread_id,
                 func_name,
                 util::ToString<VkResult>(replay).c_str(),
                 util::ToString<VkResult>(original).c_str());

        if (!accept_return_code)
        {
            if (replay < 0 && replay != VK_ERROR_FORMAT_NOT_SUPPORTED)
            {
                // Raise a fatal error if replay produced an error that did not occur during capture.  Format not
                // supported errors are not treated as fatal, but will be reported as warnings below, allowing the
                // replay to attempt to continue for the case where an application may have queried for formats that it
                // did not use.
                GFXRECON_LOG_FATAL("%s. Replay cannot continue.", log_str);
            }
            else
            {
                // Report differences between replay result and capture result, unless the replay results indicates
                // that a wait operation completed before the original or a WSI function succeeded when the original
                // failed.
                GFXRECON_LOG_WARNING("%s.", log_str);
            }
        }
        else
        {
            // in case we accept a mismatching return-code, just log a debug-message
            GFXRECON_LOG_DEBUG("%s.", log_str);
        }
    }
}

void VulkanReplayConsumerBase::SetInstancePhysicalDeviceEntries(VulkanInstanceInfo*     instance_info,
                                                                size_t                  capture_device_count,
                                                                const format::HandleId* capture_devices,
                                                                size_t                  replay_device_count,
                                                                const VkPhysicalDevice* replay_devices)
{
    // Clear instance info device arrays if the sizes don't match (e.g. a previous call to
    // vkEnumeratePhysicalDevices returned VK_INCOMPLETE).
    if (!instance_info->capture_devices.empty() && (instance_info->capture_devices.size() != capture_device_count))
    {
        instance_info->capture_devices.clear();
    }

    if (!instance_info->replay_devices.empty() && (instance_info->replay_devices.size() != replay_device_count))
    {
        instance_info->replay_devices.clear();
    }

    if (instance_info->capture_devices.empty())
    {
        for (size_t i = 0; i < capture_device_count; ++i)
        {
            instance_info->capture_devices.push_back(capture_devices[i]);
        }
    }

    if (instance_info->replay_devices.empty())
    {
        for (size_t i = 0; i < replay_device_count; ++i)
        {
            instance_info->replay_devices.push_back(replay_devices[i]);
        }
    }
}

void VulkanReplayConsumerBase::CheckReplayDeviceInfo(VulkanPhysicalDeviceInfo* physical_device_info)
{
    assert(physical_device_info != nullptr);

    if (physical_device_info->replay_device_info == nullptr)
    {
        // A physical device handle was obtained without calling vkEnumeratePhysicalDevices or
        // vkEnumeratePhysicalDeviceGroups, so the physical device initialization that would have been performed when
        // replaying those calls will be performed here.
        auto instance_info = object_info_table_->GetVkInstanceInfo(physical_device_info->parent_id);
        if (instance_info != nullptr)
        {
            assert(physical_device_info->handle != VK_NULL_HANDLE);
            SetPhysicalDeviceInstanceInfo(instance_info, physical_device_info, physical_device_info->handle);
        }
        else
        {
            GFXRECON_LOG_WARNING("Failed to find VkInstance object (ID = %" PRIu64
                                 ") when attempting to initialize VkPhysicalDevice object (ID = %" PRIu64 ")",
                                 physical_device_info->parent_id,
                                 physical_device_info->capture_id);
        }
    }
}

// Needed to support physical device aliasing. See comments for VulkanPhysicalDeviceInfo::vulkan_alias
void VulkanReplayConsumerBase::SetPhysicalDeviceAlias(format::HandleId          instance,
                                                      VulkanPhysicalDeviceInfo& replay_physical_device)
{
    if ((replay_physical_device.capture_id == format::kNullHandleId) ||
        (replay_physical_device.handle == VK_NULL_HANDLE))
    {
        return;
    }

    const format::HandleId match_id     = replay_physical_device.capture_id;
    const VkPhysicalDevice match_handle = replay_physical_device.handle;

    auto instance_info = object_info_table_->GetVkInstanceInfo(instance);
    assert(instance_info);

    for (const format::HandleId capture_device : instance_info->capture_devices)
    {
        const VulkanPhysicalDeviceInfo* physical_device_info =
            GetObjectInfoTable().GetVkPhysicalDeviceInfo(capture_device);
        if (!physical_device_info || (physical_device_info->vulkan_alias != format::kNullHandleId))
        {
            continue; // only single depth aliasing
        }

        const format::HandleId& capture_id = physical_device_info->capture_id;
        const VkPhysicalDevice& handle     = physical_device_info->handle;
        if ((handle == match_handle) && (capture_id != match_id))
        {
            replay_physical_device.vulkan_alias = capture_id;
            break;
        }
    }
}

void VulkanReplayConsumerBase::SetPhysicalDeviceInstanceInfo(VulkanInstanceInfo*       instance_info,
                                                             VulkanPhysicalDeviceInfo* physical_device_info,
                                                             VkPhysicalDevice          replay_device)
{
    assert((instance_info != nullptr) && (physical_device_info != nullptr));

    physical_device_info->parent             = instance_info->handle;
    physical_device_info->parent_info        = instance_info->util_info;
    physical_device_info->replay_device_info = &instance_info->replay_device_info[replay_device];
}

void VulkanReplayConsumerBase::SetPhysicalDeviceProperties(VulkanPhysicalDeviceInfo*         physical_device_info,
                                                           const VkPhysicalDeviceProperties* capture_properties,
                                                           const VkPhysicalDeviceProperties* replay_properties)
{
    assert((physical_device_info != nullptr) && (capture_properties != nullptr) && (replay_properties != nullptr));

    physical_device_info->capture_api_version    = capture_properties->apiVersion;
    physical_device_info->capture_driver_version = capture_properties->driverVersion;
    physical_device_info->capture_vendor_id      = capture_properties->vendorID;
    physical_device_info->capture_device_id      = capture_properties->deviceID;
    physical_device_info->capture_device_type    = capture_properties->deviceType;
    physical_device_info->capture_device_name    = capture_properties->deviceName;
    util::platform::MemoryCopy(physical_device_info->capture_pipeline_cache_uuid,
                               format::kUuidSize,
                               capture_properties->pipelineCacheUUID,
                               VK_UUID_SIZE);

    CheckReplayDeviceInfo(physical_device_info);
    auto replay_device_info = physical_device_info->replay_device_info;
    assert(replay_device_info != nullptr);
    replay_device_info->properties = *replay_properties;
}

void VulkanReplayConsumerBase::SetPhysicalDeviceProperties2(VulkanPhysicalDeviceInfo*          physical_device_info,
                                                            const VkPhysicalDeviceProperties2* capture_properties,
                                                            const VkPhysicalDeviceProperties2* replay_properties)
{
    SetPhysicalDeviceProperties(physical_device_info, &capture_properties->properties, &replay_properties->properties);

    if (auto* ray_capture_props =
            graphics::vulkan_struct_get_pnext<VkPhysicalDeviceRayTracingPipelinePropertiesKHR>(capture_properties))
    {
        physical_device_info->capture_raytracing_properties = *ray_capture_props;
    }

    if (auto* driver_properties_replay_props =
            graphics::vulkan_struct_get_pnext<VkPhysicalDeviceDriverProperties>(replay_properties))
    {
        physical_device_info->replay_device_info->driver_properties        = *driver_properties_replay_props;
        physical_device_info->replay_device_info->driver_properties->pNext = nullptr;
    }

    if (auto* ray_replay_props =
            graphics::vulkan_struct_get_pnext<VkPhysicalDeviceRayTracingPipelinePropertiesKHR>(replay_properties))
    {
        physical_device_info->replay_device_info->raytracing_properties        = *ray_replay_props;
        physical_device_info->replay_device_info->raytracing_properties->pNext = nullptr;
    }

    if (auto* acceleration_structure_replay_props =
            graphics::vulkan_struct_get_pnext<VkPhysicalDeviceAccelerationStructurePropertiesKHR>(replay_properties))
    {
        physical_device_info->replay_device_info->acceleration_structure_properties =
            *acceleration_structure_replay_props;
        physical_device_info->replay_device_info->acceleration_structure_properties->pNext = nullptr;
    }

    // VK_EXT_descriptor_buffer: capture-properties
    if (auto* capture_descriptor_buffer_props =
            graphics::vulkan_struct_get_pnext<VkPhysicalDeviceDescriptorBufferPropertiesEXT>(capture_properties))
    {
        physical_device_info->capture_descriptor_buffer_properties        = *capture_descriptor_buffer_props;
        physical_device_info->capture_descriptor_buffer_properties->pNext = nullptr;
    }

    // VK_EXT_descriptor_buffer: replay-properties
    if (auto* descriptor_buffer_props =
            graphics::vulkan_struct_get_pnext<VkPhysicalDeviceDescriptorBufferPropertiesEXT>(replay_properties))
    {
        physical_device_info->replay_device_info->descriptor_buffer_properties        = *descriptor_buffer_props;
        physical_device_info->replay_device_info->descriptor_buffer_properties->pNext = nullptr;
    }
}

void VulkanReplayConsumerBase::SetPhysicalDeviceMemoryProperties(
    VulkanPhysicalDeviceInfo*               physical_device_info,
    const VkPhysicalDeviceMemoryProperties* capture_properties,
    const VkPhysicalDeviceMemoryProperties* replay_properties)
{
    assert((physical_device_info != nullptr) && (capture_properties != nullptr) && (replay_properties != nullptr));

    if (physical_device_info->capture_memory_properties.memoryHeapCount == 0)
    {
        physical_device_info->capture_memory_properties = *capture_properties;
    }

    CheckReplayDeviceInfo(physical_device_info);
    auto replay_device_info = physical_device_info->replay_device_info;
    assert(replay_device_info != nullptr);
    replay_device_info->memory_properties = *replay_properties;
}

void VulkanReplayConsumerBase::SelectPhysicalDevice(VulkanPhysicalDeviceInfo* physical_device_info)
{
    assert((physical_device_info != nullptr) && (physical_device_info->parent_id != format::kNullHandleId));

    VulkanInstanceInfo* instance_info = object_info_table_->GetVkInstanceInfo(physical_device_info->parent_id);

    if (instance_info != nullptr)
    {
        bool have_override = false;

        if (options_.override_gpu_index >= 0)
        {
            have_override = GetOverrideDevice(instance_info, physical_device_info);
        }

        if (!have_override)
        {
            GetMatchingDevice(instance_info, physical_device_info);
        }

        CheckPhysicalDeviceCompatibility(physical_device_info);
    }
    else
    {
        GFXRECON_LOG_ERROR("Failed to find VkInstance object (ID = %" PRIu64 ", handle = 0x%" PRIx64
                           ") when selecting a match for capture VkPhysicalDevice object (ID = %" PRIu64
                           ") for device creation",
                           physical_device_info->parent_id,
                           physical_device_info->parent,
                           physical_device_info->capture_id);
    }
}

void VulkanReplayConsumerBase::SelectPhysicalDeviceGroup(VulkanPhysicalDeviceInfo*            physical_device_info,
                                                         const std::vector<format::HandleId>& capture_device_group,
                                                         std::vector<VkPhysicalDevice>&       replay_device_group)
{
    assert((physical_device_info != nullptr) && (physical_device_info->parent_id != format::kNullHandleId));

    VulkanInstanceInfo* instance_info = object_info_table_->GetVkInstanceInfo(physical_device_info->parent_id);

    if (instance_info != nullptr)
    {
        bool have_override = false;

        if (options_.override_gpu_group_index >= 0)
        {
            have_override = GetOverrideDeviceGroup(instance_info, physical_device_info, replay_device_group);
        }

        if (!have_override)
        {
            GetMatchingDeviceGroup(instance_info, physical_device_info, capture_device_group, replay_device_group);
        }

        CheckPhysicalDeviceGroupCompatibility(instance_info, capture_device_group, replay_device_group);
    }
    else
    {
        GFXRECON_LOG_ERROR("Failed to find VkInstance object (ID = %" PRIu64 ", handle = 0x%" PRIx64
                           ") when selecting a match for capture group VkPhysicalDevice object (ID = %" PRIu64
                           ") for device creation",
                           physical_device_info->parent_id,
                           physical_device_info->parent,
                           physical_device_info->capture_id);
    }
}

bool VulkanReplayConsumerBase::GetOverrideDevice(VulkanInstanceInfo*       instance_info,
                                                 VulkanPhysicalDeviceInfo* physical_device_info)
{
    const auto& replay_devices      = instance_info->replay_devices;
    int32_t     replay_devices_size = static_cast<int32_t>(replay_devices.size());

    // Check for a valid override device index.
    if (options_.override_gpu_index >= replay_devices_size)
    {
        GFXRECON_LOG_ERROR("The zero-based index specified for replay device override (%d) exceeds the total number of "
                           "available physical devices (%d). The specified index requires that at least %d devices be "
                           "available. The override will not be applied.",
                           options_.override_gpu_index,
                           replay_devices_size,
                           (options_.override_gpu_index + 1));
        return false;
    }

    std::string      override_device_name;
    VkPhysicalDevice override_device = replay_devices[options_.override_gpu_index];
    VkPhysicalDevice current_device  = physical_device_info->handle;

    // We only need to change the selected device info if the handles don't match.
    if (override_device != current_device)
    {
        physical_device_info->handle             = override_device;
        physical_device_info->replay_device_info = &instance_info->replay_device_info[override_device];
    }

    GFXRECON_LOG_INFO("Creating logical device from manually specified GPU%d", options_.override_gpu_index);
    GFXRECON_LOG_INFO("  Available devices are:");
    for (int32_t i = 0; i < replay_devices_size; ++i)
    {
        VkPhysicalDevice replay_device      = replay_devices[i];
        auto             replay_device_info = &instance_info->replay_device_info[replay_device];

        if (replay_device_info->IsPropertiesNull())
        {
            graphics::VulkanDeviceUtil::GetReplayDeviceProperties(physical_device_info->parent_info,
                                                                  GetInstanceTable(physical_device_info->handle),
                                                                  replay_device,
                                                                  replay_device_info);
        }

        std::string replay_device_name = replay_device_info->properties->deviceName;
        if (replay_device_name.empty())
        {
            replay_device_name = kUnknownDeviceLabel;
        }

        if (override_device == replay_device)
        {
            override_device_name = replay_device_name;
        }

        GFXRECON_LOG_INFO("    [%d] %s", i, replay_device_name.c_str());
    }

    GFXRECON_LOG_INFO("  Specified device is: %s", override_device_name.c_str());

    return true;
}

bool VulkanReplayConsumerBase::GetOverrideDeviceGroup(VulkanInstanceInfo*            instance_info,
                                                      VulkanPhysicalDeviceInfo*      physical_device_info,
                                                      std::vector<VkPhysicalDevice>& replay_device_group)
{
    VkInstance instance               = instance_info->handle;
    auto       table                  = GetInstanceTable(instance);
    uint32_t   replay_gpu_group_count = 0;
    VkResult   err = table->EnumeratePhysicalDeviceGroups(instance, &replay_gpu_group_count, nullptr);
    GFXRECON_ASSERT(!err);

    std::vector<VkPhysicalDeviceGroupProperties> replay_group_props;
    if (replay_gpu_group_count > 0)
    {
        replay_group_props.resize(replay_gpu_group_count);
        err = table->EnumeratePhysicalDeviceGroups(instance, &replay_gpu_group_count, replay_group_props.data());
        GFXRECON_ASSERT(!err);
    }
    else
    {
        return false;
    }

    // Check for a valid override device index.
    if (options_.override_gpu_group_index >= static_cast<int32_t>(replay_gpu_group_count))
    {
        GFXRECON_LOG_ERROR(
            "The zero-based index specified for replay device override (%d) exceeds the total number of "
            "available physical device groups (%d). The specified index requires that at least %d devices be "
            "available. The override will not be applied.",
            options_.override_gpu_group_index,
            replay_gpu_group_count,
            (options_.override_gpu_group_index + 1));
        return false;
    }

    const auto& override_group_props = replay_group_props[options_.override_gpu_group_index];
    replay_device_group.clear();
    std::copy(override_group_props.physicalDevices,
              override_group_props.physicalDevices + override_group_props.physicalDeviceCount,
              std::back_inserter(replay_device_group));

    GFXRECON_LOG_INFO("Creating logical device from manually specified GPU group[%d]",
                      options_.override_gpu_group_index);
    GFXRECON_LOG_INFO("  Available device groups are:");

    std::string override_device_name;
    bool        first_override_device_name = false;

    for (uint32_t i = 0; i < replay_gpu_group_count; ++i)
    {
        GFXRECON_LOG_INFO("  group[%d]:", i);

        const auto& replay_group_prop = replay_group_props[i];

        for (uint32_t j = 0; j < replay_group_prop.physicalDeviceCount; ++j)
        {
            auto replay_device      = replay_group_prop.physicalDevices[j];
            auto replay_device_info = &instance_info->replay_device_info[replay_device];

            if (replay_device_info->IsPropertiesNull())
            {
                graphics::VulkanDeviceUtil::GetReplayDeviceProperties(physical_device_info->parent_info,
                                                                      GetInstanceTable(physical_device_info->handle),
                                                                      replay_device,
                                                                      replay_device_info);
            }

            std::string replay_device_name = replay_device_info->properties->deviceName;
            if (replay_device_name.empty())
            {
                replay_device_name = kUnknownDeviceLabel;
            }

            if (std::find(replay_device_group.begin(), replay_device_group.end(), replay_device) !=
                replay_device_group.end())
            {
                if (first_override_device_name)
                {
                    override_device_name.append(", ");
                }
                else
                {
                    first_override_device_name = true;
                }
                override_device_name.append(replay_device_name);
            }

            GFXRECON_LOG_INFO("    [%d] %s", j, replay_device_name.c_str());
        }
    }

    GFXRECON_LOG_INFO("  Specified device is: %s", override_device_name.c_str());

    return true;
}

void VulkanReplayConsumerBase::GetMatchingDevice(VulkanPhysicalDeviceInfo* physical_device_info)
{
    VulkanInstanceInfo* instance_info = object_info_table_->GetVkInstanceInfo(physical_device_info->parent_id);
    assert(instance_info);
    GetMatchingDevice(instance_info, physical_device_info);
}

void VulkanReplayConsumerBase::GetMatchingDevice(VulkanInstanceInfo*       instance_info,
                                                 VulkanPhysicalDeviceInfo* physical_device_info)
{
    // Dispatch table for retrieving physical device properties, if necessary.
    auto table = GetInstanceTable(physical_device_info->handle);
    assert(table != nullptr);

    CheckReplayDeviceInfo(physical_device_info);
    auto replay_device_info = physical_device_info->replay_device_info;
    assert(replay_device_info != nullptr);

    if (replay_device_info->IsPropertiesNull())
    {
        graphics::VulkanDeviceUtil::GetReplayDeviceProperties(physical_device_info->parent_info,
                                                              GetInstanceTable(physical_device_info->handle),
                                                              physical_device_info->handle,
                                                              replay_device_info);
    }

    if ((physical_device_info->capture_vendor_id != replay_device_info->properties->vendorID) ||
        (physical_device_info->capture_device_id != replay_device_info->properties->deviceID))
    {
        VkPhysicalDevice current_device = physical_device_info->handle;

        // Search for matching capture and replay devices based on vendor and device IDs.
        // This is primarily intended to deal with switchable graphics layers that can remove devices from or
        // change the order of devices in the list returned by vkEnumeratePhysicalDevices.  Capture can
        // intercept calls to vkEnumeratePhysicalDevices before the list of physical devices is modified, while
        // replay receives the modified list.  So, we check for a match before logical device creation to ensure
        // capture and replay use the same physical device when both are performed on the same system.
        for (auto& [physical_device, replay_info] : instance_info->replay_device_info)
        {
            // Skip the current physical device, which we already know is not a match.
            if (physical_device != current_device)
            {
                if (replay_info.IsPropertiesNull())
                {
                    graphics::VulkanDeviceUtil::GetReplayDeviceProperties(physical_device_info->parent_info,
                                                                          GetInstanceTable(physical_device),
                                                                          physical_device,
                                                                          &replay_info);
                }

                if ((physical_device_info->capture_vendor_id == replay_info.properties->vendorID) ||
                    (physical_device_info->capture_device_id == replay_info.properties->deviceID))
                {
                    // A match has been found.
                    physical_device_info->handle             = physical_device;
                    physical_device_info->replay_device_info = &replay_info;
                    break;
                }
            }
        }
    }
}

void VulkanReplayConsumerBase::InitializeReplayDumpResources()
{
    if (resource_dumper_ == nullptr)
    {
        resource_dumper_ = std::make_unique<VulkanReplayDumpResources>(
            options_, object_info_table_, device_contexts_, instance_tables_, device_tables_);
        GFXRECON_ASSERT(resource_dumper_);
    }
}

const uint64_t VulkanReplayConsumerBase::GetFrameNumber()
{
    return this->frame_number_ + 1; // Add 1 because of one-based indexing of frames
}

void VulkanReplayConsumerBase::GetMatchingDeviceGroup(VulkanInstanceInfo*                  instance_info,
                                                      VulkanPhysicalDeviceInfo*            physical_device_info,
                                                      const std::vector<format::HandleId>& capture_device_group,
                                                      std::vector<VkPhysicalDevice>&       replay_device_group)
{
    for (auto handle_id : capture_device_group)
    {
        auto pd_info = GetObjectInfoTable().GetVkPhysicalDeviceInfo(handle_id);
        GetMatchingDevice(instance_info, pd_info);
        replay_device_group.emplace_back(pd_info->handle);
    }

    // Modified physical device group to fit requirements(VVL).
    auto physical_device = physical_device_info->handle;
    auto result          = std::find(replay_device_group.begin(), replay_device_group.end(), physical_device);
    bool need_modified   = (result == replay_device_group.end());

    std::vector<VkPhysicalDeviceGroupProperties> replay_group_props;

    if (!need_modified)
    {
        VkInstance instance               = instance_info->handle;
        auto       table                  = GetInstanceTable(instance);
        uint32_t   replay_gpu_group_count = 0;
        VkResult   err = table->EnumeratePhysicalDeviceGroups(instance, &replay_gpu_group_count, nullptr);
        GFXRECON_ASSERT(!err);

        if (replay_gpu_group_count > 0)
        {
            replay_group_props.resize(replay_gpu_group_count);
            err = table->EnumeratePhysicalDeviceGroups(instance, &replay_gpu_group_count, replay_group_props.data());
            GFXRECON_ASSERT(!err);

            bool find_in_props = false;
            for (auto& prop : replay_group_props)
            {
                bool find_gpu = true;
                for (auto handle : replay_device_group)
                {
                    auto it = std::find(prop.physicalDevices, prop.physicalDevices + prop.physicalDeviceCount, handle);
                    if (it == (prop.physicalDevices + prop.physicalDeviceCount))
                    {
                        find_gpu = false;
                        break;
                    }
                }
                if (find_gpu)
                {
                    find_in_props = true;
                    break;
                }
            }
            need_modified = !find_in_props;
        }
    }

    if (need_modified)
    {
        for (auto& prop : replay_group_props)
        {
            auto it = std::find(prop.physicalDevices, prop.physicalDevices + prop.physicalDeviceCount, physical_device);
            if (it != (prop.physicalDevices + prop.physicalDeviceCount))
            {
                replay_device_group.clear();
                std::copy(prop.physicalDevices,
                          prop.physicalDevices + prop.physicalDeviceCount,
                          std::back_inserter(replay_device_group));
                break;
            }
        }
    }
}

void VulkanReplayConsumerBase::CheckPhysicalDeviceCompatibility(VulkanPhysicalDeviceInfo* physical_device_info)
{
    CheckReplayDeviceInfo(physical_device_info);
    auto replay_device_info = physical_device_info->replay_device_info;
    assert(replay_device_info != nullptr);

    const auto& replay_properties = replay_device_info->properties;

    // Warn about potential incompatibilities when replay device type does not match capture device type.
    if ((physical_device_info->capture_vendor_id != 0) && (physical_device_info->capture_device_id != 0) &&
        ((physical_device_info->capture_vendor_id != replay_properties->vendorID) ||
         (physical_device_info->capture_device_id != replay_properties->deviceID)))
    {
        GFXRECON_LOG_WARNING("The replay device differs from the original capture device; replay may fail due to "
                             "device incompatibilities:");
        GFXRECON_LOG_WARNING("  Capture device info:\t[vendorID = 0x%x, deviceId = 0x%x, deviceName = %s]",
                             physical_device_info->capture_vendor_id,
                             physical_device_info->capture_device_id,
                             physical_device_info->capture_device_name.c_str());
        GFXRECON_LOG_WARNING("  Replay device info:\t[vendorID = 0x%x, deviceId = 0x%x, deviceName = %s]",
                             replay_properties->vendorID,
                             replay_properties->deviceID,
                             replay_properties->deviceName);
    }
}

void VulkanReplayConsumerBase::CheckPhysicalDeviceGroupCompatibility(
    VulkanInstanceInfo*                  instance_info,
    const std::vector<format::HandleId>& capture_device_group,
    const std::vector<VkPhysicalDevice>& replay_device_group)
{
    auto capture_size = capture_device_group.size();
    auto replay_size  = replay_device_group.size();

    bool diff = false;
    if (capture_size != replay_size)
    {
        diff = true;
    }
    else
    {
        for (size_t i = 0; i < capture_size; ++i)
        {
            auto capture_info = GetObjectInfoTable().GetVkPhysicalDeviceInfo(capture_device_group[i]);
            if (i < replay_size)
            {
                auto*       replay_device_info = &instance_info->replay_device_info[replay_device_group[i]];
                const auto& replay_properties  = replay_device_info->properties;

                if ((capture_info->capture_vendor_id != 0) && (capture_info->capture_device_id != 0) &&
                    ((capture_info->capture_vendor_id != replay_properties->vendorID) ||
                     (capture_info->capture_device_id != replay_properties->deviceID)))
                {
                    diff = true;
                    break;
                }
            }
        }
    }

    if (diff)
    {
        GFXRECON_LOG_WARNING("The replay device group differs from the original capture device group; replay may fail "
                             "due to device incompatibilities:");
        GFXRECON_LOG_WARNING("  Capture device group info:");

        for (size_t i = 0; i < capture_size; ++i)
        {
            auto capture_info = GetObjectInfoTable().GetVkPhysicalDeviceInfo(capture_device_group[i]);

            std::ostringstream string_stream;
            string_stream << "[vendorID = " << capture_info->capture_vendor_id
                          << ", deviceId = " << capture_info->capture_device_id
                          << ", deviceName = " << capture_info->capture_device_name << "]";
            GFXRECON_LOG_WARNING("\t%s", string_stream.str().c_str());
        }

        GFXRECON_LOG_WARNING("  Replay device group info:");

        for (size_t i = 0; i < replay_size; ++i)
        {
            auto* replay_device_info = &instance_info->replay_device_info[replay_device_group[i]];

            std::ostringstream string_stream;
            string_stream << "[vendorID = " << replay_device_info->properties->vendorID
                          << ", deviceId = " << replay_device_info->properties->deviceID
                          << ", deviceName = " << replay_device_info->properties->deviceName << "]";

            GFXRECON_LOG_WARNING("\t%s", string_stream.str().c_str());
        }
    }
}

bool VulkanReplayConsumerBase::CheckTrimDeviceExtensions(VkPhysicalDevice          physical_device,
                                                         std::vector<std::string>* extensions)
{
    bool have_extensions = false;
    auto table           = GetInstanceTable(physical_device);

    assert((extensions != nullptr) && (table != nullptr));

    uint32_t count  = 0;
    VkResult result = table->EnumerateDeviceExtensionProperties(physical_device, nullptr, &count, nullptr);

    if ((result == VK_SUCCESS) && (count > 0))
    {
        std::vector<VkExtensionProperties> properties;
        properties.resize(count);

        result = table->EnumerateDeviceExtensionProperties(physical_device, nullptr, &count, properties.data());

        if (result == VK_SUCCESS)
        {
            assert(count == properties.size());

            for (const auto& property : properties)
            {
                if (kTrimStateSetupDeviceExtensions.find(property.extensionName) !=
                    kTrimStateSetupDeviceExtensions.end())
                {
                    extensions->push_back(property.extensionName);
                }
            }

            have_extensions = !extensions->empty();
        }
    }

    return have_extensions;
}

void VulkanReplayConsumerBase::InitializeResourceAllocator(const VulkanPhysicalDeviceInfo* physical_device_info,
                                                           VkDevice                        device,
                                                           const VkDeviceCreateInfo&       device_create_info,
                                                           const std::vector<std::string>& enabled_device_extensions,
                                                           VulkanResourceAllocator*        allocator)
{
    assert((physical_device_info != nullptr) && (physical_device_info->replay_device_info != nullptr) &&
           (device != VK_NULL_HANDLE) && (allocator != nullptr));

    // Initialize the memory allocator's function table.
    auto instance_table = GetInstanceTable(physical_device_info->handle);
    auto device_table   = GetDeviceTable(device);
    assert((instance_table != nullptr) && (device_table != nullptr));

    VkResult result = allocator->Initialize(
        physical_device_info, device, device_create_info, enabled_device_extensions, *instance_table, device_table);

    if (result < 0)
    {
        GFXRECON_LOG_FATAL("Failed to initialize memory allocator.  Replay cannot continue.");
    }
}

// Replay re-creates the debug messengers and callbacks that the application created with
// vkCreateDebugUtilsMessengerEXT and vkCreateDebugReportCallbackEXT. Later calls use these handles, thus
// replay must create them. The application callback is not in this process, thus these stubs replace it.
// Do not use the gfxrecon logging callback here, because it shows all the messages that the application
// asked for. The messenger that gfxrecon creates for itself continues to log.
static VKAPI_ATTR VkBool32 VKAPI_CALL NoopDebugReportCallback(
    VkDebugReportFlagsEXT, VkDebugReportObjectTypeEXT, uint64_t, size_t, int32_t, const char*, const char*, void*)
{
    return VK_FALSE;
}

static VKAPI_ATTR VkBool32 VKAPI_CALL NoopDebugUtilsCallback(VkDebugUtilsMessageSeverityFlagBitsEXT,
                                                             VkDebugUtilsMessageTypeFlagsEXT,
                                                             const VkDebugUtilsMessengerCallbackDataEXT*,
                                                             void*)
{
    return VK_FALSE;
}

void VulkanReplayConsumerBase::ProcessSwapchainFullScreenExclusiveInfo(
    const Decoded_VkSwapchainCreateInfoKHR* swapchain_info)
{
    assert(swapchain_info != nullptr);

    if (auto full_screen_info =
            graphics::vulkan_struct_get_pnext<VkSurfaceFullScreenExclusiveWin32InfoEXT>(swapchain_info->decoded_value))
    {
#if defined(VK_USE_PLATFORM_WIN32_KHR)
        // Get the surface info from the Decoded_VkSwapchainCreateInfoKHR handle id.
        HMONITOR   hmonitor     = nullptr;
        const auto surface_info = object_info_table_->GetVkSurfaceKHRInfo(swapchain_info->surface);

        if ((surface_info != nullptr) && (surface_info->window != nullptr))
        {
            // Try to retrieve an HWND value from the window.
            HWND hwnd = nullptr;
            if (surface_info->window->GetNativeHandle(Window::kWin32HWnd, reinterpret_cast<void**>(&hwnd)))
            {
                hmonitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            }
        }

        if (hmonitor != nullptr)
        {
            full_screen_info->hmonitor = hmonitor;
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "Failed to obtain a valid HMONITOR handle for the VkSurfaceFullScreenExclusiveWin32InfoEXT "
                "extension structure provided to vkCreateSwapchainKHR")
        }
#else
        GFXRECON_LOG_WARNING("vkCreateSwapchainKHR called with the VkSurfaceFullScreenExclusiveWin32InfoEXT "
                             "extension structure, which is not supported by this platform")
#endif
    }
}

void VulkanReplayConsumerBase::ProcessImportAndroidHardwareBufferInfo(
    const StructPointerDecoder<Decoded_VkMemoryAllocateInfo>* pAllocateInfo)
{
    assert(pAllocateInfo != nullptr);

    const Decoded_VkMemoryAllocateInfo* meta_allocate_info = pAllocateInfo->GetMetaStructPointer();
    const VkMemoryAllocateInfo*         allocate_info      = pAllocateInfo->GetPointer();

    VkBaseOutStructure* previous_struct =
        const_cast<VkBaseOutStructure*>(reinterpret_cast<const VkBaseOutStructure*>(allocate_info));
    VkBaseOutStructure* current_struct = reinterpret_cast<const VkBaseOutStructure*>(allocate_info)->pNext;

    const PNextNode* meta_pnext = meta_allocate_info->pNext;
    while (current_struct != nullptr && meta_pnext != nullptr)
    {
        const VulkanMetaStructHeader* meta_header =
            reinterpret_cast<const VulkanMetaStructHeader*>(meta_pnext->GetMetaStructPointer());

        if (current_struct->sType == VK_STRUCTURE_TYPE_IMPORT_ANDROID_HARDWARE_BUFFER_INFO_ANDROID)
        {
            assert(*meta_header->sType ==
                   gfxrecon::util::GetSType<typename Decoded_VkImportAndroidHardwareBufferInfoANDROID::struct_type>());

#if defined(VK_USE_PLATFORM_ANDROID_KHR)
            const Decoded_VkImportAndroidHardwareBufferInfoANDROID* import_ahb_info =
                reinterpret_cast<const Decoded_VkImportAndroidHardwareBufferInfoANDROID*>(meta_header);

            // Get the hardware buffer from the Decoded_VkImportAndroidHardwareBufferInfoANDROID buffer id.
            AHardwareBuffer* hardware_buffer = GetHardwareBuffer(import_ahb_info->buffer);
            if (hardware_buffer != nullptr)
            {
                import_ahb_info->decoded_value->buffer = hardware_buffer;
            }
            else
            {
                GFXRECON_LOG_WARNING("Failed to find a valid AHardwareBuffer handle for the "
                                     "VkImportAndroidHardwareBufferInfoANDROID "
                                     "extension structure provided to vkAllocateMemory");

                // If AHB was not found remove VkImportAndroidHardwareBufferInfoANDROID from the pNext chain
                previous_struct->pNext = current_struct->pNext;
            }
#else
            GFXRECON_LOG_WARNING("vkAllocateMemory called with the VkImportAndroidHardwareBufferInfoANDROID "
                                 "extension structure, which is not supported by this platform")
#endif
            break;
        }

        previous_struct = current_struct;
        current_struct  = current_struct->pNext;
        meta_pnext      = meta_header->pNext;
    }
}

void VulkanReplayConsumerBase::SetSwapchainWindowSize(const Decoded_VkSwapchainCreateInfoKHR* swapchain_info)
{
    assert(swapchain_info != nullptr);

    const auto create_info = swapchain_info->decoded_value;
    if (create_info != nullptr)
    {
        const auto surface_info = object_info_table_->GetVkSurfaceKHRInfo(swapchain_info->surface);
        if (surface_info && (surface_info->window != nullptr))
        {
            uint32_t pre_transform = 0;
            switch (create_info->preTransform)
            {
                default:
                case VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR:
                case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_BIT_KHR:
                case VK_SURFACE_TRANSFORM_INHERIT_BIT_KHR:
                    pre_transform = format::ResizeWindowPreTransform::kPreTransform0;
                    break;
                case VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR:
                case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_90_BIT_KHR:
                    pre_transform = format::ResizeWindowPreTransform::kPreTransform90;
                    break;
                case VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR:
                case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_180_BIT_KHR:
                    pre_transform = format::ResizeWindowPreTransform::kPreTransform180;
                    break;
                case VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR:
                case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_270_BIT_KHR:
                    pre_transform = format::ResizeWindowPreTransform::kPreTransform270;
                    break;
            }

            surface_info->window->SetSizePreTransform(
                create_info->imageExtent.width, create_info->imageExtent.height, pre_transform);
        }
    }
}

void VulkanReplayConsumerBase::EndScreenshotFrame(std::optional<VkResult> replay_result)
{
    GFXRECON_ASSERT(screenshot_controller_ != nullptr);

    // Only screenshot frames have entries in the json output.
    if ((screenshot_json_ != nullptr) && screenshot_controller_->IsScreenshotFrame())
    {
        screenshot_json_->EndFrame(replay_result);
    }

    screenshot_controller_->EndFrame();
}

bool VulkanReplayConsumerBase::WriteScreenshotOutput(ScreenshotSource&                         source,
                                                     const ScreenshotRequest&                  request,
                                                     const std::string&                        base_filename,
                                                     const VulkanScreenshotJson::OutputImage&  json_output_image,
                                                     const VulkanScreenshotJson::OutputSource& json_source)
{
    GFXRECON_ASSERT(screenshot_controller_ != nullptr);

    if ((request.width == 0) || (request.height == 0))
    {
        if (screenshot_json_ != nullptr)
        {
            screenshot_json_->SkipOutput(
                json_source,
                &json_output_image,
                request.base_layer,
                screenshot_reason::kZeroSizeImage,
                "Cannot create a screenshot for a 0 size image (width=" + std::to_string(request.width) +
                    ", height=" + std::to_string(request.height) + ")",
                false);
        }
        return false;
    }

    // At least one entry, so a request of no layers still gets its failed output.
    std::vector<bool> delivered(std::max<uint32_t>(request.layer_count, 1), false);
    uint32_t          layers_written = 0;

    // One read for every layer, thus one queue submit and one wait for the frame.
    source.Readback(request, [&](uint32_t layer, const CpuImage& cpu_image) {
        GFXRECON_ASSERT((layer >= request.base_layer) && ((layer - request.base_layer) < delivered.size()));
        delivered[layer - request.base_layer] = true;

        ScreenshotWriteResult result;
        if (screenshot_controller_->Finish(
                ScreenshotController::LayerFilename(base_filename, request.layer_count, layer),
                cpu_image,
                request.rotation,
                &result))
        {
            ++layers_written;
        }

        if (screenshot_json_ != nullptr)
        {
            screenshot_json_->RecordOutput(json_source, layer, json_output_image, result);
        }
    });

    // A layer that failed to read back never reaches the callback
    if (screenshot_json_ != nullptr)
    {
        for (uint32_t i = 0; i < delivered.size(); ++i)
        {
            if (!delivered[i])
            {
                screenshot_json_->SkipOutput(json_source,
                                             &json_output_image,
                                             request.base_layer + i,
                                             screenshot_reason::kReadbackFailed,
                                             "Layer " + std::to_string(request.base_layer + i) +
                                                 " could not be read back from the device",
                                             true);
            }
        }
    }

    return layers_written > 0;
}

void VulkanReplayConsumerBase::WriteScreenshots(const Decoded_VkPresentInfoKHR* meta_info,
                                                const VulkanQueueInfo*          queue_info,
                                                VkResult                        original_result)
{
    if (meta_info != nullptr && meta_info->decoded_value != nullptr && !meta_info->pSwapchains.IsNull())
    {
        auto present_info  = meta_info->decoded_value;
        auto swapchain_ids = meta_info->pSwapchains.GetPointer();

        if (screenshot_json_ != nullptr)
        {
            screenshot_json_->BeginFrameSwapchain(
                "vkQueuePresentKHR", queue_info, original_result, block_index_, present_info->swapchainCount);
        }

        for (uint32_t i = 0; i < present_info->swapchainCount; ++i)
        {
            auto swapchain_info = object_info_table_->GetVkSwapchainKHRInfo(swapchain_ids[i]);
            auto surface_info   = (swapchain_info != nullptr)
                                      ? object_info_table_->GetVkSurfaceKHRInfo(swapchain_info->surface_id)
                                      : nullptr;

            if (swapchain_info != nullptr && swapchain_info->device_info != nullptr &&
                swapchain_info->images.size() > 0)
            {
                uint32_t image_index = present_info->pImageIndices[i];
                auto     device_info = swapchain_info->device_info;

                auto instance_table = GetInstanceTable(device_info->parent);
                assert(instance_table != nullptr);

                // TODO: This should be stored in the VulkanDeviceInfo structure to avoid the need for frequent
                // queries.
                VkPhysicalDeviceMemoryProperties memory_properties;
                instance_table->GetPhysicalDeviceMemoryProperties(device_info->parent, &memory_properties);

                const std::string filename_prefix =
                    screenshot_controller_->FilenameFor(i, present_info->swapchainCount);

                VkFormat      image_format = swapchain_info->format;
                VkImageLayout image_layout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
                VkImage       image        = VK_NULL_HANDLE;
                uint32_t      image_width  = swapchain_info->width;
                uint32_t      image_height = swapchain_info->height;
                uint32_t      num_layers   = 1;

                const VkSurfaceTransformFlagBitsKHR recorded_pre_transform =
                    screenshot_controller_->ApplyPreRotation() ? swapchain_info->pre_transform
                                                               : VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;

                VulkanScreenshotJson::OutputImage json_output_image{
                    image_format, image_width, image_height, recorded_pre_transform
                };

                // Describes the image this swapchain presents for the screenshot JSON. Replaced below when a present
                // override image takes its place.
                VulkanScreenshotJson::OutputSource json_source;
                if (screenshot_json_ != nullptr)
                {
                    json_source = screenshot_json_->SwapchainSource("swapchainImage",
                                                                    format::kNullHandleId,
                                                                    meta_info,
                                                                    i,
                                                                    swapchain_ids[i],
                                                                    image_index,
                                                                    swapchain_info,
                                                                    surface_info);
                }

                if (image_index < swapchain_info->images.size())
                {
                    image = swapchain_info->images[image_index];
                }
                else
                {
                    if (screenshot_json_ != nullptr)
                    {
                        screenshot_json_->SkipOutput(
                            json_source,
                            &json_output_image,
                            0,
                            screenshot_reason::kImageIndexOutOfRange,
                            "Present image index " + std::to_string(image_index) + " exceeds the " +
                                std::to_string(swapchain_info->images.size()) + " replay images of swapchain " +
                                std::to_string(swapchain_ids[i]),
                            true);
                    }
                    continue;
                }

                // apply swapchain-image override, if any
                const VulkanImageInfo* override_img_info = nullptr;
                if (present_override_image_id_ != format::kNullHandleId)
                {
                    override_img_info = object_info_table_->GetVkImageInfo(present_override_image_id_);
                    GFXRECON_ASSERT(override_img_info != nullptr);

                    if (override_img_info != nullptr)
                    {
                        image_format = override_img_info->format;
                        image        = override_img_info->handle;
                        image_width  = override_img_info->extent.width;
                        image_height = override_img_info->extent.height;
                        num_layers   = override_img_info->layer_count;

                        json_output_image.format = image_format;
                        json_output_image.width  = image_width;
                        json_output_image.height = image_height;

                        if (screenshot_json_ != nullptr)
                        {
                            json_source = screenshot_json_->SwapchainSource("presentOverrideImage",
                                                                            present_override_image_id_,
                                                                            meta_info,
                                                                            i,
                                                                            swapchain_ids[i],
                                                                            image_index,
                                                                            swapchain_info,
                                                                            surface_info);
                        }
                    }
                    else if (screenshot_json_ != nullptr)
                    {
                        screenshot_json_->AddFrameMessage(
                            screenshot_reason::kUnknownImage,
                            "Present override image " + std::to_string(present_override_image_id_) +
                                " is not known to replay. Falling back to swapchain images");
                    }
                }

                ScreenshotRequest request;
                request.width       = image_width;
                request.height      = image_height;
                request.layer_count = num_layers;
                request.scale       = screenshot_controller_->ResolveScale(image_width, image_height);
                if (screenshot_controller_->ApplyPreRotation())
                {
                    request.rotation = RotationForSurfaceTransform(swapchain_info->pre_transform);
                }

                VulkanScreenshotSource::Image source_image;
                source_image.handle        = image;
                source_image.format        = image_format;
                source_image.layer_layouts = { image_layout };
                if (override_img_info != nullptr)
                {
                    // The defaults are correct for a presentable image: a single-sample 2D image with optimal
                    // tiling.  An override image is not one, thus it gives its own values.
                    source_image.type                 = override_img_info->type;
                    source_image.tiling               = override_img_info->tiling;
                    source_image.sample_count         = override_img_info->sample_count;
                    source_image.queue_family_indices = override_img_info->queue_family_indices;

                    // The read-back barriers each layer from the layout of that layer, thus an image that
                    // tracks a layout for each of them gives all of those layouts.
                    source_image.layer_layouts.clear();
                    for (uint32_t layer = 0; layer < num_layers; ++layer)
                    {
                        const VkImageLayout tracked_layout =
                            override_img_info->subresource_layouts.GetSubresourceLayout(
                                VK_IMAGE_ASPECT_COLOR_BIT, 0, layer);
                        source_image.layer_layouts.push_back(tracked_layout != VK_IMAGE_LAYOUT_UNDEFINED
                                                                 ? tracked_layout
                                                                 : VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL);
                    }
                }
                else if (swapchain_info->image_sharing_mode == VK_SHARING_MODE_CONCURRENT)
                {
                    // The images of the swapchain, and the virtual ones that stand for them, share its queue
                    // families.
                    source_image.queue_family_indices = swapchain_info->queue_family_indices;
                }

                VulkanScreenshotSource source(device_info,
                                              GetInjectedDeviceCalls(device_info->handle),
                                              instance_table,
                                              memory_properties,
                                              source_image);

                WriteScreenshotOutput(source, request, filename_prefix, json_output_image, json_source);
            }
            else if (screenshot_json_ != nullptr)
            {
                // Nothing to read back. Record why in the JSON, when there is one.
                const auto json_source = screenshot_json_->SwapchainSource("swapchainImage",
                                                                           format::kNullHandleId,
                                                                           meta_info,
                                                                           i,
                                                                           swapchain_ids[i],
                                                                           0,
                                                                           swapchain_info,
                                                                           surface_info);

                if (swapchain_info == nullptr)
                {
                    screenshot_json_->SkipOutput(json_source,
                                                 nullptr,
                                                 0,
                                                 screenshot_reason::kUnknownSwapchain,
                                                 "Swapchain " + std::to_string(swapchain_ids[i]) +
                                                     " is not known to replay",
                                                 true);
                }
                else
                {
                    screenshot_json_->SkipOutput(json_source,
                                                 nullptr,
                                                 0,
                                                 screenshot_reason::kSwapchainNoImages,
                                                 "Swapchain " + std::to_string(swapchain_ids[i]) +
                                                     " has no replay images (surface filtered out by "
                                                     "--surface-index, or an offscreen swapchain that never "
                                                     "acquired an image)",
                                                 false);
                }
            }
        }
    }
}

bool VulkanReplayConsumerBase::CheckCommandBufferInfoForFrameBoundary(
    const VulkanCommandBufferInfo* command_buffer_info,
    const char*                    call_name,
    const VulkanQueueInfo*         queue_info,
    VkResult                       original_result,
    VkResult                       replay_result)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);

    if (command_buffer_info->is_frame_boundary)
    {
        if (screenshot_controller_->IsScreenshotFrame())
        {
            if (screenshot_json_ != nullptr)
            {
                screenshot_json_->BeginFrameCommandBuffer(
                    call_name, queue_info, original_result, block_index_, command_buffer_info->capture_id);
            }

            VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(command_buffer_info->parent_id);

            VkPhysicalDeviceMemoryProperties memory_properties;
            {
                util::MarkInjectedCommandsHelper mark_injected_commands_helper;
                auto                             instance_table = GetInstanceTable(device_info->parent);
                GFXRECON_ASSERT(instance_table != nullptr);

                // TODO: This should be stored in the VulkanDeviceInfo structure to avoid the need for frequent
                // queries.
                instance_table->GetPhysicalDeviceMemoryProperties(device_info->parent, &memory_properties);
            }

            const auto& frame_buffer_ids   = command_buffer_info->render_pass_contexts.frame_buffer_ids;
            const auto& rendering_contexts = command_buffer_info->dynamic_rendering_contexts;

            if (frame_buffer_ids.empty() && rendering_contexts.empty() && (screenshot_json_ != nullptr))
            {
                screenshot_json_->SkipFrame(
                    screenshot_reason::kNoFramebuffers,
                    "The frame boundary command buffer rendered to no framebuffer or dynamic rendering attachment",
                    false);
            }

            const std::string filename_base = screenshot_controller_->FilenameFor();

            // Attachments of the framebuffers bound by vkCmdBeginRenderPass.
            for (size_t i = 0; i < frame_buffer_ids.size(); ++i)
            {
                const format::HandleId framebuffer_id   = frame_buffer_ids[i];
                auto                   framebuffer_info = object_info_table_->GetVkFramebufferInfo(framebuffer_id);
                if (framebuffer_info == nullptr)
                {
                    if (screenshot_json_ != nullptr)
                    {
                        screenshot_json_->SkipOutput(
                            screenshot_json_->ImageSource("framebufferAttachment", format::kNullHandleId),
                            nullptr,
                            0,
                            screenshot_reason::kUnknownFramebuffer,
                            "Framebuffer " + std::to_string(framebuffer_id) + " (render pass " + std::to_string(i) +
                                ") is not known to replay",
                            true);
                    }
                    continue;
                }

                for (size_t j = 0; j < framebuffer_info->attachment_image_view_ids.size(); ++j)
                {
                    const format::HandleId image_view_id = framebuffer_info->attachment_image_view_ids[j];

                    WriteFrameBoundaryAttachmentScreenshot(
                        device_info,
                        memory_properties,
                        image_view_id,
                        [&](format::HandleId image_id) {
                            return screenshot_json_->FramebufferAttachmentSource(
                                image_id, framebuffer_id, i, j, image_view_id);
                        },
                        "Attachment " + std::to_string(j) + " of framebuffer " + std::to_string(framebuffer_id),
                        filename_base + "_renderpass_" + std::to_string(i) + "_attachment_" + std::to_string(j));
                }
            }

            // Attachments of vkCmdBeginRendering, which has no framebuffer. Every attachment is checked for color
            // attachment usage, as a framebuffer's are.
            for (size_t i = 0; i < rendering_contexts.size(); ++i)
            {
                const auto&       context          = rendering_contexts[i];
                const std::string rendering_name   = " of dynamic rendering " + std::to_string(i);
                const std::string rendering_prefix = filename_base + "_rendering_" + std::to_string(i);

                for (size_t j = 0; j < context.color_attachment_ids.size(); ++j)
                {
                    const format::HandleId image_view_id = context.color_attachment_ids[j];

                    // A null image view is an unused color attachment slot.
                    if (image_view_id == format::kNullHandleId)
                    {
                        continue;
                    }

                    WriteFrameBoundaryAttachmentScreenshot(
                        device_info,
                        memory_properties,
                        image_view_id,
                        [&](format::HandleId image_id) {
                            return screenshot_json_->DynamicRenderingAttachmentSource(
                                image_id, i, "color", j, image_view_id);
                        },
                        "Color attachment " + std::to_string(j) + rendering_name,
                        rendering_prefix + "_attachment_" + std::to_string(j));
                }

                struct
                {
                    const char*      kind;
                    const char*      name;
                    format::HandleId image_view_id;
                } const depth_stencil_attachments[] = {
                    { "depth", "Depth attachment", context.depth_attachment },
                    { "stencil", "Stencil attachment", context.stencil_attachment }
                };

                for (const auto& attachment : depth_stencil_attachments)
                {
                    if (attachment.image_view_id == format::kNullHandleId)
                    {
                        continue;
                    }

                    WriteFrameBoundaryAttachmentScreenshot(
                        device_info,
                        memory_properties,
                        attachment.image_view_id,
                        [&](format::HandleId image_id) {
                            return screenshot_json_->DynamicRenderingAttachmentSource(
                                image_id, i, attachment.kind, std::nullopt, attachment.image_view_id);
                        },
                        attachment.name + rendering_name,
                        rendering_prefix + "_" + attachment.kind);
                }
            }
        }

        EndScreenshotFrame(replay_result);
        return true;
    }
    return false;
}

void VulkanReplayConsumerBase::WriteFrameBoundaryAttachmentScreenshot(
    const VulkanDeviceInfo*                                                             device_info,
    const VkPhysicalDeviceMemoryProperties&                                             memory_properties,
    format::HandleId                                                                    image_view_id,
    const std::function<VulkanScreenshotJson::OutputSource(format::HandleId image_id)>& make_json_source,
    const std::string&                                                                  attachment_name,
    const std::string&                                                                  filename_prefix)
{
    GFXRECON_ASSERT((device_info != nullptr) && (screenshot_controller_ != nullptr));

    const auto             image_view_info = object_info_table_->GetVkImageViewInfo(image_view_id);
    const format::HandleId image_id = (image_view_info != nullptr) ? image_view_info->image_id : format::kNullHandleId;
    const auto image_info = (image_view_info != nullptr) ? object_info_table_->GetVkImageInfo(image_id) : nullptr;

    VulkanScreenshotJson::OutputSource json_source;
    if (screenshot_json_ != nullptr)
    {
        json_source = make_json_source(image_id);
    }

    if (image_info == nullptr)
    {
        if (screenshot_json_ != nullptr)
        {
            screenshot_json_->SkipOutput(json_source,
                                         nullptr,
                                         0,
                                         screenshot_reason::kUnknownImage,
                                         attachment_name +
                                             ((image_view_info == nullptr)
                                                  ? ": image view " + std::to_string(image_view_id)
                                                  : ": image " + std::to_string(image_id)) +
                                             " is not known to replay",
                                         true);
        }
        return;
    }

    const VulkanScreenshotJson::OutputImage json_output_image{
        image_info->format, image_info->extent.width, image_info->extent.height, VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR
    };

    // Only screenshot images that are color attachments.
    if (!graphics::ImageHasUsage(image_info->usage, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT))
    {
        if (screenshot_json_ != nullptr)
        {
            screenshot_json_->SkipOutput(json_source,
                                         &json_output_image,
                                         0,
                                         screenshot_reason::kNotColorAttachment,
                                         attachment_name + " is not a color attachment",
                                         false);
        }
        return;
    }

    ScreenshotRequest request;
    request.width  = image_info->extent.width;
    request.height = image_info->extent.height;
    request.scale  = screenshot_controller_->ResolveScale(image_info->extent.width, image_info->extent.height);

    const VkImageLayout image_layout =
        image_info->subresource_layouts.GetSubresourceLayout(VK_IMAGE_ASPECT_COLOR_BIT, 0, 0);

    VulkanScreenshotSource::Image source_image;
    source_image.handle               = image_info->handle;
    source_image.format               = image_info->format;
    source_image.type                 = image_info->type;
    source_image.tiling               = image_info->tiling;
    source_image.sample_count         = image_info->sample_count;
    source_image.queue_family_indices = image_info->queue_family_indices;
    source_image.layer_layouts        = { image_layout };

    VulkanScreenshotSource source(device_info,
                                  GetInjectedDeviceCalls(device_info->handle),
                                  GetInstanceTable(device_info->parent),
                                  memory_properties,
                                  source_image);

    WriteScreenshotOutput(source, request, filename_prefix, json_output_image, json_source);
}

bool VulkanReplayConsumerBase::CheckPNextChainForFrameBoundary(const VulkanDeviceInfo* device_info,
                                                               const PNextNode*        pnext,
                                                               const char*             call_name,
                                                               const VulkanQueueInfo*  queue_info,
                                                               VkResult                original_result,
                                                               VkResult                replay_result)
{
    const auto* frame_boundary = GetPNextMetaStruct<Decoded_VkFrameBoundaryEXT>(pnext);
    if (frame_boundary == nullptr || frame_boundary->decoded_value == nullptr ||
        ((frame_boundary->decoded_value->flags & VK_FRAME_BOUNDARY_FRAME_END_BIT_EXT) == 0))
    {
        return false;
    }

    if (screenshot_controller_->IsScreenshotFrame())
    {
        if (screenshot_json_ != nullptr)
        {
            screenshot_json_->BeginFrameFrameBoundaryEXT(
                call_name, queue_info, original_result, block_index_, frame_boundary);
        }
        const size_t image_count = frame_boundary->pImages.GetLength();

        VkPhysicalDeviceMemoryProperties memory_properties;
        {
            util::MarkInjectedCommandsHelper mark_injected_commands_helper;
            auto                             instance_table = GetInstanceTable(device_info->parent);
            GFXRECON_ASSERT(instance_table != nullptr);

            instance_table->GetPhysicalDeviceMemoryProperties(device_info->parent, &memory_properties);
        }

        if ((image_count == 0) && (screenshot_json_ != nullptr))
        {
            // A frame boundary without images is valid, and common for offscreen rendering. There is nothing replay
            // could screenshot, so say so instead of silently skipping the frame.
            screenshot_json_->SkipFrame(screenshot_reason::kFrameBoundaryNoImages,
                                        std::string("VkFrameBoundaryEXT on ") + call_name +
                                            " lists no images; nothing to screenshot",
                                        false);
        }

        for (size_t i = 0; i < image_count; ++i)
        {
            std::string filename_prefix = screenshot_controller_->FilenameFor();

            if (image_count > 1)
            {
                filename_prefix += "_image_" + std::to_string(i);
            }

            const format::HandleId image_id   = frame_boundary->pImages.GetPointer()[i];
            const VulkanImageInfo* image_info = GetObjectInfoTable().GetVkImageInfo(image_id);

            VulkanScreenshotJson::OutputSource json_source;
            if (screenshot_json_ != nullptr)
            {
                json_source = screenshot_json_->ImageSource("frameBoundaryImage", image_id, i);
            }

            if (image_info == nullptr)
            {
                if (screenshot_json_ != nullptr)
                {
                    screenshot_json_->SkipOutput(json_source,
                                                 nullptr,
                                                 0,
                                                 screenshot_reason::kUnknownImage,
                                                 "VkFrameBoundaryEXT image " + std::to_string(image_id) +
                                                     " is not known to replay",
                                                 true);
                }
                continue;
            }

            ScreenshotRequest request;
            request.width  = image_info->extent.width;
            request.height = image_info->extent.height;
            request.scale  = screenshot_controller_->ResolveScale(image_info->extent.width, image_info->extent.height);

            const VkImageLayout image_layout =
                image_info->subresource_layouts.GetSubresourceLayout(VK_IMAGE_ASPECT_COLOR_BIT, 0, 0);

            VulkanScreenshotSource::Image source_image;
            source_image.handle               = image_info->handle;
            source_image.format               = image_info->format;
            source_image.type                 = image_info->type;
            source_image.tiling               = image_info->tiling;
            source_image.sample_count         = image_info->sample_count;
            source_image.queue_family_indices = image_info->queue_family_indices;
            source_image.layer_layouts        = { image_layout };

            VulkanScreenshotSource source(device_info,
                                          GetInjectedDeviceCalls(device_info->handle),
                                          GetInstanceTable(device_info->parent),
                                          memory_properties,
                                          source_image);

            const VulkanScreenshotJson::OutputImage json_output_image{
                image_info->format, request.width, request.height, VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR
            };
            WriteScreenshotOutput(source, request, filename_prefix, json_output_image, json_source);
        }
    }

    EndScreenshotFrame(replay_result);

    return true;
}
void VulkanReplayConsumerBase::ModifyCreateInstanceInfo(
    const StructPointerDecoder<Decoded_VkInstanceCreateInfo>* pCreateInfo, CreateInstanceInfoState& create_state)
{
    const VkInstanceCreateInfo* replay_create_info = pCreateInfo->GetPointer();

    if (loader_handle_ == nullptr)
    {
        InitializeLoader();
    }

    std::vector<const char*>& modified_layers      = create_state.modified_layers;
    std::vector<const char*>& modified_extensions  = create_state.modified_extensions;
    VkInstanceCreateInfo&     modified_create_info = create_state.modified_create_info;
    modified_create_info                           = *replay_create_info;

    // Remove the VkDebugReportCallbackCreateInfoEXT and VkDebugUtilsMessengerCreateInfoEXT structures of the
    // application from the pNext chain. The application callbacks are not in this process. These callbacks are
    // active only during vkCreateInstance and vkDestroyInstance, and no handle refers to them.
    // Remove them from modified_create_info, not from the decoded structure. If the first structure in the chain is
    // removed, only the pNext of modified_create_info gets the change.
    while (graphics::vulkan_struct_remove_pnext<VkDebugReportCallbackCreateInfoEXT>(&modified_create_info) != nullptr)
    {}
    while (graphics::vulkan_struct_remove_pnext<VkDebugUtilsMessengerCreateInfoEXT>(&modified_create_info) != nullptr)
    {}

    // Proc addresses that can't be used in layers so are not generated into shared dispatch table, but are needed in
    // the replay application.
    PFN_vkEnumerateInstanceLayerProperties instance_layer_proc =
        reinterpret_cast<PFN_vkEnumerateInstanceLayerProperties>(
            get_instance_proc_addr_(nullptr, "vkEnumerateInstanceLayerProperties"));
    PFN_vkEnumerateInstanceExtensionProperties instance_extension_proc =
        reinterpret_cast<PFN_vkEnumerateInstanceExtensionProperties>(
            get_instance_proc_addr_(nullptr, "vkEnumerateInstanceExtensionProperties"));

    // If a specific WSI extension was selected on the command line we need to make sure that extension is
    // loaded and other WSI extensions are disabled
    assert(application_);
    const bool override_wsi_extensions = !application_->GetWsiCliContext().empty();

    for (const auto& itr : application_->GetWsiContexts())
    {
        // TODO : It's kinda ugly to be referencing Dx12 (even if just by name) in the Vulkan codepath, but
        // having a string associated with the WSI context isn't really something Dx12 has a concept of...this
        // should be able to be refactored away in another PR
        if (gfxrecon::util::platform::StringCompareNoCase(itr.first.c_str(), "Dx12WsiContext"))
        {
            modified_extensions.push_back(itr.first.c_str());
        }
    }

    // In case there is more than one replay surface
    std::vector<std::string> capture_surface_extensions;

    // Transfer requested extensions to filtered extension
    for (uint32_t i = 0; i < replay_create_info->enabledExtensionCount; ++i)
    {
        const auto current_extension = replay_create_info->ppEnabledExtensionNames[i];
        if (kSurfaceExtensions.contains(current_extension))
        {
            if (!override_wsi_extensions)
            {
                capture_surface_extensions.push_back(current_extension);
            }
        }
        else
        {
            modified_extensions.push_back(current_extension);
        }
    }

    // Sanity checks depending on extension availability
    std::vector<VkExtensionProperties> available_extensions;
    if (graphics::feature_util::GetInstanceExtensions(instance_extension_proc, &available_extensions) == VK_SUCCESS)
    {
        // only set a wsi if there was one on the capture device
        bool surface_at_capture_time = !capture_surface_extensions.empty();

        if (!override_wsi_extensions && surface_at_capture_time &&
            options_.swapchain_option != util::SwapchainOption::kOffscreen)
        {
            bool picked_surface = false;
            const std::unordered_map<std::string, std::unique_ptr<gfxrecon::application::WsiContext>>& wsi_contexts =
                application_->GetWsiContexts();

            // Try to use the same WSI as at capture time
            for (auto capture_surface_extension : capture_surface_extensions)
            {
                if (graphics::feature_util::IsSupportedExtension(available_extensions,
                                                                 capture_surface_extension.c_str()))
                {
                    const auto itr_surface_extension = kSurfaceExtensions.find(capture_surface_extension);

                    // check if corresponding compositor exists on replay device
                    if (wsi_contexts.find(*itr_surface_extension) != wsi_contexts.end() ||
                        application_->InitializeWsiContext(itr_surface_extension->c_str()))
                    {
                        picked_surface = true;
                        modified_extensions.push_back(itr_surface_extension->c_str());
                    }
                }
            }

            // If the same WSI is not available, take any available WSI on the replay device
            if (!picked_surface)
            {
                for (const VkExtensionProperties& current_extension : available_extensions)
                {
                    auto itr_surface_extension = kSurfaceExtensions.find(current_extension.extensionName);
                    if (itr_surface_extension != kSurfaceExtensions.end())
                    {
                        // check if compositor exists before pushing back surface extension
                        if (wsi_contexts.contains(*itr_surface_extension) ||
                            application_->InitializeWsiContext(itr_surface_extension->c_str()))
                        {
                            modified_extensions.push_back(itr_surface_extension->c_str());
                            std::string all_capture_surface_extensions = std::string("");
                            for (std::string ext : capture_surface_extensions)
                            {
                                all_capture_surface_extensions += ext;
                                all_capture_surface_extensions += ", ";
                            }
                            GFXRECON_LOG_WARNING("--wsi auto: could not find surface: %sinstead using: %s",
                                                 all_capture_surface_extensions.c_str(),
                                                 itr_surface_extension->c_str());
                            picked_surface = true;
                            break;
                        }
                    }
                }
            }

            // If a WSI was requested at capture time but no WSI is available at replay time, abort
            if (!picked_surface)
            {
                GFXRECON_LOG_FATAL("--wsi auto attempted to pick a surface, but no compositor was available.");
                std::abort();
            }
        }
        else if (override_wsi_extensions && !surface_at_capture_time)
        {
            // warn the user that they set the wsi when no surface was available at capture time
            GFXRECON_LOG_WARNING(
                "WSI was specified, but no surface was available at capture time, option will be ignored");
        }

        if (surface_at_capture_time || override_wsi_extensions)
        {
            // If a WSI was specified by CLI but there was none at capture time, it's possible to end up with a surface
            // extension without having VK_KHR_surface. Check for that and fix that.
            if (!graphics::feature_util::IsSupportedExtension(modified_extensions, VK_KHR_SURFACE_EXTENSION_NAME))
            {
                modified_extensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
            }
        }

        // Always enable portability enumeration if available
        if (graphics::feature_util::IsSupportedExtension(available_extensions,
                                                         VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME))
        {
            if (!graphics::feature_util::IsSupportedExtension(modified_extensions,
                                                              VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME))
            {
                modified_extensions.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
            }
            modified_create_info.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
        }
        else
        {
            // Disabled the flag in case it was set at capture time and the extension is not supported at replay time
            modified_create_info.flags &= ~VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
        }

        // We want to create a debug messenger unconditionally so that
        // debug messages from layers are displayed during replay.
        auto ext_debug_utils_it =
            std::find_if(modified_extensions.begin(), modified_extensions.end(), [](const char* extension) {
                return util::platform::StringCompare(VK_EXT_DEBUG_UTILS_EXTENSION_NAME, extension) == 0;
            });
        if (graphics::feature_util::IsSupportedExtension(available_extensions, VK_EXT_DEBUG_UTILS_EXTENSION_NAME))
        {
            if (ext_debug_utils_it == modified_extensions.end())
            {
                modified_extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
            }

            create_state.messenger_create_info       = { VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT };
            create_state.messenger_create_info.pNext = modified_create_info.pNext;
            create_state.messenger_create_info.flags = 0;

            create_state.messenger_create_info.messageType     = VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;
            create_state.messenger_create_info.messageSeverity = options_.debug_message_severity;
            create_state.messenger_create_info.pfnUserCallback = DebugUtilsCallback;
            create_state.messenger_create_info.pUserData       = this;

            // We chain the debug messenger create info here to catch debug messages
            // emitted during vkCreateInstance()/vkDestroyInstance()
            modified_create_info.pNext = &create_state.messenger_create_info;
        }
        else
        {
            GFXRECON_LOG_WARNING("Failed to create debug utils callback. VK_EXT_debug_utils extension is not available "
                                 "for the replay instance.");

            if (options_.annotate_injected_commands)
            {
                GFXRECON_LOG_WARNING("--annotate-injected-commands was requested but VK_EXT_debug_utils is not "
                                     "available for the replay instance; injected commands will not be labeled.");
            }

            if (ext_debug_utils_it != modified_extensions.end())
            {
                GFXRECON_LOG_INFO("VK_EXT_debug_utils was queried by the application but is not available on the "
                                  "replay instance. The extensions will be faked.");
                modified_extensions.erase(ext_debug_utils_it);
                faked_extensions_.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
            }
        }

        if (graphics::feature_util::IsSupportedExtension(available_extensions,
                                                         VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME) &&
            !graphics::feature_util::IsSupportedExtension(modified_extensions,
                                                          VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME))
        {

            GFXRECON_LOG_INFO("Enabling the %s extension", VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME);
            modified_extensions.push_back(VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME);
        }

        // All VK_KHR_get_physical_device_properties2 functionalities are included in Vulkan 1.1,
        // otherwise always enable it if available.
        if (modified_create_info.pApplicationInfo != nullptr &&
            modified_create_info.pApplicationInfo->apiVersion < VK_MAKE_VERSION(1, 1, 0))
        {
            graphics::feature_util::EnableExtensionIfSupported(
                available_extensions, &modified_extensions, VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
        }

        if (options_.remove_unsupported_features)
        {
            // Remove enabled extensions that are not available from the replay instance.
            graphics::feature_util::RemoveUnsupportedExtensions(available_extensions, &modified_extensions);
        }
        else
        {
            if (options_.use_colorspace_fallback)
            {
                for (auto& extension_name : kColorSpaceExtensionNames)
                {
                    graphics::feature_util::RemoveExtensionIfUnsupported(
                        available_extensions, &modified_extensions, extension_name);
                }
            }

            // Remove enabled extensions that are ignorable from the replay instance.
            graphics::feature_util::RemoveIgnorableExtensions(available_extensions, &modified_extensions);
        }
    }
    else
    {
        GFXRECON_LOG_WARNING("Failed to get instance extensions. Cannot perform sanity checks or filters for "
                             "extension availability.");
    }

    // Enable validation layer and create a debug messenger if the enable_validation_layer replay option is set.
    if (options_.enable_validation_layer)
    {
        std::vector<VkLayerProperties> available_layers;
        if (graphics::feature_util::GetInstanceLayers(instance_layer_proc, &available_layers) == VK_SUCCESS)
        {
            if (graphics::feature_util::IsSupportedLayer(available_layers, kValidationLayerName))
            {
                modified_layers.push_back(kValidationLayerName);
            }
            else
            {
                GFXRECON_LOG_WARNING("Failed to enable validation layer '%s' required for replay option '--validate'.",
                                     kValidationLayerName);
            }
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "Failed to query for available instance layers. Some replay features may not work correctly.");
        }
    }

    modified_create_info.enabledExtensionCount   = static_cast<uint32_t>(modified_extensions.size());
    modified_create_info.ppEnabledExtensionNames = modified_extensions.data();

    // Disable layers; any layers needed for replay should be enabled for the replay app with the VK_INSTANCE_LAYERS
    // environment variable or debug.vulkan.layers Android property.
    if (modified_create_info.enabledLayerCount > 0)
    {
        GFXRECON_LOG_INFO(
            "Replay has removed the following layers from VkInstanceCreateInfo when calling vkCreateInstance:");

        for (uint32_t i = 0; i < modified_create_info.enabledLayerCount; ++i)
        {
            GFXRECON_LOG_INFO("\t%s", modified_create_info.ppEnabledLayerNames[i]);
        }

        modified_create_info.enabledLayerCount   = 0;
        modified_create_info.ppEnabledLayerNames = nullptr;
    }

    // Enable any required layers.
    if (!modified_layers.empty())
    {
        GFXRECON_LOG_INFO(
            "Replay has added the following required layers to VkInstanceCreateInfo when calling vkCreateInstance:");

        for (auto layer : modified_layers)
        {
            GFXRECON_LOG_INFO("\t%s", layer);
        }

        modified_create_info.enabledLayerCount   = static_cast<uint32_t>(modified_layers.size());
        modified_create_info.ppEnabledLayerNames = modified_layers.data();
    }
}

void VulkanReplayConsumerBase::PostCreateInstanceUpdateState(const VkInstance            replay_instance,
                                                             const VkInstanceCreateInfo& modified_create_info,
                                                             VulkanInstanceInfo&         instance_info)
{
    AddInstanceTable(replay_instance);

    instance_info.util_info.PostCreateInstanceUpdateState(modified_create_info);
}

VkResult
VulkanReplayConsumerBase::OverrideCreateInstance(VkResult original_result,
                                                 const StructPointerDecoder<Decoded_VkInstanceCreateInfo>*  pCreateInfo,
                                                 const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                                 HandlePointerDecoder<VkInstance>*                          pInstance)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((pInstance != nullptr) && !pInstance->IsNull() && (pInstance->GetHandlePointer() != nullptr) &&
           (pCreateInfo != nullptr) && (pCreateInfo->GetPointer() != nullptr) &&
           (pInstance->GetHandlePointer() != nullptr));

    // Update the create info to reflect the expectations/limitations of the replaying system (and of GFXR)
    // Note: create_state is passed into the Modify call to allow the modified_create_info to reference
    //       addresses of create_state members which a return value doesn't appear to preserve
    CreateInstanceInfoState create_state;
    ModifyCreateInstanceInfo(pCreateInfo, create_state);

    VkInstance* replay_instance = pInstance->GetHandlePointer();
    assert(replay_instance);
    *replay_instance = VK_NULL_HANDLE;

    VkResult result =
        create_instance_proc_(&create_state.modified_create_info, GetAllocationCallbacks(pAllocator), replay_instance);

    if (result == VK_ERROR_EXTENSION_NOT_PRESENT)
    {
        // Assume we weren't able to create instance because of VK_KHR_portability_enumeration
        GFXRECON_LOG_WARNING(
            "Assuming unable to create instance due to VK_KHR_portability_enumeration. Attempting creation "
            "without that extension...");
        create_state.modified_create_info.flags &= ~VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;

        std::vector<const char*>& modified_extensions = create_state.modified_extensions;
        modified_extensions.erase(std::remove_if(modified_extensions.begin(),
                                                 modified_extensions.end(),
                                                 [](const char* ext) -> bool {
                                                     return !util::platform::StringCompare(
                                                         ext, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
                                                 }),
                                  modified_extensions.end());
        GFXRECON_NARROWING_ASSIGN(create_state.modified_create_info.enabledExtensionCount, modified_extensions.size());

        // Try to create instance again
        result = create_instance_proc_(
            &create_state.modified_create_info, GetAllocationCallbacks(pAllocator), replay_instance);
    }

    if ((*replay_instance != VK_NULL_HANDLE) && (result == VK_SUCCESS))
    {
        auto instance_info = reinterpret_cast<VulkanInstanceInfo*>(pInstance->GetConsumerData(0));
        assert(instance_info);
        PostCreateInstanceUpdateState(*replay_instance, create_state.modified_create_info, *instance_info);

        // Register debug callback here to catch all messages that are
        // emitted during calls that _aren't_ vkCreateInstance()/vkDestroyInstance()
        if (create_state.messenger_create_info.pfnUserCallback != nullptr)
        {
            util::MarkInjectedCommandsHelper mark_injected_commands_helper;
            GetInstanceTable(*replay_instance)
                ->CreateDebugUtilsMessengerEXT(*replay_instance,
                                               &create_state.messenger_create_info,
                                               GetAllocationCallbacks(pAllocator),
                                               &instance_info->debug_messenger);
        }
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyInstance(
    PFN_vkDestroyInstance                                      func,
    const VulkanInstanceInfo*                                  instance_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    {
        util::MarkInjectedCommandsHelper mark_injected_commands_helper;
        DestroyInternalInstanceResources(instance_info);
    }

    // Remove orphaned devices from object table
    std::vector<format::HandleId> devices_for_removal;
    object_info_table_->VisitVkDeviceInfo([&](const VulkanDeviceInfo* device_info) {
        GFXRECON_ASSERT(device_info != nullptr);

        const auto* phys_dev_info = object_info_table_->GetVkPhysicalDeviceInfo(device_info->parent_id);
        if (phys_dev_info != nullptr)
        {
            const auto* parent_instance_info = object_info_table_->GetVkInstanceInfo(phys_dev_info->parent_id);
            if (parent_instance_info == instance_info)
            {
                if (device_info->duplicate_source_id == format::kNullHandleId)
                {
                    auto device_table = GetInjectedDeviceCalls(device_info->handle);
                    auto injected     = device_table.Open();
                    injected->DeviceWaitIdle(device_info->handle);
                    ReleaseDeviceResources(device_info);
                }

                // VisitVkDeviceInfo is traversing the device info map. Defer RemoveHandle
                devices_for_removal.push_back(device_info->capture_id);
            }
        }
    });

    for (const auto& device_id : devices_for_removal)
    {
        GFXRECON_LOG_WARNING("Instance %" PRIu64 " has been destroyed leaving device %" PRIu64 " orphaned.",
                             instance_info->capture_id,
                             device_id);
        RemoveHandle(device_id, &CommonObjectInfoTable::RemoveVkDeviceInfo);
    }

    VkInstance instance = instance_info->handle;
    func(instance, GetAllocationCallbacks(pAllocator));
}

void VulkanReplayConsumerBase::ModifyCreateDeviceInfo(
    VulkanPhysicalDeviceInfo*                               physical_device_info,
    const StructPointerDecoder<Decoded_VkDeviceCreateInfo>* pCreateInfo,
    CreateDeviceInfoState&                                  create_state)
{
    const VkPhysicalDevice physical_device = physical_device_info->handle;

    auto instance_table = GetInstanceTable(physical_device);
    assert(instance_table != nullptr);

    auto replay_create_info = pCreateInfo->GetPointer();
    assert(replay_create_info != nullptr);

    VkDeviceCreateInfo&            modified_create_info              = create_state.modified_create_info;
    std::vector<const char*>&      modified_extensions               = create_state.modified_extensions;
    std::vector<VkPhysicalDevice>& replay_device_group               = create_state.replay_device_group;
    VkDeviceGroupDeviceCreateInfo& modified_device_group_create_info = create_state.modified_device_group_create_info;

    modified_create_info = (*replay_create_info); // Attempt to recreate capture device group with replay device group

    const auto                    decoded_capture_create_info = pCreateInfo->GetMetaStructPointer();
    std::vector<format::HandleId> capture_device_group;
    const auto*                   capture_next = decoded_capture_create_info->pNext;

    const auto* decoded_capture_device_group_create_info =
        GetPNextMetaStruct<Decoded_VkDeviceGroupDeviceCreateInfo>(decoded_capture_create_info->pNext);
    if (decoded_capture_device_group_create_info != nullptr)
    {
        const auto  len        = decoded_capture_device_group_create_info->pPhysicalDevices.GetLength();
        const auto* handle_ids = decoded_capture_device_group_create_info->pPhysicalDevices.GetPointer();
        std::copy(handle_ids, handle_ids + len, std::back_inserter(capture_device_group));
    }

    const VkBaseInStructure* replay_previous_next = reinterpret_cast<const VkBaseInStructure*>(&modified_create_info);
    const VkBaseInStructure* replay_next = reinterpret_cast<const VkBaseInStructure*>(modified_create_info.pNext);

    while (replay_next)
    {
        switch (replay_next->sType)
        {
            case VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO:
            {
                modified_device_group_create_info =
                    (*reinterpret_cast<const VkDeviceGroupDeviceCreateInfo*>(replay_next));

                SelectPhysicalDeviceGroup(physical_device_info, capture_device_group, replay_device_group);

                modified_device_group_create_info.physicalDeviceCount =
                    static_cast<uint32_t>(replay_device_group.size());
                modified_device_group_create_info.pPhysicalDevices = replay_device_group.data();

                VkBaseInStructure** ppnext = const_cast<VkBaseInStructure**>(&replay_previous_next->pNext);
                (*ppnext)                  = reinterpret_cast<VkBaseInStructure*>(&modified_device_group_create_info);
                break;
            }
            default:
                break;
        }
        replay_previous_next = replay_next;
        replay_next          = replay_next->pNext;
    }

    // The captured queue-create-infos refer to the capture-device's queue-families, which may not exist on the
    // replay-device. Drop out-of-range families and clamp queue-counts, so that no invalid device is created.
    {
        uint32_t                             replay_queue_family_count = 0;
        std::vector<VkQueueFamilyProperties> replay_queue_family_properties;

        // queries the capture did not make
        {
            util::MarkInjectedCommandsHelper mark_injected_commands_helper;
            instance_table->GetPhysicalDeviceQueueFamilyProperties(
                physical_device, &replay_queue_family_count, nullptr);

            replay_queue_family_properties.resize(replay_queue_family_count);
            instance_table->GetPhysicalDeviceQueueFamilyProperties(
                physical_device, &replay_queue_family_count, replay_queue_family_properties.data());
        }

        std::vector<VkDeviceQueueCreateInfo>& modified_queue_create_infos = create_state.modified_queue_create_infos;
        modified_queue_create_infos.reserve(modified_create_info.queueCreateInfoCount);
        std::string adjustments;
        auto        append_adjustment = [&adjustments](const std::string& text) {
            if (!adjustments.empty())
            {
                adjustments += ", ";
            }
            adjustments += text;
        };

        for (uint32_t i = 0; i < modified_create_info.queueCreateInfoCount; ++i)
        {
            VkDeviceQueueCreateInfo queue_create_info = modified_create_info.pQueueCreateInfos[i];
            const uint32_t          family_index      = queue_create_info.queueFamilyIndex;

            if (family_index >= replay_queue_family_count)
            {
                append_adjustment("family " + std::to_string(family_index) + " dropped");
                continue;
            }

            const uint32_t replay_queue_count = replay_queue_family_properties[family_index].queueCount;

            if (queue_create_info.queueCount > replay_queue_count)
            {
                append_adjustment("family " + std::to_string(family_index) + " queueCount " +
                                  std::to_string(queue_create_info.queueCount) + " -> " +
                                  std::to_string(replay_queue_count));
                queue_create_info.queueCount = replay_queue_count;
            }
            modified_queue_create_infos.push_back(queue_create_info);
        }

        if (!adjustments.empty())
        {
            GFXRECON_LOG_WARNING("Replay device provides %u queue-families; adjusted VkDeviceCreateInfo (%s). Replay "
                                 "may fail when the application uses a queue that could not be created.",
                                 replay_queue_family_count,
                                 adjustments.c_str());
        }

        if (modified_queue_create_infos.empty())
        {
            // vkCreateDevice requires at least one queue, so fall back to a single queue from the first family.
            static const float      default_queue_priority = 1.0f;
            VkDeviceQueueCreateInfo fallback_create_info   = { VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
            fallback_create_info.queueCount                = 1;
            fallback_create_info.pQueuePriorities          = &default_queue_priority;
            modified_queue_create_infos.push_back(fallback_create_info);
        }

        modified_create_info.queueCreateInfoCount = static_cast<uint32_t>(modified_queue_create_infos.size());
        modified_create_info.pQueueCreateInfos    = modified_queue_create_infos.data();
    }

    // Filter out portability subset if not on MoltenVK
    bool on_moltenvk = false;
    if (physical_device_info->replay_device_info->driver_properties)
    {
        on_moltenvk = physical_device_info->replay_device_info->driver_properties->driverID == VK_DRIVER_ID_MOLTENVK;
    }

    // Copy requested extensions to modified_extensions
    for (uint32_t i = 0; i < replay_create_info->enabledExtensionCount; ++i)
    {
        const char* name = replay_create_info->ppEnabledExtensionNames[i];
        if (!on_moltenvk || util::platform::StringCompare(VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME, name) != 0)
        {
            modified_extensions.push_back(name);
        }
    }

    // Enable extensions used for loading resources during initial state setup for trimmed files.
    std::vector<std::string>& trim_extensions = create_state.trim_extensions;
    if (loading_trim_state_ && CheckTrimDeviceExtensions(physical_device, &trim_extensions))
    {
        for (const auto& extension : trim_extensions)
        {
            if (std::find(modified_extensions.begin(), modified_extensions.end(), extension) ==
                modified_extensions.end())
            {
                modified_extensions.push_back(extension.c_str());
            }
        }
    }

    // Add VK_EXT_frame_boundary if an option uses it
    if (options_.offscreen_swapchain_frame_boundary)
    {
        if (!graphics::feature_util::IsSupportedExtension(modified_extensions, VK_EXT_FRAME_BOUNDARY_EXTENSION_NAME))
        {
            modified_extensions.push_back(VK_EXT_FRAME_BOUNDARY_EXTENSION_NAME);
        }
    }

    // Remove VK_EXT_device_memory_report callback structures if set.
    // The callbacks cannot be restored anyway, so the easiest is to remove them entirely
    if (graphics::vulkan_struct_remove_pnext<VkPhysicalDeviceDeviceMemoryReportFeaturesEXT>(&modified_create_info))
    {
        GFXRECON_LOG_WARNING("VkPhysicalDeviceDeviceMemoryReportFeaturesEXT was removed at device creation");
    }
    while (graphics::vulkan_struct_remove_pnext<VkDeviceDeviceMemoryReportCreateInfoEXT>(&modified_create_info))
    {
        GFXRECON_LOG_WARNING("VkDeviceDeviceMemoryReportCreateInfoEXT callback was removed at device creation");
    }

    // Sanity checks depending on extension availability
    std::vector<VkExtensionProperties> available_extensions;
    if (graphics::feature_util::GetDeviceExtensions(
            physical_device, instance_table->EnumerateDeviceExtensionProperties, &available_extensions) == VK_SUCCESS)
    {
        // helper to 'fake' support for certain extensions, if necessary.
        // checks if an extension is requested, but not supported.
        // if so, the extension will be removed from 'modified_extensions' and added to 'faked_extensions_'.
        auto sanitize_faked_extension =
            [this, &available_extensions, &modified_extensions](const char* ext_name) -> bool {
            if (graphics::feature_util::IsSupportedExtension(modified_extensions, ext_name) &&
                !graphics::feature_util::IsSupportedExtension(available_extensions, ext_name))
            {
                auto iter = std::find_if(
                    modified_extensions.begin(), modified_extensions.end(), [ext_name](const char* extension) {
                        return util::platform::StringCompare(ext_name, extension) == 0;
                    });
                if (iter != modified_extensions.end())
                {
                    GFXRECON_LOG_WARNING("faking extension-support for: %s", ext_name);
                    modified_extensions.erase(iter);
                    faked_extensions_.push_back(ext_name);
                    return true;
                }
            }
            return false;
        };

        // Fake VK_EXT_frame_boundary if requested, but not supported
        if (sanitize_faked_extension(VK_EXT_FRAME_BOUNDARY_EXTENSION_NAME))
        {
            VulkanSwapchainOptions options = swapchain_->GetOptions();
            if (options.offscreen_swapchain_frame_boundary)
            {
                GFXRECON_LOG_ERROR("--offscreen-swapchain-frame-boundary was enabled but %s "
                                   "is not available on the replay device. Quitting replay.",
                                   VK_EXT_FRAME_BOUNDARY_EXTENSION_NAME);
                std::abort();
            }

            // also remove related feature-struct from pnext-chain
            if (graphics::vulkan_struct_remove_pnext<VkPhysicalDeviceFrameBoundaryFeaturesEXT>(&modified_create_info))
            {
                GFXRECON_LOG_WARNING(
                    "VkPhysicalDeviceFrameBoundaryFeaturesEXT instance was removed from replay device creation");
            }
        }

        // Fake VK_GOOGLE_display_timing if requested, but not supported
        sanitize_faked_extension(VK_GOOGLE_DISPLAY_TIMING_EXTENSION_NAME);

        if (options_.swapchain_option == util::SwapchainOption::kOffscreen)
        {
            if (graphics::feature_util::IsSupportedExtension(available_extensions,
                                                             VK_KHR_EXTERNAL_FENCE_FD_EXTENSION_NAME) &&
                graphics::feature_util::IsSupportedExtension(available_extensions,
                                                             VK_KHR_EXTERNAL_SEMAPHORE_FD_EXTENSION_NAME))
            {
                if (!graphics::feature_util::IsSupportedExtension(modified_extensions,
                                                                  VK_KHR_EXTERNAL_FENCE_FD_EXTENSION_NAME))
                {
                    modified_extensions.push_back(VK_KHR_EXTERNAL_FENCE_FD_EXTENSION_NAME);
                }

                if (!graphics::feature_util::IsSupportedExtension(modified_extensions,
                                                                  VK_KHR_EXTERNAL_SEMAPHORE_FD_EXTENSION_NAME))
                {
                    modified_extensions.push_back(VK_KHR_EXTERNAL_SEMAPHORE_FD_EXTENSION_NAME);
                }

                create_state.external_sync_type = VulkanSwapchain::ExternalSyncType::FileDescriptor;
            }
            else
            {
                GFXRECON_LOG_WARNING("Synchronization primitives import are not available on the replay device. "
                                     "Offscreen swapchain may introduce additional synchronizations and slowdowns.");

                create_state.external_sync_type = VulkanSwapchain::ExternalSyncType::QueueSubmit;
            }
        }

        if (options_.serialize_queue_submissions || options_.isolate_render_passes)
        {
            if (graphics::feature_util::IsSupportedExtension(available_extensions,
                                                             VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME))
            {
                if (!graphics::feature_util::IsSupportedExtension(modified_extensions,
                                                                  VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME))
                {
                    // Make sure to add the timeline semaphore extension name to the list of modified extensions.
                    // This is necessary for enabling the necessary features by EnableRequiredPhysicalDeviceFeatures.
                    modified_extensions.push_back(VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME);
                }
            }
            else
            {
                GFXRECON_LOG_ERROR("--serialize-queue-submissions or --isolate-render-passes was enabled, but the "
                                   "replay device does not support timeline semaphores.");
                std::abort();
            }
        }

        if (options_.remove_unsupported_features)
        {
            graphics::feature_util::RemoveUnsupportedExtensions(available_extensions, &modified_extensions);
        }
        else
        {
            if (options_.use_colorspace_fallback)
            {
                for (auto& extension_name : kColorSpaceExtensionNames)
                {
                    graphics::feature_util::RemoveExtensionIfUnsupported(
                        available_extensions, &modified_extensions, extension_name);
                }
            }

            // Remove enabled extensions that are not available on the replay device, but
            // that can still be safely ignored.
            graphics::feature_util::RemoveIgnorableExtensions(available_extensions, &modified_extensions);
        }
    }
    else
    {
        GFXRECON_LOG_WARNING("Failed to get device extensions. Cannot perform sanity checks or filters for "
                             "extension availability. Some replay features may not work correctly.");
    }

    // we require vkGetDeviceBufferMemoryRequirements (Vulkan 1.3+ or VK_KHR_maintenance4)
    if (UseAddressReplacement(nullptr) &&
        graphics::feature_util::IsSupportedExtension(available_extensions, VK_KHR_MAINTENANCE_4_EXTENSION_NAME) &&
        !graphics::feature_util::IsSupportedExtension(modified_extensions, VK_KHR_MAINTENANCE_4_EXTENSION_NAME))
    {
        // SelectPhysicalDevice has filled the replay properties by now.
        const uint32_t effective_api_version =
            std::min(physical_device_info->parent_info.api_version,
                     physical_device_info->replay_device_info->properties->apiVersion);

        if (effective_api_version < VK_API_VERSION_1_3)
        {
            modified_extensions.push_back(VK_KHR_MAINTENANCE_4_EXTENSION_NAME);
        }
    }

    // Enable device extensions required for resolving multisampled depth/stencil images
    for (const auto& vdr_required_extension : graphics::kVulkanDepthStencilResolveExtensions)
    {
        const bool is_extension_supported =
            graphics::feature_util::IsSupportedExtension(available_extensions, vdr_required_extension.c_str());
        const bool is_extension_already_requested =
            graphics::feature_util::IsSupportedExtension(modified_extensions, vdr_required_extension.c_str());

        if (is_extension_supported && !is_extension_already_requested)
        {
            modified_extensions.push_back(vdr_required_extension.c_str());
        }
    }

    modified_create_info.enabledExtensionCount   = static_cast<uint32_t>(modified_extensions.size());
    modified_create_info.ppEnabledExtensionNames = modified_extensions.data();

    // Enable necessary features
    create_state.property_feature_info = create_state.device_util.EnableRequiredPhysicalDeviceFeatures(
        physical_device_info->parent_info, instance_table, physical_device, &modified_create_info);

    // Abort on/Remove unsupported features
    graphics::feature_util::CheckUnsupportedFeatures(physical_device,
                                                     instance_table->GetPhysicalDeviceFeatures,
                                                     instance_table->GetPhysicalDeviceFeatures2,
                                                     modified_create_info.pNext,
                                                     modified_create_info.pEnabledFeatures,
                                                     options_.remove_unsupported_features);

    // the address-replacer's injected compute-shaders use Device-scope atomics, which require
    // vulkanMemoryModelDeviceScope when the memory-model is enabled (VUID-RuntimeSpirv-vulkanMemoryModel-06265).
    auto* memory_model_features =
        graphics::vulkan_struct_get_pnext<VkPhysicalDeviceVulkanMemoryModelFeatures>(&modified_create_info);
    auto* vulkan_1_2_features =
        graphics::vulkan_struct_get_pnext<VkPhysicalDeviceVulkan12Features>(&modified_create_info);
    const bool memory_model_enabled = (memory_model_features != nullptr && memory_model_features->vulkanMemoryModel) ||
                                      (vulkan_1_2_features != nullptr && vulkan_1_2_features->vulkanMemoryModel);

    if (memory_model_enabled)
    {
        // no device exists yet -> UseAddressReplacement(nullptr) probes a throwaway allocator.
        if (UseAddressReplacement(nullptr))
        {
            VkPhysicalDeviceVulkanMemoryModelFeatures supported_memory_model{
                VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_MEMORY_MODEL_FEATURES
            };
            VkPhysicalDeviceFeatures2 supported_features{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
                                                          &supported_memory_model };
            instance_table->GetPhysicalDeviceFeatures2(physical_device, &supported_features);

            if (supported_memory_model.vulkanMemoryModelDeviceScope)
            {
                if (memory_model_features != nullptr)
                {
                    memory_model_features->vulkanMemoryModelDeviceScope = VK_TRUE;
                }
                if (vulkan_1_2_features != nullptr)
                {
                    vulkan_1_2_features->vulkanMemoryModelDeviceScope = VK_TRUE;
                }
            }
            else
            {
                GFXRECON_LOG_WARNING(
                    "Replay device does not support vulkanMemoryModelDeviceScope; the address-replacer "
                    "compute-shaders may fail to create with -m rebind.");
            }
        }
    }

    if (options_.remove_unsupported_features)
    {
        // Remove feature structures from pNext for extensions that are not enabled,
        // to prevent drivers or layers (like RenderDoc) from failing device creation.
        graphics::feature_util::FilterPNextFeatures(&modified_create_info, modified_extensions);
    }
}

VkResult VulkanReplayConsumerBase::PostCreateDeviceUpdateState(VulkanPhysicalDeviceInfo* physical_device_info,
                                                               const VkDevice            replay_device,
                                                               CreateDeviceInfoState&    create_state,
                                                               VulkanDeviceInfo*         device_info)
{
    VkPhysicalDevice        physical_device      = physical_device_info->handle;
    PFN_vkGetDeviceProcAddr get_device_proc_addr = GetDeviceAddrProc(physical_device);
    if (get_device_proc_addr == nullptr)
    {
        return VK_ERROR_INITIALIZATION_FAILED;
    }
    AddDeviceTable(replay_device, get_device_proc_addr);

    GFXRECON_ASSERT(device_info != nullptr);
    device_info->replay_device_group = std::move(create_state.replay_device_group);
    device_info->extensions          = std::move(create_state.trim_extensions);
    device_info->parent              = physical_device;

    // Create the memory allocator for the selected physical device.
    auto replay_device_info = physical_device_info->replay_device_info;
    GFXRECON_ASSERT(replay_device_info != nullptr);

    auto table = GetInstanceTable(physical_device);
    GFXRECON_ASSERT(table != nullptr);

    if (replay_device_info->memory_properties == std::nullopt)
    {
        // Memory properties weren't queried before device creation, so retrieve them now.
        replay_device_info->memory_properties = VkPhysicalDeviceMemoryProperties();
        table->GetPhysicalDeviceMemoryProperties(physical_device, &replay_device_info->memory_properties.value());
    }

    if (replay_device_info->properties == std::nullopt)
    {
        // Properties weren't queried before device creation, so retrieve them now.
        replay_device_info->properties = VkPhysicalDeviceProperties();
        table->GetPhysicalDeviceProperties(physical_device, &replay_device_info->properties.value());
    }

    auto allocator = options_.create_resource_allocator();

    std::vector<std::string> enabled_extensions(create_state.modified_create_info.ppEnabledExtensionNames,
                                                create_state.modified_create_info.ppEnabledExtensionNames +
                                                    create_state.modified_create_info.enabledExtensionCount);

    // Track the effective device version and enabled extensions for selecting core vs extension entry point flavors.
    device_info->version_extension_info.api_version =
        std::min(physical_device_info->parent_info.api_version,
                 physical_device_info->replay_device_info->properties->apiVersion);
    device_info->version_extension_info.enabled_extensions = enabled_extensions;

    InitializeResourceAllocator(
        physical_device_info, replay_device, create_state.modified_create_info, enabled_extensions, allocator);

    device_info->allocator = std::shared_ptr<VulkanResourceAllocator>(allocator);

    // Track state of physical device properties and features at device creation
    device_info->property_feature_info = create_state.property_feature_info;

    // Keep track of what queue families this device is planning on using.  This information is
    // very important if we end up using the VulkanVirtualSwapchain path.
    auto max = [](uint32_t current_max, const VkDeviceQueueCreateInfo& dqci) {
        return std::max(current_max, dqci.queueFamilyIndex);
    };
    uint32_t max_queue_family = std::accumulate(create_state.modified_create_info.pQueueCreateInfos,
                                                create_state.modified_create_info.pQueueCreateInfos +
                                                    create_state.modified_create_info.queueCreateInfoCount,
                                                0,
                                                max);
    device_info->enabled_queue_family_flags.queue_family_index_enabled.clear();
    device_info->enabled_queue_family_flags.queue_family_index_enabled.resize(max_queue_family + 1, false);

    // carry the capture-device's queue-family capabilities along, so a substituted family can be
    // matched against what the application originally requested
    auto& capture_family_flags = device_info->enabled_queue_family_flags.capture_queue_family_properties_flags;
    capture_family_flags.clear();
    capture_family_flags.reserve(physical_device_info->capture_queue_family_properties.size());

    for (const VkQueueFamilyProperties& properties : physical_device_info->capture_queue_family_properties)
    {
        capture_family_flags.push_back(properties.queueFlags);
    }

    uint32_t                             phys_dev_queue_families_count = 0;
    std::vector<VkQueueFamilyProperties> phys_dev_queue_props;
    table->GetPhysicalDeviceQueueFamilyProperties(physical_device, &phys_dev_queue_families_count, nullptr);
    GFXRECON_ASSERT(phys_dev_queue_families_count);

    phys_dev_queue_props.resize(phys_dev_queue_families_count);
    table->GetPhysicalDeviceQueueFamilyProperties(
        physical_device, &phys_dev_queue_families_count, phys_dev_queue_props.data());

    for (uint32_t q = 0; q < create_state.modified_create_info.queueCreateInfoCount; ++q)
    {
        const VkDeviceQueueCreateInfo* queue_create_info = &create_state.modified_create_info.pQueueCreateInfos[q];

        // a queue-family can appear more than once, distinguished by its flags
        // (VUID-VkDeviceCreateInfo-queueFamilyIndex-02802)
        device_info->enabled_queue_family_flags
            .queue_family_queue_counts[queue_create_info->queueFamilyIndex][queue_create_info->flags] =
            queue_create_info->queueCount;

        device_info->enabled_queue_family_flags.queue_family_index_enabled[queue_create_info->queueFamilyIndex] = true;
        device_info->enabled_queue_family_flags.queue_family_properties_flags[queue_create_info->queueFamilyIndex] =
            phys_dev_queue_props[queue_create_info->queueFamilyIndex].queueFlags;
    }

    // Restore modified property/feature create info values to the original application values
    create_state.device_util.RestoreModifiedPhysicalDeviceFeatures();

    if (options_.swapchain_option == util::SwapchainOption::kOffscreen)
    {
        swapchain_->SetExternalSyncType(replay_device, create_state.external_sync_type);
    }

    return VK_SUCCESS;
}

VulkanDeviceInfo*
VulkanReplayConsumerBase::FindkDuplicateDeviceInfo(const VulkanPhysicalDeviceInfo* physical_device_info,
                                                   const StructPointerDecoder<Decoded_VkDeviceCreateInfo>* create_info)
{
    auto it = device_phy_id_map_.find(physical_device_info->capture_id);
    if (it != device_phy_id_map_.end())
    {
        auto* extant_device_info = object_info_table_->GetVkDeviceInfo(it->second);
        // TODO: It might have to check if two create info are the same.
        return extant_device_info;
    }
    return nullptr;
}

VkResult VulkanReplayConsumerBase::SetDuplicateDeviceInfo(VkDevice*         replay_device,
                                                          VulkanDeviceInfo* device_info,
                                                          VulkanDeviceInfo* extant_device_info)
{
    *replay_device = extant_device_info->handle;
    device_info->copy_characteristics(extant_device_info);

    return VK_SUCCESS;
}

VkResult
VulkanReplayConsumerBase::OverrideCreateDevice(VkResult                  original_result,
                                               VulkanPhysicalDeviceInfo* physical_device_info,
                                               const StructPointerDecoder<Decoded_VkDeviceCreateInfo>*    pCreateInfo,
                                               const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                               HandlePointerDecoder<VkDevice>*                            pDevice)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT((physical_device_info != nullptr) && (pDevice != nullptr) && !pDevice->IsNull() &&
                    (pDevice->GetHandlePointer() != nullptr) && (pCreateInfo != nullptr));

    VulkanDeviceInfo* device_info = reinterpret_cast<VulkanDeviceInfo*>(pDevice->GetConsumerData(0));
    GFXRECON_ASSERT(device_info);

    // If we're doing device deduplication, check if we've already seen this create device request
    if (options_.do_device_deduplication)
    {
        auto* extant_device_info = FindkDuplicateDeviceInfo(physical_device_info, pCreateInfo);
        if (extant_device_info)
        {
            // We have seen this device before
            const VkResult duplicate_result =
                SetDuplicateDeviceInfo(pDevice->GetHandlePointer(), device_info, extant_device_info);
            ApplyPendingResourceAliasingGroups(*pDevice->GetPointer(), *pDevice->GetHandlePointer(), device_info);
            return duplicate_result;
        }
    }

    // NOTE: This must be first as it *sets* the physical_device_info->handle to point to the replay physical device
    SelectPhysicalDevice(physical_device_info);

    VkPhysicalDevice physical_device = physical_device_info->handle;

    PFN_vkCreateDevice create_device_proc = GetCreateDeviceProc(physical_device);

    if (create_device_proc == nullptr)
    {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // Update the create info to reflect the expectations/limitations of the replaying system (and of GFXR)
    // Note: create_state is passed into the Modify call to allow the modified_create_info to reference
    //       addresses of create_state members which a return value doesn't appear to preserve
    CreateDeviceInfoState create_state;
    ModifyCreateDeviceInfo(physical_device_info, pCreateInfo, create_state);

    VkResult result        = VK_ERROR_INITIALIZATION_FAILED;
    auto     replay_device = pDevice->GetHandlePointer();
    GFXRECON_ASSERT(replay_device);

    // Forward device creation to next layer/driver
    result = create_device_proc(
        physical_device, &create_state.modified_create_info, GetAllocationCallbacks(pAllocator), replay_device);

    if ((replay_device == nullptr) || (result != VK_SUCCESS))
    {
        return result;
    }
    result = PostCreateDeviceUpdateState(physical_device_info, *replay_device, create_state, device_info);

    if (result == VK_SUCCESS)
    {
        // An optimized capture carries the resource aliasing groups of its devices in the operation annotation.
        ApplyPendingResourceAliasingGroups(*pDevice->GetPointer(), *replay_device, device_info);
    }

    if (options_.do_device_deduplication)
    {
        // Insert this device info into map
        auto capture_id = *pDevice->GetPointer();
        device_phy_id_map_.insert(std::pair(physical_device_info->capture_id, capture_id));
    }

    return result;
}

void VulkanReplayConsumerBase::ReleaseDeviceResources(const VulkanDeviceInfo* device_info)
{
    if (device_info != nullptr)
    {
        const auto device       = device_info->handle;
        const auto device_table = GetInjectedDeviceCalls(device);

        // free per-device replay resources before the device is destroyed
        device_contexts_.erase(device_info);

        // free potential swapchain-resources for the device
        GFXRECON_ASSERT(swapchain_)
        swapchain_->CleanDeviceResources(device_info->handle, &device_table);

        device_info->allocator->Destroy();
    }
}

void VulkanReplayConsumerBase::OverrideDestroyDevice(
    PFN_vkDestroyDevice                                        func,
    const VulkanDeviceInfo*                                    device_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    if (device_info != nullptr && device_info->duplicate_source_id == format::kNullHandleId)
    {
        ReleaseDeviceResources(device_info);

        VkDevice device = device_info->handle;
        func(device, GetAllocationCallbacks(pAllocator));
    }
}

VkResult
VulkanReplayConsumerBase::OverrideEnumeratePhysicalDevices(PFN_vkEnumeratePhysicalDevices          func,
                                                           VkResult                                original_result,
                                                           VulkanInstanceInfo*                     instance_info,
                                                           PointerDecoder<uint32_t>*               pPhysicalDeviceCount,
                                                           HandlePointerDecoder<VkPhysicalDevice>* pPhysicalDevices)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((instance_info != nullptr) && (pPhysicalDeviceCount != nullptr) && !pPhysicalDeviceCount->IsNull() &&
           (pPhysicalDeviceCount->GetOutputPointer() != nullptr) && (pPhysicalDevices != nullptr));

    VkInstance        instance                = instance_info->handle;
    uint32_t*         replay_device_count_ptr = pPhysicalDeviceCount->GetOutputPointer();
    VkPhysicalDevice* replay_devices          = pPhysicalDevices->GetHandlePointer();

    VkResult result = func(instance, replay_device_count_ptr, replay_devices);

    if ((result >= 0) && (replay_devices != nullptr))
    {
        assert(!pPhysicalDevices->IsNull());

        uint32_t                replay_device_count  = (*replay_device_count_ptr);
        uint32_t                capture_device_count = (*pPhysicalDeviceCount->GetPointer());
        const format::HandleId* capture_devices      = pPhysicalDevices->GetPointer();

        SetInstancePhysicalDeviceEntries(
            instance_info, capture_device_count, capture_devices, replay_device_count, replay_devices);

        for (uint32_t i = 0; i < replay_device_count; ++i)
        {
            auto physical_device_info =
                reinterpret_cast<VulkanPhysicalDeviceInfo*>(pPhysicalDevices->GetConsumerData(i));
            assert(physical_device_info != nullptr);

            SetPhysicalDeviceInstanceInfo(instance_info, physical_device_info, replay_devices[i]);
        }

        if ((replay_device_count > 0) && (replay_device_count < capture_device_count))
        {
            // Make sure all of the capture physical device IDs map to a valid replay physical device handle.
            // The generated code will only add handle mappings for handles returned by vkEnumeratePhysicalDevices on
            // replay, so we add mappings for the handle IDs without matching devices here.
            VkPhysicalDevice overflow_device = replay_devices[0];

            for (uint32_t i = replay_device_count; i < capture_device_count; ++i)
            {
                VulkanPhysicalDeviceInfo overflow_info;

                overflow_info.handle     = overflow_device;
                overflow_info.capture_id = capture_devices[i];
                overflow_info.parent_id  = instance_info->capture_id;
                SetPhysicalDeviceInstanceInfo(instance_info, &overflow_info, overflow_device);

                object_info_table_->AddVkPhysicalDeviceInfo(std::move(overflow_info));
            }
        }
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideEnumeratePhysicalDeviceGroups(
    PFN_vkEnumeratePhysicalDeviceGroups                            func,
    VkResult                                                       original_result,
    VulkanInstanceInfo*                                            instance_info,
    PointerDecoder<uint32_t>*                                      pPhysicalDeviceGroupCount,
    StructPointerDecoder<Decoded_VkPhysicalDeviceGroupProperties>* pPhysicalDeviceGroupProperties)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((instance_info != nullptr) && (pPhysicalDeviceGroupCount != nullptr) &&
           !pPhysicalDeviceGroupCount->IsNull() && (pPhysicalDeviceGroupCount->GetOutputPointer() != nullptr) &&
           (pPhysicalDeviceGroupProperties != nullptr));

    VkInstance                       instance                      = instance_info->handle;
    uint32_t*                        replay_device_group_count_ptr = pPhysicalDeviceGroupCount->GetOutputPointer();
    VkPhysicalDeviceGroupProperties* replay_device_groups          = pPhysicalDeviceGroupProperties->GetOutputPointer();

    VkResult result = func(instance, replay_device_group_count_ptr, replay_device_groups);

    if ((result >= 0) && (replay_device_groups != nullptr))
    {
        assert(!pPhysicalDeviceGroupProperties->IsNull() &&
               (pPhysicalDeviceGroupProperties->GetLength() == (*pPhysicalDeviceGroupCount->GetPointer())));

        const Decoded_VkPhysicalDeviceGroupProperties* meta_info =
            pPhysicalDeviceGroupProperties->GetMetaStructPointer();
        size_t capture_device_group_count = pPhysicalDeviceGroupProperties->GetLength();
        size_t replay_device_group_count  = (*replay_device_group_count_ptr);

        // Merge the arrays of physical device capture IDs and replay handles from the individual
        // VkPhysicalDeviceGroupProperties array entries into a single data set.
        std::unordered_map<format::HandleId, VkPhysicalDevice> physical_devices;
        std::unordered_set<VkPhysicalDevice>                   overflow_replay_devices;

        auto device_group_count = std::max(capture_device_group_count, replay_device_group_count);

        // Build a map of captured physical device IDs to physical device handles retrieved at replay.
        for (size_t i = 0; i < device_group_count; ++i)
        {
            size_t                  capture_device_count = 0;
            const format::HandleId* capture_devices      = nullptr;
            size_t                  replay_device_count  = 0;
            const VkPhysicalDevice* replay_devices       = nullptr;

            if (i < capture_device_group_count)
            {
                capture_device_count = meta_info[i].physicalDevices.GetLength();
                capture_devices      = meta_info[i].physicalDevices.GetPointer();
            }

            if (i < replay_device_group_count)
            {
                replay_device_count = replay_device_groups[i].physicalDeviceCount;
                replay_devices      = replay_device_groups[i].physicalDevices;
            }

            auto device_count = std::max(capture_device_count, replay_device_count);

            for (size_t j = 0; j < device_count; ++j)
            {
                format::HandleId capture_device = format::kNullHandleId;
                VkPhysicalDevice replay_device  = VK_NULL_HANDLE;

                if (j < capture_device_count)
                {
                    capture_device = capture_devices[j];
                }

                if (j < replay_device_count)
                {
                    replay_device = replay_devices[j];
                }

                if (capture_device != format::kNullHandleId)
                {
                    physical_devices[capture_device] = replay_device;
                }
                else
                {
                    overflow_replay_devices.insert(replay_device);
                }
            }
        }

        // Build lists of capture physical device IDs and replay physical device handles, inserting ID/handle values at
        // matching indexes at the start of the lists, with unpaired values appended to the end.
        std::vector<format::HandleId> capture_devices;
        std::vector<VkPhysicalDevice> replay_devices;

        for (const auto& entry : physical_devices)
        {
            capture_devices.push_back(entry.first);

            if (entry.second != VK_NULL_HANDLE)
            {
                replay_devices.push_back(entry.second);

                // There is currently no way to provide pre-initialized info data for a newly created handle that is a
                // member of a struct, so we insert the handle here.  The generated code will also perform a handle
                // insertion, which will be ignored.
                VulkanPhysicalDeviceInfo physical_device_info;

                physical_device_info.handle     = entry.second;
                physical_device_info.capture_id = entry.first;
                physical_device_info.parent_id  = instance_info->capture_id;
                SetPhysicalDeviceInstanceInfo(instance_info, &physical_device_info, entry.second);

                object_info_table_->AddVkPhysicalDeviceInfo(std::move(physical_device_info));
            }
        }

        replay_devices.insert(replay_devices.end(), overflow_replay_devices.begin(), overflow_replay_devices.end());

        SetInstancePhysicalDeviceEntries(instance_info,
                                         capture_devices.size(),
                                         capture_devices.data(),
                                         replay_devices.size(),
                                         replay_devices.data());

        if ((!replay_devices.empty()) && (replay_devices.size() < capture_devices.size()))
        {
            // Make sure all of the capture physical device IDs map to a valid replay physical device handle.
            // The generated code will only add handle mappings for handles returned by vkEnumeratePhysicalDevices on
            // replay, so we add mappings for the handle IDs without matching devices here.
            VkPhysicalDevice overflow_device = replay_devices[0];

            for (size_t i = replay_devices.size(); i < capture_devices.size(); ++i)
            {
                VulkanPhysicalDeviceInfo overflow_info;

                overflow_info.handle     = overflow_device;
                overflow_info.capture_id = capture_devices[i];
                overflow_info.parent_id  = instance_info->capture_id;
                SetPhysicalDeviceInstanceInfo(instance_info, &overflow_info, overflow_device);

                object_info_table_->AddVkPhysicalDeviceInfo(std::move(overflow_info));
            }
        }
    }

    return result;
}

uint32_t VulkanReplayConsumerBase::MapQueueFamilyIndex(const VulkanDeviceInfo*  device_info,
                                                       uint32_t                 queue_family_index,
                                                       VkDeviceQueueCreateFlags create_flags)
{
    // queue-families that cannot run graphics, compute or transfer work are no substitute for a captured family,
    // even when the replay-device happens to provide the same family-index (e.g. compute -> video-decode).
    constexpr VkQueueFlags usable_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;

    constexpr uint32_t no_substitute = std::numeric_limits<uint32_t>::max();

    const graphics::VulkanQueueFamilyFlags& family_flags = device_info->enabled_queue_family_flags;

    auto queue_flags = [&family_flags](uint32_t family_index) -> VkQueueFlags {
        auto it = family_flags.queue_family_properties_flags.find(family_index);
        return it != family_flags.queue_family_properties_flags.end() ? it->second : 0;
    };
    auto is_usable = [&](uint32_t family_index) {
        return family_flags.queue_family_queue_counts.count(family_index) != 0 &&
               (queue_flags(family_index) & usable_queue_flags) != 0;
    };

    // queues are created per (family, flags), so a family only serves a request when it was created
    // with the requested flags (e.g. a protected queue cannot come from an unprotected family-entry)
    auto provides_flags = [&family_flags, create_flags](uint32_t family_index) {
        auto it = family_flags.queue_family_queue_counts.find(family_index);
        return it != family_flags.queue_family_queue_counts.end() && it->second.count(create_flags) != 0;
    };

    if (is_usable(queue_family_index) && provides_flags(queue_family_index))
    {
        return queue_family_index;
    }

    // what the captured family could do, when the application queried it.
    // -> a substitute should cover the same work-types.
    // when unavailable: fallback to a graphics-capable family (guaranteed to exist).
    const VkQueueFlags captured_queue_flags =
        queue_family_index < family_flags.capture_queue_family_properties_flags.size()
            ? family_flags.capture_queue_family_properties_flags[queue_family_index] & usable_queue_flags
            : 0;

    auto is_preferred = [&](uint32_t family_index) {
        return captured_queue_flags != 0 ? (queue_flags(family_index) & captured_queue_flags) == captured_queue_flags
                                         : (queue_flags(family_index) & VK_QUEUE_GRAPHICS_BIT) != 0;
    };

    // prefer a family covering the captured capabilities, fall back to the first usable one
    auto select_substitute = [&](bool require_flags) {
        uint32_t substitute = no_substitute;

        for (uint32_t i = 0; i < family_flags.queue_family_index_enabled.size(); ++i)
        {
            if (!is_usable(i) || (require_flags && !provides_flags(i)))
            {
                continue;
            }
            if (substitute == no_substitute)
            {
                substitute = i;
            }
            if (is_preferred(i))
            {
                return i;
            }
        }
        return substitute;
    };

    uint32_t substitute = select_substitute(true);

    if (substitute == no_substitute)
    {
        // nothing provides the requested flags, take a usable family regardless
        substitute = select_substitute(false);

        if (substitute != no_substitute)
        {
            GFXRECON_LOG_WARNING_ONCE("Queues were captured with VkDeviceQueueCreateFlags that no queue-family on the "
                                      "replay-device was created with; they are substituted by families without those "
                                      "flags and will be missing. Enable debug-logging for the individual cases.");
            GFXRECON_LOG_DEBUG("No queue-family provides VkDeviceQueueCreateFlags 0x%x, captured family %u -> %u",
                               create_flags,
                               queue_family_index,
                               substitute);
        }
    }

    if (substitute == no_substitute)
    {
        GFXRECON_LOG_ERROR_ONCE("No queue-family on the replay-device can substitute for the captured queue-families. "
                                "Enable debug-logging for the individual cases.");
        GFXRECON_LOG_DEBUG("No substitute for captured queue-family %u (VkDeviceQueueCreateFlags 0x%x)",
                           queue_family_index,
                           create_flags);
        return queue_family_index;
    }

    GFXRECON_LOG_WARNING_ONCE("Captured queue-families that do not exist on the replay-device, or cannot run "
                              "graphics/compute/transfer work there, are remapped onto ones that can. Work originally "
                              "distributed across queues may serialize, and replay may fail or produce incorrect "
                              "results.");
    return substitute;
}

void VulkanReplayConsumerBase::MapDeviceQueue(const VulkanDeviceInfo*  device_info,
                                              uint32_t&                queue_family_index,
                                              uint32_t&                queue_index,
                                              VkDeviceQueueCreateFlags create_flags)
{
    const uint32_t captured_family_index = queue_family_index;
    const uint32_t captured_queue_index  = queue_index;

    queue_family_index = MapQueueFamilyIndex(device_info, queue_family_index, create_flags);

    // queue-counts are clamped to the replay-device at device-creation, which is reported there.
    // they are tracked per (family, flags), so look up the combination that was requested.
    const auto& queue_counts = device_info->enabled_queue_family_flags.queue_family_queue_counts;
    const auto  family_entry = queue_counts.find(queue_family_index);

    if (family_entry != queue_counts.end())
    {
        auto count_entry = family_entry->second.find(create_flags);

        // a substituted family may not provide the requested combination, fall back to its first one
        if (count_entry == family_entry->second.end())
        {
            count_entry = family_entry->second.begin();
        }

        if (count_entry != family_entry->second.end() && queue_index >= count_entry->second)
        {
            queue_index = count_entry->second - 1;
        }
    }

    if ((queue_family_index != captured_family_index) || (queue_index != captured_queue_index))
    {
        GFXRECON_LOG_DEBUG("Remapped queue (family %u, index %u) -> (family %u, index %u)",
                           captured_family_index,
                           captured_queue_index,
                           queue_family_index,
                           queue_index);
    }
}

void VulkanReplayConsumerBase::OverrideGetDeviceQueue(PFN_vkGetDeviceQueue           func,
                                                      VulkanDeviceInfo*              device_info,
                                                      uint32_t                       queueFamilyIndex,
                                                      uint32_t                       queueIndex,
                                                      HandlePointerDecoder<VkQueue>* pQueue)
{
    VkDevice device = device_info->handle;
    if (!pQueue->IsNull())
    {
        pQueue->SetHandleLength(1);
    }
    VkQueue* out_pQueue = pQueue->GetHandlePointer();

    // vkGetDeviceQueue can only retrieve queues created without flags
    MapDeviceQueue(device_info, queueFamilyIndex, queueIndex, 0);

    func(device, queueFamilyIndex, queueIndex, out_pQueue);

    // Add tracking for which VkQueue objects are associated with what queue family and index.
    // This is necessary for the virtual swapchain to determine which command buffer to use when
    // Bliting the images on the Presenting Queue.
    auto queue_info          = reinterpret_cast<VulkanQueueInfo*>(pQueue->GetConsumerData(0));
    queue_info->parent       = device;
    queue_info->family_index = queueFamilyIndex;
    queue_info->queue_index  = queueIndex;
}

void VulkanReplayConsumerBase::OverrideGetDeviceQueue2(PFN_vkGetDeviceQueue2                             func,
                                                       VulkanDeviceInfo*                                 device_info,
                                                       StructPointerDecoder<Decoded_VkDeviceQueueInfo2>* pQueueInfo,
                                                       HandlePointerDecoder<VkQueue>*                    pQueue)
{
    VkDevice                  device        = device_info->handle;
    const VkDeviceQueueInfo2* in_pQueueInfo = pQueueInfo->GetPointer();
    if (!pQueue->IsNull())
    {
        pQueue->SetHandleLength(1);
    }
    VkQueue* out_pQueue = pQueue->GetHandlePointer();

    VkDeviceQueueInfo2 modified_queue_info = *in_pQueueInfo;
    MapDeviceQueue(
        device_info, modified_queue_info.queueFamilyIndex, modified_queue_info.queueIndex, modified_queue_info.flags);

    func(device, &modified_queue_info, out_pQueue);

    // Add tracking for which VkQueue objects are associated with what queue family and index.
    // This is necessary for the virtual swapchain to determine which command buffer to use when
    // Bliting the images on the Presenting Queue.
    auto queue_info          = reinterpret_cast<VulkanQueueInfo*>(pQueue->GetConsumerData(0));
    queue_info->parent       = device;
    queue_info->family_index = modified_queue_info.queueFamilyIndex;
    queue_info->queue_index  = modified_queue_info.queueIndex;
}

void VulkanReplayConsumerBase::OverrideGetPhysicalDeviceProperties(
    PFN_vkGetPhysicalDeviceProperties                         func,
    VulkanPhysicalDeviceInfo*                                 physical_device_info,
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties>* pProperties)
{
    assert((physical_device_info != nullptr) && (pProperties != nullptr) && !pProperties->IsNull() &&
           (pProperties->GetOutputPointer() != nullptr));

    VkPhysicalDevice physical_device   = physical_device_info->handle;
    auto             replay_properties = pProperties->GetOutputPointer();

    func(physical_device, replay_properties);

    // This can be set by ProcessSetDevicePropertiesCommand, but older files will not contain that data.
    SetPhysicalDeviceProperties(physical_device_info, pProperties->GetPointer(), replay_properties);
}

void VulkanReplayConsumerBase::OverrideGetPhysicalDeviceProperties2(
    PFN_vkGetPhysicalDeviceProperties2                         func,
    VulkanPhysicalDeviceInfo*                                  physical_device_info,
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties2>* pProperties)
{
    assert((physical_device_info != nullptr) && (pProperties != nullptr) && !pProperties->IsNull() &&
           (pProperties->GetOutputPointer() != nullptr));

    VkPhysicalDevice physical_device   = physical_device_info->handle;
    auto             replay_properties = pProperties->GetOutputPointer();

    func(physical_device, replay_properties);

    // This can be set by ProcessSetDevicePropertiesCommand, but older files will not contain that data.
    auto capture_properties = pProperties->GetPointer();
    SetPhysicalDeviceProperties2(physical_device_info, capture_properties, replay_properties);
}

void VulkanReplayConsumerBase::OverrideGetPhysicalDeviceMemoryProperties(
    PFN_vkGetPhysicalDeviceMemoryProperties                         func,
    VulkanPhysicalDeviceInfo*                                       physical_device_info,
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties>* pMemoryProperties)
{
    assert((physical_device_info != nullptr) && (pMemoryProperties != nullptr) && !pMemoryProperties->IsNull() &&
           (pMemoryProperties->GetOutputPointer() != nullptr));

    VkPhysicalDevice physical_device   = physical_device_info->handle;
    auto             replay_properties = pMemoryProperties->GetOutputPointer();

    func(physical_device, replay_properties);

    // This can be set by ProcessSetDeviceMemoryPropertiesCommand, but older files will not contain that data.
    SetPhysicalDeviceMemoryProperties(physical_device_info, pMemoryProperties->GetPointer(), replay_properties);
}

void VulkanReplayConsumerBase::OverrideGetPhysicalDeviceMemoryProperties2(
    PFN_vkGetPhysicalDeviceMemoryProperties2                         func,
    VulkanPhysicalDeviceInfo*                                        physical_device_info,
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties2>* pMemoryProperties)
{
    assert((physical_device_info != nullptr) && (pMemoryProperties != nullptr) && !pMemoryProperties->IsNull() &&
           (pMemoryProperties->GetOutputPointer() != nullptr));

    VkPhysicalDevice physical_device   = physical_device_info->handle;
    auto             replay_properties = pMemoryProperties->GetOutputPointer();

    func(physical_device, replay_properties);

    // This can be set by ProcessSetDeviceMemoryPropertiesCommand, but older files will not contain that data.
    auto capture_properties = pMemoryProperties->GetPointer();
    SetPhysicalDeviceMemoryProperties(
        physical_device_info, &capture_properties->memoryProperties, &replay_properties->memoryProperties);
}

VkResult VulkanReplayConsumerBase::OverrideGetPhysicalDeviceSurfaceCapabilitiesKHR(
    PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR           func,
    VkResult                                                original_result,
    VulkanPhysicalDeviceInfo*                               physical_device_info,
    VulkanSurfaceKHRInfo*                                   surface_info,
    StructPointerDecoder<Decoded_VkSurfaceCapabilitiesKHR>* pSurfaceCapabilities)
{
    assert((physical_device_info != nullptr) && (surface_info != nullptr) && (pSurfaceCapabilities != nullptr) &&
           !pSurfaceCapabilities->IsNull() && (pSurfaceCapabilities->GetOutputPointer() != nullptr));

    VkPhysicalDevice physical_device             = physical_device_info->handle;
    VkSurfaceKHR     surface                     = surface_info->handle;
    auto             replay_surface_capabilities = pSurfaceCapabilities->GetOutputPointer();

    VkResult result = func(physical_device, surface, replay_surface_capabilities);
    if (result == VK_SUCCESS)
    {
        surface_info->surface_capabilities[physical_device] = *replay_surface_capabilities;
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideGetPhysicalDeviceSurfaceCapabilities2KHR(
    PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR                 func,
    VkResult                                                       original_result,
    VulkanPhysicalDeviceInfo*                                      physical_device_info,
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR>* pSurfaceInfo,
    StructPointerDecoder<Decoded_VkSurfaceCapabilities2KHR>*       pSurfaceCapabilities)
{
    assert((physical_device_info != nullptr) && (pSurfaceInfo != nullptr) && (!pSurfaceInfo->IsNull()) &&
           (pSurfaceInfo->GetPointer() != nullptr) && (pSurfaceCapabilities != nullptr) &&
           !pSurfaceCapabilities->IsNull() && (pSurfaceCapabilities->GetOutputPointer() != nullptr));

    VkPhysicalDevice physical_device             = physical_device_info->handle;
    auto             replay_surface_info         = pSurfaceInfo->GetPointer();
    auto             replay_surface_capabilities = pSurfaceCapabilities->GetOutputPointer();

    VkResult result = func(physical_device, replay_surface_info, replay_surface_capabilities);
    if (result == VK_SUCCESS)
    {
        auto surface_id                                     = pSurfaceInfo->GetMetaStructPointer()->surface;
        auto surface_info                                   = GetObjectInfoTable().GetVkSurfaceKHRInfo(surface_id);
        surface_info->surface_capabilities[physical_device] = replay_surface_capabilities->surfaceCapabilities;
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideWaitForFences(PFN_vkWaitForFences                  func,
                                                         VkResult                             original_result,
                                                         const VulkanDeviceInfo*              device_info,
                                                         uint32_t                             fenceCount,
                                                         const HandlePointerDecoder<VkFence>* pFences,
                                                         VkBool32                             waitAll,
                                                         uint64_t                             timeout)
{
    assert((device_info != nullptr) && (pFences != nullptr));

    VkResult             result               = VK_SUCCESS;
    VkDevice             device               = device_info->handle;
    uint32_t             modified_fence_count = fenceCount;
    const VkFence*       modified_fences      = nullptr;
    std::vector<VkFence> valid_fences;

    // Check if the call is in a frame range for being skipped (see --skip-get-fence-ranges, --skip-get-fence-status)
    bool           in_skip_range = options_.skip_get_fence_ranges.empty();
    const uint32_t current_frame = application_->GetCurrentFrameNumber() + 1;
    for (const util::UintRange& range : options_.skip_get_fence_ranges)
    {
        if (current_frame >= range.first && current_frame <= range.last)
        {
            in_skip_range = true;
            break;
        }
    }

    if (in_skip_range && options_.skip_get_fence_status == SkipGetFenceStatus::SkipAll)
    {
        return result;
    }

    // Check for fences that need to be removed.
    if (shadow_fences_.empty())
    {
        modified_fences = pFences->GetHandlePointer();
    }
    else
    {
        const format::HandleId* fence_handles = pFences->GetPointer();
        for (size_t i = 0; i < pFences->GetLength(); ++i)
        {
            VulkanFenceInfo* fence_info = object_info_table_->GetVkFenceInfo(fence_handles[i]);
            if (fence_info != nullptr)
            {
                VkFence fence_handle = fence_info->handle;
                if (fence_info->shadow_signaled)
                {
                    // If found, unsignal the fence to represent it being used.
                    fence_info->shadow_signaled = false;
                    shadow_fences_.erase(fence_handle);
                }
                else
                {
                    valid_fences.push_back(fence_handle);
                }
            }
        }

        modified_fence_count = static_cast<uint32_t>(valid_fences.size());
        modified_fences      = valid_fences.data();
    }

    if (original_result == VK_SUCCESS)
    {
        // Ensure that wait for fences waits until the fences have been signaled (or error occurs) by changing the
        // timeout to UINT64_MAX.
        if (modified_fence_count > 0)
        {
            result = func(device, modified_fence_count, modified_fences, waitAll, std::numeric_limits<uint64_t>::max());
        }
    }
    else
    {
        if (in_skip_range && options_.skip_get_fence_status == SkipGetFenceStatus::SkipUnsuccessful)
        {
            return result;
        }

        if (original_result == VK_TIMEOUT)
        {
            // Try to get a timeout result with a 0 timeout.
            result = func(device, modified_fence_count, modified_fences, waitAll, 0);
        }
        else
        {
            result = func(device, modified_fence_count, modified_fences, waitAll, timeout);
        }
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideGetFenceStatus(PFN_vkGetFenceStatus    func,
                                                          VkResult                original_result,
                                                          const VulkanDeviceInfo* device_info,
                                                          const VulkanFenceInfo*  fence_info)
{
    assert((device_info != nullptr) && (fence_info != nullptr));

    VkResult result = VK_SUCCESS;
    VkDevice device = device_info->handle;
    VkFence  fence  = fence_info->handle;

    // Check if the call is in a frame range for being skipped (see --skip-get-fence-ranges, --skip-get-fence-status)
    bool           in_skip_range = options_.skip_get_fence_ranges.empty();
    const uint32_t current_frame = application_->GetCurrentFrameNumber() + 1;
    for (const util::UintRange& range : options_.skip_get_fence_ranges)
    {
        if (current_frame >= range.first && current_frame <= range.last)
        {
            in_skip_range = true;
            break;
        }
    }

    if (in_skip_range &&
        (options_.skip_get_fence_status == SkipGetFenceStatus::SkipAll ||
         (options_.skip_get_fence_status == SkipGetFenceStatus::SkipUnsuccessful && original_result != VK_SUCCESS)))
    {
        return result;
    }

    if (shadow_fences_.find(fence) != shadow_fences_.end())
    {
        return result;
    }

    if (original_result == VK_SUCCESS)
    {
        // Replay is usually faster than the original application, so there is a good chance the fence is still not
        // ready. In this case, we make sure the fence is signaled by waiting for it.
        auto device_table = GetInjectedDeviceCalls(device);
        auto injected     = device_table.Open();
        result            = injected->WaitForFences(device, 1, &fence, VK_TRUE, std::numeric_limits<uint64_t>::max());
        GFXRECON_ASSERT(result == VK_SUCCESS);
    }

    result = func(device, fence);

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideGetEventStatus(PFN_vkGetEventStatus    func,
                                                          VkResult                original_result,
                                                          const VulkanDeviceInfo* device_info,
                                                          const VulkanEventInfo*  event_info)
{
    GFXRECON_ASSERT(device_info != nullptr && event_info != nullptr);

    VkDevice device = device_info->handle;
    VkEvent  event  = event_info->handle;

    VkResult result = func(device, event);

    // A captured VK_EVENT_SET must be reproduced at replay to preserve synchronization.
    // there is no host wait-primitive for events, so we have to poll, but:
    // wait only when VK_EVENT_SET is the event's terminal state -> avoid looping forever.
    if (original_result == VK_EVENT_SET && result == VK_EVENT_RESET && event_info->latched_set)
    {
        auto device_table = GetInjectedDeviceCalls(device);
        auto injected     = device_table.Open();

        while (result == VK_EVENT_RESET)
        {
            std::this_thread::sleep_for(kGetEventStatusPollInterval);
            result = injected->GetEventStatus(device, event);
        }
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideSetEvent(PFN_vkSetEvent          func,
                                                    VkResult                original_result,
                                                    const VulkanDeviceInfo* device_info,
                                                    VulkanEventInfo*        event_info)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);
    GFXRECON_ASSERT(device_info != nullptr && event_info != nullptr);

    event_info->latched_set = true;
    return func(device_info->handle, event_info->handle);
}

VkResult VulkanReplayConsumerBase::OverrideResetEvent(PFN_vkResetEvent        func,
                                                      VkResult                original_result,
                                                      const VulkanDeviceInfo* device_info,
                                                      VulkanEventInfo*        event_info)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);
    GFXRECON_ASSERT(device_info != nullptr && event_info != nullptr);

    event_info->latched_set = false;
    return func(device_info->handle, event_info->handle);
}

void VulkanReplayConsumerBase::OverrideCmdSetEvent(PFN_vkCmdSetEvent        func,
                                                   VulkanCommandBufferInfo* command_buffer_info,
                                                   VulkanEventInfo*         event_info,
                                                   VkPipelineStageFlags     stageMask)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && event_info != nullptr);

    command_buffer_info->recorded_event_ops.emplace_back(event_info->capture_id, true);
    track_event_state_ = true;
    func(command_buffer_info->handle, event_info->handle, stageMask);
}

void VulkanReplayConsumerBase::OverrideCmdResetEvent(PFN_vkCmdResetEvent      func,
                                                     VulkanCommandBufferInfo* command_buffer_info,
                                                     VulkanEventInfo*         event_info,
                                                     VkPipelineStageFlags     stageMask)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && event_info != nullptr);

    command_buffer_info->recorded_event_ops.emplace_back(event_info->capture_id, false);
    track_event_state_ = true;
    func(command_buffer_info->handle, event_info->handle, stageMask);
}

void VulkanReplayConsumerBase::OverrideCmdSetEvent2(PFN_vkCmdSetEvent2                              func,
                                                    VulkanCommandBufferInfo*                        command_buffer_info,
                                                    VulkanEventInfo*                                event_info,
                                                    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && event_info != nullptr && pDependencyInfo != nullptr);

    command_buffer_info->recorded_event_ops.emplace_back(event_info->capture_id, true);
    track_event_state_ = true;
    func(command_buffer_info->handle, event_info->handle, pDependencyInfo->GetPointer());
}

void VulkanReplayConsumerBase::OverrideCmdResetEvent2(PFN_vkCmdResetEvent2     func,
                                                      VulkanCommandBufferInfo* command_buffer_info,
                                                      VulkanEventInfo*         event_info,
                                                      VkPipelineStageFlags2    stageMask)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && event_info != nullptr);

    command_buffer_info->recorded_event_ops.emplace_back(event_info->capture_id, false);
    track_event_state_ = true;
    func(command_buffer_info->handle, event_info->handle, stageMask);
}

void VulkanReplayConsumerBase::ApplyRecordedEventOps(const VulkanCommandBufferInfo* command_buffer_info)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);

    for (const auto& [event_id, is_set] : command_buffer_info->recorded_event_ops)
    {
        if (auto* event_info = GetObjectInfoTable().GetVkEventInfo(event_id))
        {
            event_info->latched_set = is_set;
        }
    }
}

static void SetLatchedQueryAvailability(VulkanQueryPoolInfo* query_pool_info,
                                        uint32_t             first_query,
                                        uint32_t             query_count,
                                        bool                 available)
{
    GFXRECON_ASSERT(query_pool_info != nullptr);

    auto& latched = query_pool_info->latched_query_available;
    if (latched.size() < first_query + query_count)
    {
        latched.resize(first_query + query_count, false);
    }
    std::fill_n(latched.begin() + first_query, query_count, available);
}

void VulkanReplayConsumerBase::ApplyRecordedQueryOps(const VulkanCommandBufferInfo* command_buffer_info)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);

    for (const auto& op : command_buffer_info->recorded_query_ops)
    {
        if (auto* query_pool_info = GetObjectInfoTable().GetVkQueryPoolInfo(op.pool_id))
        {
            SetLatchedQueryAvailability(query_pool_info, op.first_query, op.query_count, op.available);
        }
    }
}

VkResult VulkanReplayConsumerBase::OverrideGetQueryPoolResults(PFN_vkGetQueryPoolResults  func,
                                                               VkResult                   original_result,
                                                               const VulkanDeviceInfo*    device_info,
                                                               const VulkanQueryPoolInfo* query_pool_info,
                                                               uint32_t                   firstQuery,
                                                               uint32_t                   queryCount,
                                                               size_t                     dataSize,
                                                               PointerDecoder<uint8_t>*   pData,
                                                               VkDeviceSize               stride,
                                                               VkQueryResultFlags         flags)
{
    GFXRECON_ASSERT(device_info != nullptr && query_pool_info != nullptr && pData != nullptr &&
                    pData->GetOutputPointer() != nullptr);

    VkDevice    device     = device_info->handle;
    VkQueryPool query_pool = query_pool_info->handle;

    // A captured VK_SUCCESS must be reproduced at replay to preserve synchronization, but:
    // wait only when the replayed stream makes all requested queries available -> avoid blocking forever.
    // e.g. trim state-setup cannot restore all query-types and resets the remainder.
    const auto& latched = query_pool_info->latched_query_available;
    const bool  range_available =
        firstQuery + queryCount <= latched.size() && std::all_of(latched.begin() + firstQuery,
                                                                 latched.begin() + firstQuery + queryCount,
                                                                 [](bool available) { return available; });

    if (range_available)
    {
        if (original_result == VK_SUCCESS)
        {
            flags |= VK_QUERY_RESULT_WAIT_BIT;
        }
    }
    else if (flags & VK_QUERY_RESULT_WAIT_BIT)
    {
        // an app-supplied wait the stream cannot satisfy would hang -> strip it, CheckResult warns on mismatch
        flags &= ~VK_QUERY_RESULT_WAIT_BIT;
    }

    const VkResult result =
        func(device, query_pool, firstQuery, queryCount, dataSize, pData->GetOutputPointer(), stride, flags);

    if (result == VK_SUCCESS)
    {
        auto& address_replacer = GetDeviceAddressReplacer(device_info);
        address_replacer.ProcessGetQueryPoolResults(
            device, query_pool, firstQuery, queryCount, dataSize, pData->GetOutputPointer(), stride, flags);
    }
    return result;
}

void VulkanReplayConsumerBase::OverrideCmdEndQuery(PFN_vkCmdEndQuery        func,
                                                   VulkanCommandBufferInfo* command_buffer_info,
                                                   VulkanQueryPoolInfo*     query_pool_info,
                                                   uint32_t                 query)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && query_pool_info != nullptr);

    command_buffer_info->recorded_query_ops.push_back({ query_pool_info->capture_id, query, 1, true });
    track_query_state_ = true;
    func(command_buffer_info->handle, query_pool_info->handle, query);
}

void VulkanReplayConsumerBase::OverrideCmdEndQueryIndexedEXT(PFN_vkCmdEndQueryIndexedEXT func,
                                                             VulkanCommandBufferInfo*    command_buffer_info,
                                                             VulkanQueryPoolInfo*        query_pool_info,
                                                             uint32_t                    query,
                                                             uint32_t                    index)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && query_pool_info != nullptr);

    command_buffer_info->recorded_query_ops.push_back({ query_pool_info->capture_id, query, 1, true });
    track_query_state_ = true;
    func(command_buffer_info->handle, query_pool_info->handle, query, index);
}

void VulkanReplayConsumerBase::OverrideCmdWriteTimestamp(PFN_vkCmdWriteTimestamp  func,
                                                         VulkanCommandBufferInfo* command_buffer_info,
                                                         VkPipelineStageFlagBits  pipelineStage,
                                                         VulkanQueryPoolInfo*     query_pool_info,
                                                         uint32_t                 query)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && query_pool_info != nullptr);

    command_buffer_info->recorded_query_ops.push_back({ query_pool_info->capture_id, query, 1, true });
    track_query_state_ = true;
    func(command_buffer_info->handle, pipelineStage, query_pool_info->handle, query);
}

void VulkanReplayConsumerBase::OverrideCmdWriteTimestamp2(PFN_vkCmdWriteTimestamp2 func,
                                                          VulkanCommandBufferInfo* command_buffer_info,
                                                          VkPipelineStageFlags2    stage,
                                                          VulkanQueryPoolInfo*     query_pool_info,
                                                          uint32_t                 query)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && query_pool_info != nullptr);

    command_buffer_info->recorded_query_ops.push_back({ query_pool_info->capture_id, query, 1, true });
    track_query_state_ = true;
    func(command_buffer_info->handle, stage, query_pool_info->handle, query);
}

void VulkanReplayConsumerBase::OverrideCmdResetQueryPool(PFN_vkCmdResetQueryPool  func,
                                                         VulkanCommandBufferInfo* command_buffer_info,
                                                         VulkanQueryPoolInfo*     query_pool_info,
                                                         uint32_t                 firstQuery,
                                                         uint32_t                 queryCount)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && query_pool_info != nullptr);

    command_buffer_info->recorded_query_ops.push_back({ query_pool_info->capture_id, firstQuery, queryCount, false });
    track_query_state_ = true;
    func(command_buffer_info->handle, query_pool_info->handle, firstQuery, queryCount);
}

void VulkanReplayConsumerBase::OverrideResetQueryPool(PFN_vkResetQueryPool    func,
                                                      const VulkanDeviceInfo* device_info,
                                                      VulkanQueryPoolInfo*    query_pool_info,
                                                      uint32_t                firstQuery,
                                                      uint32_t                queryCount)
{
    GFXRECON_ASSERT(device_info != nullptr && query_pool_info != nullptr);

    SetLatchedQueryAvailability(query_pool_info, firstQuery, queryCount, false);
    func(device_info->handle, query_pool_info->handle, firstQuery, queryCount);
}

static void WaitAndEmitEvents(plugin::ReplayEventSink& event_sink, std::chrono::milliseconds duration)
{
    event_sink.WaitBegin(static_cast<uint32_t>(duration.count()));
    std::this_thread::sleep_for(duration);
    event_sink.WaitEnd();
}

void VulkanReplayConsumerBase::MaybeWaitBeforeFirstSubmit()
{
    std::call_once(wait_before_first_submit_flag_, [this]() {
        if (options_.wait_before_first_submit > 0)
        {
            auto current_time = std::chrono::high_resolution_clock::now();
            auto time_elapsed_ms =
                std::chrono::duration_cast<std::chrono::milliseconds>(current_time - options_.start_time);
            auto wait_before_first_submit_ms = std::chrono::milliseconds(options_.wait_before_first_submit);
            if (time_elapsed_ms < wait_before_first_submit_ms)
            {
                auto time_to_wait = wait_before_first_submit_ms - time_elapsed_ms;
                GFXRECON_LOG_INFO("Waiting %lld ms before first queue submit.",
                                  static_cast<long long>(time_to_wait.count()));
                WaitAndEmitEvents(*application_->GetReplayEventSink(), time_to_wait);
            }
        }
    });
}

void VulkanReplayConsumerBase::MaybeWaitBeforeFrame()
{
    if (options_.wait_before_frame > 0)
    {
        GFXRECON_LOG_INFO("Waiting %u ms before starting to replay the frame.", options_.wait_before_frame);
        WaitAndEmitEvents(*application_->GetReplayEventSink(), std::chrono::milliseconds(options_.wait_before_frame));
    }
}

VkResult VulkanReplayConsumerBase::OverrideQueueSubmit(PFN_vkQueueSubmit                           func,
                                                       uint64_t                                    index,
                                                       VkResult                                    original_result,
                                                       const VulkanQueueInfo*                      queue_info,
                                                       uint32_t                                    submitCount,
                                                       StructPointerDecoder<Decoded_VkSubmitInfo>* pSubmits,
                                                       const VulkanFenceInfo*                      fence_info)
{
    MaybeWaitBeforeFirstSubmit();
    if (!fps_info_->IsFirstSubmitDone())
    {
        MaybeWaitBeforeFrame();
    }

    GFXRECON_ASSERT((queue_info != nullptr) && (pSubmits != nullptr));

    VkResult result = VK_SUCCESS;
    GFXRECON_ASSERT(submitCount == 0 || pSubmits->GetPointer() != nullptr);

    std::span<VkSubmitInfo> current_submits_span = pSubmits->GetSpan();
    GFXRECON_ASSERT(current_submits_span.size() == submitCount);

    auto submit_info_data = pSubmits->GetMetaStructPointer();

    VkFence fence = VK_NULL_HANDLE;
    if (fence_info != nullptr)
    {
        fence = fence_info->handle;
    }

    auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(queue_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);
    allocator->ClearStagingResources();

    if (options_.idle_before_submit)
    {
        auto device_table = GetInjectedDeviceCalls(device_info->handle);
        auto injected     = device_table.Open();
        injected->DeviceWaitIdle(device_info->handle);
    }

    VulkanSubmitJobPlan plan;

    if (options_.isolate_render_passes)
    {
        auto& command_splitter = GetDeviceCommandBufferUtil(device_info);
        plan.Push(0,
                  [&command_splitter, &current_submits_span, queue_info](
                      const std::span<graphics::VulkanSemaphore> wait_semaphores) {
                      return command_splitter.SubmitPreviouslySplitCommandBuffers(
                          queue_info, current_submits_span, wait_semaphores);
                  });
    }

    if (options_.frame_warm_up_load != 0 && !fps_info_->IsFirstSubmitDone())
    {
        auto& frame_warm_up = GetDeviceFrameWarmUp(device_info);
        plan.Push(0, [&frame_warm_up](const std::span<graphics::VulkanSemaphore> wait_semaphores) {
            return frame_warm_up.WarmUp(wait_semaphores);
        });
    }

    if (UseAddressReplacement(device_info) && submit_info_data != nullptr)
    {
        const auto& address_tracker  = GetDeviceAddressTracker(device_info);
        auto&       address_replacer = GetDeviceAddressReplacer(device_info);

        for (uint32_t submit_index = 0; submit_index < submitCount; submit_index++)
        {
            auto [addresses_to_replace, cmd_buf_info] =
                address_replacer.ResolveBufferAddresses(submit_info_data[submit_index], address_tracker);

            if (!addresses_to_replace.empty())
            {
                plan.Push(submit_index,
                          [&address_replacer, cmd_buf_info, addresses_to_replace, &address_tracker](
                              const std::span<graphics::VulkanSemaphore> wait_semaphores) {
                              std::vector<VkDeviceAddress> addresses = std::move(addresses_to_replace);
                              return address_replacer.UpdateBufferAddresses(
                                  cmd_buf_info, addresses, address_tracker, wait_semaphores);
                          });
            }
        }
    }

    VulkanSubmitJobExecution execution = GetDeviceSubmitJobExecutor(device_info).CreateExecution();
    execution.InjectBefore(std::move(plan), current_submits_span);

    if (options_.serialize_queue_submissions)
    {
        execution.SerializeExecution(current_submits_span);
    }

    uint64_t submit_index = application_->GetReplayEventSink()->QueueSubmitBegin(queue_info->capture_id);

    // Check for semaphores to remove from the current submission list, mapping the pSubmits array index to the
    // removed semaphores.
    std::unordered_map<uint32_t, SemaphoreFilter> altered_submits;

    // Only attempt to filter imported semaphores if we know at least one has been imported.
    // If rendering is restricted to a specific surface, shadow semaphore and forward progress state will need to be
    // tracked.
    if (have_imported_semaphores_ || options_.surface_index != -1)
    {
        if (submit_info_data != nullptr)
        {
            for (uint32_t i = 0; i < submitCount; i++)
            {
                SemaphoreFilter removed_semaphores;

                GetImportedSemaphores(submit_info_data[i].pWaitSemaphores, &removed_semaphores.waits);
                GetShadowSemaphores(submit_info_data[i].pWaitSemaphores, &removed_semaphores.waits);

                // If rendering is restricted to a specific surface, need to track forward progress for semaphores that
                // have been submitted with a null-swapchain.
                TrackSemaphoreForwardProgress(submit_info_data[i].pWaitSemaphores, removed_semaphores.waits);

                // Remove non-forward progress of signal semaphores.
                GetNonForwardProgress(submit_info_data[i].pSignalSemaphores, &removed_semaphores.signals);

                if (!removed_semaphores.waits.empty() || !removed_semaphores.signals.empty())
                {
                    altered_submits.emplace(i, std::move(removed_semaphores));
                }
            }
        }
    }

    std::vector<VkSubmitInfo> modified_submit_infos;

    std::unordered_map<const VkSubmitInfo*, std::vector<VkSemaphore>> per_submit_wait_semaphores;
    std::unordered_map<const VkSubmitInfo*, std::vector<VkSemaphore>> per_submit_signal_semaphores;

    if (!altered_submits.empty())
    {
        // Make shallow copies of the VkSubmit info structures and change pWaitSemaphores to reference a copy of the
        // original semaphore array with the removed semaphores omitted.
        modified_submit_infos = std::vector<VkSubmitInfo>(current_submits_span.begin(), current_submits_span.end());

        for (const auto& submit_iter : altered_submits)
        {
            // Shallow copy with filtered copy of pWaitSemaphores for submission info with removed semaphores.
            VkSubmitInfo&          modified_submit_info = modified_submit_infos[submit_iter.first];
            const SemaphoreFilter& removed_semaphores   = submit_iter.second;

            std::vector<VkSemaphore>& wait_semaphores   = per_submit_wait_semaphores[&modified_submit_info];
            std::vector<VkSemaphore>& signal_semaphores = per_submit_signal_semaphores[&modified_submit_info];

            for (uint32_t i = 0; i < modified_submit_info.waitSemaphoreCount; ++i)
            {
                VkSemaphore semaphore = modified_submit_info.pWaitSemaphores[i];

                // Omit the removed semaphore from the current submission.
                if (!removed_semaphores.waits.contains(semaphore))
                {
                    wait_semaphores.push_back(semaphore);
                }
            }

            for (uint32_t i = 0; i < modified_submit_info.signalSemaphoreCount; ++i)
            {
                VkSemaphore semaphore = modified_submit_info.pSignalSemaphores[i];

                // Omit the removed semaphore from the current submission.
                if (!removed_semaphores.signals.contains(semaphore))
                {
                    signal_semaphores.push_back(semaphore);
                }
            }

            modified_submit_info.waitSemaphoreCount   = static_cast<uint32_t>(wait_semaphores.size());
            modified_submit_info.pWaitSemaphores      = wait_semaphores.data();
            modified_submit_info.signalSemaphoreCount = static_cast<uint32_t>(signal_semaphores.size());
            modified_submit_info.pSignalSemaphores    = signal_semaphores.data();
        }

        // Update current submits span to reference modified submit info vector.
        current_submits_span = std::span(modified_submit_infos.data(), modified_submit_infos.size());
    }

    if (options_.dumping_resources && resource_dumper_->MustDumpQueueSubmitIndex(index))
    {
        resource_dumper_->QueueSubmit(
            current_submits_span, GetInjectedDeviceCalls(queue_info->handle), queue_info, fence, index);
    }
    else
    {
        result = func(
            queue_info->handle, static_cast<uint32_t>(current_submits_span.size()), current_submits_span.data(), fence);
    }

    // update terminal event-state / query-availability for the submitted command-buffers
    if ((track_event_state_ || track_query_state_) && submit_info_data != nullptr)
    {
        for (uint32_t i = 0; i < submitCount; ++i)
        {
            const auto command_buffer_ids = submit_info_data[i].pCommandBuffers.GetPointer();
            for (size_t j = 0; j < submit_info_data[i].pCommandBuffers.GetLength(); ++j)
            {
                if (auto* cmd_buffer_info = GetObjectInfoTable().GetVkCommandBufferInfo(command_buffer_ids[j]))
                {
                    ApplyRecordedEventOps(cmd_buffer_info);
                    ApplyRecordedQueryOps(cmd_buffer_info);
                }
            }
        }
    }

    // The result to report to the event sink might be different from the
    // result of the actual QueueSubmit call if synchronization is enabled.
    VkResult                              event_result      = result;
    GfxrReplayQueueSubmitCompletionSource completion_source = GFXR_REPLAY_QUEUE_SUBMIT_COMPLETION_SOURCE_SUBMIT_RETURN;

    if ((options_.sync_queue_submissions) && (result == VK_SUCCESS))
    {
        auto device_table = GetInjectedDeviceCalls(queue_info->handle);
        auto injected     = device_table.Open();
        event_result      = injected->QueueWaitIdle(queue_info->handle);
        completion_source = GFXR_REPLAY_QUEUE_SUBMIT_COMPLETION_SOURCE_QUEUE_IDLE;
    }

    // Update layout on the image infos.
    if ((result == VK_SUCCESS) && (submit_info_data != nullptr))
    {
        for (auto submit : pSubmits->GetMetaStructSpan())
        {
            for (auto command_buffer : submit.pCommandBuffers.GetSpan())
            {
                PropagateImageLayouts(GetObjectInfoTable().GetVkCommandBufferInfo(command_buffer));
            }
        }
    }

    if (screenshot_controller_ != nullptr)
    {
        for (uint32_t i = 0; i < submitCount; ++i)
        {
            if (submit_info_data != nullptr)
            {
                if (CheckPNextChainForFrameBoundary(object_info_table_->GetVkDeviceInfo(queue_info->parent_id),
                                                    submit_info_data[i].pNext,
                                                    "vkQueueSubmit",
                                                    queue_info,
                                                    original_result,
                                                    result))
                {
                    break;
                }

                size_t     command_buffer_count = submit_info_data[i].pCommandBuffers.GetLength();
                const auto command_buffer_ids   = submit_info_data[i].pCommandBuffers.GetPointer();
                for (uint32_t j = 0; j < command_buffer_count; ++j)
                {
                    auto command_buffer_info = GetObjectInfoTable().GetVkCommandBufferInfo(command_buffer_ids[j]);

                    // Check whether any of the submitted command lists buffers are frame boundaries.
                    if (CheckCommandBufferInfoForFrameBoundary(
                            command_buffer_info, "vkQueueSubmit", queue_info, original_result, result))
                    {
                        break;
                    }
                }
            }
        }
    }

    fps_info_->SetFirstSubmitDone(true);

    application_->GetReplayEventSink()->QueueSubmitEnd(
        submit_index, queue_info->capture_id, event_result, completion_source);

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideQueueSubmit2(PFN_vkQueueSubmit2                           func,
                                                        uint64_t                                     index,
                                                        VkResult                                     original_result,
                                                        const VulkanQueueInfo*                       queue_info,
                                                        uint32_t                                     submitCount,
                                                        StructPointerDecoder<Decoded_VkSubmitInfo2>* pSubmits,
                                                        const VulkanFenceInfo*                       fence_info)
{
    MaybeWaitBeforeFirstSubmit();
    if (!fps_info_->IsFirstSubmitDone())
    {
        MaybeWaitBeforeFrame();
    }

    GFXRECON_ASSERT((queue_info != nullptr) && (pSubmits != nullptr));

    VkResult result = VK_SUCCESS;
    GFXRECON_ASSERT(submitCount == 0 || pSubmits->GetPointer() != nullptr);

    std::span<VkSubmitInfo2> current_submits_span = pSubmits->GetSpan();
    GFXRECON_ASSERT(current_submits_span.size() == submitCount);

    auto submit_info_data = pSubmits->GetMetaStructPointer();

    VkFence fence = VK_NULL_HANDLE;
    if (fence_info != nullptr)
    {
        fence = fence_info->handle;
    }

    auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(queue_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);
    allocator->ClearStagingResources();

    if (options_.idle_before_submit)
    {
        auto device_table = GetInjectedDeviceCalls(device_info->handle);
        auto injected     = device_table.Open();
        injected->DeviceWaitIdle(device_info->handle);
    }

    VulkanSubmitJobPlan plan;

    if (options_.isolate_render_passes)
    {
        auto& command_splitter = GetDeviceCommandBufferUtil(device_info);
        plan.Push(0,
                  [&command_splitter, &current_submits_span, queue_info](
                      const std::span<graphics::VulkanSemaphore> wait_semaphores) {
                      return command_splitter.SubmitPreviouslySplitCommandBuffers(
                          queue_info, current_submits_span, wait_semaphores);
                  });
    }

    if (options_.frame_warm_up_load != 0 && !fps_info_->IsFirstSubmitDone())
    {
        auto& frame_warm_up = GetDeviceFrameWarmUp(device_info);
        plan.Push(0, [&frame_warm_up](const std::span<graphics::VulkanSemaphore> wait_semaphores) {
            return frame_warm_up.WarmUp(wait_semaphores);
        });
    }

    if (UseAddressReplacement(device_info) && submit_info_data != nullptr)
    {
        const auto& address_tracker  = GetDeviceAddressTracker(device_info);
        auto&       address_replacer = GetDeviceAddressReplacer(device_info);

        for (uint32_t submit_index = 0; submit_index < submitCount; submit_index++)
        {
            auto [addresses_to_replace, cmd_buf_info] =
                address_replacer.ResolveBufferAddresses(submit_info_data[submit_index], address_tracker);

            if (!addresses_to_replace.empty())
            {
                plan.Push(submit_index,
                          [&address_replacer, cmd_buf_info, addresses_to_replace, &address_tracker](
                              const std::span<graphics::VulkanSemaphore> wait_semaphores) {
                              std::vector<VkDeviceAddress> addresses = std::move(addresses_to_replace);
                              return address_replacer.UpdateBufferAddresses(
                                  cmd_buf_info, addresses, address_tracker, wait_semaphores);
                          });
            }
        }
    }

    VulkanSubmitJobExecution execution = GetDeviceSubmitJobExecutor(device_info).CreateExecution();
    execution.InjectBefore(std::move(plan), current_submits_span);

    if (options_.serialize_queue_submissions)
    {
        execution.SerializeExecution(current_submits_span);
    }

    uint64_t submit_index = application_->GetReplayEventSink()->QueueSubmitBegin(queue_info->capture_id);

    // Check for semaphores to remove from the current submission list, mapping the pSubmits array index to the
    // removed semaphores.
    std::unordered_map<uint32_t, SemaphoreFilter> altered_submits;

    // Only attempt to filter imported semaphores if we know at least one has been imported.
    // If rendering is restricted to a specific surface, shadow semaphore and forward progress state will need to be
    // tracked.
    if (have_imported_semaphores_ || options_.surface_index != -1)
    {
        if (submit_info_data != nullptr)
        {
            for (uint32_t i = 0; i < submitCount; i++)
            {
                SemaphoreFilter removed_semaphores;

                GetImportedSemaphores(submit_info_data[i].pWaitSemaphoreInfos, &removed_semaphores.waits);
                GetShadowSemaphores(submit_info_data[i].pWaitSemaphoreInfos, &removed_semaphores.waits);

                // If rendering is restricted to a specific surface, need to track forward progress for semaphores that
                // have been submitted with a null-swapchain.
                TrackSemaphoreForwardProgress(submit_info_data[i].pWaitSemaphoreInfos, removed_semaphores.waits);

                // Remove non-forward progress of signal semaphores.
                GetNonForwardProgress(submit_info_data[i].pSignalSemaphoreInfos, &removed_semaphores.signals);

                if (!removed_semaphores.waits.empty() || !removed_semaphores.signals.empty())
                {
                    altered_submits.emplace(i, std::move(removed_semaphores));
                }
            }
        }
    }

    std::vector<VkSubmitInfo2> modified_submit_infos;

    std::unordered_map<const VkSubmitInfo2*, std::vector<VkSemaphoreSubmitInfo>> per_submit_wait_semaphore_infos;
    std::unordered_map<const VkSubmitInfo2*, std::vector<VkSemaphoreSubmitInfo>> per_submit_signal_semaphore_infos;

    if (!altered_submits.empty())
    {
        // Make shallow copies of the VkSubmit info structures and change pWaitSemaphores to reference a copy of the
        // original semaphore array with the removed semaphores omitted.
        modified_submit_infos = std::vector<VkSubmitInfo2>(current_submits_span.begin(), current_submits_span.end());

        for (const auto& submit_iter : altered_submits)
        {
            // Shallow copy with filtered copy of pWaitSemaphores for submission info with removed semaphores.
            VkSubmitInfo2&         modified_submit_info = modified_submit_infos[submit_iter.first];
            const SemaphoreFilter& removed_semaphores   = submit_iter.second;

            std::vector<VkSemaphoreSubmitInfo>& wait_semaphore_infos =
                per_submit_wait_semaphore_infos[&modified_submit_info];
            std::vector<VkSemaphoreSubmitInfo>& signal_semaphore_infos =
                per_submit_signal_semaphore_infos[&modified_submit_info];

            for (uint32_t i = 0; i < modified_submit_info.waitSemaphoreInfoCount; ++i)
            {
                const VkSemaphoreSubmitInfo& info = modified_submit_info.pWaitSemaphoreInfos[i];

                // Omit the removed semaphore from the current submission.
                if (!removed_semaphores.waits.contains(info.semaphore))
                {
                    wait_semaphore_infos.push_back(info);
                }
            }

            for (uint32_t i = 0; i < modified_submit_info.signalSemaphoreInfoCount; ++i)
            {
                const VkSemaphoreSubmitInfo& info = modified_submit_info.pSignalSemaphoreInfos[i];

                // Omit the removed semaphore from the current submission.
                if (!removed_semaphores.signals.contains(info.semaphore))
                {
                    signal_semaphore_infos.push_back(info);
                }
            }

            modified_submit_info.waitSemaphoreInfoCount   = static_cast<uint32_t>(wait_semaphore_infos.size());
            modified_submit_info.pWaitSemaphoreInfos      = wait_semaphore_infos.data();
            modified_submit_info.signalSemaphoreInfoCount = static_cast<uint32_t>(signal_semaphore_infos.size());
            modified_submit_info.pSignalSemaphoreInfos    = signal_semaphore_infos.data();
        }

        current_submits_span = std::span(modified_submit_infos.data(), modified_submit_infos.size());
    }

    if (options_.dumping_resources && resource_dumper_->MustDumpQueueSubmitIndex(index))
    {
        resource_dumper_->QueueSubmit2(
            current_submits_span, GetInjectedDeviceCalls(queue_info->handle), queue_info, fence, index);
    }
    else
    {
        result = func(
            queue_info->handle, static_cast<uint32_t>(current_submits_span.size()), current_submits_span.data(), fence);
    }

    // update terminal event-state / query-availability for the submitted command-buffers
    if ((track_event_state_ || track_query_state_) && submit_info_data != nullptr)
    {
        for (uint32_t i = 0; i < submitCount; ++i)
        {
            const auto command_buffer_infos = submit_info_data[i].pCommandBufferInfos->GetMetaStructPointer();
            for (size_t j = 0; j < submit_info_data[i].pCommandBufferInfos->GetLength(); ++j)
            {
                if (auto* cmd_buffer_info =
                        GetObjectInfoTable().GetVkCommandBufferInfo(command_buffer_infos[j].commandBuffer))
                {
                    ApplyRecordedEventOps(cmd_buffer_info);
                    ApplyRecordedQueryOps(cmd_buffer_info);
                }
            }
        }
    }

    // The result to report to the event sink might be different from the
    // result of the actual QueueSubmit call if synchronization is enabled.
    VkResult                              event_result      = result;
    GfxrReplayQueueSubmitCompletionSource completion_source = GFXR_REPLAY_QUEUE_SUBMIT_COMPLETION_SOURCE_SUBMIT_RETURN;

    if ((options_.sync_queue_submissions) && (result == VK_SUCCESS))
    {
        auto device_table = GetInjectedDeviceCalls(queue_info->handle);
        auto injected     = device_table.Open();
        event_result      = injected->QueueWaitIdle(queue_info->handle);
        completion_source = GFXR_REPLAY_QUEUE_SUBMIT_COMPLETION_SOURCE_QUEUE_IDLE;
    }

    // Update layout on the image infos.
    if ((result == VK_SUCCESS) && (submit_info_data != nullptr))
    {
        for (const auto& submit : pSubmits->GetMetaStructSpan())
        {
            if (submit.pCommandBufferInfos == nullptr)
            {
                continue;
            }

            for (const auto& command_buffer_info : submit.pCommandBufferInfos->GetMetaStructSpan())
            {
                PropagateImageLayouts(GetObjectInfoTable().GetVkCommandBufferInfo(command_buffer_info.commandBuffer));
            }
        }
    }

    // Check whether any of the submitted command buffers are frame boundaries.
    if (screenshot_controller_ != nullptr)
    {
        for (uint32_t i = 0; i < submitCount; ++i)
        {
            if (submit_info_data != nullptr)
            {
                if (CheckPNextChainForFrameBoundary(object_info_table_->GetVkDeviceInfo(queue_info->parent_id),
                                                    submit_info_data[i].pNext,
                                                    "vkQueueSubmit2",
                                                    queue_info,
                                                    original_result,
                                                    result))
                {
                    break;
                }

                size_t     command_buffer_count = submit_info_data[i].pCommandBufferInfos->GetLength();
                const auto command_buffer_infos = submit_info_data[i].pCommandBufferInfos->GetMetaStructPointer();
                for (uint32_t j = 0; j < command_buffer_count; ++j)
                {
                    auto command_buffer_info =
                        GetObjectInfoTable().GetVkCommandBufferInfo(command_buffer_infos[j].commandBuffer);
                    if (CheckCommandBufferInfoForFrameBoundary(
                            command_buffer_info, "vkQueueSubmit2", queue_info, original_result, result))
                    {
                        break;
                    }
                }
            }
        }
    }

    fps_info_->SetFirstSubmitDone(true);

    application_->GetReplayEventSink()->QueueSubmitEnd(
        submit_index, queue_info->capture_id, event_result, completion_source);

    return result;
}

VkResult
VulkanReplayConsumerBase::OverrideQueueBindSparse(PFN_vkQueueBindSparse                                 func,
                                                  VkResult                                              original_result,
                                                  const VulkanQueueInfo*                                queue_info,
                                                  uint32_t                                              bindInfoCount,
                                                  const StructPointerDecoder<Decoded_VkBindSparseInfo>* pBindInfo,
                                                  const VulkanFenceInfo*                                fence_info)
{
    assert((queue_info != nullptr) && (pBindInfo != nullptr) && !pBindInfo->IsNull());

    auto        result          = VK_SUCCESS;
    const auto* meta_bind_infos = pBindInfo->GetMetaStructPointer();
    const auto* bind_infos      = pBindInfo->GetPointer();
    VkFence     fence           = VK_NULL_HANDLE;

    if (fence_info != nullptr)
    {
        fence = fence_info->handle;
    }

    auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(queue_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);
    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    std::vector<VulkanBufferInfo*>                     buf_infos;
    std::vector<const VulkanDeviceMemoryInfo*>         buf_mem_infos;
    std::vector<VulkanResourceAllocator::ResourceData> allocator_buf_datas;
    std::vector<VulkanResourceAllocator::MemoryData>   allocator_buf_mem_datas;
    std::vector<VkMemoryPropertyFlags>                 buf_mem_prop_flags;

    std::vector<VulkanImageInfo*>                      img_op_infos;
    std::vector<const VulkanDeviceMemoryInfo*>         img_op_mem_infos;
    std::vector<VulkanResourceAllocator::ResourceData> allocator_img_op_datas;
    std::vector<VulkanResourceAllocator::MemoryData>   allocator_img_op_mem_datas;
    std::vector<VkMemoryPropertyFlags>                 img_op_mem_prop_flags;

    std::vector<VulkanImageInfo*>                      img_infos;
    std::vector<const VulkanDeviceMemoryInfo*>         img_mem_infos;
    std::vector<VulkanResourceAllocator::ResourceData> allocator_img_datas;
    std::vector<VulkanResourceAllocator::MemoryData>   allocator_img_mem_datas;
    std::vector<VkMemoryPropertyFlags>                 img_mem_prop_flags;

    for (uint32_t i = 0; i < bindInfoCount; ++i)
    {
        const auto* meta_bind_info = &meta_bind_infos[i];

        const auto  buf_len   = meta_bind_info->pBufferBinds->GetLength();
        const auto* meta_bufs = meta_bind_info->pBufferBinds->GetMetaStructPointer();

        for (uint32_t buf_i = 0; buf_i < buf_len; ++buf_i)
        {
            auto buf_info = object_info_table_->GetVkBufferInfo(meta_bufs[buf_i].buffer);
            buf_infos.push_back(buf_info);

            if (buf_info != nullptr)
            {
                allocator_buf_datas.push_back(buf_info->allocator_data);
            }
            else
            {
                allocator_buf_datas.push_back(0);
            }

            const auto  mem_len   = meta_bufs[buf_i].pBinds->GetLength();
            const auto* meta_mems = meta_bufs[buf_i].pBinds->GetMetaStructPointer();

            for (uint32_t mem_i = 0; mem_i < mem_len; ++mem_i)
            {
                auto mem_info = object_info_table_->GetVkDeviceMemoryInfo(meta_mems[mem_i].memory);
                buf_mem_infos.push_back(mem_info);

                if (mem_info != nullptr)
                {
                    allocator_buf_mem_datas.push_back(mem_info->allocator_data);
                }
                else
                {
                    allocator_buf_mem_datas.push_back(0);
                }
            }
        }

        auto        img_op_len   = meta_bind_info->pImageOpaqueBinds->GetLength();
        const auto* meta_img_ops = meta_bind_info->pImageOpaqueBinds->GetMetaStructPointer();

        for (uint32_t img_op_i = 0; img_op_i < img_op_len; ++img_op_i)
        {
            auto img_info = object_info_table_->GetVkImageInfo(meta_img_ops[img_op_i].image);
            img_op_infos.push_back(img_info);

            if (img_info != nullptr)
            {
                allocator_img_op_datas.push_back(img_info->allocator_data);
            }
            else
            {
                allocator_img_op_datas.push_back(0);
            }

            const auto  mem_len   = meta_img_ops[img_op_i].pBinds->GetLength();
            const auto* meta_mems = meta_img_ops[img_op_i].pBinds->GetMetaStructPointer();

            for (uint32_t mem_i = 0; mem_i < mem_len; ++mem_i)
            {
                auto mem_info = object_info_table_->GetVkDeviceMemoryInfo(meta_mems[mem_i].memory);
                img_op_mem_infos.push_back(mem_info);

                if (mem_info != nullptr)
                {
                    allocator_img_op_mem_datas.push_back(mem_info->allocator_data);
                }
                else
                {
                    allocator_img_op_mem_datas.push_back(0);
                }
            }
        }

        auto        img_len   = meta_bind_info->pImageBinds->GetLength();
        const auto* meta_imgs = meta_bind_info->pImageBinds->GetMetaStructPointer();

        for (uint32_t img_i = 0; img_i < img_len; ++img_i)
        {
            auto img_info = object_info_table_->GetVkImageInfo(meta_imgs[img_i].image);
            img_infos.push_back(img_info);

            if (img_info != nullptr)
            {
                allocator_img_datas.push_back(img_info->allocator_data);
            }
            else
            {
                allocator_img_datas.push_back(0);
            }

            const auto  mem_len   = meta_imgs[img_i].pBinds->GetLength();
            const auto* meta_mems = meta_imgs[img_i].pBinds->GetMetaStructPointer();

            for (uint32_t mem_i = 0; mem_i < mem_len; ++mem_i)
            {
                auto mem_info = object_info_table_->GetVkDeviceMemoryInfo(meta_mems[mem_i].memory);
                img_mem_infos.push_back(mem_info);

                if (mem_info != nullptr)
                {
                    allocator_img_mem_datas.push_back(mem_info->allocator_data);
                }
                else
                {
                    allocator_img_mem_datas.push_back(0);
                }
            }
        }
    }

    buf_mem_prop_flags.resize(allocator_buf_mem_datas.size(), 0);
    img_op_mem_prop_flags.resize(allocator_img_op_mem_datas.size(), 0);
    img_mem_prop_flags.resize(allocator_img_mem_datas.size(), 0);

    std::vector<VkBindSparseInfo> modified_bind_infos(bind_infos, std::next(bind_infos, bindInfoCount));

    // Only attempt to filter imported semaphores if we know at least one has been imported.
    // If rendering is restricted to a specific surface, shadow semaphore and forward progress state will need to be
    // tracked.
    if ((!have_imported_semaphores_) && (options_.surface_index == -1))
    {
        result = allocator->QueueBindSparse(queue_info->handle,
                                            static_cast<uint32_t>(modified_bind_infos.size()),
                                            modified_bind_infos.data(),
                                            fence,
                                            allocator_buf_datas.data(),
                                            allocator_buf_mem_datas.data(),
                                            buf_mem_prop_flags.data(),
                                            allocator_img_op_datas.data(),
                                            allocator_img_op_mem_datas.data(),
                                            img_op_mem_prop_flags.data(),
                                            allocator_img_datas.data(),
                                            allocator_img_mem_datas.data(),
                                            img_mem_prop_flags.data());
    }
    else
    {
        // Check for semaphores to remove from the current bind info list, mapping the pBindInfo array index to the
        // removed semaphores.
        std::unordered_map<uint32_t, SemaphoreFilter> altered_submits;

        auto bind_info_data = pBindInfo->GetMetaStructPointer();
        if (bind_info_data != nullptr)
        {
            for (uint32_t i = 0; i < bindInfoCount; i++)
            {
                SemaphoreFilter removed_semaphores;

                GetImportedSemaphores(bind_info_data[i].pWaitSemaphores, &removed_semaphores.waits);
                GetShadowSemaphores(bind_info_data[i].pWaitSemaphores, &removed_semaphores.waits);

                // If rendering is restricted to a specific surface, need to track forward progress for semaphores that
                // have been submitted with a null-swapchain.
                TrackSemaphoreForwardProgress(bind_info_data[i].pWaitSemaphores, removed_semaphores.waits);

                // Remove non-forward progress of signal semaphores.
                GetNonForwardProgress(bind_info_data[i].pSignalSemaphores, &removed_semaphores.signals);

                if (!removed_semaphores.waits.empty() || !removed_semaphores.signals.empty())
                {
                    altered_submits.emplace(i, std::move(removed_semaphores));
                }
            }
        }

        if (altered_submits.empty())
        {
            result = allocator->QueueBindSparse(queue_info->handle,
                                                static_cast<uint32_t>(modified_bind_infos.size()),
                                                modified_bind_infos.data(),
                                                fence,
                                                allocator_buf_datas.data(),
                                                allocator_buf_mem_datas.data(),
                                                buf_mem_prop_flags.data(),
                                                allocator_img_op_datas.data(),
                                                allocator_img_op_mem_datas.data(),
                                                img_op_mem_prop_flags.data(),
                                                allocator_img_datas.data(),
                                                allocator_img_mem_datas.data(),
                                                img_mem_prop_flags.data());
        }
        else
        {
            // Make shallow copies of the VkBindSparseInfo structures and change pWaitSemaphores to reference a copy of
            // the original semaphore array with the imported semaphores omitted.
            std::unordered_map<const VkBindSparseInfo*, std::vector<VkSemaphore>> per_bind_wait_semaphores;
            std::unordered_map<const VkBindSparseInfo*, std::vector<VkSemaphore>> per_bind_signal_semaphores;

            for (const auto& bind_iter : altered_submits)
            {
                // Shallow copy with filtered copy of pWaitSemaphores for bind info with removed semaphores.
                VkBindSparseInfo&         modified_bind_info = modified_bind_infos[bind_iter.first];
                const SemaphoreFilter&    removed_semaphores = bind_iter.second;
                std::vector<VkSemaphore>& wait_semaphores    = per_bind_wait_semaphores[&modified_bind_info];
                std::vector<VkSemaphore>& signal_semaphores  = per_bind_signal_semaphores[&modified_bind_info];

                for (uint32_t j = 0; j < modified_bind_info.waitSemaphoreCount; ++j)
                {
                    VkSemaphore semaphore = modified_bind_info.pWaitSemaphores[j];

                    // Omit the removed semaphore from the current submission.
                    if (!removed_semaphores.waits.contains(semaphore))
                    {
                        wait_semaphores.push_back(semaphore);
                    }
                }

                for (uint32_t j = 0; j < modified_bind_info.signalSemaphoreCount; ++j)
                {
                    VkSemaphore semaphore = modified_bind_info.pSignalSemaphores[j];

                    // Omit the removed semaphore from the current submission.
                    if (!removed_semaphores.signals.contains(semaphore))
                    {
                        signal_semaphores.push_back(semaphore);
                    }
                }

                modified_bind_info.waitSemaphoreCount   = static_cast<uint32_t>(wait_semaphores.size());
                modified_bind_info.pWaitSemaphores      = wait_semaphores.data();
                modified_bind_info.signalSemaphoreCount = static_cast<uint32_t>(signal_semaphores.size());
                modified_bind_info.pSignalSemaphores    = signal_semaphores.data();
            }

            result = allocator->QueueBindSparse(queue_info->handle,
                                                static_cast<uint32_t>(modified_bind_infos.size()),
                                                modified_bind_infos.data(),
                                                fence,
                                                allocator_buf_datas.data(),
                                                allocator_buf_mem_datas.data(),
                                                buf_mem_prop_flags.data(),
                                                allocator_img_op_datas.data(),
                                                allocator_img_op_mem_datas.data(),
                                                img_op_mem_prop_flags.data(),
                                                allocator_img_datas.data(),
                                                allocator_img_mem_datas.data(),
                                                img_mem_prop_flags.data());
        }
    }

    if (result == VK_SUCCESS)
    {
        uint32_t buf_prop_i    = 0;
        uint32_t img_op_prop_i = 0;
        uint32_t img_prop_i    = 0;

        for (uint32_t i = 0; i < bindInfoCount; ++i)
        {
            const auto* bind_info = &bind_infos[i];

            for (uint32_t buf_i = 0; buf_i < bind_info->bufferBindCount; ++buf_i)
            {
                auto* info = buf_infos[buf_i];

                if (info != nullptr)
                {
                    for (uint32_t mem_i = 0; mem_i < bind_info->pBufferBinds[buf_i].bindCount; ++mem_i)
                    {
                        info->sparse_memory_property_flags.push_back(buf_mem_prop_flags[buf_prop_i]);
                        ++buf_prop_i;
                    }
                }
            }

            for (uint32_t img_op_i = 0; img_op_i < bind_info->imageOpaqueBindCount; ++img_op_i)
            {
                auto* info = img_op_infos[img_op_i];

                if (info != nullptr)
                {
                    for (uint32_t mem_i = 0; mem_i < bind_info->pImageOpaqueBinds[img_op_i].bindCount; ++mem_i)
                    {
                        info->sparse_memory_property_flags.push_back(img_op_mem_prop_flags[img_op_prop_i]);
                        ++img_op_prop_i;
                    }
                }
            }

            for (uint32_t img_i = 0; img_i < bind_info->imageBindCount; ++img_i)
            {
                auto* info = img_infos[img_i];

                if (info != nullptr)
                {
                    for (uint32_t mem_i = 0; mem_i < bind_info->pImageBinds[img_i].bindCount; ++mem_i)
                    {
                        info->sparse_memory_property_flags.push_back(img_mem_prop_flags[img_prop_i]);
                        ++img_prop_i;
                    }
                }
            }
        }
    }
    else if (original_result == VK_SUCCESS)
    {
        // When bind fails at replay, but succeeded at capture, check for memory incompatibilities and recommend
        // enabling memory translation.
        allocator->ReportQueueBindSparseIncompatibility(queue_info->handle,
                                                        static_cast<uint32_t>(modified_bind_infos.size()),
                                                        modified_bind_infos.data(),
                                                        fence,
                                                        allocator_buf_datas.data(),
                                                        allocator_buf_mem_datas.data(),
                                                        allocator_img_op_datas.data(),
                                                        allocator_img_op_mem_datas.data(),
                                                        allocator_img_datas.data(),
                                                        allocator_img_mem_datas.data());
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateDescriptorSetLayout(
    PFN_vkCreateDescriptorSetLayout                                func,
    VkResult                                                       original_result,
    const VulkanDeviceInfo*                                        device_info,
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo>* pCreateInfo,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*           pAllocator,
    HandlePointerDecoder<VkDescriptorSetLayout>*                   pSetLayout)
{
    assert((pCreateInfo != nullptr) && !pCreateInfo->IsNull() && pSetLayout != nullptr && !pSetLayout->IsNull());

    auto       replay_set_layout = pSetLayout->GetHandlePointer();
    const auto create_info       = pCreateInfo->GetPointer();

    VkResult result = func(device_info->handle, create_info, GetAllocationCallbacks(pAllocator), replay_set_layout);

    // The information gathered here is only relevant when dumping or for portability-features
    if (result >= 0 && UseExtraDescriptorInfo(device_info))
    {
        auto layout_info = reinterpret_cast<VulkanDescriptorSetLayoutInfo*>(pSetLayout->GetConsumerData(0));
        assert(layout_info != nullptr);

        const auto create_info_meta = pCreateInfo->GetMetaStructPointer();
        assert(create_info_meta != nullptr);
        assert(create_info_meta->decoded_value != nullptr);

        const uint32_t                      binding_count = create_info_meta->decoded_value->bindingCount;
        const VkDescriptorSetLayoutBinding* p_bindings    = create_info_meta->decoded_value->pBindings;
        if (binding_count && p_bindings != nullptr)
        {
            for (uint32_t i = 0; i < binding_count; ++i)
            {
                layout_info->bindings_layout.emplace(
                    std::piecewise_construct,
                    std::forward_as_tuple(p_bindings[i].binding),
                    std::forward_as_tuple(DescriptorBindingLayout{
                        p_bindings[i].descriptorCount, p_bindings[i].descriptorType, p_bindings[i].stageFlags }));
            }
        }
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateDescriptorPool(
    PFN_vkCreateDescriptorPool                                      func,
    VkResult                                                        original_result,
    const VulkanDeviceInfo*                                         device_info,
    const StructPointerDecoder<Decoded_VkDescriptorPoolCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*      pAllocator,
    HandlePointerDecoder<VkDescriptorPool>*                         pDescriptorPool)
{
    assert((pCreateInfo != nullptr) && !pCreateInfo->IsNull() && (pDescriptorPool != nullptr) &&
           !pDescriptorPool->IsNull());

    auto       replay_pool = pDescriptorPool->GetHandlePointer();
    const auto create_info = pCreateInfo->GetPointer();

    VkResult result = func(device_info->handle, create_info, GetAllocationCallbacks(pAllocator), replay_pool);

    if (result >= 0)
    {
        // Due to capture and replay differences, it is possible for descriptor set allocation to fail with the
        // descriptor pool running out of memory.  To handle this case, replay will store the pool creation info so that
        // it can attempt to recover from an out of pool memory event by creating a new pool with the same properties.
        auto pool_info = reinterpret_cast<VulkanDescriptorPoolInfo*>(pDescriptorPool->GetConsumerData(0));
        assert(pool_info != nullptr);

        pool_info->flags    = create_info->flags;
        pool_info->max_sets = create_info->maxSets;

        for (uint32_t i = 0; i < create_info->poolSizeCount; i++)
        {
            pool_info->pool_sizes.push_back(create_info->pPoolSizes[i]);
        }

        // 'Out' struct for non-const pNext pointers.
        if (create_info->pNext != nullptr)
        {
            auto meta_info = pCreateInfo->GetMetaStructPointer();
            auto pnext     = reinterpret_cast<VkBaseOutStructure*>(meta_info->pNext->GetPointer());
            while (pnext != nullptr)
            {
                if (pnext->sType == VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_INLINE_UNIFORM_BLOCK_CREATE_INFO_EXT)
                {
                    auto inline_uniform_block_info =
                        reinterpret_cast<VkDescriptorPoolInlineUniformBlockCreateInfoEXT*>(pnext);
                    pool_info->max_inline_uniform_block_bindings =
                        inline_uniform_block_info->maxInlineUniformBlockBindings;
                    break;
                }
                pnext = pnext->pNext;
            }
        }
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyDescriptorPool(
    PFN_vkDestroyDescriptorPool                                func,
    const VulkanDeviceInfo*                                    device_info,
    VulkanDescriptorPoolInfo*                                  descriptor_pool_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    assert(device_info != nullptr);

    VkDevice         device          = device_info->handle;
    VkDescriptorPool descriptor_pool = VK_NULL_HANDLE;

    if (descriptor_pool_info != nullptr)
    {
        descriptor_pool = descriptor_pool_info->handle;

        // If descriptor allocation ran out of pool memory one or more times, there will be one or more descriptor pools
        // that need to be destroyed.
        for (auto retired_pool : descriptor_pool_info->retired_pools)
        {
            func(device, retired_pool, GetAllocationCallbacks(pAllocator));
        }
    }

    func(device, descriptor_pool, GetAllocationCallbacks(pAllocator));
}

VkResult VulkanReplayConsumerBase::OverrideAllocateDescriptorSets(
    PFN_vkAllocateDescriptorSets                                     func,
    VkResult                                                         original_result,
    const VulkanDeviceInfo*                                          device_info,
    const StructPointerDecoder<Decoded_VkDescriptorSetAllocateInfo>* pAllocateInfo,
    HandlePointerDecoder<VkDescriptorSet>*                           pDescriptorSets)
{
    assert((device_info != nullptr) && (pAllocateInfo != nullptr) && (pDescriptorSets != nullptr) &&
           (pDescriptorSets->GetHandlePointer() != nullptr));

    VkResult result = original_result;

    if ((original_result >= 0) || !options_.skip_failed_allocations)
    {
        result = func(device_info->handle, pAllocateInfo->GetPointer(), pDescriptorSets->GetHandlePointer());

        if ((original_result >= 0) && (result == VK_ERROR_OUT_OF_POOL_MEMORY))
        {
            // Handle case where replay runs out of descriptor pool memory when capture did not by creating a new
            // descriptor pool and attempting the allocation a second time.
            VkDescriptorPool new_pool  = VK_NULL_HANDLE;
            auto             meta_info = pAllocateInfo->GetMetaStructPointer();
            auto             pool_info = object_info_table_->GetVkDescriptorPoolInfo(meta_info->descriptorPool);

            VkDescriptorPoolCreateInfo create_info = { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
            create_info.pNext                      = nullptr;
            create_info.maxSets                    = pool_info->max_sets;
            create_info.poolSizeCount              = static_cast<uint32_t>(pool_info->pool_sizes.size());
            create_info.pPoolSizes                 = pool_info->pool_sizes.data();

            VkDescriptorPoolInlineUniformBlockCreateInfoEXT inline_uniform_block = {
                VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_INLINE_UNIFORM_BLOCK_CREATE_INFO_EXT,
                nullptr,
                pool_info->max_inline_uniform_block_bindings
            };

            if (pool_info->max_inline_uniform_block_bindings != 0)
            {
                create_info.pNext = &inline_uniform_block;
            }

            auto device_table = GetInjectedDeviceCalls(device_info->handle);
            auto injected     = device_table.Open();
            result            = injected->CreateDescriptorPool(device_info->handle, &create_info, nullptr, &new_pool);

            if (result == VK_SUCCESS)
            {
                GFXRECON_LOG_INFO(
                    "A new VkDescriptorPool object (handle = 0x%" PRIx64
                    ") has been created to replace a VkDescriptorPool object (ID = %" PRIu64 ", handle = 0x%" PRIx64
                    ") that has run out of pool memory (vkAllocateDescriptorSets returned VK_ERROR_OUT_OF_POOL_MEMORY)",
                    new_pool,
                    pool_info->capture_id,
                    pool_info->handle);

                // Retire old pool and swap it with the new pool.
                pool_info->retired_pools.push_back(pool_info->handle);
                pool_info->handle = new_pool;

                // Retry descriptor set allocation.
                VkDescriptorSetAllocateInfo modified_allocate_info = (*pAllocateInfo->GetPointer());
                modified_allocate_info.descriptorPool              = new_pool;

                result = func(device_info->handle, &modified_allocate_info, pDescriptorSets->GetHandlePointer());
            }
        }

        // The information gathered here is only relevant when dumping or for portability-features
        if (result == VK_SUCCESS && UseExtraDescriptorInfo(device_info))
        {
            auto meta_info = pAllocateInfo->GetMetaStructPointer();
            assert(meta_info->decoded_value != nullptr);

            const uint32_t          desc_set_count = meta_info->decoded_value->descriptorSetCount;
            const format::HandleId* set_layout_ids = meta_info->pSetLayouts.GetPointer();

            assert(set_layout_ids != nullptr);
            assert(meta_info->pSetLayouts.GetLength() == desc_set_count);

            for (uint32_t i = 0; i < desc_set_count; ++i)
            {
                VulkanDescriptorSetInfo* desc_info =
                    reinterpret_cast<VulkanDescriptorSetInfo*>(pDescriptorSets->GetConsumerData(i));
                assert(desc_info != nullptr);

                VulkanDescriptorSetLayoutInfo* set_layout_info =
                    object_info_table_->GetVkDescriptorSetLayoutInfo(set_layout_ids[i]);
                assert(set_layout_info != nullptr);

                for (const auto& [binding_idx, binding_info] : set_layout_info->bindings_layout)
                {
                    GFXRECON_ASSERT(desc_info->descriptors.find(binding_idx) == desc_info->descriptors.end());
                    auto new_entry = desc_info->descriptors.emplace(
                        std::piecewise_construct, std::forward_as_tuple(binding_idx), std::forward_as_tuple());
                    GFXRECON_ASSERT(new_entry.second);

                    new_entry.first->second.desc_type   = binding_info.type;
                    new_entry.first->second.stage_flags = binding_info.stage_flags;
                    new_entry.first->second.count       = binding_info.count;

                    // NOTE: unlike other descriptor-arrays, inline-uniform-block arrays are never sparse.
                    // we need to set their size appropriately.
                    if (binding_info.type == VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK)
                    {
                        new_entry.first->second.inline_uniform_block.resize(binding_info.count);
                    }
                }
            }
        }
    }
    else
    {
        GFXRECON_LOG_INFO("Skipping vkAllocateDescriptorSets call that failed during capture with error %s",
                          util::ToString<VkResult>(original_result).c_str());
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideCmdBindDescriptorSets(PFN_vkCmdBindDescriptorSets            func,
                                                             VulkanCommandBufferInfo*               in_commandBuffer,
                                                             VkPipelineBindPoint                    pipelineBindPoint,
                                                             VulkanPipelineLayoutInfo*              in_layout,
                                                             uint32_t                               firstSet,
                                                             uint32_t                               descriptorSetCount,
                                                             HandlePointerDecoder<VkDescriptorSet>* pDescriptorSets,
                                                             uint32_t                               dynamicOffsetCount,
                                                             PointerDecoder<uint32_t>*              pDynamicOffsets)
{
    GFXRECON_ASSERT(in_commandBuffer != nullptr && in_layout != nullptr && pDescriptorSets != nullptr &&
                    pDynamicOffsets != nullptr);

    const VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(in_commandBuffer->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);

    VkCommandBuffer        command_buffer  = in_commandBuffer->handle;
    VkPipelineLayout       pipeline_layout = in_layout->handle;
    const VkDescriptorSet* descriptor_sets = pDescriptorSets->GetHandlePointer();

    if (UseAddressReplacement(device_info))
    {
        auto& address_replacer = GetDeviceAddressReplacer(device_info);
        address_replacer.ProcessCmdBindDescriptorSets(in_commandBuffer,
                                                      pipelineBindPoint,
                                                      firstSet,
                                                      descriptorSetCount,
                                                      pDescriptorSets,
                                                      GetDeviceAddressTracker(device_info));
    }

    func(command_buffer,
         pipelineBindPoint,
         pipeline_layout,
         firstSet,
         descriptorSetCount,
         descriptor_sets,
         dynamicOffsetCount,
         pDynamicOffsets->GetPointer());
}

void VulkanReplayConsumerBase::OverrideCmdBindDescriptorSets2(
    PFN_vkCmdBindDescriptorSets2                            func,
    VulkanCommandBufferInfo*                                in_commandBuffer,
    StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo>* pBindDescriptorSetsInfo)
{
    GFXRECON_ASSERT(in_commandBuffer != nullptr && pBindDescriptorSetsInfo != nullptr);

    const VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(in_commandBuffer->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);

    VkCommandBuffer           command_buffer            = in_commandBuffer->handle;
    VkBindDescriptorSetsInfo* bind_descriptor_sets_info = pBindDescriptorSetsInfo->GetPointer();

    if (bind_descriptor_sets_info != nullptr && UseAddressReplacement(device_info))
    {
        auto* bind_descriptor_sets_info_meta = pBindDescriptorSetsInfo->GetMetaStructPointer();
        auto& address_replacer               = GetDeviceAddressReplacer(device_info);

        // derive bind-points from stage-flags. process for all bound pipelines.
        for (VkPipelineBindPoint bind_point :
             graphics::ShaderStageFlagsToPipelineBindPoints(bind_descriptor_sets_info->stageFlags))
        {
            if (in_commandBuffer->bound_pipelines.contains(bind_point))
            {
                address_replacer.ProcessCmdBindDescriptorSets(in_commandBuffer,
                                                              bind_point,
                                                              bind_descriptor_sets_info->firstSet,
                                                              bind_descriptor_sets_info->descriptorSetCount,
                                                              &bind_descriptor_sets_info_meta->pDescriptorSets,
                                                              GetDeviceAddressTracker(device_info));
            }
        }
    }
    func(command_buffer, bind_descriptor_sets_info);
}

void VulkanReplayConsumerBase::OverrideCmdExecuteCommands(PFN_vkCmdExecuteCommands               func,
                                                          VulkanCommandBufferInfo*               in_commandBuffer,
                                                          uint32_t                               commandBufferCount,
                                                          HandlePointerDecoder<VkCommandBuffer>* pCommandBuffers)
{
    GFXRECON_ASSERT(in_commandBuffer != nullptr && pCommandBuffers != nullptr);

    VkCommandBuffer  command_buffer  = in_commandBuffer->handle;
    VkCommandBuffer* command_buffers = pCommandBuffers->GetHandlePointer();

    // A snapshot of the resources taken inside one of the secondaries needs the image layouts of this command buffer
    // as they are before the layouts of the secondaries are merged into them below
    if (options_.dumping_resources && resource_dumper_ != nullptr)
    {
        resource_dumper_->BeforeExecuteCommands(command_buffer);
    }

    // collect information from secondary command-buffers
    for (uint32_t i = 0; i < commandBufferCount; ++i)
    {
        auto* secondary_cmd_buffer_info = object_info_table_->GetVkCommandBufferInfo(pCommandBuffers->GetPointer()[i]);
        GFXRECON_ASSERT(secondary_cmd_buffer_info != nullptr);
        if (!secondary_cmd_buffer_info->addresses_to_replace.empty())
        {
            in_commandBuffer->addresses_to_replace.insert(secondary_cmd_buffer_info->addresses_to_replace.begin(),
                                                          secondary_cmd_buffer_info->addresses_to_replace.end());
        }

        // pointer-chains are resolved at submit, from the primary
        for (const auto& [buffer_info, chains] : secondary_cmd_buffer_info->addresses_to_resolve)
        {
            auto& primary_chains = in_commandBuffer->addresses_to_resolve[buffer_info];
            primary_chains.insert(primary_chains.end(), chains.begin(), chains.end());
        }

        // Update the image's layout based on the recorded layout transitions in the secondary command buffer.
        for (const auto& [image_id, secondary_layouts] : secondary_cmd_buffer_info->image_layout_barriers)
        {
            auto& primary_layouts = in_commandBuffer->image_layout_barriers[image_id];
            if (primary_layouts.IsInitialized())
            {
                primary_layouts.MergeFrom(secondary_layouts);
            }
            else
            {
                primary_layouts = secondary_layouts;
            }
        }

        // preserve set/reset event ordering from executed secondaries for submit-time state tracking
        in_commandBuffer->recorded_event_ops.insert(in_commandBuffer->recorded_event_ops.end(),
                                                    secondary_cmd_buffer_info->recorded_event_ops.begin(),
                                                    secondary_cmd_buffer_info->recorded_event_ops.end());

        // same for recorded query ops
        in_commandBuffer->recorded_query_ops.insert(in_commandBuffer->recorded_query_ops.end(),
                                                    secondary_cmd_buffer_info->recorded_query_ops.begin(),
                                                    secondary_cmd_buffer_info->recorded_query_ops.end());
    }
    func(command_buffer, commandBufferCount, command_buffers);
}

VkResult VulkanReplayConsumerBase::OverrideAllocateCommandBuffers(
    PFN_vkAllocateCommandBuffers                                     func,
    VkResult                                                         original_result,
    const VulkanDeviceInfo*                                          device_info,
    const StructPointerDecoder<Decoded_VkCommandBufferAllocateInfo>* pAllocateInfo,
    HandlePointerDecoder<VkCommandBuffer>*                           pCommandBuffers)
{
    assert((device_info != nullptr) && (pAllocateInfo != nullptr) && (pCommandBuffers != nullptr) &&
           (pCommandBuffers->GetHandlePointer() != nullptr));

    VkResult result = original_result;

    if ((original_result >= 0) || !options_.skip_failed_allocations)
    {
        const VkCommandBufferAllocateInfo* allocate_info = pAllocateInfo->GetPointer();
        result = func(device_info->handle, allocate_info, pCommandBuffers->GetHandlePointer());
        if (result == VK_SUCCESS)
        {
            for (uint32_t i = 0; i < allocate_info->commandBufferCount; ++i)
            {
                auto* command_buffer_info  = static_cast<VulkanCommandBufferInfo*>(pCommandBuffers->GetConsumerData(i));
                command_buffer_info->level = allocate_info->level;
            }
        }
    }
    else
    {
        GFXRECON_LOG_INFO("Skipping vkAllocateCommandBuffers call that failed during capture with error %s",
                          util::ToString<VkResult>(original_result).c_str());
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideFreeCommandBuffers(PFN_vkFreeCommandBuffers               func,
                                                          const VulkanDeviceInfo*                device_info,
                                                          VulkanCommandPoolInfo*                 command_pool_info,
                                                          uint32_t                               command_buffer_count,
                                                          HandlePointerDecoder<VkCommandBuffer>* pCommandBuffers)
{
    GFXRECON_ASSERT((device_info != nullptr) && (pCommandBuffers != nullptr) &&
                    (pCommandBuffers->GetHandlePointer() != nullptr));

    if (command_pool_info != nullptr)
    {
        const format::HandleId* cmd_buf_handles = pCommandBuffers->GetPointer();
        for (uint32_t i = 0; i < command_buffer_count; ++i)
        {
            if (options_.dumping_resources)
            {
                auto it = command_pool_info->child_ids.find(cmd_buf_handles[i]);
                if (it != command_pool_info->child_ids.end())
                {
                    VulkanCommandBufferInfo* cb_info = object_info_table_->GetVkCommandBufferInfo(*it);
                    assert(cb_info != nullptr);
                    resource_dumper_->ResetCommandBuffer(cb_info->handle);
                }
            }

            // free potential shadow-resources associated with this command-buffer
            VulkanCommandBufferInfo* cb_info = object_info_table_->GetVkCommandBufferInfo(cmd_buf_handles[i]);
            if (cb_info != nullptr)
            {
                GetDeviceAddressReplacer(device_info).DestroyShadowResources(cb_info->handle);
            }
        }
    }

    if (options_.isolate_render_passes)
    {
        auto command_buffer_ids = pCommandBuffers->GetSpan();
        // The splitter frees the split handles and restores the original handle in each info.
        GetDeviceCommandBufferUtil(device_info).FreeCommandBuffers(command_pool_info->handle, command_buffer_ids);

        // pCommandBuffers was mapped before that, so free the handles from the infos.
        std::span<const VkCommandBuffer> command_buffer_handles = pCommandBuffers->GetHandleSpan();
        std::vector<VkCommandBuffer>     original_command_buffers(command_buffer_count);
        GFXRECON_ASSERT(command_buffer_ids.size() == command_buffer_count);
        for (size_t i = 0; i < command_buffer_count; ++i)
        {
            const VulkanCommandBufferInfo* info = object_info_table_->GetVkCommandBufferInfo(command_buffer_ids[i]);
            if (info != nullptr)
            {
                original_command_buffers[i] = info->handle;
            }
            else
            {
                original_command_buffers[i] = command_buffer_handles[i];
            }
        }
        func(device_info->handle, command_pool_info->handle, command_buffer_count, original_command_buffers.data());
    }
    else
    {
        const VkCommandBuffer* in_pCommandBuffers = pCommandBuffers->GetHandlePointer();
        func(device_info->handle, command_pool_info->handle, command_buffer_count, in_pCommandBuffers);
    }
}

VkResult VulkanReplayConsumerBase::OverrideAllocateMemory(
    PFN_vkAllocateMemory                                       func,
    VkResult                                                   original_result,
    const VulkanDeviceInfo*                                    device_info,
    const StructPointerDecoder<Decoded_VkMemoryAllocateInfo>*  pAllocateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
    HandlePointerDecoder<VkDeviceMemory>*                      pMemory)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert((device_info != nullptr) && (pAllocateInfo != nullptr) && (pMemory != nullptr) && !pMemory->IsNull() &&
           (pMemory->GetHandlePointer() != nullptr));

    VkResult result = original_result;

    if ((original_result >= 0) || !options_.skip_failed_allocations)
    {
        auto allocator = device_info->allocator.get();
        assert(allocator != nullptr);

        VulkanResourceAllocator::MemoryData allocator_data = 0;

        auto* modified_allocate_info = const_cast<VkMemoryAllocateInfo*>(pAllocateInfo->GetPointer());
        auto  replay_memory          = pMemory->GetHandlePointer();
        auto  capture_id             = (*pMemory->GetPointer());

#if defined(VK_USE_PLATFORM_ANDROID_KHR)
        ProcessImportAndroidHardwareBufferInfo(pAllocateInfo);
#endif

        // Check if this allocation was captured with an opaque address
        bool     uses_address           = false;
        bool     address_override_found = false;
        bool     uses_import_memory     = false;
        uint64_t opaque_address         = 0;

        VkBaseOutStructure* current_struct = reinterpret_cast<const VkBaseOutStructure*>(modified_allocate_info)->pNext;

        size_t                                            host_pointer_size = 0;
        std::unique_ptr<void, std::function<void(void*)>> external_memory_guard(
            nullptr, [&](void* memory) { util::platform::FreeRawMemory(memory, host_pointer_size); });

#if defined(VK_USE_PLATFORM_ANDROID_KHR)
        // If image is not VK_NULL_HANDLE and the memory is not an imported Android Hardware Buffer
        auto dedicated_alloc_info =
            graphics::vulkan_struct_get_pnext<VkMemoryDedicatedAllocateInfo>(modified_allocate_info);
        auto import_ahb_info =
            graphics::vulkan_struct_get_pnext<VkImportAndroidHardwareBufferInfoANDROID>(modified_allocate_info);
        if (dedicated_alloc_info != nullptr && dedicated_alloc_info->image != VK_NULL_HANDLE &&
            import_ahb_info == nullptr)
        {
            // allocationSize needs to be equal to VkMemoryDedicatedAllocateInfo::image VkMemoryRequirements::size
            VkMemoryRequirements memory_requirements = {};
            VkDevice             device              = device_info->handle;
            auto                 device_table        = GetInjectedDeviceCalls(device);
            auto                 injected            = device_table.Open();
            injected->GetImageMemoryRequirements(device, dedicated_alloc_info->image, &memory_requirements);
            modified_allocate_info->allocationSize = memory_requirements.size;
        }

        // On the other hand, if it is importing an Android Hardware Buffer
        if (import_ahb_info)
        {
            // allocationSize needs to be equal to VkAndroidHardwareBufferPropertiesANDROID::allocationSize
            VkAndroidHardwareBufferPropertiesANDROID properties = {};
            properties.sType      = VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_PROPERTIES_ANDROID;
            VkDevice device       = device_info->handle;
            auto     device_table = GetInjectedDeviceCalls(device);
            auto     injected     = device_table.Open();
            injected->GetAndroidHardwareBufferPropertiesANDROID(device, import_ahb_info->buffer, &properties);
            modified_allocate_info->allocationSize = properties.allocationSize;
        }
#endif

        // The file descriptor in VkImportMemoryFdInfoKHR is only valid in the capture process. The allocator replaces
        // it with a valid one when it can preserve the external memory.
        if (!CanPreserveExternalMemory(device_info))
        {
            graphics::vulkan_struct_remove_pnext<VkImportMemoryFdInfoKHR>(modified_allocate_info);
        }

        VkMemoryOpaqueCaptureAddressAllocateInfo address_info = {
            VK_STRUCTURE_TYPE_MEMORY_OPAQUE_CAPTURE_ADDRESS_ALLOCATE_INFO
        };
        VkMemoryAllocateFlagsInfo flags_info = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO };

        while (current_struct != nullptr)
        {
            if (current_struct->sType == VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO)
            {
                auto* alloc_flags_info = reinterpret_cast<VkMemoryAllocateFlagsInfo*>(current_struct);
                flags_info             = *alloc_flags_info;
                if ((alloc_flags_info->flags & VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT) ==
                    VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT)
                {
                    if (device_info->property_feature_info.feature_bufferDeviceAddressCaptureReplay)
                    {
                        uses_address = true;
                        alloc_flags_info->flags |= VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT;
                    }
                }
            }
            else if (current_struct->sType == VK_STRUCTURE_TYPE_IMPORT_MEMORY_HOST_POINTER_INFO_EXT)
            {
                auto import_info = reinterpret_cast<VkImportMemoryHostPointerInfoEXT*>(current_struct);

                GFXRECON_CHECK_CONVERSION_DATA_LOSS(size_t, modified_allocate_info->allocationSize);

                size_t allocation_size = static_cast<size_t>(modified_allocate_info->allocationSize);

                host_pointer_size =
                    util::platform::GetAlignedSize(allocation_size, util::platform::GetSystemPageSize());

                // VkAllocateMemory fails when memory was allocated with default malloc func, probably because of extra
                // memory bytes allocated for malloc private info
                import_info->pHostPointer = util::platform::AllocateRawMemory(host_pointer_size);

                if (import_info->pHostPointer == nullptr)
                {
                    GFXRECON_LOG_ERROR("Failed to allocate raw memory with size = %" PRIuPTR " with error code: %u",
                                       host_pointer_size,
                                       util::platform::GetSystemLastErrorCode());
                    std::abort();
                }
                external_memory_guard.reset(import_info->pHostPointer);

                uses_import_memory = true;
            }
            else if (current_struct->sType == VK_STRUCTURE_TYPE_MEMORY_OPAQUE_CAPTURE_ADDRESS_ALLOCATE_INFO)
            {
                address_override_found = true;
            }

            current_struct = current_struct->pNext;
        }

        if ((device_info->property_feature_info.feature_descriptorBufferCaptureReplay ||
             device_info->property_feature_info.feature_descriptorHeapCaptureReplay) &&
            !UseAddressReplacement(device_info))
        {
            uses_address     = true;
            flags_info.pNext = nullptr;
            flags_info.flags |=
                VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT | VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT;
            graphics::vulkan_struct_add_pnext(modified_allocate_info, &flags_info);
        }

        if (uses_address && !address_override_found)
        {
            if (auto entry = device_info->opaque_addresses.find(capture_id);
                entry != device_info->opaque_addresses.end())
            {
                opaque_address = entry->second;
            }

            // The Vulkan spec states: If the pNext chain includes a VkImportMemoryHostPointerInfoEXT structure,
            // VkMemoryOpaqueCaptureAddressAllocateInfo::opaqueCaptureAddress must be zero
            // (https://vulkan.lunarg.com/doc/view/1.3.216.0/linux/1.3-extensions/vkspec.html#VUID-VkMemoryAllocateInfo-pNext-03332)
            if (uses_import_memory)
            {
                opaque_address = 0;
            }

            // Insert VkMemoryOpaqueCaptureAddressAllocateInfo into front of pNext chain before allocating
            address_info.opaqueCaptureAddress = opaque_address;
            graphics::vulkan_struct_add_pnext(modified_allocate_info, &address_info);
        }

        result = allocator->AllocateMemory(
            modified_allocate_info, GetAllocationCallbacks(pAllocator), capture_id, replay_memory, &allocator_data);

        if (result == VK_SUCCESS && modified_allocate_info != nullptr && *replay_memory != VK_NULL_HANDLE)
        {
            auto* memory_info = static_cast<VulkanDeviceMemoryInfo*>(pMemory->GetConsumerData(0));
            GFXRECON_ASSERT(memory_info != nullptr);

            memory_info->allocator      = allocator;
            memory_info->allocator_data = allocator_data;
        }
        else if (original_result == VK_SUCCESS)
        {
            // When memory allocation fails at replay, but succeeded at capture, check for memory incompatibilities and
            // recommend enabling memory translation.
            allocator->ReportAllocateMemoryIncompatibility(modified_allocate_info);
        }

        if (result == VK_SUCCESS && uses_import_memory)
        {
            external_memory_.emplace(*replay_memory,
                                     std::make_pair(external_memory_guard.release(), host_pointer_size));
        }
    }
    else
    {
        GFXRECON_LOG_INFO("Skipping vkAllocateMemory call that failed during capture with error %s",
                          util::ToString<VkResult>(original_result).c_str());
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideMapMemory(PFN_vkMapMemory         func,
                                                     VkResult                original_result,
                                                     const VulkanDeviceInfo* device_info,
                                                     VulkanDeviceMemoryInfo* memory_info,
                                                     VkDeviceSize            offset,
                                                     VkDeviceSize            size,
                                                     VkMemoryMapFlags        flags,
                                                     void**                  ppData)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (memory_info != nullptr));

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    return allocator->MapMemory(memory_info->handle, offset, size, flags, ppData, memory_info->allocator_data);
}

void VulkanReplayConsumerBase::OverrideUnmapMemory(PFN_vkUnmapMemory       func,
                                                   const VulkanDeviceInfo* device_info,
                                                   VulkanDeviceMemoryInfo* memory_info)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert((device_info != nullptr) && (memory_info != nullptr));

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    allocator->UnmapMemory(memory_info->handle, memory_info->allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideFlushMappedMemoryRanges(
    PFN_vkFlushMappedMemoryRanges                            func,
    VkResult                                                 original_result,
    const VulkanDeviceInfo*                                  device_info,
    uint32_t                                                 memoryRangeCount,
    const StructPointerDecoder<Decoded_VkMappedMemoryRange>* pMemoryRanges)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert((device_info != nullptr) && (pMemoryRanges != nullptr));

    auto replay_range_meta_datas = pMemoryRanges->GetMetaStructPointer();
    assert(replay_range_meta_datas != nullptr);

    std::vector<VulkanResourceAllocator::MemoryData> allocator_datas(memoryRangeCount, 0);

    for (uint32_t i = 0; i < memoryRangeCount; ++i)
    {
        auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(replay_range_meta_datas[i].memory);

        if (memory_info != nullptr)
        {
            allocator_datas[i] = memory_info->allocator_data;
        }
    }

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    return allocator->FlushMappedMemoryRanges(memoryRangeCount, pMemoryRanges->GetPointer(), allocator_datas.data());
}

VkResult VulkanReplayConsumerBase::OverrideInvalidateMappedMemoryRanges(
    PFN_vkInvalidateMappedMemoryRanges                       func,
    VkResult                                                 original_result,
    const VulkanDeviceInfo*                                  device_info,
    uint32_t                                                 memoryRangeCount,
    const StructPointerDecoder<Decoded_VkMappedMemoryRange>* pMemoryRanges)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert((device_info != nullptr) && (pMemoryRanges != nullptr));

    auto replay_range_meta_datas = pMemoryRanges->GetMetaStructPointer();
    assert(replay_range_meta_datas != nullptr);

    std::vector<VulkanResourceAllocator::MemoryData> allocator_datas(memoryRangeCount, 0);

    for (uint32_t i = 0; i < memoryRangeCount; ++i)
    {
        auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(replay_range_meta_datas[i].memory);

        if (memory_info != nullptr)
        {
            allocator_datas[i] = memory_info->allocator_data;
        }
    }

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    return allocator->InvalidateMappedMemoryRanges(
        memoryRangeCount, pMemoryRanges->GetPointer(), allocator_datas.data());
}

void VulkanReplayConsumerBase::OverrideFreeMemory(PFN_vkFreeMemory        func,
                                                  const VulkanDeviceInfo* device_info,
                                                  VulkanDeviceMemoryInfo* memory_info,
                                                  const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VkDeviceMemory                        memory         = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data = 0;

    if (memory_info != nullptr)
    {
        memory         = memory_info->handle;
        allocator_data = memory_info->allocator_data;

        auto findIt = external_memory_.find(memory);
        if (findIt != external_memory_.end())
        {
            util::platform::FreeRawMemory(findIt->second.first, findIt->second.second);
            external_memory_.erase(findIt);
        }

        memory_info->allocator_data = 0;
    }

    allocator->FreeMemory(memory, GetAllocationCallbacks(pAllocator), allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideBindBufferMemory(PFN_vkBindBufferMemory  func,
                                                            VkResult                original_result,
                                                            const VulkanDeviceInfo* device_info,
                                                            VulkanBufferInfo*       buffer_info,
                                                            VulkanDeviceMemoryInfo* memory_info,
                                                            VkDeviceSize            memoryOffset)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (buffer_info != nullptr) && (memory_info != nullptr));

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VkResult result = allocator->BindBufferMemory(buffer_info->handle,
                                                  memory_info->handle,
                                                  memoryOffset,
                                                  buffer_info->allocator_data,
                                                  memory_info->allocator_data,
                                                  &buffer_info->memory_property_flags);

    if (result == VK_SUCCESS)
    {
        buffer_info->memory_id = memory_info->capture_id;
    }
    else if (original_result == VK_SUCCESS)
    {
        // When bind fails at replay, but succeeded at capture, check for memory incompatibilities and recommend
        // enabling memory translation.
        allocator->ReportBindBufferIncompatibility(
            buffer_info->handle, buffer_info->allocator_data, memory_info->allocator_data);
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideBindBufferMemory2(
    PFN_vkBindBufferMemory2                                     func,
    VkResult                                                    original_result,
    const VulkanDeviceInfo*                                     device_info,
    uint32_t                                                    bindInfoCount,
    const StructPointerDecoder<Decoded_VkBindBufferMemoryInfo>* pBindInfos)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (pBindInfos != nullptr));

    auto replay_bind_infos      = pBindInfos->GetPointer();
    auto replay_bind_meta_infos = pBindInfos->GetMetaStructPointer();
    assert((replay_bind_infos != nullptr) && (replay_bind_meta_infos != nullptr));

    std::vector<VulkanBufferInfo*>                     buffer_infos;
    std::vector<VulkanResourceAllocator::ResourceData> allocator_buffer_datas(bindInfoCount, 0);
    std::vector<VulkanResourceAllocator::MemoryData>   allocator_memory_datas(bindInfoCount, 0);
    std::vector<VkMemoryPropertyFlags>                 memory_property_flags(bindInfoCount, 0);

    for (uint32_t i = 0; i < bindInfoCount; ++i)
    {
        const Decoded_VkBindBufferMemoryInfo* bind_meta_info = &replay_bind_meta_infos[i];

        auto buffer_info = object_info_table_->GetVkBufferInfo(bind_meta_info->buffer);
        auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(bind_meta_info->memory);

        buffer_infos.push_back(buffer_info);

        if (buffer_info != nullptr)
        {
            allocator_buffer_datas[i] = buffer_info->allocator_data;
        }

        if (memory_info != nullptr)
        {
            allocator_memory_datas[i] = memory_info->allocator_data;
        }
    }

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VkResult result = allocator->BindBufferMemory2(bindInfoCount,
                                                   replay_bind_infos,
                                                   allocator_buffer_datas.data(),
                                                   allocator_memory_datas.data(),
                                                   memory_property_flags.data());

    if (result == VK_SUCCESS)
    {
        for (uint32_t i = 0; i < bindInfoCount; ++i)
        {
            auto buffer_info = buffer_infos[i];

            if (buffer_info != nullptr)
            {
                buffer_info->memory_property_flags = memory_property_flags[i];
                buffer_info->memory_id             = replay_bind_meta_infos[i].memory;
            }
        }
    }
    else if (original_result == VK_SUCCESS)
    {
        // When bind fails at replay, but succeeded at capture, check for memory incompatibilities and recommend
        // enabling memory translation.
        allocator->ReportBindBuffer2Incompatibility(
            bindInfoCount, replay_bind_infos, allocator_buffer_datas.data(), allocator_memory_datas.data());
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideBindImageMemory(PFN_vkBindImageMemory   func,
                                                           VkResult                original_result,
                                                           const VulkanDeviceInfo* device_info,
                                                           VulkanImageInfo*        image_info,
                                                           VulkanDeviceMemoryInfo* memory_info,
                                                           VkDeviceSize            memoryOffset)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (image_info != nullptr) && (memory_info != nullptr));

    RecreateImageWithLateOpaqueData(device_info, image_info);

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VkResult result = allocator->BindImageMemory(image_info->handle,
                                                 memory_info->handle,
                                                 memoryOffset,
                                                 image_info->allocator_data,
                                                 memory_info->allocator_data,
                                                 &image_info->memory_property_flags);

    if (result == VK_SUCCESS)
    {
        image_info->memory_id = memory_info->capture_id;
    }
    else if (original_result == VK_SUCCESS)
    {
        // When bind fails at replay, but succeeded at capture, check for memory incompatibilities and recommend
        // enabling memory translation.
        allocator->ReportBindImageIncompatibility(
            image_info->handle, image_info->allocator_data, memory_info->allocator_data);
    }

    // Memory requirements for image with external format can only be queried after the memory is bound
    if (image_info->external_format || image_info->external_memory_android)
    {
        VkMemoryRequirements image_mem_reqs;
        auto                 device_table = GetInjectedDeviceCalls(device_info->handle);
        auto                 injected     = device_table.Open();
        injected->GetImageMemoryRequirements(device_info->handle, image_info->handle, &image_mem_reqs);
        image_info->size = image_mem_reqs.size;
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideBindImageMemory2(
    PFN_vkBindImageMemory2                                     func,
    VkResult                                                   original_result,
    const VulkanDeviceInfo*                                    device_info,
    uint32_t                                                   bindInfoCount,
    const StructPointerDecoder<Decoded_VkBindImageMemoryInfo>* pBindInfos)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (pBindInfos != nullptr));

    auto replay_bind_infos      = pBindInfos->GetPointer();
    auto replay_bind_meta_infos = pBindInfos->GetMetaStructPointer();
    assert((replay_bind_infos != nullptr) && (replay_bind_meta_infos != nullptr));

    std::vector<VulkanImageInfo*>                      image_infos;
    std::vector<VulkanResourceAllocator::ResourceData> allocator_image_datas(bindInfoCount, 0);
    std::vector<VulkanResourceAllocator::MemoryData>   allocator_memory_datas(bindInfoCount, 0);
    std::vector<VkMemoryPropertyFlags>                 memory_property_flags(bindInfoCount, 0);

    for (uint32_t i = 0; i < bindInfoCount; ++i)
    {
        const Decoded_VkBindImageMemoryInfo* bind_meta_info = &replay_bind_meta_infos[i];

        auto image_info  = object_info_table_->GetVkImageInfo(bind_meta_info->image);
        auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(bind_meta_info->memory);

        image_infos.push_back(image_info);

        if (image_info != nullptr)
        {
            RecreateImageWithLateOpaqueData(device_info, image_info);
            const_cast<VkBindImageMemoryInfo*>(replay_bind_infos)[i].image = image_info->handle;
            allocator_image_datas[i]                                       = image_info->allocator_data;
        }

        if (memory_info != nullptr)
        {
            allocator_memory_datas[i] = memory_info->allocator_data;
        }
    }

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VkResult result = allocator->BindImageMemory2(bindInfoCount,
                                                  replay_bind_infos,
                                                  allocator_image_datas.data(),
                                                  allocator_memory_datas.data(),
                                                  memory_property_flags.data());

    if (result == VK_SUCCESS)
    {

        for (uint32_t i = 0; i < bindInfoCount; ++i)
        {
            auto image_info = image_infos[i];

            if (image_info != nullptr)
            {
                image_info->memory_property_flags = memory_property_flags[i];
                image_info->memory_id             = replay_bind_meta_infos[i].memory;
            }
        }
    }
    else if (original_result == VK_SUCCESS)
    {
        // When bind fails at replay, but succeeded at capture, check for memory incompatibilities and recommend
        // enabling memory translation.
        allocator->ReportBindImage2Incompatibility(
            bindInfoCount, replay_bind_infos, allocator_image_datas.data(), allocator_memory_datas.data());
    }

    return result;
}

void VulkanReplayConsumerBase::RecreateImageWithLateOpaqueData(const VulkanDeviceInfo* device_info,
                                                               VulkanImageInfo*        image_info)
{
    if (image_info->heap_create_info.empty())
    {
        return;
    }

    // The image is bound only once, so the copy is not needed after this.
    const std::vector<uint8_t> create_info_data = std::move(image_info->heap_create_info);

    auto opaque_data = device_info->opaque_descriptor_data.find(image_info->capture_id);
    if (opaque_data == device_info->opaque_descriptor_data.end())
    {
        return;
    }

    // The opaque data takes effect only at image creation, so the image is created again.
    VkImageCreateInfo                create_info = *reinterpret_cast<const VkImageCreateInfo*>(create_info_data.data());
    VkHostAddressRangeConstEXT       opaque_range = { opaque_data->second.data(), opaque_data->second.size() };
    VkOpaqueCaptureDataCreateInfoEXT opaque_info  = { VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DATA_CREATE_INFO_EXT };
    opaque_info.pData                             = &opaque_range;
    create_info.flags |= VK_IMAGE_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_EXT;
    graphics::vulkan_struct_add_pnext(&create_info, &opaque_info);

    auto*                                 allocator      = device_info->allocator.get();
    VkImage                               image          = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data = 0;

    VkResult result = allocator->CreateImage(&create_info, nullptr, image_info->capture_id, &image, &allocator_data);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to recreate VkImage object (ID = %" PRIu64 ") with its opaque data: %s",
                           image_info->capture_id,
                           util::ToString<VkResult>(result).c_str());
        return;
    }

    allocator->DestroyImage(image_info->handle, nullptr, image_info->allocator_data);
    image_handle_id_map_.erase(image_info->handle);
    image_handle_id_map_[image] = image_info->capture_id;

    image_info->handle         = image;
    image_info->allocator_data = allocator_data;
}

VkResult VulkanReplayConsumerBase::OverrideBindVideoSessionMemoryKHR(
    PFN_vkBindVideoSessionMemoryKHR                                func,
    VkResult                                                       original_result,
    const VulkanDeviceInfo*                                        device_info,
    VulkanVideoSessionKHRInfo*                                     video_session_info,
    uint32_t                                                       bindSessionMemoryInfoCount,
    StructPointerDecoder<Decoded_VkBindVideoSessionMemoryInfoKHR>* pBindSessionMemoryInfos)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT((device_info != nullptr) && (video_session_info != nullptr) &&
                    (pBindSessionMemoryInfos != nullptr));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    if (!allocator->SupportBindVideoSessionMemory())
    {
        GFXRECON_LOG_WARNING_ONCE("The replay VideoSession's MemoryRequirements could be different, so replay may "
                                  "fail. Try '-m rebind', if it fails.");
    }

    auto replay_bind_infos      = pBindSessionMemoryInfos->GetPointer();
    auto replay_bind_meta_infos = pBindSessionMemoryInfos->GetMetaStructPointer();
    GFXRECON_ASSERT((replay_bind_infos != nullptr) && (replay_bind_meta_infos != nullptr));

    VulkanResourceAllocator::ResourceData allocator_session_data = video_session_info->allocator_data;

    std::vector<VulkanResourceAllocator::MemoryData> allocator_memory_datas(bindSessionMemoryInfoCount, 0);
    std::vector<VkMemoryPropertyFlags>               memory_property_flags(bindSessionMemoryInfoCount, 0);

    for (uint32_t i = 0; i < bindSessionMemoryInfoCount; ++i)
    {
        const auto* bind_meta_info = &replay_bind_meta_infos[i];
        auto        memory_info    = object_info_table_->GetVkDeviceMemoryInfo(bind_meta_info->memory);

        if (memory_info != nullptr)
        {
            allocator_memory_datas[i] = memory_info->allocator_data;
        }
    }

    VkResult result = allocator->BindVideoSessionMemory(video_session_info->handle,
                                                        bindSessionMemoryInfoCount,
                                                        replay_bind_infos,
                                                        allocator_session_data,
                                                        allocator_memory_datas.data(),
                                                        memory_property_flags.data());

    if (result == VK_SUCCESS)
    {
        for (uint32_t i = 0; i < bindSessionMemoryInfoCount; ++i)
        {
            const auto* bind_meta_info = &replay_bind_meta_infos[i];
            const auto  mem_i          = bind_meta_info->decoded_value->memoryBindIndex;

            if (mem_i >= video_session_info->memory_property_flags.size())
            {
                video_session_info->memory_property_flags.resize(mem_i + 1, 0);
            }
            video_session_info->memory_property_flags[mem_i] = memory_property_flags[i];
        }
    }
    else if (original_result == VK_SUCCESS)
    {
        // When bind fails at replay, but succeeded at capture, check for memory incompatibilities and recommend
        // enabling memory translation.
        allocator->ReportBindVideoSessionIncompatibility(video_session_info->handle,
                                                         bindSessionMemoryInfoCount,
                                                         replay_bind_infos,
                                                         allocator_session_data,
                                                         allocator_memory_datas.data());
    }

    return result;
}

VkResult
VulkanReplayConsumerBase::OverrideCreateBuffer(PFN_vkCreateBuffer                                      func,
                                               VkResult                                                original_result,
                                               VulkanDeviceInfo*                                       device_info,
                                               const StructPointerDecoder<Decoded_VkBufferCreateInfo>* pCreateInfo,
                                               const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                               HandlePointerDecoder<VkBuffer>*                            pBuffer)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfo != nullptr) && (pBuffer != nullptr) &&
                    !pBuffer->IsNull() && (pBuffer->GetHandlePointer() != nullptr));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VkResult                              result = VK_SUCCESS;
    VulkanResourceAllocator::ResourceData allocator_data;
    auto                                  replay_buffer = pBuffer->GetHandlePointer();
    auto                                  capture_id    = (*pBuffer->GetPointer());

    // We may need to update the create info struct, so make a copy of it for now.
    auto               replay_create_info   = pCreateInfo->GetPointer();
    VkBufferCreateInfo modified_create_info = *replay_create_info;

    ApplyReplayCreateInfoModifications(device_info, modified_create_info);

    // Check for a buffer device address.
    bool uses_address = false;

    VkBufferCreateFlags address_create_flags = 0;
    VkBufferUsageFlags  address_usage_flags  = 0;

    // for buffer-device-addresses or when using VK_EXT_descriptor_buffer we inject those structs in pNext-chain
    VkBufferOpaqueCaptureAddressCreateInfo opaque_address_info = {
        VK_STRUCTURE_TYPE_BUFFER_OPAQUE_CAPTURE_ADDRESS_CREATE_INFO
    };
    VkOpaqueCaptureDescriptorDataCreateInfoEXT opaque_descriptor_info = {
        VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DESCRIPTOR_DATA_CREATE_INFO_EXT
    };

    auto* buffer_info = reinterpret_cast<VulkanBufferInfo*>(pBuffer->GetConsumerData(0));
    GFXRECON_ASSERT(buffer_info != nullptr);

    if (device_info->property_feature_info.feature_bufferDeviceAddressCaptureReplay &&
        !UseAddressReplacement(device_info))
    {
        if (replay_create_info->usage & VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT)
        {
            uses_address = true;
            address_create_flags |= VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT;
        }
        if (replay_create_info->usage & VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR)
        {
            uses_address = true;
            address_create_flags |= VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT;
            address_usage_flags |= VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;
        }
    }

    if (device_info->property_feature_info.feature_descriptorBufferCaptureReplay && !UseAddressReplacement(device_info))
    {
        if (auto it = device_info->opaque_descriptor_data.find(capture_id);
            it != device_info->opaque_descriptor_data.end())
        {
            modified_create_info.flags |= VK_BUFFER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT;

            opaque_descriptor_info.opaqueCaptureDescriptorData = it->second.data();

            // add to pNext-chain
            graphics::vulkan_struct_add_pnext(&modified_create_info, &opaque_descriptor_info);
        }
        else
        {
            GFXRECON_LOG_DEBUG("Opaque descriptor-data is not available for VkBuffer object (ID = %" PRIu64 ")",
                               capture_id);
        }
    }

    if (uses_address)
    {
        auto entry = device_info->opaque_addresses.find(capture_id);
        if (entry != device_info->opaque_addresses.end())
        {
            opaque_address_info.opaqueCaptureAddress = entry->second;

            // add to pNext-chain
            graphics::vulkan_struct_add_pnext(&modified_create_info, &opaque_address_info);

            modified_create_info.flags |= address_create_flags;
            modified_create_info.usage |= address_usage_flags;
        }
        else
        {
            GFXRECON_LOG_DEBUG("Opaque device address is not available for VkBuffer object (ID = %" PRIu64 ")",
                               capture_id);
        }
    }

    result = allocator->CreateBuffer(
        &modified_create_info, GetAllocationCallbacks(pAllocator), capture_id, replay_buffer, &allocator_data);

    // clean potential opaque creation-data
    device_info->opaque_descriptor_data.erase(capture_id);

    if (result == VK_SUCCESS && replay_create_info != nullptr && *replay_buffer != VK_NULL_HANDLE)
    {
        buffer_info->allocator_data = allocator_data;
        buffer_info->usage          = replay_create_info->usage;
        buffer_info->size           = replay_create_info->size;

        if ((replay_create_info->sharingMode == VK_SHARING_MODE_CONCURRENT) &&
            (replay_create_info->queueFamilyIndexCount > 0) && (replay_create_info->pQueueFamilyIndices != nullptr))
        {
            buffer_info->queue_family_index = replay_create_info->pQueueFamilyIndices[0];
        }
        else
        {
            buffer_info->queue_family_index = 0;
        }

        buffer_info->queue_family_indices =
            graphics::GetConcurrentQueueFamilyIndices(replay_create_info->sharingMode,
                                                      replay_create_info->queueFamilyIndexCount,
                                                      replay_create_info->pQueueFamilyIndices);

        // track buffer-handle
        buffer_info->capture_id = capture_id;
        buffer_info->handle     = *replay_buffer;
        GetDeviceAddressTracker(device_info).TrackBuffer(buffer_info);
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateBufferView(
    PFN_vkCreateBufferView                                      func,
    VkResult                                                    original_result,
    const VulkanDeviceInfo*                                     device_info,
    const StructPointerDecoder<Decoded_VkBufferViewCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*  pAllocator,
    HandlePointerDecoder<VkBufferView>*                         pBufferView)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    auto     in_p_create_info = pCreateInfo->GetPointer();
    auto     buffer_view      = pBufferView->GetHandlePointer();
    VkResult result = func(device_info->handle, in_p_create_info, GetAllocationCallbacks(pAllocator), buffer_view);
    if (result == VK_SUCCESS)
    {
        auto in_p_create_meta       = pCreateInfo->GetMetaStructPointer();
        auto buffer_view_info       = reinterpret_cast<VulkanBufferViewInfo*>(pBufferView->GetConsumerData(0));
        buffer_view_info->buffer_id = in_p_create_meta->buffer;
        buffer_view_info->offset    = in_p_create_info->offset;
        buffer_view_info->range     = in_p_create_info->range;
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyBuffer(
    PFN_vkDestroyBuffer                                        func,
    const VulkanDeviceInfo*                                    device_info,
    VulkanBufferInfo*                                          buffer_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VkBuffer                              buffer         = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data = 0;

    if (buffer_info != nullptr)
    {
        buffer         = buffer_info->handle;
        allocator_data = buffer_info->allocator_data;

        buffer_info->allocator_data = 0;
    }

    allocator->DestroyBuffer(buffer, GetAllocationCallbacks(pAllocator), allocator_data);

    // free potential shadow-resources associated with this buffer
    GetDeviceAddressReplacer(device_info).DestroyShadowResources(buffer_info, GetDeviceAddressTracker(device_info));

    // remove from device-address tracking
    GetDeviceAddressTracker(device_info).RemoveBuffer(buffer_info);
}

VkResult
VulkanReplayConsumerBase::OverrideCreateImage(PFN_vkCreateImage                                      func,
                                              VkResult                                               original_result,
                                              VulkanDeviceInfo*                                      device_info,
                                              const StructPointerDecoder<Decoded_VkImageCreateInfo>* pCreateInfo,
                                              const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                              HandlePointerDecoder<VkImage>*                             pImage)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfo != nullptr) && (pImage != nullptr) &&
                    (pImage->GetHandlePointer() != nullptr));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);
    GFXRECON_ASSERT(pCreateInfo != nullptr);

    VulkanResourceAllocator::ResourceData allocator_data;
    auto                                  replay_image = pImage->GetHandlePointer();
    auto                                  capture_id   = (*pImage->GetPointer());

    auto              replay_create_info   = pCreateInfo->GetPointer();
    VkImageCreateInfo modified_create_info = *replay_create_info;

    ApplyReplayCreateInfoModifications(device_info, modified_create_info);

    // The external-memory and external-format state the helper left behind, for the bookkeeping below.
    auto* external_memory = graphics::vulkan_struct_get_pnext<VkExternalMemoryImageCreateInfo>(&modified_create_info);
    auto* external_format = graphics::vulkan_struct_get_pnext<VkExternalFormatANDROID>(&modified_create_info);
    bool  has_external_format = external_format != nullptr && external_format->externalFormat != 0;

    // VK_EXT_descriptor_buffer: opaque data goes into VkOpaqueCaptureDescriptorDataCreateInfoEXT
    VkOpaqueCaptureDescriptorDataCreateInfoEXT opaque_descriptor_info = {
        VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DESCRIPTOR_DATA_CREATE_INFO_EXT
    };

    // With both extensions on a device, capture stores the descriptor heap data for images.
    if (device_info->property_feature_info.feature_descriptorBufferCaptureReplay &&
        !device_info->property_feature_info.feature_descriptorHeapCaptureReplay && !UseAddressReplacement(device_info))
    {
        if (auto it = device_info->opaque_descriptor_data.find(capture_id);
            it != device_info->opaque_descriptor_data.end())
        {
            modified_create_info.flags |= VK_IMAGE_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT;

            // add to pNext-chain
            opaque_descriptor_info.opaqueCaptureDescriptorData = it->second.data();
            graphics::vulkan_struct_add_pnext(&modified_create_info, &opaque_descriptor_info);
        }
        else
        {
            GFXRECON_LOG_DEBUG("Opaque descriptor-data is not available for VkImage object (ID = %" PRIu64 ")",
                               capture_id);
        }
    }

    // VK_EXT_descriptor_heap: opaque data goes into VkOpaqueCaptureDataCreateInfoEXT, same blob map as above
    VkHostAddressRangeConstEXT       opaque_heap_range = {};
    VkOpaqueCaptureDataCreateInfoEXT opaque_heap_info  = { VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DATA_CREATE_INFO_EXT };
    std::vector<uint8_t>             heap_create_info;

    if (device_info->property_feature_info.feature_descriptorHeapCaptureReplay && !UseAddressReplacement(device_info))
    {
        // kept for RecreateImageWithLateOpaqueData, without the opaque data added below.
        heap_create_info.resize(graphics::vulkan_struct_deep_copy(&modified_create_info, 1, nullptr));
        graphics::vulkan_struct_deep_copy(&modified_create_info, 1, heap_create_info.data());

        // Capture sets the flag on every image, with or without opaque data.
        modified_create_info.flags |= VK_IMAGE_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_EXT;

        if (const auto it = device_info->opaque_descriptor_data.find(capture_id);
            it != device_info->opaque_descriptor_data.end())
        {
            opaque_heap_range      = { it->second.data(), it->second.size() };
            opaque_heap_info.pData = &opaque_heap_range;
            graphics::vulkan_struct_add_pnext(&modified_create_info, &opaque_heap_info);
        }
        else
        {
            GFXRECON_LOG_DEBUG("Descriptor-heap opaque data is not available for VkImage object (ID = %" PRIu64 ")",
                               capture_id);
        }
    }

    VkResult result = allocator->CreateImage(
        &modified_create_info, GetAllocationCallbacks(pAllocator), capture_id, replay_image, &allocator_data);

    if (result == VK_SUCCESS && *replay_image != VK_NULL_HANDLE)
    {
        // store handle-id for reverse lookups
        image_handle_id_map_[*replay_image] = capture_id;

        auto image_info = reinterpret_cast<VulkanImageInfo*>(pImage->GetConsumerData(0));
        GFXRECON_ASSERT(image_info != nullptr);

        image_info->allocator_data = allocator_data;
        image_info->usage          = modified_create_info.usage;
        image_info->type           = modified_create_info.imageType;
        image_info->format         = modified_create_info.format;
        image_info->extent         = modified_create_info.extent;
        image_info->tiling         = modified_create_info.tiling;
        image_info->sample_count   = modified_create_info.samples;
        image_info->initial_layout = modified_create_info.initialLayout;
        image_info->layer_count    = modified_create_info.arrayLayers;
        image_info->level_count    = modified_create_info.mipLevels;

        image_info->subresource_layouts.Initialize(modified_create_info.mipLevels,
                                                   modified_create_info.arrayLayers,
                                                   graphics::GetFormatAspects(modified_create_info.format));
        image_info->subresource_layouts.SetUniformLayout(modified_create_info.initialLayout);

        if ((modified_create_info.sharingMode == VK_SHARING_MODE_CONCURRENT) &&
            (modified_create_info.queueFamilyIndexCount > 0) && (modified_create_info.pQueueFamilyIndices != nullptr))
        {
            image_info->queue_family_index = modified_create_info.pQueueFamilyIndices[0];
        }
        else
        {
            image_info->queue_family_index = 0;
        }

        image_info->queue_family_indices =
            graphics::GetConcurrentQueueFamilyIndices(modified_create_info.sharingMode,
                                                      modified_create_info.queueFamilyIndexCount,
                                                      modified_create_info.pQueueFamilyIndices);

        image_info->external_format  = has_external_format;
        image_info->heap_create_info = std::move(heap_create_info);

        image_info->external_memory_android =
            (external_memory != nullptr &&
             (external_memory->handleTypes & VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID) != 0);

        // Memory requirements for image with external format can only be queried after the memory is bound
        // Also, if image was created with the VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID
        // external memory handle type, then image must be bound to memory
        if (!image_info->external_memory_android && !image_info->external_format)
        {
            VkMemoryRequirements image_mem_reqs;
            auto                 device_table = GetInjectedDeviceCalls(device_info->handle);
            auto                 injected     = device_table.Open();
            injected->GetImageMemoryRequirements(device_info->handle, *replay_image, &image_mem_reqs);
            image_info->size = image_mem_reqs.size;
        }
    }

    // clean potential opaque creation-data
    device_info->opaque_descriptor_data.erase(capture_id);

    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyImage(
    PFN_vkDestroyImage                                         func,
    const VulkanDeviceInfo*                                    device_info,
    VulkanImageInfo*                                           image_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VkImage                               image          = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data = 0;

    if (image_info != nullptr)
    {
        image          = image_info->handle;
        allocator_data = image_info->allocator_data;

        image_info->allocator_data = 0;

        // remove from handle-id map
        image_handle_id_map_.erase(image);
    }

    allocator->DestroyImage(image, GetAllocationCallbacks(pAllocator), allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideCreateSamplerYcbcrConversion(
    PFN_vkCreateSamplerYcbcrConversion                                      func,
    VkResult                                                                result,
    const VulkanDeviceInfo*                                                 device_info,
    const StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*              pAllocator,
    HandlePointerDecoder<VkSamplerYcbcrConversion>*                         pSampler)
{
    const auto*                        replay_create_info   = pCreateInfo->GetPointer();
    VkSamplerYcbcrConversionCreateInfo modified_create_info = *replay_create_info;

    // In case of an external format conversion, format is undefined
    if (modified_create_info.format == VK_FORMAT_UNDEFINED)
    {
        // Replaying external formats is not supported
        const auto* external_format =
            graphics::vulkan_struct_remove_pnext<VkExternalFormatANDROID>(&modified_create_info);
        GFXRECON_ASSERT(external_format != nullptr);

        // External formatted images are expected to have been captured as RGBA8
        modified_create_info.format = VK_FORMAT_R8G8B8A8_UNORM;
        // Use a model conversion which does not modify color components
        modified_create_info.ycbcrModel = VK_SAMPLER_YCBCR_MODEL_CONVERSION_RGB_IDENTITY;
    }
    return func(
        device_info->handle, &modified_create_info, GetAllocationCallbacks(pAllocator), pSampler->GetHandlePointer());
}

VkResult VulkanReplayConsumerBase::OverrideCreateSamplerYcbcrConversionKHR(
    PFN_vkCreateSamplerYcbcrConversionKHR                                      func,
    VkResult                                                                   result,
    const VulkanDeviceInfo*                                                    device_info,
    const StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*                 pAllocator,
    HandlePointerDecoder<VkSamplerYcbcrConversionKHR>*                         pSampler)
{
    const auto*                           replay_create_info   = pCreateInfo->GetPointer();
    VkSamplerYcbcrConversionCreateInfoKHR modified_create_info = *replay_create_info;

    // In case of an external format conversion, format is undefined
    if (modified_create_info.format == VK_FORMAT_UNDEFINED)
    {
        // Replaying external formats is not supported
        const auto* external_format =
            graphics::vulkan_struct_remove_pnext<VkExternalFormatANDROID>(&modified_create_info);
        GFXRECON_ASSERT(external_format != nullptr);

        // External formatted images are expected to have been captured as RGBA8
        modified_create_info.format = VK_FORMAT_R8G8B8A8_UNORM;
        // Use a model conversion which does not modify color components
        modified_create_info.ycbcrModel = VK_SAMPLER_YCBCR_MODEL_CONVERSION_RGB_IDENTITY;
    }
    return func(
        device_info->handle, &modified_create_info, GetAllocationCallbacks(pAllocator), pSampler->GetHandlePointer());
}

VkResult VulkanReplayConsumerBase::OverrideCreateVideoSessionKHR(
    PFN_vkCreateVideoSessionKHR                                      func,
    VkResult                                                         original_result,
    const VulkanDeviceInfo*                                          device_info,
    const StructPointerDecoder<Decoded_VkVideoSessionCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*       pAllocator,
    HandlePointerDecoder<VkVideoSessionKHR>*                         pVideoSession)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfo != nullptr) && (pVideoSession != nullptr) &&
                    !pVideoSession->IsNull() && (pVideoSession->GetHandlePointer() != nullptr));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VkResult                              result = VK_SUCCESS;
    VulkanResourceAllocator::ResourceData allocator_data;
    auto                                  replay_session     = pVideoSession->GetHandlePointer();
    auto                                  capture_id         = (*pVideoSession->GetPointer());
    auto                                  replay_create_info = pCreateInfo->GetPointer();

    result = allocator->CreateVideoSession(
        replay_create_info, GetAllocationCallbacks(pAllocator), capture_id, replay_session, &allocator_data);

    if ((result == VK_SUCCESS) && (replay_create_info != nullptr) && ((*replay_session) != VK_NULL_HANDLE))
    {
        auto session_info = reinterpret_cast<VulkanVideoSessionKHRInfo*>(pVideoSession->GetConsumerData(0));
        GFXRECON_ASSERT(session_info != nullptr);

        session_info->allocator_data     = allocator_data;
        session_info->queue_family_index = replay_create_info->queueFamilyIndex;
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyVideoSessionKHR(
    PFN_vkDestroyVideoSessionKHR                               func,
    const VulkanDeviceInfo*                                    device_info,
    VulkanVideoSessionKHRInfo*                                 video_session_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    GFXRECON_ASSERT(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VkVideoSessionKHR                     session = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data;

    if (video_session_info != nullptr)
    {
        session        = video_session_info->handle;
        allocator_data = video_session_info->allocator_data;

        video_session_info->allocator_data = 0;
    }

    allocator->DestroyVideoSession(session, GetAllocationCallbacks(pAllocator), allocator_data);
}

void VulkanReplayConsumerBase::OverrideGetBufferMemoryRequirements(
    PFN_vkGetBufferMemoryRequirements                   func,
    const VulkanDeviceInfo*                             device_info,
    const VulkanBufferInfo*                             buffer_info,
    StructPointerDecoder<Decoded_VkMemoryRequirements>* pMemoryRequirements)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    GFXRECON_ASSERT(device_info != nullptr);
    GFXRECON_ASSERT(buffer_info != nullptr);
    GFXRECON_ASSERT(pMemoryRequirements != nullptr && pMemoryRequirements->GetPointer() != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    allocator->GetBufferMemoryRequirements(
        buffer_info->handle, pMemoryRequirements->GetPointer(), buffer_info->allocator_data);
}

void VulkanReplayConsumerBase::OverrideGetBufferMemoryRequirements2(
    PFN_vkGetBufferMemoryRequirements2                             func,
    const VulkanDeviceInfo*                                        device_info,
    StructPointerDecoder<Decoded_VkBufferMemoryRequirementsInfo2>* pInfo,
    StructPointerDecoder<Decoded_VkMemoryRequirements2>*           pMemoryRequirements)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    GFXRECON_ASSERT(device_info != nullptr);
    GFXRECON_ASSERT(pInfo != nullptr);
    GFXRECON_ASSERT(pMemoryRequirements != nullptr && pMemoryRequirements->GetPointer() != nullptr);

    auto decoded_info = pInfo->GetMetaStructPointer();
    GFXRECON_ASSERT(decoded_info != nullptr);

    auto buffer_info = GetObjectInfoTable().GetVkBufferInfo(decoded_info->buffer);
    GFXRECON_ASSERT(buffer_info != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    allocator->GetBufferMemoryRequirements2(
        decoded_info->decoded_value, pMemoryRequirements->GetPointer(), buffer_info->allocator_data);
}

void VulkanReplayConsumerBase::OverrideGetImageSubresourceLayout(
    PFN_vkGetImageSubresourceLayout                         func,
    const VulkanDeviceInfo*                                 device_info,
    const VulkanImageInfo*                                  image_info,
    const StructPointerDecoder<Decoded_VkImageSubresource>* pSubresource,
    StructPointerDecoder<Decoded_VkSubresourceLayout>*      pLayout)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert((device_info != nullptr) && (image_info != nullptr) && (pSubresource != nullptr) &&
           !pSubresource->IsNull() && (pLayout != nullptr) && !pLayout->IsNull() &&
           (pLayout->GetOutputPointer() != nullptr));

    auto allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    allocator->GetImageSubresourceLayout(image_info->handle,
                                         pSubresource->GetPointer(),
                                         pLayout->GetOutputPointer(),
                                         pLayout->GetPointer(),
                                         image_info->allocator_data);
}

void VulkanReplayConsumerBase::OverrideGetImageMemoryRequirements(
    PFN_vkGetImageMemoryRequirements                    func,
    const VulkanDeviceInfo*                             device_info,
    const VulkanImageInfo*                              image_info,
    StructPointerDecoder<Decoded_VkMemoryRequirements>* pMemoryRequirements)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    GFXRECON_ASSERT(device_info != nullptr);
    GFXRECON_ASSERT(image_info != nullptr);
    GFXRECON_ASSERT(pMemoryRequirements != nullptr && pMemoryRequirements->GetPointer() != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    allocator->GetImageMemoryRequirements(
        image_info->handle, pMemoryRequirements->GetPointer(), image_info->allocator_data);
}

void VulkanReplayConsumerBase::OverrideGetImageMemoryRequirements2(
    PFN_vkGetImageMemoryRequirements2                             func,
    const VulkanDeviceInfo*                                       device_info,
    StructPointerDecoder<Decoded_VkImageMemoryRequirementsInfo2>* pInfo,
    StructPointerDecoder<Decoded_VkMemoryRequirements2>*          pMemoryRequirements)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    GFXRECON_ASSERT(device_info != nullptr);
    GFXRECON_ASSERT(pInfo != nullptr)
    GFXRECON_ASSERT(pMemoryRequirements != nullptr && pMemoryRequirements->GetPointer() != nullptr);

    auto decoded_info = pInfo->GetMetaStructPointer();
    GFXRECON_ASSERT(decoded_info != nullptr);

    auto image_info = GetObjectInfoTable().GetVkImageInfo(decoded_info->image);
    GFXRECON_ASSERT(image_info != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    allocator->GetImageMemoryRequirements2(
        decoded_info->decoded_value, pMemoryRequirements->GetPointer(), image_info->allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideGetVideoSessionMemoryRequirementsKHR(
    PFN_vkGetVideoSessionMemoryRequirementsKHR                         func,
    VkResult                                                           original_result,
    const VulkanDeviceInfo*                                            device_info,
    const VulkanVideoSessionKHRInfo*                                   video_session_info,
    PointerDecoder<uint32_t>*                                          pMemoryRequirementsCount,
    StructPointerDecoder<Decoded_VkVideoSessionMemoryRequirementsKHR>* pMemoryRequirements)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    GFXRECON_ASSERT(device_info != nullptr);
    GFXRECON_ASSERT(video_session_info != nullptr);
    GFXRECON_ASSERT(pMemoryRequirementsCount != nullptr && pMemoryRequirementsCount->GetPointer() != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    return allocator->GetVideoSessionMemoryRequirementsKHR(
        video_session_info->handle,
        pMemoryRequirementsCount->GetPointer(),
        pMemoryRequirements == nullptr ? nullptr : pMemoryRequirements->GetPointer(),
        video_session_info->allocator_data);
}

static VkImageLayout GetAttachmentStencilFinalLayout(const VkAttachmentDescription&)
{
    // Overload when VkAttachmentDescription has no pNext chain, so it can never carry a separate stencil final layout.
    return VK_IMAGE_LAYOUT_UNDEFINED;
}

static VkImageLayout GetAttachmentStencilFinalLayout(const VkAttachmentDescription2& attachment_desc)
{
    const auto* stencil_layout =
        graphics::vulkan_struct_get_pnext<VkAttachmentDescriptionStencilLayout>(&attachment_desc);
    return (stencil_layout != nullptr) ? stencil_layout->stencilFinalLayout : VK_IMAGE_LAYOUT_UNDEFINED;
}

template <typename T>
void StoreAttachmentDescriptionFinalLayouts(const T* pCreateInfo, HandlePointerDecoder<VkRenderPass>* pRenderPass)
{
    GFXRECON_ASSERT(pCreateInfo->GetMetaStructPointer() != nullptr);
    uint32_t attachment_count = pCreateInfo->GetPointer()->attachmentCount;
    if (attachment_count > 0)
    {
        GFXRECON_ASSERT(pCreateInfo->GetMetaStructPointer()->pAttachments != nullptr);
        const auto* attachment_descs = pCreateInfo->GetMetaStructPointer()->pAttachments->GetPointer();
        auto        render_pass_info = reinterpret_cast<VulkanRenderPassInfo*>(pRenderPass->GetConsumerData(0));
        GFXRECON_ASSERT(render_pass_info != nullptr)

        // Save attachment descriptions to VulkanRenderPassInfo.
        render_pass_info->attachment_description_final_layouts.resize(attachment_count);
        render_pass_info->attachment_description_stencil_final_layouts.resize(attachment_count);
        for (uint32_t i = 0; i < attachment_count; ++i)
        {
            render_pass_info->attachment_description_final_layouts[i] = attachment_descs[i].finalLayout;
            render_pass_info->attachment_description_stencil_final_layouts[i] =
                GetAttachmentStencilFinalLayout(attachment_descs[i]);
        }
    }
}

VkResult VulkanReplayConsumerBase::OverrideCreateRenderPass(
    PFN_vkCreateRenderPass                                      func,
    VkResult                                                    original_result,
    const VulkanDeviceInfo*                                     device_info,
    const StructPointerDecoder<Decoded_VkRenderPassCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*  pAllocator,
    HandlePointerDecoder<VkRenderPass>*                         pRenderPass)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);
    GFXRECON_ASSERT(pCreateInfo != nullptr);

    auto result = swapchain_->CreateRenderPass(original_result,
                                               func,
                                               device_info,
                                               pCreateInfo->GetPointer(),
                                               GetAllocationCallbacks(pAllocator),
                                               pRenderPass->GetHandlePointer());

    if ((result == VK_SUCCESS) && (pCreateInfo->GetPointer() != nullptr))
    {
        StoreAttachmentDescriptionFinalLayouts(pCreateInfo, pRenderPass);
    }

    const VkRenderPassCreateInfo* create_info = pCreateInfo->GetPointer();
    auto render_pass_info = reinterpret_cast<VulkanRenderPassInfo*>(pRenderPass->GetConsumerData(0));
    assert(render_pass_info);

    // Copy attachments
    render_pass_info->attachment_descs.reserve(create_info->attachmentCount);
    for (uint32_t i = 0; i < create_info->attachmentCount; ++i)
    {
        render_pass_info->attachment_descs.push_back(create_info->pAttachments[i]);
    }

    if (original_result == VK_SUCCESS && options_.dumping_resources)
    {
        const VkRenderPassCreateInfo* create_info = pCreateInfo->GetPointer();
        size_t                        num_bytes   = graphics::vulkan_struct_deep_copy(create_info, 1, nullptr);

        render_pass_info->func_version = VulkanRenderPassInfo::kCreateRenderPass;
        render_pass_info->create_info.resize(num_bytes);
        graphics::vulkan_struct_deep_copy(create_info, 1, render_pass_info->create_info.data());
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateRenderPass2(
    PFN_vkCreateRenderPass2                                      func,
    VkResult                                                     original_result,
    const VulkanDeviceInfo*                                      device_info,
    const StructPointerDecoder<Decoded_VkRenderPassCreateInfo2>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*   pAllocator,
    HandlePointerDecoder<VkRenderPass>*                          pRenderPass)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    auto result = swapchain_->CreateRenderPass2(original_result,
                                                func,
                                                device_info,
                                                pCreateInfo->GetPointer(),
                                                GetAllocationCallbacks(pAllocator),
                                                pRenderPass->GetHandlePointer());

    if ((result == VK_SUCCESS) && (pCreateInfo->GetPointer() != nullptr))
    {
        StoreAttachmentDescriptionFinalLayouts(pCreateInfo, pRenderPass);
    }

    const VkRenderPassCreateInfo2* create_info = pCreateInfo->GetPointer();
    auto render_pass_info = reinterpret_cast<VulkanRenderPassInfo*>(pRenderPass->GetConsumerData(0));
    assert(render_pass_info);

    render_pass_info->attachment_descs.resize(create_info->attachmentCount);
    for (uint32_t i = 0; i < create_info->attachmentCount; ++i)
    {
        render_pass_info->attachment_descs[i].flags          = create_info->pAttachments[i].flags;
        render_pass_info->attachment_descs[i].format         = create_info->pAttachments[i].format;
        render_pass_info->attachment_descs[i].samples        = create_info->pAttachments[i].samples;
        render_pass_info->attachment_descs[i].loadOp         = create_info->pAttachments[i].loadOp;
        render_pass_info->attachment_descs[i].storeOp        = create_info->pAttachments[i].storeOp;
        render_pass_info->attachment_descs[i].stencilLoadOp  = create_info->pAttachments[i].stencilLoadOp;
        render_pass_info->attachment_descs[i].stencilStoreOp = create_info->pAttachments[i].stencilStoreOp;
        render_pass_info->attachment_descs[i].initialLayout  = create_info->pAttachments[i].initialLayout;
        render_pass_info->attachment_descs[i].finalLayout    = create_info->pAttachments[i].finalLayout;
    }

    if (original_result == VK_SUCCESS && options_.dumping_resources)
    {
        const VkRenderPassCreateInfo2* create_info = pCreateInfo->GetPointer();
        const size_t                   num_bytes   = graphics::vulkan_struct_deep_copy(create_info, 1, nullptr);

        render_pass_info->func_version = (func == GetDeviceTable(device_info->handle)->CreateRenderPass2)
                                             ? VulkanRenderPassInfo::kCreateRenderPass2
                                             : VulkanRenderPassInfo::kCreateRenderPass2KHR;
        render_pass_info->create_info.resize(num_bytes);
        graphics::vulkan_struct_deep_copy(create_info, 1, render_pass_info->create_info.data());
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideCmdPipelineBarrier(
    PFN_vkCmdPipelineBarrier                                   func,
    VulkanCommandBufferInfo*                                   command_buffer_info,
    VkPipelineStageFlags                                       srcStageMask,
    VkPipelineStageFlags                                       dstStageMask,
    VkDependencyFlags                                          dependencyFlags,
    uint32_t                                                   memoryBarrierCount,
    const StructPointerDecoder<Decoded_VkMemoryBarrier>*       pMemoryBarriers,
    uint32_t                                                   bufferMemoryBarrierCount,
    const StructPointerDecoder<Decoded_VkBufferMemoryBarrier>* pBufferMemoryBarriers,
    uint32_t                                                   imageMemoryBarrierCount,
    const StructPointerDecoder<Decoded_VkImageMemoryBarrier>*  pImageMemoryBarriers)
{
    swapchain_->CmdPipelineBarrier(func,
                                   command_buffer_info,
                                   srcStageMask,
                                   dstStageMask,
                                   dependencyFlags,
                                   memoryBarrierCount,
                                   pMemoryBarriers->GetPointer(),
                                   bufferMemoryBarrierCount,
                                   pBufferMemoryBarriers->GetPointer(),
                                   imageMemoryBarrierCount,
                                   pImageMemoryBarriers->GetPointer());

    UpdateTrackedImageLayoutBarriers(command_buffer_info,
                                     imageMemoryBarrierCount,
                                     pImageMemoryBarriers->GetMetaStructPointer(),
                                     pImageMemoryBarriers->GetPointer());
}

void VulkanReplayConsumerBase::OverrideCmdPipelineBarrier2(
    PFN_vkCmdPipelineBarrier2                       func,
    VulkanCommandBufferInfo*                        command_buffer_info,
    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo)
{
    swapchain_->CmdPipelineBarrier2(func, command_buffer_info, pDependencyInfo->GetPointer());

    if (pDependencyInfo != nullptr)
    {
        const auto* dependency_info_meta = pDependencyInfo->GetMetaStructPointer();
        if (dependency_info_meta->pImageMemoryBarriers != nullptr)
        {
            UpdateTrackedImageLayoutBarriers(
                command_buffer_info,
                static_cast<uint32_t>(dependency_info_meta->pImageMemoryBarriers->GetLength()),
                dependency_info_meta->pImageMemoryBarriers->GetMetaStructPointer(),
                dependency_info_meta->pImageMemoryBarriers->GetPointer());
        }
    }
}

void VulkanReplayConsumerBase::OverrideCmdPipelineBarrier2KHR(
    PFN_vkCmdPipelineBarrier2                       func,
    VulkanCommandBufferInfo*                        command_buffer_info,
    StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo)
{
    OverrideCmdPipelineBarrier2(func, command_buffer_info, pDependencyInfo);
}

void VulkanReplayConsumerBase::OverrideCmdWaitEvents(
    PFN_vkCmdWaitEvents                                        func,
    VulkanCommandBufferInfo*                                   command_buffer_info,
    uint32_t                                                   eventCount,
    HandlePointerDecoder<VkEvent>*                             pEvents,
    VkPipelineStageFlags                                       srcStageMask,
    VkPipelineStageFlags                                       dstStageMask,
    uint32_t                                                   memoryBarrierCount,
    const StructPointerDecoder<Decoded_VkMemoryBarrier>*       pMemoryBarriers,
    uint32_t                                                   bufferMemoryBarrierCount,
    const StructPointerDecoder<Decoded_VkBufferMemoryBarrier>* pBufferMemoryBarriers,
    uint32_t                                                   imageMemoryBarrierCount,
    const StructPointerDecoder<Decoded_VkImageMemoryBarrier>*  pImageMemoryBarriers)
{
    func(command_buffer_info->handle,
         eventCount,
         pEvents->GetHandlePointer(),
         srcStageMask,
         dstStageMask,
         memoryBarrierCount,
         pMemoryBarriers->GetPointer(),
         bufferMemoryBarrierCount,
         pBufferMemoryBarriers->GetPointer(),
         imageMemoryBarrierCount,
         pImageMemoryBarriers->GetPointer());

    UpdateTrackedImageLayoutBarriers(command_buffer_info,
                                     imageMemoryBarrierCount,
                                     pImageMemoryBarriers->GetMetaStructPointer(),
                                     pImageMemoryBarriers->GetPointer());
}

void VulkanReplayConsumerBase::OverrideCmdWaitEvents2(
    PFN_vkCmdWaitEvents2                                  func,
    VulkanCommandBufferInfo*                              command_buffer_info,
    uint32_t                                              eventCount,
    HandlePointerDecoder<VkEvent>*                        pEvents,
    const StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfos)
{
    func(command_buffer_info->handle, eventCount, pEvents->GetHandlePointer(), pDependencyInfos->GetPointer());

    const auto* dependency_info_meta = pDependencyInfos->GetMetaStructPointer();
    const auto* dependency_info      = pDependencyInfos->GetPointer();
    if (dependency_info_meta != nullptr && dependency_info != nullptr)
    {
        for (uint32_t i = 0; i < pDependencyInfos->GetLength(); ++i)
        {
            if (dependency_info_meta[i].pImageMemoryBarriers == nullptr)
            {
                continue;
            }

            const auto* img_barriers_meta = dependency_info_meta[i].pImageMemoryBarriers->GetMetaStructPointer();
            const auto* img_barriers      = dependency_info[i].pImageMemoryBarriers;
            if (img_barriers_meta == nullptr || img_barriers == nullptr)
            {
                continue;
            }

            UpdateTrackedImageLayoutBarriers(
                command_buffer_info, dependency_info[i].imageMemoryBarrierCount, img_barriers_meta, img_barriers);
        }
    }
}

VkResult VulkanReplayConsumerBase::OverrideCreateDescriptorUpdateTemplate(
    PFN_vkCreateDescriptorUpdateTemplate                                      func,
    VkResult                                                                  original_result,
    const VulkanDeviceInfo*                                                   device_info,
    const StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*                pAllocator,
    HandlePointerDecoder<VkDescriptorUpdateTemplate>*                         pDescriptorUpdateTemplate)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (pCreateInfo != nullptr) && (pDescriptorUpdateTemplate != nullptr) &&
           (pDescriptorUpdateTemplate->GetHandlePointer() != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    if (replay_create_info != nullptr)
    {
        // Modify the layout of the update template entries to match the tight packing performed by the trace encoding.
        // The trace encoding wrote the update template entries as a tightly packed array of VkDescriptorImageInfo
        // values, followed by an array of VkDescriptorBufferInfo values, followed by an array of VkBufferView values.
        VkDescriptorUpdateTemplateCreateInfo override_create_info = (*replay_create_info);

        std::vector<VkDescriptorUpdateTemplateEntry> entries(
            override_create_info.pDescriptorUpdateEntries,
            (override_create_info.pDescriptorUpdateEntries + override_create_info.descriptorUpdateEntryCount));

        // Count the number of values of each type.
        size_t image_info_count             = 0;
        size_t buffer_info_count            = 0;
        size_t texel_buffer_view_count      = 0;
        size_t acceleration_structure_count = 0;
        size_t inline_uniform_block_count   = 0;

        for (auto entry = entries.begin(); entry != entries.end(); ++entry)
        {
            VkDescriptorType type = entry->descriptorType;

            if ((type == VK_DESCRIPTOR_TYPE_SAMPLER) || (type == VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER) ||
                (type == VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE) || (type == VK_DESCRIPTOR_TYPE_STORAGE_IMAGE) ||
                (type == VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT))
            {
                image_info_count += entry->descriptorCount;
            }
            else if ((type == VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER) || (type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) ||
                     (type == VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC) ||
                     (type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC))
            {
                buffer_info_count += entry->descriptorCount;
            }
            else if ((type == VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER) ||
                     (type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER))
            {
                texel_buffer_view_count += entry->descriptorCount;
            }
            else if (type == VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR)
            {
                acceleration_structure_count += entry->descriptorCount;
            }
            else if (type == VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK)
            {
                inline_uniform_block_count += entry->descriptorCount;
            }
            else
            {
                assert(false);
            }
        }

        // Compute start offsets for each type.
        size_t image_info_offset        = 0;
        size_t buffer_info_offset       = image_info_count * sizeof(VkDescriptorImageInfo);
        size_t texel_buffer_view_offset = buffer_info_offset + (buffer_info_count * sizeof(VkDescriptorBufferInfo));
        size_t accel_struct_offset      = texel_buffer_view_offset + (texel_buffer_view_count * sizeof(VkBufferView));
        size_t inline_uniform_block_offset =
            accel_struct_offset + (acceleration_structure_count * sizeof(VkAccelerationStructureKHR));

        // Track descriptor image type.
        std::vector<VkDescriptorType> image_types;

        for (auto entry = entries.begin(); entry != entries.end(); ++entry)
        {
            VkDescriptorType type = entry->descriptorType;

            if ((type == VK_DESCRIPTOR_TYPE_SAMPLER) || (type == VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER) ||
                (type == VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE) || (type == VK_DESCRIPTOR_TYPE_STORAGE_IMAGE) ||
                (type == VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT))
            {
                image_types.insert(image_types.end(), entry->descriptorCount, entry->descriptorType);

                entry->stride = sizeof(VkDescriptorImageInfo);
                entry->offset = image_info_offset;
                image_info_offset += entry->descriptorCount * sizeof(VkDescriptorImageInfo);
            }
            else if ((type == VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER) || (type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) ||
                     (type == VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC) ||
                     (type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC))
            {
                entry->stride = sizeof(VkDescriptorBufferInfo);
                entry->offset = buffer_info_offset;
                buffer_info_offset += entry->descriptorCount * sizeof(VkDescriptorBufferInfo);
            }
            else if ((type == VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER) ||
                     (type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER))
            {
                entry->stride = sizeof(VkBufferView);
                entry->offset = texel_buffer_view_offset;
                texel_buffer_view_offset += entry->descriptorCount * sizeof(VkBufferView);
            }
            else if (type == VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR)
            {
                entry->stride = sizeof(VkAccelerationStructureKHR);
                entry->offset = accel_struct_offset;
                accel_struct_offset += entry->descriptorCount * sizeof(VkAccelerationStructureKHR);
            }
            else if (type == VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK)
            {
                constexpr size_t byte_stride = 1;
                entry->stride                = byte_stride;
                entry->offset                = inline_uniform_block_offset;
                inline_uniform_block_offset += entry->descriptorCount * byte_stride;
            }
            else
            {
                assert(false);
            }
        }

        override_create_info.pDescriptorUpdateEntries = entries.data();

        auto replay_template = pDescriptorUpdateTemplate->GetHandlePointer();

        VkResult result =
            func(device_info->handle, &override_create_info, GetAllocationCallbacks(pAllocator), replay_template);

        if ((result == VK_SUCCESS) && ((*replay_template) != VK_NULL_HANDLE))
        {
            auto update_template_info =
                reinterpret_cast<VulkanDescriptorUpdateTemplateInfo*>(pDescriptorUpdateTemplate->GetConsumerData(0));
            assert(update_template_info != nullptr);

            update_template_info->descriptor_image_types = std::move(image_types);
            update_template_info->entries                = std::move(entries);
        }

        return result;
    }
    else
    {
        return func(device_info->handle,
                    replay_create_info,
                    GetAllocationCallbacks(pAllocator),
                    pDescriptorUpdateTemplate->GetHandlePointer());
    }
}

void VulkanReplayConsumerBase::OverrideDestroyDescriptorUpdateTemplate(
    PFN_vkDestroyDescriptorUpdateTemplate                      func,
    const VulkanDeviceInfo*                                    device_info,
    const VulkanDescriptorUpdateTemplateInfo*                  descriptor_update_template_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    assert(device_info != nullptr);

    VkDevice                   device                     = device_info->handle;
    VkDescriptorUpdateTemplate descriptor_update_template = VK_NULL_HANDLE;

    if (descriptor_update_template_info != nullptr)
    {
        descriptor_update_template = descriptor_update_template_info->handle;
    }

    func(device, descriptor_update_template, GetAllocationCallbacks(pAllocator));
}

VkResult VulkanReplayConsumerBase::OverrideCreateShaderModule(
    PFN_vkCreateShaderModule                                      func,
    VkResult                                                      original_result,
    const VulkanDeviceInfo*                                       device_info,
    const StructPointerDecoder<Decoded_VkShaderModuleCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*    pAllocator,
    HandlePointerDecoder<VkShaderModule>*                         pShaderModule)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (pCreateInfo != nullptr) && !pCreateInfo->IsNull() &&
           (pShaderModule != nullptr) && !pShaderModule->IsNull());

    // grab pointer to our resulting info-struct
    auto* shader_module_info = reinterpret_cast<VulkanShaderModuleInfo*>(pShaderModule->GetConsumerData(0));
    GFXRECON_ASSERT(shader_module_info != nullptr);

    auto original_info = pCreateInfo->GetPointer();
    if (original_result < 0 || options_.replace_shader_dir.empty())
    {
        VkResult vk_res = func(
            device_info->handle, original_info, GetAllocationCallbacks(pAllocator), pShaderModule->GetHandlePointer());

        if (vk_res == VK_SUCCESS && UseAddressReplacement(device_info))
        {
            // check for buffer-references, issue warning
            graphics::vulkan_check_buffer_references(original_info->pCode, original_info->codeSize, shader_module_info);
        }
        return vk_res;
    }

    VkShaderModuleCreateInfo override_info = *original_info;

    // Replace shader in 'override_info'
    std::unique_ptr<char[]> file_code;
    uint64_t                handle_id = *pShaderModule->GetPointer();
    std::string             file_name = "sh" + std::to_string(handle_id);
    std::string             file_path = util::filepath::Join(options_.replace_shader_dir, file_name);

    FILE*   fp     = nullptr;
    int32_t result = util::platform::FileOpen(&fp, file_path.c_str(), "rb");
    if (result == 0)
    {
        util::platform::FileSeek(fp, 0L, util::platform::FileSeekEnd);
        size_t file_size = static_cast<size_t>(util::platform::FileTell(fp));
        file_code        = std::make_unique<char[]>(file_size);
        util::platform::FileSeek(fp, 0L, util::platform::FileSeekSet);
        util::platform::FileRead(file_code.get(), file_size, fp);
        override_info.pCode    = (uint32_t*)file_code.get();
        override_info.codeSize = file_size;
        GFXRECON_LOG_INFO("Replacement shader found: %s", file_path.c_str());
    }

    VkResult vk_res = func(
        device_info->handle, &override_info, GetAllocationCallbacks(pAllocator), pShaderModule->GetHandlePointer());

    if (vk_res == VK_SUCCESS && UseAddressReplacement(device_info))
    {
        // check for buffer-references, issue warning
        graphics::vulkan_check_buffer_references(original_info->pCode, original_info->codeSize, shader_module_info);
    }
    return vk_res;
}

VkResult VulkanReplayConsumerBase::OverrideGetPipelineCacheData(PFN_vkGetPipelineCacheData func,
                                                                VkResult                   original_result,
                                                                const VulkanDeviceInfo*    device_info,
                                                                VulkanPipelineCacheInfo*   pipeline_cache_info,
                                                                PointerDecoder<size_t>*    pDataSize,
                                                                PointerDecoder<uint8_t>*   pData)
{
    if ((options_.omit_pipeline_cache_data) || (original_result != VK_SUCCESS) || pData->GetPointer() == nullptr)
    {
        // If original result is not VK_SUCCESS, it means target title cannot get valid pipeline cache data, also means
        // there's no need to map the capture time pipeline cache data to playback time, so we can skip the call.
        //
        // If user set omit_pipeline_cache_data, it will be different for using pipeline cache data between capture and
        // playback time, we don't need to track pipeline cache data, so we also skip the call.
        //
        // If pData->GetPointer() == nullptr, it means the call is just used to get the buffer size, so we also skip the
        // call.
        return original_result;
    }
    else
    {
        // If capture/playback on same system, the pipeline cache data size should be same, otherwise it's not guarantee
        // that the cache data size is same. So here we first query the replay time cache data size, then get the cache
        // data.

        size_t*  replay_cache_data_size = pDataSize->AllocateOutputData(1);
        uint8_t* replay_cache_data      = nullptr;

        VkResult replay_result =
            func(device_info->handle, pipeline_cache_info->handle, replay_cache_data_size, nullptr);

        GFXRECON_ASSERT(replay_result == VK_SUCCESS);

        if (*replay_cache_data_size != 0)
        {
            replay_cache_data = pData->AllocateOutputData(*replay_cache_data_size);

            replay_result =
                func(device_info->handle, pipeline_cache_info->handle, replay_cache_data_size, replay_cache_data);

            GFXRECON_ASSERT(replay_result == VK_SUCCESS);

            bool new_cache_data  = true;
            auto cache_data_size = *pDataSize->GetPointer();
            auto capture_pipeline_cache_data_hash =
                gfxrecon::util::hash::GenerateCheckSum<uint32_t>(pData->GetPointer(), cache_data_size);

            auto iterator = pipeline_cache_info->pipeline_cache_data.find(capture_pipeline_cache_data_hash);
            if (iterator != pipeline_cache_info->pipeline_cache_data.end())
            {
                // We found some existing pipeline cache data has same hash, so we continue to check if it's same with
                // current pipeline cache data

                const std::vector<VulkanPipelineCacheData>& cache_data = iterator->second;

                for (auto& existing_cache_data : cache_data)
                {
                    if (cache_data_size == existing_cache_data.capture_cache_data.size())
                    {
                        if (memcmp(existing_cache_data.capture_cache_data.data(),
                                   pData->GetPointer(),
                                   cache_data_size) == 0)
                        {
                            // The pipeline cache data is not new. This is possible, by doc, two calls to
                            // vkGetPipelineCacheData with the same parameters must retrieve the same data unless a
                            // command that modifies the contents of the cache is called between them.
                            new_cache_data = false;
                            break;
                        }
                    }
                }
            }

            if (new_cache_data)
            {
                std::vector<VulkanPipelineCacheData>& item =
                    pipeline_cache_info->pipeline_cache_data[capture_pipeline_cache_data_hash];

                VulkanPipelineCacheData& pipeline_cache_data = item.emplace_back();
                pipeline_cache_data.capture_cache_data = { pData->GetPointer(), pData->GetPointer() + cache_data_size };

                size_t output_cache_data_size         = *pDataSize->GetOutputPointer();
                pipeline_cache_data.replay_cache_data = { pData->GetOutputPointer(),
                                                          pData->GetOutputPointer() + output_cache_data_size };
            }
        }
        return replay_result;
    }
}

VkResult VulkanReplayConsumerBase::OverrideCreatePipelineCache(
    PFN_vkCreatePipelineCache                                      func,
    VkResult                                                       original_result,
    const VulkanDeviceInfo*                                        device_info,
    const StructPointerDecoder<Decoded_VkPipelineCacheCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*     pAllocator,
    HandlePointerDecoder<VkPipelineCache>*                         pPipelineCache)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfo != nullptr) && (pPipelineCache != nullptr) &&
                    (pPipelineCache->GetHandlePointer() != nullptr) && (pCreateInfo->GetPointer() != nullptr));

    VkPipelineCacheCreateInfo override_create_info = *pCreateInfo->GetPointer();
    std::vector<uint8_t>      override_cache_data;
    bool                      loaded_from_file = false;

    // If pipeline cache must not be loaded
    if (options_.omit_pipeline_cache_data)
    {
        if (override_create_info.initialDataSize != 0)
        {
            omitted_pipeline_cache_data_ = true;
        }

        override_create_info.initialDataSize = 0;
        override_create_info.pInitialData    = nullptr;
    }
    else if (load_pipeline_caches_from_file)
    {
        loaded_from_file = LoadPipelineCacheFromFile(*pPipelineCache->GetPointer(), override_cache_data);
        if (loaded_from_file)
        {
            override_create_info.initialDataSize = override_cache_data.size();
            override_create_info.pInitialData    = override_cache_data.data();
        }
        else
        {
            // If capture data could not be loaded from file, do not fail, just do not use pipeline cache data. We want
            // this behaviour so that a cache can be created incrementally by loading the partial cache from the
            // previous run and feeding it to create the next cache with more data until everything is built.
            override_create_info.initialDataSize = 0;
            override_create_info.pInitialData    = nullptr;
            if (save_pipeline_caches_to_file)
            {
                tracked_pipeline_caches_.emplace(std::piecewise_construct,
                                                 std::forward_as_tuple(*pPipelineCache->GetPointer()),
                                                 std::forward_as_tuple(nullptr, VK_NULL_HANDLE, true));
            }
        }
    }
    else if ((override_create_info.pInitialData != nullptr) && (override_create_info.initialDataSize != 0))
    {
        // Make sure that we don't go down this way if we are using external cache file. Otherwise things get too
        // complicated
        GFXRECON_ASSERT(!load_pipeline_caches_from_file);

        // This vkCreatePipelineCache call has initial pipeline cache data, the data is valid for capture time,
        // but it might not be valid for replay time if considering platform/driver version change. So in the
        // following process, we'll try to find corresponding replay time pipeline cache data.
        auto capture_pipeline_cache_data_hash = gfxrecon::util::hash::GenerateCheckSum<uint32_t>(
            reinterpret_cast<const uint8_t*>(override_create_info.pInitialData), override_create_info.initialDataSize);
        size_t capture_pipeline_cache_data_size = override_create_info.initialDataSize;

        object_info_table_->VisitVkPipelineCacheInfo([&](const VulkanPipelineCacheInfo* pipeline_cache_info) {
            GFXRECON_ASSERT(pipeline_cache_info != nullptr);

            auto iterator = pipeline_cache_info->pipeline_cache_data.find(capture_pipeline_cache_data_hash);

            if (iterator != pipeline_cache_info->pipeline_cache_data.end())
            {
                // We found pipeline cache data vector which has same hash value, will continue to check if it has
                // same capture time pipeline cache data.
                auto& cache_data = iterator->second;

                for (auto& existing_cache_data : cache_data)
                {
                    if (capture_pipeline_cache_data_size == existing_cache_data.capture_cache_data.size())
                    {
                        // Target pipeline cache data has same size, we continue to check if it also has same data.
                        if (memcmp(existing_cache_data.capture_cache_data.data(),
                                   override_create_info.pInitialData,
                                   capture_pipeline_cache_data_size) == 0)
                        {
                            // Now we found the pipeline cache data, here we record its replay time data because we
                            // need this data to replace capture time cache data in the vkCreatePipelineCache call.
                            override_cache_data = existing_cache_data.replay_cache_data;
                            break;
                        }
                    }
                }
            }
        });

        if (!override_cache_data.empty())
        {
            override_create_info.initialDataSize = override_cache_data.size();
            override_create_info.pInitialData    = override_cache_data.data();
        }
        else
        {
            GFXRECON_LOG_DEBUG("There's initial pipeline cache data in VkPipelineCacheCreateInfo, but no corresponding "
                               "replay time cache data!");
            omitted_pipeline_cache_data_ = true;
        }
    }

    // compare pipelineCacheUUID for replay-device and cache-data
    const bool uuid_matches = CheckPipelineCacheUUID(device_info, &override_create_info);
    if (!uuid_matches)
    {
        GFXRECON_LOG_WARNING_ONCE("%s(): PipelineCache data was provided, but pipelineCacheUUIDs did not match. This "
                                  "requires a pipeline-recompilation and may cause unexpected delays.",
                                  __func__);
        override_create_info.pInitialData    = nullptr;
        override_create_info.initialDataSize = 0;
        omitted_pipeline_cache_data_         = true;
    }

    // Actual pipeline cache creation call
    VkResult result = func(device_info->handle,
                           &override_create_info,
                           GetAllocationCallbacks(pAllocator),
                           pPipelineCache->GetHandlePointer());

    // If we are creating a pipeline cache file, add this pipeline cache to the tracked list
    if (save_pipeline_caches_to_file && result == VK_SUCCESS)
    {
        const format::HandleId id = *pPipelineCache->GetPointer();
        const bool write_to_file  = load_save_caches_in_same_file ? (loaded_from_file ? !uuid_matches : true) : true;
        tracked_pipeline_caches_[id] =
            TrackedPipelineCache{ device_info, *pPipelineCache->GetHandlePointer(), write_to_file };
    }

    // keep track if external synchronization is required
    auto handle_info = reinterpret_cast<VulkanPipelineCacheInfo*>(pPipelineCache->GetConsumerData(0));
    handle_info->requires_external_synchronization =
        override_create_info.flags & VK_PIPELINE_CACHE_CREATE_EXTERNALLY_SYNCHRONIZED_BIT;

    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyPipelineCache(
    PFN_vkDestroyPipelineCache                                 func,
    const VulkanDeviceInfo*                                    device_info,
    const VulkanPipelineCacheInfo*                             pipeline_cache_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    assert(device_info != nullptr);

    if (pipeline_cache_info == nullptr)
    {
        func(device_info->handle, VK_NULL_HANDLE, GetAllocationCallbacks(pAllocator));
        return;
    }

    // If pipeline cache must be saved to a file
    if (save_pipeline_caches_to_file || load_pipeline_caches_from_file)
    {
        const auto cache_entry = tracked_pipeline_caches_.find(pipeline_cache_info->capture_id);
        if (cache_entry != tracked_pipeline_caches_.end())
        {
            if (save_pipeline_caches_to_file)
            {
                SavePipelineCache(pipeline_cache_info->capture_id, cache_entry->second);
            }

            tracked_pipeline_caches_.erase(cache_entry);
        }
    }

    func(device_info->handle, pipeline_cache_info->handle, GetAllocationCallbacks(pAllocator));
}

VkResult VulkanReplayConsumerBase::OverrideResetDescriptorPool(PFN_vkResetDescriptorPool  func,
                                                               VkResult                   original_result,
                                                               const VulkanDeviceInfo*    device_info,
                                                               VulkanDescriptorPoolInfo*  pool_info,
                                                               VkDescriptorPoolResetFlags flags)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (pool_info != nullptr));

    // Descriptor sets allocated from the pool are implicitly freed and must be removed from the object info table.
    for (auto child_id : pool_info->child_ids)
    {
        object_info_table_->RemoveVkDescriptorSetInfo(child_id);
    }

    pool_info->child_ids.clear();

    return func(device_info->handle, pool_info->handle, flags);
}

bool VulkanReplayConsumerBase::IsExtensionBeingFaked(const char* extension)
{
    return graphics::feature_util::IsSupportedExtension(faked_extensions_, extension);
}

VkResult VulkanReplayConsumerBase::OverrideCreateDebugReportCallbackEXT(
    PFN_vkCreateDebugReportCallbackEXT                                      func,
    VkResult                                                                original_result,
    const VulkanInstanceInfo*                                               instance_info,
    const StructPointerDecoder<Decoded_VkDebugReportCallbackCreateInfoEXT>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*              pAllocator,
    HandlePointerDecoder<VkDebugReportCallbackEXT>*                         pCallback)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr) && (pCallback != nullptr) &&
           (pCallback->GetHandlePointer() != nullptr));

    VkDebugReportCallbackCreateInfoEXT modified_create_info{};

    if (!pCreateInfo->IsNull())
    {
        modified_create_info             = (*pCreateInfo->GetPointer());
        modified_create_info.pfnCallback = NoopDebugReportCallback;
        modified_create_info.pUserData   = nullptr;
    }
    else
    {
        GFXRECON_LOG_WARNING("The vkCreateDebugReportCallbackEXT parameter pCreateInfo is NULL.");
    }

    return func(instance_info->handle,
                &modified_create_info,
                GetAllocationCallbacks(pAllocator),
                pCallback->GetHandlePointer());
}

VkResult VulkanReplayConsumerBase::OverrideCreateDebugUtilsMessengerEXT(
    PFN_vkCreateDebugUtilsMessengerEXT                                      func,
    VkResult                                                                original_result,
    const VulkanInstanceInfo*                                               instance_info,
    const StructPointerDecoder<Decoded_VkDebugUtilsMessengerCreateInfoEXT>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*              pAllocator,
    HandlePointerDecoder<VkDebugUtilsMessengerEXT>*                         pMessenger)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr) && (pMessenger != nullptr) &&
           (pMessenger->GetHandlePointer() != nullptr));

    VkDebugUtilsMessengerCreateInfoEXT modified_create_info{};
    if (!pCreateInfo->IsNull())
    {
        modified_create_info                 = (*pCreateInfo->GetPointer());
        modified_create_info.pfnUserCallback = NoopDebugUtilsCallback;
        modified_create_info.pUserData       = nullptr;
    }
    else
    {
        GFXRECON_LOG_WARNING("The vkCreateDebugUtilsMessengerEXT parameter pCreateInfo is NULL.");
    }

    return func(instance_info->handle,
                &modified_create_info,
                GetAllocationCallbacks(pAllocator),
                pMessenger->GetHandlePointer());
}

uintptr_t VulkanReplayConsumerBase::GetObjectAllocatorData(VkObjectType object_type, format::HandleId handle_id)
{
    switch (object_type)
    {
        case VK_OBJECT_TYPE_DEVICE_MEMORY:
            return GetObjectInfoTable().GetVkDeviceMemoryInfo(handle_id)->allocator_data;
        case VK_OBJECT_TYPE_BUFFER:
            return GetObjectInfoTable().GetVkBufferInfo(handle_id)->allocator_data;
        case VK_OBJECT_TYPE_IMAGE:
            return GetObjectInfoTable().GetVkImageInfo(handle_id)->allocator_data;
        case VK_OBJECT_TYPE_VIDEO_SESSION_KHR:
            return GetObjectInfoTable().GetVkVideoSessionKHRInfo(handle_id)->allocator_data;
        case VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_NV:
            return GetObjectInfoTable().GetVkAccelerationStructureNVInfo(handle_id)->allocator_data;
        default:
            return 0;
    }
}

VkResult VulkanReplayConsumerBase::OverrideSetDebugUtilsObjectNameEXT(
    PFN_vkSetDebugUtilsObjectNameEXT                             func,
    const VkResult                                               original_result,
    const VulkanDeviceInfo*                                      device_info,
    StructPointerDecoder<Decoded_VkDebugUtilsObjectNameInfoEXT>* name_info)
{
    GFXRECON_ASSERT(device_info != nullptr);
    GFXRECON_ASSERT(name_info != nullptr);

    VulkanResourceAllocator* allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    Decoded_VkDebugUtilsObjectNameInfoEXT* meta_info = name_info->GetMetaStructPointer();
    GFXRECON_ASSERT(meta_info != nullptr);

    VkDebugUtilsObjectNameInfoEXT* info = meta_info->decoded_value;
    GFXRECON_ASSERT(info != nullptr);

    // for images, extract debug-name, potentially use image as present-override
    if (info->objectType == VK_OBJECT_TYPE_IMAGE && info->pObjectName != nullptr)
    {
        // correct referenced handle in info
        MapStructHandles(meta_info, GetObjectInfoTable());

        // reverse lookup of handle-id
        if (auto img_id_it = image_handle_id_map_.find((VkImage)info->objectHandle);
            img_id_it != image_handle_id_map_.end())
        {
            format::HandleId handle_id = img_id_it->second;

            if (auto* img_info = object_info_table_->GetVkImageInfo(handle_id))
            {
                // keep track of debug-utils name
                img_info->debug_utils_name = info->pObjectName;

                // hook for identifying potential swapchain-override VkImage
                if (!options_.present_override_image_name.empty() &&
                    strstr(info->pObjectName, options_.present_override_image_name.c_str()) &&
                    !vkuFormatIsDepthOrStencil(img_info->format))
                {
                    if (present_override_image_id_ != format::kNullHandleId)
                    {
                        // wait for existing present-override
                        WaitDevicesIdle();
                    }

                    GFXRECON_LOG_INFO("Replay is using swapchain-image override: %s - handle-id: %" PRIu64 "",
                                      info->pObjectName,
                                      handle_id);
                    present_override_image_id_ = handle_id;
                }
            }
        }
    }

    // a VkPipeline is currently being compiled asynchronously -> defer setting the debug-name
    if (info->objectType == VK_OBJECT_TYPE_PIPELINE && IsUsedByAsyncTask(meta_info->objectHandle))
    {
        format::HandleId     pipeline_id = meta_info->objectHandle;
        size_t               info_size   = graphics::vulkan_struct_deep_copy(info, 1, nullptr);
        std::vector<uint8_t> info_copy(info_size);
        graphics::vulkan_struct_deep_copy(info, 1, info_copy.data());
        async_tracked_handles_[pipeline_id].post_build_fn = [this,
                                                             device = device_info->handle,
                                                             pipeline_id,
                                                             func,
                                                             info_copy = std::move(info_copy),
                                                             original_result]() mutable {
            auto* info = reinterpret_cast<VkDebugUtilsObjectNameInfoEXT*>(info_copy.data());

            // correct referenced handle in info. this would sync, but task is already done
            VkPipeline pipeline = handle_mapping::MapHandle<VulkanPipelineInfo>(
                pipeline_id, GetObjectInfoTable(), &CommonObjectInfoTable::GetVkPipelineInfo);
            GFXRECON_ASSERT(pipeline != VK_NULL_HANDLE);
            info->objectHandle = (uint64_t)pipeline;

            VkResult result = func(device, info);

            if (result != original_result)
            {
                GFXRECON_LOG_WARNING("VkDebugUtilsObjectNameInfoEXT was deferred for VkPipeline: %d - result: '%d' "
                                     "does not match original: '%d'",
                                     pipeline_id,
                                     result,
                                     original_result);
            }
        };
        return original_result;
    }

    // correct referenced handle in info
    MapStructHandles(meta_info, GetObjectInfoTable());

    uintptr_t allocator_data = GetObjectAllocatorData(info->objectType, meta_info->objectHandle);

    if (allocator_data != 0)
    {
        // depending on which allocator is used, the call might get deferred until resources are actually bound
        return allocator->SetDebugUtilsObjectNameEXT(device_info->handle, info, allocator_data);
    }
    return func(device_info->handle, info);
}

VkResult VulkanReplayConsumerBase::OverrideSetDebugUtilsObjectTagEXT(
    PFN_vkSetDebugUtilsObjectTagEXT                             func,
    const VkResult                                              original_result,
    const VulkanDeviceInfo*                                     device_info,
    StructPointerDecoder<Decoded_VkDebugUtilsObjectTagInfoEXT>* tag_info)
{
    GFXRECON_ASSERT(device_info != nullptr);
    GFXRECON_ASSERT(tag_info != nullptr);

    VulkanResourceAllocator* allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    Decoded_VkDebugUtilsObjectTagInfoEXT* meta_info = tag_info->GetMetaStructPointer();
    GFXRECON_ASSERT(meta_info != nullptr);

    VkDebugUtilsObjectTagInfoEXT* info = meta_info->decoded_value;
    GFXRECON_ASSERT(info != nullptr);

    uintptr_t allocator_data = GetObjectAllocatorData(info->objectType, meta_info->objectHandle);

    if (allocator_data != 0)
    {
        // depending on which allocator is used, the call might get deferred until resources are actually bound
        return allocator->SetDebugUtilsObjectTagEXT(device_info->handle, info, allocator_data);
    }
    return func(device_info->handle, info);
}

void VulkanReplayConsumerBase::OverrideGetPhysicalDeviceQueueFamilyProperties(
    PFN_vkGetPhysicalDeviceQueueFamilyProperties           func,
    decode::VulkanPhysicalDeviceInfo*                      physical_device_info,
    PointerDecoder<uint32_t>*                              pQueueFamilyPropertyCount,
    StructPointerDecoder<Decoded_VkQueueFamilyProperties>* pQueueFamilyProperties)
{
    GFXRECON_ASSERT(physical_device_info != nullptr);

    func(physical_device_info->handle,
         pQueueFamilyPropertyCount->GetOutputPointer(),
         pQueueFamilyProperties->GetOutputPointer());

    // retain the capture-time properties, they describe what the application asked for
    const uint32_t*                capture_count      = pQueueFamilyPropertyCount->GetPointer();
    const VkQueueFamilyProperties* capture_properties = pQueueFamilyProperties->GetPointer();

    if (capture_count != nullptr && capture_properties != nullptr)
    {
        physical_device_info->capture_queue_family_properties = { capture_properties,
                                                                  capture_properties + *capture_count };
    }
}

void VulkanReplayConsumerBase::OverrideGetPhysicalDeviceQueueFamilyProperties2(
    PFN_vkGetPhysicalDeviceQueueFamilyProperties2           func,
    decode::VulkanPhysicalDeviceInfo*                       physical_device_info,
    PointerDecoder<uint32_t>*                               pQueueFamilyPropertyCount,
    StructPointerDecoder<Decoded_VkQueueFamilyProperties2>* pQueueFamilyProperties)
{
    GFXRECON_ASSERT(physical_device_info != nullptr);

    func(physical_device_info->handle,
         pQueueFamilyPropertyCount->GetOutputPointer(),
         pQueueFamilyProperties->GetOutputPointer());

    // retain the capture-time properties, they describe what the application asked for
    const uint32_t*                 capture_count      = pQueueFamilyPropertyCount->GetPointer();
    const VkQueueFamilyProperties2* capture_properties = pQueueFamilyProperties->GetPointer();

    if (capture_count != nullptr && capture_properties != nullptr)
    {
        auto& properties = physical_device_info->capture_queue_family_properties;
        properties.clear();
        properties.reserve(*capture_count);

        for (uint32_t i = 0; i < *capture_count; ++i)
        {
            properties.push_back(capture_properties[i].queueFamilyProperties);
        }
    }
}

VkResult VulkanReplayConsumerBase::OverrideGetPhysicalDeviceSurfaceFormatsKHR(
    PFN_vkGetPhysicalDeviceSurfaceFormatsKHR          func,
    VkResult                                          original_result,
    decode::VulkanPhysicalDeviceInfo*                 physical_device_info,
    decode::VulkanSurfaceKHRInfo*                     surface_info,
    PointerDecoder<uint32_t>*                         pSurfaceFormatCount,
    StructPointerDecoder<Decoded_VkSurfaceFormatKHR>* pSurfaceFormats)
{
    GFXRECON_ASSERT(physical_device_info != nullptr && surface_info != nullptr);

    uint32_t*           surface_format_count = pSurfaceFormatCount->GetOutputPointer();
    VkSurfaceFormatKHR* surface_formats      = pSurfaceFormats->GetOutputPointer();

    VkResult result = func(physical_device_info->handle, surface_info->handle, surface_format_count, surface_formats);

    if (surface_formats != nullptr && result == VK_SUCCESS && *surface_format_count > 0)
    {
        physical_device_info->surface_formats = { surface_formats, surface_formats + *surface_format_count };
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideGetPhysicalDeviceSurfaceFormats2KHR(
    PFN_vkGetPhysicalDeviceSurfaceFormats2KHR                      func,
    VkResult                                                       original_result,
    decode::VulkanPhysicalDeviceInfo*                              physical_device_info,
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR>* surface_info,
    PointerDecoder<uint32_t>*                                      pSurfaceFormatCount,
    StructPointerDecoder<Decoded_VkSurfaceFormat2KHR>*             pSurfaceFormats)
{
    GFXRECON_ASSERT(physical_device_info != nullptr && surface_info != nullptr);

    uint32_t*            surface_format_count = pSurfaceFormatCount->GetOutputPointer();
    VkSurfaceFormat2KHR* surface_formats      = pSurfaceFormats->GetOutputPointer();

    VkResult result =
        func(physical_device_info->handle, surface_info->GetPointer(), surface_format_count, surface_formats);

    if (surface_formats != nullptr && result == VK_SUCCESS && *surface_format_count > 0)
    {
        // init optional value
        physical_device_info->surface_formats.emplace();

        for (uint32_t i = 0; i < *surface_format_count; ++i)
        {
            physical_device_info->surface_formats->push_back(surface_formats[i].surfaceFormat);
        }
    }
    return result;
}

// Drops present id2/wait2 swapchain flags the replay device or surface lacks, e.g. a headless surface.
static void DropUnsupportedPresentId2Flags(const VulkanDeviceInfo*              device_info,
                                           VkPhysicalDevice                     physical_device,
                                           const VulkanInstanceInfo*            instance_info,
                                           const graphics::VulkanInstanceTable* instance_table,
                                           VkSwapchainCreateInfoKHR*            create_info)
{
    constexpr VkSwapchainCreateFlagsKHR kPresentId2Flags =
        VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR | VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR;

    if ((create_info->flags & kPresentId2Flags) == 0)
    {
        return;
    }

    bool present_id2_supported =
        device_info->version_extension_info.IsExtensionAvailable(VK_KHR_PRESENT_ID_2_EXTENSION_NAME);
    bool present_wait2_supported =
        device_info->version_extension_info.IsExtensionAvailable(VK_KHR_PRESENT_WAIT_2_EXTENSION_NAME);

    // Both extensions require VK_KHR_get_surface_capabilities2.
    if ((present_id2_supported || present_wait2_supported) &&
        instance_info->util_info.IsEnabledExtension(VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME))
    {
        VkSurfaceCapabilitiesPresentWait2KHR present_wait2_caps{
            VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_WAIT_2_KHR
        };
        VkSurfaceCapabilitiesPresentId2KHR present_id2_caps{ VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_ID_2_KHR,
                                                             &present_wait2_caps };
        VkSurfaceCapabilities2KHR       surface_caps{ VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR, &present_id2_caps };
        VkPhysicalDeviceSurfaceInfo2KHR surface_info{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR };
        surface_info.surface = create_info->surface;

        util::MarkInjectedCommandsHelper mark_injected_commands_helper;
        const VkResult                   result =
            instance_table->GetPhysicalDeviceSurfaceCapabilities2KHR(physical_device, &surface_info, &surface_caps);

        present_id2_supported = present_id2_supported && (result == VK_SUCCESS) && present_id2_caps.presentId2Supported;
        present_wait2_supported =
            present_wait2_supported && (result == VK_SUCCESS) && present_wait2_caps.presentWait2Supported;
    }
    else
    {
        present_id2_supported   = false;
        present_wait2_supported = false;
    }

    // VK_KHR_present_wait2 waits on the IDs VK_KHR_present_id2 attaches to presents.
    present_wait2_supported = present_wait2_supported && present_id2_supported;

    if (!present_id2_supported && ((create_info->flags & VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR) != 0))
    {
        GFXRECON_LOG_WARNING_ONCE("The replay surface does not support VK_KHR_present_id2. Replay will create "
                                  "swapchains without VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR and omit present IDs.");
        create_info->flags &= ~VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR;
    }

    if (!present_wait2_supported && ((create_info->flags & VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR) != 0))
    {
        GFXRECON_LOG_WARNING_ONCE("The replay surface does not support VK_KHR_present_wait2. Replay will create "
                                  "swapchains without VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR and skip "
                                  "vkWaitForPresent2KHR.");
        create_info->flags &= ~VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR;
    }
}

static constexpr uint32_t kReplayPresentTimingQueueSize = 16;

VkResult VulkanReplayConsumerBase::OverrideCreateSwapchainKHR(
    PFN_vkCreateSwapchainKHR                                      func,
    VkResult                                                      original_result,
    VulkanDeviceInfo*                                             device_info,
    const StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*    pAllocator,
    HandlePointerDecoder<VkSwapchainKHR>*                         pSwapchain)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (pCreateInfo != nullptr) && !pCreateInfo->IsNull() && (pSwapchain != nullptr) &&
           !pSwapchain->IsNull() && (pSwapchain->GetHandlePointer() != nullptr));

    VkResult result             = VK_SUCCESS;
    auto     replay_create_info = pCreateInfo->GetPointer();
    GFXRECON_ASSERT(replay_create_info != nullptr);
    VkSwapchainKHR* replay_swapchain = pSwapchain->GetHandlePointer();
    auto*           swapchain_info   = reinterpret_cast<VulkanSwapchainKHRInfo*>(pSwapchain->GetConsumerData(0));
    GFXRECON_ASSERT(swapchain_info != nullptr);

    VkSwapchainCreateInfoKHR modified_create_info = (*replay_create_info);

    // might be passed via pNext-chain
    std::optional<VkImageFormatListCreateInfo> format_list_create_info;
    constexpr VkFormat fallback_color_formats[2] = { VK_FORMAT_B8G8R8A8_UNORM, VK_FORMAT_B8G8R8A8_SRGB };

    // Ignore swapchain creation if surface creation was skipped when rendering is restricted to a specific surface.
    if (replay_create_info->surface != VK_NULL_HANDLE)
    {
        // Ensure that the window has been resized properly.  For Android, this ensures that we will set the proper
        // screen orientation when the swapchain pre-transform specifies a 90 or 270 degree rotation for older files
        // that do not include a ResizeWindowCmd2 command.
        auto meta_info = pCreateInfo->GetMetaStructPointer();
        if (meta_info != nullptr)
        {
            SetSwapchainWindowSize(meta_info);

            const auto surface_info = object_info_table_->GetVkSurfaceKHRInfo(meta_info->surface);

            if (surface_info && (surface_info->window != nullptr))
            {
                VkExtent2D window_size = surface_info->window->GetSize();

                if ((window_size.width != modified_create_info.imageExtent.width ||
                     window_size.height != modified_create_info.imageExtent.height) &&
                    !(window_size.width == 0 && window_size.height == 0))
                {
                    GFXRECON_LOG_WARNING(
                        "Could not resize window to (%u, %u). Instead, window was resized to (%u, %u). Swapchain will "
                        "be resized accordingly, but bugs might occur. Using virtual swapchain should mitigate those "
                        "bugs.",
                        modified_create_info.imageExtent.width,
                        modified_create_info.imageExtent.height,
                        window_size.width,
                        window_size.height);

                    modified_create_info.imageExtent = window_size;
                }
            }
        }

        ProcessSwapchainFullScreenExclusiveInfo(pCreateInfo->GetMetaStructPointer());

        if (screenshot_controller_ != nullptr || options_.dumping_resources)
        {
            // Screenshots and/or dump resources are active, so ensure that swapchain images can be used as a transfer
            // source.
            modified_create_info.imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
        }

        bool                      colorspace_extension_used_unsupported = false;
        VulkanPhysicalDeviceInfo* physical_device_info =
            object_info_table_->GetVkPhysicalDeviceInfo(device_info->parent_id);
        VulkanInstanceInfo* instance_info  = object_info_table_->GetVkInstanceInfo(physical_device_info->parent_id);
        const auto          instance_table = GetInstanceTable(instance_info->handle);

        auto colorspace_extension_map_iterator = kColorSpaceExtensionMap.find(replay_create_info->imageColorSpace);
        if (colorspace_extension_map_iterator != kColorSpaceExtensionMap.end())
        {
            auto supported_extension_iterator = std::find(instance_info->util_info.enabled_extensions.begin(),
                                                          instance_info->util_info.enabled_extensions.end(),
                                                          colorspace_extension_map_iterator->second);
            colorspace_extension_used_unsupported =
                supported_extension_iterator == instance_info->util_info.enabled_extensions.end();
        }

        // If supported surface formats were not queried before, query them now
        if (!physical_device_info->surface_formats && options_.swapchain_option != util::SwapchainOption::kOffscreen)
        {
            util::MarkInjectedCommandsHelper mark_injected_commands_helper;
            uint32_t                         surface_format_count = 0;
            auto                             result               = instance_table->GetPhysicalDeviceSurfaceFormatsKHR(
                physical_device_info->handle, modified_create_info.surface, &surface_format_count, nullptr);
            if (result == VK_SUCCESS && surface_format_count > 0)
            {
                physical_device_info->surface_formats =
                    std::make_optional<std::vector<VkSurfaceFormatKHR>>(surface_format_count);
                result =
                    instance_table->GetPhysicalDeviceSurfaceFormatsKHR(physical_device_info->handle,
                                                                       modified_create_info.surface,
                                                                       &surface_format_count,
                                                                       physical_device_info->surface_formats->data());
                if (result == VK_SUCCESS || result == VK_INCOMPLETE)
                {
                    physical_device_info->surface_formats->resize(surface_format_count);
                }
                else
                {
                    physical_device_info->surface_formats.reset();
                }
            }
        }

        // check if 'replay_create_info->imageFormat' is supported,
        // do nothing if we got no information about available surfaces
        bool surface_format_supported = !physical_device_info->surface_formats;
        if (physical_device_info->surface_formats)
        {
            for (const auto& supported : *physical_device_info->surface_formats)
            {
                if (supported.format == replay_create_info->imageFormat)
                {
                    surface_format_supported = true;
                    break;
                }
            }
        }

        if (!surface_format_supported)
        {
            // handle VK_KHR_swapchain_mutable_format
            if (modified_create_info.flags & VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR)
            {
                if (auto* format_list_pnext =
                        graphics::vulkan_struct_get_pnext<VkImageFormatListCreateInfo>(&modified_create_info))
                {
                    const auto* view_formats     = format_list_pnext->pViewFormats;
                    const auto* view_formats_end = view_formats + format_list_pnext->viewFormatCount;
                    bool        mutable_srgb     = std::any_of(view_formats, view_formats_end, vkuFormatIsSRGB);

                    // overwrite existing VkImageFormatListCreateInfo
                    format_list_create_info                  = *format_list_pnext;
                    format_list_create_info->viewFormatCount = mutable_srgb ? 2 : 1;
                    format_list_create_info->pViewFormats    = fallback_color_formats;
                    graphics::vulkan_struct_add_pnext<VkImageFormatListCreateInfo>(&modified_create_info,
                                                                                   &format_list_create_info.value());
                }
            }

            // fallback to a supported surface-format
            const VkFormat fallback_format = SelectFallbackSurfaceFormat(
                *physical_device_info->surface_formats, vkuFormatIsSRGB(replay_create_info->imageFormat));

            modified_create_info.imageFormat = fallback_format;
            GFXRECON_LOG_WARNING_ONCE("Replay adjusted unsupported surface imageFormat (%s -> %s)",
                                      util::ToString<VkFormat>(replay_create_info->imageFormat).c_str(),
                                      util::ToString<VkFormat>(fallback_format).c_str());
        }

        if (colorspace_extension_used_unsupported)
        {
            if (options_.use_colorspace_fallback)
            {
                modified_create_info.imageColorSpace = VkColorSpaceKHR::VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
                GFXRECON_LOG_INFO("Forcing supported color space for swapchain (ID = %" PRIu64 ")",
                                  swapchain_info->capture_id);
            }
            else
            {
                GFXRECON_LOG_ERROR("Swapchain (ID = %" PRIu64
                                   ") uses color space provided by unsupported VK_EXT_swapchain_colorspace",
                                   swapchain_info->capture_id);
            }
        }

        if (auto* compression_control =
                graphics::vulkan_struct_get_pnext<VkImageCompressionControlEXT>(&modified_create_info))
        {
            swapchain_info->compression_control = std::make_shared<VkImageCompressionControlEXT>(*compression_control);
            VkImageCompressionControlEXT* copy_target = swapchain_info->compression_control.get();
            copy_target->pNext                        = nullptr;

            // If the fixed rate flags are present, then create a copy for the internal version of
            // the structure used to pass to swapchain image creation.
            if (compression_control->compressionControlPlaneCount > 0 &&
                compression_control->pFixedRateFlags != nullptr)
            {
                std::copy(compression_control->pFixedRateFlags,
                          compression_control->pFixedRateFlags + compression_control->compressionControlPlaneCount,
                          std::back_inserter(swapchain_info->compression_fixed_rate_flags));
                copy_target->pFixedRateFlags = swapchain_info->compression_fixed_rate_flags.data();
            }
            else
            {
                // Set everything as if the count was 0 because it could only get here if there was
                // nothing in it already, or there was no valid data.
                copy_target->compressionControlPlaneCount = 0;
                copy_target->pFixedRateFlags              = nullptr;
                swapchain_info->compression_fixed_rate_flags.clear();
            }
        }

        // If replaying with `--swapchain offscreen`, present mode cannot be queried because
        // modified_create_info.surface is a placeholder, but we can just "comment the option out" because the present
        // mode doesn't matter when using the offscreen swapchain anyway
        if (options_.swapchain_option != util::SwapchainOption::kOffscreen)
        {
            VkPresentModeKHR present_mode = modified_create_info.presentMode;
            switch (options_.present_mode_option)
            {
                case util::PresentModeOption::kImmediate:
                    present_mode = VK_PRESENT_MODE_IMMEDIATE_KHR;
                    break;
                case util::PresentModeOption::kMailbox:
                    present_mode = VK_PRESENT_MODE_MAILBOX_KHR;
                    break;
                case util::PresentModeOption::kFifo:
                    present_mode = VK_PRESENT_MODE_FIFO_KHR;
                    break;
                case util::PresentModeOption::kFifoRelaxed:
                    present_mode = VK_PRESENT_MODE_FIFO_RELAXED_KHR;
                    break;
                default:
                    // If something else, just leave it untouched.
                    break;
            }

            util::MarkInjectedCommandsHelper mark_injected_commands_helper;

            uint32_t present_mode_count = 0;
            instance_table->GetPhysicalDeviceSurfacePresentModesKHR(
                physical_device_info->handle, modified_create_info.surface, &present_mode_count, nullptr);

            std::vector<VkPresentModeKHR> supported_present_modes(present_mode_count);
            instance_table->GetPhysicalDeviceSurfacePresentModesKHR(physical_device_info->handle,
                                                                    modified_create_info.surface,
                                                                    &present_mode_count,
                                                                    supported_present_modes.data());

            bool is_supported =
                std::find(supported_present_modes.begin(), supported_present_modes.end(), present_mode) !=
                supported_present_modes.end();

            if (is_supported)
            {
                modified_create_info.presentMode = present_mode;
            }
            else
            {
                GFXRECON_LOG_WARNING("Swapchain (ID = %" PRIu64
                                     ") present mode `%s` is not supported by the replay device. Replay will "
                                     "continue using `VK_PRESENT_MODE_FIFO_KHR`.",
                                     *pSwapchain->GetPointer(),
                                     util::ToString<VkPresentModeKHR>(present_mode).c_str());

                modified_create_info.presentMode = VK_PRESENT_MODE_FIFO_KHR;
            }

            // Query the GPU the device was created on. physical_device_info->handle can be stale after --gpu if the
            // capture enumerates physical devices again.
            DropUnsupportedPresentId2Flags(
                device_info, device_info->parent, instance_info, instance_table, &modified_create_info);
        }

        result = swapchain_->CreateSwapchainKHR(original_result,
                                                func,
                                                device_info,
                                                &modified_create_info,
                                                GetAllocationCallbacks(pAllocator),
                                                pSwapchain,
                                                GetInjectedDeviceCalls(device_info->handle));

        // Trimmed captures may omit the queue size set before capture started.
        if (loading_trim_state_ && (result == VK_SUCCESS) && (*replay_swapchain != VK_NULL_HANDLE) &&
            (options_.swapchain_option != util::SwapchainOption::kOffscreen) &&
            ((modified_create_info.flags & VK_SWAPCHAIN_CREATE_PRESENT_TIMING_BIT_EXT) != 0))
        {
            auto device_table = GetInjectedDeviceCalls(device_info->handle);
            auto injected     = device_table.Open();
            if (injected->SetSwapchainPresentTimingQueueSizeEXT != nullptr)
            {
                const VkResult timing_result = injected->SetSwapchainPresentTimingQueueSizeEXT(
                    device_info->handle, *replay_swapchain, kReplayPresentTimingQueueSize);
                if (timing_result != VK_SUCCESS)
                {
                    GFXRECON_LOG_WARNING("Failed to initialize the present timing queue: %d",
                                         static_cast<int>(timing_result));
                }
            }
        }
    }
    else
    {
        GFXRECON_LOG_INFO("Skipping creation for swapchain (ID = %" PRIu64 "), which is backed by a disabled surface",
                          swapchain_info->capture_id);

        // Set fax handle data to find uncreated swapchain later.
        // Possible colision of handles from driver, but should not occur starting with uint max.
        static format::HandleId dummy_handle = std::numeric_limits<uint64_t>::max();
        (*replay_swapchain)                  = format::FromHandleId<VkSwapchainKHR>(dummy_handle);
        --dummy_handle;

        swapchain_info->surface    = VK_NULL_HANDLE;
        swapchain_info->surface_id = format::kNullHandleId;
    }

    swapchain_info->image_flags = modified_create_info.flags;
    swapchain_info->present_id2_enabled =
        (replay_create_info->surface != VK_NULL_HANDLE) &&
        ((modified_create_info.flags & VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR) != 0);
    swapchain_info->present_wait2_enabled =
        (replay_create_info->surface != VK_NULL_HANDLE) &&
        ((modified_create_info.flags & VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR) != 0);
    swapchain_info->last_present_id    = 0;
    swapchain_info->image_array_layers = modified_create_info.imageArrayLayers;
    swapchain_info->image_usage        = modified_create_info.imageUsage;
    swapchain_info->image_sharing_mode = modified_create_info.imageSharingMode;
    swapchain_info->device_info        = device_info;
    swapchain_info->width              = modified_create_info.imageExtent.width;
    swapchain_info->height             = modified_create_info.imageExtent.height;
    swapchain_info->format             = modified_create_info.imageFormat;

    if (const auto* format_list = graphics::vulkan_struct_get_pnext<VkImageFormatListCreateInfo>(replay_create_info);
        format_list != nullptr && format_list->viewFormatCount > 0)
    {
        swapchain_info->supported_view_formats.assign(format_list->pViewFormats,
                                                      format_list->pViewFormats + format_list->viewFormatCount);
    }

    // Track the application's original intended pre-transform instead of modified_create_info.preTransform.
    // When replaying Android traces on Desktop, the WSI layer may override the transform to IDENTITY since Desktop
    // surfaces often don't support rotation. However, the captured drawing commands remain rotated, so we must
    // save the original transform to ensure screenshots are correctly un-rotated during Desktop playback.
    swapchain_info->pre_transform = replay_create_info->preTransform;

    if ((result == VK_SUCCESS) && ((*replay_swapchain) != VK_NULL_HANDLE))
    {
        if ((replay_create_info->imageSharingMode == VK_SHARING_MODE_CONCURRENT) &&
            (replay_create_info->queueFamilyIndexCount > 0) && (replay_create_info->pQueueFamilyIndices != nullptr))
        {
            swapchain_info->queue_family_indices.resize(replay_create_info->queueFamilyIndexCount);
            std::memcpy(swapchain_info->queue_family_indices.data(),
                        replay_create_info->pQueueFamilyIndices,
                        sizeof(uint32_t) * replay_create_info->queueFamilyIndexCount);
        }
        else
        {
            swapchain_info->queue_family_indices.clear();
            swapchain_info->queue_family_indices.emplace_back(0);
        }

        swapchain_info->surface    = replay_create_info->surface;
        swapchain_info->surface_id = pCreateInfo->GetMetaStructPointer()->surface;
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateSharedSwapchainsKHR(
    PFN_vkCreateSharedSwapchainsKHR                               func,
    VkResult                                                      original_result,
    VulkanDeviceInfo*                                             device_info,
    uint32_t                                                      swapchainCount,
    const StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR>* pCreateInfos,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*    pAllocator,
    HandlePointerDecoder<VkSwapchainKHR>*                         pSwapchains)
{
    // TODO: It should do something similar to OverrideCreateSwapchainKHR.
    GFXRECON_LOG_ERROR("vkCreateSharedSwapchainsKHR is unsupported");
    return func(device_info->handle,
                swapchainCount,
                pCreateInfos->GetPointer(),
                GetAllocationCallbacks(pAllocator),
                pSwapchains->GetHandlePointer());
}

void VulkanReplayConsumerBase::OverrideDestroySwapchainKHR(
    PFN_vkDestroySwapchainKHR                                  func,
    VulkanDeviceInfo*                                          device_info,
    VulkanSwapchainKHRInfo*                                    swapchain_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    // Delete backed images of dummy swapchain.
    if ((swapchain_info != nullptr) && (swapchain_info->surface == VK_NULL_HANDLE))
    {
        auto allocator = device_info->allocator.get();
        assert(allocator != nullptr);

        for (const VulkanImageInfo& image_info : swapchain_info->image_infos)
        {
            allocator->DestroyImageDirect(image_info.handle, nullptr, image_info.allocator_data);
            allocator->FreeMemoryDirect(image_info.memory, nullptr, image_info.memory_allocator_data);
        }
    }
    else
    {
        swapchain_->DestroySwapchainKHR(func, device_info, swapchain_info, GetAllocationCallbacks(pAllocator));
    }

    // These images are owned by the swapchain and are destroyed along with it, but Process_vkDestroySwapchainKHR only
    // removes the swapchain entry. Drop the image entries here so that the table does not accumulate infos holding
    // destroyed VkImage handles.
    if (swapchain_info != nullptr)
    {
        std::vector<format::HandleId> image_ids;
        object_info_table_->VisitVkImageInfo([&image_ids, swapchain_info](const VulkanImageInfo* image_info) {
            if (image_info->swapchain_id == swapchain_info->capture_id)
            {
                image_ids.push_back(image_info->capture_id);
            }
        });

        for (format::HandleId image_id : image_ids)
        {
            object_info_table_->RemoveVkImageInfo(image_id);
        }
    }
}

VkResult VulkanReplayConsumerBase::OverrideGetSwapchainImagesKHR(PFN_vkGetSwapchainImagesKHR    func,
                                                                 VkResult                       original_result,
                                                                 const VulkanDeviceInfo*        device_info,
                                                                 VulkanSwapchainKHRInfo*        swapchain_info,
                                                                 PointerDecoder<uint32_t>*      pSwapchainImageCount,
                                                                 HandlePointerDecoder<VkImage>* pSwapchainImages)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    assert((device_info != nullptr) && (swapchain_info != nullptr) && (pSwapchainImageCount != nullptr) &&
           !pSwapchainImageCount->IsNull() && (pSwapchainImages != nullptr));

    VkResult result              = original_result;
    auto     replay_image_count  = pSwapchainImageCount->GetOutputPointer();
    auto     replay_images       = pSwapchainImages->GetHandlePointer();
    uint32_t capture_image_count = *pSwapchainImageCount->GetPointer();

    // Handle if swapchain was never created due to surface-index being skipped
    if (swapchain_info->surface == VK_NULL_HANDLE)
    {
        if (replay_images == nullptr)
        {
            // Set the image count from data saved in trace file.
            (*replay_image_count) = capture_image_count;
        }
        else
        {
            // Create an image for the null swapchain.  Based on vkspec.html#swapchain-wsi-image-create-info.
            VkImageCreateInfo image_create_info = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
            image_create_info.pNext             = nullptr;
            image_create_info.flags             = 0;
            image_create_info.imageType         = VK_IMAGE_TYPE_2D;
            image_create_info.format            = swapchain_info->format;
            image_create_info.extent            = { swapchain_info->width, swapchain_info->height, 1 };
            image_create_info.mipLevels         = 1;
            image_create_info.arrayLayers       = swapchain_info->image_array_layers;
            image_create_info.samples           = VK_SAMPLE_COUNT_1_BIT;
            image_create_info.tiling            = VK_IMAGE_TILING_OPTIMAL;
            image_create_info.usage             = swapchain_info->image_usage;
            image_create_info.sharingMode       = swapchain_info->image_sharing_mode;
            image_create_info.queueFamilyIndexCount =
                static_cast<uint32_t>(swapchain_info->queue_family_indices.size());
            image_create_info.pQueueFamilyIndices = swapchain_info->queue_family_indices.data();
            image_create_info.initialLayout       = VK_IMAGE_LAYOUT_UNDEFINED;

            if ((swapchain_info->image_flags & VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR) ==
                VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR)
            {
                image_create_info.flags |= VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT;
            }

            GFXRECON_LOG_INFO("Creating %u images of %ux%u to back dummy swapchain (ID = %" PRIu64 ")",
                              capture_image_count,
                              image_create_info.extent.width,
                              image_create_info.extent.height,
                              swapchain_info->capture_id);

            for (uint32_t i = 0; i < capture_image_count; ++i)
            {
                VkImage* replay_image = &(replay_images[i]);
                auto     image_info   = reinterpret_cast<VulkanImageInfo*>(pSwapchainImages->GetConsumerData(i));
                assert(image_info != nullptr);

                result = CreateSwapchainImage(device_info, &image_create_info, replay_image, image_info);

                if ((result != VK_SUCCESS) || (replay_image == VK_NULL_HANDLE))
                {
                    GFXRECON_LOG_ERROR("Unable to create backing images for dummy swapchain (ID = %" PRIu64 ")",
                                       swapchain_info->capture_id);
                    break;
                }

                image_info->format       = swapchain_info->format;
                image_info->extent       = { swapchain_info->width, swapchain_info->height, 1 };
                image_info->layer_count  = swapchain_info->image_array_layers;
                image_info->level_count  = 1;
                image_info->tiling       = VK_IMAGE_TILING_OPTIMAL;
                image_info->usage        = swapchain_info->image_usage;
                image_info->sample_count = VK_SAMPLE_COUNT_1_BIT;
                image_info->type         = VK_IMAGE_TYPE_2D;
                image_info->swapchain_id = swapchain_info->capture_id;

                // Initialize() leaves every subresource VK_IMAGE_LAYOUT_UNDEFINED, where swapchain images start.
                image_info->subresource_layouts.Initialize(
                    image_info->level_count, image_info->layer_count, graphics::GetFormatAspects(image_info->format));

                // Create a copy of the image info to use for image cleanup when the swapchain is destroyed.
                swapchain_info->image_infos.push_back(*image_info);
            }
        }
    }
    else
    {
        // It means the application only ran GetSwapchainImage once. It didn't get image count first.
        if (swapchain_info->replay_image_count == 0 && replay_images != nullptr)
        {
            // The count query is not a call of the application.
            util::MarkInjectedCommandsHelper mark_injected_commands_helper;

            swapchain_->GetSwapchainImagesKHR(
                original_result, func, device_info, swapchain_info, capture_image_count, replay_image_count, nullptr);
        }

        result = swapchain_->GetSwapchainImagesKHR(
            original_result, func, device_info, swapchain_info, capture_image_count, replay_image_count, replay_images);

        // If replay_image_count isn't full image count, it will return VK_INCOMPLETE.
        // Their image infos should also be initialized, even if it's VK_INCOMPLETE.
        if ((result == VK_SUCCESS || result == VK_INCOMPLETE) && replay_images != nullptr &&
            replay_image_count != nullptr)
        {
            uint32_t count = *replay_image_count;

            swapchain_info->acquired_indices.resize(count);

            for (uint32_t i = 0; i < count; ++i)
            {
                auto* image_info = static_cast<VulkanImageInfo*>(pSwapchainImages->GetConsumerData(i));
                GFXRECON_ASSERT(image_info != nullptr);

                image_info->format       = swapchain_info->format;
                image_info->extent       = { swapchain_info->width, swapchain_info->height, 1 };
                image_info->layer_count  = swapchain_info->image_array_layers;
                image_info->level_count  = 1;
                image_info->tiling       = VK_IMAGE_TILING_OPTIMAL;
                image_info->usage        = swapchain_info->image_usage;
                image_info->sample_count = VK_SAMPLE_COUNT_1_BIT;
                image_info->type         = VK_IMAGE_TYPE_2D;
                image_info->swapchain_id = swapchain_info->capture_id;

                // Initialize() leaves every subresource VK_IMAGE_LAYOUT_UNDEFINED, where swapchain images start.
                image_info->subresource_layouts.Initialize(
                    image_info->level_count, image_info->layer_count, graphics::GetFormatAspects(image_info->format));
            }

            // Store image handles for screenshot generation.
            if ((screenshot_controller_ != nullptr) && (swapchain_info->images.size() < count))
            {
                if (!swapchain_info->images.empty())
                {
                    // Clear any images that may have been stored by a previous, incomplete call to
                    // vkGetSwapchainImagesKHR.
                    swapchain_info->images.clear();
                }

                for (uint32_t i = 0; i < count; ++i)
                {
                    swapchain_info->images.push_back(replay_images[i]);
                }
            }
        }
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideAcquireNextImageKHR(PFN_vkAcquireNextImageKHR func,
                                                               VkResult                  original_result,
                                                               const VulkanDeviceInfo*   device_info,
                                                               VulkanSwapchainKHRInfo*   swapchain_info,
                                                               uint64_t                  timeout,
                                                               VulkanSemaphoreInfo*      semaphore_info,
                                                               VulkanFenceInfo*          fence_info,
                                                               PointerDecoder<uint32_t>* pImageIndex)
{
    assert(swapchain_info != nullptr);

    VkResult result = VK_SUCCESS;

    // If image acquire failed at capture, there is nothing worth replaying as the fence and semaphore aren't processed
    // and a successful acquire on replay of an image that does not have a corresponding present to replay can lead to
    // OUT_OF_DATE errors.
    if (original_result != VK_SUCCESS && original_result != VK_SUBOPTIMAL_KHR)
    {
        result = original_result;
    }
    else if (swapchain_info->surface != VK_NULL_HANDLE)
    {
        assert((device_info != nullptr) && (pImageIndex != nullptr) && !pImageIndex->IsNull());

        VkDevice       device               = device_info->handle;
        VkSwapchainKHR swapchain            = swapchain_info->handle;
        VkSemaphore    semaphore            = (semaphore_info != nullptr) ? semaphore_info->handle : VK_NULL_HANDLE;
        VkFence        fence                = (fence_info != nullptr) ? fence_info->handle : VK_NULL_HANDLE;
        VkSemaphore    preacquire_semaphore = VK_NULL_HANDLE;
        VkFence        preacquire_fence     = VK_NULL_HANDLE;
        uint32_t       captured_index       = (*pImageIndex->GetPointer());

        if (swapchain_image_tracker_.RetrievePreAcquiredImage(
                swapchain, captured_index, &preacquire_semaphore, &preacquire_fence))
        {
            if (captured_index >= static_cast<uint32_t>(swapchain_info->acquired_indices.size()))
            {
                swapchain_info->acquired_indices.resize(captured_index + 1);
            }

            swapchain_info->acquired_indices[captured_index] = { captured_index, true };

            // The image has already been acquired. Swap the synchronization objects.
            if (semaphore != VK_NULL_HANDLE)
            {
                // TODO: This should be processed at a higher level where the original handle IDs are available, so that
                // the swap can be performed with the original handle ID and the semaphore can be guaranteed not to be
                // used after destroy.
                object_info_table_->ReplaceSemaphore(semaphore, preacquire_semaphore);
                preacquire_semaphore = semaphore;
            }

            if (fence != VK_NULL_HANDLE)
            {
                // TODO: This should be processed at a higher level where the original handle IDs are available, so that
                // the swap can be performed with the original handle ID and the fence can be guaranteed not to be used
                // after destroy.
                object_info_table_->ReplaceFence(fence, preacquire_fence);
                preacquire_fence = fence;
            }

            auto device_table = GetInjectedDeviceCalls(device);
            auto injected     = device_table.Open();
            injected->DestroySemaphore(device, preacquire_semaphore, nullptr);
            injected->DestroyFence(device, preacquire_fence, nullptr);
        }
        else
        {
            auto replay_index = pImageIndex->GetOutputPointer();

            assert(replay_index != nullptr);

            // If expected result is VK_SUCCESS, ensure that vkAcquireNextImageKHR waits until the image is
            // available by using a timeout of UINT64_MAX.
            // If expected result is VK_TIMEOUT, try to get a timeout by using a timeout of 0.
            // If expected result is anything else, use the passed in timeout value.
            if (original_result == VK_SUCCESS)
            {
                timeout = std::numeric_limits<uint64_t>::max();
            }
            else if (original_result == VK_TIMEOUT)
            {
                timeout = 0;
            }
            result = swapchain_->AcquireNextImageKHR(original_result,
                                                     func,
                                                     device_info,
                                                     swapchain_info,
                                                     timeout,
                                                     semaphore_info,
                                                     fence_info,
                                                     captured_index,
                                                     replay_index);

            if (captured_index >= static_cast<uint32_t>(swapchain_info->acquired_indices.size()))
            {
                swapchain_info->acquired_indices.resize(captured_index + 1);
            }

            // Track the index that was acquired on replay, which may be different than the captured index.
            swapchain_info->acquired_indices[captured_index] = { (*replay_index), true };
        }
    }
    else
    {
        // Track semphore and fence objects as shadow objects so that they can be ignored when they would have been
        // unsignaled (waited on).
        if (semaphore_info != nullptr)
        {
            semaphore_info->shadow_signaled = true;
            shadow_semaphores_.insert(semaphore_info->handle);
        }

        if (fence_info != nullptr)
        {
            fence_info->shadow_signaled = true;
            shadow_fences_.insert(fence_info->handle);
        }
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideAcquireNextImage2KHR(
    PFN_vkAcquireNextImage2KHR                                     func,
    VkResult                                                       original_result,
    const VulkanDeviceInfo*                                        device_info,
    const StructPointerDecoder<Decoded_VkAcquireNextImageInfoKHR>* pAcquireInfo,
    PointerDecoder<uint32_t>*                                      pImageIndex)
{
    assert((pAcquireInfo != nullptr) && !pAcquireInfo->IsNull());

    VkResult                result            = VK_SUCCESS;
    auto                    acquire_meta_info = pAcquireInfo->GetMetaStructPointer();
    VulkanSwapchainKHRInfo* swapchain_info    = object_info_table_->GetVkSwapchainKHRInfo(acquire_meta_info->swapchain);
    assert(swapchain_info != nullptr);

    // If image acquire failed at capture, there is nothing worth replaying as the fence and semaphore aren't processed
    // and a successful acquire on replay of an image that does not have a corresponding present to replay can lead to
    // OUT_OF_DATE errors.
    if (original_result != VK_SUCCESS && original_result != VK_SUBOPTIMAL_KHR)
    {
        result = original_result;
    }
    else if (swapchain_info->surface != VK_NULL_HANDLE)
    {
        assert((device_info != nullptr) && (pImageIndex != nullptr) && !pImageIndex->IsNull());

        VkDevice    device               = device_info->handle;
        VkSemaphore preacquire_semaphore = VK_NULL_HANDLE;
        VkFence     preacquire_fence     = VK_NULL_HANDLE;
        auto        replay_acquire_info  = pAcquireInfo->GetPointer();
        uint32_t    captured_index       = (*pImageIndex->GetPointer());

        if (swapchain_image_tracker_.RetrievePreAcquiredImage(
                replay_acquire_info->swapchain, captured_index, &preacquire_semaphore, &preacquire_fence))
        {
            if (captured_index >= static_cast<uint32_t>(swapchain_info->acquired_indices.size()))
            {
                swapchain_info->acquired_indices.resize(captured_index + 1);
            }

            if (swapchain_info != nullptr)
            {
                swapchain_info->acquired_indices[captured_index] = { captured_index, true };
            }

            // The image has already been acquired. Swap the synchronization objects.
            if (replay_acquire_info->semaphore != VK_NULL_HANDLE)
            {
                // TODO: This should be processed at a higher level where the original handle IDs are available, so that
                // the swap can be performed with the original handle ID and the semaphore can be guaranteed not to be
                // used after destroy.
                object_info_table_->ReplaceSemaphore(replay_acquire_info->semaphore, preacquire_semaphore);
                preacquire_semaphore = replay_acquire_info->semaphore;
            }

            if (replay_acquire_info->fence != VK_NULL_HANDLE)
            {
                // TODO: This should be processed at a higher level where the original handle IDs are available, so that
                // the swap can be performed with the original handle ID and the fence can be guaranteed not to be used
                // after destroy.
                object_info_table_->ReplaceFence(replay_acquire_info->fence, preacquire_fence);
                preacquire_fence = replay_acquire_info->fence;
            }

            auto device_table = GetInjectedDeviceCalls(device);
            auto injected     = device_table.Open();
            injected->DestroySemaphore(device, preacquire_semaphore, nullptr);
            injected->DestroyFence(device, preacquire_fence, nullptr);
        }
        else
        {
            auto replay_index = pImageIndex->GetOutputPointer();

            assert(replay_index != nullptr);

            auto local_swapchain_info = object_info_table_->GetVkSwapchainKHRInfo(acquire_meta_info->swapchain);

            // If expected result is VK_SUCCESS, ensure that vkAcquireNextImageKHR2 waits until the image is
            // available by using a timeout of UINT64_MAX.
            // If expected result is VK_TIMEOUT, try to get a timeout by using a timeout of 0.
            // If expected result is anything else, use the passed in timeout value.
            VkAcquireNextImageInfoKHR modified_acquire_info = *replay_acquire_info;
            if (original_result == VK_SUCCESS)
            {
                modified_acquire_info.timeout = std::numeric_limits<uint64_t>::max();
            }
            else if (original_result == VK_TIMEOUT)
            {
                modified_acquire_info.timeout = 0;
            }
            result = swapchain_->AcquireNextImage2KHR(original_result,
                                                      func,
                                                      device_info,
                                                      local_swapchain_info,
                                                      &modified_acquire_info,
                                                      captured_index,
                                                      replay_index);

            if (captured_index >= static_cast<uint32_t>(local_swapchain_info->acquired_indices.size()))
            {
                local_swapchain_info->acquired_indices.resize(captured_index + 1);
            }

            // Track the index that was acquired on replay, which may be different than the captured index.
            local_swapchain_info->acquired_indices[captured_index] = { (*replay_index), true };
        }
    }
    else
    {
        // Track semphore and fence objects as shadow objects so that they can be ignored when they would have been
        // unsignaled (waited on).
        VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(acquire_meta_info->semaphore);
        VulkanFenceInfo*     fence_info     = object_info_table_->GetVkFenceInfo(acquire_meta_info->fence);

        if (semaphore_info != nullptr)
        {
            semaphore_info->shadow_signaled = true;
            shadow_semaphores_.insert(semaphore_info->handle);
        }

        if (fence_info != nullptr)
        {
            fence_info->shadow_signaled = true;
            shadow_fences_.insert(fence_info->handle);
        }
    }

    return result;
}

static VkResult DrainPastPresentationTimingEXT(PFN_vkGetPastPresentationTimingEXT     func,
                                               VkDevice                               device,
                                               const VkPastPresentationTimingInfoEXT& query)
{
    // Sufficiently large VkPastPresentationTimingEXT array size to drain everything.
    constexpr size_t kPresentStageSize = std::numeric_limits<VkPresentStageFlagsEXT>::digits;

    std::array<VkPastPresentationTimingEXT, kReplayPresentTimingQueueSize>                          timings{};
    std::array<std::array<VkPresentStageTimeEXT, kPresentStageSize>, kReplayPresentTimingQueueSize> present_stages{};

    VkPastPresentationTimingInfoEXT modified_query = query;
    modified_query.flags                           = VK_PAST_PRESENTATION_TIMING_ALLOW_OUT_OF_ORDER_RESULTS_BIT_EXT;

    for (size_t i = 0; i < kReplayPresentTimingQueueSize; ++i)
    {
        timings[i].sType             = VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_EXT;
        timings[i].pPresentStages    = present_stages[i].data();
        timings[i].presentStageCount = static_cast<uint32_t>(kPresentStageSize);
    }

    VkPastPresentationTimingPropertiesEXT properties{};
    properties.sType                   = VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_PROPERTIES_EXT;
    properties.presentationTimingCount = kReplayPresentTimingQueueSize;
    properties.pPresentationTimings    = timings.data();

    return func(device, &modified_query, &properties);
}

// Replaces present_id_info (VkPresentIdKHR or VkPresentId2KHR) in present_info with a copy without the removed
// swapchains' IDs.
template <typename PresentIdInfo>
static void FilterPresentIds(const PresentIdInfo&                present_id_info,
                             const std::unordered_set<uint32_t>& removed_swapchain_indices,
                             VkPresentInfoKHR*                   present_info,
                             PresentIdInfo*                      modified_present_id_info,
                             std::vector<uint64_t>*              modified_present_ids)
{
    const uint64_t* present_ids = present_id_info.pPresentIds;
    for (uint32_t i = 0; i < present_id_info.swapchainCount; ++i)
    {
        if (!removed_swapchain_indices.contains(i))
        {
            modified_present_ids->push_back((present_ids != nullptr) ? present_ids[i] : 0);
        }
    }

    modified_present_id_info->swapchainCount = static_cast<uint32_t>(modified_present_ids->size());
    modified_present_id_info->pPresentIds    = modified_present_ids->data();
    graphics::vulkan_struct_add_pnext(present_info, modified_present_id_info);
}

VkResult
VulkanReplayConsumerBase::OverrideQueuePresentKHR(PFN_vkQueuePresentKHR                                 func,
                                                  VkResult                                              original_result,
                                                  const VulkanQueueInfo*                                queue_info,
                                                  const StructPointerDecoder<Decoded_VkPresentInfoKHR>* pPresentInfo)
{
    assert((queue_info != nullptr) && (pPresentInfo != nullptr) && !pPresentInfo->IsNull());

    VkResult   result             = VK_SUCCESS;
    const auto present_info       = pPresentInfo->GetPointer();
    auto       present_info_data  = pPresentInfo->GetMetaStructPointer();
    bool       dispatched_command = true;

    // Make a shallow copy of the VkPresentInfoKHR structure and change pSwapchains to reference a copy of
    // the original swapchain array with the dummy swapchains omitted.
    VkPresentInfoKHR            modified_present_info = *present_info;
    VkDeviceGroupPresentInfoKHR modified_device_group_present_info{ VK_STRUCTURE_TYPE_DEVICE_GROUP_PRESENT_INFO_KHR };
    VkPresentRegionsKHR         modified_present_region_info{ VK_STRUCTURE_TYPE_PRESENT_REGIONS_KHR };
    VkPresentTimesInfoGOOGLE    modified_present_times_info{ VK_STRUCTURE_TYPE_PRESENT_TIMES_INFO_GOOGLE };
    VkPresentTimingsInfoEXT     modified_present_timings_info{ VK_STRUCTURE_TYPE_PRESENT_TIMINGS_INFO_EXT };
    std::vector<VkPresentTimingInfoEXT> modified_present_timing_infos;

    valid_swapchains_.clear();
    modified_image_indices_.clear();
    modified_device_masks_.clear();
    modified_regions_.clear();
    modified_times_.clear();
    removed_semaphores_.clear();
    removed_swapchain_indices_.clear();
    capture_image_indices_.clear();
    swapchain_infos_.clear();

    struct local_fence_t
    {
        VkFence                                    fence  = VK_NULL_HANDLE;
        VkDevice                                   device = VK_NULL_HANDLE;
        const graphics::VulkanInjectedDeviceCalls& device_table;

        local_fence_t() = delete;
        local_fence_t(VkDevice d, const graphics::VulkanInjectedDeviceCalls& t) : device(d), device_table(t)
        {
            VkFenceCreateInfo fence_create_info = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
            fence_create_info.pNext             = nullptr;
            fence_create_info.flags             = 0;
            auto     injected                   = device_table.Open();
            VkResult result                     = injected->CreateFence(device, &fence_create_info, nullptr, &fence);
            GFXRECON_ASSERT(result == VK_SUCCESS);
        }
        ~local_fence_t()
        {
            auto injected = device_table.Open();
            injected->DestroyFence(device, fence, nullptr);
        }
    };

    if ((screenshot_controller_ != nullptr) && (screenshot_controller_->IsScreenshotFrame()))
    {
        auto meta_info = pPresentInfo->GetMetaStructPointer();
        assert((meta_info != nullptr) && !meta_info->pSwapchains.IsNull());

        WriteScreenshots(meta_info, queue_info, original_result);
    }

    // If rendering is restricted to a specific surface, need to check for dummy swapchains at present.
    if (options_.surface_index != -1)
    {
        const auto swapchain_ids = present_info_data->pSwapchains.GetPointer();
        for (uint32_t i = 0; i < present_info->swapchainCount; ++i)
        {
            assert(swapchain_ids != nullptr);

            const auto swapchain_info = object_info_table_->GetVkSwapchainKHRInfo(swapchain_ids[i]);
            if ((swapchain_info != nullptr) && (swapchain_info->surface != VK_NULL_HANDLE))
            {
                valid_swapchains_.emplace_back(swapchain_info->handle);
                swapchain_infos_.emplace_back(swapchain_info);

                uint32_t capture_image_index = present_info->pImageIndices[i];
                capture_image_indices_.emplace_back(capture_image_index);

                if (capture_image_index >= static_cast<uint32_t>(swapchain_info->acquired_indices.size()))
                {
                    swapchain_info->acquired_indices.resize(capture_image_index + 1);
                }

                if (!swapchain_info->acquired_indices[capture_image_index].acquired)
                {
                    GFXRECON_ASSERT(swapchain_info->device_info);

                    VkDevice device = swapchain_info->device_info->handle;
                    GFXRECON_ASSERT(device);

                    auto device_table = GetInjectedDeviceCalls(device);
                    auto injected     = device_table.Open();

                    // create a local fence
                    local_fence_t acquire_fence(device, device_table);

                    uint32_t replay_index = 0;
                    result                = swapchain_->AcquireNextImageKHR(original_result,
                                                             injected->AcquireNextImageKHR,
                                                             swapchain_info->device_info,
                                                             swapchain_info,
                                                             std::numeric_limits<uint64_t>::max(),
                                                             VK_NULL_HANDLE,
                                                             acquire_fence.fence,
                                                             capture_image_index,
                                                             &replay_index);
                    GFXRECON_ASSERT((result == VK_SUCCESS) || (result == VK_SUBOPTIMAL_KHR));

                    result = injected->WaitForFences(
                        device, 1, &acquire_fence.fence, true, std::numeric_limits<uint64_t>::max());
                    GFXRECON_ASSERT(result == VK_SUCCESS);

                    swapchain_info->acquired_indices[capture_image_index] = { replay_index, true };
                }

                uint32_t replay_image_index = swapchain_info->acquired_indices[capture_image_index].index;
                modified_image_indices_.emplace_back(replay_image_index);
            }
            else
            {
                removed_swapchain_indices_.insert(i);
            }
        }

        // If a swapchain was removed, pNext structs that reference that swapchain need to be modified as well.
        if (!removed_swapchain_indices_.empty())
        {
            if (const auto* device_group_present_info =
                    graphics::vulkan_struct_get_pnext<VkDeviceGroupPresentInfoKHR>(&modified_present_info))
            {
                if (device_group_present_info->pDeviceMasks != nullptr)
                {
                    for (uint32_t i = 0; i < present_info->swapchainCount; ++i)
                    {
                        if (removed_swapchain_indices_.find(i) == removed_swapchain_indices_.end())
                        {
                            modified_device_masks_.push_back(device_group_present_info->pDeviceMasks[i]);
                        }
                    }

                    GFXRECON_ASSERT(valid_swapchains_.size() == modified_device_masks_.size());
                    modified_device_group_present_info.swapchainCount =
                        static_cast<uint32_t>(modified_device_masks_.size());
                    modified_device_group_present_info.pDeviceMasks = modified_device_masks_.data();
                    modified_device_group_present_info.mode         = device_group_present_info->mode;

                    // replace previous VkDeviceGroupPresentInfoKHR
                    graphics::vulkan_struct_add_pnext(&modified_present_info, &modified_device_group_present_info);
                }
            }

            if (const auto* present_regions =
                    graphics::vulkan_struct_get_pnext<VkPresentRegionsKHR>(&modified_present_info))
            {
                if (present_regions->pRegions != nullptr)
                {
                    for (uint32_t i = 0; i < present_info->swapchainCount; ++i)
                    {
                        if (removed_swapchain_indices_.find(i) == removed_swapchain_indices_.end())
                        {
                            modified_regions_.push_back(present_regions->pRegions[i]);
                        }
                    }

                    GFXRECON_ASSERT(valid_swapchains_.size() == modified_regions_.size());
                    modified_present_region_info.swapchainCount = static_cast<uint32_t>(modified_regions_.size());
                    modified_present_region_info.pRegions       = modified_regions_.data();

                    // replacing previous VkPresentRegionsKHR
                    graphics::vulkan_struct_add_pnext(&modified_present_info, &modified_present_region_info);
                }
            }

            if (const auto* present_times_info =
                    graphics::vulkan_struct_get_pnext<VkPresentTimesInfoGOOGLE>(&modified_present_info))
            {
                if (present_times_info->pTimes != nullptr)
                {
                    for (uint32_t i = 0; i < present_info->swapchainCount; ++i)
                    {
                        if (removed_swapchain_indices_.find(i) == removed_swapchain_indices_.end())
                        {
                            modified_times_.push_back(present_times_info->pTimes[i]);
                        }
                    }

                    GFXRECON_ASSERT(valid_swapchains_.size() == modified_times_.size());
                    modified_present_times_info.swapchainCount = static_cast<uint32_t>(modified_times_.size());
                    modified_present_times_info.pTimes         = modified_times_.data();

                    // replace previous VkPresentTimesInfoGOOGLE
                    graphics::vulkan_struct_add_pnext(&modified_present_info, &modified_present_times_info);
                }
            }
        }

        modified_present_info.swapchainCount = static_cast<uint32_t>(valid_swapchains_.size());
        modified_present_info.pSwapchains    = valid_swapchains_.data();
        modified_present_info.pImageIndices  = modified_image_indices_.data();
    }
    else
    {
        // Need to match the last acquired image index from replay to avoid OUT_OF_DATE errors from present.
        modified_image_indices_.insert(modified_image_indices_.end(),
                                       present_info->pImageIndices,
                                       std::next(present_info->pImageIndices, present_info->swapchainCount));

        capture_image_indices_.insert(capture_image_indices_.end(),
                                      present_info->pImageIndices,
                                      std::next(present_info->pImageIndices, present_info->swapchainCount));

        swapchain_infos_.insert(swapchain_infos_.end(), present_info->swapchainCount, nullptr);

        const auto swapchain_ids = present_info_data->pSwapchains.GetPointer();
        for (uint32_t i = 0; i < present_info->swapchainCount; ++i)
        {
            assert(swapchain_ids != nullptr);

            const auto swapchain_info = object_info_table_->GetVkSwapchainKHRInfo(swapchain_ids[i]);
            if (swapchain_info != nullptr)
            {
                swapchain_infos_[i] = swapchain_info;

                uint32_t capture_image_index = present_info->pImageIndices[i];
                capture_image_indices_[i]    = capture_image_index;

                if (capture_image_index >= static_cast<uint32_t>(swapchain_info->acquired_indices.size()))
                {
                    swapchain_info->acquired_indices.resize(capture_image_index + 1);
                }

                if (!swapchain_info->acquired_indices[capture_image_index].acquired)
                {
                    GFXRECON_ASSERT(swapchain_info->device_info);

                    VkDevice device = swapchain_info->device_info->handle;
                    GFXRECON_ASSERT(device);

                    auto device_table = GetInjectedDeviceCalls(device);
                    auto injected     = device_table.Open();

                    // create a local fence
                    local_fence_t acquire_fence(device, device_table);

                    uint32_t replay_index = 0;
                    result                = swapchain_->AcquireNextImageKHR(original_result,
                                                             injected->AcquireNextImageKHR,
                                                             swapchain_info->device_info,
                                                             swapchain_info,
                                                             std::numeric_limits<uint64_t>::max(),
                                                             VK_NULL_HANDLE,
                                                             acquire_fence.fence,
                                                             capture_image_index,
                                                             &replay_index);
                    GFXRECON_ASSERT((result == VK_SUCCESS) || (result == VK_SUBOPTIMAL_KHR));

                    result = injected->WaitForFences(
                        device, 1, &acquire_fence.fence, true, std::numeric_limits<uint64_t>::max());
                    GFXRECON_ASSERT(result == VK_SUCCESS);

                    swapchain_info->acquired_indices[capture_image_index] = { replay_index, true };
                }
                uint32_t replay_image_index = swapchain_info->acquired_indices[capture_image_index].index;
                modified_image_indices_[i]  = replay_image_index;

                // present override-image in a dedicated swapchain
                if (present_override_image_id_ != format::kNullHandleId)
                {
                    if (auto* override_img_info = object_info_table_->GetVkImageInfo(present_override_image_id_))
                    {
                        CommonObjectInfoTable& object_info_table = GetObjectInfoTable();

                        VulkanPhysicalDeviceInfo* physical_device_info =
                            object_info_table.GetVkPhysicalDeviceInfo(swapchain_info->device_info->parent_id);
                        GFXRECON_ASSERT(physical_device_info != nullptr);

                        VulkanInstanceInfo* instance_info =
                            object_info_table.GetVkInstanceInfo(physical_device_info->parent_id);
                        GFXRECON_ASSERT(instance_info != nullptr);

                        const graphics::VulkanInstanceTable* instance_table = GetInstanceTable(instance_info->handle);
                        const auto injected_calls = GetInjectedDeviceCalls(swapchain_info->device_info->handle);

                        swapchain_->PresentImageAdHoc(swapchain_info->device_info,
                                                      nullptr,
                                                      override_img_info,
                                                      instance_info,
                                                      instance_table,
                                                      injected_calls,
                                                      application_.get(),
                                                      options_.screenshot_scale);
                    }
                    else
                    {
                        GFXRECON_LOG_WARNING("could not retrieve image for  --present-override '%s' "
                                             "override-image-id: %" PRIu64 "",
                                             options_.present_override_image_name.c_str(),
                                             present_override_image_id_);
                    }
                }
            }
        }

        modified_present_info.pImageIndices = modified_image_indices_.data();
    }

    // Filter presentation timing infos when their corresponding swapchains are filtered.
    if (const auto* present_timings_info =
            graphics::vulkan_struct_get_pnext<VkPresentTimingsInfoEXT>(&modified_present_info))
    {
        if (present_timings_info->pTimingInfos != nullptr)
        {
            for (uint32_t i = 0; i < present_timings_info->swapchainCount; ++i)
            {
                if (removed_swapchain_indices_.find(i) == removed_swapchain_indices_.end())
                {
                    modified_present_timing_infos.push_back(present_timings_info->pTimingInfos[i]);
                }
            }

            modified_present_timings_info.swapchainCount = static_cast<uint32_t>(modified_present_timing_infos.size());
            modified_present_timings_info.pTimingInfos   = modified_present_timing_infos.data();

            graphics::vulkan_struct_add_pnext(&modified_present_info, &modified_present_timings_info);
        }
    }

    // Keep the present IDs in sync with the swapchains that are presented.
    VkPresentIdKHR        modified_present_id_info{ VK_STRUCTURE_TYPE_PRESENT_ID_KHR };
    VkPresentId2KHR       modified_present_id2_info{ VK_STRUCTURE_TYPE_PRESENT_ID_2_KHR };
    std::vector<uint64_t> modified_present_ids;
    std::vector<uint64_t> modified_present_ids2;

    if (const auto* present_id_info = graphics::vulkan_struct_get_pnext<VkPresentIdKHR>(&modified_present_info))
    {
        FilterPresentIds(*present_id_info,
                         removed_swapchain_indices_,
                         &modified_present_info,
                         &modified_present_id_info,
                         &modified_present_ids);
    }

    if (const auto* present_id2_info = graphics::vulkan_struct_get_pnext<VkPresentId2KHR>(&modified_present_info))
    {
        // VkPresentId2KHR is only valid if every presented swapchain has the present id2 flag.
        const bool all_present_id2_enabled = std::all_of(
            swapchain_infos_.begin(), swapchain_infos_.end(), [](const VulkanSwapchainKHRInfo* swapchain_info) {
                return (swapchain_info != nullptr) && swapchain_info->present_id2_enabled;
            });

        if (all_present_id2_enabled)
        {
            FilterPresentIds(*present_id2_info,
                             removed_swapchain_indices_,
                             &modified_present_info,
                             &modified_present_id2_info,
                             &modified_present_ids2);
        }
        else
        {
            graphics::vulkan_struct_remove_pnext<VkPresentId2KHR>(&modified_present_info);
        }
    }

    if (options_.wait_before_present)
    {
        VkDevice device = MapHandle<VulkanDeviceInfo>(queue_info->parent_id, &CommonObjectInfoTable::GetVkDeviceInfo);
        auto     device_table = GetInjectedDeviceCalls(device);
        auto     injected     = device_table.Open();
        injected->DeviceWaitIdle(device);
    }

    if ((options_.swapchain_option != util::SwapchainOption::kOffscreen) && (modified_present_info.swapchainCount > 0))
    {
        if (graphics::vulkan_struct_get_pnext<VkPresentTimingsInfoEXT>(&modified_present_info) != nullptr)
        {
            const auto timing_count =
                std::min<size_t>(modified_present_timing_infos.size(), modified_present_info.swapchainCount);
            const auto device_table = GetInjectedDeviceCalls(queue_info->parent);
            auto       injected     = device_table.Open();
            if (injected->GetPastPresentationTimingEXT != nullptr)
            {
                for (size_t i = 0; i < timing_count; ++i)
                {
                    if (modified_present_timing_infos[i].presentStageQueries != 0)
                    {
                        VkPastPresentationTimingInfoEXT query{ VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_INFO_EXT };
                        query.swapchain = modified_present_info.pSwapchains[i];

                        const VkResult drain_result = DrainPastPresentationTimingEXT(
                            injected->GetPastPresentationTimingEXT, queue_info->parent, query);
                        if (drain_result < 0)
                        {
                            GFXRECON_LOG_WARNING("Failed to drain VK_EXT_present_timing reports before present: %d",
                                                 static_cast<int>(drain_result));
                        }
                    }
                }
            }
        }
    }

    // Only attempt to find imported or shadow semaphores if we know at least one around.
    if (!have_imported_semaphores_ && shadow_semaphores_.empty() && modified_present_info.swapchainCount != 0)
    {
        result = swapchain_->QueuePresentKHR(
            original_result, func, capture_image_indices_, swapchain_infos_, queue_info, &modified_present_info);
    }
    else if (modified_present_info.swapchainCount == 0)
    {
        // No need to progress farther if there is no valid swapchain to present.
        dispatched_command = false;

        // Used to mark shadow semaphores as signaled in case acquireNextImage signals were supposed to be waited on
        // here.
        GetShadowSemaphores(present_info_data->pWaitSemaphores, &removed_semaphores_);
    }
    else
    {
        // Check for imported semaphores in the present info, creating a vector of imported semaphore info structures.
        if (present_info_data != nullptr)
        {
            GetImportedSemaphores(present_info_data->pWaitSemaphores, &removed_semaphores_);
            GetShadowSemaphores(present_info_data->pWaitSemaphores, &removed_semaphores_);
        }

        if (removed_semaphores_.empty())
        {
            result = swapchain_->QueuePresentKHR(
                original_result, func, capture_image_indices_, swapchain_infos_, queue_info, &modified_present_info);
        }
        else
        {
            std::vector<VkSemaphore> semaphore_memory;

            for (uint32_t i = 0; i < modified_present_info.waitSemaphoreCount; ++i)
            {
                VkSemaphore semaphore = modified_present_info.pWaitSemaphores[i];

                // Omit the removed semaphore from the current submission.
                if (!removed_semaphores_.contains(semaphore))
                {
                    semaphore_memory.push_back(semaphore);
                }
            }

            modified_present_info.waitSemaphoreCount = static_cast<uint32_t>(semaphore_memory.size());
            modified_present_info.pWaitSemaphores    = semaphore_memory.data();

            result = swapchain_->QueuePresentKHR(
                original_result, func, capture_image_indices_, swapchain_infos_, queue_info, &modified_present_info);
        }
    }

    // If running with surface-index on, need to track forward progress of semaphore that have been submitted
    if (options_.surface_index != -1)
    {
        if (dispatched_command)
        {
            TrackSemaphoreForwardProgress(present_info_data->pWaitSemaphores, removed_semaphores_);
        }
        else
        {
            // Need to mark all wait semaphores as not in forward progress.
            const format::HandleId* semaphore_ids = present_info_data->pWaitSemaphores.GetPointer();
            if (semaphore_ids != nullptr)
            {
                size_t count = present_info_data->pWaitSemaphores.GetLength();
                for (uint32_t i = 0; i < count; ++i)
                {
                    VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(semaphore_ids[i]);
                    if (semaphore_info)
                    {
                        semaphore_info->forward_progress = false;
                    }
                }
            }
        }
        const auto* present_fence_info =
            GetPNextMetaStruct<Decoded_VkSwapchainPresentFenceInfoEXT>(pPresentInfo->GetMetaStructPointer()->pNext);
        if (present_fence_info != nullptr)
        {
            for (uint32_t i = 0; i < pPresentInfo->GetPointer()->swapchainCount; ++i)
            {
                format::HandleId fence      = present_fence_info->pFences.GetPointer()[i];
                VulkanFenceInfo* fence_info = object_info_table_->GetVkFenceInfo(fence);
                if (fence_info)
                {
                    fence_info->shadow_signaled = true;
                    shadow_fences_.insert(fence_info->handle);
                }
            }
        }
    }

    // Remember presented IDs so waits for IDs never presented can be skipped.
    if ((result == VK_SUCCESS) || (result == VK_SUBOPTIMAL_KHR))
    {
        for (size_t i = 0; i < swapchain_infos_.size(); ++i)
        {
            VulkanSwapchainKHRInfo* swapchain_info = swapchain_infos_[i];
            if (swapchain_info == nullptr)
            {
                continue;
            }

            if (i < modified_present_ids.size())
            {
                swapchain_info->last_present_id = std::max(swapchain_info->last_present_id, modified_present_ids[i]);
            }

            if (i < modified_present_ids2.size())
            {
                swapchain_info->last_present_id = std::max(swapchain_info->last_present_id, modified_present_ids2[i]);
            }
        }
    }

    if (screenshot_controller_ != nullptr)
    {
        EndScreenshotFrame(result);
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateSemaphore(
    PFN_vkCreateSemaphore                                      func,
    VkResult                                                   original_result,
    const VulkanDeviceInfo*                                    device_info,
    const StructPointerDecoder<Decoded_VkSemaphoreCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
    HandlePointerDecoder<VkSemaphore>*                         pSemaphore)
{
    auto* semaphore_info = reinterpret_cast<VulkanSemaphoreInfo*>(pSemaphore->GetConsumerData(0));

    const auto* type_info =
        GetPNextMetaStruct<Decoded_VkSemaphoreTypeCreateInfo>(pCreateInfo->GetMetaStructPointer()->pNext);

    if (type_info != nullptr && type_info->decoded_value != nullptr &&
        type_info->decoded_value->semaphoreType == VK_SEMAPHORE_TYPE_TIMELINE)
    {
        semaphore_info->is_timeline   = true;
        semaphore_info->initial_value = type_info->decoded_value->initialValue;
    }

    return func(device_info->handle,
                pCreateInfo->GetPointer(),
                GetAllocationCallbacks(pAllocator),
                pSemaphore->GetHandlePointer());
}

VkResult VulkanReplayConsumerBase::OverrideImportSemaphoreFdKHR(
    PFN_vkImportSemaphoreFdKHR                                      func,
    VkResult                                                        original_result,
    const VulkanDeviceInfo*                                         device_info,
    const StructPointerDecoder<Decoded_VkImportSemaphoreFdInfoKHR>* pImportSemaphoreFdInfo)
{
    // Skip external semaphore import.  There is no actual file descriptor backing it in replay.
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(device_info);

    assert(pImportSemaphoreFdInfo != nullptr);

    // Track and remove imported sempahore from future wait operations as it will never be signaled.
    if (original_result == VK_SUCCESS)
    {
        auto info = pImportSemaphoreFdInfo->GetMetaStructPointer();
        assert(info != nullptr);

        VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(info->semaphore);

        if (semaphore_info != nullptr)
        {
            have_imported_semaphores_   = true;
            semaphore_info->is_external = true;
        }
    }

    return original_result;
}

VkResult VulkanReplayConsumerBase::OverrideGetSemaphoreFdKHR(
    PFN_vkGetSemaphoreFdKHR                                      func,
    VkResult                                                     original_result,
    const VulkanDeviceInfo*                                      device_info,
    const StructPointerDecoder<Decoded_VkSemaphoreGetFdInfoKHR>* pGetFdInfo,
    const PointerDecoder<int>*                                   pFd)
{
    // Skip external semaphore file descriptor acquire so that replay is not responsible for closing the file
    // descriptor.
    // From spec:
    //      To avoid leaking resources, the application must release ownership
    //      of the file descriptor when it is no longer needed.
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(device_info);
    GFXRECON_UNREFERENCED_PARAMETER(pGetFdInfo);
    GFXRECON_UNREFERENCED_PARAMETER(pFd);
    return original_result;
}

VkResult VulkanReplayConsumerBase::OverrideImportSemaphoreWin32HandleKHR(
    PFN_vkImportSemaphoreWin32HandleKHR                                      func,
    VkResult                                                                 original_result,
    const VulkanDeviceInfo*                                                  device_info,
    const StructPointerDecoder<Decoded_VkImportSemaphoreWin32HandleInfoKHR>* pImportSemaphoreWin32HandleInfo)
{
    // Skip external semaphore import.  There is no actual OS resource backing it in replay.
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(device_info);

    assert(pImportSemaphoreWin32HandleInfo != nullptr);

    // Track and remove imported sempahore from future wait operations as it will never be signaled.
    if (original_result == VK_SUCCESS)
    {
        auto info = pImportSemaphoreWin32HandleInfo->GetMetaStructPointer();
        assert(info != nullptr);

        VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(info->semaphore);

        if (semaphore_info != nullptr)
        {
            have_imported_semaphores_   = true;
            semaphore_info->is_external = true;
        }
    }

    return original_result;
}

VkResult VulkanReplayConsumerBase::OverrideGetSemaphoreWin32HandleKHR(
    PFN_vkGetSemaphoreWin32HandleKHR                                      func,
    VkResult                                                              original_result,
    const VulkanDeviceInfo*                                               device_info,
    const StructPointerDecoder<Decoded_VkSemaphoreGetWin32HandleInfoKHR>* pGetWin32HandleInfo,
    const PointerDecoder<uint64_t, void*>*                                pHandle)
{
    // Skip external semaphore handle acquire so that replay is not responsible for closing the handle.
    // From spec:
    //      To avoid leaking resources, the application must release ownership
    //      of them using the CloseHandle system call when they are no longer needed.
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(device_info);
    GFXRECON_UNREFERENCED_PARAMETER(pGetWin32HandleInfo);
    GFXRECON_UNREFERENCED_PARAMETER(pHandle);
    return original_result;
}

VkResult VulkanReplayConsumerBase::OverrideGetRandROutputDisplayEXT(PFN_vkGetRandROutputDisplayEXT      func,
                                                                    VkResult                            original_result,
                                                                    const VulkanPhysicalDeviceInfo*     physicalDevice,
                                                                    Display*                            dpy,
                                                                    RROutput                            rrOutput,
                                                                    HandlePointerDecoder<VkDisplayKHR>* pDisplay)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(physicalDevice);
    GFXRECON_UNREFERENCED_PARAMETER(dpy);
    GFXRECON_UNREFERENCED_PARAMETER(rrOutput);
    GFXRECON_UNREFERENCED_PARAMETER(pDisplay);
    return original_result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateAndroidSurfaceKHR(
    PFN_vkCreateAndroidSurfaceKHR                                      func,
    VkResult                                                           original_result,
    VulkanInstanceInfo*                                                instance_info,
    const StructPointerDecoder<Decoded_VkAndroidSurfaceCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*         pAllocator,
    HandlePointerDecoder<VkSurfaceKHR>*                                pSurface)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(pAllocator);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    assert((replay_create_info != nullptr) && (pSurface != nullptr) && (pSurface->GetHandlePointer() != nullptr));

    return swapchain_->CreateSurface(original_result,
                                     instance_info,
                                     VK_KHR_ANDROID_SURFACE_EXTENSION_NAME,
                                     replay_create_info->flags,
                                     pSurface,
                                     GetInstanceTable(instance_info->handle),
                                     application_.get());
}

VkResult VulkanReplayConsumerBase::OverrideCreateWin32SurfaceKHR(
    PFN_vkCreateWin32SurfaceKHR                                      func,
    VkResult                                                         original_result,
    VulkanInstanceInfo*                                              instance_info,
    const StructPointerDecoder<Decoded_VkWin32SurfaceCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*       pAllocator,
    HandlePointerDecoder<VkSurfaceKHR>*                              pSurface)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(pAllocator);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    assert((replay_create_info != nullptr) && (pSurface != nullptr) && (pSurface->GetHandlePointer() != nullptr));

    return swapchain_->CreateSurface(original_result,
                                     instance_info,
                                     VK_KHR_WIN32_SURFACE_EXTENSION_NAME,
                                     replay_create_info->flags,
                                     pSurface,
                                     GetInstanceTable(instance_info->handle),
                                     application_.get());
}

VkBool32 VulkanReplayConsumerBase::OverrideGetPhysicalDeviceWin32PresentationSupportKHR(
    PFN_vkGetPhysicalDeviceWin32PresentationSupportKHR func,
    const VulkanPhysicalDeviceInfo*                    physical_device_info,
    uint32_t                                           queueFamilyIndex)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    assert(physical_device_info != nullptr);

    VkPhysicalDevice physical_device = physical_device_info->handle;

    auto wsi_context    = application_ ? application_->GetWsiContext(VK_KHR_WIN32_SURFACE_EXTENSION_NAME) : nullptr;
    auto window_factory = wsi_context ? wsi_context->GetWindowFactory() : nullptr;
    return window_factory != nullptr && window_factory->GetPhysicalDevicePresentationSupport(
                                            GetInstanceTable(physical_device), physical_device, queueFamilyIndex);
}

VkResult VulkanReplayConsumerBase::OverrideCreateXcbSurfaceKHR(
    PFN_vkCreateXcbSurfaceKHR                                      func,
    VkResult                                                       original_result,
    VulkanInstanceInfo*                                            instance_info,
    const StructPointerDecoder<Decoded_VkXcbSurfaceCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*     pAllocator,
    HandlePointerDecoder<VkSurfaceKHR>*                            pSurface)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(pAllocator);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    assert((replay_create_info != nullptr) && (pSurface != nullptr) && (pSurface->GetHandlePointer() != nullptr));

    return swapchain_->CreateSurface(original_result,
                                     instance_info,
                                     VK_KHR_XCB_SURFACE_EXTENSION_NAME,
                                     replay_create_info->flags,
                                     pSurface,
                                     GetInstanceTable(instance_info->handle),
                                     application_.get());
}

VkBool32 VulkanReplayConsumerBase::OverrideGetPhysicalDeviceXcbPresentationSupportKHR(
    PFN_vkGetPhysicalDeviceXcbPresentationSupportKHR func,
    const VulkanPhysicalDeviceInfo*                  physical_device_info,
    uint32_t                                         queueFamilyIndex,
    xcb_connection_t*                                connection,
    xcb_visualid_t                                   visual_id)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(connection);
    GFXRECON_UNREFERENCED_PARAMETER(visual_id);

    assert(physical_device_info != nullptr);

    VkPhysicalDevice physical_device = physical_device_info->handle;

    auto wsi_context    = application_ ? application_->GetWsiContext(VK_KHR_XCB_SURFACE_EXTENSION_NAME) : nullptr;
    auto window_factory = wsi_context ? wsi_context->GetWindowFactory() : nullptr;
    return window_factory != nullptr && window_factory->GetPhysicalDevicePresentationSupport(
                                            GetInstanceTable(physical_device), physical_device, queueFamilyIndex);
}

VkResult VulkanReplayConsumerBase::OverrideCreateXlibSurfaceKHR(
    PFN_vkCreateXlibSurfaceKHR                                      func,
    VkResult                                                        original_result,
    VulkanInstanceInfo*                                             instance_info,
    const StructPointerDecoder<Decoded_VkXlibSurfaceCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*      pAllocator,
    HandlePointerDecoder<VkSurfaceKHR>*                             pSurface)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(pAllocator);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    assert((replay_create_info != nullptr) && (pSurface != nullptr) && (pSurface->GetHandlePointer() != nullptr));

    return swapchain_->CreateSurface(original_result,
                                     instance_info,
                                     VK_KHR_XLIB_SURFACE_EXTENSION_NAME,
                                     replay_create_info->flags,
                                     pSurface,
                                     GetInstanceTable(instance_info->handle),
                                     application_.get());
}

VkBool32 VulkanReplayConsumerBase::OverrideGetPhysicalDeviceXlibPresentationSupportKHR(
    PFN_vkGetPhysicalDeviceXlibPresentationSupportKHR func,
    const VulkanPhysicalDeviceInfo*                   physical_device_info,
    uint32_t                                          queueFamilyIndex,
    Display*                                          dpy,
    VisualID                                          visualID)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(dpy);
    GFXRECON_UNREFERENCED_PARAMETER(visualID);

    assert(physical_device_info != nullptr);

    VkPhysicalDevice physical_device = physical_device_info->handle;

    auto wsi_context    = application_ ? application_->GetWsiContext(VK_KHR_XLIB_SURFACE_EXTENSION_NAME) : nullptr;
    auto window_factory = wsi_context ? wsi_context->GetWindowFactory() : nullptr;
    return window_factory != nullptr && window_factory->GetPhysicalDevicePresentationSupport(
                                            GetInstanceTable(physical_device), physical_device, queueFamilyIndex);
}

VkResult VulkanReplayConsumerBase::OverrideCreateWaylandSurfaceKHR(
    PFN_vkCreateWaylandSurfaceKHR                                      func,
    VkResult                                                           original_result,
    VulkanInstanceInfo*                                                instance_info,
    const StructPointerDecoder<Decoded_VkWaylandSurfaceCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*         pAllocator,
    HandlePointerDecoder<VkSurfaceKHR>*                                pSurface)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(pAllocator);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    assert((replay_create_info != nullptr) && (pSurface != nullptr) && (pSurface->GetHandlePointer() != nullptr));

    return swapchain_->CreateSurface(original_result,
                                     instance_info,
                                     VK_KHR_WAYLAND_SURFACE_EXTENSION_NAME,
                                     replay_create_info->flags,
                                     pSurface,
                                     GetInstanceTable(instance_info->handle),
                                     application_.get());
}

VkResult VulkanReplayConsumerBase::OverrideCreateDisplayPlaneSurfaceKHR(
    PFN_vkCreateDisplayPlaneSurfaceKHR                                 func,
    VkResult                                                           original_result,
    VulkanInstanceInfo*                                                instance_info,
    const StructPointerDecoder<Decoded_VkDisplaySurfaceCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*         pAllocator,
    HandlePointerDecoder<VkSurfaceKHR>*                                pSurface)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(pAllocator);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    assert((replay_create_info != nullptr) && (pSurface != nullptr) && (pSurface->GetHandlePointer() != nullptr));

    return swapchain_->CreateSurface(original_result,
                                     instance_info,
                                     VK_KHR_DISPLAY_EXTENSION_NAME,
                                     replay_create_info->flags,
                                     pSurface,
                                     GetInstanceTable(instance_info->handle),
                                     application_.get());
}

VkResult VulkanReplayConsumerBase::OverrideCreateHeadlessSurfaceEXT(
    PFN_vkCreateHeadlessSurfaceEXT                                      func,
    VkResult                                                            original_result,
    VulkanInstanceInfo*                                                 instance_info,
    const StructPointerDecoder<Decoded_VkHeadlessSurfaceCreateInfoEXT>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*          pAllocator,
    HandlePointerDecoder<VkSurfaceKHR>*                                 pSurface)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(pAllocator);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    assert((replay_create_info != nullptr) && (pSurface != nullptr) && (pSurface->GetHandlePointer() != nullptr));

    return swapchain_->CreateSurface(original_result,
                                     instance_info,
                                     VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME,
                                     replay_create_info->flags,
                                     pSurface,
                                     GetInstanceTable(instance_info->handle),
                                     application_.get());
}

VkBool32 VulkanReplayConsumerBase::OverrideGetPhysicalDeviceWaylandPresentationSupportKHR(
    PFN_vkGetPhysicalDeviceWaylandPresentationSupportKHR func,
    const VulkanPhysicalDeviceInfo*                      physical_device_info,
    uint32_t                                             queueFamilyIndex,
    struct wl_display*                                   display)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(display);

    assert(physical_device_info != nullptr);

    VkPhysicalDevice physical_device = physical_device_info->handle;

    auto wsi_context    = application_ ? application_->GetWsiContext(VK_KHR_WAYLAND_SURFACE_EXTENSION_NAME) : nullptr;
    auto window_factory = wsi_context ? wsi_context->GetWindowFactory() : nullptr;
    return window_factory != nullptr && window_factory->GetPhysicalDevicePresentationSupport(
                                            GetInstanceTable(physical_device), physical_device, queueFamilyIndex);
}

VkResult VulkanReplayConsumerBase::OverrideCreateMetalSurfaceEXT(
    PFN_vkCreateMetalSurfaceEXT                                      func,
    VkResult                                                         original_result,
    VulkanInstanceInfo*                                              instance_info,
    const StructPointerDecoder<Decoded_VkMetalSurfaceCreateInfoEXT>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*       pAllocator,
    HandlePointerDecoder<VkSurfaceKHR>*                              pSurface)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_UNREFERENCED_PARAMETER(pAllocator);

    assert((instance_info != nullptr) && (pCreateInfo != nullptr));

    auto replay_create_info = pCreateInfo->GetPointer();

    assert((replay_create_info != nullptr) && (pSurface != nullptr) && (pSurface->GetHandlePointer() != nullptr));

    return swapchain_->CreateSurface(original_result,
                                     instance_info,
                                     VK_EXT_METAL_SURFACE_EXTENSION_NAME,
                                     replay_create_info->flags,
                                     pSurface,
                                     GetInstanceTable(instance_info->handle),
                                     application_.get());
}

void VulkanReplayConsumerBase::OverrideDestroySurfaceKHR(
    PFN_vkDestroySurfaceKHR                                    func,
    VulkanInstanceInfo*                                        instance_info,
    const VulkanSurfaceKHRInfo*                                surface_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    swapchain_->DestroySurface(func, instance_info, surface_info, GetAllocationCallbacks(pAllocator));
}

VkResult VulkanReplayConsumerBase::OverrideCreateAccelerationStructureKHR(
    PFN_vkCreateAccelerationStructureKHR                                      func,
    VkResult                                                                  original_result,
    VulkanDeviceInfo*                                                         device_info,
    const StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoKHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*                pAllocator,
    HandlePointerDecoder<VkAccelerationStructureKHR>*                         pAccelerationStructureKHR)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT(device_info != nullptr && pCreateInfo != nullptr && pAccelerationStructureKHR != nullptr &&
                    !pAccelerationStructureKHR->IsNull() && pAccelerationStructureKHR->GetHandlePointer() != nullptr);

    VkResult result              = VK_SUCCESS;
    auto     replay_accel_struct = pAccelerationStructureKHR->GetHandlePointer();
    auto     capture_id          = (*pAccelerationStructureKHR->GetPointer());
    auto     replay_create_info  = pCreateInfo->GetPointer();
    VkDevice device              = device_info->handle;

    // injected into pNext when using VK_EXT_descriptor_buffer
    VkOpaqueCaptureDescriptorDataCreateInfoEXT opaque_descriptor_info = {
        VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DESCRIPTOR_DATA_CREATE_INFO_EXT
    };

    // keep track of associated buffer
    auto* acceleration_structure_info =
        reinterpret_cast<VulkanAccelerationStructureKHRInfo*>(pAccelerationStructureKHR->GetConsumerData(0));
    GFXRECON_ASSERT(acceleration_structure_info);
    acceleration_structure_info->capture_id = capture_id;
    acceleration_structure_info->type       = replay_create_info->type;
    acceleration_structure_info->buffer     = replay_create_info->buffer;
    acceleration_structure_info->buffer_id  = pCreateInfo->GetMetaStructPointer()->buffer;
    acceleration_structure_info->offset     = replay_create_info->offset;
    acceleration_structure_info->size       = replay_create_info->size;

    auto& address_tracker = GetDeviceAddressTracker(device_info);
    auto* buffer_info     = address_tracker.GetBufferByHandle(acceleration_structure_info->buffer);

    // associated buffer has already queried a device-address, meaning we also got the AS device-address
    if (buffer_info != nullptr && buffer_info->replay_address != 0)
    {
        acceleration_structure_info->capture_address = buffer_info->capture_address + replay_create_info->offset;
        acceleration_structure_info->replay_address  = buffer_info->replay_address + replay_create_info->offset;
    }

    VkAccelerationStructureCreateInfoKHR modified_create_info = *replay_create_info;

    // even when available, the feature also requires allocator-support
    bool use_capture_replay_feature = device_info->property_feature_info.feature_accelerationStructureCaptureReplay &&
                                      device_info->allocator->SupportsOpaqueDeviceAddresses();

    if (use_capture_replay_feature)
    {
        // Set opaque device address
        modified_create_info.createFlags |= VK_ACCELERATION_STRUCTURE_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_KHR;
        auto entry = device_info->opaque_addresses.find(capture_id);
        if (entry != device_info->opaque_addresses.end())
        {
            modified_create_info.deviceAddress = entry->second;

            // assign opaque address, same for capture and replay
            acceleration_structure_info->capture_address = acceleration_structure_info->replay_address =
                modified_create_info.deviceAddress;
        }
        else
        {
            GFXRECON_LOG_DEBUG(
                "Opaque device address is not available for VkAccelerationStructureKHR object (ID = %" PRIu64 ")",
                capture_id);
        }
    }

    if (device_info->property_feature_info.feature_descriptorBufferCaptureReplay && !UseAddressReplacement(device_info))
    {
        if (auto it = device_info->opaque_descriptor_data.find(capture_id);
            it != device_info->opaque_descriptor_data.end())
        {
            modified_create_info.createFlags |=
                VK_ACCELERATION_STRUCTURE_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT;

            // add to pNext-chain
            opaque_descriptor_info.opaqueCaptureDescriptorData = it->second.data();
            graphics::vulkan_struct_add_pnext(&modified_create_info, &opaque_descriptor_info);
        }
        else
        {
            GFXRECON_LOG_DEBUG(
                "Opaque descriptor-data is not available for VkAccelerationStructureKHR object (ID = %" PRIu64 ")",
                capture_id);
        }
    }

    result = func(device, &modified_create_info, GetAllocationCallbacks(pAllocator), replay_accel_struct);

    // clean potential opaque creation-data
    device_info->opaque_descriptor_data.erase(capture_id);

    // track newly created acceleration-structure
    acceleration_structure_info->handle = replay_accel_struct ? *replay_accel_struct : VK_NULL_HANDLE;
    GetDeviceAddressTracker(device_info).TrackAccelerationStructure(acceleration_structure_info);
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateAccelerationStructure2KHR(
    PFN_vkCreateAccelerationStructure2KHR                                      func,
    VkResult                                                                   original_result,
    const VulkanDeviceInfo*                                                    device_info,
    const StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfo2KHR>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*                 pAllocator,
    HandlePointerDecoder<VkAccelerationStructureKHR>*                          pAccelerationStructureKHR)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT(device_info != nullptr && pCreateInfo != nullptr && pAccelerationStructureKHR != nullptr &&
                    !pAccelerationStructureKHR->IsNull() && pAccelerationStructureKHR->GetHandlePointer() != nullptr);

    const VkAccelerationStructureCreateInfo2KHR* replay_create_info = pCreateInfo->GetPointer();

    auto* acceleration_structure_info =
        reinterpret_cast<VulkanAccelerationStructureKHRInfo*>(pAccelerationStructureKHR->GetConsumerData(0));
    GFXRECON_ASSERT(acceleration_structure_info != nullptr);
    acceleration_structure_info->capture_id = *pAccelerationStructureKHR->GetPointer();
    acceleration_structure_info->type       = replay_create_info->type;
    acceleration_structure_info->size       = replay_create_info->addressRange.size;

    VkAccelerationStructureCreateInfo2KHR modified_create_info = *replay_create_info;

    // Keep track of the associated buffer. The create info only has a device address, so find the buffer from that
    auto&                   address_tracker = GetDeviceAddressTracker(device_info);
    size_t                  buffer_offset   = 0;
    const VulkanBufferInfo* buffer_info =
        address_tracker.GetBufferByCaptureDeviceAddress(replay_create_info->addressRange.address, &buffer_offset);
    if (buffer_info != nullptr)
    {
        acceleration_structure_info->buffer    = buffer_info->handle;
        acceleration_structure_info->buffer_id = buffer_info->capture_id;
        acceleration_structure_info->offset    = buffer_offset;

        // The buffer can have a different address in replay, for example with -m rebind
        if (buffer_info->replay_address != 0)
        {
            acceleration_structure_info->capture_address = replay_create_info->addressRange.address;
            acceleration_structure_info->replay_address  = buffer_info->replay_address + buffer_offset;
            modified_create_info.addressRange.address    = acceleration_structure_info->replay_address;
        }
    }

    VkAccelerationStructureKHR* replay_accel_struct = pAccelerationStructureKHR->GetHandlePointer();
    const VkResult              result =
        func(device_info->handle, &modified_create_info, GetAllocationCallbacks(pAllocator), replay_accel_struct);

    // The address replacer needs to find the acceleration structure when it is built
    acceleration_structure_info->handle = *replay_accel_struct;
    address_tracker.TrackAccelerationStructure(acceleration_structure_info);

    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyAccelerationStructureKHR(
    PFN_vkDestroyAccelerationStructureKHR                func,
    const VulkanDeviceInfo*                              device_info,
    const VulkanAccelerationStructureKHRInfo*            acceleration_structure_info,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_ASSERT(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VkAccelerationStructureKHR            acceleration_structure = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data         = 0;

    if (acceleration_structure_info != nullptr)
    {
        acceleration_structure = acceleration_structure_info->handle;

        // remove from address-tracking
        GetDeviceAddressTracker(device_info).RemoveAccelerationStructure(acceleration_structure_info);

        // free potential shadow-resources
        GetDeviceAddressReplacer(device_info).DestroyShadowResources(acceleration_structure_info);

        if (options_.dumping_resources)
        {
            resource_dumper_->HandleDestroyAccelerationStructureKHR(acceleration_structure_info);
        }
    }
    func(device_info->handle, acceleration_structure, GetAllocationCallbacks(pAllocator));
}

void VulkanReplayConsumerBase::OverrideCmdBuildAccelerationStructuresKHR(
    PFN_vkCmdBuildAccelerationStructuresKHR                                    func,
    VulkanCommandBufferInfo*                                                   command_buffer_info,
    uint32_t                                                                   infoCount,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos)
{
    VulkanDeviceInfo* device_info    = object_info_table_->GetVkDeviceInfo(command_buffer_info->parent_id);
    VkCommandBuffer   command_buffer = command_buffer_info->handle;
    VkAccelerationStructureBuildGeometryInfoKHR* build_geometry_infos = pInfos->GetPointer();
    VkAccelerationStructureBuildRangeInfoKHR**   build_range_infos    = ppBuildRangeInfos->GetPointer();

    // Dump resources handler for CmdBuildAccelerationStructuresKHR is expecting the device addresses unchanged so it
    // needs to be called before the address replacer
    if (options_.dumping_resources)
    {
        resource_dumper_->OverrideCmdBuildAccelerationStructuresKHR(
            command_buffer_info, GetInjectedDeviceCalls(device_info->handle), infoCount, pInfos, ppBuildRangeInfos);
    }

    if (UseAddressReplacement(device_info))
    {
        auto& address_tracker  = GetDeviceAddressTracker(device_info);
        auto& address_replacer = GetDeviceAddressReplacer(device_info);

        // Dumping records the build into clones as well, and they need the same address patching before it
        std::vector<VkCommandBuffer> clone_command_buffers;
        if (options_.dumping_resources)
        {
            clone_command_buffers = resource_dumper_->GetWorkCommandBuffers(command_buffer);
        }

        address_replacer.ProcessCmdBuildAccelerationStructuresKHR(command_buffer_info,
                                                                  infoCount,
                                                                  build_geometry_infos,
                                                                  build_range_infos,
                                                                  address_tracker,
                                                                  clone_command_buffers);
    }

    func(command_buffer, infoCount, build_geometry_infos, build_range_infos);
}

void VulkanReplayConsumerBase::OverrideCmdCopyAccelerationStructureKHR(
    PFN_vkCmdCopyAccelerationStructureKHR                             func,
    VulkanCommandBufferInfo*                                          command_buffer_info,
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* pInfo)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && pInfo != nullptr)
    VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(command_buffer_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr)

    if (options_.dumping_resources)
    {
        const auto* info_meta = pInfo->GetMetaStructPointer();
        const auto* src       = object_info_table_->GetVkAccelerationStructureKHRInfo(info_meta->src);
        const auto* dst       = object_info_table_->GetVkAccelerationStructureKHRInfo(info_meta->dst);
        resource_dumper_->OverrideCmdCopyAccelerationStructureKHR(
            GetInjectedDeviceCalls(device_info->handle), command_buffer_info, src, dst);
    }

    VkCommandBuffer                     command_buffer = command_buffer_info->handle;
    VkCopyAccelerationStructureInfoKHR* info           = pInfo->GetPointer();

    {
        const auto& address_tracker  = GetDeviceAddressTracker(device_info);
        auto&       address_replacer = GetDeviceAddressReplacer(device_info);
        address_replacer.ProcessCmdCopyAccelerationStructuresKHR(info, address_tracker);
    }
    func(command_buffer, info);
}

void VulkanReplayConsumerBase::OverrideCmdWriteAccelerationStructuresPropertiesKHR(
    PFN_vkCmdWriteAccelerationStructuresPropertiesKHR func,
    VulkanCommandBufferInfo*                          command_buffer_info,
    uint32_t                                          count,
    HandlePointerDecoder<VkAccelerationStructureKHR>* pAccelerationStructures,
    VkQueryType                                       queryType,
    gfxrecon::decode::VulkanQueryPoolInfo*            query_pool_info,
    uint32_t                                          firstQuery)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr)
    VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(command_buffer_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr)

    VkCommandBuffer             command_buffer       = command_buffer_info->handle;
    VkAccelerationStructureKHR* acceleration_structs = pAccelerationStructures->GetHandlePointer();
    VkQueryPool                 query_pool           = query_pool_info->handle;

    command_buffer_info->recorded_query_ops.push_back({ query_pool_info->capture_id, firstQuery, count, true });
    track_query_state_ = true;

    {
        auto& address_replacer = GetDeviceAddressReplacer(device_info);
        address_replacer.ProcessCmdWriteAccelerationStructuresPropertiesKHR(
            count, acceleration_structs, queryType, query_pool, firstQuery, GetDeviceAddressTracker(device_info));
    }
    func(command_buffer, count, acceleration_structs, queryType, query_pool, firstQuery);
}

VkResult VulkanReplayConsumerBase::OverrideCreateRayTracingPipelinesKHR(
    PFN_vkCreateRayTracingPipelinesKHR                                     func,
    VkResult                                                               original_result,
    const VulkanDeviceInfo*                                                device_info,
    VulkanDeferredOperationKHRInfo*                                        deferred_operation_info,
    const VulkanPipelineCacheInfo*                                         pipeline_cache_info,
    uint32_t                                                               createInfoCount,
    const StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoKHR>* pCreateInfos,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*             pAllocator,
    HandlePointerDecoder<VkPipeline>*                                      pPipelines)
{
    GFXRECON_ASSERT(device_info != nullptr && pCreateInfos != nullptr && pAllocator != nullptr &&
                    pPipelines != nullptr && !pPipelines->IsNull() && pPipelines->GetHandlePointer() != nullptr);

    if (SkipPipelineCreationForCompileRequired(original_result, pPipelines))
    {
        return original_result;
    }

    VkResult                                 result          = VK_SUCCESS;
    VkDevice                                 device          = device_info->handle;
    const VkRayTracingPipelineCreateInfoKHR* in_pCreateInfos = pCreateInfos->GetPointer();

    // remove potential flag
    RemoveFailOnCompileRequiredFlags(const_cast<VkRayTracingPipelineCreateInfoKHR*>(in_pCreateInfos), createInfoCount);

    const VkAllocationCallbacks* in_pAllocator  = GetAllocationCallbacks(pAllocator);
    VkPipeline*                  out_pPipelines = pPipelines->GetHandlePointer();
    VkDeferredOperationKHR       in_deferredOperation =
        (deferred_operation_info != nullptr) ? deferred_operation_info->handle : VK_NULL_HANDLE;
    VkPipelineCache in_pipelineCache = (pipeline_cache_info != nullptr) ? pipeline_cache_info->handle : VK_NULL_HANDLE;

    // The driver may defer the operation at replay even though it was not deferred at capture (e.g. because the
    // pipeline cache is cold at replay). The capture file then has no vkDeferredOperationJoinKHR for the operation,
    // so the pipelines would never be registered. Complete the operation here instead.
    auto complete_if_deferred_only_at_replay = [&](VkResult replay_result) {
        if ((replay_result != VK_OPERATION_DEFERRED_KHR) || (original_result == VK_OPERATION_DEFERRED_KHR))
        {
            return replay_result;
        }

        auto device_table = GetInjectedDeviceCalls(device);
        auto injected     = device_table.Open();

        // Join until the operation is complete. Stop on errors (e.g. VK_ERROR_OUT_OF_HOST_MEMORY).
        VkResult join_result = VK_THREAD_IDLE_KHR;
        while ((join_result == VK_THREAD_IDLE_KHR) || (join_result == VK_THREAD_DONE_KHR))
        {
            join_result = injected->DeferredOperationJoinKHR(device, in_deferredOperation);
        }
        if (join_result != VK_SUCCESS)
        {
            return join_result;
        }
        replay_result = injected->GetDeferredOperationResultKHR(device, in_deferredOperation);

        // The operation is complete, so report it as not deferred, like capture did.
        return (replay_result == VK_SUCCESS) ? VK_OPERATION_NOT_DEFERRED_KHR : replay_result;
    };

    VkPipelineCache overridePipelineCache = in_pipelineCache;

    // If there is no pipeline cache and we want to create a new one
    if (in_pipelineCache == VK_NULL_HANDLE && options_.add_new_pipeline_caches)
    {
        overridePipelineCache = CreateNewPipelineCache(device_info, *pPipelines->GetPointer());
    }

    if (deferred_operation_info)
    {
        deferred_operation_info->pending_state = true;
        deferred_operation_info->record_modified_create_infos.clear();
        deferred_operation_info->record_modified_pgroups.clear();
        deferred_operation_info->replayPipelines.resize(createInfoCount);
        deferred_operation_info->capturePipelines.clear();
        deferred_operation_info->capturePipelines.insert(deferred_operation_info->capturePipelines.end(),
                                                         &pPipelines->GetPointer()[0],
                                                         &pPipelines->GetPointer()[createInfoCount]);
    }

    // NOTE: as of early 2025, rayTracingPipelineShaderGroupHandleCaptureReplay is not widely supported.
    // e.g. newest nvidia desktop-drivers do not support this feature
    if (device_info->property_feature_info.feature_rayTracingPipelineShaderGroupHandleCaptureReplay &&
        !UseAddressReplacement(device_info))
    {
        // Modify pipeline create infos with capture replay flag and data.
        std::vector<VkRayTracingPipelineCreateInfoKHR>                 modified_create_infos;
        std::vector<std::vector<VkRayTracingShaderGroupCreateInfoKHR>> modified_pgroups;
        modified_create_infos.reserve(createInfoCount);
        modified_pgroups.resize(createInfoCount);
        for (uint32_t create_info_i = 0; create_info_i < createInfoCount; ++create_info_i)
        {
            format::HandleId pipeline_capture_id = pPipelines->GetPointer()[create_info_i];

            // Enable capture replay flag.
            modified_create_infos.push_back(in_pCreateInfos[create_info_i]);
            graphics::SetShaderGroupHandleCaptureReplayFlag(modified_create_infos[create_info_i]);

            uint32_t       group_info_count = in_pCreateInfos[create_info_i].groupCount;
            const uint8_t* handle_data =
                GetShaderGroupCaptureReplayHandles(device_info, pipeline_capture_id, group_info_count);

            // Set pShaderGroupCaptureReplayHandle in shader group create infos.
            std::vector<VkRayTracingShaderGroupCreateInfoKHR>& modified_group_infos = modified_pgroups[create_info_i];
            modified_group_infos.reserve(group_info_count);

            for (uint32_t group_info_i = 0; group_info_i < group_info_count; ++group_info_i)
            {
                modified_group_infos.push_back(in_pCreateInfos[create_info_i].pGroups[group_info_i]);

                uint32_t byte_offset =
                    device_info->property_feature_info.property_shaderGroupHandleCaptureReplaySize * group_info_i;
                modified_group_infos[group_info_i].pShaderGroupCaptureReplayHandle =
                    (handle_data != nullptr) ? handle_data + byte_offset : nullptr;
            }

            // Use modified shader group infos.
            modified_create_infos[create_info_i].pGroups = modified_group_infos.data();
        }

        if (omitted_pipeline_cache_data_)
        {
            AllowCompileDuringPipelineCreation(createInfoCount, modified_create_infos.data());
        }

        VkPipeline* created_pipelines = nullptr;

        if (deferred_operation_info)
        {
            created_pipelines = deferred_operation_info->replayPipelines.data();
        }
        else
        {
            created_pipelines = out_pPipelines;
        }

        result = func(device,
                      in_deferredOperation,
                      overridePipelineCache,
                      createInfoCount,
                      modified_create_infos.data(),
                      in_pAllocator,
                      created_pipelines);
        result = complete_if_deferred_only_at_replay(result);

        if ((result == VK_SUCCESS) || (result == VK_OPERATION_NOT_DEFERRED_KHR) ||
            (result == VK_PIPELINE_COMPILE_REQUIRED_EXT))
        {
            // The above return values mean the command is not deferred and driver will finish all workload in current
            // thread. Therefore the created pipelines can be read and copied to out_pPipelines which will be
            // referenced later.
            //
            // Note:
            //     Some pipelines might actually fail creation if the return value is VK_PIPELINE_COMPILE_REQUIRED_EXT.
            //     These failed pipelines will generate VK_NULL_HANDLE.
            //
            //     If the return value is VK_OPERATION_DEFERRED_KHR, it means the command is deferred, and thus pipeline
            //     creation is not finished. Subsequent handling will be done by
            //     vkDeferredOperationJoinKHR/vkGetDeferredOperationResultKHR after pipeline creation is finished.

            if (deferred_operation_info)
            {
                memcpy(out_pPipelines, created_pipelines, createInfoCount * sizeof(VkPipeline));

                // Eventhough vkCreateRayTracingPipelinesKHR was called with a valid deferred operation object, the
                // driver may opt to not defer the command. In this case, set pending_state flag to false to skip
                // vkDeferredOperationJoinKHR handling.
                deferred_operation_info->pending_state = false;
            }
        }

        if (deferred_operation_info)
        {
            deferred_operation_info->record_modified_create_infos = std::move(modified_create_infos);
            deferred_operation_info->record_modified_pgroups      = std::move(modified_pgroups);
        }
    }
    else
    {
        if (omitted_pipeline_cache_data_)
        {
            AllowCompileDuringPipelineCreation(createInfoCount,
                                               const_cast<VkRayTracingPipelineCreateInfoKHR*>(in_pCreateInfos));
        }

        VkPipeline* created_pipelines = nullptr;

        if (deferred_operation_info)
        {
            created_pipelines = deferred_operation_info->replayPipelines.data();
        }
        else
        {
            created_pipelines = out_pPipelines;
        }

        result = func(device,
                      in_deferredOperation,
                      overridePipelineCache,
                      createInfoCount,
                      in_pCreateInfos,
                      in_pAllocator,
                      created_pipelines);
        result = complete_if_deferred_only_at_replay(result);

        if ((result == VK_SUCCESS) || (result == VK_OPERATION_NOT_DEFERRED_KHR) ||
            (result == VK_PIPELINE_COMPILE_REQUIRED_EXT))
        {

            if (deferred_operation_info)
            {
                memcpy(out_pPipelines, created_pipelines, createInfoCount * sizeof(VkPipeline));
                deferred_operation_info->pending_state = false;
            }
        }
    }

    if (result >= 0 && UseAddressReplacement(device_info))
    {
        graphics::populate_shader_stages(pCreateInfos, pPipelines, GetObjectInfoTable());
    }

    // If a pipeline cache was created, track it to know when to destroy it/save it to file
    if (in_pipelineCache != overridePipelineCache && result == VK_SUCCESS)
    {
        TrackNewPipelineCache(device_info,
                              *pPipelines->GetPointer(),
                              overridePipelineCache,
                              pPipelines->GetHandlePointer(),
                              createInfoCount);
    }

    // Information is stored in the created PipelineInfos only when the dumping resources feature is in use
    if (result == VK_SUCCESS)
    {
        if (options_.dumping_resources)
        {
            resource_dumper_->DumpRayTracingPipelineInfos(pCreateInfos, createInfoCount, pPipelines);
        }
    }

    return result;
}

VkResult
VulkanReplayConsumerBase::OverrideDeferredOperationJoinKHR(PFN_vkDeferredOperationJoinKHR  func,
                                                           VkResult                        original_result,
                                                           const VulkanDeviceInfo*         device_info,
                                                           VulkanDeferredOperationKHRInfo* deferred_operation_info)
{
    if (!deferred_operation_info->pending_state)
    {
        // The deferred operation object has no deferred command or its deferred command has been finished.
        return original_result;
    }

    VkDevice               device             = device_info->handle;
    VkDeferredOperationKHR deferred_operation = deferred_operation_info->handle;

    uint32_t max_concurrency;
    {
        auto device_table = GetInjectedDeviceCalls(device);
        auto injected     = device_table.Open();

        PFN_vkGetDeferredOperationMaxConcurrencyKHR vkGetDeferredOperationMaxConcurrencyKHR =
            injected->GetDeferredOperationMaxConcurrencyKHR;
        max_concurrency = vkGetDeferredOperationMaxConcurrencyKHR(device, deferred_operation);
    }

    uint32_t                       max_threads                  = std::thread::hardware_concurrency();
    uint32_t                       thread_count                 = std::min(max_concurrency, max_threads);
    std::atomic_bool               deferred_operation_completed = false;
    std::vector<std::future<void>> deferred_operation_joins;

    for (uint32_t i = 0; i < thread_count; i++)
    {
        // At least one vkDeferredOperationJoinKHR in a thread has to get VK_SUCCESS.
        deferred_operation_joins.emplace_back(
            std::async(std::launch::async, [func, device, deferred_operation, &deferred_operation_completed]() {
                VkResult result = VK_ERROR_UNKNOWN;
                while (result != VK_SUCCESS && !(deferred_operation_completed.load(std::memory_order_acquire)))
                {
                    result = func(device, deferred_operation);
                    assert(result == VK_SUCCESS || result == VK_THREAD_DONE_KHR || result == VK_THREAD_IDLE_KHR);
                    if (result == VK_SUCCESS)
                    {
                        deferred_operation_completed.store(true, std::memory_order_release);
                    }
                }
            }));
    }

    for (auto& j : deferred_operation_joins)
    {
        j.get();
    }

    AddHandles<VulkanPipelineInfo>(device_info->capture_id,
                                   deferred_operation_info->capturePipelines.data(),
                                   deferred_operation_info->capturePipelines.size(),
                                   deferred_operation_info->replayPipelines.data(),
                                   deferred_operation_info->replayPipelines.size(),
                                   &CommonObjectInfoTable::AddVkPipelineInfo);

    deferred_operation_info->pending_state = false;
    deferred_operation_info->record_modified_create_infos.clear();
    deferred_operation_info->record_modified_pgroups.clear();
    deferred_operation_info->capturePipelines.clear();
    deferred_operation_info->replayPipelines.clear();

    return VK_SUCCESS;
}

VkDeviceAddress VulkanReplayConsumerBase::OverrideGetBufferDeviceAddress(
    PFN_vkGetBufferDeviceAddress                                   func,
    VkDeviceAddress                                                original_result,
    const VulkanDeviceInfo*                                        device_info,
    const StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo>* pInfo)
{
    assert((device_info != nullptr) && (pInfo != nullptr) && !pInfo->IsNull() && (pInfo->GetPointer() != nullptr));

    if (!device_info->property_feature_info.feature_bufferDeviceAddressCaptureReplay)
    {
        GFXRECON_LOG_WARNING_ONCE("The captured application used vkGetBufferDeviceAddress, which requires the "
                                  "bufferDeviceAddressCaptureReplay feature for accurate capture and replay. The "
                                  "replay device does not support this feature, so replay may fail.");
    }
    VkDevice                         device       = device_info->handle;
    const VkBufferDeviceAddressInfo* address_info = pInfo->GetPointer();

    // retrieve replay-time device-address
    VkDeviceAddress replay_device_address = func(device, address_info);

    format::HandleId  buffer      = pInfo->GetMetaStructPointer()->buffer;
    VulkanBufferInfo* buffer_info = GetObjectInfoTable().GetVkBufferInfo(buffer);
    GFXRECON_ASSERT(buffer_info != nullptr);

    // if supported, opaque device-addresses are expected to match.
    //
    // According to VUID-vkGetBufferDeviceAddress-bufferDeviceAddress-03324,
    // The buffer has to
    // 1. be a sparse, or
    // 2. bind a valid memory, or
    // 3. be created with VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT.
    //
    // Although it's legal to GetBufferDeviceAddress,
    // the replay address could be 0 and mismatch if the memory is invalid, so print warning, instead of ASSERT.
    //
    // For trimming case, the buffer could still exist, but the memory is freed when the trimming starts.
    if (device_info->allocator->SupportsOpaqueDeviceAddresses() && original_result != replay_device_address)
    {
        GFXRECON_LOG_WARNING(
            "Opaque device addresses are supported, so captured and replay buffer device addresses are "
            "expected to match. Buffer (ID = %" PRIu64 ") was captured with address 0x%" PRIx64
            ", but replay returned 0x%" PRIx64 ". This can happen when the buffer's memory was freed "
            "before the trim range started.",
            buffer_info->capture_id,
            original_result,
            replay_device_address);
    }

    // keep track of old/new addresses in any case
    buffer_info->capture_address = original_result;
    buffer_info->replay_address  = replay_device_address;

    // track device-addresses
    GetDeviceAddressTracker(device_info).TrackBuffer(buffer_info);
    return replay_device_address;
}

void VulkanReplayConsumerBase::OverrideGetAccelerationStructureDeviceAddressKHR(
    PFN_vkGetAccelerationStructureDeviceAddressKHR                                   func,
    VkDeviceAddress                                                                  original_result,
    const VulkanDeviceInfo*                                                          device_info,
    const StructPointerDecoder<Decoded_VkAccelerationStructureDeviceAddressInfoKHR>* pInfo)
{
    assert((device_info != nullptr) && (pInfo != nullptr) && !pInfo->IsNull() && (pInfo->GetPointer() != nullptr));

    VkDevice                                           device       = device_info->handle;
    const VkAccelerationStructureDeviceAddressInfoKHR* address_info = pInfo->GetPointer();

    VkDeviceAddress replay_address = func(device, address_info);

    VulkanAccelerationStructureKHRInfo* acceleration_structure_info =
        GetObjectInfoTable().GetVkAccelerationStructureKHRInfo(pInfo->GetMetaStructPointer()->accelerationStructure);
    GFXRECON_ASSERT(acceleration_structure_info != nullptr);

    // if already set during AS-creation, expect addresses to match
    if (acceleration_structure_info->capture_address)
    {
        GFXRECON_ASSERT(acceleration_structure_info->capture_address == original_result);
        GFXRECON_ASSERT(acceleration_structure_info->replay_address == replay_address);
    }
    acceleration_structure_info->capture_address = original_result;
    acceleration_structure_info->replay_address  = replay_address;

    auto& address_tracker = GetDeviceAddressTracker(device_info);
    auto* buffer_info     = address_tracker.GetBufferByHandle(acceleration_structure_info->buffer);
    GFXRECON_ASSERT(buffer_info != nullptr);

    if (buffer_info != nullptr)
    {
        // buffer has not queried its address (yet), so we start tracking it here
        if (buffer_info->capture_address == 0)
        {
            buffer_info->capture_address =
                acceleration_structure_info->capture_address - acceleration_structure_info->offset;
            buffer_info->replay_address =
                acceleration_structure_info->replay_address - acceleration_structure_info->offset;
            address_tracker.TrackBuffer(buffer_info);
        }
    }

    // we expect to know the corresponding buffer-device-address
    GFXRECON_ASSERT(replay_address == buffer_info->replay_address + acceleration_structure_info->offset);

    // track device-address
    address_tracker.TrackAccelerationStructure(acceleration_structure_info);

    if (device_info->allocator->SupportsOpaqueDeviceAddresses())
    {
        // opaque addresses should match
        GFXRECON_ASSERT(original_result == replay_address);
    }
}

VkResult VulkanReplayConsumerBase::OverrideCreateRayTracingPipelinesNV(
    PFN_vkCreateRayTracingPipelinesNV                                     func,
    VkResult                                                              original_result,
    const VulkanDeviceInfo*                                               device_info,
    const VulkanPipelineCacheInfo*                                        pipeline_cache_info,
    uint32_t                                                              createInfoCount,
    const StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoNV>* pCreateInfos,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*            pAllocator,
    HandlePointerDecoder<VkPipeline>*                                     pPipelines)
{
    GFXRECON_ASSERT(device_info != nullptr && createInfoCount > 0 && pCreateInfos != nullptr && pPipelines != nullptr &&
                    pCreateInfos->GetPointer() != nullptr && pPipelines->GetHandlePointer() != nullptr);

    if (SkipPipelineCreationForCompileRequired(original_result, pPipelines))
    {
        return original_result;
    }

    const VkRayTracingPipelineCreateInfoNV* in_pCreateInfos = pCreateInfos->GetPointer();

    RemoveFailOnCompileRequiredFlags(const_cast<VkRayTracingPipelineCreateInfoNV*>(in_pCreateInfos), createInfoCount);

    VkPipelineCache pipelineCache = (pipeline_cache_info == nullptr) ? VK_NULL_HANDLE : pipeline_cache_info->handle;
    VkPipelineCache overridePipelineCache = pipelineCache;

    // If there is no pipeline cache and we want to create a new one

    if (pipelineCache == VK_NULL_HANDLE && options_.add_new_pipeline_caches)
    {
        overridePipelineCache = CreateNewPipelineCache(device_info, *pPipelines->GetPointer());
    }

    // Forward the call with the adequate pipeline cache

    VkResult result = func(device_info->handle,
                           overridePipelineCache,
                           createInfoCount,
                           in_pCreateInfos,
                           GetAllocationCallbacks(pAllocator),
                           pPipelines->GetHandlePointer());

    // If a pipeline cache was created, track it to know when to destroy it/save it to file

    if (pipelineCache != overridePipelineCache && result == VK_SUCCESS)
    {
        TrackNewPipelineCache(device_info,
                              *pPipelines->GetPointer(),
                              overridePipelineCache,
                              pPipelines->GetHandlePointer(),
                              createInfoCount);
    }

    // Information is stored in the created PipelineInfos only when the dumping resources feature is in use
    if (result == VK_SUCCESS)
    {
        if (options_.dumping_resources)
        {
            resource_dumper_->DumpRayTracingPipelineInfos(pCreateInfos, createInfoCount, pPipelines);
        }
    }

    return result;
}

VkResult
VulkanReplayConsumerBase::OverrideGetRayTracingShaderGroupHandlesKHR(PFN_vkGetRayTracingShaderGroupHandlesKHR func,
                                                                     VkResult                  original_result,
                                                                     const VulkanDeviceInfo*   device_info,
                                                                     const VulkanPipelineInfo* pipeline_info,
                                                                     uint32_t                  firstGroup,
                                                                     uint32_t                  groupCount,
                                                                     size_t                    dataSize,
                                                                     PointerDecoder<uint8_t>*  pData)
{
    assert((device_info != nullptr) && (pipeline_info != nullptr) && (pData != nullptr) &&
           (pData->GetOutputPointer() != nullptr));

    VkDevice       device        = device_info->handle;
    VkPipeline     pipeline      = pipeline_info->handle;
    uint8_t*       output_data   = pData->GetOutputPointer();
    const uint8_t* captured_data = pData->GetPointer();
    VkResult       result        = func(device, pipeline, firstGroup, groupCount, dataSize, output_data);

    if (result == VK_SUCCESS && output_data != nullptr & captured_data != nullptr)
    {
        auto physical_device_info = GetObjectInfoTable().GetVkPhysicalDeviceInfo(device_info->parent_id);

        // in practice: always 32 bytes
        uint32_t capture_handle_size = physical_device_info->capture_raytracing_properties->shaderGroupHandleSize;
        uint32_t replay_handle_size =
            physical_device_info->replay_device_info->raytracing_properties->shaderGroupHandleSize;

        // make a map of capture-time group handles to handles we just got back in replay
        for (int group = 0; group < groupCount; group++)
        {
            auto                            captured_handle_begin = captured_data + group * capture_handle_size;
            graphics::shader_group_handle_t capture_handle        = { captured_handle_begin, capture_handle_size };

            auto                            replay_handle_begin = output_data + group * replay_handle_size;
            graphics::shader_group_handle_t replay_handle       = { replay_handle_begin, replay_handle_size };

            auto& shader_group_handle_map =
                GetObjectInfoTable().GetVkPipelineInfo(pipeline_info->capture_id)->shader_group_handle_map;
            shader_group_handle_map[capture_handle] = replay_handle;
        }
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideGetAndroidHardwareBufferPropertiesANDROID(
    PFN_vkGetAndroidHardwareBufferPropertiesANDROID                         func,
    VkResult                                                                original_result,
    const VulkanDeviceInfo*                                                 device_info,
    const struct AHardwareBuffer*                                           hardware_buffer,
    StructPointerDecoder<Decoded_VkAndroidHardwareBufferPropertiesANDROID>* pProperties)
{
    assert((device_info != nullptr) && (pProperties != nullptr) && (pProperties->GetOutputPointer() != nullptr));

    if ((hardware_buffer == nullptr) && options_.omit_null_hardware_buffers)
    {

        GFXRECON_LOG_INFO_ONCE("A call to vkGetAndroidHardwareBufferPropertiesANDROID with a NULL "
                               "AHardwareBuffer* was omitted during replay.");
        return original_result;
    }
    else
    {

        if (hardware_buffer == nullptr)
        {
            GFXRECON_LOG_WARNING_ONCE("The captured application used vkGetAndroidHardwareBufferPropertiesANDROID but "
                                      "replay has no way of mapping the captured AHardwareBuffer*; replay may fail. "
                                      "If replay of this call appears to fail, try the replay option "
                                      "\"--omit-null-hardware-buffers\".");
        }

        VkDevice device            = device_info->handle;
        auto*    output_properties = pProperties->GetOutputPointer();

        return func(device, hardware_buffer, output_properties);
    }
}

void VulkanReplayConsumerBase::ClearCommandBufferInfo(VulkanCommandBufferInfo* command_buffer_info)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr)
    command_buffer_info->is_frame_boundary = false;
    command_buffer_info->render_pass_contexts.Reset();
    command_buffer_info->dynamic_rendering_contexts.clear();
    command_buffer_info->image_layout_barriers.clear();
    command_buffer_info->bound_pipelines.clear();
    command_buffer_info->push_constant_data.clear();
    command_buffer_info->push_constant_stage_flags     = 0;
    command_buffer_info->push_constant_pipeline_layout = VK_NULL_HANDLE;
    command_buffer_info->addresses_to_replace.clear();
    command_buffer_info->addresses_to_resolve.clear();
    command_buffer_info->in_rendering_scope = false;
    command_buffer_info->recorded_event_ops.clear();
    command_buffer_info->recorded_query_ops.clear();

    // free potential shadow-resources associated with this command-buffer
    auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);
    GetDeviceAddressReplacer(device_info).DestroyShadowResources(command_buffer_info->handle);
}

VkResult VulkanReplayConsumerBase::OverrideBeginCommandBuffer(
    PFN_vkBeginCommandBuffer                                func,
    uint64_t                                                index,
    VkResult                                                original_result,
    VulkanCommandBufferInfo*                                command_buffer_info,
    StructPointerDecoder<Decoded_VkCommandBufferBeginInfo>* begin_info_decoder)
{
    if (options_.isolate_render_passes)
    {
        auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GFXRECON_ASSERT(device_info != nullptr);
        GetDeviceCommandBufferUtil(device_info).BeginCommandBuffer(command_buffer_info);
    }

    ClearCommandBufferInfo(command_buffer_info);

    VkCommandBuffer                 command_buffer = command_buffer_info->handle;
    const VkCommandBufferBeginInfo* begin_info     = begin_info_decoder->GetPointer();

    if (begin_info->pInheritanceInfo != nullptr)
    {
        command_buffer_info->in_rendering_scope = begin_info->pInheritanceInfo->renderPass != VK_NULL_HANDLE;

        // handle VK_KHR_dynamic_rendering
        if (graphics::vulkan_struct_get_pnext<VkCommandBufferInheritanceRenderingInfo>(begin_info->pInheritanceInfo))
        {
            // presence of struct in pNext means we're already rendering
            command_buffer_info->in_rendering_scope = true;
        }
    }

    VkResult res = VK_SUCCESS;
    if (options_.dumping_resources)
    {
        const VulkanDeviceInfo* device = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);

        res = resource_dumper_->BeginCommandBuffer(index,
                                                   command_buffer_info,
                                                   GetInjectedDeviceCalls(device->handle),
                                                   GetInstanceTable(device->parent),
                                                   begin_info);
    }

    if (res == VK_SUCCESS)
    {
        res = func(command_buffer, begin_info);
    }

    return res;
}

VkResult VulkanReplayConsumerBase::OverrideResetCommandBuffer(PFN_vkResetCommandBuffer  func,
                                                              VkResult                  original_result,
                                                              VulkanCommandBufferInfo*  command_buffer_info,
                                                              VkCommandBufferResetFlags flags)
{
    ClearCommandBufferInfo(command_buffer_info);

    VkCommandBuffer command_buffer = command_buffer_info->handle;

    if (options_.dumping_resources)
    {
        resource_dumper_->ResetCommandBuffer((command_buffer));
    }

    VkResult result = func(command_buffer, flags);

    if (options_.isolate_render_passes)
    {
        auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GetDeviceCommandBufferUtil(device_info).ResetCommandBuffer(command_buffer_info);
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateCommandPool(
    PFN_vkCreateCommandPool                                      func,
    VkResult                                                     original_result,
    const VulkanDeviceInfo*                                      device_info,
    const StructPointerDecoder<Decoded_VkCommandPoolCreateInfo>* pCreateInfo,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*   pAllocator,
    HandlePointerDecoder<VkCommandPool>*                         pCommandPool)
{
    const VkCommandPoolCreateInfo* create_info          = pCreateInfo->GetPointer();
    VkCommandPoolCreateInfo        modified_create_info = {};

    if (create_info != nullptr)
    {
        auto* command_pool_info         = reinterpret_cast<VulkanCommandPoolInfo*>(pCommandPool->GetConsumerData(0));
        command_pool_info->create_flags = create_info->flags;

        modified_create_info = *create_info;
        // a protected command-pool requires a queue-family that was created protected-capable
        const VkDeviceQueueCreateFlags queue_create_flags =
            (create_info->flags & VK_COMMAND_POOL_CREATE_PROTECTED_BIT) ? VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT : 0;

        modified_create_info.queueFamilyIndex =
            MapQueueFamilyIndex(device_info, modified_create_info.queueFamilyIndex, queue_create_flags);
        create_info = &modified_create_info;
    }

    return func(device_info->handle, create_info, GetAllocationCallbacks(pAllocator), pCommandPool->GetHandlePointer());
}

VkResult VulkanReplayConsumerBase::OverrideResetCommandPool(PFN_vkResetCommandPool  func,
                                                            VkResult                original_result,
                                                            const VulkanDeviceInfo* device_info,
                                                            VulkanCommandPoolInfo*  pool_info,
                                                            VkCommandPoolResetFlags flags)
{
    GFXRECON_ASSERT(device_info != nullptr && pool_info != nullptr);

    if (original_result >= 0)
    {
        for (auto& cb_id : pool_info->child_ids)
        {
            VulkanCommandBufferInfo* cb_info = object_info_table_->GetVkCommandBufferInfo(cb_id);
            GFXRECON_ASSERT(cb_info != nullptr);

            if (options_.dumping_resources)
            {
                resource_dumper_->ResetCommandBuffer(cb_info->handle);
            }

            if (options_.isolate_render_passes)
            {
                GetDeviceCommandBufferUtil(device_info).ResetCommandBuffer(cb_info);
            }
        }
    }

    VkResult res = func(device_info->handle, pool_info->handle, flags);
    return res;
}

void VulkanReplayConsumerBase::OverrideDestroyCommandPool(
    PFN_vkDestroyCommandPool                             func,
    const VulkanDeviceInfo*                              device_info,
    VulkanCommandPoolInfo*                               pool_info,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_ASSERT(device_info != nullptr);
    VkCommandPool pool_handle = pool_info ? pool_info->handle : VK_NULL_HANDLE;

    if (pool_info != nullptr)
    {
        for (auto& cb_id : pool_info->child_ids)
        {
            VulkanCommandBufferInfo* cb_info = object_info_table_->GetVkCommandBufferInfo(cb_id);
            GFXRECON_ASSERT(cb_info != nullptr);

            if (options_.dumping_resources)
            {
                resource_dumper_->ResetCommandBuffer(cb_info->handle);
            }
        }
        if (options_.isolate_render_passes)
        {
            GetDeviceCommandBufferUtil(device_info).DestroyCommandPool(pool_info);
        }
    }

    const VkAllocationCallbacks* in_pAllocator = GetAllocationCallbacks(pAllocator);
    func(device_info->handle, pool_handle, in_pAllocator);
}

void VulkanReplayConsumerBase::OverrideCmdDebugMarkerInsertEXT(
    PFN_vkCmdDebugMarkerInsertEXT                             func,
    VulkanCommandBufferInfo*                                  command_buffer_info,
    StructPointerDecoder<Decoded_VkDebugMarkerMarkerInfoEXT>* marker_info_decoder)
{
    const VkDebugMarkerMarkerInfoEXT* marker_info = marker_info_decoder->GetPointer();
    func(command_buffer_info->handle, marker_info);

    // Look for the debug marker that identifies this command buffer as a VR frame boundary.
    if (util::platform::StringContains(marker_info->pMarkerName, graphics::kVulkanVrFrameDelimiterString))
    {
        command_buffer_info->is_frame_boundary = true;
    }
};

void VulkanReplayConsumerBase::OverrideCmdInsertDebugUtilsLabelEXT(
    PFN_vkCmdInsertDebugUtilsLabelEXT                   func,
    VulkanCommandBufferInfo*                            command_buffer_info,
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT>* label_info_decoder)
{
    const VkDebugUtilsLabelEXT* label_info = label_info_decoder->GetPointer();
    func(command_buffer_info->handle, label_info);

    // Look for the label that identifies this command buffer as a VR frame boundary.
    if (util::platform::StringContains(label_info->pLabelName, graphics::kVulkanVrFrameDelimiterString))
    {
        command_buffer_info->is_frame_boundary = true;
    }
}

void VulkanReplayConsumerBase::OverrideCmdBindPipeline(PFN_vkCmdBindPipeline    func,
                                                       VulkanCommandBufferInfo* command_buffer_info,
                                                       VkPipelineBindPoint      pipelineBindPoint,
                                                       VulkanPipelineInfo*      pipeline_info)
{
    VkCommandBuffer command_buffer = VK_NULL_HANDLE;
    VkPipeline      pipeline       = VK_NULL_HANDLE;

    if (command_buffer_info != nullptr && pipeline_info != nullptr)
    {
        command_buffer = MapHandle<VulkanCommandBufferInfo>(command_buffer_info->capture_id,
                                                            &CommonObjectInfoTable::GetVkCommandBufferInfo);

        // MapHandle will force synchronization with potentially running asynchronous tasks.
        pipeline = MapHandle<VulkanPipelineInfo>(pipeline_info->capture_id, &CommonObjectInfoTable::GetVkPipelineInfo);

        // keep track of currently bound pipeline
        command_buffer_info->bound_pipelines[pipelineBindPoint] = pipeline_info->capture_id;
    }
    func(command_buffer, pipelineBindPoint, pipeline);

    if (command_buffer_info != nullptr && pipeline_info != nullptr)
    {
        auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        if (device_info != nullptr && UseAddressReplacement(device_info))
        {
            const auto& address_tracker  = GetDeviceAddressTracker(device_info);
            auto&       address_replacer = GetDeviceAddressReplacer(device_info);
            address_replacer.ProcessCmdBindPipeline(command_buffer_info, address_tracker);
        }
    }
}

void VulkanReplayConsumerBase::OverrideCmdPushConstants(PFN_vkCmdPushConstants              func,
                                                        VulkanCommandBufferInfo*            command_buffer_info,
                                                        VulkanObjectInfo<VkPipelineLayout>* pipeline_layout_info,
                                                        VkShaderStageFlags                  stage_flags,
                                                        uint32_t                            offset,
                                                        uint32_t                            size,
                                                        PointerDecoder<uint8_t>*            data_decoder)
{
    VkCommandBuffer  command_buffer  = VK_NULL_HANDLE;
    VkPipelineLayout pipeline_layout = VK_NULL_HANDLE;
    void*            data            = data_decoder->GetPointer();

    if (command_buffer_info != nullptr && pipeline_layout_info != nullptr)
    {
        command_buffer  = command_buffer_info->handle;
        pipeline_layout = pipeline_layout_info->handle;

        auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GFXRECON_ASSERT(device_info != nullptr);

        if (UseAddressReplacement(device_info))
        {
            const auto& address_tracker  = GetDeviceAddressTracker(device_info);
            auto&       address_replacer = GetDeviceAddressReplacer(device_info);
            address_replacer.ProcessCmdPushConstants(
                command_buffer_info, stage_flags, offset, size, data, address_tracker);
        }

        // keep track of current push-constants
        command_buffer_info->push_constant_stage_flags     = stage_flags;
        command_buffer_info->push_constant_pipeline_layout = pipeline_layout;
        command_buffer_info->push_constant_data.resize(offset + size, 0);
        memcpy(command_buffer_info->push_constant_data.data() + offset, data, size);
    }
    func(command_buffer, pipeline_layout, stage_flags, offset, size, data);
}

void VulkanReplayConsumerBase::OverrideCmdPushConstants2(
    PFN_vkCmdPushConstants2                            func,
    VulkanCommandBufferInfo*                           command_buffer_info,
    StructPointerDecoder<Decoded_VkPushConstantsInfo>* pPushConstantsInfo)
{
    GFXRECON_ASSERT(func != nullptr && command_buffer_info != nullptr && pPushConstantsInfo != nullptr);

    VkPushConstantsInfo*         push_constants_info      = pPushConstantsInfo->GetPointer();
    Decoded_VkPushConstantsInfo* meta_push_constants_info = pPushConstantsInfo->GetMetaStructPointer();
    GFXRECON_ASSERT(push_constants_info != nullptr && meta_push_constants_info != nullptr);

    VkCommandBuffer  command_buffer  = command_buffer_info->handle;
    VkPipelineLayout pipeline_layout = push_constants_info->layout;
    void*            data            = meta_push_constants_info->pValues.GetPointer();
    GFXRECON_ASSERT(command_buffer != VK_NULL_HANDLE && pipeline_layout != VK_NULL_HANDLE && data != nullptr);

    auto* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);

    VkShaderStageFlags stage_flags = push_constants_info->stageFlags;
    uint32_t           offset      = push_constants_info->offset;
    uint32_t           size        = push_constants_info->size;

    if (UseAddressReplacement(device_info))
    {
        const auto& address_tracker  = GetDeviceAddressTracker(device_info);
        auto&       address_replacer = GetDeviceAddressReplacer(device_info);
        address_replacer.ProcessCmdPushConstants(command_buffer_info, stage_flags, offset, size, data, address_tracker);
    }

    // keep track of current push-constants
    command_buffer_info->push_constant_stage_flags     = stage_flags;
    command_buffer_info->push_constant_pipeline_layout = pipeline_layout;
    command_buffer_info->push_constant_data.resize(offset + size, 0);
    memcpy(command_buffer_info->push_constant_data.data() + offset, data, size);

    func(command_buffer, push_constants_info);
}

void VulkanReplayConsumerBase::MaybeInjectExecutionBarrier(const VulkanCommandBufferInfo* command_buffer_info) const
{
    if (!options_.serialize_render_passes)
    {
        return;
    }

    const VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);
    const auto device_table = GetInjectedDeviceCalls(device_info->handle);
    auto       injected     = device_table.Open();

    // Make sure graphics work before this barrier is completed before doing other graphics work.
    injected.InsertLabel(command_buffer_info->handle, "Serialize rendering");
    injected->CmdPipelineBarrier(command_buffer_info->handle,
                                 VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
                                 VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr);
}

std::vector<format::HandleId> VulkanReplayConsumerBase::GetRenderPassAttachmentImageViewIds(
    const VulkanFramebufferInfo*                         framebuffer_info,
    const VulkanRenderPassInfo*                          render_pass_info,
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* render_pass_begin_info_decoder)
{
    const size_t attachment_count = render_pass_info->attachment_description_final_layouts.size();

    const format::HandleId* attachment_image_view_ids = nullptr;
    if ((framebuffer_info->framebuffer_flags & VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT) ==
        VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT)
    {
        // The attachments for imageless framebuffers are provided in the pNext chain of vkCmdBeginRenderPass
        const auto* attachment_begin_info = GetPNextMetaStruct<Decoded_VkRenderPassAttachmentBeginInfo>(
            render_pass_begin_info_decoder->GetMetaStructPointer()->pNext);

        GFXRECON_ASSERT(attachment_begin_info)
        GFXRECON_ASSERT(attachment_begin_info->pAttachments.GetLength() == attachment_count);
        attachment_image_view_ids = attachment_begin_info->pAttachments.GetPointer();
    }
    else
    {
        GFXRECON_ASSERT(framebuffer_info->attachment_image_view_ids.size() == attachment_count);
        attachment_image_view_ids = framebuffer_info->attachment_image_view_ids.data();
    }
    return { attachment_image_view_ids, attachment_image_view_ids + attachment_count };
}

void VulkanReplayConsumerBase::OverrideCmdBeginRenderPass(
    PFN_vkCmdBeginRenderPass                             func,
    VulkanCommandBufferInfo*                             command_buffer_info,
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* render_pass_begin_info_decoder,
    VkSubpassContents                                    contents)
{
    if (options_.isolate_render_passes)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GetDeviceCommandBufferUtil(device_info).SplitCommandBuffer(command_buffer_info);
    }

    MaybeInjectExecutionBarrier(command_buffer_info);

    const auto render_pass_info_meta = render_pass_begin_info_decoder->GetMetaStructPointer();
    auto       framebuffer_id        = render_pass_info_meta->framebuffer;
    auto       render_pass_id        = render_pass_info_meta->renderPass;
    command_buffer_info->render_pass_contexts.frame_buffer_ids.push_back(framebuffer_id);
    command_buffer_info->render_pass_contexts.active_framebuffer_id = framebuffer_id;
    command_buffer_info->render_pass_contexts.active_render_pass_id = render_pass_id;
    command_buffer_info->render_pass_contexts.active_render_pass_attachment_image_view_ids.clear();
    command_buffer_info->in_rendering_scope = true;

    auto framebuffer_info = object_info_table_->GetVkFramebufferInfo(framebuffer_id);
    auto render_pass_info = object_info_table_->GetVkRenderPassInfo(render_pass_id);
    if ((render_pass_info != nullptr) && (framebuffer_info != nullptr))
    {
        command_buffer_info->render_pass_contexts.active_render_pass_attachment_image_view_ids =
            GetRenderPassAttachmentImageViewIds(framebuffer_info, render_pass_info, render_pass_begin_info_decoder);
    }

    VkCommandBuffer command_buffer = command_buffer_info->handle;

    func(command_buffer, render_pass_begin_info_decoder->GetPointer(), contents);
}

void VulkanReplayConsumerBase::OverrideCmdBeginRenderPass2(
    PFN_vkCmdBeginRenderPass2                            func,
    VulkanCommandBufferInfo*                             command_buffer_info,
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* render_pass_begin_info_decoder,
    StructPointerDecoder<Decoded_VkSubpassBeginInfo>*    subpass_begin_info_decode)
{
    if (options_.isolate_render_passes)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GetDeviceCommandBufferUtil(device_info).SplitCommandBuffer(command_buffer_info);
    }

    MaybeInjectExecutionBarrier(command_buffer_info);

    const auto render_pass_info_meta = render_pass_begin_info_decoder->GetMetaStructPointer();
    auto       framebuffer_id        = render_pass_info_meta->framebuffer;
    auto       render_pass_id        = render_pass_info_meta->renderPass;
    command_buffer_info->render_pass_contexts.frame_buffer_ids.push_back(framebuffer_id);
    command_buffer_info->render_pass_contexts.active_framebuffer_id = framebuffer_id;
    command_buffer_info->render_pass_contexts.active_render_pass_id = render_pass_id;
    command_buffer_info->render_pass_contexts.active_render_pass_attachment_image_view_ids.clear();
    command_buffer_info->in_rendering_scope = true;

    auto framebuffer_info = object_info_table_->GetVkFramebufferInfo(framebuffer_id);
    auto render_pass_info = object_info_table_->GetVkRenderPassInfo(render_pass_id);
    if ((render_pass_info != nullptr) && (framebuffer_info != nullptr))
    {
        command_buffer_info->render_pass_contexts.active_render_pass_attachment_image_view_ids =
            GetRenderPassAttachmentImageViewIds(framebuffer_info, render_pass_info, render_pass_begin_info_decoder);
    }

    VkCommandBuffer command_buffer = command_buffer_info->handle;
    func(command_buffer, render_pass_begin_info_decoder->GetPointer(), subpass_begin_info_decode->GetPointer());
}

void VulkanReplayConsumerBase::UpdateTrackedRenderPassFinalLayouts(VulkanCommandBufferInfo* command_buffer_info)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);

    const auto& attachment_image_view_ids =
        command_buffer_info->render_pass_contexts.active_render_pass_attachment_image_view_ids;
    if (attachment_image_view_ids.empty())
    {
        return;
    }

    auto render_pass_info =
        object_info_table_->GetVkRenderPassInfo(command_buffer_info->render_pass_contexts.active_render_pass_id);
    if (render_pass_info == nullptr)
    {
        return;
    }

    GFXRECON_ASSERT(attachment_image_view_ids.size() == render_pass_info->attachment_description_final_layouts.size());

    for (size_t i = 0; i < render_pass_info->attachment_description_final_layouts.size(); ++i)
    {
        format::HandleId image_view_id = attachment_image_view_ids[i];

        UpdateTrackedImageViewLayout(
            command_buffer_info, image_view_id, render_pass_info->attachment_description_final_layouts[i]);

        // The stencil aspect can have its own final layout
        UpdateTrackedImageViewLayout(
            command_buffer_info, image_view_id, render_pass_info->attachment_description_stencil_final_layouts[i]);
    }
}

void VulkanReplayConsumerBase::UpdateTrackedImageViewLayout(VulkanCommandBufferInfo* command_buffer_info,
                                                            format::HandleId         image_view_id,
                                                            VkImageLayout            layout)
{
    if ((image_view_id == format::kNullHandleId) || (layout == VK_IMAGE_LAYOUT_UNDEFINED))
    {
        return;
    }

    const VulkanImageViewInfo* image_view_info = object_info_table_->GetVkImageViewInfo(image_view_id);
    if (image_view_info == nullptr)
    {
        return;
    }

    VulkanImageInfo* image_info = object_info_table_->GetVkImageInfo(image_view_info->image_id);
    if (image_info == nullptr)
    {
        return;
    }

    InitializeCommandBufferImageLayouts(command_buffer_info, image_info);

    VkImageSubresourceRange range = image_view_info->subresource_range;
    range.aspectMask &= graphics::GetLayoutAspects(layout);

    if (range.aspectMask != 0)
    {
        command_buffer_info->image_layout_barriers[image_view_info->image_id].SetLayout(range, layout);
    }

    image_info->intermediate_layout = layout;
}

void VulkanReplayConsumerBase::UpdateTrackedImageLayoutBarriers(
    VulkanCommandBufferInfo*            command_buffer_info,
    uint32_t                            imageMemoryBarrierCount,
    const Decoded_VkImageMemoryBarrier* image_memory_barriers_meta,
    const VkImageMemoryBarrier*         image_memory_barriers)
{
    for (uint32_t i = 0; i < imageMemoryBarrierCount; ++i)
    {
        format::HandleId image_id = image_memory_barriers_meta[i].image;

        VulkanImageInfo* img_info = object_info_table_->GetVkImageInfo(image_id);
        if (img_info != nullptr)
        {
            InitializeCommandBufferImageLayouts(command_buffer_info, img_info);
            command_buffer_info->image_layout_barriers[image_id].SetLayout(image_memory_barriers[i].subresourceRange,
                                                                           image_memory_barriers[i].newLayout);

            img_info->intermediate_layout = image_memory_barriers[i].newLayout;
        }
    }
}

void VulkanReplayConsumerBase::UpdateTrackedImageLayoutBarriers(
    VulkanCommandBufferInfo*             command_buffer_info,
    uint32_t                             imageMemoryBarrierCount,
    const Decoded_VkImageMemoryBarrier2* image_memory_barriers_meta,
    const VkImageMemoryBarrier2*         image_memory_barriers)
{
    for (uint32_t i = 0; i < imageMemoryBarrierCount; ++i)
    {
        format::HandleId image_id = image_memory_barriers_meta[i].image;

        VulkanImageInfo* img_info = object_info_table_->GetVkImageInfo(image_id);
        if (img_info != nullptr)
        {
            InitializeCommandBufferImageLayouts(command_buffer_info, img_info);
            command_buffer_info->image_layout_barriers[image_id].SetLayout(image_memory_barriers[i].subresourceRange,
                                                                           image_memory_barriers[i].newLayout);

            img_info->intermediate_layout = image_memory_barriers[i].newLayout;
        }
    }
}

void VulkanReplayConsumerBase::UpdateTrackedAttachmentLayout(VulkanCommandBufferInfo*         command_buffer_info,
                                                             const VkRenderingAttachmentInfo* attachment,
                                                             const Decoded_VkRenderingAttachmentInfo* attachment_meta)
{
    if ((attachment == nullptr) || (attachment_meta == nullptr))
    {
        return;
    }

    UpdateTrackedImageViewLayout(command_buffer_info, attachment_meta->imageView, attachment->imageLayout);

    if (attachment->resolveMode != VK_RESOLVE_MODE_NONE)
    {
        UpdateTrackedImageViewLayout(
            command_buffer_info, attachment_meta->resolveImageView, attachment->resolveImageLayout);
    }
}

void VulkanReplayConsumerBase::UpdateTrackedRenderingLayouts(
    VulkanCommandBufferInfo* command_buffer_info, StructPointerDecoder<Decoded_VkRenderingInfo>* rendering_info_decoder)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);

    if (rendering_info_decoder == nullptr)
    {
        return;
    }

    const VkRenderingInfo*         rendering_info = rendering_info_decoder->GetPointer();
    const Decoded_VkRenderingInfo* rendering_meta = rendering_info_decoder->GetMetaStructPointer();
    if ((rendering_info == nullptr) || (rendering_meta == nullptr))
    {
        return;
    }

    if ((rendering_info->pColorAttachments != nullptr) && (rendering_meta->pColorAttachments != nullptr))
    {
        const Decoded_VkRenderingAttachmentInfo* color_meta = rendering_meta->pColorAttachments->GetMetaStructPointer();
        const size_t color_count = std::min(static_cast<size_t>(rendering_info->colorAttachmentCount),
                                            rendering_meta->pColorAttachments->GetLength());
        for (size_t i = 0; (color_meta != nullptr) && (i < color_count); ++i)
        {
            UpdateTrackedAttachmentLayout(command_buffer_info, &rendering_info->pColorAttachments[i], &color_meta[i]);
        }
    }

    UpdateTrackedAttachmentLayout(command_buffer_info,
                                  rendering_info->pDepthAttachment,
                                  (rendering_meta->pDepthAttachment != nullptr)
                                      ? rendering_meta->pDepthAttachment->GetMetaStructPointer()
                                      : nullptr);
    UpdateTrackedAttachmentLayout(command_buffer_info,
                                  rendering_info->pStencilAttachment,
                                  (rendering_meta->pStencilAttachment != nullptr)
                                      ? rendering_meta->pStencilAttachment->GetMetaStructPointer()
                                      : nullptr);
}

void VulkanReplayConsumerBase::PropagateImageLayouts(const VulkanCommandBufferInfo* command_buffer_info)
{
    if (command_buffer_info == nullptr)
    {
        return;
    }

    for (const auto& [image_id, command_buffer_layouts] : command_buffer_info->image_layout_barriers)
    {
        VulkanImageInfo* image_info = object_info_table_->GetVkImageInfo(image_id);
        if (image_info == nullptr)
        {
            continue;
        }

        image_info->subresource_layouts.MergeFrom(command_buffer_layouts);
    }
}

void VulkanReplayConsumerBase::OverrideCmdEndRenderPass(PFN_vkCmdEndRenderPass   func,
                                                        VulkanCommandBufferInfo* command_buffer_info)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);
    func(command_buffer_info->handle);
    UpdateTrackedRenderPassFinalLayouts(command_buffer_info);
    command_buffer_info->render_pass_contexts.active_render_pass_id = format::kNullHandleId;
    command_buffer_info->render_pass_contexts.active_framebuffer_id = format::kNullHandleId;
    command_buffer_info->render_pass_contexts.active_render_pass_attachment_image_view_ids.clear();
    command_buffer_info->in_rendering_scope = false;

    if (options_.isolate_render_passes)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GetDeviceCommandBufferUtil(device_info).SplitCommandBuffer(command_buffer_info);
    }
}

void VulkanReplayConsumerBase::OverrideCmdEndRenderPass2(
    PFN_vkCmdEndRenderPass2                         func,
    VulkanCommandBufferInfo*                        command_buffer_info,
    StructPointerDecoder<Decoded_VkSubpassEndInfo>* pSubpassEndInfo)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);
    func(command_buffer_info->handle, pSubpassEndInfo->GetPointer());
    UpdateTrackedRenderPassFinalLayouts(command_buffer_info);
    command_buffer_info->render_pass_contexts.active_render_pass_id = format::kNullHandleId;
    command_buffer_info->render_pass_contexts.active_framebuffer_id = format::kNullHandleId;
    command_buffer_info->render_pass_contexts.active_render_pass_attachment_image_view_ids.clear();
    command_buffer_info->in_rendering_scope = false;

    if (options_.isolate_render_passes)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GetDeviceCommandBufferUtil(device_info).SplitCommandBuffer(command_buffer_info);
    }
}

void VulkanReplayConsumerBase::OverrideCmdBeginRendering(
    PFN_vkCmdBeginRendering                        func,
    VulkanCommandBufferInfo*                       command_buffer_info,
    StructPointerDecoder<Decoded_VkRenderingInfo>* rendering_info_decoder)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);

    if (options_.isolate_render_passes)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GetDeviceCommandBufferUtil(device_info).SplitCommandBuffer(command_buffer_info);
    }

    const VkRenderingInfo*         rendering_info      = rendering_info_decoder->GetPointer();
    const Decoded_VkRenderingInfo* rendering_info_meta = rendering_info_decoder->GetMetaStructPointer();
    if ((rendering_info != nullptr) && (rendering_info_meta != nullptr))
    {
        VulkanCommandBufferInfo::DynamicRenderingContext context;

        if ((rendering_info->pColorAttachments != nullptr) && (rendering_info_meta->pColorAttachments != nullptr))
        {
            const Decoded_VkRenderingAttachmentInfo* color_meta =
                rendering_info_meta->pColorAttachments->GetMetaStructPointer();
            const size_t color_count = std::min(static_cast<size_t>(rendering_info->colorAttachmentCount),
                                                rendering_info_meta->pColorAttachments->GetLength());
            for (size_t i = 0; (color_meta != nullptr) && (i < color_count); ++i)
            {
                context.color_attachment_ids.push_back(color_meta[i].imageView);
            }
        }

        if ((rendering_info->pDepthAttachment != nullptr) && (rendering_info_meta->pDepthAttachment != nullptr))
        {
            const Decoded_VkRenderingAttachmentInfo* depth_meta =
                rendering_info_meta->pDepthAttachment->GetMetaStructPointer();
            if (depth_meta != nullptr)
            {
                context.depth_attachment = depth_meta->imageView;
            }
        }

        if ((rendering_info->pStencilAttachment != nullptr) && (rendering_info_meta->pStencilAttachment != nullptr))
        {
            const Decoded_VkRenderingAttachmentInfo* stencil_meta =
                rendering_info_meta->pStencilAttachment->GetMetaStructPointer();
            if (stencil_meta != nullptr)
            {
                context.stencil_attachment = stencil_meta->imageView;
            }
        }

        command_buffer_info->dynamic_rendering_contexts.push_back(std::move(context));
    }

    MaybeInjectExecutionBarrier(command_buffer_info);
    command_buffer_info->in_rendering_scope = true;

    func(command_buffer_info->handle, rendering_info_decoder->GetPointer());

    UpdateTrackedRenderingLayouts(command_buffer_info, rendering_info_decoder);
}

void VulkanReplayConsumerBase::OverrideCmdEndRendering(PFN_vkCmdEndRendering    func,
                                                       VulkanCommandBufferInfo* command_buffer_info)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);
    command_buffer_info->in_rendering_scope = false;
    func(command_buffer_info->handle);

    if (options_.isolate_render_passes)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GetDeviceCommandBufferUtil(device_info).SplitCommandBuffer(command_buffer_info);
    }
}

void VulkanReplayConsumerBase::OverrideCmdEndRendering2(
    PFN_vkCmdEndRendering2KHR                            func,
    VulkanCommandBufferInfo*                             command_buffer_info,
    StructPointerDecoder<Decoded_VkRenderingEndInfoKHR>* pRenderingEndInfo)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);
    command_buffer_info->in_rendering_scope = false;
    func(command_buffer_info->handle, pRenderingEndInfo->GetPointer());

    if (options_.isolate_render_passes)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        GetDeviceCommandBufferUtil(device_info).SplitCommandBuffer(command_buffer_info);
    }
}

void VulkanReplayConsumerBase::OverrideCmdTraceRaysKHR(
    PFN_vkCmdTraceRaysKHR                                          func,
    VulkanCommandBufferInfo*                                       command_buffer_info,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pRaygenShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pMissShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pHitShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pCallableShaderBindingTable,
    uint32_t                                                       width,
    uint32_t                                                       height,
    uint32_t                                                       depth)
{
    if (command_buffer_info != nullptr)
    {
        const VulkanDeviceInfo* device_info   = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        VkCommandBuffer         commandBuffer = command_buffer_info->handle;
        VkStridedDeviceAddressRegionKHR* in_pRaygenShaderBindingTable   = pRaygenShaderBindingTable->GetPointer();
        VkStridedDeviceAddressRegionKHR* in_pMissShaderBindingTable     = pMissShaderBindingTable->GetPointer();
        VkStridedDeviceAddressRegionKHR* in_pHitShaderBindingTable      = pHitShaderBindingTable->GetPointer();
        VkStridedDeviceAddressRegionKHR* in_pCallableShaderBindingTable = pCallableShaderBindingTable->GetPointer();

        if (UseAddressReplacement(device_info))
        {
            // identify buffer(s) by their device-address
            const auto& address_tracker  = GetDeviceAddressTracker(device_info);
            auto&       address_replacer = GetDeviceAddressReplacer(device_info);

            GFXRECON_ASSERT(command_buffer_info->bound_pipelines.count(VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR));
            auto bound_pipeline = GetObjectInfoTable().GetVkPipelineInfo(
                command_buffer_info->bound_pipelines[VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR]);
            GFXRECON_ASSERT(bound_pipeline != nullptr)

            address_replacer.ProcessCmdTraceRays(command_buffer_info,
                                                 in_pRaygenShaderBindingTable,
                                                 in_pMissShaderBindingTable,
                                                 in_pHitShaderBindingTable,
                                                 in_pCallableShaderBindingTable,
                                                 address_tracker,
                                                 bound_pipeline->shader_group_handle_map);
        }

        func(commandBuffer,
             in_pRaygenShaderBindingTable,
             in_pMissShaderBindingTable,
             in_pHitShaderBindingTable,
             in_pCallableShaderBindingTable,
             width,
             height,
             depth);
    }
}

void VulkanReplayConsumerBase::OverrideCmdTraceRaysIndirectKHR(
    PFN_vkCmdTraceRaysIndirectKHR                                  func,
    VulkanCommandBufferInfo*                                       command_buffer_info,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pRaygenShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pMissShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pHitShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pCallableShaderBindingTable,
    VkDeviceAddress                                                indirectDeviceAddress)
{
    if (command_buffer_info != nullptr)
    {
        const VulkanDeviceInfo* device_info   = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
        VkCommandBuffer         commandBuffer = command_buffer_info->handle;
        VkStridedDeviceAddressRegionKHR* in_pRaygenShaderBindingTable   = pRaygenShaderBindingTable->GetPointer();
        VkStridedDeviceAddressRegionKHR* in_pMissShaderBindingTable     = pMissShaderBindingTable->GetPointer();
        VkStridedDeviceAddressRegionKHR* in_pHitShaderBindingTable      = pHitShaderBindingTable->GetPointer();
        VkStridedDeviceAddressRegionKHR* in_pCallableShaderBindingTable = pCallableShaderBindingTable->GetPointer();

        if (UseAddressReplacement(device_info))
        {
            // identify buffer(s) by their device-address
            const auto& address_tracker  = GetDeviceAddressTracker(device_info);
            auto&       address_replacer = GetDeviceAddressReplacer(device_info);

            GFXRECON_ASSERT(command_buffer_info->bound_pipelines.count(VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR));
            auto bound_pipeline = GetObjectInfoTable().GetVkPipelineInfo(
                command_buffer_info->bound_pipelines[VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR]);
            GFXRECON_ASSERT(bound_pipeline != nullptr)

            address_replacer.ProcessCmdTraceRays(command_buffer_info,
                                                 in_pRaygenShaderBindingTable,
                                                 in_pMissShaderBindingTable,
                                                 in_pHitShaderBindingTable,
                                                 in_pCallableShaderBindingTable,
                                                 address_tracker,
                                                 bound_pipeline->shader_group_handle_map);

            // remap indirect buffer-address
            auto* indirect_buffer_info = address_tracker.GetBufferByCaptureDeviceAddress(indirectDeviceAddress);
            GFXRECON_ASSERT(indirect_buffer_info != nullptr);

            if (indirect_buffer_info != nullptr)
            {
                uint64_t offset       = indirectDeviceAddress - indirect_buffer_info->capture_address;
                indirectDeviceAddress = indirect_buffer_info->replay_address + offset;
            }
        }

        func(commandBuffer,
             in_pRaygenShaderBindingTable,
             in_pMissShaderBindingTable,
             in_pHitShaderBindingTable,
             in_pCallableShaderBindingTable,
             indirectDeviceAddress);
    }
}

VkResult VulkanReplayConsumerBase::OverrideCreateImageView(
    PFN_vkCreateImageView                                func,
    VkResult                                             original_result,
    VulkanDeviceInfo*                                    device_info,
    StructPointerDecoder<Decoded_VkImageViewCreateInfo>* create_info_decoder,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* allocator_decoder,
    HandlePointerDecoder<VkImageView>*                   view_decoder)
{
    VkDevice                     device      = device_info->handle;
    const VkImageViewCreateInfo* create_info = create_info_decoder->GetPointer();
    const VkAllocationCallbacks* allocator   = GetAllocationCallbacks(allocator_decoder);
    VkImageView*                 out_view    = view_decoder->GetHandlePointer();

    auto                  capture_id           = *view_decoder->GetPointer();
    VkImageViewCreateInfo modified_create_info = *create_info;

    VkOpaqueCaptureDescriptorDataCreateInfoEXT opaque_descriptor_info = {
        VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DESCRIPTOR_DATA_CREATE_INFO_EXT
    };

    auto* img_info = GetObjectInfoTable().GetVkImageInfo(create_info_decoder->GetMetaStructPointer()->image);
    GFXRECON_ASSERT(img_info != nullptr);

    // If image has external format, this format is undefined.
    if (modified_create_info.format == VK_FORMAT_UNDEFINED)
    {
        if (graphics::vulkan_struct_get_pnext<VkSamplerYcbcrConversionInfo>(&modified_create_info))
        {
            // Replaying images with external format is not supported.
            // The imported image is expected to have RGBA8 format.
            modified_create_info.format = VK_FORMAT_R8G8B8A8_UNORM;
        }
    }
    else if (img_info->swapchain_id != format::kNullHandleId)
    {
        auto* swapchain_info = GetObjectInfoTable().GetVkSwapchainKHRInfo(img_info->swapchain_id);
        GFXRECON_ASSERT(swapchain_info != nullptr);

        // If the CreateSwapchainKHR has VkImageFormatListCreateInfo, the swapchain could support multiple view formats.
        // The view format doesn't have to be the same as the swapchain image format.
        if (!swapchain_info->supported_view_formats.empty())
        {
            const auto found = std::find(swapchain_info->supported_view_formats.begin(),
                                         swapchain_info->supported_view_formats.end(),
                                         modified_create_info.format);
            if (found == swapchain_info->supported_view_formats.end())
            {
                modified_create_info.format = swapchain_info->supported_view_formats[0];
            }
        }
        else
        {
            // for swapchain-images set image-view to a fallback format, avoid issues with distorted HDR/SRGB colors.
            // when the swapchain fell back to a BGRA8 format we preserve the captured view's sRGB-ness; for any other
            // fallback format we match the swapchain image format exactly to keep the view format-compatible.
            if (img_info->format == VK_FORMAT_B8G8R8A8_UNORM || img_info->format == VK_FORMAT_B8G8R8A8_SRGB)
            {
                modified_create_info.format =
                    vkuFormatIsSRGB(modified_create_info.format) ? VK_FORMAT_B8G8R8A8_SRGB : VK_FORMAT_B8G8R8A8_UNORM;
            }
            else
            {
                modified_create_info.format = img_info->format;
            }
        }
    }

    if (device_info->property_feature_info.feature_descriptorBufferCaptureReplay && !UseAddressReplacement(device_info))
    {
        if (auto it = device_info->opaque_descriptor_data.find(capture_id);
            it != device_info->opaque_descriptor_data.end())
        {
            modified_create_info.flags |= VK_IMAGE_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT;

            // add to pNext-chain
            opaque_descriptor_info.opaqueCaptureDescriptorData = it->second.data();
            graphics::vulkan_struct_add_pnext(&modified_create_info, &opaque_descriptor_info);
        }
        else
        {
            GFXRECON_LOG_DEBUG("Opaque descriptor-data is not available for VkImageView object (ID = %" PRIu64 ")",
                               capture_id);
        }
    }

    VkResult result = func(device, &modified_create_info, allocator, out_view);

    if (result == VK_SUCCESS && *out_view != VK_NULL_HANDLE)
    {
        auto* image_view_info = static_cast<VulkanImageViewInfo*>(view_decoder->GetConsumerData(0));
        GFXRECON_ASSERT(image_view_info != nullptr);

        image_view_info->image_id          = create_info_decoder->GetMetaStructPointer()->image;
        image_view_info->subresource_range = modified_create_info.subresourceRange;
    }

    // clean potential opaque creation-data
    device_info->opaque_descriptor_data.erase(capture_id);

    return result;
}

VkResult
VulkanReplayConsumerBase::OverrideCreateSampler(PFN_vkCreateSampler                                func,
                                                VkResult                                           original_result,
                                                VulkanDeviceInfo*                                  device_info,
                                                StructPointerDecoder<Decoded_VkSamplerCreateInfo>* create_info_decoder,
                                                StructPointerDecoder<Decoded_VkAllocationCallbacks>* allocator_decoder,
                                                HandlePointerDecoder<VkSampler>*                     sampler_decoder)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    VkDevice                     device      = device_info->handle;
    const VkSamplerCreateInfo*   create_info = create_info_decoder->GetPointer();
    const VkAllocationCallbacks* allocator   = GetAllocationCallbacks(allocator_decoder);
    VkSampler*                   out_sampler = sampler_decoder->GetHandlePointer();

    auto                capture_id           = *sampler_decoder->GetPointer();
    VkSamplerCreateInfo modified_create_info = *create_info;

    VkOpaqueCaptureDescriptorDataCreateInfoEXT opaque_descriptor_info = {
        VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DESCRIPTOR_DATA_CREATE_INFO_EXT
    };

    if (device_info->property_feature_info.feature_descriptorBufferCaptureReplay && !UseAddressReplacement(device_info))
    {
        if (auto it = device_info->opaque_descriptor_data.find(capture_id);
            it != device_info->opaque_descriptor_data.end())
        {
            modified_create_info.flags |= VK_SAMPLER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT;

            // add to pNext-chain
            opaque_descriptor_info.opaqueCaptureDescriptorData = it->second.data();
            graphics::vulkan_struct_add_pnext(&modified_create_info, &opaque_descriptor_info);
        }
        else
        {
            GFXRECON_LOG_DEBUG("Opaque descriptor-data is not available for VkSampler object (ID = %" PRIu64 ")",
                               capture_id);
        }
    }

    VkResult result = func(device, &modified_create_info, allocator, out_sampler);

    // clean potential opaque creation-data
    device_info->opaque_descriptor_data.erase(capture_id);

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideRegisterCustomBorderColorEXT(
    PFN_vkRegisterCustomBorderColorEXT                                     func,
    VkResult                                                               original_result,
    const VulkanDeviceInfo*                                                device_info,
    StructPointerDecoder<Decoded_VkSamplerCustomBorderColorCreateInfoEXT>* border_color_decoder,
    VkBool32                                                               request_index,
    PointerDecoder<uint32_t>*                                              index_decoder)
{
    GFXRECON_UNREFERENCED_PARAMETER(request_index);
    GFXRECON_ASSERT((device_info != nullptr) && (index_decoder != nullptr) && !index_decoder->IsNull());

    // A failed registration has no effect, and the captured index was not written.
    if (original_result != VK_SUCCESS)
    {
        return original_result;
    }

    // Captured samplers and heap descriptors hold the capture-time index, so request that index.
    uint32_t* index = index_decoder->GetOutputPointer();
    *index          = *index_decoder->GetPointer();

    return func(device_info->handle, border_color_decoder->GetPointer(), VK_TRUE, index);
}

VkResult VulkanReplayConsumerBase::OverrideCreateFramebuffer(
    PFN_vkCreateFramebuffer                                func,
    VkResult                                               original_result,
    const VulkanDeviceInfo*                                device_info,
    StructPointerDecoder<Decoded_VkFramebufferCreateInfo>* create_info_decoder,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*   allocator_decoder,
    HandlePointerDecoder<VkFramebuffer>*                   frame_buffer_decoder)
{
    VkDevice                       device          = device_info->handle;
    const VkFramebufferCreateInfo* create_info     = create_info_decoder->GetPointer();
    const VkAllocationCallbacks*   allocator       = GetAllocationCallbacks(allocator_decoder);
    VkFramebuffer*                 out_framebuffer = frame_buffer_decoder->GetHandlePointer();

    VkResult result = func(device, create_info, allocator, out_framebuffer);

    if ((result == VK_SUCCESS) && ((*out_framebuffer) != VK_NULL_HANDLE))
    {
        auto framebuffer_info = reinterpret_cast<VulkanFramebufferInfo*>(frame_buffer_decoder->GetConsumerData(0));
        GFXRECON_ASSERT(framebuffer_info != nullptr);

        framebuffer_info->framebuffer_flags = create_info->flags;

        if ((create_info->attachmentCount > 0) && (create_info->pAttachments != nullptr) &&
            ((create_info->flags & VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT) != VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT))
        {
            for (uint32_t i = 0; i < create_info->attachmentCount; ++i)
            {
                framebuffer_info->attachment_image_view_ids.push_back(
                    create_info_decoder->GetMetaStructPointer()->pAttachments.GetPointer()[i]);
            }
        }
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideFrameBoundaryANDROID(PFN_vkFrameBoundaryANDROID func,
                                                            const VulkanDeviceInfo*    device_info,
                                                            const VulkanSemaphoreInfo* semaphore_info,
                                                            const VulkanImageInfo*     image_info)
{
    GFXRECON_ASSERT(device_info != nullptr);

    if (screenshot_controller_ != nullptr && !options_.screenshot_ignore_frameBoundaryAndroid)
    {
        if (screenshot_controller_->IsScreenshotFrame())
        {
            if (screenshot_json_ != nullptr)
            {
                screenshot_json_->BeginFrameFrameBoundaryANDROID(
                    "vkFrameBoundaryANDROID", nullptr, std::nullopt, block_index_, semaphore_info);
            }

            if (image_info != nullptr)
            {
                const std::string filename_prefix = screenshot_controller_->FilenameFor();

                auto instance_table = GetInstanceTable(device_info->parent);
                GFXRECON_ASSERT(instance_table != nullptr);

                VkPhysicalDeviceMemoryProperties memory_properties;
                instance_table->GetPhysicalDeviceMemoryProperties(device_info->parent, &memory_properties);

                ScreenshotRequest request;
                request.width  = image_info->extent.width;
                request.height = image_info->extent.height;
                request.scale =
                    screenshot_controller_->ResolveScale(image_info->extent.width, image_info->extent.height);

                const VkImageLayout image_layout =
                    image_info->subresource_layouts.GetSubresourceLayout(VK_IMAGE_ASPECT_COLOR_BIT, 0, 0);

                VulkanScreenshotSource::Image source_image;
                source_image.handle               = image_info->handle;
                source_image.format               = image_info->format;
                source_image.type                 = image_info->type;
                source_image.tiling               = image_info->tiling;
                source_image.sample_count         = image_info->sample_count;
                source_image.queue_family_indices = image_info->queue_family_indices;
                source_image.layer_layouts        = { image_layout };

                VulkanScreenshotSource source(device_info,
                                              GetInjectedDeviceCalls(device_info->handle),
                                              GetInstanceTable(device_info->parent),
                                              memory_properties,
                                              source_image);

                VulkanScreenshotJson::OutputSource image_source;
                if (screenshot_json_ != nullptr)
                {
                    image_source = screenshot_json_->ImageSource("frameBoundaryImage", image_info->capture_id);
                }
                const VulkanScreenshotJson::OutputImage json_output_image{
                    image_info->format, request.width, request.height, VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR
                };
                WriteScreenshotOutput(source, request, filename_prefix, json_output_image, image_source);
            }
            else if (screenshot_json_ != nullptr)
            {
                screenshot_json_->SkipFrame(screenshot_reason::kFrameBoundaryAndroidNoImage,
                                            "vkFrameBoundaryANDROID was called without an image",
                                            false);
            }
        }

        EndScreenshotFrame(std::nullopt);
    }

    bool presented_ad_hoc = false;

    if (options_.swapchain_option == util::SwapchainOption::kVirtual)
    {
        CommonObjectInfoTable& object_info_table = GetObjectInfoTable();

        VulkanPhysicalDeviceInfo* physical_device_info =
            object_info_table.GetVkPhysicalDeviceInfo(device_info->parent_id);
        GFXRECON_ASSERT(physical_device_info != nullptr);

        VulkanInstanceInfo* instance_info = object_info_table.GetVkInstanceInfo(physical_device_info->parent_id);
        GFXRECON_ASSERT(instance_info != nullptr);

        const graphics::VulkanInstanceTable* instance_table = GetInstanceTable(instance_info->handle);

        presented_ad_hoc = swapchain_->PresentImageAdHoc(device_info,
                                                         semaphore_info,
                                                         image_info,
                                                         instance_info,
                                                         instance_table,
                                                         GetInjectedDeviceCalls(device_info->handle),
                                                         application_.get(),
                                                         {});
    }

    if (!presented_ad_hoc)
    {
        VkDevice    device    = device_info->handle;
        VkSemaphore semaphore = semaphore_info ? semaphore_info->handle : VK_NULL_HANDLE;
        VkImage     image     = image_info ? image_info->handle : VK_NULL_HANDLE;
        func(device, semaphore, image);
    }
}

// We want to allow skipping the query for tool properties because the capture layer actually adds this extension
// and the application may end up using the query.  However, this extension may not be present for replay, so
// we stub it out in that case.  This will generate warnings in the GfxReconstruct output, but it shouldn't result
// in a failure.
VkResult VulkanReplayConsumerBase::OverrideGetPhysicalDeviceToolProperties(
    PFN_vkGetPhysicalDeviceToolProperties                         func,
    VkResult                                                      original_result,
    const VulkanPhysicalDeviceInfo*                               physical_device_info,
    PointerDecoder<uint32_t>*                                     pToolCount,
    StructPointerDecoder<Decoded_VkPhysicalDeviceToolProperties>* pToolProperties)
{
    const auto& instance_extensions = physical_device_info->parent_info.enabled_extensions;
    if (std::find(instance_extensions.begin(), instance_extensions.end(), VK_EXT_TOOLING_INFO_EXTENSION_NAME) !=
        instance_extensions.end())
    {
        return func(physical_device_info->handle, pToolCount->GetOutputPointer(), pToolProperties->GetOutputPointer());
    }
    else
    {
        GFXRECON_LOG_WARNING_ONCE(
            "The captured application used vkGetPhysicalDeviceToolProperties. This is not supported by "
            "the replay device, so replay may fail.");
        *pToolCount->GetOutputPointer() = 0;
        return VK_SUCCESS;
    }
}

VkResult
VulkanReplayConsumerBase::OverrideWaitSemaphores(PFN_vkWaitSemaphores    func,
                                                 VkResult                original_result,
                                                 const VulkanDeviceInfo* device_info,
                                                 const StructPointerDecoder<Decoded_VkSemaphoreWaitInfo>* pInfo,
                                                 uint64_t                                                 timeout)
{
    assert((device_info != nullptr) && (pInfo != nullptr) && !pInfo->IsNull() && (pInfo->GetPointer() != nullptr));
    VkDevice                   device    = device_info->handle;
    const VkSemaphoreWaitInfo* wait_info = pInfo->GetPointer();
    VkResult                   result;

    // If expected result is VK_SUCCESS, ensure that vkWaitSemaphores waits until semaphores
    // are available by using a timeout of UINT64_MAX.
    // If expected result is VK_TIMEOUT, try to get a timeout by using a timeout of 0.
    // If expected result is anything else, use the passed in timeout value.
    if (original_result == VK_SUCCESS)
    {
        timeout = std::numeric_limits<uint64_t>::max();
    }
    else if (original_result == VK_TIMEOUT)
    {
        timeout = 0;
    }
    result = func(device, wait_info, timeout);
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideAcquireProfilingLockKHR(
    PFN_vkAcquireProfilingLockKHR                                      func,
    VkResult                                                           original_result,
    const VulkanDeviceInfo*                                            device_info,
    const StructPointerDecoder<Decoded_VkAcquireProfilingLockInfoKHR>* pInfo)
{
    assert((device_info != nullptr) && (pInfo != nullptr) && !pInfo->IsNull() && (pInfo->GetPointer() != nullptr));
    VkDevice                             device       = device_info->handle;
    const VkAcquireProfilingLockInfoKHR* acquire_info = pInfo->GetPointer();
    VkResult                             result;

    // If expected result is VK_SUCCESS, ensure that vkAcquireProfilingLockKHR waits for locks
    // using a timeout of UINT64_MAX.
    // If expected result is VK_TIMEOUT, try to get a timeout by using a timeout of 0.
    // If expected result is anything else, use the passed in timeout value.
    VkAcquireProfilingLockInfoKHR modified_acquire_info = *acquire_info;
    if (original_result == VK_SUCCESS)
    {
        modified_acquire_info.timeout = std::numeric_limits<uint64_t>::max();
    }
    else if (original_result == VK_TIMEOUT)
    {
        modified_acquire_info.timeout = 0;
    }
    result = func(device, &modified_acquire_info);
    return result;
}

// Wait forever for VK_SUCCESS, not at all for VK_TIMEOUT, otherwise use the captured timeout.
static uint64_t SelectPresentWaitTimeout(VkResult original_result, uint64_t timeout)
{
    if (original_result == VK_SUCCESS)
    {
        return std::numeric_limits<uint64_t>::max();
    }
    else if (original_result == VK_TIMEOUT)
    {
        return 0;
    }
    return timeout;
}

// Replay is single-threaded, so waiting for an ID it never presented (e.g. trimmed capture) would hang forever.
static bool
IsPresentIdPresented(const VulkanSwapchainKHRInfo* swapchain_info, uint64_t present_id, const char* api_name)
{
    if (present_id <= swapchain_info->last_present_id)
    {
        return true;
    }

    GFXRECON_LOG_DEBUG("Skipping %s for present ID %" PRIu64 ", replay has presented up to ID %" PRIu64
                       " to swapchain (ID = %" PRIu64 ")",
                       api_name,
                       present_id,
                       swapchain_info->last_present_id,
                       swapchain_info->capture_id);
    return false;
}

VkResult VulkanReplayConsumerBase::OverrideWaitForPresentKHR(PFN_vkWaitForPresentKHR func,
                                                             VkResult                original_result,
                                                             const VulkanDeviceInfo* device_info,
                                                             VulkanSwapchainKHRInfo* swapchain_info,
                                                             uint64_t                presentid,
                                                             uint64_t                timeout)
{
    assert((device_info != nullptr) && (swapchain_info != nullptr));

    if (!IsPresentIdPresented(swapchain_info, presentid, "vkWaitForPresentKHR"))
    {
        return original_result;
    }

    return func(
        device_info->handle, swapchain_info->handle, presentid, SelectPresentWaitTimeout(original_result, timeout));
}

VkResult VulkanReplayConsumerBase::OverrideWaitForPresent2KHR(
    PFN_vkWaitForPresent2KHR                                   func,
    VkResult                                                   original_result,
    const VulkanDeviceInfo*                                    device_info,
    VulkanSwapchainKHRInfo*                                    swapchain_info,
    const StructPointerDecoder<Decoded_VkPresentWait2InfoKHR>* pPresentWait2Info)
{
    GFXRECON_ASSERT((device_info != nullptr) && (swapchain_info != nullptr) && (pPresentWait2Info != nullptr));

    const VkPresentWait2InfoKHR* present_wait2_info = pPresentWait2Info->GetPointer();
    GFXRECON_ASSERT(present_wait2_info != nullptr);

    // Replay created the swapchain without present wait2 support, or did not create it.
    if (!swapchain_info->present_wait2_enabled)
    {
        GFXRECON_LOG_DEBUG("Skipping vkWaitForPresent2KHR for swapchain (ID = %" PRIu64
                           "), which replay created without VK_KHR_present_wait2 support",
                           swapchain_info->capture_id);
        return original_result;
    }

    if (!IsPresentIdPresented(swapchain_info, present_wait2_info->presentId, "vkWaitForPresent2KHR"))
    {
        return original_result;
    }

    VkPresentWait2InfoKHR modified_present_wait2_info = *present_wait2_info;
    modified_present_wait2_info.timeout = SelectPresentWaitTimeout(original_result, present_wait2_info->timeout);

    return func(device_info->handle, swapchain_info->handle, &modified_present_wait2_info);
}

void VulkanReplayConsumerBase::MapDescriptorUpdateTemplateHandles(
    const VulkanDescriptorUpdateTemplateInfo* update_template_info, DescriptorUpdateTemplateDecoder* decoder)
{
    assert(decoder != nullptr);

    size_t image_info_count        = decoder->GetImageInfoCount();
    size_t buffer_info_count       = decoder->GetBufferInfoCount();
    size_t texel_buffer_view_count = decoder->GetTexelBufferViewCount();
    size_t accel_struct_count      = decoder->GetAccelerationStructureKHRCount();

    if (image_info_count > 0)
    {
        if (update_template_info != nullptr)
        {
            assert(update_template_info->descriptor_image_types.size() >= image_info_count);

            Decoded_VkDescriptorImageInfo* structs = decoder->GetImageInfoMetaStructPointer();
            for (size_t i = 0; i < image_info_count; ++i)
            {
                MapStructHandles(update_template_info->descriptor_image_types[i], &structs[i], *object_info_table_);
            }
        }
        else
        {
            GFXRECON_LOG_ERROR("Missing descriptor update template image descriptor type info; attempting to map both "
                               "VkDescriptorImageInfo handles");

            Decoded_VkDescriptorImageInfo* structs = decoder->GetImageInfoMetaStructPointer();
            for (size_t i = 0; i < image_info_count; ++i)
            {
                MapStructHandles(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, &structs[i], *object_info_table_);
            }
        }
    }

    if (buffer_info_count > 0)
    {
        MapStructArrayHandles(decoder->GetBufferInfoMetaStructPointer(), buffer_info_count, *object_info_table_);
    }

    if (texel_buffer_view_count > 0)
    {
        auto texel_buffer_view_ids     = decoder->GetTexelBufferViewHandleIdsPointer();
        auto texel_buffer_view_handles = decoder->GetTexelBufferViewPointer();

        for (size_t i = 0; i < texel_buffer_view_count; ++i)
        {
            auto texel_buffer_view_info = object_info_table_->GetVkBufferViewInfo(texel_buffer_view_ids[i]);

            if (texel_buffer_view_info != nullptr)
            {
                texel_buffer_view_handles[i] = texel_buffer_view_info->handle;
            }
            else
            {
                texel_buffer_view_handles[i] = VK_NULL_HANDLE;
            }
        }
    }

    if (accel_struct_count > 0)
    {
        auto accel_struct_ids     = decoder->GetAccelerationStructureKHRHandleIdsPointer();
        auto accel_struct_handles = decoder->GetAccelerationStructureKHRPointer();

        for (size_t i = 0; i < accel_struct_count; ++i)
        {
            auto accel_struct_info = object_info_table_->GetVkAccelerationStructureKHRInfo(accel_struct_ids[i]);

            if (accel_struct_info != nullptr)
            {
                accel_struct_handles[i] = accel_struct_info->handle;
            }
            else
            {
                accel_struct_handles[i] = VK_NULL_HANDLE;
            }
        }
    }
}

void VulkanReplayConsumerBase::GetImportedSemaphores(const HandlePointerDecoder<VkSemaphore>& semaphore_data,
                                                     std::unordered_set<VkSemaphore>*         imported_semaphores)
{
    assert(imported_semaphores != nullptr);

    const format::HandleId* semaphore_ids = semaphore_data.GetPointer();
    if (semaphore_ids != nullptr)
    {
        size_t count = semaphore_data.GetLength();

        for (uint32_t i = 0; i < count; ++i)
        {
            const VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(semaphore_ids[i]);
            if ((semaphore_info != nullptr) && semaphore_info->is_external)
            {
                imported_semaphores->insert(semaphore_info->handle);
            }
        }
    }
}

void VulkanReplayConsumerBase::GetImportedSemaphores(
    const StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* semaphore_info_data,
    std::unordered_set<VkSemaphore>*                           imported_semaphores)
{
    assert(imported_semaphores != nullptr);

    const Decoded_VkSemaphoreSubmitInfo* semaphore_infos = semaphore_info_data->GetMetaStructPointer();
    if (semaphore_infos != nullptr)
    {
        size_t count = semaphore_info_data->GetLength();

        for (uint32_t i = 0; i < count; ++i)
        {
            const VulkanSemaphoreInfo* semaphore_info =
                object_info_table_->GetVkSemaphoreInfo(semaphore_infos[i].semaphore);
            if ((semaphore_info != nullptr) && semaphore_info->is_external)
            {
                imported_semaphores->insert(semaphore_info->handle);
            }
        }
    }
}

void VulkanReplayConsumerBase::SignalShadowSemaphore(VulkanSemaphoreInfo*             semaphore_info,
                                                     std::unordered_set<VkSemaphore>* shadow_semaphores)
{
    if (semaphore_info->shadow_signaled)
    {
        // If found, unsignal the semaphore to represent it being used.
        shadow_semaphores->insert(semaphore_info->handle);
        semaphore_info->shadow_signaled = false;
        shadow_semaphores_.erase(semaphore_info->handle);
    }
    else if (semaphore_info->signaled)
    {
        // If the semaphore was signaled with VkSubmitInfo we need to wait on it
        // and mark that it has been waited on
        semaphore_info->signaled = false;
    }
}

void VulkanReplayConsumerBase::GetShadowSemaphores(const HandlePointerDecoder<VkSemaphore>& semaphore_data,
                                                   std::unordered_set<VkSemaphore>*         shadow_semaphores)
{
    assert(shadow_semaphores != nullptr);

    const format::HandleId* semaphore_ids = semaphore_data.GetPointer();
    if (semaphore_ids != nullptr)
    {
        size_t count = semaphore_data.GetLength();

        for (uint32_t i = 0; i < count; ++i)
        {
            VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(semaphore_ids[i]);
            if (semaphore_info != nullptr)
            {
                SignalShadowSemaphore(semaphore_info, shadow_semaphores);
            }
        }
    }
}

void VulkanReplayConsumerBase::GetShadowSemaphores(
    const StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* semaphore_info_data,
    std::unordered_set<VkSemaphore>*                           shadow_semaphores)
{
    assert(shadow_semaphores != nullptr);

    const Decoded_VkSemaphoreSubmitInfo* semaphore_infos = semaphore_info_data->GetMetaStructPointer();
    if (semaphore_infos != nullptr)
    {
        size_t count = semaphore_info_data->GetLength();

        for (uint32_t i = 0; i < count; ++i)
        {
            VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(semaphore_infos[i].semaphore);
            if (semaphore_info != nullptr)
            {
                SignalShadowSemaphore(semaphore_info, shadow_semaphores);
            }
        }
    }
}

void VulkanReplayConsumerBase::TrackSemaphoreForwardProgress(const HandlePointerDecoder<VkSemaphore>& semaphore_data,
                                                             const std::unordered_set<VkSemaphore>& removed_semaphores)
{
    const format::HandleId* semaphore_ids = semaphore_data.GetPointer();
    if (semaphore_ids != nullptr)
    {
        size_t count = semaphore_data.GetLength();

        for (uint32_t i = 0; i < count; ++i)
        {
            VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(semaphore_ids[i]);
            if (semaphore_info != nullptr)
            {
                // A removed wait makes no forward progress.
                semaphore_info->forward_progress = !removed_semaphores.contains(semaphore_info->handle);
            }
        }
    }
}

void VulkanReplayConsumerBase::TrackSemaphoreForwardProgress(
    const StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* semaphore_info_data,
    const std::unordered_set<VkSemaphore>&                     removed_semaphores)
{
    const Decoded_VkSemaphoreSubmitInfo* semaphore_infos = semaphore_info_data->GetMetaStructPointer();
    if (semaphore_infos != nullptr)
    {
        size_t count = semaphore_info_data->GetLength();

        for (uint32_t i = 0; i < count; ++i)
        {
            VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(semaphore_infos[i].semaphore);
            if (semaphore_info != nullptr)
            {
                // A removed wait makes no forward progress.
                semaphore_info->forward_progress = !removed_semaphores.contains(semaphore_info->handle);
            }
        }
    }
}

void VulkanReplayConsumerBase::GetNonForwardProgress(const HandlePointerDecoder<VkSemaphore>& semaphore_data,
                                                     std::unordered_set<VkSemaphore>* non_forward_progress_semaphores)
{
    assert(non_forward_progress_semaphores != nullptr);

    const format::HandleId* semaphore_ids = semaphore_data.GetPointer();
    if (semaphore_ids != nullptr)
    {
        size_t count = semaphore_data.GetLength();

        for (uint32_t i = 0; i < count; ++i)
        {
            VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(semaphore_ids[i]);
            if ((semaphore_info != nullptr) && (semaphore_info->forward_progress == false))
            {
                if (!semaphore_info->signaled)
                {
                    semaphore_info->signaled = true;
                }
                else
                {
                    non_forward_progress_semaphores->insert(semaphore_info->handle);
                }
            }
        }
    }
}

void VulkanReplayConsumerBase::GetNonForwardProgress(
    const StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* semaphore_info_data,
    std::unordered_set<VkSemaphore>*                           non_forward_progress_semaphores)
{
    assert(non_forward_progress_semaphores != nullptr);

    const Decoded_VkSemaphoreSubmitInfo* semaphore_infos = semaphore_info_data->GetMetaStructPointer();
    if (semaphore_infos != nullptr)
    {
        size_t count = semaphore_info_data->GetLength();

        for (uint32_t i = 0; i < count; ++i)
        {
            VulkanSemaphoreInfo* semaphore_info = object_info_table_->GetVkSemaphoreInfo(semaphore_infos[i].semaphore);
            if ((semaphore_info != nullptr) && !semaphore_info->forward_progress)
            {
                if (!semaphore_info->signaled)
                {
                    semaphore_info->signaled = true;
                }
                else
                {
                    non_forward_progress_semaphores->insert(semaphore_info->handle);
                }
            }
        }
    }
}

VkResult VulkanReplayConsumerBase::CreateSwapchainImage(const VulkanDeviceInfo*  device_info,
                                                        const VkImageCreateInfo* image_create_info,
                                                        VkImage*                 image,
                                                        VulkanImageInfo*         image_info)
{
    // TODO - Rename/repurpose CreateStagingImage to be more allow single place to create image resources.
    VulkanResourceAllocator* allocator = device_info->allocator.get();
    assert(allocator != nullptr);

    VulkanResourceAllocator::ResourceData allocator_image_data;
    VkResult result = allocator->CreateImageDirect(image_create_info, nullptr, image, &allocator_image_data);

    if (result == VK_SUCCESS)
    {
        VkDeviceMemory                      memory                = VK_NULL_HANDLE;
        VulkanResourceAllocator::MemoryData allocator_memory_data = 0;
        VkMemoryRequirements                memory_reqs;

        {
            auto device_table = GetInjectedDeviceCalls(device_info->handle);
            auto injected     = device_table.Open();
            injected->GetImageMemoryRequirements(device_info->handle, *image, &memory_reqs);
        }

        // TODO - Move this and VulkanResourceInitializer::GetVkMemoryTypeIndex to common place
        // Can be any flag
        VkMemoryPropertyFlags property_flags    = VK_QUEUE_FLAG_BITS_MAX_ENUM;
        uint32_t              memory_type_index = std::numeric_limits<uint32_t>::max();
        {
            // TODO - Probably useful to save memory properties as class variable
            VkPhysicalDeviceMemoryProperties properties;
            auto                             instance_table = GetInstanceTable(device_info->parent);
            assert(instance_table != nullptr);
            instance_table->GetPhysicalDeviceMemoryProperties(device_info->parent, &properties);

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

        result = allocator->AllocateMemoryDirect(&alloc_info, nullptr, &memory, &allocator_memory_data);

        if (result == VK_SUCCESS)
        {
            VkMemoryPropertyFlags flags;
            result = allocator->BindImageMemoryDirect(
                *image, memory, 0, allocator_image_data, allocator_memory_data, &flags);
        }

        if (result == VK_SUCCESS)
        {
            // Only need to save data that is used to delete image
            // Normal swapchain images don't carry any consumer data
            image_info->handle                = *image;
            image_info->allocator_data        = allocator_image_data;
            image_info->memory                = memory;
            image_info->memory_allocator_data = allocator_memory_data;
        }
        else
        {
            allocator->DestroyImageDirect(*image, nullptr, allocator_image_data);
        }
    }
    return result;
}

void VulkanReplayConsumerBase::UpdateDescriptorSetInfoWithTemplate(
    VulkanDescriptorSetInfo*                  desc_set_info,
    const VulkanDescriptorUpdateTemplateInfo* template_info,
    const DescriptorUpdateTemplateDecoder*    decoder) const
{
    if (desc_set_info != nullptr)
    {
        size_t image_info_count        = 0;
        size_t buffer_info_count       = 0;
        size_t texel_buffer_view_count = 0;
        size_t accel_struct_count      = 0;

        for (const auto& entry : template_info->entries)
        {
            const VkDescriptorType type              = entry.descriptorType;
            const uint32_t         binding_index     = entry.dstBinding;
            const uint32_t         count             = entry.descriptorCount;
            const uint32_t         dst_array_element = entry.dstArrayElement;

            desc_set_info->descriptors[binding_index].desc_type = type;

            switch (type)
            {
                case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
                case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
                case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
                case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
                {
                    const Decoded_VkDescriptorImageInfo* img_desc_info = decoder->GetImageInfoMetaStructPointer();
                    assert(img_desc_info != nullptr);

                    for (uint32_t i = 0; i < count; ++i)
                    {
                        const uint32_t             array_index = dst_array_element + i;
                        const VulkanImageViewInfo* img_view_info =
                            object_info_table_->GetVkImageViewInfo(img_desc_info[image_info_count].imageView);
                        desc_set_info->descriptors[binding_index].image_info[array_index] = {
                            img_view_info, img_desc_info[image_info_count].decoded_value->imageLayout
                        };
                        ++image_info_count;
                    }
                }
                break;

                case VK_DESCRIPTOR_TYPE_SAMPLER:
                {
                    image_info_count += count;
                }
                break;

                case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
                case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
                case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
                case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
                {
                    const Decoded_VkDescriptorBufferInfo* buf_desc_info = decoder->GetBufferInfoMetaStructPointer();
                    assert(buf_desc_info != nullptr);

                    for (uint32_t i = 0; i < count; ++i)
                    {
                        const uint32_t          array_index = dst_array_element + i;
                        const VulkanBufferInfo* buf_info =
                            object_info_table_->GetVkBufferInfo(buf_desc_info[buffer_info_count].buffer);
                        assert(buf_info != nullptr);

                        desc_set_info->descriptors[binding_index].buffer_info[array_index] = {
                            buf_info,
                            buf_desc_info[buffer_info_count].decoded_value->offset,
                            buf_desc_info[buffer_info_count].decoded_value->range
                        };

                        ++buffer_info_count;
                    }
                }
                break;

                case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
                case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
                {
                    const format::HandleId* buffer_view_ids = decoder->GetTexelBufferViewHandleIdsPointer();
                    assert(buffer_view_ids != nullptr);

                    for (uint32_t i = 0; i < count; ++i)
                    {
                        const uint32_t              array_index = dst_array_element + i;
                        const VulkanBufferViewInfo* buf_view_info =
                            object_info_table_->GetVkBufferViewInfo(buffer_view_ids[texel_buffer_view_count]);
                        assert(buf_view_info != nullptr);

                        desc_set_info->descriptors[binding_index].texel_buffer_view_info[array_index] = buf_view_info;

                        ++texel_buffer_view_count;
                    }
                }
                break;

                case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
                {
                    const format::HandleId* as_ids = decoder->GetAccelerationStructureKHRHandleIdsPointer();
                    for (uint32_t i = 0; i < count; ++i)
                    {
                        const uint32_t array_index = dst_array_element + i;
                        const auto*    as_info =
                            object_info_table_->GetVkAccelerationStructureKHRInfo(as_ids[accel_struct_count]);
                        desc_set_info->descriptors[binding_index].acceleration_structs_khr_info[array_index] = as_info;
                        ++accel_struct_count;
                    }
                }
                break;

                default:
                    GFXRECON_LOG_WARNING("%s() Unrecognized/Unhandled descriptor type (%s)",
                                         __func__,
                                         util::ToString<VkDescriptorType>(type).c_str());
                    break;
            }
        }

        // Sanity checks. These should match else we missed something from the template
        assert(image_info_count == decoder->GetImageInfoCount());
        assert(buffer_info_count == decoder->GetBufferInfoCount());
        assert(texel_buffer_view_count == decoder->GetTexelBufferViewCount());
        assert(accel_struct_count == decoder->GetAccelerationStructureKHRCount());
    }
}

VulkanDeviceAddressTracker&
VulkanReplayConsumerBase::GetDeviceAddressTracker(const decode::VulkanDeviceInfo* device_info)
{
    auto& address_tracker = device_contexts_[device_info].address_tracker;
    if (!address_tracker)
    {
        address_tracker.emplace(*object_info_table_);
    }
    return *address_tracker;
}

VulkanAddressReplacer& VulkanReplayConsumerBase::GetDeviceAddressReplacer(const decode::VulkanDeviceInfo* device_info)
{
    auto& address_replacer = device_contexts_[device_info].address_replacer;
    if (!address_replacer)
    {
        address_replacer.emplace(device_info,
                                 GetInjectedDeviceCalls(device_info->handle),
                                 GetInstanceTable(device_info->parent),
                                 *object_info_table_);
    }
    return *address_replacer;
}

VulkanFrameWarmUp& VulkanReplayConsumerBase::GetDeviceFrameWarmUp(const VulkanDeviceInfo* device_info)
{
    auto& frame_warm_up = device_contexts_[device_info].frame_warm_up;
    if (!frame_warm_up)
    {
        frame_warm_up.emplace(device_info,
                              GetInjectedDeviceCalls(device_info->handle),
                              GetInstanceTable(device_info->parent),
                              *object_info_table_,
                              options_.frame_warm_up_spirv_path,
                              options_.frame_warm_up_load);
    }
    return *frame_warm_up;
}

VulkanCommandBufferUtil& VulkanReplayConsumerBase::GetDeviceCommandBufferUtil(const VulkanDeviceInfo* device_info)
{
    auto& command_buffer_util = device_contexts_[device_info].command_buffer_util;
    if (command_buffer_util)
    {
        return *command_buffer_util;
    }

    auto* decoder = dynamic_cast<VulkanStateRecordingDecoder*>(GetDecoder());
    if (decoder == nullptr)
    {
        GFXRECON_LOG_FATAL(
            "VulkanReplayConsumerBase::GetDeviceCommandBufferUtil() called with non-VulkanStateRecordingDecoder");
        std::abort();
    }

    command_buffer_util.emplace(device_info, GetInjectedDeviceCalls(device_info->handle), object_info_table_, decoder);
    return *command_buffer_util;
}

VulkanSubmitJobExecutor& VulkanReplayConsumerBase::GetDeviceSubmitJobExecutor(const VulkanDeviceInfo* device_info)
{
    auto& submit_job_executor = device_contexts_[device_info].submit_job_executor;
    if (!submit_job_executor)
    {
        submit_job_executor.emplace(device_info, GetInjectedDeviceCalls(device_info->handle));
    }
    return *submit_job_executor;
}

VulkanResourceInitializer* VulkanReplayConsumerBase::GetDeviceResourceInitializer(const VulkanDeviceInfo* device_info)
{
    if (auto it = device_contexts_.find(device_info); it != device_contexts_.end() && it->second.resource_initializer)
    {
        return &*it->second.resource_initializer;
    }
    return nullptr;
}

bool VulkanReplayConsumerBase::UseExtraDescriptorInfo(const VulkanDeviceInfo* device_info) const
{
    return options_.dumping_resources || UseAddressReplacement(device_info);
}

bool VulkanReplayConsumerBase::UseAddressReplacement(const VulkanDeviceInfo* device_info) const
{
    // Before the device exists (e.g. during device-creation) probe a throwaway allocator instead.
    if (device_info == nullptr)
    {
        std::unique_ptr<VulkanResourceAllocator> probe_allocator(options_.create_resource_allocator());
        return probe_allocator && !probe_allocator->SupportsOpaqueDeviceAddresses();
    }
    return !device_info->allocator->SupportsOpaqueDeviceAddresses();
}

bool VulkanReplayConsumerBase::CanPreserveExternalMemory(const VulkanDeviceInfo* device_info) const
{
    if (device_info == nullptr)
    {
        return false;
    }
    // Check replay device enabled VK_KHR_external_memory_fd
    return GetDeviceTable(device_info->handle)->GetMemoryFdKHR != graphics::noop::vkGetMemoryFdKHR;
}

void VulkanReplayConsumerBase::ApplyReplayCreateInfoModifications(const VulkanDeviceInfo* device_info,
                                                                  VkBufferCreateInfo&     create_info) const
{
    auto* external_memory = graphics::vulkan_struct_get_pnext<VkExternalMemoryBufferCreateInfo>(&create_info);
    if (external_memory != nullptr && !CanPreserveExternalMemory(device_info) &&
        (external_memory->handleTypes & VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT))
    {
        if (external_memory->handleTypes == VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT)
        {
            graphics::vulkan_struct_remove_pnext<VkExternalMemoryBufferCreateInfo>(&create_info);
        }
        else
        {
            external_memory->handleTypes &= ~VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT;
        }
    }

    // replaying a trimmed capture or dump-resources will require us to copy from buffers
    if (replaying_trimmed_capture_ || options_.dumping_resources)
    {
        if (loading_trim_state_)
        {
            // ensure buffer-initialization can copy
            create_info.usage |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;
        }

        // The GFXR trimmed capture process sets VK_BUFFER_USAGE_TRANSFER_SRC_BIT flag for buffer VkBufferCreateInfo.
        // Since buffer memory requirements can differ when VK_BUFFER_USAGE_TRANSFER_SRC_BIT is set, we sometimes hit
        // vkBindBufferMemory failures due to memory requirement mismatch during replay. So here we add
        // VK_BUFFER_USAGE_TRANSFER_SRC_BIT to keep things consistent with capture.
        create_info.usage |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    }

    // when using opaque addresses (-m rebind), force support for VkBufferDeviceAddress to allow sanitizing
    if (UseAddressReplacement(device_info) &&
        (create_info.usage & (VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT)))
    {
        create_info.usage |= VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;
    }
}

void VulkanReplayConsumerBase::ApplyReplayCreateInfoModifications(const VulkanDeviceInfo* device_info,
                                                                  VkImageCreateInfo&      create_info) const
{
    // replaying a trimmed capture, dump-resources or present-override might require us to copy from images
    // NOTE: we skip TRANSFER_SRC_BIT flag when other incompatible flags are present
    if ((replaying_trimmed_capture_ || options_.dumping_resources || !options_.present_override_image_name.empty()) &&
        (create_info.usage & VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT) == 0)
    {
        // The GFXR trimmed capture process sets VK_IMAGE_USAGE_TRANSFER_SRC_BIT flag for image VkImageCreateInfo.
        // Since image memory requirements can differ when VK_IMAGE_USAGE_TRANSFER_SRC_BIT is set, we sometimes hit
        // vkBindImageMemory failures due to memory requirement mismatch during replay. So here we add
        // VK_IMAGE_USAGE_TRANSFER_SRC_BIT to keep things consistent with capture.

        // In the case of dump resources we also want the TRANSFER_SRC_BIT in order to be able to dump all images.
        // --present-override blits from an arbitrary image, which is only legal with the same flag.
        create_info.usage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;

        if (loading_trim_state_)
        {
            // ensure image-initialization can copy
            create_info.usage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        }
    }

    // The original image might be external and it might be an unknown format, so perform any
    // work necessary to handle these scenarios.
    auto* external_memory = graphics::vulkan_struct_get_pnext<VkExternalMemoryImageCreateInfo>(&create_info);
    auto* external_format = graphics::vulkan_struct_get_pnext<VkExternalFormatANDROID>(&create_info);
    if (external_memory != nullptr)
    {
        if (create_info.format == VK_FORMAT_UNDEFINED && external_format != nullptr &&
            external_format->externalFormat != 0)
        {
            // In this case, the image has been sampled at capture time and format is now RGBA8_UNORM.
            create_info.format              = VK_FORMAT_R8G8B8A8_UNORM;
            external_format->externalFormat = 0;
        }

        if (!CanPreserveExternalMemory(device_info) &&
            (external_memory->handleTypes & VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT))
        {
            if (external_memory->handleTypes == VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT)
            {
                graphics::vulkan_struct_remove_pnext<VkExternalMemoryImageCreateInfo>(&create_info);
            }
            else
            {
                external_memory->handleTypes &= ~VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT;
            }
        }
    }
}

void VulkanReplayConsumerBase::ApplyReplayCreateInfoModifications(const VulkanDeviceInfo* device_info,
                                                                  VkTensorCreateInfoARM&  create_info,
                                                                  VkTensorDescriptionARM& description_storage) const
{
    GFXRECON_UNREFERENCED_PARAMETER(device_info);

    // inject TRANSFER-usage bits when replaying a trimmed capture. needed for initialization
    if (replaying_trimmed_capture_ && create_info.pDescription != nullptr)
    {
        description_storage = *create_info.pDescription;
        description_storage.usage |= VK_TENSOR_USAGE_TRANSFER_SRC_BIT_ARM;
        description_storage.usage |= VK_TENSOR_USAGE_TRANSFER_DST_BIT_ARM;
        create_info.pDescription = &description_storage;
    }
}

bool VulkanReplayConsumerBase::ResolveAliasingGroupMember(const VulkanDeviceInfo*                       device_info,
                                                          const ResourceAliasingMember&                 member,
                                                          VulkanResourceAllocator::AliasingGroupMember& resolved) const
{
    const auto* device_table = GetDeviceTable(device_info->handle);

    VkMemoryDedicatedRequirements dedicated_requirements{ VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS };
    VkMemoryRequirements2         requirements{ VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2, &dedicated_requirements };

    if (const auto* decoder = std::get_if<StructPointerDecoder<Decoded_VkBufferCreateInfo>>(&member.create_info))
    {
        const VkBufferCreateInfo* create_info = decoder->GetPointer();
        if (create_info == nullptr)
        {
            GFXRECON_LOG_WARNING("Resource aliasing groups: buffer %" PRIu64 " carries no create-info.",
                                 member.resource_id);
            return false;
        }

        VkBufferCreateInfo modified_create_info = *create_info;
        ApplyReplayCreateInfoModifications(device_info, modified_create_info);

        const auto get_requirements =
            device_info->version_extension_info.SelectApiCallFlavor(VK_API_VERSION_1_3,
                                                                    device_table->GetDeviceBufferMemoryRequirements,
                                                                    VK_KHR_MAINTENANCE_4_EXTENSION_NAME,
                                                                    device_table->GetDeviceBufferMemoryRequirementsKHR);

        if (get_requirements != nullptr)
        {
            VkDeviceBufferMemoryRequirements info{ VK_STRUCTURE_TYPE_DEVICE_BUFFER_MEMORY_REQUIREMENTS };
            info.pCreateInfo = &modified_create_info;
            get_requirements(device_info->handle, &info, &requirements);
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "Resource aliasing groups: the replay device has no vkGetDeviceBufferMemoryRequirements "
                "(%s).",
                VK_KHR_MAINTENANCE_4_EXTENSION_NAME);
            return false;
        }
    }
    else if (const auto* decoder = std::get_if<StructPointerDecoder<Decoded_VkImageCreateInfo>>(&member.create_info))
    {
        const VkImageCreateInfo* create_info = decoder->GetPointer();
        if (create_info == nullptr)
        {
            GFXRECON_LOG_WARNING("Resource aliasing groups: image %" PRIu64 " carries no create-info.",
                                 member.resource_id);
            return false;
        }

        // A disjoint image has one requirement per plane, which a group cannot be sized from.
        if ((create_info->flags & VK_IMAGE_CREATE_DISJOINT_BIT) != 0)
        {
            GFXRECON_LOG_WARNING("Resource aliasing groups: image %" PRIu64 " is disjoint.", member.resource_id);
            return false;
        }

        VkImageCreateInfo modified_create_info = *create_info;
        ApplyReplayCreateInfoModifications(device_info, modified_create_info);

        const auto get_requirements =
            device_info->version_extension_info.SelectApiCallFlavor(VK_API_VERSION_1_3,
                                                                    device_table->GetDeviceImageMemoryRequirements,
                                                                    VK_KHR_MAINTENANCE_4_EXTENSION_NAME,
                                                                    device_table->GetDeviceImageMemoryRequirementsKHR);

        if (get_requirements != nullptr)
        {
            VkDeviceImageMemoryRequirements info{ VK_STRUCTURE_TYPE_DEVICE_IMAGE_MEMORY_REQUIREMENTS };
            info.pCreateInfo = &modified_create_info;
            get_requirements(device_info->handle, &info, &requirements);
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "Resource aliasing groups: the replay device has no vkGetDeviceImageMemoryRequirements "
                "(%s).",
                VK_KHR_MAINTENANCE_4_EXTENSION_NAME);
            return false;
        }
    }
    else if (const auto* decoder =
                 std::get_if<StructPointerDecoder<Decoded_VkTensorCreateInfoARM>>(&member.create_info))
    {
        const VkTensorCreateInfoARM* create_info = decoder->GetPointer();
        if (create_info == nullptr || create_info->pDescription == nullptr)
        {
            GFXRECON_LOG_WARNING("Resource aliasing groups: tensor %" PRIu64 " carries no create-info.",
                                 member.resource_id);
            return false;
        }

        const auto get_requirements = device_table->GetDeviceTensorMemoryRequirementsARM;
        if (!graphics::feature_util::IsSupportedExtension(device_info->version_extension_info.enabled_extensions,
                                                          VK_ARM_TENSORS_EXTENSION_NAME))
        {
            GFXRECON_LOG_WARNING("Resource aliasing groups: the replay device did not enable %s.",
                                 VK_ARM_TENSORS_EXTENSION_NAME);
            return false;
        }

        VkTensorCreateInfoARM  modified_create_info = *create_info;
        VkTensorDescriptionARM modified_description{};
        ApplyReplayCreateInfoModifications(device_info, modified_create_info, modified_description);

        VkDeviceTensorMemoryRequirementsARM info{ VK_STRUCTURE_TYPE_DEVICE_TENSOR_MEMORY_REQUIREMENTS_ARM };
        info.pCreateInfo = &modified_create_info;
        get_requirements(device_info->handle, &info, &requirements);
    }
    else
    {
        GFXRECON_LOG_WARNING("Resource aliasing groups: resource %" PRIu64 " has an unhandled resource type.",
                             member.resource_id);
        return false;
    }

    if (requirements.memoryRequirements.size == 0)
    {
        GFXRECON_LOG_WARNING("Resource aliasing groups: resource %" PRIu64 " needs no memory at replay.",
                             member.resource_id);
        return false;
    }

    resolved.resource_id                   = member.resource_id;
    resolved.bind_offset                   = member.bind_offset;
    resolved.requirements                  = requirements.memoryRequirements;
    resolved.requires_dedicated_allocation = dedicated_requirements.requiresDedicatedAllocation == VK_TRUE;
    resolved.prefers_dedicated_allocation  = dedicated_requirements.prefersDedicatedAllocation == VK_TRUE;
    return true;
}

void VulkanReplayConsumerBase::ProcessResourceAliasingGroupsCommand(format::HandleId                          device_id,
                                                                    const std::vector<ResourceAliasingGroup>& groups)
{
    SetResourceAliasingGroups(device_id, GetObjectInfoTable().GetVkDeviceInfo(device_id), groups);
}

void VulkanReplayConsumerBase::ProcessAnnotation(uint64_t               block_index,
                                                 format::AnnotationType type,
                                                 const std::string&     label,
                                                 const std::string&     data)
{
    GFXRECON_UNREFERENCED_PARAMETER(block_index);

    if ((type != format::AnnotationType::kJson) || (label != format::kAnnotationLabelOperation))
    {
        return;
    }

    for (auto& [device_id, payload] : ReadResourceAliasingGroupsAnnotation(data))
    {
        pending_resource_aliasing_groups_.try_emplace(device_id, std::move(payload));
    }
}

void VulkanReplayConsumerBase::ApplyPendingResourceAliasingGroups(format::HandleId  device_id,
                                                                  VkDevice          replay_device,
                                                                  VulkanDeviceInfo* device_info)
{
    const auto pending = pending_resource_aliasing_groups_.find(device_id);
    if (pending == pending_resource_aliasing_groups_.end())
    {
        return;
    }

    // The device info only receives its handle once the vkCreateDevice override has returned, and
    // resolving the members of a group needs it.
    device_info->handle = replay_device;

    format::HandleId                   block_device_id = format::kNullHandleId;
    std::vector<ResourceAliasingGroup> groups;
    if (DecodeResourceAliasingGroups(pending->second.data(), pending->second.size(), &block_device_id, &groups))
    {
        SetResourceAliasingGroups(device_id, device_info, groups);
    }

    pending_resource_aliasing_groups_.erase(pending);
}

void VulkanReplayConsumerBase::SetResourceAliasingGroups(format::HandleId                          device_id,
                                                         const VulkanDeviceInfo*                   device_info,
                                                         const std::vector<ResourceAliasingGroup>& groups)
{
    if (device_info == nullptr || device_info->allocator == nullptr)
    {
        GFXRECON_LOG_WARNING("Resource aliasing groups: device %" PRIu64 " is unknown; ignoring its groups.",
                             device_id);
        return;
    }

    // Only an allocator that moves resources can honour a group; the others place as captured.
    if (!UseAddressReplacement(device_info))
    {
        return;
    }

    if (!resource_aliasing_group_devices_.insert(device_id).second)
    {
        GFXRECON_LOG_WARNING(
            "Resource aliasing groups: device %" PRIu64 " already has groups; ignoring the second set.", device_id);
        return;
    }

    std::vector<VulkanResourceAllocator::AliasingGroup> resolved_groups;
    resolved_groups.reserve(groups.size());

    for (const auto& group : groups)
    {
        VulkanResourceAllocator::AliasingGroup resolved_group;
        resolved_group.memory_id = group.memory_id;
        resolved_group.group_id  = group.group_id;
        resolved_group.members.reserve(group.members.size());

        for (const auto& member : group.members)
        {
            VulkanResourceAllocator::AliasingGroupMember resolved_member;
            if (!ResolveAliasingGroupMember(device_info, member, resolved_member))
            {
                resolved_group.members.clear();
                break;
            }
            resolved_group.members.push_back(resolved_member);
        }

        if (resolved_group.members.empty())
        {
            GFXRECON_LOG_WARNING("Resource aliasing groups: group %u of memory %" PRIu64
                                 " cannot be resolved on this device; its resources take the per-resource path.",
                                 group.group_id,
                                 group.memory_id);
            continue;
        }

        resolved_groups.push_back(std::move(resolved_group));
    }

    device_info->allocator->SetResourceAliasingGroups(resolved_groups);
}

void VulkanReplayConsumerBase::Process_vkUpdateDescriptorSetWithTemplate(const ApiCallInfo& call_info,
                                                                         args::UpdateDescriptorSetWithTemplate& args)
{
    VkDevice        in_device = MapHandle<VulkanDeviceInfo>(args.device, &CommonObjectInfoTable::GetVkDeviceInfo);
    VkDescriptorSet in_descriptorSet =
        MapHandle<VulkanDescriptorSetInfo>(args.descriptorSet, &CommonObjectInfoTable::GetVkDescriptorSetInfo);
    VkDescriptorUpdateTemplate in_descriptorUpdateTemplate = VK_NULL_HANDLE;
    auto update_template_info = object_info_table_->GetVkDescriptorUpdateTemplateInfo(args.descriptorUpdateTemplate);

    MapDescriptorUpdateTemplateHandles(update_template_info, &args.pData);

    if (update_template_info != nullptr)
    {
        in_descriptorUpdateTemplate = update_template_info->handle;
    }

    if (UseExtraDescriptorInfo(object_info_table_->GetVkDeviceInfo(args.device)))
    {
        VulkanDescriptorSetInfo* desc_set_info = object_info_table_->GetVkDescriptorSetInfo(args.descriptorSet);
        UpdateDescriptorSetInfoWithTemplate(desc_set_info, update_template_info, &args.pData);
    }

    GetDeviceTable(in_device)->UpdateDescriptorSetWithTemplate(
        in_device, in_descriptorSet, in_descriptorUpdateTemplate, args.pData.GetPointer());
}

void VulkanReplayConsumerBase::ReplayCmdPushDescriptorSetWithTemplate(const ApiCallInfo& call_info,
                                                                      format::HandleId   command_buffer,
                                                                      format::HandleId   descriptor_update_template,
                                                                      format::HandleId   layout,
                                                                      uint32_t           set,
                                                                      DescriptorUpdateTemplateDecoder* data,
                                                                      bool                             khr)
{
    VkCommandBuffer in_commandBuffer =
        MapHandle<VulkanCommandBufferInfo>(command_buffer, &CommonObjectInfoTable::GetVkCommandBufferInfo);
    VkDescriptorUpdateTemplate in_descriptorUpdateTemplate = VK_NULL_HANDLE;
    VkPipelineLayout           in_layout =
        MapHandle<VulkanPipelineLayoutInfo>(layout, &CommonObjectInfoTable::GetVkPipelineLayoutInfo);
    auto update_template_info = object_info_table_->GetVkDescriptorUpdateTemplateInfo(descriptor_update_template);

    MapDescriptorUpdateTemplateHandles(update_template_info, data);

    if (update_template_info != nullptr)
    {
        in_descriptorUpdateTemplate = update_template_info->handle;
    }

    if (khr)
    {
        GetDeviceTable(in_commandBuffer)
            ->CmdPushDescriptorSetWithTemplateKHR(
                in_commandBuffer, in_descriptorUpdateTemplate, in_layout, set, data->GetPointer());
    }
    else
    {
        GetDeviceTable(in_commandBuffer)
            ->CmdPushDescriptorSetWithTemplate(
                in_commandBuffer, in_descriptorUpdateTemplate, in_layout, set, data->GetPointer());
    }

    if (options_.dumping_resources)
    {
        if (khr)
        {
            resource_dumper_->Process_vkCmdPushDescriptorSetWithTemplateKHR(call_info,
                                                                            GetInjectedDeviceCalls(in_commandBuffer),
                                                                            in_commandBuffer,
                                                                            in_descriptorUpdateTemplate,
                                                                            in_layout,
                                                                            set,
                                                                            data->GetPointer());
        }
        else
        {
            resource_dumper_->Process_vkCmdPushDescriptorSetWithTemplate(call_info,
                                                                         GetInjectedDeviceCalls(in_commandBuffer),
                                                                         in_commandBuffer,
                                                                         in_descriptorUpdateTemplate,
                                                                         in_layout,
                                                                         set,
                                                                         data->GetPointer());
        }
    }
}

void VulkanReplayConsumerBase::Process_vkCmdPushDescriptorSetWithTemplate(const ApiCallInfo& call_info,
                                                                          args::CmdPushDescriptorSetWithTemplate& args)
{
    ReplayCmdPushDescriptorSetWithTemplate(
        call_info, args.commandBuffer, args.descriptorUpdateTemplate, args.layout, args.set, &args.pData, false);
}

void VulkanReplayConsumerBase::Process_vkCmdPushDescriptorSetWithTemplateKHR(
    const ApiCallInfo& call_info, args::CmdPushDescriptorSetWithTemplateKHR& args)
{
    ReplayCmdPushDescriptorSetWithTemplate(
        call_info, args.commandBuffer, args.descriptorUpdateTemplate, args.layout, args.set, &args.pData, true);
}

void VulkanReplayConsumerBase::ReplayCmdPushDescriptorSetWithTemplate2(
    const ApiCallInfo&                           call_info,
    format::HandleId                             command_buffer,
    Decoded_VkPushDescriptorSetWithTemplateInfo* in_info,
    bool                                         khr)
{
    VkPushDescriptorSetWithTemplateInfo* value = in_info->decoded_value;
    VulkanDescriptorUpdateTemplateInfo*  update_template_info =
        object_info_table_->GetVkDescriptorUpdateTemplateInfo(in_info->descriptorUpdateTemplate);

    VkCommandBuffer in_commandBuffer =
        MapHandle<VulkanCommandBufferInfo>(command_buffer, &CommonObjectInfoTable::GetVkCommandBufferInfo);
    value->layout =
        MapHandle<VulkanPipelineLayoutInfo>(in_info->layout, &CommonObjectInfoTable::GetVkPipelineLayoutInfo);

    MapDescriptorUpdateTemplateHandles(update_template_info, &in_info->pData);
    value->pData = in_info->pData.GetPointer();

    if (update_template_info != nullptr)
    {
        value->descriptorUpdateTemplate = update_template_info->handle;
    }

    if (khr)
    {
        GetDeviceTable(in_commandBuffer)->CmdPushDescriptorSetWithTemplate2KHR(in_commandBuffer, value);
    }
    else
    {
        GetDeviceTable(in_commandBuffer)->CmdPushDescriptorSetWithTemplate2(in_commandBuffer, value);
    }

    if (options_.dumping_resources)
    {
        if (khr)
        {
            resource_dumper_->Process_vkCmdPushDescriptorSetWithTemplate2KHR(
                call_info, GetInjectedDeviceCalls(in_commandBuffer), in_commandBuffer, value);
        }
        else
        {
            resource_dumper_->Process_vkCmdPushDescriptorSetWithTemplate2(
                call_info, GetInjectedDeviceCalls(in_commandBuffer), in_commandBuffer, value);
        }
    }
}

void VulkanReplayConsumerBase::Process_vkCmdPushDescriptorSetWithTemplate2(
    const ApiCallInfo& call_info, args::CmdPushDescriptorSetWithTemplate2& args)
{
    ReplayCmdPushDescriptorSetWithTemplate2(
        call_info, args.commandBuffer, args.pPushDescriptorSetWithTemplateInfo.GetMetaStructPointer(), false);
}

void VulkanReplayConsumerBase::Process_vkCmdPushDescriptorSetWithTemplate2KHR(
    const ApiCallInfo& call_info, args::CmdPushDescriptorSetWithTemplate2KHR& args)
{
    ReplayCmdPushDescriptorSetWithTemplate2(
        call_info, args.commandBuffer, args.pPushDescriptorSetWithTemplateInfo.GetMetaStructPointer(), true);
}

void VulkanReplayConsumerBase::Process_vkUpdateDescriptorSetWithTemplateKHR(
    const ApiCallInfo& call_info, args::UpdateDescriptorSetWithTemplateKHR& args)
{
    VkDevice        in_device = MapHandle<VulkanDeviceInfo>(args.device, &CommonObjectInfoTable::GetVkDeviceInfo);
    VkDescriptorSet in_descriptorSet =
        MapHandle<VulkanDescriptorSetInfo>(args.descriptorSet, &CommonObjectInfoTable::GetVkDescriptorSetInfo);
    VkDescriptorUpdateTemplate in_descriptorUpdateTemplate = VK_NULL_HANDLE;
    auto update_template_info = object_info_table_->GetVkDescriptorUpdateTemplateInfo(args.descriptorUpdateTemplate);

    MapDescriptorUpdateTemplateHandles(update_template_info, &args.pData);

    if (update_template_info != nullptr)
    {
        in_descriptorUpdateTemplate = update_template_info->handle;
    }

    if (UseExtraDescriptorInfo(object_info_table_->GetVkDeviceInfo(args.device)))
    {
        VulkanDescriptorSetInfo* desc_set_info = object_info_table_->GetVkDescriptorSetInfo(args.descriptorSet);
        UpdateDescriptorSetInfoWithTemplate(desc_set_info, update_template_info, &args.pData);
    }

    GetDeviceTable(in_device)->UpdateDescriptorSetWithTemplateKHR(
        in_device, in_descriptorSet, in_descriptorUpdateTemplate, args.pData.GetPointer());
}

void VulkanReplayConsumerBase::Process_vkCreateRayTracingPipelinesKHR(const ApiCallInfo&                  call_info,
                                                                      args::CreateRayTracingPipelinesKHR& args)
{
    auto in_device            = GetObjectInfoTable().GetVkDeviceInfo(args.device);
    auto in_deferredOperation = GetObjectInfoTable().GetVkDeferredOperationKHRInfo(args.deferredOperation);
    auto in_pipelineCache     = GetObjectInfoTable().GetVkPipelineCacheInfo(args.pipelineCache);
    MapStructArrayHandles(
        args.pCreateInfos.GetMetaStructPointer(), args.pCreateInfos.GetLength(), GetObjectInfoTable());

    if (!args.pPipelines.IsNull())
    {
        args.pPipelines.SetHandleLength(args.createInfoCount);
    }

    std::vector<VulkanPipelineInfo> handle_info(args.createInfoCount);

    for (size_t i = 0; i < args.createInfoCount; ++i)
    {
        args.pPipelines.SetConsumerData(i, &handle_info[i]);
    }

    if (UseAsyncOperations())
    {
        auto task = AsyncCreateRayTracingPipelinesKHR(GetDeviceTable(in_device->handle)->CreateRayTracingPipelinesKHR,
                                                      args.result,
                                                      call_info,
                                                      in_device,
                                                      in_deferredOperation,
                                                      in_pipelineCache,
                                                      args.createInfoCount,
                                                      &args.pCreateInfos,
                                                      &args.pAllocator,
                                                      &args.pPipelines);
        if (task)
        {
            AddHandlesAsync<VulkanPipelineInfo>(args.device,
                                                args.pPipelines.GetPointer(),
                                                args.pPipelines.GetLength(),
                                                std::move(handle_info),
                                                &CommonObjectInfoTable::AddVkPipelineInfo,
                                                std::move(task));
            return;
        }
    }

    PushRecaptureHandleIds(args.pPipelines.GetPointer(), args.pPipelines.GetLength());
    VkResult replay_result =
        OverrideCreateRayTracingPipelinesKHR(GetDeviceTable(in_device->handle)->CreateRayTracingPipelinesKHR,
                                             args.result,
                                             in_device,
                                             in_deferredOperation,
                                             in_pipelineCache,
                                             args.createInfoCount,
                                             &args.pCreateInfos,
                                             &args.pAllocator,
                                             &args.pPipelines);
    CheckResult("vkCreateRayTracingPipelinesKHR", args.result, replay_result, call_info);
    ClearRecaptureHandleIds();

    if ((replay_result == VK_SUCCESS) || (replay_result == VK_OPERATION_NOT_DEFERRED_KHR) ||
        (replay_result == VK_PIPELINE_COMPILE_REQUIRED_EXT))
    {
        AddHandles<VulkanPipelineInfo>(args.device,
                                       args.pPipelines.GetPointer(),
                                       args.pPipelines.GetLength(),
                                       args.pPipelines.GetHandlePointer(),
                                       args.createInfoCount,
                                       std::move(handle_info),
                                       &CommonObjectInfoTable::AddVkPipelineInfo);
    }
}

void VulkanReplayConsumerBase::ProcessVulkanCopyAccelerationStructuresCommand(
    format::HandleId device, StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* copy_infos)
{
    if (loading_trim_state_)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(device);
        GFXRECON_ASSERT(device_info != nullptr);

        MapStructArrayHandles(copy_infos->GetMetaStructPointer(), copy_infos->GetLength(), GetObjectInfoTable());

        if (options_.dumping_resources)
        {
            const auto* info_meta = copy_infos->GetMetaStructPointer();
            if (info_meta != nullptr)
            {
                const auto* src = object_info_table_->GetVkAccelerationStructureKHRInfo(info_meta->src);
                const auto* dst = object_info_table_->GetVkAccelerationStructureKHRInfo(info_meta->dst);
                resource_dumper_->OverrideCmdCopyAccelerationStructureKHR(
                    GetInjectedDeviceCalls(device_info->handle), nullptr, src, dst);
            }
        }

        if (UseAddressReplacement(device_info))
        {
            const auto& address_tracker  = GetDeviceAddressTracker(device_info);
            auto&       address_replacer = GetDeviceAddressReplacer(device_info);
            address_replacer.ProcessCopyVulkanAccelerationStructuresMetaCommand(
                GFXRECON_NARROWING_CAST(uint32_t, copy_infos->GetLength()), copy_infos->GetPointer(), address_tracker);
        }
    }
}

void VulkanReplayConsumerBase::ProcessVulkanBuildAccelerationStructuresCommand(
    format::HandleId                                                           device,
    uint32_t                                                                   info_count,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppRangeInfos)
{
    if (loading_trim_state_)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(device);
        GFXRECON_ASSERT(device_info != nullptr);

        MapStructArrayHandles(pInfos->GetMetaStructPointer(), pInfos->GetLength(), GetObjectInfoTable());

        VkAccelerationStructureBuildGeometryInfoKHR* build_geometry_infos = pInfos->GetPointer();
        VkAccelerationStructureBuildRangeInfoKHR**   range_infos          = ppRangeInfos->GetPointer();

        // Dump resources handler for CmdBuildAccelerationStructuresKHR is expecting the device addresses unchanged so
        // it needs to be called before the address replacer
        if (options_.dumping_resources)
        {
            resource_dumper_->OverrideCmdBuildAccelerationStructuresKHR(
                nullptr, GetInjectedDeviceCalls(device_info->handle), info_count, pInfos, ppRangeInfos);
        }

        if (UseAddressReplacement(device_info))
        {
            GetDeviceAddressReplacer(device_info)
                .ProcessBuildVulkanAccelerationStructuresMetaCommand(
                    info_count, pInfos->GetPointer(), ppRangeInfos->GetPointer(), GetDeviceAddressTracker(device_info));
        }

        if (options_.dumping_resources)
        {
            ApiCallInfo call_info{ block_index_, 0 };
            resource_dumper_->Process_vkCmdBuildAccelerationStructuresKHR(call_info,
                                                                          GetInjectedDeviceCalls(device_info->handle),
                                                                          VK_NULL_HANDLE,
                                                                          info_count,
                                                                          pInfos,
                                                                          ppRangeInfos);
        }
    }
}

void VulkanReplayConsumerBase::ProcessVulkanWriteAccelerationStructuresPropertiesCommand(
    format::HandleId device_id, VkQueryType query_type, format::HandleId acceleration_structure_id)
{
    if (loading_trim_state_)
    {
        VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(device_id);
        GFXRECON_ASSERT(device_info != nullptr);

        if (UseAddressReplacement(device_info))
        {
            VkAccelerationStructureKHR acceleration_structure = MapHandle<VulkanAccelerationStructureKHRInfo>(
                acceleration_structure_id, &VulkanObjectInfoTable::GetVkAccelerationStructureKHRInfo);

            GetDeviceAddressReplacer(device_info)
                .ProcessVulkanAccelerationStructuresWritePropertiesMetaCommand(
                    query_type, acceleration_structure, GetDeviceAddressTracker(device_info));
        }
    }
}

void VulkanReplayConsumerBase::OverrideUpdateDescriptorSets(
    PFN_vkUpdateDescriptorSets                          func,
    const VulkanDeviceInfo*                             device_info,
    uint32_t                                            descriptor_write_count,
    StructPointerDecoder<Decoded_VkWriteDescriptorSet>* p_descriptor_writes,
    uint32_t                                            descriptor_copy_count,
    StructPointerDecoder<Decoded_VkCopyDescriptorSet>*  p_pescriptor_copies)
{
    GFXRECON_ASSERT(device_info != nullptr);

    VkWriteDescriptorSet* in_pDescriptorWrites = p_descriptor_writes->GetPointer();
    VkCopyDescriptorSet*  in_pDescriptorCopies = p_pescriptor_copies->GetPointer();

    if (UseAddressReplacement(device_info))
    {
        // check/correct specific resource handles (i.e. VkAccelerationStructure)
        auto& address_replacer = GetDeviceAddressReplacer(device_info);
        address_replacer.ProcessUpdateDescriptorSets(descriptor_write_count,
                                                     in_pDescriptorWrites,
                                                     descriptor_copy_count,
                                                     in_pDescriptorCopies,
                                                     GetDeviceAddressTracker(device_info));
    }

    func(
        device_info->handle, descriptor_write_count, in_pDescriptorWrites, descriptor_copy_count, in_pDescriptorCopies);

    // The information gathered here is only relevant when dumping or for portability-features
    if (UseExtraDescriptorInfo(device_info))
    {
        HandleDescriptorUpdate(*object_info_table_, descriptor_write_count, p_descriptor_writes);
    }
}

bool VulkanReplayConsumerBase::SkipPipelineCreationForCompileRequired(VkResult                          original_result,
                                                                      HandlePointerDecoder<VkPipeline>* pipelines)
{
    GFXRECON_ASSERT(pipelines != nullptr && !pipelines->IsNull() && pipelines->GetHandlePointer() != nullptr);

    if (original_result == VK_PIPELINE_COMPILE_REQUIRED)
    {
        GFXRECON_LOG_WARNING_ONCE("Replay is skipping execution of VkPipeline creation due to original result(s) being "
                                  "VK_PIPELINE_COMPILE_REQUIRED(_EXT). Returning VK_NULL_HANDLE for created pipeline.");

        VkPipeline* handles = pipelines->GetHandlePointer();
        for (uint32_t i = 0; i < pipelines->GetLength(); ++i)
        {
            handles[i] = VK_NULL_HANDLE;
        }
        return true;
    }
    return false;
}

const uint8_t* VulkanReplayConsumerBase::GetShaderGroupCaptureReplayHandles(const VulkanDeviceInfo* device_info,
                                                                            format::HandleId        pipeline_id,
                                                                            uint32_t                group_count)
{
    auto entry = device_info->shader_group_handles.find(pipeline_id);
    if (entry == device_info->shader_group_handles.end())
    {
        GFXRECON_LOG_WARNING("Missing shader group handle data in for ray tracing pipeline (ID = %" PRIu64 ").",
                             pipeline_id);
        return nullptr;
    }
    GFXRECON_ASSERT(entry->second.size() ==
                    device_info->property_feature_info.property_shaderGroupHandleCaptureReplaySize * group_count);
    return entry->second.data();
}

template <typename T>
void VulkanReplayConsumerBase::RemoveFailOnCompileRequiredFlags(T* create_infos, uint32_t create_info_count)
{
    static_assert(std::is_same_v<T, VkGraphicsPipelineCreateInfo> || std::is_same_v<T, VkComputePipelineCreateInfo> ||
                      std::is_same_v<T, VkRayTracingPipelineCreateInfoKHR> ||
                      std::is_same_v<T, VkRayTracingPipelineCreateInfoNV>,
                  "only Vk***PipelineCreateInfo types supported");

    constexpr const char* pipeline_type_name = std::is_same_v<T, VkGraphicsPipelineCreateInfo>  ? "graphics"
                                               : std::is_same_v<T, VkComputePipelineCreateInfo> ? "compute"
                                               : std::is_same_v<T, VkRayTracingPipelineCreateInfoKHR>
                                                   ? "raytracing (KHR)"
                                                   : "raytracing (NV)";

    if (create_infos != nullptr)
    {
        for (uint32_t i = 0; i < create_info_count; ++i)
        {
            if (create_infos[i].flags & VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT)
            {
                create_infos[i].flags &= ~VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT;
                GFXRECON_LOG_WARNING_ONCE("Replay is removing VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT "
                                          "flags for %s pipeline-creation calls",
                                          pipeline_type_name);
            }
        }
    }
}

[[nodiscard]] std::vector<std::unique_ptr<char[]>> VulkanReplayConsumerBase::ReplaceShaders(
    uint32_t create_info_count, VkGraphicsPipelineCreateInfo* create_infos, const format::HandleId* pipelines) const
{
    std::vector<std::unique_ptr<char[]>> replaced_file_code;

    for (size_t i = 0; i < create_info_count; i++)
    {
        auto& pipeline_create_info = create_infos[i];
        for (size_t j = 0; j < pipeline_create_info.stageCount; j++)
        {
            auto& stage_create_info = pipeline_create_info.pStages[i];
            if (stage_create_info.module != VK_NULL_HANDLE)
            {
                continue;
            }

            void* pNext = const_cast<void*>(stage_create_info.pNext);
            while (pNext != nullptr)
            {
                auto* base = reinterpret_cast<VkBaseInStructure*>(pNext);
                if (base->sType == VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO)
                {
                    auto*       create_info = reinterpret_cast<VkShaderModuleCreateInfo*>(base);
                    const void* orig_code   = create_info->pCode;
                    size_t      orig_size   = create_info->codeSize;
                    uint64_t    handle_id   = pipelines[i];
                    std::string file_name =
                        "sh" + std::to_string(handle_id) + "_" + std::to_string(stage_create_info.stage);
                    std::string file_path = util::filepath::Join(options_.replace_shader_dir, file_name);

                    FILE*   fp     = nullptr;
                    int32_t result = util::platform::FileOpen(&fp, file_path.c_str(), "rb");
                    if (result == 0)
                    {
                        util::platform::FileSeek(fp, 0L, util::platform::FileSeekEnd);
                        size_t                  file_size = static_cast<size_t>(util::platform::FileTell(fp));
                        std::unique_ptr<char[]> file_code = std::make_unique<char[]>(file_size);
                        util::platform::FileSeek(fp, 0L, util::platform::FileSeekSet);
                        util::platform::FileRead(file_code.get(), file_size, fp);
                        create_info->pCode    = (uint32_t*)file_code.get();
                        create_info->codeSize = file_size;
                        GFXRECON_LOG_INFO("Replacement shader found: %s", file_path.c_str());
                        replaced_file_code.emplace_back(std::move(file_code));
                        util::platform::FileClose(fp);
                    }
                }
                pNext = const_cast<VkBaseInStructure*>(base->pNext);
            }
        }
    }

    return replaced_file_code;
}

VkResult VulkanReplayConsumerBase::OverrideCreateGraphicsPipelines(
    PFN_vkCreateGraphicsPipelines                                     func,
    VkResult                                                          original_result,
    const VulkanDeviceInfo*                                           device_info,
    const VulkanPipelineCacheInfo*                                    pipeline_cache_info,
    uint32_t                                                          create_info_count,
    const StructPointerDecoder<Decoded_VkGraphicsPipelineCreateInfo>* pCreateInfos,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*        pAllocator,
    HandlePointerDecoder<VkPipeline>*                                 pPipelines)
{
    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfos != nullptr) && (pAllocator != nullptr) &&
                    (pPipelines != nullptr) && !pPipelines->IsNull() && (pPipelines->GetHandlePointer() != nullptr));

    VkDevice                            in_device                 = device_info->handle;
    const VkGraphicsPipelineCreateInfo* in_p_create_infos         = pCreateInfos->GetPointer();
    const VkAllocationCallbacks*        in_p_allocation_callbacks = GetAllocationCallbacks(pAllocator);
    VkPipeline*                         out_pipelines             = pPipelines->GetHandlePointer();
    VkPipelineCache pipeline_cache = (pipeline_cache_info != nullptr) ? pipeline_cache_info->handle : VK_NULL_HANDLE;

    if (SkipPipelineCreationForCompileRequired(original_result, pPipelines))
    {
        return original_result;
    }

    // remove potential VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT during replay
    RemoveFailOnCompileRequiredFlags(const_cast<VkGraphicsPipelineCreateInfo*>(in_p_create_infos), create_info_count);

    // If there is no pipeline cache and we want to create a new one
    format::HandleId cache_pipeline_id = format::kNullHandleId;
    if (pipeline_cache == VK_NULL_HANDLE && options_.add_new_pipeline_caches)
    {
        cache_pipeline_id = *pPipelines->GetPointer();
        pipeline_cache    = CreateNewPipelineCache(device_info, cache_pipeline_id);
    }

    std::vector<uint8_t>                 create_info_data;
    std::vector<std::unique_ptr<char[]>> replaced_file_code;
    auto*                                maybe_replaced_create_infos = in_p_create_infos;

    if (original_result >= 0 && !options_.replace_shader_dir.empty())
    {
        const size_t num_bytes = graphics::vulkan_struct_deep_copy(in_p_create_infos, create_info_count, nullptr);
        create_info_data.resize(num_bytes);
        graphics::vulkan_struct_deep_copy(in_p_create_infos, create_info_count, create_info_data.data());
        auto* replaced_create_infos = reinterpret_cast<VkGraphicsPipelineCreateInfo*>(create_info_data.data());

        replaced_file_code = ReplaceShaders(create_info_count, replaced_create_infos, pPipelines->GetPointer());

        maybe_replaced_create_infos = replaced_create_infos;
    }

    VkResult replay_result = func(in_device,
                                  pipeline_cache,
                                  create_info_count,
                                  maybe_replaced_create_infos,
                                  in_p_allocation_callbacks,
                                  out_pipelines);

    // If a pipeline cache was created, track it to know when to destroy it/save it to file
    if (cache_pipeline_id != format::kNullHandleId && replay_result == VK_SUCCESS)
    {
        TrackNewPipelineCache(device_info, cache_pipeline_id, pipeline_cache, out_pipelines, create_info_count);
    }

    // Information is stored in the created PipelineInfos only when the dumping resources feature is in use
    if (replay_result == VK_SUCCESS)
    {
        if (options_.dumping_resources)
        {
            resource_dumper_->DumpGraphicsPipelineInfos(pCreateInfos, create_info_count, pPipelines);
        }

        if (UseAddressReplacement(device_info))
        {
            // populate all VulkanPipelineInfo structs with information related to shader-modules
            graphics::populate_shader_stages(pCreateInfos, pPipelines, GetObjectInfoTable());
        }
    }
    return replay_result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateComputePipelines(
    PFN_vkCreateComputePipelines                                     func,
    VkResult                                                         original_result,
    const VulkanDeviceInfo*                                          device_info,
    const VulkanPipelineCacheInfo*                                   pipeline_cache_info,
    uint32_t                                                         create_info_count,
    const StructPointerDecoder<Decoded_VkComputePipelineCreateInfo>* pCreateInfos,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*       pAllocator,
    HandlePointerDecoder<VkPipeline>*                                pPipelines)
{
    GFXRECON_ASSERT(device_info != nullptr && pCreateInfos != nullptr && pAllocator != nullptr &&
                    pPipelines != nullptr && !pPipelines->IsNull() && pPipelines->GetHandlePointer() != nullptr);

    if (SkipPipelineCreationForCompileRequired(original_result, pPipelines))
    {
        return original_result;
    }

    VkDevice                           in_device         = device_info->handle;
    const VkComputePipelineCreateInfo* in_p_create_infos = pCreateInfos->GetPointer();

    // remove potential flag
    RemoveFailOnCompileRequiredFlags(const_cast<VkComputePipelineCreateInfo*>(in_p_create_infos), create_info_count);

    const VkAllocationCallbacks* in_p_allocation_callbacks = GetAllocationCallbacks(pAllocator);
    VkPipeline*                  out_pipelines             = pPipelines->GetHandlePointer();
    VkPipelineCache pipeline_cache = (pipeline_cache_info != nullptr) ? pipeline_cache_info->handle : VK_NULL_HANDLE;

    // If there is no pipeline cache and we want to create a new one
    format::HandleId cache_pipeline_id = format::kNullHandleId;
    if (pipeline_cache == VK_NULL_HANDLE && options_.add_new_pipeline_caches)
    {
        cache_pipeline_id = *pPipelines->GetPointer();
        pipeline_cache    = CreateNewPipelineCache(device_info, cache_pipeline_id);
    }

    VkResult replay_result =
        func(in_device, pipeline_cache, create_info_count, in_p_create_infos, in_p_allocation_callbacks, out_pipelines);

    // If a pipeline cache was created, track it to know when to destroy it/save it to file
    if (cache_pipeline_id != format::kNullHandleId && replay_result == VK_SUCCESS)
    {
        TrackNewPipelineCache(device_info, cache_pipeline_id, pipeline_cache, out_pipelines, create_info_count);
    }

    if (replay_result == VK_SUCCESS && UseAddressReplacement(device_info))
    {
        // populate all VulkanPipelineInfo structs with information related to shader-modules
        graphics::populate_shader_stages(pCreateInfos, pPipelines, GetObjectInfoTable());
    }

    // Information is stored in the created PipelineInfos only when the dumping resources feature is in use
    if (replay_result == VK_SUCCESS)
    {
        if (options_.dumping_resources)
        {
            resource_dumper_->DumpComputePipelineInfos(pCreateInfos, create_info_count, pPipelines);
        }
    }

    return replay_result;
}

[[nodiscard]] std::vector<std::unique_ptr<char[]>> VulkanReplayConsumerBase::ReplaceShaders(
    uint32_t create_info_count, VkShaderCreateInfoEXT* create_infos, const format::HandleId* shaders) const
{
    std::vector<std::unique_ptr<char[]>> replaced_file_code;

    for (size_t i = 0; i < create_info_count; i++)
    {
        auto*       create_info = &create_infos[i];
        uint64_t    handle_id   = shaders[i];
        std::string file_name   = "sh" + std::to_string(handle_id);
        std::string file_path   = util::filepath::Join(options_.replace_shader_dir, file_name);

        FILE*   fp     = nullptr;
        int32_t result = util::platform::FileOpen(&fp, file_path.c_str(), "rb");
        if (result == 0)
        {
            util::platform::FileSeek(fp, 0L, util::platform::FileSeekEnd);
            size_t                  file_size = static_cast<size_t>(util::platform::FileTell(fp));
            std::unique_ptr<char[]> file_code = std::make_unique<char[]>(file_size);
            util::platform::FileSeek(fp, 0L, util::platform::FileSeekSet);
            util::platform::FileRead(file_code.get(), file_size, fp);
            create_info->pCode    = (uint32_t*)file_code.get();
            create_info->codeSize = file_size;
            GFXRECON_LOG_INFO("Replacement shader found: %s", file_path.c_str());
            replaced_file_code.emplace_back(std::move(file_code));
            util::platform::FileClose(fp);
        }
    }

    return replaced_file_code;
}

VkResult VulkanReplayConsumerBase::OverrideCreateShadersEXT(
    PFN_vkCreateShadersEXT                                     func,
    VkResult                                                   original_result,
    const VulkanDeviceInfo*                                    device_info,
    uint32_t                                                   create_info_count,
    const StructPointerDecoder<Decoded_VkShaderCreateInfoEXT>* pCreateInfos,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
    HandlePointerDecoder<VkShaderEXT>*                         pShaders)
{
    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfos != nullptr) && (pAllocator != nullptr) &&
                    (pShaders != nullptr) && !pShaders->IsNull() && (pShaders->GetHandlePointer() != nullptr));

    VkDevice                     in_device                 = device_info->handle;
    const VkShaderCreateInfoEXT* in_p_create_infos         = pCreateInfos->GetPointer();
    const VkAllocationCallbacks* in_p_allocation_callbacks = GetAllocationCallbacks(pAllocator);
    VkShaderEXT*                 out_shaders               = pShaders->GetHandlePointer();

    std::vector<uint8_t>                 create_info_data;
    std::vector<std::unique_ptr<char[]>> replaced_file_code;
    auto*                                maybe_replaced_create_infos = in_p_create_infos;

    if (original_result >= 0 && !options_.replace_shader_dir.empty())
    {
        const size_t num_bytes = graphics::vulkan_struct_deep_copy(in_p_create_infos, create_info_count, nullptr);
        create_info_data.resize(num_bytes);
        graphics::vulkan_struct_deep_copy(in_p_create_infos, create_info_count, create_info_data.data());
        auto* replaced_create_infos = reinterpret_cast<VkShaderCreateInfoEXT*>(create_info_data.data());

        replaced_file_code = ReplaceShaders(create_info_count, replaced_create_infos, pShaders->GetPointer());

        maybe_replaced_create_infos = replaced_create_infos;
    }

    VkResult replay_result =
        func(in_device, create_info_count, maybe_replaced_create_infos, in_p_allocation_callbacks, out_shaders);

    if (replay_result == VK_SUCCESS && UseAddressReplacement(device_info))
    {
        for (uint32_t i = 0; i < create_info_count; ++i)
        {
            if (maybe_replaced_create_infos[i].codeType == VK_SHADER_CODE_TYPE_SPIRV_EXT)
            {
                auto* shader_ext_info = reinterpret_cast<VulkanShaderEXTInfo*>(pShaders->GetConsumerData(i));
                GFXRECON_ASSERT(shader_ext_info != nullptr);

                graphics::vulkan_check_buffer_references(
                    reinterpret_cast<const uint32_t*>(maybe_replaced_create_infos[i].pCode),
                    maybe_replaced_create_infos[i].codeSize,
                    shader_ext_info);
            }
        }
    }
    return replay_result;
}

void VulkanReplayConsumerBase::DestroyAssociatedPipelineCache(const VulkanDeviceInfo* device_info, VkPipeline pipeline)
{
    if (pipeline == VK_NULL_HANDLE)
    {
        return;
    }

    auto itCorresp = pipeline_cache_correspondances_.find(pipeline);
    if (itCorresp != pipeline_cache_correspondances_.end())
    {
        format::HandleId id = itCorresp->second;
        pipeline_cache_correspondances_.erase(itCorresp);

        // For batched pipeline creations or shared pipeline caches, multiple pipelines
        // reference the same pipeline cache ID. Do not destroy the driver cache until the last pipeline is destroyed.
        bool sameIdFound = false;
        for (const auto& elt : pipeline_cache_correspondances_)
        {
            if (elt.second == id)
            {
                sameIdFound = true;
                break;
            }
        }

        // If this is the only remaining pipeline bound to the pipeline cache, save and destroy the pipeline cache
        if (!sameIdFound)
        {
            auto itTracked = tracked_pipeline_caches_.find(id);
            GFXRECON_ASSERT(itTracked != tracked_pipeline_caches_.end());
            GFXRECON_ASSERT(itTracked->second.device_info != nullptr);
            GFXRECON_ASSERT(itTracked->second.vk_cache != VK_NULL_HANDLE);

            if (save_pipeline_caches_to_file)
            {
                SavePipelineCache(id, itTracked->second);
            }
            auto device_table = GetInjectedDeviceCalls(device_info->handle);
            auto injected     = device_table.Open();
            injected->DestroyPipelineCache(itTracked->second.device_info->handle, itTracked->second.vk_cache, nullptr);
            tracked_pipeline_caches_.erase(itTracked);
        }
    }
}

void VulkanReplayConsumerBase::OverrideDestroyPipeline(
    PFN_vkDestroyPipeline                                      func,
    const VulkanDeviceInfo*                                    device_info,
    const VulkanPipelineInfo*                                  pipeline_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    DestroyTrackedHandle(func, device_info, pipeline_info, pAllocator, [this, device_info](VkPipeline p) {
        DestroyAssociatedPipelineCache(device_info, p);
    });
}

void VulkanReplayConsumerBase::OverrideDestroyPipelineLayout(
    PFN_vkDestroyPipelineLayout                                func,
    const VulkanDeviceInfo*                                    device_info,
    VulkanPipelineLayoutInfo*                                  pipeline_layout_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    DestroyTrackedHandle(func, device_info, pipeline_layout_info, pAllocator);
}

void VulkanReplayConsumerBase::OverrideDestroyRenderPass(
    PFN_vkDestroyRenderPass                                    func,
    const VulkanDeviceInfo*                                    device_info,
    VulkanRenderPassInfo*                                      renderpass_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    DestroyTrackedHandle(func, device_info, renderpass_info, pAllocator);
}

void VulkanReplayConsumerBase::OverrideDestroyShaderModule(
    PFN_vkDestroyShaderModule                                  func,
    const VulkanDeviceInfo*                                    device_info,
    VulkanShaderModuleInfo*                                    shader_module_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    DestroyTrackedHandle(func, device_info, shader_module_info, pAllocator);
}

VkResult VulkanReplayConsumerBase::OverrideGetPastPresentationTimingGOOGLE(
    PFN_vkGetPastPresentationTimingGOOGLE                         func,
    VkResult                                                      original_result,
    const VulkanDeviceInfo*                                       device_info,
    const VulkanSwapchainKHRInfo*                                 swapchain_info,
    PointerDecoder<uint32_t>*                                     pPresentationTimingCount,
    StructPointerDecoder<Decoded_VkPastPresentationTimingGOOGLE>* pPresentationTimings)
{
    if (!IsExtensionBeingFaked(VK_GOOGLE_DISPLAY_TIMING_EXTENSION_NAME))
    {
        return func(device_info->handle,
                    swapchain_info->handle,
                    pPresentationTimingCount->GetOutputPointer(),
                    pPresentationTimings->GetOutputPointer());
    }
    return VK_SUCCESS;
}

VkResult VulkanReplayConsumerBase::OverrideGetPastPresentationTimingEXT(
    PFN_vkGetPastPresentationTimingEXT                                   func,
    VkResult                                                             original_result,
    const VulkanDeviceInfo*                                              device_info,
    StructPointerDecoder<Decoded_VkPastPresentationTimingInfoEXT>*       pPastPresentationTimingInfo,
    StructPointerDecoder<Decoded_VkPastPresentationTimingPropertiesEXT>* pPastPresentationTimingProperties)
{
    if ((pPastPresentationTimingInfo == nullptr) || pPastPresentationTimingInfo->IsNull() ||
        (pPastPresentationTimingInfo->GetPointer() == nullptr))
    {
        return original_result;
    }

    const VkPastPresentationTimingInfoEXT* in_past_presentation_timing_info = pPastPresentationTimingInfo->GetPointer();

    GFXRECON_UNREFERENCED_PARAMETER(pPastPresentationTimingProperties);
    return DrainPastPresentationTimingEXT(func, device_info->handle, *in_past_presentation_timing_info);
}

VkResult VulkanReplayConsumerBase::OverrideSetSwapchainPresentTimingQueueSizeEXT(
    PFN_vkSetSwapchainPresentTimingQueueSizeEXT func,
    VkResult                                    original_result,
    const VulkanDeviceInfo*                     device_info,
    const VulkanSwapchainKHRInfo*               swapchain_info,
    uint32_t                                    size)
{
    GFXRECON_ASSERT((device_info != nullptr) && (swapchain_info != nullptr));

    const VulkanSurfaceKHRInfo* surface_info = GetObjectInfoTable().GetVkSurfaceKHRInfo(swapchain_info->surface_id);
    if ((surface_info == nullptr) || surface_info->surface_creation_skipped)
    {
        return original_result;
    }

    return func(device_info->handle, swapchain_info->handle, std::max(size, kReplayPresentTimingQueueSize));
}

VkResult VulkanReplayConsumerBase::OverrideGetRefreshCycleDurationGOOGLE(
    PFN_vkGetRefreshCycleDurationGOOGLE                         func,
    VkResult                                                    original_result,
    const VulkanDeviceInfo*                                     device_info,
    const VulkanSwapchainKHRInfo*                               swapchain_info,
    StructPointerDecoder<Decoded_VkRefreshCycleDurationGOOGLE>* pDisplayTimingProperties)
{
    if (!IsExtensionBeingFaked(VK_GOOGLE_DISPLAY_TIMING_EXTENSION_NAME))
    {
        return func(device_info->handle, swapchain_info->handle, pDisplayTimingProperties->GetPointer());
    }
    return VK_SUCCESS;
}

void VulkanReplayConsumerBase::OverrideGetDescriptorEXT(
    PFN_vkGetDescriptorEXT                                func,
    VulkanDeviceInfo*                                     device_info,
    StructPointerDecoder<Decoded_VkDescriptorGetInfoEXT>* pDescriptorInfo,
    size_t                                                dataSize,
    PointerDecoder<uint8_t>*                              pDescriptor)
{
    GFXRECON_ASSERT(device_info != nullptr && !pDescriptorInfo->IsNull() && pDescriptorInfo->GetPointer() != nullptr &&
                    pDescriptor->GetOutputPointer() != nullptr);

    VkDevice                device             = device_info->handle;
    VkDescriptorGetInfoEXT* in_pDescriptorInfo = pDescriptorInfo->GetPointer();
    void*                   out_pDescriptor    = pDescriptor->GetOutputPointer();

    // An application might pass a dataSize larger than the descriptor size, leaving trailing bytes unwritten by the
    // driver; seed with captured bytes so they match in the check below.
    util::platform::MemoryCopy(
        out_pDescriptor, pDescriptor->GetOutputLength(), pDescriptor->GetPointer(), pDescriptor->GetLength());

    func(device, in_pDescriptorInfo, dataSize, out_pDescriptor);

    if (UseAddressReplacement(device_info))
    {
        GFXRECON_LOG_WARNING("%s: portable replays using '-m rebind' are currently not supported for "
                             "VK_EXT_descriptor_buffer -> Replay is likely going to fail",
                             __func__);

        // TODO: portability -> correct BDAs/descriptors/mem-layout for descriptor-buffers
    }
    else
    {
        // relying on 'descriptorBufferCaptureReplay' we assume this data to match
        GFXRECON_ASSERT(memcmp(pDescriptor->GetPointer(), pDescriptor->GetOutputPointer(), pDescriptor->GetLength()) ==
                        0);
    }
}

void VulkanReplayConsumerBase::OverrideCmdBindDescriptorBuffersEXT(
    PFN_vkCmdBindDescriptorBuffersEXT                               func,
    VulkanCommandBufferInfo*                                        commandBuffer_info,
    uint32_t                                                        bufferCount,
    StructPointerDecoder<Decoded_VkDescriptorBufferBindingInfoEXT>* pBindingInfos)
{
    GFXRECON_ASSERT(commandBuffer_info != nullptr && pBindingInfos->GetPointer() != nullptr);

    VulkanDeviceInfo*                 device_info = object_info_table_->GetVkDeviceInfo(commandBuffer_info->parent_id);
    VkCommandBuffer                   command_buffer   = commandBuffer_info->handle;
    VkDescriptorBufferBindingInfoEXT* in_pBindingInfos = pBindingInfos->GetPointer();

    if (UseAddressReplacement(device_info))
    {
        // auto& address_tracker  = GetDeviceAddressTracker(device_info);
        // auto& address_replacer = GetDeviceAddressReplacer(device_info);
        // address_replacer.ProcessCmdBindDescriptorBuffersEXT(
        //     commandBuffer_info, bufferCount, in_pBindingInfos, address_tracker);
    }

    func(command_buffer, bufferCount, in_pBindingInfos);
}

std::function<decode::handle_create_result_t<VkPipeline>()> VulkanReplayConsumerBase::AsyncCreateGraphicsPipelines(
    PFN_vkCreateGraphicsPipelines                               func,
    VkResult                                                    returnValue,
    const ApiCallInfo&                                          call_info,
    const VulkanDeviceInfo*                                     device_info,
    const VulkanPipelineCacheInfo*                              pipeline_cache_info,
    uint32_t                                                    createInfoCount,
    StructPointerDecoder<Decoded_VkGraphicsPipelineCreateInfo>* pCreateInfos,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*        pAllocator,
    HandlePointerDecoder<VkPipeline>*                           pPipelines)
{
    // avoid async operations if an externally synchronized pipeline-cache is used
    bool avoid_async_op = pipeline_cache_info != nullptr && pipeline_cache_info->handle != VK_NULL_HANDLE &&
                          pipeline_cache_info->requires_external_synchronization;

    // avoid async operations when VK_PIPELINE_COMPILE_REQUIRED was returned during capture
    avoid_async_op = avoid_async_op || SkipPipelineCreationForCompileRequired(returnValue, pPipelines);

    if (avoid_async_op)
    {
        return {};
    }

    const VkGraphicsPipelineCreateInfo* in_pCreateInfos = pCreateInfos->GetPointer();
    const VkAllocationCallbacks*        in_pAllocator   = GetAllocationCallbacks(pAllocator);
    VkDevice                            device_handle   = device_info->handle;
    VkPipelineCache pipeline_cache = (pipeline_cache_info != nullptr) ? pipeline_cache_info->handle : VK_NULL_HANDLE;

    // remove potential VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT during replay
    RemoveFailOnCompileRequiredFlags(pCreateInfos->GetPointer(), createInfoCount);

    // If there is no pipeline cache and we want to create a new one
    format::HandleId cache_pipeline_id = format::kNullHandleId;
    if (pipeline_cache == VK_NULL_HANDLE && options_.add_new_pipeline_caches)
    {
        cache_pipeline_id = *pPipelines->GetPointer();
        pipeline_cache    = CreateNewPipelineCache(device_info, cache_pipeline_id);
    }

    if (UseAddressReplacement(device_info))
    {
        // populate VulkanPipelineInfo structs with information related to shader-modules
        graphics::populate_shader_stages(pCreateInfos, pPipelines, GetObjectInfoTable());
    }

    // Information is stored in the created PipelineInfos only when the dumping resources feature is in use
    if (returnValue == VK_SUCCESS && options_.dumping_resources)
    {
        resource_dumper_->DumpGraphicsPipelineInfos(pCreateInfos, createInfoCount, pPipelines);
    }

    // replace with deep-copy of create-info array
    const size_t         num_bytes = graphics::vulkan_struct_deep_copy(in_pCreateInfos, createInfoCount, nullptr);
    std::vector<uint8_t> create_info_data(num_bytes);
    graphics::vulkan_struct_deep_copy(in_pCreateInfos, createInfoCount, create_info_data.data());
    std::vector<format::HandleId> pipeline_ids(createInfoCount);

    // extract handle-dependencies and track those
    auto                  handle_deps = graphics::vulkan_struct_extract_handle_ids(pCreateInfos);
    std::function<void()> sync_fn;
    if (pPipelines != nullptr && createInfoCount > 0)
    {
        std::copy_n(pPipelines->GetPointer(), createInfoCount, pipeline_ids.begin());

        // insert self-dependencies on pipeline_ids, in order to track/detect them as async-tasks
        handle_deps.insert(pipeline_ids.begin(), pipeline_ids.end());

        sync_fn = [this, parent_id = pPipelines->GetPointer()[0]]() {
            MapHandle<VulkanPipelineInfo>(parent_id, &VulkanObjectInfoTable::GetVkPipelineInfo);
        };
    }
    uint64_t async_task_id = TrackAsyncHandles(handle_deps, sync_fn);

    // define pipeline-creation task, assert object-lifetimes by copying/moving into closure
    auto task = [this,
                 device_info,
                 pipeline_cache,
                 cache_pipeline_id,
                 func,
                 returnValue,
                 call_info,
                 in_pAllocator,
                 createInfoCount,
                 async_task_id,
                 create_info_data = std::move(create_info_data),
                 handle_deps      = std::move(handle_deps),
                 pipeline_ids     = std::move(pipeline_ids)]() mutable -> handle_create_result_t<VkPipeline> {
        std::vector<VkPipeline> out_pipelines(createInfoCount);
        auto                    create_infos = reinterpret_cast<VkGraphicsPipelineCreateInfo*>(create_info_data.data());

        std::vector<std::unique_ptr<char[]>> replaced_file_code;
        if (returnValue >= 0 && !options_.replace_shader_dir.empty())
        {
            replaced_file_code = ReplaceShaders(createInfoCount, create_infos, pipeline_ids.data());
        }

        PushRecaptureHandleIds(pipeline_ids.data(), pipeline_ids.size());
        VkResult replay_result = func(
            device_info->handle, pipeline_cache, createInfoCount, create_infos, in_pAllocator, out_pipelines.data());
        CheckResult("vkCreateGraphicsPipelines", returnValue, replay_result, call_info);
        ClearRecaptureHandleIds();

        // schedule dependency-clear on main-thread
        MainThreadQueue().post([this,
                                device_info,
                                pipeline_cache,
                                cache_pipeline_id,
                                replay_result,
                                pipeline_handles = out_pipelines,
                                async_task_id,
                                handle_deps = std::move(handle_deps)]() mutable {
            // asynchronous operation is done. clear tracked handles, call deferred deletes
            ClearAsyncHandles(async_task_id, handle_deps);

            // if a pipeline cache was created, track it to know when to destroy it/save it to file
            if (cache_pipeline_id != format::kNullHandleId && replay_result == VK_SUCCESS)
            {
                // Copy pipeline_handles: the result vector is freed once every info in the batch has synced its future.
                TrackNewPipelineCache(
                    device_info, cache_pipeline_id, pipeline_cache, pipeline_handles.data(), pipeline_handles.size());
            }
        });
        return { replay_result, std::move(out_pipelines) };
    };
    return task;
}

std::function<handle_create_result_t<VkPipeline>()> VulkanReplayConsumerBase::AsyncCreateComputePipelines(
    PFN_vkCreateComputePipelines                                     func,
    VkResult                                                         returnValue,
    const ApiCallInfo&                                               call_info,
    const VulkanDeviceInfo*                                          device_info,
    const VulkanPipelineCacheInfo*                                   pipeline_cache_info,
    uint32_t                                                         createInfoCount,
    const StructPointerDecoder<Decoded_VkComputePipelineCreateInfo>* pCreateInfos,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*             pAllocator,
    HandlePointerDecoder<VkPipeline>*                                pPipelines)
{
    // avoid async operations if an externally synchronized pipeline-cache is used
    bool avoid_async_op = pipeline_cache_info != nullptr && pipeline_cache_info->handle != VK_NULL_HANDLE &&
                          pipeline_cache_info->requires_external_synchronization;

    // avoid async operations when VK_PIPELINE_COMPILE_REQUIRED was returned during capture
    avoid_async_op = avoid_async_op || SkipPipelineCreationForCompileRequired(returnValue, pPipelines);

    if (avoid_async_op)
    {
        return {};
    }

    const VkComputePipelineCreateInfo* in_pCreateInfos = pCreateInfos->GetPointer();
    const VkAllocationCallbacks*       in_pAllocator   = GetAllocationCallbacks(pAllocator);
    VkDevice                           device_handle   = device_info->handle;
    VkPipelineCache pipeline_cache = (pipeline_cache_info != nullptr) ? pipeline_cache_info->handle : VK_NULL_HANDLE;

    // remove potential VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT during replay
    RemoveFailOnCompileRequiredFlags(const_cast<VkComputePipelineCreateInfo*>(in_pCreateInfos), createInfoCount);

    // If there is no pipeline cache and we want to create a new one
    format::HandleId cache_pipeline_id = format::kNullHandleId;
    if (pipeline_cache == VK_NULL_HANDLE && options_.add_new_pipeline_caches)
    {
        cache_pipeline_id = *pPipelines->GetPointer();
        pipeline_cache    = CreateNewPipelineCache(device_info, cache_pipeline_id);
    }

    // Information is stored in the created PipelineInfos only when the dumping resources feature is in use
    if (returnValue == VK_SUCCESS && options_.dumping_resources)
    {
        resource_dumper_->DumpComputePipelineInfos(pCreateInfos, createInfoCount, pPipelines);
    }

    if (UseAddressReplacement(device_info))
    {
        // populate VulkanPipelineInfo structs with information related to shader-modules
        graphics::populate_shader_stages(pCreateInfos, pPipelines, GetObjectInfoTable());
    }

    // replace with deep-copy of create-info array
    const size_t         num_bytes = graphics::vulkan_struct_deep_copy(in_pCreateInfos, createInfoCount, nullptr);
    std::vector<uint8_t> create_info_data(num_bytes);
    graphics::vulkan_struct_deep_copy(in_pCreateInfos, createInfoCount, create_info_data.data());
    std::vector<format::HandleId> pipeline_ids(createInfoCount);

    // extract handle-dependencies and track those
    auto                  handle_deps = graphics::vulkan_struct_extract_handle_ids(pCreateInfos);
    std::function<void()> sync_fn;
    if (pPipelines != nullptr && createInfoCount > 0)
    {
        std::copy_n(pPipelines->GetPointer(), createInfoCount, pipeline_ids.begin());

        // insert self-dependencies on pipeline_ids, in order to track/detect them as async-tasks
        handle_deps.insert(pipeline_ids.begin(), pipeline_ids.end());

        sync_fn = [this, parent_id = pPipelines->GetPointer()[0]]() {
            MapHandle<VulkanPipelineInfo>(parent_id, &VulkanObjectInfoTable::GetVkPipelineInfo);
        };
    }
    uint64_t async_task_id = TrackAsyncHandles(handle_deps, sync_fn);

    // define pipeline-creation task, assert object-lifetimes by copying/moving into closure
    auto task = [this,
                 device_info,
                 pipeline_cache,
                 cache_pipeline_id,
                 func,
                 returnValue,
                 call_info,
                 in_pAllocator,
                 createInfoCount,
                 async_task_id,
                 create_info_data = std::move(create_info_data),
                 handle_deps      = std::move(handle_deps),
                 pipeline_ids     = std::move(pipeline_ids)]() mutable -> handle_create_result_t<VkPipeline> {
        std::vector<VkPipeline> out_pipelines(createInfoCount);
        auto create_infos = reinterpret_cast<const VkComputePipelineCreateInfo*>(create_info_data.data());
        PushRecaptureHandleIds(pipeline_ids.data(), pipeline_ids.size());
        VkResult replay_result = func(
            device_info->handle, pipeline_cache, createInfoCount, create_infos, in_pAllocator, out_pipelines.data());
        CheckResult("vkCreateComputePipelines", returnValue, replay_result, call_info);
        ClearRecaptureHandleIds();

        // schedule dependency-clear on main-thread
        MainThreadQueue().post([this,
                                device_info,
                                pipeline_cache,
                                cache_pipeline_id,
                                replay_result,
                                pipeline_handles = out_pipelines,
                                async_task_id,
                                handle_deps = std::move(handle_deps)]() mutable {
            // asynchronous operation is done. clear tracked handles, call deferred deletes
            ClearAsyncHandles(async_task_id, handle_deps);

            // if a pipeline cache was created, track it to know when to destroy it/save it to file
            if (cache_pipeline_id != format::kNullHandleId && replay_result == VK_SUCCESS)
            {
                // Copy pipeline_handles: the result vector is freed once every info in the batch has synced its future.
                TrackNewPipelineCache(
                    device_info, cache_pipeline_id, pipeline_cache, pipeline_handles.data(), pipeline_handles.size());
            }
        });
        return { replay_result, std::move(out_pipelines) };
    };
    return task;
}

std::function<handle_create_result_t<VkPipeline>()> VulkanReplayConsumerBase::AsyncCreateRayTracingPipelinesKHR(
    PFN_vkCreateRayTracingPipelinesKHR                                     func,
    VkResult                                                               returnValue,
    const ApiCallInfo&                                                     call_info,
    const VulkanDeviceInfo*                                                device_info,
    const VulkanDeferredOperationKHRInfo*                                  deferred_operation_info,
    const VulkanPipelineCacheInfo*                                         pipeline_cache_info,
    uint32_t                                                               createInfoCount,
    const StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoKHR>* pCreateInfos,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*                   pAllocator,
    HandlePointerDecoder<VkPipeline>*                                      pPipelines)
{
    bool avoid_async_op = pipeline_cache_info != nullptr && pipeline_cache_info->handle != VK_NULL_HANDLE &&
                          pipeline_cache_info->requires_external_synchronization;
    avoid_async_op = avoid_async_op || deferred_operation_info != nullptr;
    avoid_async_op = avoid_async_op || SkipPipelineCreationForCompileRequired(returnValue, pPipelines);

    if (avoid_async_op || createInfoCount == 0)
    {
        return {};
    }

    auto* in_pCreateInfos = const_cast<VkRayTracingPipelineCreateInfoKHR*>(pCreateInfos->GetPointer());
    const VkAllocationCallbacks* in_pAllocator = GetAllocationCallbacks(pAllocator);
    VkPipelineCache pipeline_cache = (pipeline_cache_info != nullptr) ? pipeline_cache_info->handle : VK_NULL_HANDLE;

    RemoveFailOnCompileRequiredFlags(in_pCreateInfos, createInfoCount);
    if (omitted_pipeline_cache_data_)
    {
        AllowCompileDuringPipelineCreation(createInfoCount, in_pCreateInfos);
    }

    format::HandleId cache_pipeline_id = format::kNullHandleId;
    if (pipeline_cache == VK_NULL_HANDLE && options_.add_new_pipeline_caches)
    {
        cache_pipeline_id = *pPipelines->GetPointer();
        pipeline_cache    = CreateNewPipelineCache(device_info, cache_pipeline_id);
    }

    if (returnValue == VK_SUCCESS && options_.dumping_resources)
    {
        resource_dumper_->DumpRayTracingPipelineInfos(pCreateInfos, createInfoCount, pPipelines);
    }

    if (UseAddressReplacement(device_info))
    {
        graphics::populate_shader_stages(pCreateInfos, pPipelines, GetObjectInfoTable());
    }

    const size_t         num_bytes = graphics::vulkan_struct_deep_copy(in_pCreateInfos, createInfoCount, nullptr);
    std::vector<uint8_t> create_info_data(num_bytes);
    graphics::vulkan_struct_deep_copy(in_pCreateInfos, createInfoCount, create_info_data.data());
    auto* create_infos = reinterpret_cast<VkRayTracingPipelineCreateInfoKHR*>(create_info_data.data());

    std::vector<format::HandleId> pipeline_ids(pPipelines->GetPointer(), pPipelines->GetPointer() + createInfoCount);

    // The capture/replay shader group handles of OverrideCreateRayTracingPipelinesKHR, set on the deep copy.
    if (device_info->property_feature_info.feature_rayTracingPipelineShaderGroupHandleCaptureReplay &&
        !UseAddressReplacement(device_info))
    {
        const uint32_t handle_size = device_info->property_feature_info.property_shaderGroupHandleCaptureReplaySize;
        for (uint32_t i = 0; i < createInfoCount; ++i)
        {
            graphics::SetShaderGroupHandleCaptureReplayFlag(create_infos[i]);

            const uint8_t* handle_data =
                GetShaderGroupCaptureReplayHandles(device_info, pipeline_ids[i], create_infos[i].groupCount);
            auto* groups = const_cast<VkRayTracingShaderGroupCreateInfoKHR*>(create_infos[i].pGroups);
            for (uint32_t group = 0; group < create_infos[i].groupCount; ++group)
            {
                groups[group].pShaderGroupCaptureReplayHandle =
                    (handle_data != nullptr) ? handle_data + handle_size * group : nullptr;
            }
        }
    }

    auto handle_deps = graphics::vulkan_struct_extract_handle_ids(pCreateInfos);
    handle_deps.insert(pipeline_ids.begin(), pipeline_ids.end());
    std::function<void()> sync_fn = [this, parent_id = pipeline_ids[0]]() {
        MapHandle<VulkanPipelineInfo>(parent_id, &VulkanObjectInfoTable::GetVkPipelineInfo);
    };
    uint64_t async_task_id = TrackAsyncHandles(handle_deps, sync_fn);

    return [this,
            device_info,
            pipeline_cache,
            cache_pipeline_id,
            func,
            returnValue,
            call_info,
            in_pAllocator,
            createInfoCount,
            async_task_id,
            create_info_data = std::move(create_info_data),
            handle_deps      = std::move(handle_deps),
            pipeline_ids     = std::move(pipeline_ids)]() mutable -> handle_create_result_t<VkPipeline> {
        std::vector<VkPipeline> out_pipelines(createInfoCount);
        auto create_infos = reinterpret_cast<const VkRayTracingPipelineCreateInfoKHR*>(create_info_data.data());
        PushRecaptureHandleIds(pipeline_ids.data(), pipeline_ids.size());
        VkResult replay_result = func(device_info->handle,
                                      VK_NULL_HANDLE,
                                      pipeline_cache,
                                      createInfoCount,
                                      create_infos,
                                      in_pAllocator,
                                      out_pipelines.data());
        CheckResult("vkCreateRayTracingPipelinesKHR", returnValue, replay_result, call_info);
        ClearRecaptureHandleIds();

        MainThreadQueue().post([this,
                                device_info,
                                pipeline_cache,
                                cache_pipeline_id,
                                replay_result,
                                pipeline_handles = out_pipelines,
                                async_task_id,
                                handle_deps = std::move(handle_deps)]() mutable {
            ClearAsyncHandles(async_task_id, handle_deps);
            if (cache_pipeline_id != format::kNullHandleId && replay_result == VK_SUCCESS)
            {
                TrackNewPipelineCache(
                    device_info, cache_pipeline_id, pipeline_cache, pipeline_handles.data(), pipeline_handles.size());
            }
        });
        return { replay_result, std::move(out_pipelines) };
    };
}

std::function<handle_create_result_t<VkShaderEXT>()>
VulkanReplayConsumerBase::AsyncCreateShadersEXT(PFN_vkCreateShadersEXT                               func,
                                                VkResult                                             returnValue,
                                                const ApiCallInfo&                                   call_info,
                                                const VulkanDeviceInfo*                              device_info,
                                                uint32_t                                             createInfoCount,
                                                StructPointerDecoder<Decoded_VkShaderCreateInfoEXT>* pCreateInfos,
                                                StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                                HandlePointerDecoder<VkShaderEXT>*                   pShaders)
{
    const VkShaderCreateInfoEXT* in_pCreateInfos = pCreateInfos->GetPointer();
    const VkAllocationCallbacks* in_pAllocator   = GetAllocationCallbacks(pAllocator);
    VkDevice                     device_handle   = device_info->handle;

    // replace with deep-copy of create-info array
    const size_t         num_bytes = graphics::vulkan_struct_deep_copy(in_pCreateInfos, createInfoCount, nullptr);
    std::vector<uint8_t> create_info_data(num_bytes);
    graphics::vulkan_struct_deep_copy(in_pCreateInfos, createInfoCount, create_info_data.data());
    std::vector<format::HandleId> shaders(createInfoCount);

    // extract handle-dependencies and track those
    auto                  handle_deps = graphics::vulkan_struct_extract_handle_ids(pCreateInfos);
    std::function<void()> sync_fn;
    if (pShaders != nullptr && createInfoCount > 0)
    {
        std::copy_n(pShaders->GetPointer(), createInfoCount, shaders.begin());

        sync_fn = [this, parent_id = pShaders->GetPointer()[0]]() {
            MapHandle<VulkanShaderEXTInfo>(parent_id, &VulkanObjectInfoTable::GetVkShaderEXTInfo);
        };
    }
    uint64_t async_task_id = TrackAsyncHandles(handle_deps, sync_fn);

    // assemble array of info-structs
    std::vector<VulkanShaderEXTInfo*> shader_ext_infos(pShaders->GetLength());
    for (uint32_t i = 0; i < pShaders->GetLength(); ++i)
    {
        shader_ext_infos[i] = reinterpret_cast<VulkanShaderEXTInfo*>(pShaders->GetConsumerData(i));
    }

    const bool use_address_replacement = UseAddressReplacement(device_info);

    // define pipeline-creation task, assert object-lifetimes by copying/moving into closure
    auto task = [this,
                 device_handle,
                 func,
                 returnValue,
                 call_info,
                 in_pAllocator,
                 use_address_replacement,
                 createInfoCount,
                 async_task_id,
                 create_info_data = std::move(create_info_data),
                 handle_deps      = std::move(handle_deps),
                 shaders          = std::move(shaders),
                 shader_ext_infos = std::move(shader_ext_infos)]() mutable -> handle_create_result_t<VkShaderEXT> {
        std::vector<VkShaderEXT> out_shaders(createInfoCount);
        auto                     create_infos = reinterpret_cast<VkShaderCreateInfoEXT*>(create_info_data.data());

        std::vector<std::unique_ptr<char[]>> replaced_file_code;
        if (returnValue >= 0 && !options_.replace_shader_dir.empty())
        {
            replaced_file_code = ReplaceShaders(createInfoCount, create_infos, shaders.data());
        }

        PushRecaptureHandleIds(shaders.data(), shaders.size());
        VkResult replay_result = func(device_handle, createInfoCount, create_infos, in_pAllocator, out_shaders.data());
        CheckResult("vkCreateShadersEXT", returnValue, replay_result, call_info);
        ClearRecaptureHandleIds();

        if (replay_result == VK_SUCCESS && use_address_replacement)
        {
            for (uint32_t i = 0; i < createInfoCount; ++i)
            {
                if (create_infos[i].codeType == VK_SHADER_CODE_TYPE_SPIRV_EXT)
                {
                    graphics::vulkan_check_buffer_references(reinterpret_cast<const uint32_t*>(create_infos[i].pCode),
                                                             create_infos[i].codeSize,
                                                             shader_ext_infos[i]);
                }
            }
        }

        // schedule dependency-clear on main-thread
        MainThreadQueue().post([this, async_task_id, handle_deps = std::move(handle_deps)] {
            ClearAsyncHandles(async_task_id, handle_deps);
        });
        return { replay_result, std::move(out_shaders) };
    };
    return task;
}

bool VulkanReplayConsumerBase::IsUsedByAsyncTask(format::HandleId handle) const
{
    auto it = async_tracked_handles_.find(handle);
    return it != async_tracked_handles_.end() && !it->second.async_task_ids.empty();
}

uint64_t VulkanReplayConsumerBase::TrackAsyncHandles(const std::unordered_set<format::HandleId>& async_handles,
                                                     const std::function<void()>&                sync_fn)
{
    uint64_t async_task_id = next_async_task_id_++;
    if (sync_fn)
    {
        async_task_sync_fns_[async_task_id] = sync_fn;
    }

    for (const auto& handle : async_handles)
    {
        if (handle != format::kNullHandleId)
        {
            async_tracked_handles_[handle].async_task_ids.insert(async_task_id);
        }
    }
    return async_task_id;
}

void VulkanReplayConsumerBase::ClearAsyncHandles(uint64_t                                    async_task_id,
                                                 const std::unordered_set<format::HandleId>& async_handles)
{
    async_task_sync_fns_.erase(async_task_id);

    for (const auto& handle : async_handles)
    {
        if (handle == format::kNullHandleId)
        {
            continue;
        }

        auto it = async_tracked_handles_.find(handle);
        if (it != async_tracked_handles_.end())
        {
            it->second.async_task_ids.erase(async_task_id);
            if (it->second.async_task_ids.empty())
            {
                if (it->second.post_build_fn)
                {
                    it->second.post_build_fn();
                }
                async_tracked_handles_.erase(it);
            }
        }
    }
}

void VulkanReplayConsumerBase::DestroyAsyncHandle(format::HandleId handle, std::function<void()> destroy_fn)
{
    auto it = async_tracked_handles_.find(handle);

    if (it != async_tracked_handles_.end())
    {
        // Snapshot the set of active async task IDs referencing this handle
        auto task_ids = it->second.async_task_ids;
        for (uint64_t tid : task_ids)
        {
            auto sync_it = async_task_sync_fns_.find(tid);
            if (sync_it != async_task_sync_fns_.end() && sync_it->second)
            {
                sync_it->second();
            }
        }

        // Synchronizing tasks above signals completion, but post-creation tasks (TrackNewPipelineCache,
        // ClearAsyncHandles) were dispatched to MainThreadQueue(). Draining the queue guarantees that
        // pipeline-to-cache correspondences are registered before destroy_fn() executes.
        main_thread_queue_.poll();

        // Every synced task has drained and erased its IDs by now.
        GFXRECON_ASSERT(async_tracked_handles_.find(handle) == async_tracked_handles_.end());

        if (destroy_fn)
        {
            destroy_fn();
        }
    }
}

template <typename InfoType, typename DestroyFunc, typename PreDestroyHook>
void VulkanReplayConsumerBase::DestroyTrackedHandle(
    DestroyFunc                                                func,
    const VulkanDeviceInfo*                                    device_info,
    const InfoType*                                            object_info,
    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
    PreDestroyHook                                             pre_destroy_hook)
{
    GFXRECON_ASSERT(device_info != nullptr);
    VkDevice                      in_device     = device_info->handle;
    typename InfoType::HandleType in_handle     = VK_NULL_HANDLE;
    const VkAllocationCallbacks*  in_pAllocator = GetAllocationCallbacks(pAllocator);

    if (object_info != nullptr)
    {
        in_handle = object_info->handle;

        if (IsUsedByAsyncTask(object_info->capture_id))
        {
            auto capture_id = object_info->capture_id;
            DestroyAsyncHandle(capture_id, [func, in_device, in_handle, in_pAllocator, pre_destroy_hook]() {
                if constexpr (!std::is_same_v<PreDestroyHook, std::nullptr_t>)
                {
                    pre_destroy_hook(in_handle);
                }
                func(in_device, in_handle, in_pAllocator);
            });
            return;
        }

        if constexpr (!std::is_same_v<PreDestroyHook, std::nullptr_t>)
        {
            pre_destroy_hook(in_handle);
        }
    }

    func(in_device, in_handle, in_pAllocator);
}

void VulkanReplayConsumerBase::SetCurrentBlockIndex(uint64_t block_index)
{
    VulkanConsumer::SetCurrentBlockIndex(block_index);

    // poll main-dispatch-queue at beginning of new blocks
    main_thread_queue_.poll();

    // Every block before this one has been replayed: take the snapshots of the resources that were requested after
    // one of them and are not taken inside a command buffer
    if (options_.dumping_resources && resource_dumper_ != nullptr && resource_dumper_->HasPendingBlockSnapshots())
    {
        resource_dumper_->ProcessBlockBoundary(block_index);
    }
}

void VulkanReplayConsumerBase::SetCurrentFrameNumber(uint64_t frame_number)
{
    VulkanConsumer::SetCurrentFrameNumber(frame_number);
}

bool VulkanReplayConsumerBase::CheckPipelineCacheUUID(const VulkanDeviceInfo*          device_info,
                                                      const VkPipelineCacheCreateInfo* create_info)
{
    GFXRECON_ASSERT(device_info != nullptr);
    GFXRECON_ASSERT(create_info != nullptr);

    // compare pipelineCacheUUID for replay-device and cache-data
    if (create_info->pInitialData != nullptr && create_info->initialDataSize >= sizeof(VkPipelineCacheHeaderVersionOne))
    {
        bool        uuid_match           = false;
        const auto* physical_device_info = object_info_table_->GetVkPhysicalDeviceInfo(device_info->parent_id);

        if (physical_device_info != nullptr && physical_device_info->replay_device_info->properties)
        {
            // compare pipelineCacheUUID for device and blob
            auto* cache_header = reinterpret_cast<const VkPipelineCacheHeaderVersionOne*>(create_info->pInitialData);
            uuid_match         = memcmp(cache_header->pipelineCacheUUID,
                                physical_device_info->replay_device_info->properties->pipelineCacheUUID,
                                VK_UUID_SIZE) == 0;
        }
        return uuid_match;
    }
    return true;
}

bool VulkanReplayConsumerBase::LoadPipelineCacheFromFile(format::HandleId id, std::vector<uint8_t>& cache_data)
{
    FILE*   file  = nullptr;
    int32_t error = util::platform::FileOpen(&file, options_.load_pipeline_cache_filename.c_str(), "r");
    if (error)
    {
        GFXRECON_LOG_ERROR("Could not open pipeline cache file '%s' for loading. Error: '%s'",
                           options_.load_pipeline_cache_filename.c_str(),
                           strerror(error));
        return false;
    }

    format::HandleId idRead;
    uint64_t         cacheSizeRead;
    bool             found = false;

    // As we don't have access to an EOF function, just check that the read was successful...
    while (util::platform::FileRead(&idRead, sizeof(format::HandleId), file))
    {
        if (!util::platform::FileRead(&cacheSizeRead, sizeof(uint64_t), file))
        {
            GFXRECON_LOG_WARNING("Pipeline cache file corrupted.");
            util::platform::FileClose(file);
            return false;
        }

        if (id == idRead)
        {
            cache_data.resize(cacheSizeRead);
            if (util::platform::FileRead(cache_data.data(), cacheSizeRead, file) != 1)
            {
                cache_data.clear();
                GFXRECON_LOG_FATAL("Pipeline cache file corrupted.");
                util::platform::FileClose(file);
                return false;
            }

            found = true;
        }
        else
        {
            if (!util::platform::FileSeek(file, static_cast<int64_t>(cacheSizeRead), util::platform::FileSeekCurrent))
            {
                GFXRECON_LOG_FATAL("Pipeline cache file corrupted.");
                util::platform::FileClose(file);
                return false;
            }
        }
    }

    if (!found)
    {
        GFXRECON_LOG_WARNING("Pipeline cache file entry not found: %" PRIu64, id);
    }

    util::platform::FileClose(file);
    return found;
}

void VulkanReplayConsumerBase::SavePipelineCache(format::HandleId id, const TrackedPipelineCache& tracked_cache)
{
    GFXRECON_ASSERT(save_pipeline_caches_to_file);
    GFXRECON_ASSERT(!options_.save_pipeline_cache_filename.empty());

    if (!tracked_cache.write_to_file)
    {
        return;
    }

    FILE*   file  = nullptr;
    int32_t error = util::platform::FileOpen(&file, options_.save_pipeline_cache_filename.c_str(), "a");
    if (error)
    {
        GFXRECON_LOG_FATAL("Could not open pipeline cache file '%s' for saving. Error: '%s'",
                           options_.save_pipeline_cache_filename.c_str(),
                           strerror(error));
        exit(-1);
    }

    GFXRECON_ASSERT(tracked_cache.device_info != nullptr);
    GFXRECON_ASSERT(tracked_cache.vk_cache != VK_NULL_HANDLE);

    auto device_table = GetInjectedDeviceCalls(tracked_cache.device_info->handle);
    auto injected     = device_table.Open();

    size_t cacheSize = 0;
    injected->GetPipelineCacheData(tracked_cache.device_info->handle, tracked_cache.vk_cache, &cacheSize, nullptr);
    if (cacheSize == 0)
    {
        GFXRECON_LOG_INFO("Attempted to save an empty pipeline cache.");
        util::platform::FileClose(file);
        return;
    }

    std::vector<char> buffer(cacheSize);
    injected->GetPipelineCacheData(
        tracked_cache.device_info->handle, tracked_cache.vk_cache, &cacheSize, buffer.data());

    uint64_t writtenCacheSize = static_cast<uint64_t>(cacheSize);
    util::platform::FileWrite(&id, sizeof(format::HandleId), file);
    util::platform::FileWrite(&writtenCacheSize, sizeof(uint64_t), file);
    util::platform::FileWrite(buffer.data(), cacheSize, file);

    util::platform::FileClose(file);
}

VkPipelineCache VulkanReplayConsumerBase::CreateNewPipelineCache(const VulkanDeviceInfo* device_info,
                                                                 format::HandleId        id)
{
    VkPipelineCacheCreateInfo pipelineCacheCreateInfo;
    pipelineCacheCreateInfo.sType           = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
    pipelineCacheCreateInfo.pNext           = nullptr;
    pipelineCacheCreateInfo.flags           = 0;
    pipelineCacheCreateInfo.initialDataSize = 0;
    pipelineCacheCreateInfo.pInitialData    = nullptr;

    bool loaded_from_file = false;
    bool uuid_matches     = false;
    if (load_pipeline_caches_from_file)
    {
        std::vector<uint8_t> pipelineCacheData;
        loaded_from_file = LoadPipelineCacheFromFile(id, pipelineCacheData);
        if (loaded_from_file)
        {
            GFXRECON_ASSERT(!pipelineCacheData.empty());
            pipelineCacheCreateInfo.initialDataSize = pipelineCacheData.size();
            pipelineCacheCreateInfo.pInitialData    = pipelineCacheData.data();
        }

        // compare pipelineCacheUUID for replay-device and cache-data
        uuid_matches = CheckPipelineCacheUUID(device_info, &pipelineCacheCreateInfo);
        if (!uuid_matches)
        {
            GFXRECON_LOG_WARNING_ONCE(
                "%s(): Trying to load externally provided pipeline-cache-data (%s), but pipelineCacheUUIDs do not "
                "match. This requires a pipeline-recompilation and may cause unexpected delays.",
                __func__,
                options_.load_pipeline_cache_filename.c_str());
            pipelineCacheCreateInfo.initialDataSize = 0;
            pipelineCacheCreateInfo.pInitialData    = nullptr;
        }
    }

    auto device_table = GetInjectedDeviceCalls(device_info->handle);
    auto injected     = device_table.Open();

    VkPipelineCache pipelineCache;
    VkResult        result =
        injected->CreatePipelineCache(device_info->handle, &pipelineCacheCreateInfo, nullptr, &pipelineCache);

    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Failed to create new pipeline cache with option --add-new-pipeline-caches. Error: '%s'",
                           enumutil::GetResultDescription(result));
        pipelineCache = VK_NULL_HANDLE;
    }
    else
    {
        if (save_pipeline_caches_to_file)
        {
            const bool write_to_file = load_save_caches_in_same_file ? (loaded_from_file ? !uuid_matches : true) : true;
            tracked_pipeline_caches_[id] = TrackedPipelineCache{ device_info, pipelineCache, write_to_file };
        }
    }

    return pipelineCache;
}

void VulkanReplayConsumerBase::TrackNewPipelineCache(const VulkanDeviceInfo* device_info,
                                                     format::HandleId        id,
                                                     VkPipelineCache         pipelineCache,
                                                     VkPipeline*             pipelines,
                                                     size_t                  pipelineCount)
{
    for (size_t i = 0; i < pipelineCount; ++i)
    {
        pipeline_cache_correspondances_.emplace(pipelines[i], id);
    }
}

VkResult VulkanReplayConsumerBase::OverrideCreatePipelineLayout(
    PFN_vkCreatePipelineLayout                                func,
    VkResult                                                  original_result,
    const VulkanDeviceInfo*                                   device_info,
    StructPointerDecoder<Decoded_VkPipelineLayoutCreateInfo>* pCreateInfo,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*      pAllocator,
    HandlePointerDecoder<VkPipelineLayout>*                   pPipelineLayout)
{
    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfo != nullptr) && (pPipelineLayout != nullptr));

    VkResult result = func(device_info->handle,
                           pCreateInfo->GetPointer(),
                           GetAllocationCallbacks(pAllocator),
                           pPipelineLayout->GetHandlePointer());

    if (result == VK_SUCCESS && UseExtraDescriptorInfo(device_info))
    {
        auto meta_info = pCreateInfo->GetMetaStructPointer();
        GFXRECON_ASSERT(meta_info->decoded_value != nullptr);

        const uint32_t          set_layout_count = meta_info->decoded_value->setLayoutCount;
        const format::HandleId* set_layout_ids   = meta_info->pSetLayouts.GetPointer();

        auto* ppl_layout_info = reinterpret_cast<VulkanPipelineLayoutInfo*>(pPipelineLayout->GetConsumerData(0));
        GFXRECON_ASSERT(ppl_layout_info != nullptr);

        ppl_layout_info->desc_set_layouts.resize(set_layout_count);
        for (uint32_t i = 0; i < set_layout_count; ++i)
        {
            const auto set_layout_info = object_info_table_->GetVkDescriptorSetLayoutInfo(set_layout_ids[i]);

            // Spec allows VK_NULL_HANDLE layouts
            if (set_layout_info != nullptr)
            {
                ppl_layout_info->desc_set_layouts[i] = set_layout_info->bindings_layout;
            }
        }
    }

    return result;
}

void VulkanReplayConsumerBase::DestroyInternalInstanceResources(const VulkanInstanceInfo* info)
{
    GFXRECON_ASSERT(info != nullptr);

    VkInstance instance       = info->handle;
    const auto instance_table = GetInstanceTable(instance);

    GFXRECON_ASSERT(instance_table != nullptr);

    if (info->debug_messenger != VK_NULL_HANDLE)
    {
        instance_table->DestroyDebugUtilsMessengerEXT(instance, info->debug_messenger, nullptr);
    }
}

void VulkanReplayConsumerBase::OverrideGetDeviceMemoryCommitment(PFN_vkGetDeviceMemoryCommitment func,
                                                                 const VulkanDeviceInfo*         device_info,
                                                                 const VulkanDeviceMemoryInfo*   memory_info,
                                                                 PointerDecoder<VkDeviceSize>* pCommittedMemoryInBytes)
{
    auto* committed_memory_in_bytes =
        pCommittedMemoryInBytes->IsNull()
            ? nullptr
            : pCommittedMemoryInBytes->AllocateOutputData(1, static_cast<VkDeviceSize>(0));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    allocator->GetDeviceMemoryCommitment(memory_info->handle, committed_memory_in_bytes, memory_info->allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideMapMemory2(PFN_vkMapMemory2                               func,
                                                      VkResult                                       original_result,
                                                      const VulkanDeviceInfo*                        device_info,
                                                      StructPointerDecoder<Decoded_VkMemoryMapInfo>* pMemoryMapInfo,
                                                      void**                                         ppData)
{
    const auto* meta_memory_map_info = pMemoryMapInfo->GetMetaStructPointer();
    const auto* memory_map_info      = pMemoryMapInfo->GetPointer();

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    const auto* memory_info = object_info_table_->GetVkDeviceMemoryInfo(meta_memory_map_info->memory);

    return allocator->MapMemory2(memory_map_info, ppData, memory_info->allocator_data);
}

VkResult
VulkanReplayConsumerBase::OverrideUnmapMemory2(PFN_vkUnmapMemory2                               func,
                                               VkResult                                         original_result,
                                               const VulkanDeviceInfo*                          device_info,
                                               StructPointerDecoder<Decoded_VkMemoryUnmapInfo>* pMemoryUnmapInfo)
{
    const auto* meta_memory_unmap_info = pMemoryUnmapInfo->GetMetaStructPointer();
    const auto* memory_unmap_info      = pMemoryUnmapInfo->GetPointer();

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    const auto* memory_info = object_info_table_->GetVkDeviceMemoryInfo(meta_memory_unmap_info->memory);

    return allocator->UnmapMemory2(memory_unmap_info, memory_info->allocator_data);
}

void VulkanReplayConsumerBase::OverrideSetDeviceMemoryPriorityEXT(PFN_vkSetDeviceMemoryPriorityEXT func,
                                                                  const VulkanDeviceInfo*          device_info,
                                                                  const VulkanDeviceMemoryInfo*    memory_info,
                                                                  float                            priority)
{
    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    allocator->SetDeviceMemoryPriority(memory_info->handle, priority, memory_info->allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideGetMemoryRemoteAddressNV(
    PFN_vkGetMemoryRemoteAddressNV                                func,
    VkResult                                                      original_result,
    const VulkanDeviceInfo*                                       device_info,
    StructPointerDecoder<Decoded_VkMemoryGetRemoteAddressInfoNV>* pMemoryGetRemoteAddressInfo,
    VkRemoteAddressNV*                                            pAddress)
{
    const auto* meta_mem_get_remote_address_info = pMemoryGetRemoteAddressInfo->GetMetaStructPointer();
    const auto* mem_get_remote_address_info      = pMemoryGetRemoteAddressInfo->GetPointer();

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VulkanResourceAllocator::MemoryData allocator_data = 0;

    auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(meta_mem_get_remote_address_info->memory);

    if (memory_info != nullptr)
    {
        allocator_data = memory_info->allocator_data;
    }

    return allocator->GetMemoryRemoteAddressNV(mem_get_remote_address_info, pAddress, memory_info->allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideCreateAccelerationStructureNV(
    PFN_vkCreateAccelerationStructureNV                                func,
    VkResult                                                           original_result,
    const VulkanDeviceInfo*                                            device_info,
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoNV>* pCreateInfo,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*               pAllocator,
    HandlePointerDecoder<VkAccelerationStructureNV>*                   pAccelerationStructure)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);

    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfo != nullptr) && (pAccelerationStructure != nullptr) &&
                    !pAccelerationStructure->IsNull() && (pAccelerationStructure->GetHandlePointer() != nullptr));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VkResult                              result = VK_SUCCESS;
    VulkanResourceAllocator::ResourceData allocator_data;
    auto                                  replay_acc_str     = pAccelerationStructure->GetHandlePointer();
    auto                                  capture_id         = (*pAccelerationStructure->GetPointer());
    auto                                  replay_create_info = pCreateInfo->GetPointer();

    result = allocator->CreateAccelerationStructureNV(
        replay_create_info, GetAllocationCallbacks(pAllocator), capture_id, replay_acc_str, &allocator_data);

    if ((result == VK_SUCCESS) && (replay_create_info != nullptr) && ((*replay_acc_str) != VK_NULL_HANDLE))
    {
        auto acc_str_info =
            reinterpret_cast<VulkanAccelerationStructureNVInfo*>(pAccelerationStructure->GetConsumerData(0));
        GFXRECON_ASSERT(acc_str_info != nullptr);

        acc_str_info->allocator_data = allocator_data;
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyAccelerationStructureNV(
    PFN_vkDestroyAccelerationStructureNV                 func,
    const VulkanDeviceInfo*                              device_info,
    VulkanAccelerationStructureNVInfo*                   acc_str_info,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VkAccelerationStructureNV             acc_str        = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data = 0;

    if (acc_str_info != nullptr)
    {
        acc_str        = acc_str_info->handle;
        allocator_data = acc_str_info->allocator_data;

        acc_str_info->allocator_data = 0;
    }

    allocator->DestroyAccelerationStructureNV(acc_str, GetAllocationCallbacks(pAllocator), allocator_data);
}

void VulkanReplayConsumerBase::OverrideGetAccelerationStructureMemoryRequirementsNV(
    PFN_vkGetAccelerationStructureMemoryRequirementsNV                             func,
    const VulkanDeviceInfo*                                                        device_info,
    StructPointerDecoder<Decoded_VkAccelerationStructureMemoryRequirementsInfoNV>* pInfo,
    StructPointerDecoder<Decoded_VkMemoryRequirements2>*                           pMemoryRequirements)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    const auto* meta_info = pInfo->GetMetaStructPointer();
    const auto* info      = pInfo->GetPointer();
    auto*       mem_reqs  = pMemoryRequirements->IsNull() ? nullptr : pMemoryRequirements->AllocateOutputData(1);
    auto        acc_info  = object_info_table_->GetVkAccelerationStructureNVInfo(meta_info->accelerationStructure);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    allocator->GetAccelerationStructureMemoryRequirementsNV(info, mem_reqs, acc_info->allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideBindAccelerationStructureMemoryNV(
    PFN_vkBindAccelerationStructureMemoryNV                                func,
    VkResult                                                               original_result,
    const VulkanDeviceInfo*                                                device_info,
    uint32_t                                                               bindInfoCount,
    StructPointerDecoder<Decoded_VkBindAccelerationStructureMemoryInfoNV>* pBindInfos)
{
    const auto* meta_bind_infos = pBindInfos->GetMetaStructPointer();
    const auto* bind_infos      = pBindInfos->GetPointer();

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    std::vector<VulkanAccelerationStructureNVInfo*>    acc_infos;
    std::vector<const VulkanDeviceMemoryInfo*>         memory_infos;
    std::vector<VulkanResourceAllocator::ResourceData> allocator_acc_datas(bindInfoCount, 0);
    std::vector<VulkanResourceAllocator::MemoryData>   allocator_memory_datas(bindInfoCount, 0);
    std::vector<VkMemoryPropertyFlags>                 memory_property_flags(bindInfoCount, 0);

    for (uint32_t i = 0; i < bindInfoCount; ++i)
    {
        const auto* meta_bind_info = &meta_bind_infos[i];

        auto acc_info    = object_info_table_->GetVkAccelerationStructureNVInfo(meta_bind_info->accelerationStructure);
        auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(meta_bind_info->memory);

        acc_infos.push_back(acc_info);
        memory_infos.push_back(memory_info);

        if (acc_info != nullptr)
        {
            allocator_acc_datas[i] = acc_info->allocator_data;
        }

        if (memory_info != nullptr)
        {
            allocator_memory_datas[i] = memory_info->allocator_data;
        }
    }

    auto result = allocator->BindAccelerationStructureMemoryNV(bindInfoCount,
                                                               bind_infos,
                                                               allocator_acc_datas.data(),
                                                               allocator_memory_datas.data(),
                                                               memory_property_flags.data());
    if (result == VK_SUCCESS)
    {

        for (uint32_t i = 0; i < bindInfoCount; ++i)
        {
            auto acc_info = acc_infos[i];

            if (acc_info != nullptr)
            {
                acc_info->memory_property_flags = memory_property_flags[i];
            }
        }
    }
    else if (original_result == VK_SUCCESS)
    {
        // When bind fails at replay, but succeeded at capture, check for memory incompatibilities and recommend
        // enabling memory translation.
        allocator->ReportBindAccelerationStructureMemoryNVIncompatibility(
            bindInfoCount, bind_infos, allocator_acc_datas.data(), allocator_memory_datas.data());
    }
    return result;
}

VkResult
VulkanReplayConsumerBase::OverrideGetMemoryFdKHR(PFN_vkGetMemoryFdKHR                                func,
                                                 VkResult                                            original_result,
                                                 const VulkanDeviceInfo*                             device_info,
                                                 StructPointerDecoder<Decoded_VkMemoryGetFdInfoKHR>* pGetFdInfo,
                                                 PointerDecoder<int>*                                pFd)
{
    const auto* meta_get_fd_info = pGetFdInfo->GetMetaStructPointer();
    const auto* get_fd_info      = pGetFdInfo->GetPointer();
    auto*       fd               = pFd->IsNull() ? nullptr : pFd->AllocateOutputData(1, static_cast<int>(0));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VulkanResourceAllocator::MemoryData allocator_data = 0;

    auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(meta_get_fd_info->memory);

    if (memory_info != nullptr)
    {
        allocator_data = memory_info->allocator_data;
    }

    return allocator->GetMemoryFd(get_fd_info, fd, memory_info->allocator_data);
}

void VulkanReplayConsumerBase::OverrideGetDeviceMemoryOpaqueCaptureAddress(
    PFN_vkGetDeviceMemoryOpaqueCaptureAddressKHR                          func,
    const VulkanDeviceInfo*                                               device_info,
    StructPointerDecoder<Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo>* pInfo)
{
    const auto* meta_info = pInfo->GetMetaStructPointer();
    const auto* info      = pInfo->GetPointer();

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VulkanResourceAllocator::MemoryData allocator_data = 0;

    auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(meta_info->memory);

    if (memory_info != nullptr)
    {
        allocator_data = memory_info->allocator_data;
    }

    allocator->GetDeviceMemoryOpaqueCaptureAddress(info, allocator_data);
}

VkResult VulkanReplayConsumerBase::OverrideCreatePipelineBinariesKHR(
    PFN_vkCreatePipelineBinariesKHR                               func,
    VkResult                                                      original_result,
    VulkanDeviceInfo*                                             device_info,
    StructPointerDecoder<Decoded_VkPipelineBinaryCreateInfoKHR>*  pCreateInfo,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*          pAllocator,
    StructPointerDecoder<Decoded_VkPipelineBinaryHandlesInfoKHR>* pBinaries)
{
    const VkPipelineBinaryCreateInfoKHR*  in_pCreateInfo = pCreateInfo->GetPointer();
    const VkAllocationCallbacks*          in_pAllocator  = GetAllocationCallbacks(pAllocator);
    VkPipelineBinaryHandlesInfoKHR*       out_pBinaries  = pBinaries->GetOutputPointer();
    const VkPipelineBinaryHandlesInfoKHR* in_pBinaries   = pBinaries->GetMetaStructPointer()->decoded_value;
    auto in_pPipelineBinaries = pBinaries->GetMetaStructPointer()->pPipelineBinaries.GetPointer();

    if (out_pBinaries != nullptr && in_pBinaries->pipelineBinaryCount > 0 && in_pPipelineBinaries != nullptr)
    {
        out_pBinaries->pipelineBinaryCount = in_pBinaries->pipelineBinaryCount;
        out_pBinaries->pPipelineBinaries =
            DecodeAllocator::Allocate<VkPipelineBinaryKHR>(out_pBinaries->pipelineBinaryCount);
    }

    VkResult replay_result = func(device_info->handle, in_pCreateInfo, in_pAllocator, out_pBinaries);

    return replay_result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateIndirectExecutionSetEXT(
    PFN_vkCreateIndirectExecutionSetEXT                                func,
    VkResult                                                           original_result,
    const VulkanDeviceInfo*                                            device_info,
    StructPointerDecoder<Decoded_VkIndirectExecutionSetCreateInfoEXT>* pCreateInfo,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*               pAllocator,
    HandlePointerDecoder<VkIndirectExecutionSetEXT>*                   pIndirectExecutionSet)
{
    GFXRECON_ASSERT(func != nullptr && device_info != nullptr && pCreateInfo != nullptr &&
                    pIndirectExecutionSet != nullptr);

    return func(device_info->handle,
                pCreateInfo->GetPointer(),
                GetAllocationCallbacks(pAllocator),
                pIndirectExecutionSet->GetHandlePointer());
}

void VulkanReplayConsumerBase::OverrideCmdPreprocessGeneratedCommandsEXT(
    PFN_vkCmdPreprocessGeneratedCommandsEXT                   func,
    const VulkanCommandBufferInfo*                            command_buffer_info,
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT>* pGeneratedCommandsInfo,
    const VulkanCommandBufferInfo*                            state_command_buffer_info)
{
    GFXRECON_ASSERT(func != nullptr && command_buffer_info != nullptr && pGeneratedCommandsInfo != nullptr &&
                    state_command_buffer_info != nullptr);

    VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);

    VkGeneratedCommandsInfoEXT* in_pGeneratedCommandsInfo = pGeneratedCommandsInfo->GetPointer();

    if (UseAddressReplacement(device_info))
    {
        auto& address_tracker  = GetDeviceAddressTracker(device_info);
        auto& address_replacer = GetDeviceAddressReplacer(device_info);
        address_replacer.ProcessGeneratedCommandsInfoEXT(in_pGeneratedCommandsInfo, address_tracker);
    }

    func(command_buffer_info->handle, in_pGeneratedCommandsInfo, state_command_buffer_info->handle);
}

void VulkanReplayConsumerBase::OverrideCmdExecuteGeneratedCommandsEXT(
    PFN_vkCmdExecuteGeneratedCommandsEXT                      func,
    const VulkanCommandBufferInfo*                            command_buffer_info,
    VkBool32                                                  isPreprocessed,
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT>* pGeneratedCommandsInfo)
{
    GFXRECON_ASSERT(func != nullptr && command_buffer_info != nullptr && pGeneratedCommandsInfo != nullptr);

    VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);

    VkGeneratedCommandsInfoEXT* in_pGeneratedCommandsInfo = pGeneratedCommandsInfo->GetPointer();

    if (UseAddressReplacement(device_info))
    {
        auto& address_tracker  = GetDeviceAddressTracker(device_info);
        auto& address_replacer = GetDeviceAddressReplacer(device_info);
        address_replacer.ProcessGeneratedCommandsInfoEXT(in_pGeneratedCommandsInfo, address_tracker);
    }

    func(command_buffer_info->handle, isPreprocessed, in_pGeneratedCommandsInfo);
}

void VulkanReplayConsumerBase::MaybeInjectComputeTransferBarrier(
    const VulkanCommandBufferInfo* command_buffer_info) const
{
    if (!options_.serialize_compute_and_transfer)
    {
        return;
    }

    GFXRECON_ASSERT(command_buffer_info != nullptr);
    const VulkanDeviceInfo* device_info = GetObjectInfoTable().GetVkDeviceInfo(command_buffer_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);
    const auto device_table = GetInjectedDeviceCalls(device_info->handle);
    auto       injected     = device_table.Open();

    VkMemoryBarrier memory_barrier = { VK_STRUCTURE_TYPE_MEMORY_BARRIER };
    memory_barrier.srcAccessMask   = VK_ACCESS_MEMORY_WRITE_BIT;
    memory_barrier.dstAccessMask =
        VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT | VK_ACCESS_INDIRECT_COMMAND_READ_BIT;

    const VkPipelineStageFlags stages =
        VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT;

    // Make sure compute and transfer write operations before this barrier are completed
    // before doing other compute and transfer read/write operations.
    injected.InsertLabel(command_buffer_info->handle, "Serialize compute");
    injected->CmdPipelineBarrier(
        command_buffer_info->handle, stages, stages, 0, 1, &memory_barrier, 0, nullptr, 0, nullptr);
}

void VulkanReplayConsumerBase::OverrideCmdDispatch(PFN_vkCmdDispatch              func,
                                                   const VulkanCommandBufferInfo* command_buffer_info,
                                                   uint32_t                       groupCountX,
                                                   uint32_t                       groupCountY,
                                                   uint32_t                       groupCountZ)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);
    MaybeInjectComputeTransferBarrier(command_buffer_info);
    func(command_buffer_info->handle, groupCountX, groupCountY, groupCountZ);
    MaybeInjectComputeTransferBarrier(command_buffer_info);
}

void VulkanReplayConsumerBase::OverrideCmdDispatchIndirect(PFN_vkCmdDispatchIndirect      func,
                                                           const VulkanCommandBufferInfo* command_buffer_info,
                                                           const VulkanBufferInfo*        buffer_info,
                                                           VkDeviceSize                   offset)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);
    GFXRECON_ASSERT(buffer_info != nullptr);
    MaybeInjectComputeTransferBarrier(command_buffer_info);
    func(command_buffer_info->handle, buffer_info->handle, offset);
    MaybeInjectComputeTransferBarrier(command_buffer_info);
}

void VulkanReplayConsumerBase::OverrideCmdDispatchBase(PFN_vkCmdDispatchBase          func,
                                                       const VulkanCommandBufferInfo* command_buffer_info,
                                                       uint32_t                       baseGroupX,
                                                       uint32_t                       baseGroupY,
                                                       uint32_t                       baseGroupZ,
                                                       uint32_t                       groupCountX,
                                                       uint32_t                       groupCountY,
                                                       uint32_t                       groupCountZ)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);
    MaybeInjectComputeTransferBarrier(command_buffer_info);
    func(command_buffer_info->handle, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ);
    MaybeInjectComputeTransferBarrier(command_buffer_info);
}

bool VulkanReplayConsumerBase::SupportsDataGraphOpticalFlowPipeline(
    const VulkanReplayDeviceInfo::DataGraphOpticalFlowInfo& info,
    const VkDataGraphPipelineOpticalFlowCreateInfoARM&      create_info)
{
    auto contains_format = [](const std::vector<VkFormat>& formats, VkFormat fmt) {
        return std::find(formats.begin(), formats.end(), fmt) != formats.end();
    };

    if (!contains_format(info.input_formats, create_info.imageFormat))
    {
        return false;
    }
    if (!contains_format(info.output_formats, create_info.flowVectorFormat))
    {
        return false;
    }
    if ((create_info.flags & VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_HINT_BIT_ARM) &&
        !contains_format(info.hint_formats, create_info.flowVectorFormat))
    {
        return false;
    }
    if ((create_info.flags & VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_COST_BIT_ARM) &&
        !contains_format(info.cost_formats, create_info.costFormat))
    {
        return false;
    }

    if (!info.optical_flow_properties.has_value())
    {
        return false;
    }

    const auto& properties = *info.optical_flow_properties;
    if ((create_info.width < properties.minWidth) || (create_info.width > properties.maxWidth) ||
        (create_info.height < properties.minHeight) || (create_info.height > properties.maxHeight))
    {
        return false;
    }
    if ((properties.supportedOutputGridSizes & create_info.outputGridSize) == 0)
    {
        return false;
    }

    if (create_info.flags & VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_HINT_BIT_ARM)
    {
        if (!properties.hintSupported)
        {
            return false;
        }
        if ((create_info.hintGridSize != 0) && (create_info.hintGridSize != create_info.outputGridSize))
        {
            return false;
        }
        if ((create_info.hintGridSize != 0) && ((properties.supportedHintGridSizes & create_info.hintGridSize) == 0))
        {
            return false;
        }
    }
    if ((create_info.flags & VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_COST_BIT_ARM) && !properties.costSupported)
    {
        return false;
    }

    return true;
}

void VulkanReplayConsumerBase::InitializeReplayDataGraphOpticalFlowInfo(VulkanPhysicalDeviceInfo* physical_device_info)
{
    GFXRECON_ASSERT((physical_device_info != nullptr) && (physical_device_info->replay_device_info != nullptr));

    auto* replay_device_info = physical_device_info->replay_device_info;
    if (replay_device_info->data_graph_optical_flow_initialized)
    {
        return;
    }

    replay_device_info->data_graph_optical_flow_initialized = true;
    replay_device_info->data_graph_optical_flow_infos.clear();

    util::MarkInjectedCommandsHelper mark_injected_commands_helper;

    VkPhysicalDevice physical_device = physical_device_info->handle;
    auto*            instance_table  = GetInstanceTable(physical_device);
    GFXRECON_ASSERT(instance_table != nullptr);

    uint32_t queue_family_count = 0;
    instance_table->GetPhysicalDeviceQueueFamilyProperties(physical_device, &queue_family_count, nullptr);

    for (uint32_t queue_family_index = 0; queue_family_index < queue_family_count; ++queue_family_index)
    {
        uint32_t data_graph_property_count = 0;
        VkResult result                    = instance_table->GetPhysicalDeviceQueueFamilyDataGraphPropertiesARM(
            physical_device, queue_family_index, &data_graph_property_count, nullptr);

        if ((result != VK_SUCCESS) || (data_graph_property_count == 0))
        {
            continue;
        }

        std::vector<VkQueueFamilyDataGraphPropertiesARM> queue_family_data_graph_properties(
            data_graph_property_count,
            VkQueueFamilyDataGraphPropertiesARM{ VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROPERTIES_ARM, nullptr });

        result = instance_table->GetPhysicalDeviceQueueFamilyDataGraphPropertiesARM(
            physical_device, queue_family_index, &data_graph_property_count, queue_family_data_graph_properties.data());
        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_WARNING("Failed to query replay queue family data graph properties for queue family %u: %s",
                                 queue_family_index,
                                 util::ToString<VkResult>(result).c_str());
            continue;
        }

        for (const auto& queue_family_data_graph_property : queue_family_data_graph_properties)
        {
            if (queue_family_data_graph_property.operation.operationType !=
                VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_OPTICAL_FLOW_ARM)
            {
                continue;
            }

            VulkanReplayDeviceInfo::DataGraphOpticalFlowInfo optical_flow_info = {};
            optical_flow_info.queue_family_index                               = queue_family_index;
            optical_flow_info.queue_family_data_graph_properties               = queue_family_data_graph_property;
            optical_flow_info.queue_family_data_graph_properties.pNext         = nullptr;

            VkQueueFamilyDataGraphOpticalFlowPropertiesARM optical_flow_properties{
                VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_OPTICAL_FLOW_PROPERTIES_ARM, nullptr
            };

            result = instance_table->GetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM(
                physical_device,
                queue_family_index,
                &optical_flow_info.queue_family_data_graph_properties,
                reinterpret_cast<VkBaseOutStructure*>(&optical_flow_properties));

            if (result == VK_SUCCESS)
            {
                optical_flow_properties.pNext             = nullptr;
                optical_flow_info.optical_flow_properties = optical_flow_properties;
            }
            else
            {
                GFXRECON_LOG_WARNING("Failed to query replay optical flow properties for queue family %u: %s",
                                     queue_family_index,
                                     util::ToString<VkResult>(result).c_str());
            }

            auto query_image_formats = [&](VkDataGraphOpticalFlowImageUsageFlagsARM usage,
                                           std::vector<VkFormat>*                   formats) {
                GFXRECON_ASSERT(formats != nullptr);
                VkDataGraphOpticalFlowImageFormatInfoARM image_format_info{
                    VK_STRUCTURE_TYPE_DATA_GRAPH_OPTICAL_FLOW_IMAGE_FORMAT_INFO_ARM, nullptr, usage
                };
                uint32_t format_count = 0;
                VkResult image_format_result =
                    instance_table->GetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM(
                        physical_device,
                        queue_family_index,
                        &optical_flow_info.queue_family_data_graph_properties,
                        &image_format_info,
                        &format_count,
                        nullptr);
                if ((image_format_result != VK_SUCCESS) || (format_count == 0))
                {
                    return;
                }

                std::vector<VkDataGraphOpticalFlowImageFormatPropertiesARM> image_format_properties(
                    format_count,
                    VkDataGraphOpticalFlowImageFormatPropertiesARM{
                        VK_STRUCTURE_TYPE_DATA_GRAPH_OPTICAL_FLOW_IMAGE_FORMAT_PROPERTIES_ARM, nullptr });

                image_format_result = instance_table->GetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM(
                    physical_device,
                    queue_family_index,
                    &optical_flow_info.queue_family_data_graph_properties,
                    &image_format_info,
                    &format_count,
                    image_format_properties.data());

                if (image_format_result == VK_SUCCESS)
                {
                    for (const auto& property : image_format_properties)
                    {
                        if (std::find(formats->begin(), formats->end(), property.format) == formats->end())
                        {
                            formats->push_back(property.format);
                        }
                    }
                }
            };

            query_image_formats(VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_INPUT_BIT_ARM, &optical_flow_info.input_formats);
            query_image_formats(VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_OUTPUT_BIT_ARM,
                                &optical_flow_info.output_formats);
            query_image_formats(VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_HINT_BIT_ARM, &optical_flow_info.hint_formats);
            query_image_formats(VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_COST_BIT_ARM, &optical_flow_info.cost_formats);

            replay_device_info->data_graph_optical_flow_infos.push_back(std::move(optical_flow_info));
        }
    }
}

VkResult VulkanReplayConsumerBase::OverrideCreateDataGraphPipelinesARM(
    PFN_vkCreateDataGraphPipelinesARM                               func,
    VkResult                                                        original_result,
    const VulkanDeviceInfo*                                         device_info,
    const VulkanDeferredOperationKHRInfo*                           deferred_operation_info,
    const VulkanPipelineCacheInfo*                                  pipeline_cache_info,
    uint32_t                                                        createInfoCount,
    StructPointerDecoder<Decoded_VkDataGraphPipelineCreateInfoARM>* pCreateInfos,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*            pAllocator,
    HandlePointerDecoder<VkPipeline>*                               pPipelines)
{
    GFXRECON_UNREFERENCED_PARAMETER(original_result);
    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfos != nullptr) && (pPipelines != nullptr));

    auto* physical_device_info = object_info_table_->GetVkPhysicalDeviceInfo(device_info->parent_id);
    GFXRECON_ASSERT((physical_device_info != nullptr) && (physical_device_info->replay_device_info != nullptr));

    InitializeReplayDataGraphOpticalFlowInfo(physical_device_info);
    const auto& replay_optical_flow_infos = physical_device_info->replay_device_info->data_graph_optical_flow_infos;

    auto any_optical_flow_support = !replay_optical_flow_infos.empty();
    auto create_infos             = pCreateInfos->GetPointer();

    for (uint32_t i = 0; i < createInfoCount; ++i)
    {
        const auto& create_info = create_infos[i];
        const auto* optical_flow_info =
            graphics::vulkan_struct_get_pnext<VkDataGraphPipelineOpticalFlowCreateInfoARM>(&create_info);
        if (optical_flow_info == nullptr)
        {
            continue;
        }

        if (!any_optical_flow_support ||
            std::none_of(replay_optical_flow_infos.begin(),
                         replay_optical_flow_infos.end(),
                         [&](const VulkanReplayDeviceInfo::DataGraphOpticalFlowInfo& info) {
                             return SupportsDataGraphOpticalFlowPipeline(info, *optical_flow_info);
                         }))
        {
            GFXRECON_LOG_ERROR("%s",
                               "vkCreateDataGraphPipelinesARM optical flow pipeline failed compatibility check. "
                               "Replay may fail.");
        }
    }

    return func(device_info->handle,
                deferred_operation_info != nullptr ? deferred_operation_info->handle : VK_NULL_HANDLE,
                pipeline_cache_info != nullptr ? pipeline_cache_info->handle : VK_NULL_HANDLE,
                createInfoCount,
                pCreateInfos->GetPointer(),
                GetAllocationCallbacks(pAllocator),
                pPipelines->GetHandlePointer());
}

VkResult
VulkanReplayConsumerBase::OverrideCreateTensorARM(PFN_vkCreateTensorARM                                func,
                                                  VkResult                                             result,
                                                  const VulkanDeviceInfo*                              device_info,
                                                  StructPointerDecoder<Decoded_VkTensorCreateInfoARM>* pCreateInfo,
                                                  StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                                  HandlePointerDecoder<VkTensorARM>*                   tensor)
{
    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfo != nullptr) && (tensor != nullptr) && !tensor->IsNull() &&
                    (tensor->GetHandlePointer() != nullptr));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VulkanResourceAllocator::ResourceData allocator_data;
    auto*                                 replay_tensor = tensor->GetHandlePointer();
    auto                                  capture_id    = *tensor->GetPointer();

    auto*                 replay_create_info   = pCreateInfo->GetPointer();
    VkTensorCreateInfoARM modified_create_info = *replay_create_info;

    auto* tensor_info = static_cast<VulkanTensorARMInfo*>(tensor->GetConsumerData(0));
    GFXRECON_ASSERT(tensor_info != nullptr);

    VkTensorDescriptionARM modified_description_storage{};
    ApplyReplayCreateInfoModifications(device_info, modified_create_info, modified_description_storage);

    result = allocator->CreateTensor(
        &modified_create_info, GetAllocationCallbacks(pAllocator), capture_id, replay_tensor, &allocator_data);

    if (result == VK_SUCCESS && replay_create_info != nullptr && *replay_tensor != VK_NULL_HANDLE)
    {
        tensor_info->allocator_data = allocator_data;
        tensor_info->tiling         = replay_create_info->pDescription->tiling;
        tensor_info->format         = replay_create_info->pDescription->format;
        tensor_info->dimensionCount = replay_create_info->pDescription->dimensionCount;
        tensor_info->usage          = replay_create_info->pDescription->usage;
        tensor_info->pDimensions.resize(tensor_info->dimensionCount);
        tensor_info->pStrides.clear();

        for (uint32_t i = 0; i < tensor_info->dimensionCount; ++i)
        {
            tensor_info->pDimensions[i] = replay_create_info->pDescription->pDimensions[i];
        }

        if (replay_create_info->pDescription->pStrides != nullptr)
        {
            tensor_info->pStrides.resize(tensor_info->dimensionCount);
            for (uint32_t i = 0; i < tensor_info->dimensionCount; ++i)
            {
                tensor_info->pStrides[i] = replay_create_info->pDescription->pStrides[i];
            }
        }

        VkTensorMemoryRequirementsInfoARM tensor_mem_req{ VK_STRUCTURE_TYPE_TENSOR_MEMORY_REQUIREMENTS_INFO_ARM };
        tensor_mem_req.tensor = (*replay_tensor);

        VkMemoryRequirements2 replay_req_2{ VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2 };

        // call directly (not via allocator) so capture_mem_reqs is not polluted with zeros;
        // the decoded vkGetTensorMemoryRequirementsARM replay sets them from the actual captured values.
        auto device_table = GetInjectedDeviceCalls(device_info->handle);
        auto injected     = device_table.Open();
        injected->GetTensorMemoryRequirementsARM(device_info->handle, &tensor_mem_req, &replay_req_2);
        tensor_info->size = replay_req_2.memoryRequirements.size;

        if (replay_create_info->sharingMode == VK_SHARING_MODE_CONCURRENT &&
            replay_create_info->queueFamilyIndexCount > 0 && replay_create_info->pQueueFamilyIndices != nullptr)
        {
            tensor_info->queue_family_index = replay_create_info->pQueueFamilyIndices[0];
        }
        else
        {
            tensor_info->queue_family_index = 0;
        }
    }
    return result;
}

VkResult VulkanReplayConsumerBase::OverrideCreateDataGraphPipelineSessionARM(
    PFN_vkCreateDataGraphPipelineSessionARM                                func,
    VkResult                                                               returnValue,
    const VulkanDeviceInfo*                                                device_info,
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionCreateInfoARM>* pCreateInfo,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>*                   pAllocator,
    HandlePointerDecoder<VkDataGraphPipelineSessionARM>*                   pSession)
{
    GFXRECON_ASSERT((device_info != nullptr) && (pCreateInfo != nullptr) && (pSession != nullptr) &&
                    !pSession->IsNull() && (pSession->GetHandlePointer() != nullptr));

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VulkanResourceAllocator::ResourceData allocator_data;
    auto                                  replay_session = pSession->GetHandlePointer();
    auto                                  capture_id     = (*pSession->GetPointer());

    auto                                    replay_create_info   = pCreateInfo->GetPointer();
    VkDataGraphPipelineSessionCreateInfoARM modified_create_info = *replay_create_info;

    auto* session_info = reinterpret_cast<VulkanDataGraphPipelineSessionARMInfo*>(pSession->GetConsumerData(0));
    GFXRECON_ASSERT(session_info != nullptr);

    VkResult result = allocator->CreateDataGraphPipelineSession(
        &modified_create_info, GetAllocationCallbacks(pAllocator), capture_id, replay_session, &allocator_data);

    if ((result == VK_SUCCESS) && (replay_create_info != nullptr) && ((*replay_session) != VK_NULL_HANDLE))
    {
        session_info->allocator_data = allocator_data;
        session_info->flags          = replay_create_info->flags;
    }
    return result;
}

void VulkanReplayConsumerBase::OverrideDestroyDataGraphPipelineSessionARM(
    PFN_vkDestroyDataGraphPipelineSessionARM             func,
    VulkanDeviceInfo*                                    device_info,
    VulkanDataGraphPipelineSessionARMInfo*               data_graph_pipeline_session_info,
    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_ASSERT(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VkDataGraphPipelineSessionARM         session        = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data = 0;

    if (data_graph_pipeline_session_info != nullptr)
    {
        session        = data_graph_pipeline_session_info->handle;
        allocator_data = data_graph_pipeline_session_info->allocator_data;

        data_graph_pipeline_session_info->allocator_data = 0;
        allocator->DestroyDataGraphPipelineSession(session, GetAllocationCallbacks(pAllocator), allocator_data);
    }
}

void VulkanReplayConsumerBase::OverrideDestroyTensorARM(PFN_vkDestroyTensorARM func,
                                                        VulkanDeviceInfo*      device_info,
                                                        VulkanTensorARMInfo*   tensor_info,
                                                        StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);
    GFXRECON_ASSERT(device_info != nullptr);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    VkTensorARM                           tensor         = VK_NULL_HANDLE;
    VulkanResourceAllocator::ResourceData allocator_data = 0;

    if (tensor_info != nullptr)
    {
        tensor         = tensor_info->handle;
        allocator_data = tensor_info->allocator_data;

        tensor_info->allocator_data = 0;
        allocator->DestroyTensor(tensor, GetAllocationCallbacks(pAllocator), allocator_data);
    }
}

VkResult VulkanReplayConsumerBase::OverrideBindDataGraphPipelineSessionMemoryARM(
    PFN_vkBindDataGraphPipelineSessionMemoryARM                                func,
    VkResult                                                                   returnValue,
    const VulkanDeviceInfo*                                                    device_info,
    uint32_t                                                                   bindInfoCount,
    StructPointerDecoder<Decoded_VkBindDataGraphPipelineSessionMemoryInfoARM>* pBindInfos)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    std::vector<VulkanResourceAllocator::ResourceData> allocator_session_datas(bindInfoCount, 0);
    std::vector<VulkanResourceAllocator::MemoryData>   allocator_memory_datas(bindInfoCount, 0);
    std::vector<VkMemoryPropertyFlags>                 memory_property_flags(bindInfoCount, 0);

    for (uint32_t i = 0; i < bindInfoCount; ++i)
    {
        auto& bind_meta_info = pBindInfos->GetMetaStructPointer()[i];

        auto session_info = object_info_table_->GetVkDataGraphPipelineSessionARMInfo(bind_meta_info.session);
        auto memory_info  = object_info_table_->GetVkDeviceMemoryInfo(bind_meta_info.memory);

        if (session_info != nullptr)
        {
            allocator_session_datas[i] = session_info->allocator_data;
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "DataGraph bind[%u] references unknown session handle id %" PRIu64, i, bind_meta_info.session);
        }

        if (memory_info != nullptr)
        {
            allocator_memory_datas[i] = memory_info->allocator_data;
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "DataGraph bind[%u] references unknown memory handle id %" PRIu64, i, bind_meta_info.memory);
        }
    }

    VkResult result = allocator->BindDataGraphPipelineSessionMemory(bindInfoCount,
                                                                    pBindInfos->GetPointer(),
                                                                    allocator_session_datas.data(),
                                                                    allocator_memory_datas.data(),
                                                                    memory_property_flags.data());

    if (result == VK_SUCCESS)
    {
        for (uint32_t i = 0; i < bindInfoCount; ++i)
        {
            auto& bind_meta_info = pBindInfos->GetMetaStructPointer()[i];
            auto  session_info   = object_info_table_->GetVkDataGraphPipelineSessionARMInfo(bind_meta_info.session);
            if (session_info != nullptr)
            {
                session_info->memory_property_flags = memory_property_flags[i];
            }
        }
    }

    return result;
}

VkResult VulkanReplayConsumerBase::OverrideBindTensorMemoryARM(
    PFN_vkBindTensorMemoryARM                                func,
    VkResult                                                 result,
    const VulkanDeviceInfo*                                  device_info,
    uint32_t                                                 bind_info_count,
    StructPointerDecoder<Decoded_VkBindTensorMemoryInfoARM>* pBindInfos)
{
    GFXRECON_UNREFERENCED_PARAMETER(func);

    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);

    std::vector<VulkanResourceAllocator::ResourceData> allocator_tensor_datas(bind_info_count, 0);
    std::vector<VulkanResourceAllocator::MemoryData>   allocator_memory_datas(bind_info_count, 0);
    std::vector<VkMemoryPropertyFlags>                 memory_property_flags(bind_info_count, 0);

    for (uint32_t i = 0; i < bind_info_count; ++i)
    {
        auto& bind_meta_info = pBindInfos->GetMetaStructPointer()[i];

        auto tensor_info = object_info_table_->GetVkTensorARMInfo(bind_meta_info.tensor);
        auto memory_info = object_info_table_->GetVkDeviceMemoryInfo(bind_meta_info.memory);

        if (tensor_info != nullptr)
        {
            allocator_tensor_datas[i] = tensor_info->allocator_data;
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "Tensor bind[%u] references unknown tensor handle id %" PRIu64, i, bind_meta_info.tensor);
        }

        if (memory_info != nullptr)
        {
            allocator_memory_datas[i] = memory_info->allocator_data;
        }
        else
        {
            GFXRECON_LOG_WARNING(
                "Tensor bind[%u] references unknown memory handle id %" PRIu64, i, bind_meta_info.memory);
        }
    }

    result = allocator->BindTensorMemory(bind_info_count,
                                         pBindInfos->GetPointer(),
                                         allocator_tensor_datas.data(),
                                         allocator_memory_datas.data(),
                                         memory_property_flags.data());

    if (result == VK_SUCCESS)
    {
        for (uint32_t i = 0; i < bind_info_count; ++i)
        {
            auto& bind_meta_info = pBindInfos->GetMetaStructPointer()[i];
            auto  tensor_info    = object_info_table_->GetVkTensorARMInfo(bind_meta_info.tensor);
            if (tensor_info != nullptr)
            {
                tensor_info->memory_property_flags = memory_property_flags[i];
            }
        }
    }

    return result;
}

void VulkanReplayConsumerBase::OverrideGetTensorMemoryRequirementsARM(
    PFN_vkGetTensorMemoryRequirementsARM                             func,
    const VulkanDeviceInfo*                                          device_info,
    StructPointerDecoder<Decoded_VkTensorMemoryRequirementsInfoARM>* pInfo,
    StructPointerDecoder<Decoded_VkMemoryRequirements2>*             pMemoryRequirements)
{
    auto allocator = device_info->allocator.get();
    GFXRECON_ASSERT(allocator != nullptr);
    auto tensor_info = GetObjectInfoTable().GetVkTensorARMInfo(pInfo->GetMetaStructPointer()->tensor);
    GFXRECON_ASSERT(tensor_info != nullptr);
    if (tensor_info != nullptr)
    {
        allocator->GetTensorMemoryRequirementsARM(
            pInfo->GetPointer(), pMemoryRequirements->GetPointer(), tensor_info->allocator_data);
    }
}
GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
