/*
** Copyright (c) 2024 LunarG, Inc.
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

#ifndef GFXRECON_DECODE_VULKAN_ADDRESS_REPLACER_H
#define GFXRECON_DECODE_VULKAN_ADDRESS_REPLACER_H

#include <memory>
#include <optional>
#include <set>
#include <span>

#include "util/linear_hashmap.h"
#include "decode/common_object_info_table.h"
#include "decode/vulkan_device_address_tracker.h"
#include "decode/vulkan_temporary_objects.h"
#include "graphics/vulkan_injected_calls.h"
#include "graphics/vulkan_semaphore_util.h"
#include "graphics/vulkan_shader_group_handle.h"
#include "format/platform_types.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

/**
 * @brief   VulkanAddressReplacer can be used to check and potentially sanitize input-parameters for various cases.
 *
 * All internal Vulkan-API calls performed by this class are replay-injected, i.e. have no corresponding
 * block in the capture file, and are marked internally via graphics::VulkanInjectedDeviceCalls scopes.
 */
class VulkanAddressReplacer
{
  public:
    VulkanAddressReplacer() = default;

    VulkanAddressReplacer(const VulkanDeviceInfo*                    device_info,
                          const graphics::VulkanInjectedDeviceCalls& injected_calls,
                          const graphics::VulkanInstanceTable*       instance_table,
                          decode::CommonObjectInfoTable&             object_table);

    //! prevent copying
    VulkanAddressReplacer(const VulkanAddressReplacer&) = delete;

    //! allow moving
    VulkanAddressReplacer(VulkanAddressReplacer&& other) noexcept = default;

    ~VulkanAddressReplacer();

    /**
     * @brief   Set raytracing-related properties
     *
     * @param   physical_device_info    a physical-device info struct.
     */
    void SetRaytracingProperties(const decode::VulkanPhysicalDeviceInfo* physical_device_info);

    /**
     * @brief   UpdateBufferAddresses will replace buffer-device-addresses in gpu-memory,
     *          at locations pointed to by @param addresses.
     *
     * Replacement will be performed using a compute-dispatch.
     * Depending on scenario this dispatch will be submitted differently:
     *
     * 1) in case 'command_buffer_info' is not nullptr and 'wait_semaphores' is std::nullopt:
     * - Inject the dispatch into 'command_buffer_info'
     *
     * 2) in case 'command_buffer_info' is not nullptr and wait-semaphores were provided (can be an empty span):
     * - Submit the dispatch with a separate submission, wait on semaphores and return a signal-semaphore
     *   for that queue-submission. 'command_buffer_info' will merely be used to track lifetime of internal assets.
     *
     * 3) lastly, if command_buffer_info' is a nullptr:
     * - submit the dispatch locally, sync via internal fence
     *
     * @param   command_buffer_info  optional VulkanCommandBufferInfo* or nullptr
     * @param   addresses_to_replace span of device-addresses
     * @param   address_tracker      const reference to a VulkanDeviceAddressTracker, used for mapping device-addresses
     * @param   wait_semaphores      optional span of (timeline) wait-semaphores, along with their wait-values
     * @return  an optional Semaphore that will be signaled or VK_NULL_HANDLE
     */
    graphics::VulkanSemaphore
    UpdateBufferAddresses(const VulkanCommandBufferInfo*                      command_buffer_info,
                          const std::span<VkDeviceAddress>                    addresses_to_replace,
                          const decode::VulkanDeviceAddressTracker&           address_tracker,
                          std::optional<std::span<graphics::VulkanSemaphore>> wait_semaphores = std::nullopt);

