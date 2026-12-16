/*
** Copyright (c) 2018-2020 Valve Corporation
** Copyright (c) 2018-2025 LunarG, Inc.
** Copyright (c) 2023 Advanced Micro Devices, Inc. All rights reserved.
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

#ifndef GFXRECON_DECODE_VULKAN_REPLAY_CONSUMER_BASE_H
#define GFXRECON_DECODE_VULKAN_REPLAY_CONSUMER_BASE_H

#include "decode/annotation_handler.h"
#include "decode/handle_pointer_decoder.h"
#include "decode/pointer_decoder.h"
#include "decode/vulkan_screenshot_handler.h"
#include "decode/vulkan_screenshot_json.h"
#include "decode/swapchain_image_tracker.h"
#include "decode/vulkan_decoder_base.h"
#include "decode/vulkan_device_address_tracker.h"
#include "decode/vulkan_address_replacer.h"
#include "decode/vulkan_frame_warm_up.h"
#include "decode/vulkan_handle_mapping_util.h"
#include "decode/vulkan_object_info.h"
#include "decode/common_object_info_table.h"
#include "decode/vulkan_replay_device_context.h"
#include "decode/vulkan_replay_options.h"
#include "decode/vulkan_command_buffer_util.h"
#include "decode/vulkan_resource_allocator.h"
#include "decode/vulkan_submit_job.h"
#include "decode/vulkan_swapchain.h"
#include "format/api_call_id.h"
#include "format/platform_types.h"
#include "generated/generated_vulkan_dispatch_table.h"
#include "generated/generated_vulkan_consumer.h"
#include "generated/generated_vulkan_replay_dump_resources.h"
#include "graphics/vulkan_resources_util.h"
#include "graphics/fps_info.h"
#include "util/defines.h"
#include "util/logging.h"
#include "util/threadpool.h"

#include "application/application.h"

#include "vulkan/vulkan.h"

#include <algorithm>
#include <bitset>
#include <cassert>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <vulkan/vulkan_core.h>

// Types provided by this file are defined by format/platform_types.h when VK_USE_PLATFORM_ANDROID_KHR is not set.
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
#include <android/hardware_buffer.h>
#endif

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

class VulkanReplayConsumerBase : public VulkanConsumer, public AnnotationHandler
{
  public:
    VulkanReplayConsumerBase(std::shared_ptr<application::Application> application, const VulkanReplayOptions& options);

    ~VulkanReplayConsumerBase() override;

    void SetCurrentBlockIndex(uint64_t block_index) override;

    void SetCurrentFrameNumber(uint64_t frame_number) override;

    void Process_ExeFileInfo(const util::filepath::FileInfo& info_record) override
    {
        gfxrecon::util::filepath::CheckReplayerName(info_record.AppName);
    }

    void SetFpsInfo(graphics::FpsInfo* fps_info) { fps_info_ = fps_info; }

    void           SetDecoder(VulkanDecoder* decoder) { decoder_ = decoder; };
    VulkanDecoder* GetDecoder() { return decoder_; }

    virtual void WaitDevicesIdle() override;

    virtual void ProcessStateBeginMarker(uint64_t frame_number) override;

    virtual void ProcessStateEndMarker(uint64_t frame_number) override;

    virtual void ProcessDisplayMessageCommand(const std::string& message) override;

    virtual void
    ProcessFillMemoryCommand(uint64_t memory_id, uint64_t offset, uint64_t size, const uint8_t* data) override;

    virtual void ProcessResizeWindowCommand(format::HandleId surface_id, uint32_t width, uint32_t height) override;

    virtual void ProcessResizeWindowCommand2(format::HandleId surface_id,
                                             uint32_t         width,
                                             uint32_t         height,
                                             uint32_t         pre_transform) override;

    virtual void
    ProcessCreateHardwareBufferCommand(format::HandleId                                    device_id,
                                       format::HandleId                                    memory_id,
                                       uint64_t                                            buffer_id,
                                       uint32_t                                            format,
                                       uint32_t                                            width,
                                       uint32_t                                            height,
                                       uint32_t                                            stride,
                                       uint64_t                                            usage,
                                       uint32_t                                            layers,
                                       const std::vector<format::HardwareBufferPlaneInfo>& plane_info) override;

    virtual void ProcessDestroyHardwareBufferCommand(uint64_t buffer_id) override;

    virtual void ProcessSetDevicePropertiesCommand(format::HandleId   physical_device_id,
                                                   uint32_t           api_version,
                                                   uint32_t           driver_version,
                                                   uint32_t           vendor_id,
                                                   uint32_t           device_id,
                                                   uint32_t           device_type,
                                                   const uint8_t      pipeline_cache_uuid[format::kUuidSize],
                                                   const std::string& device_name) override;

    virtual void
    ProcessSetDeviceMemoryPropertiesCommand(format::HandleId                             physical_device_id,
                                            const std::vector<format::DeviceMemoryType>& memory_types,
                                            const std::vector<format::DeviceMemoryHeap>& memory_heaps) override;

    virtual void
    ProcessSetOpaqueAddressCommand(format::HandleId device_id, format::HandleId object_id, uint64_t address) override;

    void ProcessSetOpaqueDescriptorDataCommand(format::HandleId device_id,
                                               format::HandleId object_id,
                                               uint32_t         data_size,
                                               const uint8_t*   data) override;

    virtual void ProcessSetRayTracingShaderGroupHandlesCommand(format::HandleId device_id,
                                                               format::HandleId pipeline_id,
                                                               size_t           data_size,
                                                               const uint8_t*   data) override;

    virtual void
    ProcessSetSwapchainImageStateCommand(format::HandleId                                    device_id,
                                         format::HandleId                                    swapchain_id,
                                         uint32_t                                            last_presented_image,
                                         const std::vector<format::SwapchainImageStateInfo>& image_info) override;

    void ProcessBeginResourceInitCommand(format::HandleId device_id,
                                         uint64_t         total_copy_size,
                                         uint64_t         max_copy_size) override;

    void ProcessEndResourceInitCommand(format::HandleId device_id) override;

    virtual void ProcessInitBufferCommand(format::HandleId device_id,
                                          format::HandleId buffer_id,
                                          uint64_t         data_size,
                                          const uint8_t*   data) override;

    void ProcessInitTensorCommand(format::HandleId device_id,
                                  format::HandleId tensor_id,
                                  uint64_t         data_size,
                                  const uint8_t*   data) override;

    virtual void ProcessInitImageCommand(format::HandleId             device_id,
                                         format::HandleId             image_id,
                                         uint64_t                     data_size,
                                         uint32_t                     aspect,
                                         uint32_t                     layout,
                                         const std::vector<uint64_t>& level_sizes,
                                         const uint8_t*               data) override;

    void Process_vkUpdateDescriptorSetWithTemplate(const ApiCallInfo&                     call_info,
                                                   args::UpdateDescriptorSetWithTemplate& args) override;

    void Process_vkCmdPushDescriptorSetWithTemplate(const ApiCallInfo&                      call_info,
                                                    args::CmdPushDescriptorSetWithTemplate& args) override;

    void Process_vkCmdPushDescriptorSetWithTemplateKHR(const ApiCallInfo&                         call_info,
                                                       args::CmdPushDescriptorSetWithTemplateKHR& args) override;

    void Process_vkUpdateDescriptorSetWithTemplateKHR(const ApiCallInfo&                        call_info,
                                                      args::UpdateDescriptorSetWithTemplateKHR& args) override;

    void Process_vkCmdPushDescriptorSetWithTemplate2(const ApiCallInfo&                       call_info,
                                                     args::CmdPushDescriptorSetWithTemplate2& args) override;

    void Process_vkCmdPushDescriptorSetWithTemplate2KHR(const ApiCallInfo&                          call_info,
                                                        args::CmdPushDescriptorSetWithTemplate2KHR& args) override;

    void Process_vkCreateRayTracingPipelinesKHR(const ApiCallInfo&                  call_info,
                                                args::CreateRayTracingPipelinesKHR& args) override;

    void ProcessVulkanBuildAccelerationStructuresCommand(
        format::HandleId                                                           device,
        uint32_t                                                                   info_count,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppRangeInfos) override;

    void ProcessVulkanCopyAccelerationStructuresCommand(
        format::HandleId device, StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* copy_info) override;

    void ProcessVulkanWriteAccelerationStructuresPropertiesCommand(format::HandleId device_id,
                                                                   VkQueryType      query_type,
                                                                   format::HandleId acceleration_structure_id) override;

    void ProcessResourceAliasingGroupsCommand(format::HandleId                          device_id,
                                              const std::vector<ResourceAliasingGroup>& groups) override;

    /**
     * @brief   ProcessAnnotation picks up the resource aliasing groups that an optimized capture carries
     *          in its operation annotation.
     *
     * The groups are resolved against their device, which does not exist yet, so each set is kept until
     * the vkCreateDevice of its device.
     */
    void ProcessAnnotation(uint64_t               block_index,
                           format::AnnotationType type,
                           const std::string&     label,
                           const std::string&     data) override;

    template <typename T>
    void AllowCompileDuringPipelineCreation(uint32_t create_info_count, const T* create_infos)
    {
        for (uint32_t i = 0; i < create_info_count; ++i)
        {
            if (create_infos[i].flags & VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT)
            {
                T* create_infos_to_modify = const_cast<T*>(create_infos);
                create_infos_to_modify[i].flags &= (~VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT);
            }
        }
    };

    // Xr Support requires this minimal set of remapping information

    VkInstance MapInstance(format::HandleId capture_id)
    {
        return MapHandle<VulkanInstanceInfo>(capture_id, &CommonObjectInfoTable::GetVkInstanceInfo);
    }
    VkDevice MapDevice(format::HandleId capture_id)
    {
        return MapHandle<VulkanDeviceInfo>(capture_id, &CommonObjectInfoTable::GetVkDeviceInfo);
    }

    const graphics::VulkanInstanceTable* GetInstanceTable(const void* handle) const;

    const graphics::VulkanDeviceTable* GetDeviceTable(const void* handle) const;

    // Handle for the replay-injected device calls of `handle`'s device, built
    // from the registered device table, which must exist.
    graphics::VulkanInjectedDeviceCalls GetInjectedDeviceCalls(const void* handle) const;

    void AddImageHandle(format::HandleId parent_id, format::HandleId id, VkImage handle, VulkanImageInfo&& initial_info)
    {
        AddHandle<VulkanImageInfo>(
            parent_id, &id, &handle, std::move(initial_info), &VulkanObjectInfoTable::AddVkImageInfo);
    }

    // Utilities for correctly setting up a vulkan create instance/device calls.  Shared with OpenXR
    // Store for the "modified for replay" instance create info, and all referenced memory
    struct CreateInstanceInfoState
    {
        std::vector<const char*>           modified_layers;
        std::vector<const char*>           modified_extensions;
        VkInstanceCreateInfo               modified_create_info;
        VkDebugUtilsMessengerCreateInfoEXT messenger_create_info;
    };
    // create_state passed in by reference to conserve pointers to member variable
    // Not initialized in a CreateDeviceInfoState constructor as *many* VulkanReplayConsumerBase
    // member functions and variables are referenced
    void ModifyCreateInstanceInfo(const StructPointerDecoder<Decoded_VkInstanceCreateInfo>* pCreateInfo,
                                  CreateInstanceInfoState&                                  create_state);

    void PostCreateInstanceUpdateState(VkInstance                  replay_instance,
                                       const VkInstanceCreateInfo& modified_create_info,
                                       VulkanInstanceInfo&         instance_info);

    // Store for the "modified for replay" device create info, and all referenced memory
    struct CreateDeviceInfoState
    {
        VkDeviceCreateInfo                        modified_create_info;
        std::vector<VkDeviceQueueCreateInfo>      modified_queue_create_infos;
        std::vector<const char*>                  modified_extensions;
        std::vector<std::string>                  trim_extensions;
        VkDeviceGroupDeviceCreateInfo             modified_device_group_create_info;
        std::vector<VkPhysicalDevice>             replay_device_group;
        graphics::VulkanDeviceUtil                device_util;
        graphics::VulkanDevicePropertyFeatureInfo property_feature_info;
        VulkanSwapchain::ExternalSyncType         external_sync_type{ VulkanSwapchain::ExternalSyncType::QueueSubmit };
    };

    // create_state passed in by reference to conserve pointers to member variable
    // Not initialized in a CreateDeviceInfoState constructor as *many* VulkanReplayConsumerBase
    // member functions and variables are referenced
    void ModifyCreateDeviceInfo(VulkanPhysicalDeviceInfo*                               physical_device_info,
                                const StructPointerDecoder<Decoded_VkDeviceCreateInfo>* pCreateInfo,
                                CreateDeviceInfoState&                                  create_state);

    VkResult PostCreateDeviceUpdateState(VulkanPhysicalDeviceInfo* physical_device_info,
                                         VkDevice                  replay_device,
                                         CreateDeviceInfoState&    create_state,
                                         VulkanDeviceInfo*         device_info);

    // Map a captured queue-family index onto one the replay-device created and can run work on.
    static uint32_t MapQueueFamilyIndex(const VulkanDeviceInfo*  device_info,
                                        uint32_t                 queue_family_index,
                                        VkDeviceQueueCreateFlags create_flags);

    // Map a captured (queue-family, queue-index) pair onto a queue that exists on the replay-device.
    static void MapDeviceQueue(const VulkanDeviceInfo*  device_info,
                               uint32_t&                queue_family_index,
                               uint32_t&                queue_index,
                               VkDeviceQueueCreateFlags create_flags);

    void CheckResult(const char* func_name, VkResult original, VkResult replay, const decode::ApiCallInfo& call_info);

    PFN_vkGetInstanceProcAddr GetGetInstanceProcAddr()
    {
        if (loader_handle_ == nullptr)
            InitializeLoader(); // Ensures GIPA is set
        return get_instance_proc_addr_;
    }

    void SetPhysicalDeviceAlias(format::HandleId instance, VulkanPhysicalDeviceInfo& replay_physical_device);

    // Need the side effects from this when creating vulkan devices from OpenXr
    void GetMatchingDevice(VulkanPhysicalDeviceInfo* physical_device_info);

    void InitializeReplayDumpResources();

    const uint64_t GetFrameNumber();

  protected:
    const CommonObjectInfoTable& GetObjectInfoTable() const { return *object_info_table_; }

    CommonObjectInfoTable& GetObjectInfoTable() { return *object_info_table_; }

    void* PreProcessExternalObject(uint64_t object_id, format::ApiCallId call_id, const char* call_name);

    void PostProcessExternalObject(
        VkResult replay_reslt, uint64_t object_id, void* object, format::ApiCallId call_id, const char* call_name);

    const VkAllocationCallbacks*
    GetAllocationCallbacks(const StructPointerDecoder<Decoded_VkAllocationCallbacks>* original_callbacks);

    template <typename T>
    typename T::HandleType MapHandle(format::HandleId id,
                                     const T* (CommonObjectInfoTable::*MapFunc)(format::HandleId) const) const
    {
        return handle_mapping::MapHandle(id, *object_info_table_, MapFunc);
    }

    uint64_t MapHandle(uint64_t object, VkObjectType object_type)
    {
        return handle_mapping::MapHandle(object, object_type, *object_info_table_);
    }

    uint64_t MapHandle(uint64_t object, VkDebugReportObjectTypeEXT object_type)
    {
        return handle_mapping::MapHandle(object, object_type, *object_info_table_);
    }

    template <typename T>
    typename T::HandleType* MapHandles(HandlePointerDecoder<typename T::HandleType>* handles_pointer,
                                       size_t                                        handles_len,
                                       const T* (CommonObjectInfoTable::*MapFunc)(format::HandleId) const) const
    {
        // This parameter is only referenced by debug builds.
        GFXRECON_UNREFERENCED_PARAMETER(handles_len);

        typename T::HandleType* handles = nullptr;

        if (handles_pointer != nullptr)
        {
            // The handle and ID array sizes are expected to be the same for mapping operations.
            assert(handles_len == handles_pointer->GetLength());

            handles = handle_mapping::MapHandleArray(handles_pointer, *object_info_table_, MapFunc);
        }

        return handles;
    }

    template <typename T>
    void AddHandle(format::HandleId              parent_id,
                   const format::HandleId*       id,
                   const typename T::HandleType* handle,
                   T&&                           initial_info,
                   void (CommonObjectInfoTable::*AddFunc)(T&&))
    {
        if ((id != nullptr) && (handle != nullptr))
        {
            handle_mapping::AddHandle(
                parent_id, *id, *handle, std::forward<T>(initial_info), object_info_table_, AddFunc);
        }
    }

    template <typename T>
    void AddHandle(format::HandleId              parent_id,
                   const format::HandleId*       id,
                   const typename T::HandleType* handle,
                   void (CommonObjectInfoTable::*AddFunc)(T&&))
    {
        if ((id != nullptr) && (handle != nullptr))
        {
            handle_mapping::AddHandle(parent_id, *id, *handle, object_info_table_, AddFunc);
        }
    }

    template <typename T>
    void AddHandles(format::HandleId              parent_id,
                    const format::HandleId*       ids,
                    size_t                        ids_len,
                    const typename T::HandleType* handles,
                    size_t                        handles_len,
                    std::vector<T>&&              initial_infos,
                    void (CommonObjectInfoTable::*AddFunc)(T&&))
    {
        handle_mapping::AddHandleArray(
            parent_id, ids, ids_len, handles, handles_len, std::move(initial_infos), object_info_table_, AddFunc);
    }

    template <typename T>
    void AddHandles(format::HandleId              parent_id,
                    const format::HandleId*       ids,
                    size_t                        ids_len,
                    const typename T::HandleType* handles,
                    size_t                        handles_len,
                    void (CommonObjectInfoTable::*AddFunc)(T&&))
    {
        handle_mapping::AddHandleArray(parent_id, ids, ids_len, handles, handles_len, object_info_table_, AddFunc);
    }

    template <typename T>
    void AddHandlesAsync(format::HandleId        parent_id,
                         const format::HandleId* ids,
                         size_t                  ids_len,
                         std::vector<T>&&        initial_infos,
                         void (CommonObjectInfoTable::*AddFunc)(T&&),
                         std::function<handle_create_result_t<typename T::HandleType>()> create_function)
    {
        if (create_function)
        {
            std::shared_future<handle_create_result_t<typename T::HandleType>> result_future =
                background_queue_.post(std::move(create_function));

            // poll in case there are no worker-threads
            background_queue_.poll();

            handle_mapping::AddHandleArrayAsync(parent_id,
                                                ids,
                                                ids_len,
                                                object_info_table_,
                                                std::move(initial_infos),
                                                AddFunc,
                                                std::move(result_future));
        }
    }

    //! track arbitrary handles that are currently used by asynchronous operations
    uint64_t TrackAsyncHandles(const std::unordered_set<format::HandleId>& async_handles,
                               const std::function<void()>&                sync_fn);

    //! Clear handle references for the given async task, and invoke deferred post-build
    //! callbacks once all referencing tasks have finished.
    void ClearAsyncHandles(uint64_t async_task_id, const std::unordered_set<format::HandleId>& async_handles);

    //! schedules deletion of already tracked handles
    //! synchronizes all active async tasks referencing the handle and invokes the destroy function
    void DestroyAsyncHandle(format::HandleId handle, std::function<void()> destroy_fn);

    //! return true if this handle is currently being tracked (was passed to 'TrackAsyncHandles' earlier)
    bool IsUsedByAsyncTask(format::HandleId handle) const;

    //! returns true if asynchronous operations should be used at all
    bool UseAsyncOperations() { return options_.num_pipeline_creation_jobs != 0; }

    //! returns a thread-safe queue, that is polled on the main-thread, at the beginning of a new block
    util::ThreadPool& MainThreadQueue() { return main_thread_queue_; }

    template <typename S, typename T>
    void AddPoolHandles(format::HandleId              parent_id,
                        format::HandleId              pool_id,
                        const format::HandleId*       ids,
                        size_t                        ids_len,
                        const typename T::HandleType* handles,
                        size_t                        handles_len,
                        std::vector<T>&&              initial_infos,
                        S* (CommonObjectInfoTable::*GetPoolInfoFunc)(format::HandleId),
                        void (CommonObjectInfoTable::*AddFunc)(T&&))
    {
        handle_mapping::AddHandleArray(parent_id,
                                       pool_id,
                                       ids,
                                       ids_len,
                                       handles,
                                       handles_len,
                                       std::move(initial_infos),
                                       object_info_table_,
                                       GetPoolInfoFunc,
                                       AddFunc);
    }

    template <typename S, typename T>
    void AddPoolHandles(format::HandleId              parent_id,
                        format::HandleId              pool_id,
                        const format::HandleId*       ids,
                        size_t                        ids_len,
                        const typename T::HandleType* handles,
                        size_t                        handles_len,
                        S* (CommonObjectInfoTable::*GetPoolInfoFunc)(format::HandleId),
                        void (CommonObjectInfoTable::*AddFunc)(T&&))
    {
        handle_mapping::AddHandleArray(
            parent_id, pool_id, ids, ids_len, handles, handles_len, object_info_table_, GetPoolInfoFunc, AddFunc);
    }

    void RemoveHandle(format::HandleId id, void (CommonObjectInfoTable::*RemoveFunc)(format::HandleId))
    {
        handle_mapping::RemoveHandle(id, object_info_table_, RemoveFunc);
    }

    template <typename T>
    void RemovePoolHandle(format::HandleId id,
                          T* (CommonObjectInfoTable::*GetPoolInfoFunc)(format::HandleId),
                          void (CommonObjectInfoTable::*RemovePoolFunc)(format::HandleId),
                          void (CommonObjectInfoTable::*RemoveObjectFunc)(format::HandleId))
    {
        handle_mapping::RemovePoolHandle(id, object_info_table_, GetPoolInfoFunc, RemovePoolFunc, RemoveObjectFunc);
    }

    template <typename S, typename T>
    void RemovePoolHandles(format::HandleId                                    pool_id,
                           const HandlePointerDecoder<typename T::HandleType>* handles_pointer,
                           size_t                                              handles_len,
                           S* (CommonObjectInfoTable::*GetPoolInfoFunc)(format::HandleId),
                           void (CommonObjectInfoTable::*RemoveFunc)(format::HandleId))
    {
        // This parameter is only referenced by debug builds.
        GFXRECON_UNREFERENCED_PARAMETER(handles_len);

        // The handle and ID array sizes are expected to be the same for mapping operations.
        GFXRECON_ASSERT(handles_len == handles_pointer->GetLength());
        handle_mapping::RemoveHandleArray<S, T>(
            pool_id, handles_pointer, object_info_table_, GetPoolInfoFunc, RemoveFunc);
    }

    template <typename HandleInfoT>
    void SetOutputArrayCount(format::HandleId handle_id,
                             uint32_t         index,
                             size_t           count,
                             HandleInfoT* (CommonObjectInfoTable::*HandleInfoFunc)(format::HandleId))
    {
        HandleInfoT* info = (object_info_table_->*HandleInfoFunc)(handle_id);
        if (info != nullptr)
        {
            info->array_counts[index] = static_cast<size_t>(count);
        }
    }

    template <typename CountT, typename HandleInfoT, typename ArrayT>
    CountT GetOutputArrayCount(const char*                   func_name,
                               VkResult                      original_result,
                               format::HandleId              handle_id,
                               uint32_t                      index,
                               const PointerDecoder<CountT>* original_count,
                               const ArrayT*                 original_array,
                               const HandleInfoT* (CommonObjectInfoTable::*HandleInfoFunc)(format::HandleId) const)
    {
        assert((original_count != nullptr) && (original_array != nullptr));

        CountT replay_count = 0;

        if (!original_count->IsNull() && !original_array->IsNull())
        {
            // When the array parameter is not null, start with array count set equal to the capture count and then
            // adjust if the replay count is different.
            replay_count = (*original_count->GetPointer());

            // Only adjust the replay array count if the call succeeded on capture so that errors generated at capture,
            // such as VK_INCOMPLETE, continue to be generated at replay.
            if (original_result == VK_SUCCESS)
            {
                const HandleInfoT* info = (object_info_table_->*HandleInfoFunc)(handle_id);
                if (info != nullptr)
                {
                    auto entry = info->array_counts.find(index);
                    if ((entry != info->array_counts.end()) && (entry->second != replay_count))
                    {
                        GFXRECON_LOG_INFO("Replay adjusted the %s array count: capture count = %" PRIuPTR
                                          ", replay count = %" PRIuPTR,
                                          func_name,
                                          static_cast<size_t>(replay_count),
                                          entry->second);
                        replay_count = static_cast<CountT>(entry->second);
                    }
                }
            }
        }

        return replay_count;
    }

    //
    // Replay function overrides provided to the replay consumer code generator with replay_overrides.json
    //

    VkResult OverrideCreateInstance(VkResult                                                   original_result,
                                    const StructPointerDecoder<Decoded_VkInstanceCreateInfo>*  pCreateInfo,
                                    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                    HandlePointerDecoder<VkInstance>*                          pInstance);

    void OverrideDestroyInstance(PFN_vkDestroyInstance                                      func,
                                 const VulkanInstanceInfo*                                  instance_info,
                                 const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideCreateDevice(VkResult                                                   original_result,
                                  VulkanPhysicalDeviceInfo*                                  physical_device_info,
                                  const StructPointerDecoder<Decoded_VkDeviceCreateInfo>*    pCreateInfo,
                                  const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                  HandlePointerDecoder<VkDevice>*                            pDevice);

    void OverrideDestroyDevice(PFN_vkDestroyDevice                                        func,
                               const VulkanDeviceInfo*                                    device_info,
                               const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideEnumeratePhysicalDevices(PFN_vkEnumeratePhysicalDevices          func,
                                              VkResult                                original_result,
                                              VulkanInstanceInfo*                     instance_info,
                                              PointerDecoder<uint32_t>*               pPhysicalDeviceCount,
                                              HandlePointerDecoder<VkPhysicalDevice>* pPhysicalDevices);

    VkResult OverrideEnumeratePhysicalDeviceGroups(
        PFN_vkEnumeratePhysicalDeviceGroups                            func,
        VkResult                                                       original_result,
        VulkanInstanceInfo*                                            instance_info,
        PointerDecoder<uint32_t>*                                      pPhysicalDeviceGroupCount,
        StructPointerDecoder<Decoded_VkPhysicalDeviceGroupProperties>* pPhysicalDeviceGroupProperties);

    void OverrideGetPhysicalDeviceProperties(PFN_vkGetPhysicalDeviceProperties func,
                                             VulkanPhysicalDeviceInfo*         physical_device_info,
                                             StructPointerDecoder<Decoded_VkPhysicalDeviceProperties>* pProperties);

    void OverrideGetPhysicalDeviceProperties2(PFN_vkGetPhysicalDeviceProperties2 func,
                                              VulkanPhysicalDeviceInfo*          physical_device_info,
                                              StructPointerDecoder<Decoded_VkPhysicalDeviceProperties2>* pProperties);

    void OverrideGetPhysicalDeviceMemoryProperties(
        PFN_vkGetPhysicalDeviceMemoryProperties                         func,
        VulkanPhysicalDeviceInfo*                                       physical_device_info,
        StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties>* pMemoryProperties);

    void OverrideGetPhysicalDeviceMemoryProperties2(
        PFN_vkGetPhysicalDeviceMemoryProperties2                         func,
        VulkanPhysicalDeviceInfo*                                        physical_device_info,
        StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties2>* pMemoryProperties);

    VkResult OverrideGetPhysicalDeviceSurfaceCapabilitiesKHR(
        PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR           func,
        VkResult                                                original_result,
        VulkanPhysicalDeviceInfo*                               physical_device_info,
        VulkanSurfaceKHRInfo*                                   surface_info,
        StructPointerDecoder<Decoded_VkSurfaceCapabilitiesKHR>* pSurfaceCapabilities);

    VkResult OverrideGetPhysicalDeviceSurfaceCapabilities2KHR(
        PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR                 func,
        VkResult                                                       original_result,
        VulkanPhysicalDeviceInfo*                                      physical_device_info,
        StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR>* pSurfaceInfo,
        StructPointerDecoder<Decoded_VkSurfaceCapabilities2KHR>*       pSurfaceCapabilities);

    VkResult OverrideGetPhysicalDeviceToolProperties(
        PFN_vkGetPhysicalDeviceToolProperties                         func,
        VkResult                                                      original_result,
        const VulkanPhysicalDeviceInfo*                               physical_device_info,
        PointerDecoder<uint32_t>*                                     pToolCount,
        StructPointerDecoder<Decoded_VkPhysicalDeviceToolProperties>* pToolProperties);

    void OverrideGetDeviceQueue(PFN_vkGetDeviceQueue           func,
                                VulkanDeviceInfo*              device_info,
                                uint32_t                       queueFamilyIndex,
                                uint32_t                       queueIndex,
                                HandlePointerDecoder<VkQueue>* pQueue);
    void OverrideGetDeviceQueue2(PFN_vkGetDeviceQueue2                             func,
                                 VulkanDeviceInfo*                                 device_info,
                                 StructPointerDecoder<Decoded_VkDeviceQueueInfo2>* pQueueInfo,
                                 HandlePointerDecoder<VkQueue>*                    pQueue);

    VkResult OverrideWaitForFences(PFN_vkWaitForFences                  func,
                                   VkResult                             original_result,
                                   const VulkanDeviceInfo*              device_info,
                                   uint32_t                             fenceCount,
                                   const HandlePointerDecoder<VkFence>* pFences,
                                   VkBool32                             waitAll,
                                   uint64_t                             timeout);

    VkResult OverrideGetFenceStatus(PFN_vkGetFenceStatus    func,
                                    VkResult                original_result,
                                    const VulkanDeviceInfo* device_info,
                                    const VulkanFenceInfo*  fence_info);

    VkResult OverrideGetEventStatus(PFN_vkGetEventStatus    func,
                                    VkResult                original_result,
                                    const VulkanDeviceInfo* device_info,
                                    const VulkanEventInfo*  event_info);

    VkResult OverrideSetEvent(PFN_vkSetEvent          func,
                              VkResult                original_result,
                              const VulkanDeviceInfo* device_info,
                              VulkanEventInfo*        event_info);

    VkResult OverrideResetEvent(PFN_vkResetEvent        func,
                                VkResult                original_result,
                                const VulkanDeviceInfo* device_info,
                                VulkanEventInfo*        event_info);

    void OverrideCmdSetEvent(PFN_vkCmdSetEvent        func,
                             VulkanCommandBufferInfo* command_buffer_info,
                             VulkanEventInfo*         event_info,
                             VkPipelineStageFlags     stageMask);

    void OverrideCmdResetEvent(PFN_vkCmdResetEvent      func,
                               VulkanCommandBufferInfo* command_buffer_info,
                               VulkanEventInfo*         event_info,
                               VkPipelineStageFlags     stageMask);

    void OverrideCmdSetEvent2(PFN_vkCmdSetEvent2                              func,
                              VulkanCommandBufferInfo*                        command_buffer_info,
                              VulkanEventInfo*                                event_info,
                              StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo);

    void OverrideCmdResetEvent2(PFN_vkCmdResetEvent2     func,
                                VulkanCommandBufferInfo* command_buffer_info,
                                VulkanEventInfo*         event_info,
                                VkPipelineStageFlags2    stageMask);

    VkResult OverrideGetQueryPoolResults(PFN_vkGetQueryPoolResults  func,
                                         VkResult                   original_result,
                                         const VulkanDeviceInfo*    device_info,
                                         const VulkanQueryPoolInfo* query_pool_info,
                                         uint32_t                   firstQuery,
                                         uint32_t                   queryCount,
                                         size_t                     dataSize,
                                         PointerDecoder<uint8_t>*   pData,
                                         VkDeviceSize               stride,
                                         VkQueryResultFlags         flags);

    void OverrideCmdEndQuery(PFN_vkCmdEndQuery        func,
                             VulkanCommandBufferInfo* command_buffer_info,
                             VulkanQueryPoolInfo*     query_pool_info,
                             uint32_t                 query);

    void OverrideCmdEndQueryIndexedEXT(PFN_vkCmdEndQueryIndexedEXT func,
                                       VulkanCommandBufferInfo*    command_buffer_info,
                                       VulkanQueryPoolInfo*        query_pool_info,
                                       uint32_t                    query,
                                       uint32_t                    index);

    void OverrideCmdWriteTimestamp(PFN_vkCmdWriteTimestamp  func,
                                   VulkanCommandBufferInfo* command_buffer_info,
                                   VkPipelineStageFlagBits  pipelineStage,
                                   VulkanQueryPoolInfo*     query_pool_info,
                                   uint32_t                 query);

    void OverrideCmdWriteTimestamp2(PFN_vkCmdWriteTimestamp2 func,
                                    VulkanCommandBufferInfo* command_buffer_info,
                                    VkPipelineStageFlags2    stage,
                                    VulkanQueryPoolInfo*     query_pool_info,
                                    uint32_t                 query);

    void OverrideCmdResetQueryPool(PFN_vkCmdResetQueryPool  func,
                                   VulkanCommandBufferInfo* command_buffer_info,
                                   VulkanQueryPoolInfo*     query_pool_info,
                                   uint32_t                 firstQuery,
                                   uint32_t                 queryCount);

    void OverrideResetQueryPool(PFN_vkResetQueryPool    func,
                                const VulkanDeviceInfo* device_info,
                                VulkanQueryPoolInfo*    query_pool_info,
                                uint32_t                firstQuery,
                                uint32_t                queryCount);

    VkResult OverrideQueueSubmit(PFN_vkQueueSubmit                           func,
                                 uint64_t                                    index,
                                 VkResult                                    original_result,
                                 const VulkanQueueInfo*                      queue_info,
                                 uint32_t                                    submitCount,
                                 StructPointerDecoder<Decoded_VkSubmitInfo>* pSubmits,
                                 const VulkanFenceInfo*                      fence_info);

    VkResult OverrideQueueSubmit2(PFN_vkQueueSubmit2                           func,
                                  uint64_t                                     index,
                                  VkResult                                     original_result,
                                  const VulkanQueueInfo*                       queue_info,
                                  uint32_t                                     submitCount,
                                  StructPointerDecoder<Decoded_VkSubmitInfo2>* pSubmits,
                                  const VulkanFenceInfo*                       fence_info);

    VkResult OverrideQueueBindSparse(PFN_vkQueueBindSparse                                 func,
                                     VkResult                                              original_result,
                                     const VulkanQueueInfo*                                queue_info,
                                     uint32_t                                              bindInfoCount,
                                     const StructPointerDecoder<Decoded_VkBindSparseInfo>* pBindInfo,
                                     const VulkanFenceInfo*                                fence_info);

    VkResult
    OverrideCreateDescriptorSetLayout(PFN_vkCreateDescriptorSetLayout                                func,
                                      VkResult                                                       original_result,
                                      const VulkanDeviceInfo*                                        device_info,
                                      StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo>* pCreateInfo,
                                      StructPointerDecoder<Decoded_VkAllocationCallbacks>*           pAllocator,
                                      HandlePointerDecoder<VkDescriptorSetLayout>*                   pSetLayout);

    VkResult OverrideCreateDescriptorPool(PFN_vkCreateDescriptorPool func,
                                          VkResult                   original_result,
                                          const VulkanDeviceInfo*    device_info,
                                          const StructPointerDecoder<Decoded_VkDescriptorPoolCreateInfo>* pCreateInfo,
                                          const StructPointerDecoder<Decoded_VkAllocationCallbacks>*      pAllocator,
                                          HandlePointerDecoder<VkDescriptorPool>* pDescriptorPool);

    void OverrideDestroyDescriptorPool(PFN_vkDestroyDescriptorPool                                func,
                                       const VulkanDeviceInfo*                                    device_info,
                                       VulkanDescriptorPoolInfo*                                  descriptor_pool_info,
                                       const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult
    OverrideAllocateDescriptorSets(PFN_vkAllocateDescriptorSets                                     func,
                                   VkResult                                                         original_result,
                                   const VulkanDeviceInfo*                                          device_info,
                                   const StructPointerDecoder<Decoded_VkDescriptorSetAllocateInfo>* pAllocateInfo,
                                   HandlePointerDecoder<VkDescriptorSet>*                           pDescriptorSets);

    VkResult OverrideCreatePipelineLayout(PFN_vkCreatePipelineLayout                                func,
                                          VkResult                                                  original_result,
                                          const VulkanDeviceInfo*                                   device_info,
                                          StructPointerDecoder<Decoded_VkPipelineLayoutCreateInfo>* pCreateInfo,
                                          StructPointerDecoder<Decoded_VkAllocationCallbacks>*      pAllocator,
                                          HandlePointerDecoder<VkPipelineLayout>*                   pPipelineLayout);

    void OverrideCmdBindDescriptorSets(PFN_vkCmdBindDescriptorSets            func,
                                       VulkanCommandBufferInfo*               in_commandBuffer,
                                       VkPipelineBindPoint                    pipelineBindPoint,
                                       VulkanPipelineLayoutInfo*              in_layout,
                                       uint32_t                               firstSet,
                                       uint32_t                               descriptorSetCount,
                                       HandlePointerDecoder<VkDescriptorSet>* pDescriptorSets,
                                       uint32_t                               dynamicOffsetCount,
                                       PointerDecoder<uint32_t>*              pDynamicOffsets);

    void
    OverrideCmdBindDescriptorSets2(PFN_vkCmdBindDescriptorSets2                            func,
                                   VulkanCommandBufferInfo*                                in_commandBuffer,
                                   StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo>* pBindDescriptorSetsInfo);

    void OverrideCmdExecuteCommands(PFN_vkCmdExecuteCommands               func,
                                    VulkanCommandBufferInfo*               in_commandBuffer,
                                    uint32_t                               commandBufferCount,
                                    HandlePointerDecoder<VkCommandBuffer>* pCommandBuffers);

    VkResult
    OverrideAllocateCommandBuffers(PFN_vkAllocateCommandBuffers                                     func,
                                   VkResult                                                         original_result,
                                   const VulkanDeviceInfo*                                          device_info,
                                   const StructPointerDecoder<Decoded_VkCommandBufferAllocateInfo>* pAllocateInfo,
                                   HandlePointerDecoder<VkCommandBuffer>*                           pCommandBuffers);

    void OverrideFreeCommandBuffers(PFN_vkFreeCommandBuffers               func,
                                    const VulkanDeviceInfo*                device_info,
                                    VulkanCommandPoolInfo*                 command_pool_info,
                                    uint32_t                               command_buffer_count,
                                    HandlePointerDecoder<VkCommandBuffer>* pCommandBuffers);

    VkResult OverrideAllocateMemory(PFN_vkAllocateMemory                                       func,
                                    VkResult                                                   original_result,
                                    const VulkanDeviceInfo*                                    device_info,
                                    const StructPointerDecoder<Decoded_VkMemoryAllocateInfo>*  pAllocateInfo,
                                    const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                    HandlePointerDecoder<VkDeviceMemory>*                      pMemory);

    VkResult OverrideMapMemory(PFN_vkMapMemory         func,
                               VkResult                original_result,
                               const VulkanDeviceInfo* device_info,
                               VulkanDeviceMemoryInfo* memory_info,
                               VkDeviceSize            offset,
                               VkDeviceSize            size,
                               VkMemoryMapFlags        flags,
                               void**                  ppData);

    void OverrideUnmapMemory(PFN_vkUnmapMemory       func,
                             const VulkanDeviceInfo* device_info,
                             VulkanDeviceMemoryInfo* memory_info);

    VkResult OverrideFlushMappedMemoryRanges(PFN_vkFlushMappedMemoryRanges                            func,
                                             VkResult                                                 original_result,
                                             const VulkanDeviceInfo*                                  device_info,
                                             uint32_t                                                 memoryRangeCount,
                                             const StructPointerDecoder<Decoded_VkMappedMemoryRange>* pMemoryRanges);

    VkResult
    OverrideInvalidateMappedMemoryRanges(PFN_vkInvalidateMappedMemoryRanges                       func,
                                         VkResult                                                 original_result,
                                         const VulkanDeviceInfo*                                  device_info,
                                         uint32_t                                                 memoryRangeCount,
                                         const StructPointerDecoder<Decoded_VkMappedMemoryRange>* pMemoryRanges);

    void OverrideFreeMemory(PFN_vkFreeMemory                                           func,
                            const VulkanDeviceInfo*                                    device_info,
                            VulkanDeviceMemoryInfo*                                    memory_info,
                            const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideBindBufferMemory(PFN_vkBindBufferMemory  func,
                                      VkResult                original_result,
                                      const VulkanDeviceInfo* device_info,
                                      VulkanBufferInfo*       buffer_info,
                                      VulkanDeviceMemoryInfo* memory_info,
                                      VkDeviceSize            memoryOffset);

    VkResult OverrideBindBufferMemory2(PFN_vkBindBufferMemory2                                     func,
                                       VkResult                                                    original_result,
                                       const VulkanDeviceInfo*                                     device_info,
                                       uint32_t                                                    bindInfoCount,
                                       const StructPointerDecoder<Decoded_VkBindBufferMemoryInfo>* pBindInfos);

    VkResult OverrideBindImageMemory(PFN_vkBindImageMemory   func,
                                     VkResult                original_result,
                                     const VulkanDeviceInfo* device_info,
                                     VulkanImageInfo*        image_info,
                                     VulkanDeviceMemoryInfo* memory_info,
                                     VkDeviceSize            memoryOffset);

    VkResult OverrideBindImageMemory2(PFN_vkBindImageMemory2                                     func,
                                      VkResult                                                   original_result,
                                      const VulkanDeviceInfo*                                    device_info,
                                      uint32_t                                                   bindInfoCount,
                                      const StructPointerDecoder<Decoded_VkBindImageMemoryInfo>* pBindInfos);

    VkResult OverrideBindVideoSessionMemoryKHR(
        PFN_vkBindVideoSessionMemoryKHR                                func,
        VkResult                                                       original_result,
        const VulkanDeviceInfo*                                        device_info,
        VulkanVideoSessionKHRInfo*                                     video_session_info,
        uint32_t                                                       bindSessionMemoryInfoCount,
        StructPointerDecoder<Decoded_VkBindVideoSessionMemoryInfoKHR>* pBindSessionMemoryInfos);

    VkResult OverrideBindDataGraphPipelineSessionMemoryARM(
        PFN_vkBindDataGraphPipelineSessionMemoryARM                                func,
        VkResult                                                                   returnValue,
        const VulkanDeviceInfo*                                                    device_info,
        uint32_t                                                                   bindInfoCount,
        StructPointerDecoder<Decoded_VkBindDataGraphPipelineSessionMemoryInfoARM>* pBindInfos);

    VkResult OverrideCreateBuffer(PFN_vkCreateBuffer                                         func,
                                  VkResult                                                   original_result,
                                  VulkanDeviceInfo*                                          device_info,
                                  const StructPointerDecoder<Decoded_VkBufferCreateInfo>*    pCreateInfo,
                                  const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                  HandlePointerDecoder<VkBuffer>*                            pBuffer);

    VkResult OverrideCreateBufferView(PFN_vkCreateBufferView                                      func,
                                      VkResult                                                    original_result,
                                      const VulkanDeviceInfo*                                     device_info,
                                      const StructPointerDecoder<Decoded_VkBufferViewCreateInfo>* pCreateInfo,
                                      const StructPointerDecoder<Decoded_VkAllocationCallbacks>*  pAllocator,
                                      HandlePointerDecoder<VkBufferView>*                         pBufferView);

    void OverrideDestroyBuffer(PFN_vkDestroyBuffer                                        func,
                               const VulkanDeviceInfo*                                    device_info,
                               VulkanBufferInfo*                                          buffer_info,
                               const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideCreateImage(PFN_vkCreateImage                                          func,
                                 VkResult                                                   original_result,
                                 VulkanDeviceInfo*                                          device_info,
                                 const StructPointerDecoder<Decoded_VkImageCreateInfo>*     pCreateInfo,
                                 const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                 HandlePointerDecoder<VkImage>*                             pImage);

    void OverrideDestroyImage(PFN_vkDestroyImage                                         func,
                              const VulkanDeviceInfo*                                    device_info,
                              VulkanImageInfo*                                           image_info,
                              const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideCreateVideoSessionKHR(PFN_vkCreateVideoSessionKHR func,
                                           VkResult                    original_result,
                                           const VulkanDeviceInfo*     device_info,
                                           const StructPointerDecoder<Decoded_VkVideoSessionCreateInfoKHR>* pCreateInfo,
                                           const StructPointerDecoder<Decoded_VkAllocationCallbacks>*       pAllocator,
                                           HandlePointerDecoder<VkVideoSessionKHR>* pVideoSession);

    void OverrideDestroyVideoSessionKHR(PFN_vkDestroyVideoSessionKHR                               func,
                                        const VulkanDeviceInfo*                                    device_info,
                                        VulkanVideoSessionKHRInfo*                                 video_session_info,
                                        const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    void OverrideGetBufferMemoryRequirements(PFN_vkGetBufferMemoryRequirements                   func,
                                             const VulkanDeviceInfo*                             device_info,
                                             const VulkanBufferInfo*                             buffer_info,
                                             StructPointerDecoder<Decoded_VkMemoryRequirements>* pMemoryRequirements);

    void OverrideGetBufferMemoryRequirements2(PFN_vkGetBufferMemoryRequirements2 func,
                                              const VulkanDeviceInfo*            device_info,
                                              StructPointerDecoder<Decoded_VkBufferMemoryRequirementsInfo2>* pInfo,
                                              StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements);

    void OverrideGetImageSubresourceLayout(PFN_vkGetImageSubresourceLayout                         func,
                                           const VulkanDeviceInfo*                                 device_info,
                                           const VulkanImageInfo*                                  image_info,
                                           const StructPointerDecoder<Decoded_VkImageSubresource>* pSubresource,
                                           StructPointerDecoder<Decoded_VkSubresourceLayout>*      pLayout);

    void OverrideGetImageMemoryRequirements(PFN_vkGetImageMemoryRequirements                    func,
                                            const VulkanDeviceInfo*                             device_info,
                                            const VulkanImageInfo*                              image_info,
                                            StructPointerDecoder<Decoded_VkMemoryRequirements>* pMemoryRequirements);

    void OverrideGetImageMemoryRequirements2(PFN_vkGetImageMemoryRequirements2                             func,
                                             const VulkanDeviceInfo*                                       device_info,
                                             StructPointerDecoder<Decoded_VkImageMemoryRequirementsInfo2>* pInfo,
                                             StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements);

    VkResult OverrideGetVideoSessionMemoryRequirementsKHR(
        PFN_vkGetVideoSessionMemoryRequirementsKHR                         func,
        VkResult                                                           original_result,
        const VulkanDeviceInfo*                                            device_info,
        const VulkanVideoSessionKHRInfo*                                   video_session_info,
        PointerDecoder<uint32_t>*                                          pMemoryRequirementsCount,
        StructPointerDecoder<Decoded_VkVideoSessionMemoryRequirementsKHR>* pMemoryRequirements);

    VkResult OverrideCreateRenderPass(PFN_vkCreateRenderPass                                      func,
                                      VkResult                                                    original_result,
                                      const VulkanDeviceInfo*                                     device_info,
                                      const StructPointerDecoder<Decoded_VkRenderPassCreateInfo>* pCreateInfo,
                                      const StructPointerDecoder<Decoded_VkAllocationCallbacks>*  pAllocator,
                                      HandlePointerDecoder<VkRenderPass>*                         pRenderPass);

    VkResult OverrideCreateRenderPass2(PFN_vkCreateRenderPass2                                      func,
                                       VkResult                                                     original_result,
                                       const VulkanDeviceInfo*                                      device_info,
                                       const StructPointerDecoder<Decoded_VkRenderPassCreateInfo2>* pCreateInfo,
                                       const StructPointerDecoder<Decoded_VkAllocationCallbacks>*   pAllocator,
                                       HandlePointerDecoder<VkRenderPass>*                          pRenderPass);

    void OverrideCmdPipelineBarrier(PFN_vkCmdPipelineBarrier                                   func,
                                    VulkanCommandBufferInfo*                                   command_buffer_info,
                                    VkPipelineStageFlags                                       srcStageMask,
                                    VkPipelineStageFlags                                       dstStageMask,
                                    VkDependencyFlags                                          dependencyFlags,
                                    uint32_t                                                   memoryBarrierCount,
                                    const StructPointerDecoder<Decoded_VkMemoryBarrier>*       pMemoryBarriers,
                                    uint32_t                                                   bufferMemoryBarrierCount,
                                    const StructPointerDecoder<Decoded_VkBufferMemoryBarrier>* pBufferMemoryBarriers,
                                    uint32_t                                                   imageMemoryBarrierCount,
                                    const StructPointerDecoder<Decoded_VkImageMemoryBarrier>*  pImageMemoryBarriers);

    void OverrideCmdPipelineBarrier2(PFN_vkCmdPipelineBarrier2                       func,
                                     VulkanCommandBufferInfo*                        command_buffer_info,
                                     StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo);

    void OverrideCmdPipelineBarrier2KHR(PFN_vkCmdPipelineBarrier2                       func,
                                        VulkanCommandBufferInfo*                        command_buffer_info,
                                        StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfo);

    void OverrideCmdWaitEvents(PFN_vkCmdWaitEvents                                        func,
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
                               const StructPointerDecoder<Decoded_VkImageMemoryBarrier>*  pImageMemoryBarriers);

    void OverrideCmdWaitEvents2(PFN_vkCmdWaitEvents2                                  func,
                                VulkanCommandBufferInfo*                              command_buffer_info,
                                uint32_t                                              eventCount,
                                HandlePointerDecoder<VkEvent>*                        pEvents,
                                const StructPointerDecoder<Decoded_VkDependencyInfo>* pDependencyInfos);

    VkResult OverrideCreateDescriptorUpdateTemplate(
        PFN_vkCreateDescriptorUpdateTemplate                                      func,
        VkResult                                                                  original_result,
        const VulkanDeviceInfo*                                                   device_info,
        const StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateCreateInfo>* pCreateInfo,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*                pAllocator,
        HandlePointerDecoder<VkDescriptorUpdateTemplate>*                         pDescriptorUpdateTemplate);

    void
    OverrideDestroyDescriptorUpdateTemplate(PFN_vkDestroyDescriptorUpdateTemplate     func,
                                            const VulkanDeviceInfo*                   device_info,
                                            const VulkanDescriptorUpdateTemplateInfo* descriptor_update_template_info,
                                            const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideCreateShaderModule(PFN_vkCreateShaderModule                                      func,
                                        VkResult                                                      original_result,
                                        const VulkanDeviceInfo*                                       device_info,
                                        const StructPointerDecoder<Decoded_VkShaderModuleCreateInfo>* pCreateInfo,
                                        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*    pAllocator,
                                        HandlePointerDecoder<VkShaderModule>*                         pShaderModule);

    VkResult OverrideGetPipelineCacheData(PFN_vkGetPipelineCacheData func,
                                          VkResult                   original_result,
                                          const VulkanDeviceInfo*    device_info,
                                          VulkanPipelineCacheInfo*   pipeline_cache_info,
                                          PointerDecoder<size_t>*    pDataSize,
                                          PointerDecoder<uint8_t>*   pData);

    VkResult OverrideCreatePipelineCache(PFN_vkCreatePipelineCache                                      func,
                                         VkResult                                                       original_result,
                                         const VulkanDeviceInfo*                                        device_info,
                                         const StructPointerDecoder<Decoded_VkPipelineCacheCreateInfo>* pCreateInfo,
                                         const StructPointerDecoder<Decoded_VkAllocationCallbacks>*     pAllocator,
                                         HandlePointerDecoder<VkPipelineCache>*                         pPipelineCache);

    void OverrideDestroyPipelineCache(PFN_vkDestroyPipelineCache                                 func,
                                      const VulkanDeviceInfo*                                    device_info,
                                      const VulkanPipelineCacheInfo*                             pipeline_cache_info,
                                      const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideResetDescriptorPool(PFN_vkResetDescriptorPool  func,
                                         VkResult                   original_result,
                                         const VulkanDeviceInfo*    device_info,
                                         VulkanDescriptorPoolInfo*  pool_info,
                                         VkDescriptorPoolResetFlags flags);

    VkResult OverrideCreateDebugReportCallbackEXT(
        PFN_vkCreateDebugReportCallbackEXT                                      func,
        VkResult                                                                original_result,
        const VulkanInstanceInfo*                                               instance_info,
        const StructPointerDecoder<Decoded_VkDebugReportCallbackCreateInfoEXT>* pCreateInfo,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*              pAllocator,
        HandlePointerDecoder<VkDebugReportCallbackEXT>*                         pCallback);

    VkResult OverrideCreateDebugUtilsMessengerEXT(
        PFN_vkCreateDebugUtilsMessengerEXT                                      func,
        VkResult                                                                original_result,
        const VulkanInstanceInfo*                                               instance_info,
        const StructPointerDecoder<Decoded_VkDebugUtilsMessengerCreateInfoEXT>* pCreateInfo,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*              pAllocator,
        HandlePointerDecoder<VkDebugUtilsMessengerEXT>*                         pMessenger);

    uintptr_t GetObjectAllocatorData(VkObjectType object_type, format::HandleId handle_id);

    VkResult OverrideSetDebugUtilsObjectNameEXT(PFN_vkSetDebugUtilsObjectNameEXT func,
                                                VkResult                         original_result,
                                                const VulkanDeviceInfo*          device_info,
                                                StructPointerDecoder<Decoded_VkDebugUtilsObjectNameInfoEXT>* name_info);

    VkResult OverrideSetDebugUtilsObjectTagEXT(PFN_vkSetDebugUtilsObjectTagEXT func,
                                               VkResult                        original_result,
                                               const VulkanDeviceInfo*         device_info,
                                               StructPointerDecoder<Decoded_VkDebugUtilsObjectTagInfoEXT>* tag_info);

    void OverrideGetPhysicalDeviceQueueFamilyProperties(
        PFN_vkGetPhysicalDeviceQueueFamilyProperties           func,
        decode::VulkanPhysicalDeviceInfo*                      physical_device_info,
        PointerDecoder<uint32_t>*                              pQueueFamilyPropertyCount,
        StructPointerDecoder<Decoded_VkQueueFamilyProperties>* pQueueFamilyProperties);

    void OverrideGetPhysicalDeviceQueueFamilyProperties2(
        PFN_vkGetPhysicalDeviceQueueFamilyProperties2           func,
        decode::VulkanPhysicalDeviceInfo*                       physical_device_info,
        PointerDecoder<uint32_t>*                               pQueueFamilyPropertyCount,
        StructPointerDecoder<Decoded_VkQueueFamilyProperties2>* pQueueFamilyProperties);

    VkResult
    OverrideGetPhysicalDeviceSurfaceFormatsKHR(PFN_vkGetPhysicalDeviceSurfaceFormatsKHR          func,
                                               VkResult                                          original_result,
                                               decode::VulkanPhysicalDeviceInfo*                 physical_device_info,
                                               decode::VulkanSurfaceKHRInfo*                     surface_info,
                                               PointerDecoder<uint32_t>*                         pSurfaceFormatCount,
                                               StructPointerDecoder<Decoded_VkSurfaceFormatKHR>* pSurfaceFormats);

    VkResult OverrideGetPhysicalDeviceSurfaceFormats2KHR(
        PFN_vkGetPhysicalDeviceSurfaceFormats2KHR                      func,
        VkResult                                                       original_result,
        decode::VulkanPhysicalDeviceInfo*                              physical_device_info,
        StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR>* surface_info,
        PointerDecoder<uint32_t>*                                      pSurfaceFormatCount,
        StructPointerDecoder<Decoded_VkSurfaceFormat2KHR>*             pSurfaceFormats);

    VkResult OverrideCreateSwapchainKHR(PFN_vkCreateSwapchainKHR                                      func,
                                        VkResult                                                      original_result,
                                        VulkanDeviceInfo*                                             device_info,
                                        const StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR>* pCreateInfo,
                                        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*    pAllocator,
                                        HandlePointerDecoder<VkSwapchainKHR>*                         pSwapchain);

    VkResult
    OverrideCreateSharedSwapchainsKHR(PFN_vkCreateSharedSwapchainsKHR                               func,
                                      VkResult                                                      original_result,
                                      VulkanDeviceInfo*                                             device_info,
                                      uint32_t                                                      swapchainCount,
                                      const StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR>* pCreateInfos,
                                      const StructPointerDecoder<Decoded_VkAllocationCallbacks>*    pAllocator,
                                      HandlePointerDecoder<VkSwapchainKHR>*                         pSwapchains);

    void OverrideDestroySwapchainKHR(PFN_vkDestroySwapchainKHR                                  func,
                                     VulkanDeviceInfo*                                          device_info,
                                     VulkanSwapchainKHRInfo*                                    swapchain_info,
                                     const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideGetSwapchainImagesKHR(PFN_vkGetSwapchainImagesKHR    func,
                                           VkResult                       original_result,
                                           const VulkanDeviceInfo*        device_info,
                                           VulkanSwapchainKHRInfo*        swapchain_info,
                                           PointerDecoder<uint32_t>*      pSwapchainImageCount,
                                           HandlePointerDecoder<VkImage>* pSwapchainImages);

    VkResult OverrideAcquireNextImageKHR(PFN_vkAcquireNextImageKHR func,
                                         VkResult                  original_result,
                                         const VulkanDeviceInfo*   device_info,
                                         VulkanSwapchainKHRInfo*   swapchain_info,
                                         uint64_t                  timeout,
                                         VulkanSemaphoreInfo*      semaphore_info,
                                         VulkanFenceInfo*          fence_info,
                                         PointerDecoder<uint32_t>* pImageIndex);

    VkResult OverrideAcquireNextImage2KHR(PFN_vkAcquireNextImage2KHR func,
                                          VkResult                   original_result,
                                          const VulkanDeviceInfo*    device_info,
                                          const StructPointerDecoder<Decoded_VkAcquireNextImageInfoKHR>* pAcquireInfo,
                                          PointerDecoder<uint32_t>*                                      pImageIndex);

    VkResult OverrideQueuePresentKHR(PFN_vkQueuePresentKHR                                 func,
                                     VkResult                                              original_result,
                                     const VulkanQueueInfo*                                queue_info,
                                     const StructPointerDecoder<Decoded_VkPresentInfoKHR>* pPresentInfo);

    VkResult OverrideCreateSemaphore(PFN_vkCreateSemaphore                                      func,
                                     VkResult                                                   original_result,
                                     const VulkanDeviceInfo*                                    device_info,
                                     const StructPointerDecoder<Decoded_VkSemaphoreCreateInfo>* pCreateInfo,
                                     const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                     HandlePointerDecoder<VkSemaphore>*                         pSemaphore);

    VkResult OverrideImportSemaphoreFdKHR(
        PFN_vkImportSemaphoreFdKHR                                      func,
        VkResult                                                        original_result,
        const VulkanDeviceInfo*                                         device_info,
        const StructPointerDecoder<Decoded_VkImportSemaphoreFdInfoKHR>* pImportSemaphoreFdInfo);

    VkResult OverrideGetSemaphoreFdKHR(PFN_vkGetSemaphoreFdKHR                                      func,
                                       VkResult                                                     original_result,
                                       const VulkanDeviceInfo*                                      device_info,
                                       const StructPointerDecoder<Decoded_VkSemaphoreGetFdInfoKHR>* pGetFdInfo,
                                       const PointerDecoder<int>*                                   pFd);

    VkResult OverrideImportSemaphoreWin32HandleKHR(
        PFN_vkImportSemaphoreWin32HandleKHR                                      func,
        VkResult                                                                 original_result,
        const VulkanDeviceInfo*                                                  device_info,
        const StructPointerDecoder<Decoded_VkImportSemaphoreWin32HandleInfoKHR>* pImportSemaphoreWin32HandleInfo);

    VkResult OverrideGetSemaphoreWin32HandleKHR(
        PFN_vkGetSemaphoreWin32HandleKHR                                      func,
        VkResult                                                              original_result,
        const VulkanDeviceInfo*                                               device_info,
        const StructPointerDecoder<Decoded_VkSemaphoreGetWin32HandleInfoKHR>* pGetWin32HandleInfo,
        const PointerDecoder<uint64_t, void*>*                                pHandle);

    VkResult OverrideGetRandROutputDisplayEXT(PFN_vkGetRandROutputDisplayEXT      func,
                                              VkResult                            original_result,
                                              const VulkanPhysicalDeviceInfo*     physicalDevice,
                                              Display*                            dpy,
                                              RROutput                            rrOutput,
                                              HandlePointerDecoder<VkDisplayKHR>* pDisplay);

    // Window/Surface related overrides, which can transform the window/surface type from the platform
    // specific type found in the trace file to the platform specific type used for replay.
    VkResult
    OverrideCreateAndroidSurfaceKHR(PFN_vkCreateAndroidSurfaceKHR                                      func,
                                    VkResult                                                           original_result,
                                    VulkanInstanceInfo*                                                instance_info,
                                    const StructPointerDecoder<Decoded_VkAndroidSurfaceCreateInfoKHR>* pCreateInfo,
                                    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*         pAllocator,
                                    HandlePointerDecoder<VkSurfaceKHR>*                                pSurface);

    VkResult OverrideCreateWin32SurfaceKHR(PFN_vkCreateWin32SurfaceKHR func,
                                           VkResult                    original_result,
                                           VulkanInstanceInfo*         instance_info,
                                           const StructPointerDecoder<Decoded_VkWin32SurfaceCreateInfoKHR>* pCreateInfo,
                                           const StructPointerDecoder<Decoded_VkAllocationCallbacks>*       pAllocator,
                                           HandlePointerDecoder<VkSurfaceKHR>*                              pSurface);

    VkBool32
    OverrideGetPhysicalDeviceWin32PresentationSupportKHR(PFN_vkGetPhysicalDeviceWin32PresentationSupportKHR func,
                                                         const VulkanPhysicalDeviceInfo* physical_device_info,
                                                         uint32_t                        queueFamilyIndex);

    VkResult OverrideCreateXcbSurfaceKHR(PFN_vkCreateXcbSurfaceKHR                                      func,
                                         VkResult                                                       original_result,
                                         VulkanInstanceInfo*                                            instance_info,
                                         const StructPointerDecoder<Decoded_VkXcbSurfaceCreateInfoKHR>* pCreateInfo,
                                         const StructPointerDecoder<Decoded_VkAllocationCallbacks>*     pAllocator,
                                         HandlePointerDecoder<VkSurfaceKHR>*                            pSurface);

    VkBool32 OverrideGetPhysicalDeviceXcbPresentationSupportKHR(PFN_vkGetPhysicalDeviceXcbPresentationSupportKHR func,
                                                                const VulkanPhysicalDeviceInfo* physical_device_info,
                                                                uint32_t                        queueFamilyIndex,
                                                                xcb_connection_t*               connection,
                                                                xcb_visualid_t                  visual_id);

    VkResult OverrideCreateXlibSurfaceKHR(PFN_vkCreateXlibSurfaceKHR func,
                                          VkResult                   original_result,
                                          VulkanInstanceInfo*        instance_info,
                                          const StructPointerDecoder<Decoded_VkXlibSurfaceCreateInfoKHR>* pCreateInfo,
                                          const StructPointerDecoder<Decoded_VkAllocationCallbacks>*      pAllocator,
                                          HandlePointerDecoder<VkSurfaceKHR>*                             pSurface);

    VkBool32 OverrideGetPhysicalDeviceXlibPresentationSupportKHR(PFN_vkGetPhysicalDeviceXlibPresentationSupportKHR func,
                                                                 const VulkanPhysicalDeviceInfo* physical_device_info,
                                                                 uint32_t                        queueFamilyIndex,
                                                                 Display*                        dpy,
                                                                 VisualID                        visualID);

    VkResult
    OverrideCreateWaylandSurfaceKHR(PFN_vkCreateWaylandSurfaceKHR                                      func,
                                    VkResult                                                           original_result,
                                    VulkanInstanceInfo*                                                instance_info,
                                    const StructPointerDecoder<Decoded_VkWaylandSurfaceCreateInfoKHR>* pCreateInfo,
                                    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*         pAllocator,
                                    HandlePointerDecoder<VkSurfaceKHR>*                                pSurface);

    VkResult
    OverrideCreateDisplayPlaneSurfaceKHR(PFN_vkCreateDisplayPlaneSurfaceKHR func,
                                         VkResult                           original_result,
                                         VulkanInstanceInfo*                instance_info,
                                         const StructPointerDecoder<Decoded_VkDisplaySurfaceCreateInfoKHR>* pCreateInfo,
                                         const StructPointerDecoder<Decoded_VkAllocationCallbacks>*         pAllocator,
                                         HandlePointerDecoder<VkSurfaceKHR>*                                pSurface);

    VkResult
    OverrideCreateHeadlessSurfaceEXT(PFN_vkCreateHeadlessSurfaceEXT func,
                                     VkResult                       original_result,
                                     VulkanInstanceInfo*            instance_info,
                                     const StructPointerDecoder<Decoded_VkHeadlessSurfaceCreateInfoEXT>* pCreateInfo,
                                     const StructPointerDecoder<Decoded_VkAllocationCallbacks>*          pAllocator,
                                     HandlePointerDecoder<VkSurfaceKHR>*                                 pSurface);

    VkBool32
    OverrideGetPhysicalDeviceWaylandPresentationSupportKHR(PFN_vkGetPhysicalDeviceWaylandPresentationSupportKHR func,
                                                           const VulkanPhysicalDeviceInfo* physical_device_info,
                                                           uint32_t                        queueFamilyIndex,
                                                           struct wl_display*              display);

    VkResult OverrideCreateMetalSurfaceEXT(PFN_vkCreateMetalSurfaceEXT func,
                                           VkResult                    original_result,
                                           VulkanInstanceInfo*         instance_info,
                                           const StructPointerDecoder<Decoded_VkMetalSurfaceCreateInfoEXT>* pCreateInfo,
                                           const StructPointerDecoder<Decoded_VkAllocationCallbacks>*       pAllocator,
                                           HandlePointerDecoder<VkSurfaceKHR>*                              pSurface);

    void OverrideDestroySurfaceKHR(PFN_vkDestroySurfaceKHR                                    func,
                                   VulkanInstanceInfo*                                        instance_info,
                                   const VulkanSurfaceKHRInfo*                                surface_info,
                                   const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideCreateAccelerationStructureKHR(
        PFN_vkCreateAccelerationStructureKHR                                      func,
        VkResult                                                                  original_result,
        VulkanDeviceInfo*                                                         device_info,
        const StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoKHR>* pCreateInfo,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*                pAllocator,
        HandlePointerDecoder<VkAccelerationStructureKHR>*                         pAccelerationStructureKHR);

    VkResult OverrideCreateAccelerationStructure2KHR(
        PFN_vkCreateAccelerationStructure2KHR                                      func,
        VkResult                                                                   original_result,
        const VulkanDeviceInfo*                                                    device_info,
        const StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfo2KHR>* pCreateInfo,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*                 pAllocator,
        HandlePointerDecoder<VkAccelerationStructureKHR>*                          pAccelerationStructureKHR);

    void OverrideDestroyAccelerationStructureKHR(PFN_vkDestroyAccelerationStructureKHR     func,
                                                 const VulkanDeviceInfo*                   device_info,
                                                 const VulkanAccelerationStructureKHRInfo* acceleration_structure_info,
                                                 StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    void OverrideCmdBuildAccelerationStructuresKHR(
        PFN_vkCmdBuildAccelerationStructuresKHR                                    func,
        VulkanCommandBufferInfo*                                                   command_buffer_info,
        uint32_t                                                                   infoCount,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos);

    void
    OverrideCmdCopyAccelerationStructureKHR(PFN_vkCmdCopyAccelerationStructureKHR func,
                                            VulkanCommandBufferInfo*              command_buffer_info,
                                            StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* pInfo);

    void OverrideCmdWriteAccelerationStructuresPropertiesKHR(
        PFN_vkCmdWriteAccelerationStructuresPropertiesKHR func,
        VulkanCommandBufferInfo*                          command_buffer_info,
        uint32_t                                          count,
        HandlePointerDecoder<VkAccelerationStructureKHR>* pAccelerationStructures,
        VkQueryType                                       queryType,
        gfxrecon::decode::VulkanQueryPoolInfo*            query_pool_info,
        uint32_t                                          firstQuery);

    VkResult OverrideCreateRayTracingPipelinesKHR(
        PFN_vkCreateRayTracingPipelinesKHR                                     func,
        VkResult                                                               original_result,
        const VulkanDeviceInfo*                                                device_info,
        VulkanDeferredOperationKHRInfo*                                        deferred_operation_info,
        const VulkanPipelineCacheInfo*                                         pipeline_cache_info,
        uint32_t                                                               createInfoCount,
        const StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoKHR>* pCreateInfos,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*             pAllocator,
        HandlePointerDecoder<VkPipeline>*                                      pPipelines);

    VkResult OverrideDeferredOperationJoinKHR(PFN_vkDeferredOperationJoinKHR  func,
                                              VkResult                        original_result,
                                              const VulkanDeviceInfo*         device_info,
                                              VulkanDeferredOperationKHRInfo* deferred_operation_info);

    VkDeviceAddress
    OverrideGetBufferDeviceAddress(PFN_vkGetBufferDeviceAddress                                   func,
                                   VkDeviceAddress                                                original_result,
                                   const VulkanDeviceInfo*                                        device_info,
                                   const StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo>* pInfo);

    void OverrideGetAccelerationStructureDeviceAddressKHR(
        PFN_vkGetAccelerationStructureDeviceAddressKHR                                   func,
        VkDeviceAddress                                                                  original_result,
        const VulkanDeviceInfo*                                                          device_info,
        const StructPointerDecoder<Decoded_VkAccelerationStructureDeviceAddressInfoKHR>* pInfo);

    VkResult OverrideCreateRayTracingPipelinesNV(
        PFN_vkCreateRayTracingPipelinesNV                                     func,
        VkResult                                                              original_result,
        const VulkanDeviceInfo*                                               device_info,
        const VulkanPipelineCacheInfo*                                        pipeline_cache_info,
        uint32_t                                                              createInfoCount,
        const StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoNV>* pCreateInfos,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*            pAllocator,
        HandlePointerDecoder<VkPipeline>*                                     pPipelines);

    VkResult OverrideGetRayTracingShaderGroupHandlesKHR(PFN_vkGetRayTracingShaderGroupHandlesKHR func,
                                                        VkResult                                 original_result,
                                                        const VulkanDeviceInfo*                  device_info,
                                                        const VulkanPipelineInfo*                pipeline_info,
                                                        uint32_t                                 firstGroup,
                                                        uint32_t                                 groupCount,
                                                        size_t                                   dataSize,
                                                        PointerDecoder<uint8_t>*                 pData);
    VkResult OverrideGetAndroidHardwareBufferPropertiesANDROID(
        PFN_vkGetAndroidHardwareBufferPropertiesANDROID                         func,
        VkResult                                                                original_result,
        const VulkanDeviceInfo*                                                 device_info,
        const struct AHardwareBuffer*                                           hardware_buffer,
        StructPointerDecoder<Decoded_VkAndroidHardwareBufferPropertiesANDROID>* pProperties);

    void ClearCommandBufferInfo(VulkanCommandBufferInfo* command_buffer_info);

    // apply a command-buffer's recorded set/reset event ops to the tracked VulkanEventInfo::latched_set
    void ApplyRecordedEventOps(const VulkanCommandBufferInfo* command_buffer_info);

    // apply a command-buffer's recorded query ops to the tracked VulkanQueryPoolInfo availability
    void ApplyRecordedQueryOps(const VulkanCommandBufferInfo* command_buffer_info);

    VkResult OverrideBeginCommandBuffer(PFN_vkBeginCommandBuffer                                func,
                                        uint64_t                                                index,
                                        VkResult                                                original_result,
                                        VulkanCommandBufferInfo*                                command_buffer_info,
                                        StructPointerDecoder<Decoded_VkCommandBufferBeginInfo>* begin_info_decoder);

    VkResult OverrideResetCommandBuffer(PFN_vkResetCommandBuffer  func,
                                        VkResult                  original_result,
                                        VulkanCommandBufferInfo*  command_buffer_info,
                                        VkCommandBufferResetFlags flags);

    VkResult OverrideCreateCommandPool(PFN_vkCreateCommandPool                                      func,
                                       VkResult                                                     original_result,
                                       const VulkanDeviceInfo*                                      device_info,
                                       const StructPointerDecoder<Decoded_VkCommandPoolCreateInfo>* pCreateInfo,
                                       const StructPointerDecoder<Decoded_VkAllocationCallbacks>*   pAllocator,
                                       HandlePointerDecoder<VkCommandPool>*                         pCommandPool);

    VkResult OverrideResetCommandPool(PFN_vkResetCommandPool  func,
                                      VkResult                original_result,
                                      const VulkanDeviceInfo* device_info,
                                      VulkanCommandPoolInfo*  pool_info,
                                      VkCommandPoolResetFlags flags);

    void OverrideDestroyCommandPool(PFN_vkDestroyCommandPool                             func,
                                    const VulkanDeviceInfo*                              device_info,
                                    VulkanCommandPoolInfo*                               pool_info,
                                    StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    void OverrideCmdDebugMarkerInsertEXT(PFN_vkCmdDebugMarkerInsertEXT                             func,
                                         VulkanCommandBufferInfo*                                  command_buffer_info,
                                         StructPointerDecoder<Decoded_VkDebugMarkerMarkerInfoEXT>* marker_info_decoder);

    void OverrideCmdInsertDebugUtilsLabelEXT(PFN_vkCmdInsertDebugUtilsLabelEXT                   func,
                                             VulkanCommandBufferInfo*                            command_buffer_info,
                                             StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT>* label_info_decoder);

    VkResult OverrideWaitSemaphores(PFN_vkWaitSemaphores                                     func,
                                    VkResult                                                 original_result,
                                    const VulkanDeviceInfo*                                  device_info,
                                    const StructPointerDecoder<Decoded_VkSemaphoreWaitInfo>* pInfo,
                                    uint64_t                                                 timeout);

    VkResult OverrideAcquireProfilingLockKHR(PFN_vkAcquireProfilingLockKHR func,
                                             VkResult                      original_result,
                                             const VulkanDeviceInfo*       device_info,
                                             const StructPointerDecoder<Decoded_VkAcquireProfilingLockInfoKHR>* pInfo);

    VkResult OverrideWaitForPresentKHR(PFN_vkWaitForPresentKHR func,
                                       VkResult                original_result,
                                       const VulkanDeviceInfo* device_info,
                                       VulkanSwapchainKHRInfo* swapchain_info,
                                       uint64_t                presentid,
                                       uint64_t                timeout);

    VkResult OverrideWaitForPresent2KHR(PFN_vkWaitForPresent2KHR                                   func,
                                        VkResult                                                   original_result,
                                        const VulkanDeviceInfo*                                    device_info,
                                        VulkanSwapchainKHRInfo*                                    swapchain_info,
                                        const StructPointerDecoder<Decoded_VkPresentWait2InfoKHR>* pPresentWait2Info);

    void OverrideCmdBindPipeline(PFN_vkCmdBindPipeline    func,
                                 VulkanCommandBufferInfo* command_buffer_info,
                                 VkPipelineBindPoint      pipelineBindPoint,
                                 VulkanPipelineInfo*      pipeline_info);

    void OverrideCmdPushConstants(PFN_vkCmdPushConstants              func,
                                  VulkanCommandBufferInfo*            command_buffer_info,
                                  VulkanObjectInfo<VkPipelineLayout>* pipeline_layout_info,
                                  VkShaderStageFlags                  stage_flags,
                                  uint32_t                            offset,
                                  uint32_t                            size,
                                  PointerDecoder<uint8_t>*            data_decoder);

    void OverrideCmdPushConstants2(PFN_vkCmdPushConstants2                            func,
                                   VulkanCommandBufferInfo*                           command_buffer_info,
                                   StructPointerDecoder<Decoded_VkPushConstantsInfo>* pPushConstantsInfo);

    void OverrideCmdBeginRenderPass(PFN_vkCmdBeginRenderPass                             func,
                                    VulkanCommandBufferInfo*                             command_buffer_info,
                                    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* render_pass_begin_info_decoder,
                                    VkSubpassContents                                    contents);

    std::vector<format::HandleId> GetRenderPassAttachmentImageViewIds(
        const VulkanFramebufferInfo*                         framebuffer_info,
        const VulkanRenderPassInfo*                          render_pass_info,
        StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* render_pass_begin_info_decoder);

    void UpdateTrackedRenderPassFinalLayouts(VulkanCommandBufferInfo* command_buffer_info);

    void UpdateTrackedImageViewLayout(VulkanCommandBufferInfo* command_buffer_info,
                                      format::HandleId         image_view_id,
                                      VkImageLayout            layout);

    void UpdateTrackedImageLayoutBarriers(VulkanCommandBufferInfo*            command_buffer_info,
                                          uint32_t                            imageMemoryBarrierCount,
                                          const Decoded_VkImageMemoryBarrier* image_memory_barriers_meta,
                                          const VkImageMemoryBarrier*         image_memory_barriers);

    void UpdateTrackedImageLayoutBarriers(VulkanCommandBufferInfo*             command_buffer_info,
                                          uint32_t                             imageMemoryBarrierCount,
                                          const Decoded_VkImageMemoryBarrier2* image_memory_barriers_meta,
                                          const VkImageMemoryBarrier2*         image_memory_barriers);

    void UpdateTrackedAttachmentLayout(VulkanCommandBufferInfo*                 command_buffer_info,
                                       const VkRenderingAttachmentInfo*         attachment,
                                       const Decoded_VkRenderingAttachmentInfo* attachment_meta);

    void UpdateTrackedRenderingLayouts(VulkanCommandBufferInfo*                       command_buffer_info,
                                       StructPointerDecoder<Decoded_VkRenderingInfo>* rendering_info_decoder);

    void OverrideCmdEndRenderPass(PFN_vkCmdEndRenderPass func, VulkanCommandBufferInfo* command_buffer_info);

    void OverrideCmdEndRenderPass2(PFN_vkCmdEndRenderPass2                         func,
                                   VulkanCommandBufferInfo*                        command_buffer_info,
                                   StructPointerDecoder<Decoded_VkSubpassEndInfo>* pSubpassEndInfo);

    void OverrideCmdBeginRendering(PFN_vkCmdBeginRendering                        func,
                                   VulkanCommandBufferInfo*                       command_buffer_info,
                                   StructPointerDecoder<Decoded_VkRenderingInfo>* rendering_info_decoder);

    void OverrideCmdEndRendering(PFN_vkCmdEndRendering func, VulkanCommandBufferInfo* command_buffer_info);

    // Used for both vkCmdEndRendering2KHR and vkCmdEndRendering2EXT
    void OverrideCmdEndRendering2(PFN_vkCmdEndRendering2KHR                            func,
                                  VulkanCommandBufferInfo*                             command_buffer_info,
                                  StructPointerDecoder<Decoded_VkRenderingEndInfoKHR>* pRenderingEndInfo);

    void
    OverrideCmdTraceRaysKHR(PFN_vkCmdTraceRaysKHR                                          func,
                            VulkanCommandBufferInfo*                                       command_buffer_info,
                            StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pRaygenShaderBindingTable,
                            StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pMissShaderBindingTable,
                            StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pHitShaderBindingTable,
                            StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pCallableShaderBindingTable,
                            uint32_t                                                       width,
                            uint32_t                                                       height,
                            uint32_t                                                       depth);

    void OverrideCmdTraceRaysIndirectKHR(
        PFN_vkCmdTraceRaysIndirectKHR                                  func,
        VulkanCommandBufferInfo*                                       command_buffer_info,
        StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pRaygenShaderBindingTable,
        StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pMissShaderBindingTable,
        StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pHitShaderBindingTable,
        StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pCallableShaderBindingTable,
        VkDeviceAddress                                                indirectDeviceAddress);

    void
    OverrideCmdBeginRenderPass2(PFN_vkCmdBeginRenderPass2                            func,
                                VulkanCommandBufferInfo*                             command_buffer_info,
                                StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* render_pass_begin_info_decoder,
                                StructPointerDecoder<Decoded_VkSubpassBeginInfo>*    subpass_begin_info_decode);

    VkResult OverrideCreateImageView(PFN_vkCreateImageView                                func,
                                     VkResult                                             original_result,
                                     VulkanDeviceInfo*                                    device_info,
                                     StructPointerDecoder<Decoded_VkImageViewCreateInfo>* create_info_decoder,
                                     StructPointerDecoder<Decoded_VkAllocationCallbacks>* allocator_decoder,
                                     HandlePointerDecoder<VkImageView>*                   view_decoder);

    VkResult OverrideCreateSampler(PFN_vkCreateSampler                                  func,
                                   VkResult                                             original_result,
                                   VulkanDeviceInfo*                                    device_info,
                                   StructPointerDecoder<Decoded_VkSamplerCreateInfo>*   create_info_decoder,
                                   StructPointerDecoder<Decoded_VkAllocationCallbacks>* allocator_decoder,
                                   HandlePointerDecoder<VkSampler>*                     sampler_decoder);

    VkResult OverrideRegisterCustomBorderColorEXT(
        PFN_vkRegisterCustomBorderColorEXT                                     func,
        VkResult                                                               original_result,
        const VulkanDeviceInfo*                                                device_info,
        StructPointerDecoder<Decoded_VkSamplerCustomBorderColorCreateInfoEXT>* border_color_decoder,
        VkBool32                                                               request_index,
        PointerDecoder<uint32_t>*                                              index_decoder);

    VkResult OverrideCreateFramebuffer(PFN_vkCreateFramebuffer                                func,
                                       VkResult                                               original_result,
                                       const VulkanDeviceInfo*                                device_info,
                                       StructPointerDecoder<Decoded_VkFramebufferCreateInfo>* create_info_decoder,
                                       StructPointerDecoder<Decoded_VkAllocationCallbacks>*   allocator_decoder,
                                       HandlePointerDecoder<VkFramebuffer>*                   frame_buffer_decoder);

    void OverrideFrameBoundaryANDROID(PFN_vkFrameBoundaryANDROID func,
                                      const VulkanDeviceInfo*    device_info,
                                      const VulkanSemaphoreInfo* semaphore_info,
                                      const VulkanImageInfo*     image_info);

    void OverrideUpdateDescriptorSets(PFN_vkUpdateDescriptorSets                          func,
                                      const VulkanDeviceInfo*                             device_info,
                                      uint32_t                                            descriptor_write_count,
                                      StructPointerDecoder<Decoded_VkWriteDescriptorSet>* p_descriptor_writes,
                                      uint32_t                                            descriptor_copy_count,
                                      StructPointerDecoder<Decoded_VkCopyDescriptorSet>*  p_pescriptor_copies);

    VkResult
    OverrideCreateGraphicsPipelines(PFN_vkCreateGraphicsPipelines  func,
                                    VkResult                       original_result,
                                    const VulkanDeviceInfo*        device_info,
                                    const VulkanPipelineCacheInfo* pipeline_cache_info,
                                    uint32_t                       create_info_count,
                                    const StructPointerDecoder<Decoded_VkGraphicsPipelineCreateInfo>* pCreateInfos,
                                    const StructPointerDecoder<Decoded_VkAllocationCallbacks>*        pAllocator,
                                    HandlePointerDecoder<VkPipeline>*                                 pPipelines);

    VkResult
    OverrideCreateComputePipelines(PFN_vkCreateComputePipelines                                     func,
                                   VkResult                                                         original_result,
                                   const VulkanDeviceInfo*                                          device_info,
                                   const VulkanPipelineCacheInfo*                                   pipeline_cache_info,
                                   uint32_t                                                         create_info_count,
                                   const StructPointerDecoder<Decoded_VkComputePipelineCreateInfo>* pCreateInfos,
                                   const StructPointerDecoder<Decoded_VkAllocationCallbacks>*       pAllocator,
                                   HandlePointerDecoder<VkPipeline>*                                pPipelines);

    VkResult OverrideCreateShadersEXT(PFN_vkCreateShadersEXT                                     func,
                                      VkResult                                                   original_result,
                                      const VulkanDeviceInfo*                                    device_info,
                                      uint32_t                                                   create_info_count,
                                      const StructPointerDecoder<Decoded_VkShaderCreateInfoEXT>* pCreateInfos,
                                      const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                      HandlePointerDecoder<VkShaderEXT>*                         pShaders);

    void OverrideDestroyPipeline(PFN_vkDestroyPipeline                                      func,
                                 const VulkanDeviceInfo*                                    device_info,
                                 const VulkanPipelineInfo*                                  pipeline_info,
                                 const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    void OverrideDestroyPipelineLayout(PFN_vkDestroyPipelineLayout                                func,
                                       const VulkanDeviceInfo*                                    device_info,
                                       VulkanPipelineLayoutInfo*                                  pipeline_layout_info,
                                       const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    void OverrideDestroyRenderPass(PFN_vkDestroyRenderPass                                    func,
                                   const VulkanDeviceInfo*                                    device_info,
                                   VulkanRenderPassInfo*                                      renderpass_info,
                                   const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    void OverrideDestroyShaderModule(PFN_vkDestroyShaderModule                                  func,
                                     const VulkanDeviceInfo*                                    device_info,
                                     VulkanShaderModuleInfo*                                    shader_module_info,
                                     const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideCreateSamplerYcbcrConversion(
        PFN_vkCreateSamplerYcbcrConversion                                      func,
        VkResult                                                                result,
        const VulkanDeviceInfo*                                                 device_info,
        const StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfo>* pCreateInfo,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*              pAllocator,
        HandlePointerDecoder<VkSamplerYcbcrConversion>*                         pSampler);

    VkResult OverrideCreateSamplerYcbcrConversionKHR(
        PFN_vkCreateSamplerYcbcrConversionKHR                                      func,
        VkResult                                                                   result,
        const VulkanDeviceInfo*                                                    device_info,
        const StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfoKHR>* pCreateInfo,
        const StructPointerDecoder<Decoded_VkAllocationCallbacks>*                 pAllocator,
        HandlePointerDecoder<VkSamplerYcbcrConversionKHR>*                         pSampler);

    void OverrideGetDeviceMemoryCommitment(PFN_vkGetDeviceMemoryCommitment func,
                                           const VulkanDeviceInfo*         device_info,
                                           const VulkanDeviceMemoryInfo*   memory_info,
                                           PointerDecoder<VkDeviceSize>*   pCommittedMemoryInBytes);

    VkResult OverrideMapMemory2(PFN_vkMapMemory2                               func,
                                VkResult                                       original_result,
                                const VulkanDeviceInfo*                        device_info,
                                StructPointerDecoder<Decoded_VkMemoryMapInfo>* pMemoryMapInfo,
                                void**                                         ppData);

    VkResult OverrideUnmapMemory2(PFN_vkUnmapMemory2                               func,
                                  VkResult                                         original_result,
                                  const VulkanDeviceInfo*                          device_info,
                                  StructPointerDecoder<Decoded_VkMemoryUnmapInfo>* pMemoryUnmapInfo);

    void OverrideSetDeviceMemoryPriorityEXT(PFN_vkSetDeviceMemoryPriorityEXT func,
                                            const VulkanDeviceInfo*          device_info,
                                            const VulkanDeviceMemoryInfo*    memory_info,
                                            float                            priority);

    VkResult OverrideGetMemoryRemoteAddressNV(
        PFN_vkGetMemoryRemoteAddressNV                                func,
        VkResult                                                      original_result,
        const VulkanDeviceInfo*                                       device_info,
        StructPointerDecoder<Decoded_VkMemoryGetRemoteAddressInfoNV>* pMemoryGetRemoteAddressInfo,
        VkRemoteAddressNV*                                            pAddress);

    VkResult OverrideCreateAccelerationStructureNV(
        PFN_vkCreateAccelerationStructureNV                                func,
        VkResult                                                           original_result,
        const VulkanDeviceInfo*                                            device_info,
        StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoNV>* pCreateInfo,
        StructPointerDecoder<Decoded_VkAllocationCallbacks>*               pAllocator,
        HandlePointerDecoder<VkAccelerationStructureNV>*                   pAccelerationStructure);

    void OverrideDestroyAccelerationStructureNV(PFN_vkDestroyAccelerationStructureNV                 func,
                                                const VulkanDeviceInfo*                              device_info,
                                                VulkanAccelerationStructureNVInfo*                   acc_str_info,
                                                StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    void OverrideGetAccelerationStructureMemoryRequirementsNV(
        PFN_vkGetAccelerationStructureMemoryRequirementsNV                             func,
        const VulkanDeviceInfo*                                                        device_info,
        StructPointerDecoder<Decoded_VkAccelerationStructureMemoryRequirementsInfoNV>* pInfo,
        StructPointerDecoder<Decoded_VkMemoryRequirements2>*                           pMemoryRequirements);

    VkResult OverrideBindAccelerationStructureMemoryNV(
        PFN_vkBindAccelerationStructureMemoryNV                                func,
        VkResult                                                               original_result,
        const VulkanDeviceInfo*                                                device_info,
        uint32_t                                                               bindInfoCount,
        StructPointerDecoder<Decoded_VkBindAccelerationStructureMemoryInfoNV>* pBindInfos);

    VkResult OverrideGetMemoryFdKHR(PFN_vkGetMemoryFdKHR                                func,
                                    VkResult                                            original_result,
                                    const VulkanDeviceInfo*                             device_info,
                                    StructPointerDecoder<Decoded_VkMemoryGetFdInfoKHR>* pGetFdInfo,
                                    PointerDecoder<int>*                                pFd);

    void OverrideGetDeviceMemoryOpaqueCaptureAddress(
        PFN_vkGetDeviceMemoryOpaqueCaptureAddressKHR                          func,
        const VulkanDeviceInfo*                                               device_info,
        StructPointerDecoder<Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo>* pInfo);

    void InitializeReplayDataGraphOpticalFlowInfo(VulkanPhysicalDeviceInfo* physical_device_info);

    VkResult
    OverrideCreateDataGraphPipelinesARM(PFN_vkCreateDataGraphPipelinesARM     func,
                                        VkResult                              original_result,
                                        const VulkanDeviceInfo*               device_info,
                                        const VulkanDeferredOperationKHRInfo* deferred_operation_info,
                                        const VulkanPipelineCacheInfo*        pipeline_cache_info,
                                        uint32_t                              createInfoCount,
                                        StructPointerDecoder<Decoded_VkDataGraphPipelineCreateInfoARM>* pCreateInfos,
                                        StructPointerDecoder<Decoded_VkAllocationCallbacks>*            pAllocator,
                                        HandlePointerDecoder<VkPipeline>*                               pPipelines);

    VkResult OverrideCreateDataGraphPipelineSessionARM(
        PFN_vkCreateDataGraphPipelineSessionARM                                func,
        VkResult                                                               returnValue,
        const VulkanDeviceInfo*                                                device_info,
        StructPointerDecoder<Decoded_VkDataGraphPipelineSessionCreateInfoARM>* pCreateInfo,
        StructPointerDecoder<Decoded_VkAllocationCallbacks>*                   pAllocator,
        HandlePointerDecoder<VkDataGraphPipelineSessionARM>*                   pSession);

    VkResult OverrideCreateTensorARM(PFN_vkCreateTensorARM                                func,
                                     VkResult                                             result,
                                     const VulkanDeviceInfo*                              device_info,
                                     StructPointerDecoder<Decoded_VkTensorCreateInfoARM>* pCreateInfo,
                                     StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                                     HandlePointerDecoder<VkTensorARM>*                   tensor);

    void
    OverrideDestroyDataGraphPipelineSessionARM(PFN_vkDestroyDataGraphPipelineSessionARM func,
                                               VulkanDeviceInfo*                        device_info,
                                               VulkanDataGraphPipelineSessionARMInfo* data_graph_pipeline_session_info,
                                               StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    void OverrideDestroyTensorARM(PFN_vkDestroyTensorARM                               func,
                                  VulkanDeviceInfo*                                    device_info,
                                  VulkanTensorARMInfo*                                 tensor_info,
                                  StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator);

    VkResult OverrideBindTensorMemoryARM(PFN_vkBindTensorMemoryARM                                func,
                                         VkResult                                                 result,
                                         const VulkanDeviceInfo*                                  device_info,
                                         uint32_t                                                 bind_info_count,
                                         StructPointerDecoder<Decoded_VkBindTensorMemoryInfoARM>* pBindInfos);

    void
    OverrideGetTensorMemoryRequirementsARM(PFN_vkGetTensorMemoryRequirementsARM                             func,
                                           const VulkanDeviceInfo*                                          device_info,
                                           StructPointerDecoder<Decoded_VkTensorMemoryRequirementsInfoARM>* pInfo,
                                           StructPointerDecoder<Decoded_VkMemoryRequirements2>* pMemoryRequirements);

    VkResult OverrideGetPastPresentationTimingGOOGLE(
        PFN_vkGetPastPresentationTimingGOOGLE                         func,
        VkResult                                                      original_result,
        const VulkanDeviceInfo*                                       device_info,
        const VulkanSwapchainKHRInfo*                                 swapchain_info,
        PointerDecoder<uint32_t>*                                     pPresentationTimingCount,
        StructPointerDecoder<Decoded_VkPastPresentationTimingGOOGLE>* pPresentationTimings);

    VkResult OverrideGetPastPresentationTimingEXT(
        PFN_vkGetPastPresentationTimingEXT                                   func,
        VkResult                                                             original_result,
        const VulkanDeviceInfo*                                              device_info,
        StructPointerDecoder<Decoded_VkPastPresentationTimingInfoEXT>*       pPastPresentationTimingInfo,
        StructPointerDecoder<Decoded_VkPastPresentationTimingPropertiesEXT>* pPastPresentationTimingProperties);

    VkResult OverrideSetSwapchainPresentTimingQueueSizeEXT(PFN_vkSetSwapchainPresentTimingQueueSizeEXT func,
                                                           VkResult                                    original_result,
                                                           const VulkanDeviceInfo*                     device_info,
                                                           const VulkanSwapchainKHRInfo*               swapchain_info,
                                                           uint32_t                                    size);

    VkResult OverrideGetRefreshCycleDurationGOOGLE(
        PFN_vkGetRefreshCycleDurationGOOGLE                         func,
        VkResult                                                    original_result,
        const VulkanDeviceInfo*                                     device_info,
        const VulkanSwapchainKHRInfo*                               swapchain_info,
        StructPointerDecoder<Decoded_VkRefreshCycleDurationGOOGLE>* pDisplayTimingProperties);

    void OverrideGetDescriptorEXT(PFN_vkGetDescriptorEXT                                func,
                                  VulkanDeviceInfo*                                     device_info,
                                  StructPointerDecoder<Decoded_VkDescriptorGetInfoEXT>* pDescriptorInfo,
                                  size_t                                                dataSize,
                                  PointerDecoder<uint8_t>*                              pDescriptor);

    void
    OverrideCmdBindDescriptorBuffersEXT(PFN_vkCmdBindDescriptorBuffersEXT func,
                                        VulkanCommandBufferInfo*          commandBuffer_info,
                                        uint32_t                          bufferCount,
                                        StructPointerDecoder<Decoded_VkDescriptorBufferBindingInfoEXT>* pBindingInfos);

    VkResult OverrideCreatePipelineBinariesKHR(PFN_vkCreatePipelineBinariesKHR func,
                                               VkResult                        original_result,
                                               VulkanDeviceInfo*               device_info,
                                               StructPointerDecoder<Decoded_VkPipelineBinaryCreateInfoKHR>* pCreateInfo,
                                               StructPointerDecoder<Decoded_VkAllocationCallbacks>*         pAllocator,
                                               StructPointerDecoder<Decoded_VkPipelineBinaryHandlesInfoKHR>* pBinaries);

    VkResult OverrideCreateIndirectExecutionSetEXT(
        PFN_vkCreateIndirectExecutionSetEXT                                func,
        VkResult                                                           original_result,
        const VulkanDeviceInfo*                                            device_info,
        StructPointerDecoder<Decoded_VkIndirectExecutionSetCreateInfoEXT>* pCreateInfo,
        StructPointerDecoder<Decoded_VkAllocationCallbacks>*               pAllocator,
        HandlePointerDecoder<VkIndirectExecutionSetEXT>*                   pIndirectExecutionSet);

    void OverrideCmdPreprocessGeneratedCommandsEXT(
        PFN_vkCmdPreprocessGeneratedCommandsEXT                   func,
        const VulkanCommandBufferInfo*                            command_buffer_info,
        StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT>* pGeneratedCommandsInfo,
        const VulkanCommandBufferInfo*                            state_command_buffer_info);

    void OverrideCmdExecuteGeneratedCommandsEXT(
        PFN_vkCmdExecuteGeneratedCommandsEXT                      func,
        const VulkanCommandBufferInfo*                            command_buffer_info,
        VkBool32                                                  isPreprocessed,
        StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT>* pGeneratedCommandsInfo);

    void OverrideCmdDispatch(PFN_vkCmdDispatch              func,
                             const VulkanCommandBufferInfo* command_buffer_info,
                             uint32_t                       groupCountX,
                             uint32_t                       groupCountY,
                             uint32_t                       groupCountZ);

    void OverrideCmdDispatchIndirect(PFN_vkCmdDispatchIndirect      func,
                                     const VulkanCommandBufferInfo* command_buffer_info,
                                     const VulkanBufferInfo*        buffer_info,
                                     VkDeviceSize                   offset);

    void OverrideCmdDispatchBase(PFN_vkCmdDispatchBase          func,
                                 const VulkanCommandBufferInfo* command_buffer_info,
                                 uint32_t                       baseGroupX,
                                 uint32_t                       baseGroupY,
                                 uint32_t                       baseGroupZ,
                                 uint32_t                       groupCountX,
                                 uint32_t                       groupCountY,
                                 uint32_t                       groupCountZ);

    std::function<handle_create_result_t<VkPipeline>()>
    AsyncCreateGraphicsPipelines(PFN_vkCreateGraphicsPipelines                               func,
                                 VkResult                                                    returnValue,
                                 const ApiCallInfo&                                          call_info,
                                 const VulkanDeviceInfo*                                     device_info,
                                 const VulkanPipelineCacheInfo*                              pipeline_cache_info,
                                 uint32_t                                                    createInfoCount,
                                 StructPointerDecoder<Decoded_VkGraphicsPipelineCreateInfo>* pCreateInfos,
                                 StructPointerDecoder<Decoded_VkAllocationCallbacks>*        pAllocator,
                                 HandlePointerDecoder<VkPipeline>*                           pPipelines);

    std::function<handle_create_result_t<VkPipeline>()>
    AsyncCreateComputePipelines(PFN_vkCreateComputePipelines                                     func,
                                VkResult                                                         returnValue,
                                const ApiCallInfo&                                               call_info,
                                const VulkanDeviceInfo*                                          device_info,
                                const VulkanPipelineCacheInfo*                                   pipeline_cache_info,
                                uint32_t                                                         createInfoCount,
                                const StructPointerDecoder<Decoded_VkComputePipelineCreateInfo>* pCreateInfos,
                                StructPointerDecoder<Decoded_VkAllocationCallbacks>*             pAllocator,
                                HandlePointerDecoder<VkPipeline>*                                pPipelines);

    std::function<handle_create_result_t<VkPipeline>()> AsyncCreateRayTracingPipelinesKHR(
        PFN_vkCreateRayTracingPipelinesKHR                                     func,
        VkResult                                                               returnValue,
        const ApiCallInfo&                                                     call_info,
        const VulkanDeviceInfo*                                                device_info,
        const VulkanDeferredOperationKHRInfo*                                  deferred_operation_info,
        const VulkanPipelineCacheInfo*                                         pipeline_cache_info,
        uint32_t                                                               createInfoCount,
        const StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoKHR>* pCreateInfos,
        StructPointerDecoder<Decoded_VkAllocationCallbacks>*                   pAllocator,
        HandlePointerDecoder<VkPipeline>*                                      pPipelines);

    std::function<handle_create_result_t<VkShaderEXT>()>
    AsyncCreateShadersEXT(PFN_vkCreateShadersEXT                               func,
                          VkResult                                             returnValue,
                          const ApiCallInfo&                                   call_info,
                          const VulkanDeviceInfo*                              device_info,
                          uint32_t                                             createInfoCount,
                          StructPointerDecoder<Decoded_VkShaderCreateInfoEXT>* pCreateInfos,
                          StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                          HandlePointerDecoder<VkShaderEXT>*                   pShaders);

    const VulkanReplayOptions& options_;

    std::unique_ptr<VulkanReplayDumpResources> resource_dumper_;

    //// Begin recapture members
  private:
    // UINT64_MAX =                                      18446744073709551615ULL
    static constexpr uint64_t kRecaptureHandleIdOffset = 10000000000000000000ULL;

  public:
    // Provide a custom implementation of vkGetInstanceProcAddr for the replay consumer to use to find Vulkan functions.
    // For example, this is used during recapture to return the capture layer's Vulkan functions.
    void SetupForRecapture(PFN_vkGetInstanceProcAddr get_instance_proc_addr,
                           PFN_vkCreateInstance      create_instance,
                           PFN_vkCreateDevice        create_device);

    virtual void PushRecaptureHandleId(const format::HandleId* id) override;
    virtual void PushRecaptureHandleIds(const format::HandleId* id_array, uint64_t id_count) override;
    virtual void ClearRecaptureHandleIds() override;
    virtual bool IsRecapture() override { return options_.capture; }

    //// End recapture members

  private:
    static bool SupportsDataGraphOpticalFlowPipeline(const VulkanReplayDeviceInfo::DataGraphOpticalFlowInfo& info,
                                                     const VkDataGraphPipelineOpticalFlowCreateInfoARM& create_info);

    void MaybeWaitBeforeFirstSubmit();

    void MaybeWaitBeforeFrame();

    void InitializeLoader();

    void AddInstanceTable(VkInstance instance);

    void AddDeviceTable(VkDevice device, PFN_vkGetDeviceProcAddr gpa);

    PFN_vkGetDeviceProcAddr GetDeviceAddrProc(VkPhysicalDevice physical_device);

    PFN_vkCreateDevice GetCreateDeviceProc(VkPhysicalDevice physical_device);

    void SetInstancePhysicalDeviceEntries(VulkanInstanceInfo*     instance_info,
                                          size_t                  capture_device_count,
                                          const format::HandleId* capture_devices,
                                          size_t                  replay_device_count,
                                          const VkPhysicalDevice* replay_devices);

    void CheckReplayDeviceInfo(VulkanPhysicalDeviceInfo* physical_device_info);

    void SetPhysicalDeviceInstanceInfo(VulkanInstanceInfo*       instance_info,
                                       VulkanPhysicalDeviceInfo* physical_device_info,
                                       VkPhysicalDevice          replay_device);

    void SetPhysicalDeviceProperties(VulkanPhysicalDeviceInfo*         physical_device_info,
                                     const VkPhysicalDeviceProperties* capture_properties,
                                     const VkPhysicalDeviceProperties* replay_properties);

    void SetPhysicalDeviceProperties2(VulkanPhysicalDeviceInfo*          physical_device_info,
                                      const VkPhysicalDeviceProperties2* capture_properties,
                                      const VkPhysicalDeviceProperties2* replay_properties);

    void SetPhysicalDeviceMemoryProperties(VulkanPhysicalDeviceInfo*               physical_device_info,
                                           const VkPhysicalDeviceMemoryProperties* capture_properties,
                                           const VkPhysicalDeviceMemoryProperties* replay_properties);

    // Can override PhysicalDeviceInfo::handle and PhysicalDeviceInfo::replay_device_info based on comparison between
    // capture and replay physical device properties or GPU override settings.
    void SelectPhysicalDevice(VulkanPhysicalDeviceInfo* physical_device_info);

    void SelectPhysicalDeviceGroup(VulkanPhysicalDeviceInfo*            physical_device_info,
                                   const std::vector<format::HandleId>& capture_device_group,
                                   std::vector<VkPhysicalDevice>&       replay_device_group);

    bool GetOverrideDevice(VulkanInstanceInfo* instance_info, VulkanPhysicalDeviceInfo* physical_device_info);

    bool GetOverrideDeviceGroup(VulkanInstanceInfo*            instance_info,
                                VulkanPhysicalDeviceInfo*      physical_device_info,
                                std::vector<VkPhysicalDevice>& replay_device_group);

    void GetMatchingDevice(VulkanInstanceInfo* instance_info, VulkanPhysicalDeviceInfo* physical_device_info);

    void GetMatchingDeviceGroup(VulkanInstanceInfo*                  instance_info,
                                VulkanPhysicalDeviceInfo*            physical_device_info,
                                const std::vector<format::HandleId>& capture_device_group,
                                std::vector<VkPhysicalDevice>&       replay_device_group);

    void CheckPhysicalDeviceCompatibility(VulkanPhysicalDeviceInfo* physical_device_info);

    void CheckPhysicalDeviceGroupCompatibility(VulkanInstanceInfo*                  instance_info,
                                               const std::vector<format::HandleId>& capture_device_group,
                                               const std::vector<VkPhysicalDevice>& replay_device_group);

    bool CheckTrimDeviceExtensions(VkPhysicalDevice physical_device, std::vector<std::string>* extensions);

    void InitializeResourceAllocator(const VulkanPhysicalDeviceInfo* physical_device_info,
                                     VkDevice                        device,
                                     const VkDeviceCreateInfo&       device_create_info,
                                     const std::vector<std::string>& enabled_device_extensions,
                                     VulkanResourceAllocator*        allocator);

    void ReplayCmdPushDescriptorSetWithTemplate(const ApiCallInfo&               call_info,
                                                format::HandleId                 command_buffer,
                                                format::HandleId                 descriptor_update_template,
                                                format::HandleId                 layout,
                                                uint32_t                         set,
                                                DescriptorUpdateTemplateDecoder* data,
                                                bool                             khr);

    void ReplayCmdPushDescriptorSetWithTemplate2(const ApiCallInfo&                           call_info,
                                                 format::HandleId                             command_buffer,
                                                 Decoded_VkPushDescriptorSetWithTemplateInfo* info,
                                                 bool                                         khr);

    void MapDescriptorUpdateTemplateHandles(const VulkanDescriptorUpdateTemplateInfo* update_template_info,
                                            DescriptorUpdateTemplateDecoder*          decoder);

    // Wait and signal semaphores to omit from one submission.
    struct SemaphoreFilter
    {
        std::unordered_set<VkSemaphore> waits;
        std::unordered_set<VkSemaphore> signals;
    };

    void GetImportedSemaphores(const HandlePointerDecoder<VkSemaphore>& semaphore_data,
                               std::unordered_set<VkSemaphore>*         imported_semaphores);

    void GetImportedSemaphores(const StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* semaphore_info_data,
                               std::unordered_set<VkSemaphore>*                           imported_semaphores);

    void SignalShadowSemaphore(VulkanSemaphoreInfo* semaphore_info, std::unordered_set<VkSemaphore>* shadow_semaphores);

    void GetShadowSemaphores(const HandlePointerDecoder<VkSemaphore>& semaphore_data,
                             std::unordered_set<VkSemaphore>*         shadow_semaphores);

    void GetShadowSemaphores(const StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* semaphore_info_data,
                             std::unordered_set<VkSemaphore>*                           shadow_semaphores);

    void TrackSemaphoreForwardProgress(const HandlePointerDecoder<VkSemaphore>& semaphore_data,
                                       const std::unordered_set<VkSemaphore>&   removed_semaphores);

    void TrackSemaphoreForwardProgress(const StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* semaphore_info_data,
                                       const std::unordered_set<VkSemaphore>&                     removed_semaphores);

    void GetNonForwardProgress(const HandlePointerDecoder<VkSemaphore>& semaphore_data,
                               std::unordered_set<VkSemaphore>*         non_forward_progress_semaphores);

    void GetNonForwardProgress(const StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* semaphore_info_data,
                               std::unordered_set<VkSemaphore>* non_forward_progress_semaphores);

    VkResult CreateSwapchainImage(const VulkanDeviceInfo*  device_info,
                                  const VkImageCreateInfo* image_create_info,
                                  VkImage*                 image,
                                  VulkanImageInfo*         image_info);

    void ProcessSwapchainFullScreenExclusiveInfo(const Decoded_VkSwapchainCreateInfoKHR* swapchain_info);

    void
    ProcessImportAndroidHardwareBufferInfo(const StructPointerDecoder<Decoded_VkMemoryAllocateInfo>* pAllocateInfo);

    void SetSwapchainWindowSize(const Decoded_VkSwapchainCreateInfoKHR* swapchain_info);

    void WriteScreenshots(const Decoded_VkPresentInfoKHR* meta_info,
                          const VulkanQueueInfo*          queue_info,
                          VkResult                        original_result);

    /**
     * @brief Reads an image back, writes one file per layer, and records each outcome in the screenshot JSON.
     *
     * @param format         The format of the source image, for the record.
     * @param pre_transform  The surface transform the file was turned by, or identity.
     * @param json_source    What the image is, for the record. Each layer's entry starts from it.
     * @return Whether any file was written.
     */
    bool WriteScreenshotOutput(ScreenshotSource&                         source,
                               const ScreenshotRequest&                  request,
                               const std::string&                        base_filename,
                               const VulkanScreenshotJson::OutputImage&  json_output_image,
                               const VulkanScreenshotJson::OutputSource& json_source);

    /**
     * @brief Ends the current frame for screenshots: closes its entry in the screenshot JSON, then advances the
     *        controller to the next frame. Call once per frame, taken or not.
     *
     * @param replay_result  What the call that ended the frame returned in replay, when it returns a result.
     */
    void EndScreenshotFrame(std::optional<VkResult> replay_result);

    /**
     * @brief   Applies the layouts tracked while recording a command buffer to the images they refer to.
     *
     * Layout tracking is recorded per command buffer at record time. This makes the tracked layouts visible on the
     * image infos once the command buffer has actually been submitted.
     *
     * @param   command_buffer_info The submitted command buffer to propagate layouts from.
     */
    void PropagateImageLayouts(const VulkanCommandBufferInfo* command_buffer_info);

    bool CheckCommandBufferInfoForFrameBoundary(const VulkanCommandBufferInfo* command_buffer_info,
                                                const char*                    call_name,
                                                const VulkanQueueInfo*         queue_info,
                                                VkResult                       original_result,
                                                VkResult                       replay_result);

    /**
     * @brief Screenshots one attachment a frame boundary command buffer rendered to, or records in the screenshot
     *        JSON why it was skipped. Only images usable as color attachments are written.
     *
     * @param image_view_id     The attachment's image view.
     * @param make_json_source  Builds the output's JSON source once the image behind the view is known.
     * @param attachment_name   Names the attachment in messages, e.g. "Attachment 1 of framebuffer 42".
     * @param filename_prefix   The file name to write, without the extension.
     */
    void WriteFrameBoundaryAttachmentScreenshot(
        const VulkanDeviceInfo*                                                             device_info,
        const VkPhysicalDeviceMemoryProperties&                                             memory_properties,
        format::HandleId                                                                    image_view_id,
        const std::function<VulkanScreenshotJson::OutputSource(format::HandleId image_id)>& make_json_source,
        const std::string&                                                                  attachment_name,
        const std::string&                                                                  filename_prefix);
    bool CheckPNextChainForFrameBoundary(const VulkanDeviceInfo* device_info,
                                         const PNextNode*        pnext,
                                         const char*             call_name,
                                         const VulkanQueueInfo*  queue_info,
                                         VkResult                original_result,
                                         VkResult                replay_result);

    void UpdateDescriptorSetInfoWithTemplate(VulkanDescriptorSetInfo*                  desc_set_info,
                                             const VulkanDescriptorUpdateTemplateInfo* template_info,
                                             const DescriptorUpdateTemplateDecoder*    decoder) const;

    decode::VulkanDeviceAddressTracker& GetDeviceAddressTracker(const decode::VulkanDeviceInfo* device_info);
    decode::VulkanAddressReplacer&      GetDeviceAddressReplacer(const decode::VulkanDeviceInfo* device_info);
    VulkanFrameWarmUp&                  GetDeviceFrameWarmUp(const VulkanDeviceInfo* device_info);
    VulkanCommandBufferUtil&            GetDeviceCommandBufferUtil(const VulkanDeviceInfo* device_info);
    VulkanSubmitJobExecutor&            GetDeviceSubmitJobExecutor(const VulkanDeviceInfo* device_info);

    //! Returns the device's resource initializer while one is active, otherwise nullptr.
    VulkanResourceInitializer* GetDeviceResourceInitializer(const VulkanDeviceInfo* device_info);

    /**
     * @brief   UseExtraDescriptorInfo returns true if additional information about layouts/descriptors/bindings etc.
     *          should be collected and can be used during replay.
     *
     * This information is generally required for the dump-resources feature but also for portable replays
     * using -m rebind flag.
     *
     * @param   device_info a device info struct
     * @return true if extra information wrt. descriptors can be used
     */
    bool UseExtraDescriptorInfo(const VulkanDeviceInfo* device_info) const;

    /**
     * @brief   UseAddressReplacement returns true if address-sanitizing for various resources
     *          like buffer-device-addresses, shader-binding-tables, acceleration-structures, etc. is used.
     *
     * This is generally the case when opaque addresses cannot be used or when replaying on another device.
     *
     * @param   device_info a device info struct
     * @return true if address-replacement features will be used.
     */
    bool UseAddressReplacement(const VulkanDeviceInfo* device_info) const;

    bool CanPreserveExternalMemory(const VulkanDeviceInfo* device_info) const;

    // Recreates an unbound image if capture recorded new heap opaque data for it when its memory was bound.
    void RecreateImageWithLateOpaqueData(const VulkanDeviceInfo* device_info, VulkanImageInfo* image_info);

    /**
     * @brief   ApplyReplayCreateInfoModifications applies the create-info edits replay performs before
     *          creating a resource: external-memory and external-format handling, the transfer-usage
     *          bits a trimmed capture or dump-resources needs, and the device-address usage bit that
     *          address-replacement requires.
     *
     * The resource create-overrides call this, and so does the resource aliasing groups meta-command
     * handler, which has to query the same memory requirements replay will see.
     *
     * The capture-id keyed opaque-address and descriptor-buffer edits are not included: they are only
     * reachable when address-replacement is off, and their source maps are not populated when the
     * meta-command is processed.
     *
     * @param   device_info a device info struct
     * @param   create_info the create-info to modify in place
     */
    void ApplyReplayCreateInfoModifications(const VulkanDeviceInfo* device_info, VkBufferCreateInfo& create_info) const;

    /// @copydoc ApplyReplayCreateInfoModifications(const VulkanDeviceInfo*, VkBufferCreateInfo&) const
    void ApplyReplayCreateInfoModifications(const VulkanDeviceInfo* device_info, VkImageCreateInfo& create_info) const;

    /**
     * @copydoc ApplyReplayCreateInfoModifications(const VulkanDeviceInfo*, VkBufferCreateInfo&) const
     *
     * @param   description_storage backing store for the modified VkTensorDescriptionARM, which the
     *                              create-info points to and which must outlive the create-info.
     */
    void ApplyReplayCreateInfoModifications(const VulkanDeviceInfo* device_info,
                                            VkTensorCreateInfoARM&  create_info,
                                            VkTensorDescriptionARM& description_storage) const;

    /**
     * @brief   ResolveAliasingGroupMember queries the replay memory requirements of one aliasing group
     *          member from the create-info the capture's metadata carries for it.
     *
     * The create-info goes through ApplyReplayCreateInfoModifications first, so the requirements match
     * the resource replay will actually create.
     *
     * @param   device_info a device info struct
     * @param   member      the member as decoded from the meta-data block
     * @param   resolved    filled in on success
     * @return  false if the member cannot be resolved, which drops its whole group.
     */
    bool ResolveAliasingGroupMember(const VulkanDeviceInfo*                       device_info,
                                    const ResourceAliasingMember&                 member,
                                    VulkanResourceAllocator::AliasingGroupMember& resolved) const;

    /**
     * @brief   SetResourceAliasingGroups resolves the aliasing groups of a device and hands them to its
     *          allocator.
     *
     * @param   device_id   the capture handle id of the device
     * @param   device_info the device, with its replay handle and allocator set, or null if it is unknown
     * @param   groups      the groups as decoded from the capture
     */
    void SetResourceAliasingGroups(format::HandleId                          device_id,
                                   const VulkanDeviceInfo*                   device_info,
                                   const std::vector<ResourceAliasingGroup>& groups);

    /**
     * @brief   ApplyPendingResourceAliasingGroups hands a device that was just created the groups the
     *          operation annotation carried for it, if any.
     *
     * Must run inside the DecodeAllocator scope of the vkCreateDevice call, which the decoded groups use.
     *
     * @param   device_id     the capture handle id of the device
     * @param   replay_device the replay handle of the device
     * @param   device_info   the device, with its allocator set
     */
    void ApplyPendingResourceAliasingGroups(format::HandleId  device_id,
                                            VkDevice          replay_device,
                                            VulkanDeviceInfo* device_info);

    [[nodiscard]] std::vector<std::unique_ptr<char[]>> ReplaceShaders(uint32_t                      create_info_count,
                                                                      VkGraphicsPipelineCreateInfo* create_infos,
                                                                      const format::HandleId*       pipelines) const;

    [[nodiscard]] std::vector<std::unique_ptr<char[]>> ReplaceShaders(uint32_t                create_info_count,
                                                                      VkShaderCreateInfoEXT*  create_infos,
                                                                      const format::HandleId* shaders) const;

    /**
     * @brief   CheckPipelineCacheUUID returns true if provided 'create_info' contains no data
     *          (VkPipelineCacheCreateInfo::pInitialData is null),
     *          or data with matching pipelineCacheUUID for current replay-device.
     *
     * @param   device_info     a VulkanDeviceInfo wrapper-struct
     * @param   create_info     a VkPipelineCacheCreateInfo struct
     * @return  false if data was provided but the pipelineCacheUUID did not match, true otherwise.
     */
    bool CheckPipelineCacheUUID(const VulkanDeviceInfo* device_info, const VkPipelineCacheCreateInfo* create_info);

    bool IsExtensionBeingFaked(const char* extension);

    void DestroyInternalInstanceResources(const VulkanInstanceInfo* instance_info);

    VulkanDeviceInfo* FindkDuplicateDeviceInfo(const VulkanPhysicalDeviceInfo* physical_device_info,
                                               const StructPointerDecoder<Decoded_VkDeviceCreateInfo>* create_info);

    VkResult SetDuplicateDeviceInfo(VkDevice*         replay_device,
                                    VulkanDeviceInfo* device_info,
                                    VulkanDeviceInfo* extant_device_info);

    /**
     * @brief If the option to serialize render passes is enabled, inject an execution barrier before each
     * render pass begin to ensure render passes execute in the same order as they were captured.
     */
    void MaybeInjectExecutionBarrier(const VulkanCommandBufferInfo* command_buffer_info) const;

    /**
     * @brief If the option to serialize compute and transfer operations is enabled, inject a memory barrier
     * before and after each compute dispatch to ensure compute and transfer operations do not overlap.
     */
    void MaybeInjectComputeTransferBarrier(const VulkanCommandBufferInfo* command_buffer_info) const;

    void ReleaseDeviceResources(const VulkanDeviceInfo* device_info);

  private:
    struct HardwareBufferInfo
    {
        format::HandleId memory_id;
        AHardwareBuffer* hardware_buffer;
    };

    struct HardwareBufferPlaneInfo
    {
        uint64_t capture_offset;
        uint64_t replay_offset;
        uint32_t capture_row_pitch;
        uint32_t replay_row_pitch;
        uint32_t height;
    };

    struct HardwareBufferMemoryInfo
    {
        AHardwareBuffer*                     hardware_buffer;
        format::HandleId                     device_id;
        bool                                 compatible_strides;
        std::vector<HardwareBufferPlaneInfo> plane_info;
    };

    typedef std::unordered_map<uint64_t, HardwareBufferInfo>               HardwareBufferMap;
    typedef std::unordered_map<format::HandleId, HardwareBufferMemoryInfo> HardwareBufferMemoryMap;

    /**
     * @brief   SkipPipelineCreationForCompileRequired will check 'original_result' and return true,
     *          if it matches VK_PIPELINE_COMPILE_REQUIRED. otherwise returns false and does nothing.
     *
     *          in case original_result == VK_PIPELINE_COMPILE_REQUIRED, all VkPipeline-handles contained in
     *          'pipelines' will be set to VK_NULL_HANDLE and a warning will be logged.
     *
     * @param   original_result     original return-value of a VkCreateXXXPipelines call
     * @param   pipelines           provided decoder containing pipeline-handles
     * @return  true if original_result == VK_PIPELINE_COMPILE_REQUIRED
     */
    static bool SkipPipelineCreationForCompileRequired(VkResult                          original_result,
                                                       HandlePointerDecoder<VkPipeline>* pipelines);

    // Captured shader group handles of a ray tracing pipeline, or nullptr if the capture has none.
    static const uint8_t* GetShaderGroupCaptureReplayHandles(const VulkanDeviceInfo* device_info,
                                                             format::HandleId        pipeline_id,
                                                             uint32_t                group_count);

    /**
     *
     * @brief   RemoveFailOnCompileRequiredFlags will check and remove potential
     *          'VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT' flags from an array of
     *          VkPipeline create-infos. Will log individual warnings for each removed flag.
     *
     */
    template <typename CreateInfo>
    static void RemoveFailOnCompileRequiredFlags(CreateInfo* create_infos, uint32_t create_info_count);

    /**
     * @brief   DestroyTrackedHandle handles synchronous or deferred destruction of Vulkan handles
     *          (e.g., VkPipeline, VkPipelineLayout, VkRenderPass, VkShaderModule) tracked across replay.
     *
     * If the handle is referenced by active asynchronous tasks (e.g. concurrent pipeline compilation),
     * destruction is deferred via DestroyAsyncHandle until all referencing tasks complete. Otherwise,
     * it is destroyed immediately.
     *
     * An optional PreDestroyHook can be provided to execute cleanup (such as destroying associated pipeline caches)
     * immediately before driver destruction.
     *
     * @tparam  InfoType            Object info wrapper struct (e.g., VulkanPipelineInfo)
     * @tparam  DestroyFunc         Vulkan API destroy function pointer type
     * @tparam  PreDestroyHook      Optional callable invoked with the resolved handle prior to driver destruction
     * @param   func                Vulkan API destroy function (e.g., vkDestroyPipeline)
     * @param   device_info         VulkanDeviceInfo struct for the owning logical device
     * @param   object_info         Object info struct containing the handle and capture ID
     * @param   pAllocator          Optional Vulkan allocation callbacks
     * @param   pre_destroy_hook    Optional callback invoked before calling func
     */
    template <typename InfoType, typename DestroyFunc, typename PreDestroyHook = std::nullptr_t>
    void DestroyTrackedHandle(DestroyFunc                                                func,
                              const VulkanDeviceInfo*                                    device_info,
                              const InfoType*                                            object_info,
                              const StructPointerDecoder<Decoded_VkAllocationCallbacks>* pAllocator,
                              PreDestroyHook                                             pre_destroy_hook = nullptr);

  private:
    util::platform::LibraryHandle                                            loader_handle_;
    PFN_vkGetInstanceProcAddr                                                get_instance_proc_addr_;
    PFN_vkCreateInstance                                                     create_instance_proc_;
    std::unordered_map<graphics::VulkanDispatchKey, PFN_vkGetDeviceProcAddr> get_device_proc_addrs_;
    std::unordered_map<graphics::VulkanDispatchKey, PFN_vkCreateDevice>      create_device_procs_;
    graphics::InstanceDispatchTablesMap                                      instance_tables_;
    graphics::DeviceDispatchTablesMap                                        device_tables_;
    std::unordered_map<format::HandleId, format::HandleId>                   device_phy_id_map_;
    std::shared_ptr<application::Application>                                application_;
    CommonObjectInfoTable*                                                   object_info_table_;
    bool                                                                     loading_trim_state_;
    bool                                                                     replaying_trimmed_capture_;
    SwapchainImageTracker                                                    swapchain_image_tracker_;
    HardwareBufferMap                                                        hardware_buffers_;
    HardwareBufferMemoryMap                                                  hardware_buffer_memory_info_;
    std::unique_ptr<ScreenshotController>                                    screenshot_controller_;
    // Declared after the controller: its destructor closes the JSON with the controller's frame count.
    std::unique_ptr<VulkanScreenshotJson> screenshot_json_;
    std::unique_ptr<VulkanSwapchain>      swapchain_;
    graphics::FpsInfo*                    fps_info_;
    VulkanDecoder*                        decoder_ = nullptr;

    std::once_flag wait_before_first_submit_flag_;

    VulkanPerDeviceContexts device_contexts_;

    util::ThreadPool main_thread_queue_;
    util::ThreadPool background_queue_;

    //! Asynchronous task and handle tracking:
    //! Multiple background compilation tasks can concurrently reference shared handles
    //! (e.g. VkPipelineLayout, VkRenderPass, VkShaderModule). Handles track the set of
    //! active async task IDs referencing them to maintain reference counts and allow
    //! synchronizing all referencing tasks prior to handle destruction.
    uint64_t                                            next_async_task_id_{ 1 };
    std::unordered_map<uint64_t, std::function<void()>> async_task_sync_fns_;

    //! Tracks active asynchronous tasks and deferred operations for a Vulkan handle
    struct AsyncTrackedHandle
    {
        //! Active async task IDs referencing this handle
        std::unordered_set<uint64_t> async_task_ids;

        //! Deferred action invoked on the main thread after all referencing async tasks complete
        std::function<void()> post_build_fn;
    };

    //! Maps a tracked handle ID to its active referencing async tasks and optional post-build callback.
    std::unordered_map<format::HandleId, AsyncTrackedHandle> async_tracked_handles_;

    // Imported semaphores are semaphores that are used to track external memory.
    // During replay, the external memory is not present (we have no Fds or handles to valid
    // data), so we ignore those semaphores when they are encountered.
    bool have_imported_semaphores_;

    // set once any vkCmdSetEvent/vkCmdResetEvent is recorded, gating the submit-time event-state walk
    bool track_event_state_ = false;

    // set once any device query op is recorded, gating the submit-time query-availability walk
    bool track_query_state_ = false;

    // Used to track if any shadow sync objects are active to avoid checking if not needed.
    // SHadowed objects are ignored when they would have been unsignaled (waited on).
    // [Currently set during a call to AcquireNextImage if the VkSurfaceKHR is VK_NULL_HANDLE.
    std::unordered_set<VkSemaphore> shadow_semaphores_;
    std::unordered_set<VkFence>     shadow_fences_;

    // Used to track allocated external memory if replay uses VkImportMemoryHostPointerInfoEXT
    std::unordered_map<VkDeviceMemory, std::pair<void*, size_t>> external_memory_;

    // Temporary data used by OverrideQueuePresentKHR
    std::vector<VkSwapchainKHR>             valid_swapchains_;
    std::vector<uint32_t>                   modified_image_indices_;
    std::vector<uint32_t>                   modified_device_masks_;
    std::vector<VkPresentRegionKHR>         modified_regions_;
    std::vector<VkPresentTimeGOOGLE>        modified_times_;
    std::unordered_set<VkSemaphore>         removed_semaphores_;
    std::unordered_set<uint32_t>            removed_swapchain_indices_;
    std::vector<uint32_t>                   capture_image_indices_;
    std::vector<VulkanSwapchainKHRInfo*>    swapchain_infos_;

    // faked extensions is a list of currently bypassed extensions.
    // goal is to allow replay when 'benign' extensions are missing during replay.
    std::vector<const char*> faked_extensions_;

    // option to override swapchain-image via debug-name
    format::HandleId present_override_image_id_ = format::kNullHandleId;

    // required for reverse lookup of handle-ids
    std::unordered_map<VkImage, format::HandleId> image_handle_id_map_;

    // Devices that already received their resource aliasing groups; a second set is ignored.
    std::unordered_set<format::HandleId> resource_aliasing_group_devices_;

    // Resource aliasing groups read from the operation annotation, still encoded, by capture device id.
    // A set stays here until its device is created.
    ResourceAliasingGroupsPayloads pending_resource_aliasing_groups_;

  protected:
    // Used by pipeline cache handling, there are the following two cases for the flag to be set:
    //
    //    1. Replay with command line option --opcd or --omit-pipeline-cache-data and some
    //       pipeline cache data was really omitted.
    //
    //    2. Replay without command line option --opcd or --omit-pipeline-cache-data and there is
    //       at least one vkCreatePipelineCache call with valid initial pipeline cache data and
    //       the initial cache data has no corresponding replay time cache data.
    bool omitted_pipeline_cache_data_;

    application::Application& GetApplication() { return *application_; }

    struct TrackedPipelineCache
    {
        const VulkanDeviceInfo* device_info{ nullptr };
        VkPipelineCache         vk_cache{ VK_NULL_HANDLE };
        bool                    write_to_file{ false };
    };

    std::unordered_map<format::HandleId, TrackedPipelineCache> tracked_pipeline_caches_;
    std::unordered_map<VkPipeline, format::HandleId>           pipeline_cache_correspondances_;

    bool            LoadPipelineCacheFromFile(format::HandleId id, std::vector<uint8_t>& cache_data);
    void            SavePipelineCachesToFile();
    void            SavePipelineCache(format::HandleId id, const TrackedPipelineCache& tracked_cache);
    VkPipelineCache CreateNewPipelineCache(const VulkanDeviceInfo* device_info, format::HandleId id);
    void            TrackNewPipelineCache(const VulkanDeviceInfo* device_info,
                                          format::HandleId        id,
                                          VkPipelineCache         pipelineCache,
                                          VkPipeline*             pipelines,
                                          size_t                  pipelineCount);
    void            DestroyAssociatedPipelineCache(const VulkanDeviceInfo* device_info, VkPipeline pipeline);

    const bool save_pipeline_caches_to_file;
    const bool load_pipeline_caches_from_file;
    const bool load_save_caches_in_same_file;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_REPLAY_CONSUMER_BASE_H