  private:
    /**
     * @brief   'ResolveBufferAddresses' can be used to identify buffers which are referenced
     *          by buffer-device-addresses.
     *
     * This routine allows resolving pointer-chains (to some degree) and identify additional BDA-locations
     * that require address remapping/replacement.
     *
     * @param   command_buffer_info a provided command_buffer_info containing locations to resolve
     * @param   address_tracker     const reference to a VulkanDeviceAddressTracker, used for mapping device-addresses
     */
    void ResolveBufferAddresses(VulkanCommandBufferInfo*                  command_buffer_info,
                                const decode::VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   `ResolveBufferAddresses` can be used to identify buffers which are referenced
     *          by buffer-device-addresses.
     *
     * @param   command_buffers     a provided vector of VulkanCommandBufferInfo* containing locations to resolve
     * @param   address_tracker     const reference to a VulkanDeviceAddressTracker
     * @return  a pair with a vector, containing all device-addresses that require replacement, and a pointer to the
     * first command-buffer-info that was used to discover those addresses.
     */
    std::pair<std::vector<VkDeviceAddress>, const VulkanCommandBufferInfo*>
    ResolveBufferAddresses(std::vector<VulkanCommandBufferInfo*> command_buffers,
                           const VulkanDeviceAddressTracker&     address_tracker);

    std::vector<VulkanCommandBufferInfo*> GetCommandBufferInfosFromSubmitInfo(Decoded_VkSubmitInfo& submit_info);
    std::vector<VulkanCommandBufferInfo*> GetCommandBufferInfosFromSubmitInfo(Decoded_VkSubmitInfo2& submit_info2);

  public:
    std::pair<std::vector<VkDeviceAddress>, const VulkanCommandBufferInfo*>
    ResolveBufferAddresses(Decoded_VkSubmitInfo& submit_info, const VulkanDeviceAddressTracker& address_tracker);

    std::pair<std::vector<VkDeviceAddress>, const VulkanCommandBufferInfo*>
    ResolveBufferAddresses(Decoded_VkSubmitInfo2& submit_info2, const VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   ProcessCmdPushConstants will check and potentially correct input-parameters to 'vkCmdPushConstants',
     *          replacing any used buffer-device-addresses in-place.
     *          Addresses are mapped from the captured data tracked in 'command_buffer_info->push_constants'.
     *          Addresses in buffers referenced by push-constants are replaced using an injected compute-dispatch,
     *          or before submit when inside a rendering-scope.
     *
     * @param   command_buffer_info a provided VulkanCommandBufferInfo*, already tracking the pushed range
     * @param   offset              data offset
     * @param   size                data size
     * @param   data                provided pointer to push-constant data
     * @param   address_tracker     const reference to a VulkanDeviceAddressTracker, used for mapping device-addresses
     */
    void ProcessCmdPushConstants(VulkanCommandBufferInfo*                  command_buffer_info,
                                 uint32_t                                  offset,
                                 uint32_t                                  size,
                                 void*                                     data,
                                 const decode::VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   ProcessCmdBindPipeline patches any previously recorded push-constant data that may contain
     *          unresolved capture-time buffer-device-addresses.
     *          this is necessary when vkCmdPushConstants was called before vkCmdBindPipeline and a no-op otherwise.
     *          Patching is achieved by injected a corrective vkCmdPushConstants into the command buffer.
     *
     * @param   command_buffer_info a provided VulkanCommandBufferInfo*
     * @param   bind_point          bind-point of the newly bound pipeline
     * @param   address_tracker     const reference to a VulkanDeviceAddressTracker, used for mapping device-addresses
     */
    void ProcessCmdBindPipeline(VulkanCommandBufferInfo*                  command_buffer_info,
                                VkPipelineBindPoint                       bind_point,
                                const decode::VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   ProcessCmdBindDescriptorSets will check the bound descriptor-sets for presence of buffer-references
     *          and collect all addresses that will require replacement.
     *
     * The collected VkDeviceAddresses will be stored in @param command_buffer_info and depending on situation:
     *
     * a) if @param command_buffer_info is currently recording commands inside a renderpass:
     * - keep the data, defer replacement until QueueSubmit
     *
     * b) if @param command_buffer_info is outside any renderpass:
     * - consume collected addresses, inject call to UpdateBufferAddresses() into @param command_buffer_info
     *
     * @param   command_buffer_info a provided const VulkanCommandBufferInfo*
     * @param   pipelineBindPoint   the pipeline bind-point
     * @param   firstSet            index of first set
     * @param   descriptorSetCount  number of descriptor-sets
     * @param   pDescriptorSets     provided HandlePointerDecoder, containing descriptor-sets
     * @param   address_tracker     reference to a VulkanDeviceAddressTracker, used for mapping device-addresses
     *                              and storing newly created addresses
     */
    void ProcessCmdBindDescriptorSets(VulkanCommandBufferInfo*               command_buffer_info,
                                      VkPipelineBindPoint                    pipelineBindPoint,
                                      uint32_t                               firstSet,
                                      uint32_t                               descriptorSetCount,
                                      HandlePointerDecoder<VkDescriptorSet>* pDescriptorSets,
                                      decode::VulkanDeviceAddressTracker&    address_tracker);

    /**
     * @brief   ProcessCmdTraceRays will check and potentially correct input-parameters to 'vkCmdTraceRays',
     *          like buffer-device-addresses and shader-group-handles.
     *
     * Depending on capture- and replay-device-properties one of the following strategies will be used:
     *
     * if the shader-binding-table (SBT) layout is compatible and group-handles are also valid:
     * - happy day, nothing to do!
     *
     * if the shader-binding-table (SBT) layout is compatible, but group-handles are invalid:
     * - Apply in-place correction of group-handles contained in SBT
     *
     * if the shader-binding-table (SBT) layout is not compatible:
     * - Create a shadow-SBT matching the replay-device's layout, map/copy group-handles to that, adjust input-addresses
     *
     * @param command_buffer_info   a provided VulkanCommandBufferInfo
     * @param raygen_sbt            ray-generation sbt
     * @param miss_sbt              ray-miss sbt
     * @param hit_sbt               ray-hit sbt
     * @param callable_sbt          ray-callable sbt
     * @param address_tracker       const reference to a VulkanDeviceAddressTracker, used for mapping device-addresses
     * @param group_handle_map      a map from capture- to replay-time group-handles
     */
    void ProcessCmdTraceRays(
        const VulkanCommandBufferInfo*                                                              command_buffer_info,
        VkStridedDeviceAddressRegionKHR*                                                            raygen_sbt,
        VkStridedDeviceAddressRegionKHR*                                                            miss_sbt,
        VkStridedDeviceAddressRegionKHR*                                                            hit_sbt,
        VkStridedDeviceAddressRegionKHR*                                                            callable_sbt,
        const decode::VulkanDeviceAddressTracker&                                                   address_tracker,
        const std::unordered_map<graphics::shader_group_handle_t, graphics::shader_group_handle_t>& group_handle_map);

    /**
     * @brief   ProcessCmdBuildAccelerationStructuresKHR will check
     *          and potentially correct input-parameters to 'vkCmdBuildAccelerationStructuresKHR'
     *
     * Depending on capture- and replay-device-properties this includes the following:
     *
     * if replaying on same device/driver using the default-allocator (no -m rebind):
     * - happy day, nothing to do!
     *
     * if replaying on a different device/driver and/or using the rebind-allocator (via -m rebind):
     * - remap buffer-device-addresses for triangle-, aabb- and instance-geometries referenced in `build_geometry_infos`
     * - check buffer-sizes for acceleration-structures and scratch-buffers
     *      - if necessary, create shadow acceleration-structures and -buffers, adjust references
     * - apply in-place correction of acceleration-structure device-addresses referenced by top-level builds
     *
     * @param command_buffer_info   a provided VulkanCommandBufferInfo
     * @param info_count            number of elements in 'build_geometry_infos'
     * @param build_geometry_infos  provided array of VkAccelerationStructureBuildGeometryInfoKHR
     * @param build_range_infos     provided array of VkAccelerationStructureBuildRangeInfoKHR*
     * @param address_tracker       reference to a VulkanDeviceAddressTracker, used for mapping device-addresses
     *                              and potentially update tracked information
     * @param clone_command_buffers command buffers that also record this build, e.g. dump-resources clones
     */
    void ProcessCmdBuildAccelerationStructuresKHR(const VulkanCommandBufferInfo*               command_buffer_info,
                                                  uint32_t                                     info_count,
                                                  VkAccelerationStructureBuildGeometryInfoKHR* build_geometry_infos,
                                                  VkAccelerationStructureBuildRangeInfoKHR**   build_range_infos,
                                                  decode::VulkanDeviceAddressTracker&          address_tracker,
                                                  std::span<const VkCommandBuffer> clone_command_buffers = {});

    /**
     * @brief   ProcessCmdCopyAccelerationStructuresKHR will check
     *          and potentially correct input-parameters to 'vkCmdCopyAccelerationStructuresKHR'
     *
     * @param   info                a provided VkCopyAccelerationStructureInfoKHR*
     * @param   address_tracker     const reference to a VulkanDeviceAddressTracker, used for mapping device-addresses
     */
    void ProcessCmdCopyAccelerationStructuresKHR(VkCopyAccelerationStructureInfoKHR*       info,
                                                 const decode::VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   ProcessCmdWriteAccelerationStructuresPropertiesKHR will check
     *          and potentially correct input-parameters to 'vkCmdWriteAccelerationStructuresPropertiesKHR'
     *
     * @param   count                   element count in acceleration_structures
     * @param   acceleration_structures provided array of VkAccelerationStructureKHR-handles
     * @param   query_type              the query's type
     * @param   pool                    provided VkQuerypool handle
     * @param   first_query             index of first query
     * @param   address_tracker         const reference to a VulkanDeviceAddressTracker,
     *                                  used for mapping device-addresses
     */
    void ProcessCmdWriteAccelerationStructuresPropertiesKHR(uint32_t                    count,
                                                            VkAccelerationStructureKHR* acceleration_structures,
                                                            VkQueryType                 query_type,
                                                            VkQueryPool                 pool,
                                                            uint32_t                    first_query,
                                                            const decode::VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   ProcessUpdateDescriptorSets will check
     *          and potentially correct input-parameters to 'vkUpdateDescriptorSets'
     *
     * @param   descriptor_write_count  element count in descriptor_writes
     * @param   descriptor_writes       provided array of VkWriteDescriptorSet
     * @param   descriptor_copy_count   element count in descriptor_copies
     * @param   descriptor_copies       provided array of VkCopyDescriptorSet
     * @param   address_tracker         const reference to a VulkanDeviceAddressTracker,
     *                                  used for mapping device-addresses
     */
    void ProcessUpdateDescriptorSets(uint32_t                                  descriptor_write_count,
                                     VkWriteDescriptorSet*                     descriptor_writes,
                                     uint32_t                                  descriptor_copy_count,
                                     VkCopyDescriptorSet*                      descriptor_copies,
                                     const decode::VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   ProcessGeneratedCommandsInfoEXT will check
     *          and potentially correct device addresses in VkGeneratedCommandsInfoEXT
     *
     * @param   pGeneratedCommandsInfo  structure to replace device addresses in
     * @param   address_tracker         const reference to a VulkanDeviceAddressTracker,
     *                                  used for mapping device-addresses
     */
    void ProcessGeneratedCommandsInfoEXT(VkGeneratedCommandsInfoEXT*               pGeneratedCommandsInfo,
                                         const decode::VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   ProcessGetQueryPoolResults will check for running queries and attempt to extract information
     *          about acceleration-structure compactions-sizes.
     *
     * Should be run after vkGetQueryPoolResults has returned.
     *
     * @param   device      a VkDevice handle
     * @param   query_pool  a VkQueryPool handle
     * @param   firstQuery  index for first query
     * @param   queryCount  number of queries
     * @param   dataSize    datasize in bytes
     * @param   pData       provided data-pointer
     * @param   stride      provided stride in bytes
     * @param   flags       query result-flags
     */
    void ProcessGetQueryPoolResults(VkDevice           device,
                                    VkQueryPool        query_pool,
                                    uint32_t           firstQuery,
                                    uint32_t           queryCount,
                                    size_t             dataSize,
                                    void*              pData,
                                    VkDeviceSize       stride,
                                    VkQueryResultFlags flags);

    /**
     * @brief   Process information contained in a metadata-block in order to build acceleration-structures.
     *
     * Will use an internal command-buffer, submit work to a VkQueue and perform host-synchronization.
     *
     * @param   info_count              element count in 'geometry_infos'
     * @param   geometry_infos          provided array of VkAccelerationStructureBuildGeometryInfoKHR
     * @param   range_infos             provided array of pointers to VkAccelerationStructureBuildRangeInfoKHR
     * @param   address_tracker         const reference to a VulkanDeviceAddressTracker
     */
    void
    ProcessBuildVulkanAccelerationStructuresMetaCommand(uint32_t                                     info_count,
                                                        VkAccelerationStructureBuildGeometryInfoKHR* geometry_infos,
                                                        VkAccelerationStructureBuildRangeInfoKHR**   range_infos,
                                                        decode::VulkanDeviceAddressTracker&          address_tracker);

    /**
     * @brief   Process information contained in a metadata-block in order to copy acceleration-structures.
     *
     * @param   info_count      element count in 'copy_infos'
     * @param   copy_infos      provided array of VkCopyAccelerationStructureInfoKHR
     * @param   address_tracker const reference to a VulkanDeviceAddressTracker
     */
    void ProcessCopyVulkanAccelerationStructuresMetaCommand(uint32_t                                  info_count,
                                                            VkCopyAccelerationStructureInfoKHR*       copy_infos,
                                                            const decode::VulkanDeviceAddressTracker& address_tracker);
    /**
     * @brief   Process information contained in a metadata-block in order to issue a query on internal an query-pool.
     *
     * Will use an internal command-buffer, submit work to a VkQueue and perform host-synchronization.
     *
     * @param   query_type              type of query
     * @param   acceleration_structure  provided acceleration-structure handle
     */
    void ProcessVulkanAccelerationStructuresWritePropertiesMetaCommand(
        VkQueryType                               query_type,
        VkAccelerationStructureKHR                acceleration_structure,
        const decode::VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   DestroyShadowResources should be called upon destruction of a VkAccelerationStructureKHR-handle,
     *          allowing this class to free potential resources associated with it.
     *
     * @param   acceleration_structure_info  a provided VulkanAccelerationStructureKHRInfo struct
     */
    void DestroyShadowResources(const VulkanAccelerationStructureKHRInfo* acceleration_structure_info);

    /**
     * @brief   DestroyShadowResources should be called upon destruction of a VkBuffer-handle,
     *          allowing this class to free potential resources associated with it.
     *
     * @param   buffer_info  a provided VulkanBufferInfo struct
     */
    void DestroyShadowResources(const VulkanBufferInfo* buffer_info, const VulkanDeviceAddressTracker& address_tracker);

    /**
     * @brief   DestroyShadowResources should be called upon destruction of provided VkCommandBuffer handle,
     *          allowing this class to free potential resources associated with it.
     *
     * @param   handle  a provided VkCommandBuffer handle
     */
    void DestroyShadowResources(VkCommandBuffer handle);

  private:
    struct buffer_context_t
    {
        TemporaryBuffer                             temp_buffer;
        VkDeviceMemory                              device_memory = VK_NULL_HANDLE;
        decode::VulkanResourceAllocator::MemoryData memory_data{};

        uint32_t        num_bytes      = 0;
        VkDeviceAddress device_address = 0;

        // Points into the mapped allocation, shifted by the same amount device_address was aligned by
        void*       mapped_data = nullptr;
        std::string name;

        buffer_context_t()                                   = default;
        buffer_context_t(const buffer_context_t&)            = delete;
        buffer_context_t& operator=(const buffer_context_t&) = delete;
        buffer_context_t(buffer_context_t&& other) noexcept;
        buffer_context_t& operator=(buffer_context_t&& other) noexcept;
        ~buffer_context_t();
        void swap(buffer_context_t& other) noexcept;
    };

    struct pipeline_context_t
    {
        buffer_context_t input_handle_buffer  = {};
        buffer_context_t output_handle_buffer = {};

        //! this can hold either a linear hashmap or a sorted array of key/value pairs
        buffer_context_t storage_array = {};
    };

    struct acceleration_structure_asset_t
    {
        VkAccelerationStructureKHR handle  = VK_NULL_HANDLE;
        VkDeviceAddress            address = 0;
        VkDeviceSize               size    = 0;
        buffer_context_t           storage = {};
        buffer_context_t           scratch = {};

        //! the acceleration-structure this asset was created for, used to detect stale entries after address-reuse
        VkAccelerationStructureKHR origin_handle = VK_NULL_HANDLE;

        VkDevice                                           device = VK_NULL_HANDLE;
        std::optional<graphics::VulkanInjectedDeviceCalls> injected_calls;
        ~acceleration_structure_asset_t();
    };

    struct bda_element_t
    {
        VkDeviceAddress capture_address = 0;
        VkDeviceAddress replay_address  = 0;
        VkDeviceSize    size            = 0;
        bool            operator<(const bda_element_t& other) const { return capture_address < other.capture_address; }
    };

    struct submit_asset_t
    {
        // members required for cleanup
        VkDevice                                           device       = VK_NULL_HANDLE;
        VkCommandPool                                      command_pool = VK_NULL_HANDLE;
        std::optional<graphics::VulkanInjectedDeviceCalls> injected_calls;

        // actual payload
        VkCommandBuffer           command_buffer = VK_NULL_HANDLE;
        VkFence                   fence          = VK_NULL_HANDLE;
        graphics::VulkanSemaphore signal_semaphore{ VK_NULL_HANDLE };

        submit_asset_t()                      = default;
        submit_asset_t(const submit_asset_t&) = delete;
        submit_asset_t(submit_asset_t&& other) noexcept;
        submit_asset_t& operator=(submit_asset_t other);
        ~submit_asset_t();
        void swap(submit_asset_t& other) noexcept;
    };

    [[nodiscard]] bool init_pipeline();

    [[nodiscard]] bool init_queue_assets();

    //! lazily create the acceleration-structure compacted-size query-pool (only used by AS-compaction).
    [[nodiscard]] bool init_as_compact_query_pool();

    //! create or grow the global hashmap, providing space for 'num_addresses' additional entries.
    [[nodiscard]] bool update_global_hashmap(VkCommandBuffer command_buffer, size_t num_addresses);

    //! replace addresses in push-constant 'data' as used by a pipeline, collect addresses in referenced buffers
    void process_push_constants(const VulkanCommandBufferInfo*                   command_buffer_info,
                                format::HandleId                                 pipeline_id,
                                uint32_t                                         offset,
                                uint32_t                                         size,
                                void*                                            data,
                                const VulkanDeviceAddressTracker&                address_tracker,
                                std::set<VulkanCommandBufferInfo::AddressRange>& chain_locations) const;

    //! replace addresses in buffers referenced by push-constants
    void replace_push_constant_chains(VulkanCommandBufferInfo*                               command_buffer_info,
                                      const std::set<VulkanCommandBufferInfo::AddressRange>& chain_locations,
                                      const VulkanDeviceAddressTracker&                      address_tracker);

    //! records the replacement into command_buffer_info's command buffer and into each of clone_command_buffers
    void run_compute_replace(const VulkanCommandBufferInfo*    command_buffer_info,
                             const std::span<VkDeviceAddress>  addresses,
                             const VulkanDeviceAddressTracker& address_tracker,
                             VkPipelineStageFlags              sync_stage,
                             std::span<const VkCommandBuffer>  clone_command_buffers = {});

    [[nodiscard]] bool create_buffer(buffer_context_t&  buffer_context,
                                     size_t             num_bytes,
                                     uint32_t           usage_flags   = 0,
                                     uint32_t           min_alignment = 0,
                                     bool               use_host_mem  = true,
                                     const std::string& name          = "GFXR VulkanAddressReplacer Buffer") const;

    [[nodiscard]] bool create_acceleration_asset(acceleration_structure_asset_t& as_asset,
                                                 VkAccelerationStructureTypeKHR  type,
                                                 size_t                          num_buffer_bytes,
                                                 size_t                          num_scratch_bytes);

    [[nodiscard]] bool create_submit_asset(submit_asset_t& submit_asset);

    void barrier(VkCommandBuffer      command_buffer,
                 VkBuffer             buffer,
                 VkPipelineStageFlags src_stage,
                 VkAccessFlags        src_access,
                 VkPipelineStageFlags dst_stage,
                 VkAccessFlags        dst_access) const;

    bool swap_acceleration_structure_handle(VkAccelerationStructureKHR&               handle,
                                            const decode::VulkanDeviceAddressTracker& address_tracker);

    // unique_ptr (rather than std::optional) so the defaulted move disengages
    // the moved-from replacer, whose destructor then skips teardown.
    std::unique_ptr<graphics::VulkanInjectedDeviceCalls>           device_table_;
    decode::CommonObjectInfoTable*                                 object_table_              = nullptr;
    VkPhysicalDeviceMemoryProperties                               capture_memory_properties_ = {};
    std::optional<VkPhysicalDeviceRayTracingPipelinePropertiesKHR> capture_ray_properties_{}, replay_ray_properties_{};
    std::optional<VkPhysicalDeviceAccelerationStructurePropertiesKHR> replay_acceleration_structure_properties_{};
    bool                                                              valid_sbt_alignment_ = true;

    const decode::VulkanPhysicalDeviceInfo* physical_device_info_ = nullptr;
    VkDevice                                device_               = VK_NULL_HANDLE;
    decode::VulkanResourceAllocator*        resource_allocator_   = nullptr;

    // common layout used for all pipelines
    VkPipelineLayout pipeline_layout_ = VK_NULL_HANDLE;

    // pipeline dealing with shader-binding-table (SBT), replacing group-handles
    VkPipeline pipeline_sbt_ = VK_NULL_HANDLE;

    // pipeline dealing with buffer-device-addresses (BDA), replacing addresses
    VkPipeline pipeline_bda_ = VK_NULL_HANDLE;

    // pipeline enabling rehashing buffer-device-addresses (BDA), utility
    VkPipeline pipeline_bda_rehash_ = VK_NULL_HANDLE;

    // required assets for submitting (meta-)commands that do not provide an existing command-buffer
    VkCommandPool  command_pool_ = VK_NULL_HANDLE;
    VkQueryPool    query_pool_   = VK_NULL_HANDLE;
    VkQueue        queue_        = VK_NULL_HANDLE;
    submit_asset_t submit_asset_ = {};

    util::linear_hashmap<graphics::shader_group_handle_t, graphics::shader_group_handle_t> hashmap_sbt_;
    std::unordered_map<VkCommandBuffer, buffer_context_t>                                  shadow_sbt_map_;

    std::vector<bda_element_t> storage_bda_binary_;

    // storage- and control-buffers for a global hashmap acting as address-filter
    buffer_context_t hashmap_storage_bda_binary_       = {};
    buffer_context_t hashmap_control_block_bda_binary_ = {};
    uint32_t         hashmap_capacity_bda_binary_      = 0;

    // previous storage-buffers, submitted dispatches might still use those
    std::vector<buffer_context_t> hashmap_retired_storage_bda_binary_;

    // pipeline-contexts per command-buffer
    std::unordered_map<VkCommandBuffer, std::vector<pipeline_context_t>> pipeline_context_map_;

    // resources related to acceleration-structures
    std::unordered_map<VkDeviceAddress, acceleration_structure_asset_t> shadow_as_map_;

    // too-small shadow-structures that may still be in use, freed when the acceleration-structure is destroyed
    std::unordered_map<VkAccelerationStructureKHR, std::vector<decltype(shadow_as_map_)::node_type>>
        retired_shadow_as_map_;

    // replacement scratch-buffers for builds only lacking a usable scratch-buffer
    std::unordered_map<VkAccelerationStructureKHR, buffer_context_t> shadow_scratch_map_;

    // currently running compaction queries. pool -> AS -> query-pool-index
    std::unordered_map<VkQueryPool, std::unordered_map<VkAccelerationStructureKHR, uint32_t>> as_compact_queries_;
    std::unordered_map<VkAccelerationStructureKHR, VkDeviceSize>                              as_compact_sizes_;

    // submit_assets per command-buffer (required when UpdateAddresses can't be injected directly)
    std::unordered_map<VkCommandBuffer, submit_asset_t> submit_asset_map_;

    // required function pointers
    PFN_vkGetBufferDeviceAddress       get_device_address_fn_             = nullptr;
    PFN_vkGetPhysicalDeviceProperties2 get_physical_device_properties_fn_ = nullptr;
    PFN_vkSetDebugUtilsObjectNameEXT   set_debug_utils_object_name_fn_    = nullptr;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_ADDRESS_REPLACER_H
