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

#include "graphics/vulkan_injected_calls.h"
#include "graphics/vulkan_util.h"
#include "graphics/vulkan_struct_get_pnext.h"
#include "decode/vulkan_address_replacer.h"
#include "decode/vulkan_address_replacer_shaders.h"
#include "util/callbacks.h"
#include "util/alignment_utils.h"
#include "util/logging.h"
#include "generated/generated_vulkan_struct_decoders.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

//! RAII helper submit a command-buffer to a queue and synchronize via fence
struct QueueSubmitHelper
{
    const graphics::VulkanInjectedDeviceCalls* device_table   = nullptr;
    VkDevice                                   device         = VK_NULL_HANDLE;
    VkCommandBuffer                            command_buffer = VK_NULL_HANDLE;
    VkFence                                    fence          = VK_NULL_HANDLE;
    VkQueue                                    queue          = VK_NULL_HANDLE;

    QueueSubmitHelper()                         = default;
    QueueSubmitHelper(const QueueSubmitHelper&) = delete;
    QueueSubmitHelper(QueueSubmitHelper&& other) noexcept : QueueSubmitHelper() { swap(other); }

    QueueSubmitHelper& operator=(QueueSubmitHelper other)
    {
        swap(other);
        return *this;
    }
    QueueSubmitHelper(const graphics::VulkanInjectedDeviceCalls* device_table_,
                      VkDevice                                   device_,
                      VkCommandBuffer                            command_buffer_,
                      VkQueue                                    queue_,
                      VkFence                                    fence_) :
        device_table(device_table_),
        device(device_), command_buffer(command_buffer_), fence(fence_), queue(queue_)
    {
        auto injected = device_table_->Open();
        injected->ResetFences(device, 1, &fence);

        VkCommandBufferBeginInfo command_buffer_begin_info;
        command_buffer_begin_info.sType            = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        command_buffer_begin_info.pNext            = nullptr;
        command_buffer_begin_info.flags            = 0;
        command_buffer_begin_info.pInheritanceInfo = nullptr;
        injected.BeginCommandBuffer(command_buffer, &command_buffer_begin_info, __func__);
    }

    ~QueueSubmitHelper()
    {
        if (device_table != nullptr)
        {
            auto injected = device_table->Open();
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

            // submit
            injected->QueueSubmit(queue, 1, &submit_info, fence);

            // sync
            injected->WaitForFences(device, 1, &fence, VK_TRUE, std::numeric_limits<uint64_t>::max());
        }
    }

    void swap(QueueSubmitHelper& other) noexcept
    {
        std::swap(device_table, other.device_table);
        std::swap(device, other.device);
        std::swap(command_buffer, other.command_buffer);
        std::swap(fence, other.fence);
        std::swap(queue, other.queue);
    }
};

//! this struct groups data for an array in gpu-memory (either host- or device-visible)
//! it's purpose is to serve as storage for sorted arrays (used for binary searches) or as linear hashmap-storage.
struct gpu_array_t
{
    VkDeviceAddress storage  = 0;
    uint32_t        size     = 0;
    uint32_t        capacity = 0;
};

//! parameter-struct passed to SBT-replacer compute-shaders
struct replacer_params_sbt_t
{
    gpu_array_t hashmap = {};

    // input-/output-arrays can be identical when sbt-alignments/strides match
    VkDeviceAddress input_handles  = 0;
    VkDeviceAddress output_handles = 0;
    uint32_t        num_handles    = 0;
};

//! parameter-struct passed to BDA-replacer compute-shaders
struct replacer_params_bda_t
{
    // sorted(!) array of bda_element_t, used for mapping device-address from capture -> replay.
    gpu_array_t address_array = {};

    // storage-buffer for a hashmap-control-block (gpu_array_t), caches addresses that have already been replaced
    VkDeviceAddress address_blacklist = 0;

    // addresses are replaced in-place, input- and output-arrays are identical
    VkDeviceAddress input_handles  = 0;
    VkDeviceAddress output_handles = 0;
    uint32_t        num_handles    = 0;
};

decode::VulkanAddressReplacer::buffer_context_t::buffer_context_t(buffer_context_t&& other) noexcept
{
    swap(other);
}

decode::VulkanAddressReplacer::buffer_context_t&
decode::VulkanAddressReplacer::buffer_context_t::operator=(buffer_context_t&& other) noexcept
{
    swap(other);
    return *this;
}

void decode::VulkanAddressReplacer::buffer_context_t::swap(buffer_context_t& other) noexcept
{
    std::swap(temp_buffer, other.temp_buffer);
    std::swap(device_memory, other.device_memory);
    std::swap(memory_data, other.memory_data);
    std::swap(num_bytes, other.num_bytes);
    std::swap(device_address, other.device_address);
    std::swap(mapped_data, other.mapped_data);
    std::swap(name, other.name);
}

decode::VulkanAddressReplacer::buffer_context_t::~buffer_context_t()
{
    // TemporaryBuffer holds only the VkBuffer, so the allocation it was bound to is freed here.  The
    // allocator-internal calls below all open their own replay-injected scope.
    decode::VulkanResourceAllocator* allocator = temp_buffer.allocator;

    if (allocator != nullptr)
    {
        if (mapped_data != nullptr)
        {
            allocator->UnmapResourceMemoryDirect(temp_buffer.resource_data);
            mapped_data = nullptr;
        }

        temp_buffer.Destroy();

        if (device_memory != VK_NULL_HANDLE)
        {
            allocator->FreeMemoryDirect(device_memory, nullptr, memory_data);
            device_memory = VK_NULL_HANDLE;
        }
    }
}

decode::VulkanAddressReplacer::acceleration_structure_asset_t::~acceleration_structure_asset_t()
{
    if (handle != VK_NULL_HANDLE && injected_calls.has_value() && device != VK_NULL_HANDLE)
    {
        auto injected = injected_calls->Open();
        injected->DestroyAccelerationStructureKHR(device, handle, nullptr);
    }
}

decode::VulkanAddressReplacer::submit_asset_t::submit_asset_t(submit_asset_t&& other) noexcept : submit_asset_t()
{
    swap(other);
}

decode::VulkanAddressReplacer::submit_asset_t&
decode::VulkanAddressReplacer::submit_asset_t::operator=(submit_asset_t other)
{
    swap(other);
    return *this;
}

void decode::VulkanAddressReplacer::submit_asset_t::swap(submit_asset_t& other) noexcept
{
    std::swap(device, other.device);
    std::swap(command_pool, other.command_pool);
    std::swap(command_buffer, other.command_buffer);
    std::swap(fence, other.fence);
    std::swap(signal_semaphore, other.signal_semaphore);
    std::swap(injected_calls, other.injected_calls);
}

decode::VulkanAddressReplacer::submit_asset_t::~submit_asset_t()
{
    if (device != VK_NULL_HANDLE && injected_calls.has_value())
    {
        auto injected = injected_calls->Open();
        if (fence != VK_NULL_HANDLE)
        {
            injected->DestroyFence(device, fence, nullptr);
        }
        if (command_buffer != VK_NULL_HANDLE)
        {
            injected->FreeCommandBuffers(device, command_pool, 1, &command_buffer);
        }
        if (signal_semaphore.semaphore != VK_NULL_HANDLE)
        {
            injected->DestroySemaphore(device, signal_semaphore.semaphore, nullptr);
        }
    }
}

VulkanAddressReplacer::VulkanAddressReplacer(const VulkanDeviceInfo*                    device_info,
                                             const graphics::VulkanInjectedDeviceCalls& injected_calls,
                                             const graphics::VulkanInstanceTable*       instance_table,
                                             decode::CommonObjectInfoTable&             object_table) :
    device_table_(std::make_unique<graphics::VulkanInjectedDeviceCalls>(injected_calls)),
    object_table_(&object_table)
{
    GFXRECON_ASSERT(device_info != nullptr && instance_table != nullptr);

    auto injected = device_table_->Open();

    physical_device_info_ = object_table.GetVkPhysicalDeviceInfo(device_info->parent_id);
    GFXRECON_ASSERT(physical_device_info_ != nullptr);
    device_                = device_info->handle;
    resource_allocator_    = device_info->allocator.get();
    get_device_address_fn_ = physical_device_info_->parent_info.api_version >= VK_API_VERSION_1_2
                                 ? injected.GetTable()->GetBufferDeviceAddress
                                 : injected.GetTable()->GetBufferDeviceAddressKHR;

    get_physical_device_properties_fn_ = instance_table->GetPhysicalDeviceProperties2;
    set_debug_utils_object_name_fn_    = reinterpret_cast<PFN_vkSetDebugUtilsObjectNameEXT>(
        injected->GetDeviceProcAddr(device_, "vkSetDebugUtilsObjectNameEXT"));
    SetRaytracingProperties(physical_device_info_);
}

void VulkanAddressReplacer::SetRaytracingProperties(const decode::VulkanPhysicalDeviceInfo* physical_device_info)
{
    if (physical_device_info != nullptr)
    {
        physical_device_info_ = physical_device_info;
        if (physical_device_info->capture_raytracing_properties)
        {
            capture_ray_properties_ = *physical_device_info->capture_raytracing_properties;
        }

        if (physical_device_info->replay_device_info != nullptr)
        {
            if (physical_device_info->replay_device_info->raytracing_properties)
            {
                replay_ray_properties_ = *physical_device_info->replay_device_info->raytracing_properties;
            }
            if (physical_device_info->replay_device_info->acceleration_structure_properties)
            {
                replay_acceleration_structure_properties_ =
                    *physical_device_info->replay_device_info->acceleration_structure_properties;
            }
        }
        capture_memory_properties_ = physical_device_info_->capture_memory_properties;
    }

    if (capture_ray_properties_ && replay_ray_properties_)
    {
        if (capture_ray_properties_->shaderGroupHandleSize != replay_ray_properties_->shaderGroupHandleSize ||
            capture_ray_properties_->shaderGroupHandleAlignment != replay_ray_properties_->shaderGroupHandleAlignment ||
            capture_ray_properties_->shaderGroupBaseAlignment != replay_ray_properties_->shaderGroupBaseAlignment)
        {
            valid_sbt_alignment_ = false;
        }
    }
}

VulkanAddressReplacer::~VulkanAddressReplacer()
{
    if (device_table_ == nullptr)
    {
        // default-constructed or moved-from: nothing to destroy here
        return;
    }
    auto injected = device_table_->Open();

    // explicitly free resources here, in order to mark destruction API-calls as injected
    pipeline_context_map_.clear();
    shadow_sbt_map_.clear();
    shadow_as_map_.clear();
    retired_shadow_as_map_.clear();
    shadow_scratch_map_.clear();
    submit_asset_map_.clear();
    submit_asset_ = {};

    if (pipeline_bda_ != VK_NULL_HANDLE)
    {
        injected->DestroyPipeline(device_, pipeline_bda_, nullptr);
    }
    if (pipeline_bda_rehash_ != VK_NULL_HANDLE)
    {
        injected->DestroyPipeline(device_, pipeline_bda_rehash_, nullptr);
    }
    if (pipeline_sbt_ != VK_NULL_HANDLE)
    {
        injected->DestroyPipeline(device_, pipeline_sbt_, nullptr);
    }
    if (pipeline_layout_ != VK_NULL_HANDLE)
    {
        injected->DestroyPipelineLayout(device_, pipeline_layout_, nullptr);
    }
    if (query_pool_ != VK_NULL_HANDLE)
    {
        injected->DestroyQueryPool(device_, query_pool_, nullptr);
    }
    if (command_pool_ != VK_NULL_HANDLE)
    {
        injected->DestroyCommandPool(device_, command_pool_, nullptr);
    }
}

graphics::VulkanSemaphore
VulkanAddressReplacer::UpdateBufferAddresses(const VulkanCommandBufferInfo*             command_buffer_info,
                                             const std::span<VkDeviceAddress>           addresses_to_replace,
                                             const decode::VulkanDeviceAddressTracker&  address_tracker,
                                             const std::span<graphics::VulkanSemaphore> wait_semaphores)
{
    if (addresses_to_replace.empty())
    {
        // nothing to replace
        return graphics::VulkanSemaphore{ VK_NULL_HANDLE };
    }

    auto injected = device_table_->Open();

    GFXRECON_LOG_INFO_ONCE("VulkanAddressReplacer::UpdateBufferAddresses(): Replay is adjusting "
                           "buffer-device-addresses in-place using a compute-dispatch");

    storage_bda_binary_.clear();

    // populate hashmap
    const auto& address_map = address_tracker.GetBufferDeviceAddressMap();
    for (const auto& [capture_address, replay_item] : address_map)
    {
        storage_bda_binary_.push_back({ capture_address, replay_item.address, replay_item.size });
    }

    if (command_buffer_info != nullptr)
    {
        if (wait_semaphores.empty())
        {
            run_compute_replace(
                command_buffer_info, addresses_to_replace, address_tracker, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);
        }
        else
        {
            // don't inject into the command-buffer, instead use a separate submit
            submit_asset_t& submit_asset = submit_asset_map_[command_buffer_info->handle];
            if (!init_queue_assets() || !create_submit_asset(submit_asset))
            {
                GFXRECON_LOG_WARNING_ONCE(
                    "VulkanAddressReplacer::UpdateBufferAddresses: could not create required submit-assets");
                return graphics::VulkanSemaphore{ VK_NULL_HANDLE };
            }

            injected->ResetFences(device_, 1, &submit_asset.fence);

            VkCommandBufferBeginInfo command_buffer_begin_info;
            command_buffer_begin_info.sType            = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            command_buffer_begin_info.pNext            = nullptr;
            command_buffer_begin_info.flags            = 0;
            command_buffer_begin_info.pInheritanceInfo = nullptr;
            injected.BeginCommandBuffer(submit_asset.command_buffer, &command_buffer_begin_info, __func__);

            VulkanCommandBufferInfo fake_info = {};
            fake_info.handle                  = submit_asset.command_buffer;
            run_compute_replace(&fake_info, addresses_to_replace, address_tracker, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);

            injected->EndCommandBuffer(submit_asset.command_buffer);

            std::vector<VkSemaphore>          semaphore_handles(wait_semaphores.size());
            std::vector<uint64_t>             semaphore_values(wait_semaphores.size());
            std::vector<VkPipelineStageFlags> wait_dst_stages(wait_semaphores.size(),
                                                              VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT);

            for (uint32_t i = 0; i < wait_semaphores.size(); ++i)
            {
                semaphore_handles[i] = wait_semaphores[i].semaphore;
                semaphore_values[i]  = wait_semaphores[i].timeline_value;
            }

            VkTimelineSemaphoreSubmitInfo timeline_info = {};
            timeline_info.sType                         = VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO;
            GFXRECON_NARROWING_ASSIGN(timeline_info.waitSemaphoreValueCount, wait_semaphores.size());
            timeline_info.pWaitSemaphoreValues = wait_semaphores.empty() ? nullptr : semaphore_values.data();

            VkSubmitInfo submit_info = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
            submit_info.pNext        = &timeline_info;
            GFXRECON_NARROWING_ASSIGN(submit_info.waitSemaphoreCount, wait_semaphores.size());
            submit_info.pWaitSemaphores      = wait_semaphores.empty() ? nullptr : semaphore_handles.data();
            submit_info.pWaitDstStageMask    = wait_semaphores.empty() ? nullptr : wait_dst_stages.data();
            submit_info.commandBufferCount   = 1;
            submit_info.pCommandBuffers      = &submit_asset.command_buffer;
            submit_info.signalSemaphoreCount = 1;
            submit_info.pSignalSemaphores    = &submit_asset.signal_semaphore.semaphore;

            // submit
            injected->QueueSubmit(queue_, 1, &submit_info, submit_asset.fence);

            // return signal-semaphore
            return submit_asset.signal_semaphore;
        }
    }
    else if (init_queue_assets())
    {
        // reset/submit/sync command-buffer
        QueueSubmitHelper queue_submit_helper(
            device_table_.get(), device_, submit_asset_.command_buffer, queue_, submit_asset_.fence);

        VulkanCommandBufferInfo fake_info = {};
        fake_info.handle                  = submit_asset_.command_buffer;
        run_compute_replace(&fake_info, addresses_to_replace, address_tracker, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);
    }

    return graphics::VulkanSemaphore{ VK_NULL_HANDLE };
}

void VulkanAddressReplacer::ResolveBufferAddresses(VulkanCommandBufferInfo*                  command_buffer_info,
                                                   const decode::VulkanDeviceAddressTracker& address_tracker)
{
    for (const auto& [buffer_info, chains] : command_buffer_info->addresses_to_resolve)
    {
        // TODO: implement read-back for device-local GPU buffer using a compute-dispatch or vkCmdCopyBuffers
        if (!(buffer_info->memory_property_flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT))
        {
            GFXRECON_LOG_WARNING_ONCE("%s: is required for buffer-handle: %d -- but currently only implemented for "
                                      "host-visible buffers. replay is likely going to fail.",
                                      __func__,
                                      buffer_info->capture_id);
            continue;
        }

        // map buffer
        void*    ptr = nullptr;
        VkResult result =
            resource_allocator_->MapResourceMemoryDirect(VK_WHOLE_SIZE, 0, &ptr, buffer_info->allocator_data);

        if (result == VK_SUCCESS && ptr != nullptr)
        {
            for (const auto& chain : chains)
            {
                // read an address from mapped pointer
                VkDeviceAddress buffer_address =
                    *reinterpret_cast<VkDeviceAddress*>(static_cast<uint8_t*>(ptr) + chain.offset);

                // an unused pointer can be null
                if (buffer_address == 0)
                {
                    continue;
                }

                auto* found_buffer_info = address_tracker.GetBufferByCaptureDeviceAddress(buffer_address);
                bool  already_replaced  = false;

                // consider already replaced address
                if (found_buffer_info == nullptr)
                {
                    found_buffer_info = address_tracker.GetBufferByReplayDeviceAddress(buffer_address);
                    already_replaced  = found_buffer_info;
                }

                // the pointers inside can need replacement, even if the buffer holding them did not move
                if (found_buffer_info != nullptr && found_buffer_info->replay_address != 0)
                {
                    VkDeviceAddress base_address =
                        already_replaced ? found_buffer_info->replay_address : found_buffer_info->capture_address;
                    VkDeviceAddress address_offset = buffer_address - base_address;

                    // these addresses are inside another referenced buffer -> record for replacement
                    VkDeviceAddress address   = found_buffer_info->replay_address + address_offset + chain.chain_offset;
                    VkDeviceAddress range_end = found_buffer_info->replay_address + found_buffer_info->size;

                    for (; address + sizeof(VkDeviceAddress) <= range_end; address += chain.stride)
                    {
                        command_buffer_info->addresses_to_replace.insert(address);

                        if (chain.stride == 0)
                        {
                            break;
                        }
                    }
                }
            }

            // unmap buffer again
            resource_allocator_->UnmapResourceMemoryDirect(buffer_info->allocator_data);
        }
    }

    // everything is resolved, clear
    command_buffer_info->addresses_to_resolve.clear();
}

std::pair<std::vector<VkDeviceAddress>, const VulkanCommandBufferInfo*>
VulkanAddressReplacer::ResolveBufferAddresses(std::vector<VulkanCommandBufferInfo*> command_buffers,
                                              const VulkanDeviceAddressTracker&     address_tracker)
{
    std::vector<VkDeviceAddress> addresses_to_replace;

    // used to track lifetime of VulkanAddressReplacer internal resources
    const VulkanCommandBufferInfo* cmd_buf_info = nullptr;

    for (VulkanCommandBufferInfo* command_buffer_info : command_buffers)
    {
        GFXRECON_ASSERT(command_buffer_info != nullptr);

        // resolve pointer-chains, discover additional referenced buffers
        ResolveBufferAddresses(command_buffer_info, address_tracker);

        // collect buffer-device-address from all command-buffers
        addresses_to_replace.insert(addresses_to_replace.end(),
                                    command_buffer_info->addresses_to_replace.begin(),
                                    command_buffer_info->addresses_to_replace.end());
        if (cmd_buf_info == nullptr)
        {
            cmd_buf_info = command_buffer_info;
        }
    }

    // drop heuristic false-positives: keep only host-visible candidates whose stored value resolves to a tracked
    // capture-address (device-local candidates are hashmap-filtered by the dispatch).
    std::unordered_map<const VulkanBufferInfo*, void*> mapped_buffers;
    std::erase_if(addresses_to_replace, [&](VkDeviceAddress location) {
        const auto* buffer_info = address_tracker.GetBufferByReplayDeviceAddress(location);
        if (buffer_info == nullptr || !(buffer_info->memory_property_flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT))
        {
            // cannot cheaply inspect -> keep
            return false;
        }

        // map each candidate-buffer at most once
        auto [it, inserted] = mapped_buffers.try_emplace(buffer_info, nullptr);
        if (inserted)
        {
            resource_allocator_->MapResourceMemoryDirect(VK_WHOLE_SIZE, 0, &it->second, buffer_info->allocator_data);
        }
        if (it->second == nullptr)
        {
            return false;
        }
        const VkDeviceAddress stored = *reinterpret_cast<VkDeviceAddress*>(static_cast<uint8_t*>(it->second) +
                                                                           (location - buffer_info->replay_address));
        return address_tracker.GetBufferByCaptureDeviceAddress(stored) == nullptr;
    });
    for (const auto& [buffer_info, ptr] : mapped_buffers)
    {
        if (ptr != nullptr)
        {
            resource_allocator_->UnmapResourceMemoryDirect(buffer_info->allocator_data);
        }
    }

    return { addresses_to_replace, cmd_buf_info };
}

std::vector<VulkanCommandBufferInfo*>
VulkanAddressReplacer::GetCommandBufferInfosFromSubmitInfo(Decoded_VkSubmitInfo& submit_info)
{
    size_t num_command_buffers = submit_info.pCommandBuffers.GetLength();
    auto*  cmd_buf_handles     = submit_info.pCommandBuffers.GetPointer();

    std::vector<VulkanCommandBufferInfo*> command_buffer_infos(num_command_buffers);

    for (size_t c = 0; c < num_command_buffers; ++c)
    {
        command_buffer_infos[c] = object_table_->GetVkCommandBufferInfo(cmd_buf_handles[c]);
        GFXRECON_ASSERT(command_buffer_infos[c] != nullptr);
    }

    return command_buffer_infos;
}

std::vector<VulkanCommandBufferInfo*>
VulkanAddressReplacer::GetCommandBufferInfosFromSubmitInfo(Decoded_VkSubmitInfo2& submit_info2)
{
    size_t num_command_buffers = submit_info2.pCommandBufferInfos->GetLength();
    auto*  cmd_buf_info_metas  = submit_info2.pCommandBufferInfos->GetMetaStructPointer();

    std::vector<VulkanCommandBufferInfo*> command_buffer_infos(num_command_buffers);

    for (size_t c = 0; c < num_command_buffers; ++c)
    {
        command_buffer_infos[c] = object_table_->GetVkCommandBufferInfo(cmd_buf_info_metas[c].commandBuffer);
        GFXRECON_ASSERT(command_buffer_infos[c] != nullptr);
    }

    return command_buffer_infos;
}

std::pair<std::vector<VkDeviceAddress>, const VulkanCommandBufferInfo*>
VulkanAddressReplacer::ResolveBufferAddresses(Decoded_VkSubmitInfo&             submit_info,
                                              const VulkanDeviceAddressTracker& address_tracker)
{
    return ResolveBufferAddresses(GetCommandBufferInfosFromSubmitInfo(submit_info), address_tracker);
}

std::pair<std::vector<VkDeviceAddress>, const VulkanCommandBufferInfo*>
VulkanAddressReplacer::ResolveBufferAddresses(Decoded_VkSubmitInfo2&            submit_info2,
                                              const VulkanDeviceAddressTracker& address_tracker)
{
    return ResolveBufferAddresses(GetCommandBufferInfosFromSubmitInfo(submit_info2), address_tracker);
}

//! record all tracked push-constant ranges, each with its own layout and stages
static void RecordPushConstants(const graphics::VulkanInjectedDeviceCalls::Scope& injected,
                                VkCommandBuffer                                   command_buffer,
                                const PushConstantState&                          push_constants)
{
    for (const auto& range : push_constants.ranges)
    {
        injected->CmdPushConstants(command_buffer,
                                   range.layout,
                                   range.stage_flags,
                                   range.offset,
                                   range.size,
                                   push_constants.replay_data.data() + range.offset);
    }
}

void VulkanAddressReplacer::ProcessCmdPushConstants(VulkanCommandBufferInfo*                  command_buffer_info,
                                                    uint32_t                                  offset,
                                                    uint32_t                                  size,
                                                    void*                                     data,
                                                    const decode::VulkanDeviceAddressTracker& address_tracker)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr && data != nullptr);

    std::set<VkDeviceAddress> chain_locations;

    for (const auto& [bind_point, pipeline_id] : command_buffer_info->bound_pipelines)
    {
        process_push_constants(command_buffer_info, pipeline_id, offset, size, data, address_tracker, chain_locations);
    }
    replace_push_constant_chains(command_buffer_info, chain_locations, address_tracker);
}

void VulkanAddressReplacer::ProcessCmdBindPipeline(VulkanCommandBufferInfo*                  command_buffer_info,
                                                   VkPipelineBindPoint                       bind_point,
                                                   const decode::VulkanDeviceAddressTracker& address_tracker)
{
    GFXRECON_ASSERT(command_buffer_info != nullptr);

    PushConstantState& push_constants = command_buffer_info->push_constants;

    if (push_constants.ranges.empty())
    {
        return;
    }

    // replay_data may hold capture-time addresses if vkCmdPushConstants was called before any pipeline was
    // bound. work on a copy so we can detect whether patching actually changed anything.
    auto                      push_constant_copy = push_constants.replay_data;
    std::set<VkDeviceAddress> chain_locations;

    // potentially sanitizes addresses
    process_push_constants(command_buffer_info,
                           command_buffer_info->bound_pipelines.at(bind_point),
                           0,
                           static_cast<uint32_t>(push_constant_copy.size()),
                           push_constant_copy.data(),
                           address_tracker,
                           chain_locations);

    if (push_constant_copy != push_constants.replay_data)
    {
        GFXRECON_LOG_INFO_ONCE("VulkanAddressReplacer::ProcessCmdBindPipeline(): Replay is re-issuing "
                               "push-constants to patch buffer-device-addresses recorded before pipeline bind");

        auto injected = device_table_->Open();
        auto label    = device_table_->Label(injected, command_buffer_info->handle, "Address replacer");
        push_constants.replay_data = std::move(push_constant_copy);
        RecordPushConstants(injected, command_buffer_info->handle, push_constants);
    }
    replace_push_constant_chains(command_buffer_info, chain_locations, address_tracker);
}

void VulkanAddressReplacer::process_push_constants(const VulkanCommandBufferInfo*    command_buffer_info,
                                                   format::HandleId                  pipeline_id,
                                                   uint32_t                          offset,
                                                   uint32_t                          size,
                                                   void*                             data,
                                                   const VulkanDeviceAddressTracker& address_tracker,
                                                   std::set<VkDeviceAddress>&        chain_locations) const
{
    const uint64_t update_start = offset;
    const uint64_t update_end   = update_start + size;

    const std::vector<uint8_t>& captured_data = command_buffer_info->push_constants.captured_data;
    GFXRECON_ASSERT(update_end <= captured_data.size());

    const auto* pipeline_info = object_table_->GetVkPipelineInfo(pipeline_id);
    GFXRECON_ASSERT(pipeline_info != nullptr);
    if (pipeline_info == nullptr)
    {
        return;
    }

    for (const auto& buffer_ref_info : pipeline_info->buffer_reference_infos)
    {
        if (buffer_ref_info.source != util::SpirVParsingUtil::BufferReferenceLocation::PUSH_CONSTANT_BLOCK)
        {
            continue;
        }

        // a single address or an array of addresses
        for (uint64_t field_offset = buffer_ref_info.buffer_offset;
             field_offset + sizeof(VkDeviceAddress) <= update_end;
             field_offset += buffer_ref_info.array_stride)
        {
            if (field_offset >= update_start)
            {
                // find addresses in captured push-constants.
                // 'data' can already contain replay-addresses, which must not be mapped again.
                VkDeviceAddress capture_address = 0;
                memcpy(&capture_address, captured_data.data() + field_offset, sizeof(capture_address));

                const auto* buffer_info = address_tracker.GetBufferByCaptureDeviceAddress(capture_address);
                if (buffer_info != nullptr && buffer_info->replay_address != 0)
                {
                    const VkDeviceAddress replay_address =
                        buffer_info->replay_address + (capture_address - buffer_info->capture_address);

                    if (buffer_ref_info.chain)
                    {
                        // more addresses in the buffer pointed to
                        const VkDeviceAddress range_end = buffer_info->replay_address + buffer_info->size;

                        for (VkDeviceAddress location = replay_address + buffer_ref_info.chain_offset;
                             location + sizeof(VkDeviceAddress) <= range_end;
                             location += buffer_ref_info.chain_stride)
                        {
                            chain_locations.insert(location);

                            if (buffer_ref_info.chain_stride == 0)
                            {
                                break;
                            }
                        }
                    }
                    else
                    {
                        GFXRECON_LOG_INFO_ONCE("VulkanAddressReplacer::ProcessCmdPushConstants(): Replay is adjusting "
                                               "buffer-device-addresses in push-constants");
                        memcpy(static_cast<uint8_t*>(data) + (field_offset - update_start),
                               &replay_address,
                               sizeof(replay_address));
                    }
                }
            }

            if (buffer_ref_info.array_stride == 0)
            {
                break;
            }
        }
    }
}

void VulkanAddressReplacer::replace_push_constant_chains(VulkanCommandBufferInfo*          command_buffer_info,
                                                         const std::set<VkDeviceAddress>&  chain_locations,
                                                         const VulkanDeviceAddressTracker& address_tracker)
{
    if (command_buffer_info->in_rendering_scope)
    {
        // no dispatch possible here, replace before submit
        command_buffer_info->addresses_to_replace.insert(chain_locations.begin(), chain_locations.end());
    }
    else
    {
        // the addresses can be written by this command-buffer, replacing them before submit would be too early
        std::vector<VkDeviceAddress> addresses(chain_locations.begin(), chain_locations.end());
        UpdateBufferAddresses(command_buffer_info, addresses, address_tracker);
    }
}

void VulkanAddressReplacer::ProcessCmdBindDescriptorSets(VulkanCommandBufferInfo*               command_buffer_info,
                                                         VkPipelineBindPoint                    pipelineBindPoint,
                                                         uint32_t                               firstSet,
                                                         uint32_t                               descriptorSetCount,
                                                         HandlePointerDecoder<VkDescriptorSet>* pDescriptorSets,
                                                         VulkanDeviceAddressTracker&            address_tracker)
{
    const auto* pipeline_info =
        object_table_->GetVkPipelineInfo(command_buffer_info->bound_pipelines[pipelineBindPoint]);
    if (pipeline_info == nullptr)
    {
        return;
    };

    auto injected = device_table_->Open();

    std::map<std::pair<VkDescriptorSet, uint32_t>, VkWriteDescriptorSetInlineUniformBlock> sets_requiring_update;

    const uint64_t first_bound_set = firstSet;
    const uint64_t last_bound_set  = first_bound_set + descriptorSetCount;

    for (const auto& buffer_ref_info : pipeline_info->buffer_reference_infos)
    {
        if (buffer_ref_info.source != util::SpirVParsingUtil::BufferReferenceLocation::UNIFORM_BUFFER &&
            buffer_ref_info.source != util::SpirVParsingUtil::BufferReferenceLocation::STORAGE_BUFFER)
        {
            // non-buffer descriptor, handled elsewhere
            continue;
        }

        if (buffer_ref_info.set < first_bound_set || buffer_ref_info.set >= last_bound_set)
        {
            continue;
        }

        const uint32_t descriptor_set_index = buffer_ref_info.set - firstSet;

        // we need a mutable pointer, to allow for in-place corrections
        auto* descriptor_set_info =
            object_table_->GetVkDescriptorSetInfo(pDescriptorSets->GetPointer()[descriptor_set_index]);

        if (descriptor_set_info == nullptr)
        {
            continue;
        };

        auto it = descriptor_set_info->descriptors.find(buffer_ref_info.binding);
        if (it == descriptor_set_info->descriptors.end())
        {
            // NOTE: this can be a legit case, e.g. when a shader-module contains multiple entry-points
            continue;
        }
        auto& descriptor_set_binding_info = it->second;

        // we expect a buffer or inline-uniform-block
        GFXRECON_ASSERT(!descriptor_set_binding_info.buffer_info.empty() ||
                        !descriptor_set_binding_info.inline_uniform_block.empty());

        for (auto& [binding, desc_buffer_info] : descriptor_set_binding_info.buffer_info)
        {
            auto* buffer_info = const_cast<VulkanBufferInfo*>(desc_buffer_info.buffer_info);

            if (buffer_info != nullptr)
            {
                // we only track buffers with device-addresses here
                if (auto* tracked_buffer =
                        address_tracker.GetBufferByCaptureDeviceAddress(buffer_info->capture_address))
                {
                    // assert we got buffer-tracking correct
                    GFXRECON_ASSERT(tracked_buffer == buffer_info);
                }
                else
                {
                    // patch an existing uniform-buffer and retrieve a buffer-address for it
                    VkBufferDeviceAddressInfo address_info = {};
                    address_info.sType                     = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
                    address_info.buffer                    = buffer_info->handle;
                    buffer_info->capture_address           = buffer_info->replay_address =
                        get_device_address_fn_(device_, &address_info);
                    GFXRECON_ASSERT(buffer_info->replay_address != 0);

                    // track newly acquired buffer/address
                    address_tracker.TrackBuffer(buffer_info);
                }

                VkDeviceSize offset = desc_buffer_info.offset + buffer_ref_info.buffer_offset;

                // a chain of pointer-accesses, one per pointer in the descriptor-range
                if (buffer_ref_info.chain)
                {
                    VkDeviceSize range_end =
                        desc_buffer_info.offset +
                        std::min<VkDeviceSize>(buffer_info->size - desc_buffer_info.offset, desc_buffer_info.range);

                    for (VkDeviceSize root = offset; root + sizeof(VkDeviceAddress) <= range_end;
                         root += buffer_ref_info.array_stride)
                    {
                        command_buffer_info->addresses_to_resolve[buffer_info].push_back(
                            { static_cast<size_t>(root), buffer_ref_info.chain_stride, buffer_ref_info.chain_offset });

                        if (buffer_ref_info.array_stride == 0)
                        {
                            break;
                        }
                    }
                }
                else
                {
                    // collect addresses to-fix using a gpu-dispatch
                    VkDeviceAddress address = buffer_info->replay_address + offset;
                    VkDeviceAddress range_end =
                        address + std::min<VkDeviceSize>(buffer_info->size - offset, desc_buffer_info.range);
                    command_buffer_info->addresses_to_replace.insert(address);

                    if (buffer_ref_info.array_stride)
                    {
                        address += buffer_ref_info.array_stride;
                        for (; address < range_end; address += buffer_ref_info.array_stride)
                        {
                            command_buffer_info->addresses_to_replace.insert(address);
                        }
                    }
                }
            }
        }

        if (!buffer_ref_info.chain &&
            buffer_ref_info.buffer_offset < descriptor_set_binding_info.inline_uniform_block.size())
        {
            // find addresses in inline-uniform-block and replace in-place.
            auto* address = reinterpret_cast<VkDeviceAddress*>(descriptor_set_binding_info.inline_uniform_block.data() +
                                                               buffer_ref_info.buffer_offset);

            auto* buffer_info = address_tracker.GetBufferByCaptureDeviceAddress(*address);

            // ensure buffer exists and replacement actually required
            if (buffer_info != nullptr && buffer_info->replay_address != 0 &&
                buffer_info->capture_address != buffer_info->replay_address)
            {
                GFXRECON_LOG_INFO_ONCE("VulkanAddressReplacer::ProcessCmdBindDescriptorSets(): Replay is adjusting "
                                       "buffer-device-addresses in inline-uniform-block");
                VkDeviceAddress address_offset = *address - buffer_info->capture_address;
                *address                       = buffer_info->replay_address + address_offset;

                // TODO: come back for this. we don't treat arrays in push-constants and here, but probably should
                GFXRECON_ASSERT(buffer_ref_info.array_stride == 0);

                // batch descriptor-updates
                auto& write_inline_uniform_block =
                    sets_requiring_update[{ descriptor_set_info->handle, buffer_ref_info.binding }];
                write_inline_uniform_block.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_INLINE_UNIFORM_BLOCK;
                GFXRECON_NARROWING_ASSIGN(write_inline_uniform_block.dataSize,
                                          descriptor_set_binding_info.inline_uniform_block.size());
                write_inline_uniform_block.pData = descriptor_set_binding_info.inline_uniform_block.data();
            }
        }
    } // pipeline_info->buffer_reference_infos

    std::vector<VkWriteDescriptorSet> descriptor_updates;
    descriptor_updates.reserve(sets_requiring_update.size());

    for (const auto& [pair, write_inline_uniform_block] : sets_requiring_update)
    {
        const auto& [descriptor_set, binding] = pair;

        // requires an injected call to vkUpdateDescriptorSets in order to correct addresses
        VkWriteDescriptorSet& write_descriptor_set = descriptor_updates.emplace_back();
        write_descriptor_set.sType                 = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write_descriptor_set.descriptorType        = VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK;
        write_descriptor_set.descriptorCount       = write_inline_uniform_block.dataSize;
        write_descriptor_set.dstSet                = descriptor_set;
        write_descriptor_set.dstBinding            = binding;
        write_descriptor_set.pNext                 = &write_inline_uniform_block;
    }

    if (!descriptor_updates.empty())
    {
        injected->UpdateDescriptorSets(device_,
                                       GFXRECON_NARROWING_CAST(uint32_t, descriptor_updates.size()),
                                       descriptor_updates.data(),
                                       0,
                                       nullptr);
    }

    if (!command_buffer_info->in_rendering_scope)
    {
        std::vector<VkDeviceAddress> addresses_to_replace(command_buffer_info->addresses_to_replace.begin(),
                                                          command_buffer_info->addresses_to_replace.end());
        UpdateBufferAddresses(command_buffer_info, addresses_to_replace, address_tracker);
        command_buffer_info->addresses_to_replace.clear();
    }
}

void VulkanAddressReplacer::ProcessCmdTraceRays(
    const VulkanCommandBufferInfo*                                                              command_buffer_info,
    VkStridedDeviceAddressRegionKHR*                                                            raygen_sbt,
    VkStridedDeviceAddressRegionKHR*                                                            miss_sbt,
    VkStridedDeviceAddressRegionKHR*                                                            hit_sbt,
    VkStridedDeviceAddressRegionKHR*                                                            callable_sbt,
    const decode::VulkanDeviceAddressTracker&                                                   address_tracker,
    const std::unordered_map<graphics::shader_group_handle_t, graphics::shader_group_handle_t>& group_handle_map)
{
    GFXRECON_ASSERT(device_table_ != nullptr);

    // NOTE: we expect this map to be populated here, but not for older captures (before #1844) using trimming.
    if (group_handle_map.empty())
    {
        // the capture appears to be older and is missing information we require here -> bail out
        return;
    }

    // figure out if the captured group-handles are valid for replay
    bool valid_group_handles = true;

    for (const auto& [lhs, rhs] : group_handle_map)
    {
        if (lhs != rhs)
        {
            valid_group_handles = false;
            break;
        }
    }

    // raytracing-pipeline properties not populated yet, check if we missed it
    if (capture_ray_properties_ == std::nullopt || replay_ray_properties_ == std::nullopt)
    {
        SetRaytracingProperties(physical_device_info_);

        // capture does contain the call, bail out
        if (capture_ray_properties_ == std::nullopt || replay_ray_properties_ == std::nullopt)
        {
            GFXRECON_LOG_ERROR_ONCE(
                "VulkanAddressReplacer::ProcessCmdTraceRays: missing "
                "VkPhysicalDeviceRayTracingPipelinePropertiesKHR for capture/replay, cannot proceed");
            return;
        }
    }

    std::unordered_set<VkBuffer> buffer_set;
    auto address_remap = [&address_tracker, &buffer_set](VkStridedDeviceAddressRegionKHR* address_region) {
        if (address_region->size > 0)
        {
            auto buffer_info = address_tracker.GetBufferByCaptureDeviceAddress(address_region->deviceAddress);
            GFXRECON_ASSERT(buffer_info != nullptr);

            if (buffer_info->replay_address != 0)
            {
                // keep track of used handles
                buffer_set.insert(buffer_info->handle);

                uint64_t offset = address_region->deviceAddress - buffer_info->capture_address;

                // in-place address-remap
                address_region->deviceAddress = buffer_info->replay_address + offset;
                return true;
            }
        }
        return false;
    };

    // in-place remap: capture-addresses -> replay-addresses
    address_remap(raygen_sbt);
    address_remap(miss_sbt);
    address_remap(hit_sbt);
    address_remap(callable_sbt);

    if (!valid_sbt_alignment_ || !valid_group_handles)
    {
        auto injected = device_table_->Open();

        if (pipeline_sbt_ == VK_NULL_HANDLE)
        {
            if (!init_pipeline())
            {
                GFXRECON_LOG_WARNING_ONCE("ProcessCmdTraceRays: internal pipeline-creation failed")
                return;
            }
        }

        // prepare linear hashmap
        hashmap_sbt_.clear();

        for (const auto& [lhs, rhs] : group_handle_map)
        {
            hashmap_sbt_.put(lhs, rhs);
        }

        // get a context for this command-buffer
        auto& pipeline_context_sbt = pipeline_context_map_[command_buffer_info->handle].emplace_back();

        if (!create_buffer(pipeline_context_sbt.storage_array,
                           hashmap_sbt_.get_storage(nullptr),
                           0,
                           0,
                           true,
                           "GFXR VulkanAddressReplacer pipeline_context_sbt.hashmap_storage"))
        {
            GFXRECON_LOG_ERROR("VulkanAddressReplacer: hashmap-storage-buffer creation failed");
        }
        hashmap_sbt_.get_storage(pipeline_context_sbt.storage_array.mapped_data);

        // input-handles
        std::unordered_map<const VkStridedDeviceAddressRegionKHR*, VkDeviceSize> num_addresses_map;
        std::vector<VkDeviceAddress>                                             input_addresses;

        {
            const auto handle_size_aligned = static_cast<uint32_t>(util::aligned_value(
                capture_ray_properties_->shaderGroupHandleSize, capture_ray_properties_->shaderGroupHandleAlignment));

            for (const auto& region : { raygen_sbt, miss_sbt, hit_sbt, callable_sbt })
            {
                if (region != nullptr && region->size != 0 && region->stride != 0)
                {
                    // NOTE: if region->stride > capture_handle_size, the excess-data is considered a shaderRecord
                    num_addresses_map[region] = region->size / handle_size_aligned;

                    // populate input-addresses, which are handles to replace and shaderRecord data to pass-through
                    for (uint32_t offset = 0; offset < region->size; offset += handle_size_aligned)
                    {
                        input_addresses.push_back(region->deviceAddress + offset);
                    }
                }
            }
        }
        const auto num_addresses = GFXRECON_NARROWING_CAST(uint32_t, input_addresses.size());
        GFXRECON_ASSERT(num_addresses > 0);

        if (!create_buffer(pipeline_context_sbt.input_handle_buffer,
                           num_addresses * sizeof(VkDeviceAddress),
                           0,
                           0,
                           true,
                           "GFXR VulkanAddressReplacer pipeline_context_sbt.input_handle_buffer"))
        {
            GFXRECON_LOG_ERROR("VulkanAddressReplacer: input-handle-buffer creation failed");
            return;
        }
        memcpy(pipeline_context_sbt.input_handle_buffer.mapped_data,
               input_addresses.data(),
               num_addresses * sizeof(VkDeviceAddress));

        replacer_params_sbt_t replacer_params = {};
        replacer_params.hashmap.storage       = pipeline_context_sbt.storage_array.device_address;
        GFXRECON_NARROWING_ASSIGN(replacer_params.hashmap.size, hashmap_sbt_.size());
        GFXRECON_NARROWING_ASSIGN(replacer_params.hashmap.capacity, hashmap_sbt_.capacity());

        replacer_params.input_handles = pipeline_context_sbt.input_handle_buffer.device_address;
        replacer_params.num_handles   = num_addresses;

        if (valid_sbt_alignment_)
        {
            GFXRECON_LOG_INFO_ONCE("VulkanAddressReplacer::ProcessCmdTraceRays: Replay is adjusting "
                                   "raytracing shader-group-handles");

            // rewrite group-handles in-place
            replacer_params.output_handles = replacer_params.input_handles;

            // pre memory-barrier
            for (const auto& buf : buffer_set)
            {
                barrier(command_buffer_info->handle,
                        buf,
                        VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR,
                        VK_ACCESS_SHADER_READ_BIT,
                        VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                        VK_ACCESS_SHADER_WRITE_BIT);
            }
        }
        else
        {
            GFXRECON_LOG_INFO_ONCE("VulkanAddressReplacer::ProcessCmdTraceRays: Replay is adjusting "
                                   "raytracing shader-binding-tables using shadow-buffers");

            // output-handles
            if (!create_buffer(pipeline_context_sbt.output_handle_buffer,
                               num_addresses * sizeof(VkDeviceAddress),
                               0,
                               0,
                               true,
                               "GFXR VulkanAddressReplacer pipeline_context_sbt.output_handle_buffer"))
            {
                GFXRECON_LOG_ERROR("VulkanAddressReplacer: input-handle-buffer creation failed");
                return;
            }
            // output to shadow-sbt-buffer
            replacer_params.output_handles = pipeline_context_sbt.output_handle_buffer.device_address;

            // find/create shadow-SBT-buffer
            uint32_t sbt_offset         = 0;
            auto&    shadow_buf_context = shadow_sbt_map_[command_buffer_info->handle];

            const auto handle_size_aligned = static_cast<uint32_t>(util::aligned_value(
                replay_ray_properties_->shaderGroupHandleSize, replay_ray_properties_->shaderGroupHandleAlignment));

            for (auto& region : { raygen_sbt, miss_sbt, hit_sbt, callable_sbt })
            {
                if (region != nullptr && region->size != 0 && region->stride != 0)
                {
                    VkDeviceSize num_handles = num_addresses_map[region];
                    auto         group_size  = static_cast<uint32_t>(util::aligned_value(
                        num_handles * handle_size_aligned, replay_ray_properties_->shaderGroupBaseAlignment));

                    // increase group-size/stride, if required
                    region->size   = std::max<VkDeviceSize>(group_size, region->size);
                    region->stride = std::max<VkDeviceSize>(handle_size_aligned, region->stride);

                    sbt_offset += region->size;
                }
            }
            // raygen: stride == size
            raygen_sbt->size = raygen_sbt->stride =
                util::aligned_value(raygen_sbt->stride, replay_ray_properties_->shaderGroupBaseAlignment);

            if (!create_buffer(shadow_buf_context,
                               sbt_offset,
                               VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR,
                               replay_ray_properties_->shaderGroupBaseAlignment,
                               true,
                               "GFXR VulkanAddressReplacer shadow-buffer: shader-binding-table"))
            {
                GFXRECON_LOG_ERROR("VulkanAddressReplacer: shadow shader-binding-table creation failed");
                return;
            }

            auto output_addresses =
                reinterpret_cast<VkDeviceAddress*>(pipeline_context_sbt.output_handle_buffer.mapped_data);
            uint32_t out_index = 0;
            sbt_offset         = 0;
            for (auto& region : { raygen_sbt, miss_sbt, hit_sbt, callable_sbt })
            {
                if (region != nullptr && region->size != 0 && region->stride != 0)
                {
                    VkDeviceSize num_handles = num_addresses_map[region];

                    // assign shadow-sbt-address
                    region->deviceAddress = shadow_buf_context.device_address + sbt_offset;

                    for (uint32_t i = 0; i < num_handles; ++i)
                    {
                        output_addresses[out_index++] = region->deviceAddress + i * handle_size_aligned;
                    }
                    sbt_offset += region->size;
                }
            }
            GFXRECON_ASSERT(out_index == num_addresses);
        }

        auto label = device_table_->Label(injected, command_buffer_info->handle, "Address replacer");
        injected->CmdBindPipeline(command_buffer_info->handle, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline_sbt_);

        // NOTE: using push-constants here requires us to re-establish the previous data, if any
        injected->CmdPushConstants(command_buffer_info->handle,
                                   pipeline_layout_,
                                   VK_SHADER_STAGE_COMPUTE_BIT,
                                   0,
                                   sizeof(replacer_params_sbt_t),
                                   &replacer_params);
        // run a single workgroup
        constexpr uint32_t wg_size = 32;
        injected->CmdDispatch(command_buffer_info->handle, util::div_up(replacer_params.num_handles, wg_size), 1, 1);

        // post memory-barrier
        for (const auto& buf : buffer_set)
        {
            barrier(command_buffer_info->handle,
                    buf,
                    VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                    VK_ACCESS_SHADER_WRITE_BIT,
                    VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR,
                    VK_ACCESS_SHADER_READ_BIT);
        }

        // set previous compute-pipeline, if any
        if (command_buffer_info->bound_pipelines.count(VK_PIPELINE_BIND_POINT_COMPUTE))
        {
            const auto* previous_pipeline = object_table_->GetVkPipelineInfo(
                command_buffer_info->bound_pipelines.at(VK_PIPELINE_BIND_POINT_COMPUTE));
            GFXRECON_ASSERT(previous_pipeline);
            if (previous_pipeline != nullptr)
            {
                GFXRECON_LOG_INFO_ONCE(
                    "VulkanAddressReplacer::ProcessCmdTraceRays: Replay is injecting compute-dispatches, "
                    "originally bound compute-pipelines are restored.");
                injected->CmdBindPipeline(
                    command_buffer_info->handle, VK_PIPELINE_BIND_POINT_COMPUTE, previous_pipeline->handle);
            }
        }

        // set previous push-constant data, if any
        RecordPushConstants(injected, command_buffer_info->handle, command_buffer_info->push_constants);
    } // !valid_sbt_alignment_ || !valid_group_handles
}

void VulkanAddressReplacer::ProcessCmdBuildAccelerationStructuresKHR(
    const VulkanCommandBufferInfo*               command_buffer_info,
    uint32_t                                     info_count,
    VkAccelerationStructureBuildGeometryInfoKHR* build_geometry_infos,
    VkAccelerationStructureBuildRangeInfoKHR**   build_range_infos,
    VulkanDeviceAddressTracker&                  address_tracker,
    std::span<const VkCommandBuffer>             clone_command_buffers)
{
    GFXRECON_ASSERT(device_table_ != nullptr);

    auto injected = device_table_->Open();

    bool force_replace = false;

    std::unordered_set<VkBuffer> buffer_set;
    auto address_remap = [&address_tracker, &buffer_set](VkDeviceAddress& capture_address) -> bool {
        auto buffer_info = address_tracker.GetBufferByCaptureDeviceAddress(capture_address);

        // skip over null-addresses
        if (capture_address == 0)
        {
            return false;
        }

        if (buffer_info != nullptr && buffer_info->replay_address != 0)
        {
            // keep track of used handles
            buffer_set.insert(buffer_info->handle);

            if (buffer_info->capture_address != buffer_info->replay_address)
            {
                uint64_t offset = capture_address - buffer_info->capture_address;

                // in-place address-remap via const-cast
                capture_address = buffer_info->replay_address + offset;
                return true;
            }
        }
        return false;
    };

    std::vector<VkDeviceAddress> addresses_to_replace;

    for (uint32_t i = 0; i < info_count; ++i)
    {
        auto&       build_geometry_info = build_geometry_infos[i];
        const auto* range_infos         = build_range_infos[i];

        const VulkanBufferInfo* scratch_buffer_info =
            address_tracker.GetBufferByCaptureDeviceAddress(build_geometry_info.scratchData.deviceAddress);

        // check/correct scratch-address
        address_remap(build_geometry_info.scratchData.deviceAddress);

        // check capture/replay acceleration-structure buffer-sizes
        {
            VkAccelerationStructureBuildSizesInfoKHR build_size_info = {};
            build_size_info.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;

            {
                std::vector<uint32_t> primitive_counts(build_geometry_info.geometryCount);
                for (uint32_t j = 0; j < build_geometry_info.geometryCount; ++j)
                {
                    primitive_counts[j] = range_infos[j].primitiveCount;
                }

                injected->GetAccelerationStructureBuildSizesKHR(device_,
                                                                VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,
                                                                &build_geometry_info,
                                                                primitive_counts.data(),
                                                                &build_size_info);
            }

            bool as_buffer_usable = false;

            // retrieve VkAccelerationStructureKHR -> VkBuffer -> check/correct size
            auto* acceleration_structure_info =
                address_tracker.GetAccelerationStructureByHandle(build_geometry_info.dstAccelerationStructure);
            GFXRECON_ASSERT(acceleration_structure_info != nullptr);

            VkDeviceAddress as_replay_address = 0;

            if (acceleration_structure_info != nullptr)
            {
                auto* buffer_info = address_tracker.GetBufferByHandle(acceleration_structure_info->buffer);
                as_buffer_usable =
                    buffer_info != nullptr && buffer_info->size >= build_size_info.accelerationStructureSize;

                if (acceleration_structure_info->replay_address != 0)
                {
                    as_replay_address = acceleration_structure_info->replay_address;
                }
                else if (buffer_info != nullptr && buffer_info->replay_address != 0)
                {
                    as_replay_address = buffer_info->replay_address + acceleration_structure_info->offset;
                }
                else
                {
                    // last resort is to obtain a AS device-address -> issue vulkan-call, get device-address
                    VkBufferDeviceAddressInfo address_info = {};
                    address_info.sType                     = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
                    address_info.buffer                    = acceleration_structure_info->buffer;
                    as_replay_address =
                        get_device_address_fn_(device_, &address_info) + acceleration_structure_info->offset;

                    // adjust/assign queried address and start tracking
                    auto* accel_info_mut =
                        object_table_->GetVkAccelerationStructureKHRInfo(acceleration_structure_info->capture_id);
                    accel_info_mut->replay_address = as_replay_address;
                    address_tracker.TrackAccelerationStructure(accel_info_mut);
                }
            }
            GFXRECON_ASSERT(as_replay_address);

            // determine required size of scratch-buffer
            VkDeviceSize scratch_size = build_geometry_info.mode == VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR
                                            ? build_size_info.buildScratchSize
                                            : build_size_info.updateScratchSize;

            // scratch-buffer: check for nullptr and size
            bool scratch_buffer_usable = scratch_buffer_info != nullptr && scratch_buffer_info->size >= scratch_size;

            // scratch-buffer: check usage-flags
            auto scratch_usage_flags = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;
            scratch_buffer_usable =
                scratch_buffer_usable && (scratch_buffer_info->usage & scratch_usage_flags) == scratch_usage_flags;

            // scratch-buffer: check for alignment
            scratch_buffer_usable =
                scratch_buffer_usable &&
                (build_geometry_info.scratchData.deviceAddress %
                 replay_acceleration_structure_properties_->minAccelerationStructureScratchOffsetAlignment) == 0;

            if (!as_buffer_usable || !scratch_buffer_usable)
            {
                GFXRECON_LOG_INFO_ONCE(
                    "VulkanAddressReplacer::ProcessCmdBuildAccelerationStructuresKHR: Replay is adjusting "
                    "acceleration-structures using shadow-structures and -buffers");

                // replacement scratch-buffer, either owned by a shadow acceleration-structure or standalone
                buffer_context_t* replacement_scratch = nullptr;

                if (!as_buffer_usable)
                {
                    // now definitely requiring address-replacement
                    force_replace = true;

                    // drop stale entries from destroyed acceleration-structures whose device-address got recycled
                    auto stale_shadow_as_it = shadow_as_map_.find(as_replay_address);
                    if (stale_shadow_as_it != shadow_as_map_.end() &&
                        stale_shadow_as_it->second.origin_handle != build_geometry_info.dstAccelerationStructure)
                    {
                        shadow_as_map_.erase(stale_shadow_as_it);
                    }

                    auto& replacement_as = shadow_as_map_[as_replay_address];

                    if (replacement_as.handle == VK_NULL_HANDLE)
                    {
                        replacement_as.origin_handle = build_geometry_info.dstAccelerationStructure;

                        auto ret = create_acceleration_asset(replacement_as,
                                                             build_geometry_info.type,
                                                             build_size_info.accelerationStructureSize,
                                                             scratch_size);
                        if (!ret)
                        {
                            GFXRECON_LOG_ERROR("ProcessCmdBuildAccelerationStructuresKHR: creation of shadow "
                                               "acceleration-structure failed");

                            // do not keep a half-initialized entry around
                            shadow_as_map_.erase(as_replay_address);
                            return;
                        }
                    }

                    // check/correct source acceleration-structure
                    swap_acceleration_structure_handle(build_geometry_info.srcAccelerationStructure, address_tracker);

                    // hot swap acceleration-structure handle
                    build_geometry_info.dstAccelerationStructure = replacement_as.handle;

                    replacement_scratch = &replacement_as.scratch;
                }
                else
                {
                    // only the scratch-buffer needs replacement, keep the acceleration-structure untouched
                    replacement_scratch = &shadow_scratch_map_[build_geometry_info.dstAccelerationStructure];
                }

                // acceleration-structure properties not populated yet, check if we missed it
                if (!replay_acceleration_structure_properties_)
                {
                    SetRaytracingProperties(physical_device_info_);

                    // capture did not contain the call, inject
                    if (!replay_acceleration_structure_properties_)
                    {
                        VkPhysicalDeviceAccelerationStructurePropertiesKHR as_properties = {};
                        as_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR;
                        as_properties.pNext = nullptr;

                        VkPhysicalDeviceProperties2 physical_device_properties = {};
                        physical_device_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
                        physical_device_properties.pNext = &as_properties;
                        get_physical_device_properties_fn_(physical_device_info_->handle, &physical_device_properties);
                        replay_acceleration_structure_properties_ = as_properties;
                    }
                }

                if (!scratch_buffer_usable)
                {
                    // create a replacement scratch-buffer
                    if (!create_buffer(
                            *replacement_scratch,
                            scratch_size,
                            0,
                            replay_acceleration_structure_properties_->minAccelerationStructureScratchOffsetAlignment,
                            false,
                            "GFXR VulkanAddressReplacer::acceleration_structure_asset_t::scratch"))
                    {
                        GFXRECON_LOG_ERROR("ProcessCmdBuildAccelerationStructuresKHR: scratch-buffer creation failed");
                        return;
                    }

                    // hot swap scratch-buffer
                    build_geometry_info.scratchData.deviceAddress = replacement_scratch->device_address;
                }
            }
        }

        for (uint32_t j = 0; j < build_geometry_info.geometryCount; ++j)
        {
            auto geometry = const_cast<VkAccelerationStructureGeometryKHR*>(build_geometry_info.pGeometries != nullptr
                                                                                ? build_geometry_info.pGeometries + j
                                                                                : build_geometry_info.ppGeometries[j]);
            switch (geometry->geometryType)
            {
                case VK_GEOMETRY_TYPE_TRIANGLES_KHR:
                {
                    auto& triangles = geometry->geometry.triangles;
                    address_remap(triangles.vertexData.deviceAddress);
                    address_remap(triangles.indexData.deviceAddress);
                    address_remap(triangles.transformData.deviceAddress);
                    break;
                }
                case VK_GEOMETRY_TYPE_AABBS_KHR:
                {
                    auto& aabbs = geometry->geometry.aabbs;
                    address_remap(aabbs.data.deviceAddress);
                    break;
                }
                case VK_GEOMETRY_TYPE_INSTANCES_KHR:
                {
                    auto& instances = geometry->geometry.instances;

                    // check if replacement is actually required
                    if (address_remap(instances.data.deviceAddress))
                    {
                        // replace VkAccelerationStructureInstanceKHR::accelerationStructureReference inside buffer
                        for (uint32_t k = 0; k < range_infos[j].primitiveCount; ++k)
                        {
                            // instances.data.deviceAddress is a multiple of 16.
                            // accel_structure_reference = 16n + k * 64 + 56 = a multiple of 8.
                            VkDeviceAddress accel_structure_reference =
                                instances.data.deviceAddress + k * sizeof(VkAccelerationStructureInstanceKHR) +
                                offsetof(VkAccelerationStructureInstanceKHR, accelerationStructureReference);
                            addresses_to_replace.push_back(accel_structure_reference);
                        }
                    }

                    break;
                }
                default:
                    GFXRECON_LOG_ERROR(
                        "OverrideCmdBuildAccelerationStructuresKHR: unhandled case in switch-statement: %d",
                        geometry->geometryType);
                    break;
            }
        }
    }

    if (!addresses_to_replace.empty())
    {
        // prepare linear hashmap
        storage_bda_binary_.clear();
        const auto& acceleration_structure_map = address_tracker.GetAccelerationStructureDeviceAddressMap();
        for (const auto& [capture_address, replay_address] : acceleration_structure_map)
        {
            if (force_replace || capture_address != replay_address)
            {
                auto new_address = replay_address;

                auto shadow_as_it = shadow_as_map_.find(replay_address);
                if (shadow_as_it != shadow_as_map_.end())
                {
                    new_address = shadow_as_it->second.address;
                }

                // store addresses we will need to replace
                GFXRECON_ASSERT(new_address != 0);
                storage_bda_binary_.push_back({ capture_address, new_address });
            }
        }

        run_compute_replace(command_buffer_info,
                            addresses_to_replace,
                            address_tracker,
                            VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
                            clone_command_buffers);
    }
}

void VulkanAddressReplacer::ProcessCmdCopyAccelerationStructuresKHR(
    VkCopyAccelerationStructureInfoKHR* info, const decode::VulkanDeviceAddressTracker& address_tracker)
{
    if (info != nullptr)
    {
        const VkAccelerationStructureKHR original_src = info->src;

        // correct in-place
        swap_acceleration_structure_handle(info->src, address_tracker);

        // determine replay-size of the copy, if known to differ from capture
        VkDeviceSize required_size = 0;
        if (info->mode == VK_COPY_ACCELERATION_STRUCTURE_MODE_COMPACT_KHR)
        {
            // compacted-sizes were queried for potentially swapped handles, see ProcessCmdWriteAccelerationStructures..
            auto compact_size_it = as_compact_sizes_.find(info->src);
            if (compact_size_it != as_compact_sizes_.end())
            {
                required_size = compact_size_it->second;
                as_compact_sizes_.erase(compact_size_it);
            }
        }
        else if (info->mode == VK_COPY_ACCELERATION_STRUCTURE_MODE_CLONE_KHR)
        {
            // a clone requires the replay-size of its source, which differs from capture-size for shadow-structures
            if (const auto* src_info = address_tracker.GetAccelerationStructureByHandle(original_src))
            {
                auto shadow_as_it = shadow_as_map_.find(src_info->replay_address);
                if (shadow_as_it != shadow_as_map_.end() && shadow_as_it->second.origin_handle == original_src)
                {
                    required_size = shadow_as_it->second.size;
                }
            }
        }

        const auto* dst_info = address_tracker.GetAccelerationStructureByHandle(info->dst);
        GFXRECON_ASSERT(dst_info != nullptr);

        if (required_size != 0 && dst_info != nullptr)
        {
            const auto* buffer_info   = address_tracker.GetBufferByHandle(dst_info->buffer);
            const bool  dst_is_usable = dst_info->size >= required_size && buffer_info != nullptr &&
                                       buffer_info->size >= dst_info->offset + required_size;

            VkDeviceAddress dst_replay_address = dst_info->replay_address;

            // dst_replay_address could be 0 if the game doesn't call GetAccelerationStructureDeviceAddress before the
            // copy.
            if (!dst_is_usable && dst_replay_address == 0)
            {
                VkAccelerationStructureDeviceAddressInfoKHR address_info = {};
                address_info.sType                 = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR;
                address_info.accelerationStructure = info->dst;

                auto injected      = device_table_->Open();
                dst_replay_address = injected->GetAccelerationStructureDeviceAddressKHR(device_, &address_info);

                auto* dst_info_mut = object_table_->GetVkAccelerationStructureKHRInfo(dst_info->capture_id);
                GFXRECON_ASSERT(dst_info_mut != nullptr);
                if (dst_info_mut != nullptr)
                {
                    dst_info_mut->replay_address = dst_replay_address;
                }
            }

            if (!dst_is_usable && dst_replay_address != 0)
            {
                GFXRECON_LOG_INFO_ONCE("VulkanAddressReplacer::ProcessCmdCopyAccelerationStructuresKHR: Replay is "
                                       "adjusting acceleration-structure copies using shadow-structures");

                auto shadow_as_it = shadow_as_map_.find(dst_replay_address);
                if (shadow_as_it != shadow_as_map_.end())
                {
                    if (shadow_as_it->second.origin_handle != info->dst)
                    {
                        // stale entry, its acceleration-structure was destroyed
                        shadow_as_map_.erase(shadow_as_it);
                    }
                    else if (shadow_as_it->second.size < required_size)
                    {
                        // too small, but may still be in use. keep it until dst is destroyed.
                        retired_shadow_as_map_[info->dst].push_back(shadow_as_map_.extract(shadow_as_it));
                    }
                }

                auto& replacement_as = shadow_as_map_[dst_replay_address];

                if (replacement_as.handle == VK_NULL_HANDLE)
                {
                    replacement_as.origin_handle = info->dst;

                    if (!create_acceleration_asset(replacement_as, dst_info->type, required_size, 0))
                    {
                        GFXRECON_LOG_ERROR("ProcessCmdCopyAccelerationStructuresKHR: creation of shadow "
                                           "acceleration-structure failed");

                        // do not keep a half-initialized entry around
                        shadow_as_map_.erase(dst_replay_address);
                    }
                }
            }
            else if (!dst_is_usable)
            {
                GFXRECON_LOG_WARNING("ProcessCmdCopyAccelerationStructuresKHR: replay-size (%" PRIu64
                                     ") exceeds destination acceleration-structure size (%" PRIu64
                                     "), but its device-address is unknown",
                                     required_size,
                                     dst_info->size);
            }
        }

        swap_acceleration_structure_handle(info->dst, address_tracker);
    }
}

void VulkanAddressReplacer::ProcessCmdWriteAccelerationStructuresPropertiesKHR(
    uint32_t                                  count,
    VkAccelerationStructureKHR*               acceleration_structures,
    VkQueryType                               query_type,
    VkQueryPool                               pool,
    uint32_t                                  first_query,
    const decode::VulkanDeviceAddressTracker& address_tracker)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        // retrieve VkAccelerationStructureKHR -> VkDeviceAddress
        const auto* acceleration_structure_info =
            address_tracker.GetAccelerationStructureByHandle(acceleration_structures[i]);

        if (acceleration_structure_info != nullptr)
        {
            auto shadow_as_it = shadow_as_map_.find(acceleration_structure_info->replay_address);
            if (shadow_as_it != shadow_as_map_.end() &&
                shadow_as_it->second.origin_handle == acceleration_structures[i])
            {
                acceleration_structures[i] = shadow_as_it->second.handle;
            }
        }

        if (query_type == VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_KHR)
        {
            // read back compacted size later
            as_compact_queries_[pool][acceleration_structures[i]] = first_query + i;
        }
    }
}

void VulkanAddressReplacer::ProcessUpdateDescriptorSets(uint32_t              descriptor_write_count,
                                                        VkWriteDescriptorSet* descriptor_writes,
                                                        uint32_t              descriptor_copy_count,
                                                        VkCopyDescriptorSet*  descriptor_copies,
                                                        const decode::VulkanDeviceAddressTracker& address_tracker)
{
    GFXRECON_UNREFERENCED_PARAMETER(descriptor_copy_count);
    GFXRECON_UNREFERENCED_PARAMETER(descriptor_copies);

    // bail out if we're not tracking any shadow acceleration-structures
    if (shadow_as_map_.empty())
    {
        return;
    }

    for (uint32_t i = 0; i < descriptor_write_count; ++i)
    {
        VkWriteDescriptorSet& write = descriptor_writes[i];

        if (write.descriptorType != VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR)
        {
            continue;
        }

        if (auto* write_as = graphics::vulkan_struct_get_pnext<VkWriteDescriptorSetAccelerationStructureKHR>(&write))
        {
            for (uint32_t j = 0; j < write_as->accelerationStructureCount; ++j)
            {
                // retrieve VkAccelerationStructureKHR -> VkDeviceAddress
                const auto* acceleration_structure_info =
                    address_tracker.GetAccelerationStructureByHandle(write_as->pAccelerationStructures[j]);

                if (acceleration_structure_info != nullptr)
                {
                    auto acceleration_structure_it = shadow_as_map_.find(acceleration_structure_info->replay_address);
                    if (acceleration_structure_it != shadow_as_map_.end() &&
                        acceleration_structure_it->second.origin_handle == write_as->pAccelerationStructures[j])
                    {
                        // we found an existing replacement-structure -> swap
                        auto* out_array = const_cast<VkAccelerationStructureKHR*>(write_as->pAccelerationStructures);
                        out_array[j]    = acceleration_structure_it->second.handle;

                        GFXRECON_LOG_INFO_ONCE("VulkanAddressReplacer::ProcessUpdateDescriptorSets: Replay adjusted "
                                               "AccelerationStructure handles")
                    }
                }
            }
        }
    }
}

void VulkanAddressReplacer::ProcessGeneratedCommandsInfoEXT(VkGeneratedCommandsInfoEXT* pGeneratedCommandsInfo,
                                                            const decode::VulkanDeviceAddressTracker& address_tracker)
{
    GFXRECON_ASSERT(pGeneratedCommandsInfo != nullptr);

    auto address_remap = [&address_tracker](VkDeviceAddress& capture_address) -> bool {
        auto buffer_info = address_tracker.GetBufferByCaptureDeviceAddress(capture_address);

        // skip over null-addresses
        if (capture_address == 0)
        {
            return false;
        }

        if (buffer_info != nullptr && buffer_info->replay_address != 0)
        {
            if (buffer_info->capture_address != buffer_info->replay_address)
            {
                uint64_t offset = capture_address - buffer_info->capture_address;

                // in-place address-remap via const-cast
                capture_address = buffer_info->replay_address + offset;
                return true;
            }
        }
        return false;
    };

    if (!address_remap(pGeneratedCommandsInfo->indirectAddress))
    {
        GFXRECON_LOG_WARNING_ONCE(
            "VulkanAddressReplacer::ProcessGeneratedCommandsInfoEXT: indirectAddress remap failed");
    }

    if (!address_remap(pGeneratedCommandsInfo->preprocessAddress))
    {
        GFXRECON_LOG_WARNING_ONCE(
            "VulkanAddressReplacer::ProcessGeneratedCommandsInfoEXT: preprocessAddress remap failed");
    }

    if (!address_remap(pGeneratedCommandsInfo->sequenceCountAddress))
    {
        GFXRECON_LOG_WARNING_ONCE(
            "VulkanAddressReplacer::ProcessGeneratedCommandsInfoEXT: sequenceCountAddress remap failed");
    }
}

void VulkanAddressReplacer::ProcessGetQueryPoolResults(VkDevice           device,
                                                       VkQueryPool        query_pool,
                                                       uint32_t           firstQuery,
                                                       uint32_t           queryCount,
                                                       size_t             dataSize,
                                                       void*              pData,
                                                       VkDeviceSize       stride,
                                                       VkQueryResultFlags flags)
{
    GFXRECON_UNREFERENCED_PARAMETER(device);

    // intercept queries containing acceleration-structure compaction-sizes
    auto it = as_compact_queries_.find(query_pool);
    if (it == as_compact_queries_.end() || pData == nullptr)
    {
        return;
    }

    // the caller only forwards VK_SUCCESS, so results are final unless partial results were requested without waiting
    if ((flags & VK_QUERY_RESULT_PARTIAL_BIT) && !(flags & VK_QUERY_RESULT_WAIT_BIT))
    {
        return;
    }

    const bool         is_64_bit   = flags & VK_QUERY_RESULT_64_BIT;
    const VkDeviceSize result_size = is_64_bit ? sizeof(uint64_t) : sizeof(uint32_t);

    // stride is ignored for a single query and may be zero
    const VkDeviceSize result_stride = queryCount == 1 ? result_size : stride;

    auto& queries = it->second;
    for (auto query_it = queries.begin(); query_it != queries.end();)
    {
        const auto& [as, query_index] = *query_it;

        if (query_index < firstQuery || query_index >= firstQuery + queryCount)
        {
            ++query_it;
            continue;
        }

        // assuming post-processing here, pData was already written
        const VkDeviceSize result_offset = (query_index - firstQuery) * result_stride;
        GFXRECON_ASSERT(result_offset + result_size <= dataSize);
        if (result_offset + result_size > dataSize)
        {
            ++query_it;
            continue;
        }

        const auto* result = static_cast<const uint8_t*>(pData) + result_offset;
        as_compact_sizes_[as] =
            is_64_bit ? *reinterpret_cast<const uint64_t*>(result) : *reinterpret_cast<const uint32_t*>(result);

        query_it = queries.erase(query_it);
    }

    if (queries.empty())
    {
        as_compact_queries_.erase(it);
    }
}

void VulkanAddressReplacer::ProcessBuildVulkanAccelerationStructuresMetaCommand(
    uint32_t                                     info_count,
    VkAccelerationStructureBuildGeometryInfoKHR* geometry_infos,
    VkAccelerationStructureBuildRangeInfoKHR**   range_infos,
    decode::VulkanDeviceAddressTracker&          address_tracker)
{
    if (info_count > 0 && init_queue_assets())
    {
        // reset/submit/sync command-buffer
        QueueSubmitHelper queue_submit_helper(
            device_table_.get(), device_, submit_asset_.command_buffer, queue_, submit_asset_.fence);

        // dummy-wrapper
        VulkanCommandBufferInfo command_buffer_info = {};
        command_buffer_info.handle                  = submit_asset_.command_buffer;
        ProcessCmdBuildAccelerationStructuresKHR(
            &command_buffer_info, info_count, geometry_infos, range_infos, address_tracker);

        // issue build-command
        auto injected = device_table_->Open();
        injected->CmdBuildAccelerationStructuresKHR(
            submit_asset_.command_buffer, info_count, geometry_infos, range_infos);
    }
}

void VulkanAddressReplacer::ProcessCopyVulkanAccelerationStructuresMetaCommand(
    uint32_t                                  info_count,
    VkCopyAccelerationStructureInfoKHR*       copy_infos,
    const decode::VulkanDeviceAddressTracker& address_tracker)
{
    if (copy_infos != nullptr && info_count > 0 && init_queue_assets())
    {
        // reset/submit/sync command-buffer
        QueueSubmitHelper queue_submit_helper(
            device_table_.get(), device_, submit_asset_.command_buffer, queue_, submit_asset_.fence);

        auto injected = device_table_->Open();

        for (uint32_t i = 0; i < info_count; ++i)
        {
            auto* copy_info = copy_infos + i;

            if (copy_info->src != VK_NULL_HANDLE && copy_info->dst != VK_NULL_HANDLE)
            {
                ProcessCmdCopyAccelerationStructuresKHR(copy_info, address_tracker);

                // issue copy command
                injected->CmdCopyAccelerationStructureKHR(submit_asset_.command_buffer, copy_info);
            }
            else
            {
                GFXRECON_LOG_ERROR("ProcessCopyVulkanAccelerationStructuresMetaCommand: missing handles");
            }
        }
    }
}

void VulkanAddressReplacer::ProcessVulkanAccelerationStructuresWritePropertiesMetaCommand(
    VkQueryType                               query_type,
    VkAccelerationStructureKHR                acceleration_structure,
    const decode::VulkanDeviceAddressTracker& address_tracker)
{
    if (!init_queue_assets() || !init_as_compact_query_pool())
    {
        return;
    }

    auto injected = device_table_->Open();

    // reset/submit/sync command-buffer
    {
        QueueSubmitHelper queue_submit_helper(
            device_table_.get(), device_, submit_asset_.command_buffer, queue_, submit_asset_.fence);

        ProcessCmdWriteAccelerationStructuresPropertiesKHR(
            1, &acceleration_structure, query_type, query_pool_, 0, address_tracker);

        // issue vkCmdResetQueryPool and vkCmdWriteAccelerationStructuresPropertiesKHR
        injected->CmdResetQueryPool(submit_asset_.command_buffer, query_pool_, 0, 1);
        injected->CmdWriteAccelerationStructuresPropertiesKHR(
            submit_asset_.command_buffer, 1, &acceleration_structure, query_type, query_pool_, 0);
    }

    VkDeviceSize compact_size = 0;

    // the above command-buffer is already synced here, retrieve result using vkGetQueryPoolResults
    injected->GetQueryPoolResults(device_,
                                  query_pool_,
                                  0,
                                  1,
                                  sizeof(VkDeviceSize),
                                  &compact_size,
                                  sizeof(VkDeviceSize),
                                  VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WAIT_BIT);

    // apply usual post-processing of queries
    ProcessGetQueryPoolResults(device_,
                               query_pool_,
                               0,
                               1,
                               sizeof(VkDeviceSize),
                               &compact_size,
                               sizeof(VkDeviceSize),
                               VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WAIT_BIT);
}

bool VulkanAddressReplacer::init_pipeline()
{
    if (pipeline_sbt_ != VK_NULL_HANDLE)
    {
        // assume already initialized
        return true;
    }

    auto injected = device_table_->Open();

    VkPushConstantRange push_constant_range = {};
    push_constant_range.stageFlags          = VK_SHADER_STAGE_COMPUTE_BIT;
    push_constant_range.offset              = 0;
    push_constant_range.size                = std::max(sizeof(replacer_params_sbt_t), sizeof(replacer_params_bda_t));

    VkPipelineLayoutCreateInfo pipeline_layout_info = {};
    pipeline_layout_info.sType                      = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipeline_layout_info.pNext                      = nullptr;
    pipeline_layout_info.flags                      = 0;
    pipeline_layout_info.setLayoutCount             = 0;
    pipeline_layout_info.pSetLayouts                = nullptr;
    pipeline_layout_info.pushConstantRangeCount     = 1;
    pipeline_layout_info.pPushConstantRanges        = &push_constant_range;

    VkResult result = injected->CreatePipelineLayout(device_, &pipeline_layout_info, nullptr, &pipeline_layout_);

    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_FATAL("VulkanAddressReplacer: failed in vkCreatePipelineLayout");
    }

    auto create_pipeline =
        [this, &injected](VkPipelineLayout layout, const auto& spirv, VkPipeline& out_pipeline) -> VkResult {
        using elem_t                                       = typename std::decay_t<decltype(spirv)>::value_type;
        VkShaderModule           compute_module            = VK_NULL_HANDLE;
        VkShaderModuleCreateInfo shader_module_create_info = {};
        shader_module_create_info.sType                    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        shader_module_create_info.pNext                    = VK_NULL_HANDLE;
        shader_module_create_info.flags                    = 0;
        shader_module_create_info.codeSize                 = spirv.size() * sizeof(elem_t);
        shader_module_create_info.pCode                    = reinterpret_cast<const uint32_t*>(spirv.data());

        VkResult result = injected->CreateShaderModule(device_, &shader_module_create_info, nullptr, &compute_module);

        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_FATAL("VulkanAddressReplacer: failed in vkCreateShaderModule");
            return result;
        }
        VkPipelineShaderStageCreateInfo stage_info = {};
        stage_info.sType                           = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stage_info.pNext                           = nullptr;
        stage_info.flags                           = 0;
        stage_info.stage                           = VK_SHADER_STAGE_COMPUTE_BIT;
        stage_info.module                          = compute_module;
        stage_info.pName                           = "main";
        stage_info.pSpecializationInfo             = nullptr;

        VkComputePipelineCreateInfo pipeline_create_info = {};
        pipeline_create_info.sType                       = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
        pipeline_create_info.layout                      = layout;
        pipeline_create_info.stage                       = stage_info;

        result = injected->CreateComputePipelines(
            device_, VK_NULL_HANDLE, 1, &pipeline_create_info, VK_NULL_HANDLE, &out_pipeline);

        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("VulkanAddressReplacer: pipeline creation failed");
        }

        if (result == VK_SUCCESS && set_debug_utils_object_name_fn_)
        {
            VkDebugUtilsObjectNameInfoEXT object_name_info = {};
            object_name_info.sType                         = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
            object_name_info.objectType                    = VK_OBJECT_TYPE_PIPELINE;
            object_name_info.objectHandle                  = VK_HANDLE_TO_UINT64(out_pipeline);
            object_name_info.pObjectName                   = "VulkanAddressReplacer internal pipeline";
            set_debug_utils_object_name_fn_(device_, &object_name_info);
        }

        if (compute_module != VK_NULL_HANDLE)
        {
            injected->DestroyShaderModule(device_, compute_module, nullptr);
        }

        return result;
    };

    // create SBT pipeline (hashmap search)
    if (create_pipeline(pipeline_layout_, g_replacer_sbt_comp, pipeline_sbt_) != VK_SUCCESS)
    {
        return false;
    }

    // create BDA pipeline (binary search)
    if (create_pipeline(pipeline_layout_, g_replacer_bda_binary_comp, pipeline_bda_) != VK_SUCCESS)
    {
        return false;
    }

    // create rehashing pipeline
    if (create_pipeline(pipeline_layout_, g_replacer_rehash_comp, pipeline_bda_rehash_) != VK_SUCCESS)
    {
        return false;
    }
    return true;
}

bool VulkanAddressReplacer::init_queue_assets()
{
    if (queue_ != VK_NULL_HANDLE)
    {
        return true;
    };

    auto injected = device_table_->Open();

    VkCommandPoolCreateInfo create_info = {};
    create_info.sType                   = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    create_info.pNext                   = nullptr;
    create_info.flags                   = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    create_info.queueFamilyIndex        = 0;

    VkResult result = injected->CreateCommandPool(device_, &create_info, nullptr, &command_pool_);
    if (result != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("VulkanAddressReplacer: internal command-pool creation failed");
        return false;
    }

    injected->GetDeviceQueue(device_, 0, 0, &queue_);
    GFXRECON_ASSERT(queue_ != VK_NULL_HANDLE);

    bool submit_asset_created = create_submit_asset(submit_asset_);
    return queue_ != VK_NULL_HANDLE && submit_asset_created;
}

bool VulkanAddressReplacer::init_as_compact_query_pool()
{
    if (query_pool_ != VK_NULL_HANDLE)
    {
        return true;
    }

    auto injected = device_table_->Open();

    VkQueryPoolCreateInfo pool_info;
    pool_info.sType              = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
    pool_info.pNext              = nullptr;
    pool_info.flags              = 0;
    pool_info.queryType          = VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_KHR;
    pool_info.queryCount         = 1;
    pool_info.pipelineStatistics = 0;
    if (injected->CreateQueryPool(device_, &pool_info, nullptr, &query_pool_) != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("VulkanAddressReplacer: internal query-pool creation failed");
        return false;
    }
    return true;
}

bool VulkanAddressReplacer::create_buffer(VulkanAddressReplacer::buffer_context_t& buffer_context,
                                          size_t                                   num_bytes,
                                          uint32_t                                 usage_flags,
                                          uint32_t                                 min_alignment,
                                          bool                                     use_host_mem,
                                          const std::string&                       name) const
{
    GFXRECON_ASSERT(util::is_pow_2(min_alignment));

    // 4kB min-size
    constexpr uint32_t min_buffer_size = 1 << 12;
    num_bytes = std::max<size_t>(util::aligned_value(num_bytes + min_alignment, min_alignment), min_buffer_size);

    // nothing to do
    if (num_bytes <= buffer_context.num_bytes)
    {
        return true;
    }

    auto injected = device_table_->Open();

    // free previous resources
    buffer_context = {};
    GFXRECON_NARROWING_ASSIGN(buffer_context.num_bytes, num_bytes);
    buffer_context.name = name;

    const VkBufferUsageFlags buffer_usage =
        VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT | usage_flags;

    buffer_context.temp_buffer = TemporaryBuffer(device_, resource_allocator_, *device_table_, num_bytes, buffer_usage);

    if (buffer_context.temp_buffer.handle == VK_NULL_HANDLE)
    {
        return false;
    }

    const VkMemoryPropertyFlags memory_property_flags =
        use_host_mem ? VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
                     : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;

    // derive the capture-time(!) memory-index from memory_property_flags.
    // memory_requirements.memoryTypeBits is a replay-device mask and must not be used to filter capture-device
    // memory-types. this index is only used to look up its property-flags, the actual replay-device memory-type
    // is picked by the rebind-allocator when the buffer is bound.
    constexpr uint32_t any_memory_type = std::numeric_limits<uint32_t>::max();
    const uint32_t     memory_type_index =
        graphics::GetMemoryTypeIndex(capture_memory_properties_, any_memory_type, memory_property_flags);

    GFXRECON_ASSERT(memory_type_index != std::numeric_limits<uint32_t>::max());

    VkMemoryAllocateFlagsInfo alloc_flags_info = {};
    alloc_flags_info.sType                     = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO;
    alloc_flags_info.flags                     = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;

    VkMemoryAllocateInfo alloc_info = {};
    alloc_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    alloc_info.pNext                = &alloc_flags_info;
    alloc_info.allocationSize       = buffer_context.temp_buffer.requirements.size;
    alloc_info.memoryTypeIndex      = memory_type_index;

    VkResult result = resource_allocator_->AllocateMemoryDirect(
        &alloc_info, nullptr, &buffer_context.device_memory, &buffer_context.memory_data);
    if (result != VK_SUCCESS)
    {
        buffer_context.device_memory = VK_NULL_HANDLE;
        return false;
    }

    VkMemoryPropertyFlags bound_memory_property_flags = 0;

    result = resource_allocator_->BindBufferMemory(buffer_context.temp_buffer.handle,
                                                   buffer_context.device_memory,
                                                   0,
                                                   buffer_context.temp_buffer.resource_data,
                                                   buffer_context.memory_data,
                                                   &bound_memory_property_flags);
    if (result != VK_SUCCESS)
    {
        return false;
    }

    // get device-address
    VkBufferDeviceAddressInfo address_info = {};
    address_info.sType                     = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
    address_info.buffer                    = buffer_context.temp_buffer.handle;
    buffer_context.device_address          = get_device_address_fn_(device_, &address_info);
    GFXRECON_ASSERT(buffer_context.device_address != 0);

    // ensure alignment for returned address
    auto aligned_address = util::aligned_value(buffer_context.device_address, min_alignment);
    GFXRECON_ASSERT(!min_alignment || !(aligned_address % min_alignment));
    auto offset                   = aligned_address - buffer_context.device_address;
    buffer_context.device_address = aligned_address;

    if (set_debug_utils_object_name_fn_)
    {
        VkDebugUtilsObjectNameInfoEXT object_name_info = {};
        object_name_info.sType                         = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
        object_name_info.objectType                    = VK_OBJECT_TYPE_BUFFER;
        object_name_info.objectHandle                  = VK_HANDLE_TO_UINT64(buffer_context.temp_buffer.handle);
        object_name_info.pObjectName                   = name.c_str();
        set_debug_utils_object_name_fn_(device_, &object_name_info);
    }

    if (use_host_mem)
    {
        // map buffer
        result = resource_allocator_->MapResourceMemoryDirect(
            VK_WHOLE_SIZE, 0, &buffer_context.mapped_data, buffer_context.temp_buffer.resource_data);
        GFXRECON_ASSERT(result == VK_SUCCESS);
        if (result != VK_SUCCESS)
        {
            return false;
        }
        buffer_context.mapped_data = static_cast<uint8_t*>(buffer_context.mapped_data) + offset;
    }
    return true;
}

void VulkanAddressReplacer::barrier(VkCommandBuffer      command_buffer,
                                    VkBuffer             buffer,
                                    VkPipelineStageFlags src_stage,
                                    VkAccessFlags        src_access,
                                    VkPipelineStageFlags dst_stage,
                                    VkAccessFlags        dst_access) const
{
    VkBufferMemoryBarrier barrier = {};
    barrier.sType                 = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
    barrier.buffer                = buffer;
    barrier.offset                = 0;
    barrier.size                  = VK_WHOLE_SIZE;
    barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.srcAccessMask                                     = src_access;
    barrier.dstAccessMask                                     = dst_access;

    auto injected = device_table_->Open();
    auto label    = device_table_->Label(injected, command_buffer, "Address replacer");
    injected->CmdPipelineBarrier(
        command_buffer, src_stage, dst_stage, VkDependencyFlags(0), 0, nullptr, 1, &barrier, 0, nullptr);
}

bool VulkanAddressReplacer::swap_acceleration_structure_handle(
    VkAccelerationStructureKHR& handle, const decode::VulkanDeviceAddressTracker& address_tracker)
{
    if (handle != VK_NULL_HANDLE)
    {
        // retrieve VkAccelerationStructureKHR -> VkDeviceAddress
        const auto* acceleration_structure_info = address_tracker.GetAccelerationStructureByHandle(handle);

        if (acceleration_structure_info != nullptr)
        {
            auto shadow_as_it = shadow_as_map_.find(acceleration_structure_info->replay_address);

            // only swap if the entry was created for this acceleration-structure,
            // otherwise it is a stale entry left behind by a destroyed structure at a recycled device-address
            if (shadow_as_it != shadow_as_map_.end() && shadow_as_it->second.origin_handle == handle)
            {
                handle = shadow_as_it->second.handle;
                return true;
            }
        }
    }
    return false;
}

void VulkanAddressReplacer::DestroyShadowResources(
    const VulkanAccelerationStructureKHRInfo* acceleration_structure_info)
{
    if (acceleration_structure_info != nullptr && acceleration_structure_info->handle != VK_NULL_HANDLE)
    {
        auto remove_as_size_it = as_compact_sizes_.find(acceleration_structure_info->handle);
        if (remove_as_size_it != as_compact_sizes_.end())
        {
            as_compact_sizes_.erase(remove_as_size_it);
        }

        // remove a potential shadow-structure along with the tracked acceleration-structure,
        // avoiding stale entries in case the device-address gets recycled by a future structure
        auto remove_shadow_as_it = shadow_as_map_.find(acceleration_structure_info->replay_address);
        if (remove_shadow_as_it != shadow_as_map_.end())
        {
            shadow_as_map_.erase(remove_shadow_as_it);
        }

        // remove retired shadow-structures
        retired_shadow_as_map_.erase(acceleration_structure_info->handle);

        // remove a potential replacement scratch-buffer
        auto remove_scratch_it = shadow_scratch_map_.find(acceleration_structure_info->handle);
        if (remove_scratch_it != shadow_scratch_map_.end())
        {
            shadow_scratch_map_.erase(remove_scratch_it);
        }
    }
}

void VulkanAddressReplacer::DestroyShadowResources(const VulkanBufferInfo*           buffer_info,
                                                   const VulkanDeviceAddressTracker& address_tracker)
{
    if (buffer_info != nullptr)
    {
        const auto& acceleration_structure_map = address_tracker.GetAccelerationStructureDeviceAddressMap();
        for (const auto& [capture_address, as_infos] : buffer_info->acceleration_structures_capture_addresses)
        {
            const auto& replay_address_it = acceleration_structure_map.find(capture_address);
            if (replay_address_it != acceleration_structure_map.end())
            {
                // shadow_as_map_ is keyed by replay-addresses
                auto remove_shadow_as_it = shadow_as_map_.find(replay_address_it->second);
                if (remove_shadow_as_it != shadow_as_map_.end())
                {
                    shadow_as_map_.erase(remove_shadow_as_it);
                }
            }

            for (const auto* as_info : as_infos)
            {
                if (as_info != nullptr)
                {
                    retired_shadow_as_map_.erase(as_info->handle);
                }
            }
        }
    }
}

void VulkanAddressReplacer::DestroyShadowResources(VkCommandBuffer handle)
{
    if (handle != VK_NULL_HANDLE)
    {
        auto shadow_sbt_it = shadow_sbt_map_.find(handle);
        if (shadow_sbt_it != shadow_sbt_map_.end())
        {
            shadow_sbt_map_.erase(shadow_sbt_it);
        }

        auto pipeline_sbt_it = pipeline_context_map_.find(handle);
        if (pipeline_sbt_it != pipeline_context_map_.end())
        {
            pipeline_context_map_.erase(pipeline_sbt_it);
        }

        auto submit_asset_it = submit_asset_map_.find(handle);
        if (submit_asset_it != submit_asset_map_.end())
        {
            submit_asset_map_.erase(submit_asset_it);
        }
    }
}

bool VulkanAddressReplacer::create_acceleration_asset(VulkanAddressReplacer::acceleration_structure_asset_t& as_asset,
                                                      VkAccelerationStructureTypeKHR                         type,
                                                      size_t num_buffer_bytes,
                                                      size_t num_scratch_bytes)
{
    auto injected = device_table_->Open();

    as_asset.device         = device_;
    as_asset.injected_calls = *device_table_;

    // create a replacement acceleration-structure with proper sized buffer
    bool success = create_buffer(as_asset.storage,
                                 num_buffer_bytes,
                                 VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR,
                                 0,
                                 false,
                                 "GFXR VulkanAddressReplacer::acceleration_structure_asset_t::storage");

    if (!success)
    {
        GFXRECON_LOG_ERROR("VulkanAddressReplacer::ProcessCmdBuildAccelerationStructuresKHR: "
                           "shadow-buffer creation failed");
        return false;
    }

    VkAccelerationStructureCreateInfoKHR as_create_info = {};
    as_create_info.sType                                = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR;
    as_create_info.buffer                               = as_asset.storage.temp_buffer.handle;
    as_create_info.size                                 = num_buffer_bytes;
    as_create_info.type                                 = type;

    VkResult res = injected->CreateAccelerationStructureKHR(device_, &as_create_info, nullptr, &as_asset.handle);

    if (res != VK_SUCCESS || as_asset.handle == VK_NULL_HANDLE)
    {
        GFXRECON_LOG_ERROR("ProcessCmdBuildAccelerationStructuresKHR: shadow "
                           "acceleration-structure creation failed");
        return false;
    }
    as_asset.size = num_buffer_bytes;

    VkAccelerationStructureDeviceAddressInfoKHR acceleration_address_info = {};
    acceleration_address_info.sType                 = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR;
    acceleration_address_info.accelerationStructure = as_asset.handle;
    as_asset.address = injected->GetAccelerationStructureDeviceAddressKHR(device_, &acceleration_address_info);
    GFXRECON_ASSERT(as_asset.address != 0);
    return true;
}

bool VulkanAddressReplacer::create_submit_asset(submit_asset_t& submit_asset)
{
    auto injected = device_table_->Open();

    // clear previous content and setup
    submit_asset.device         = device_;
    submit_asset.command_pool   = command_pool_;
    submit_asset.injected_calls = *device_table_;

    if (submit_asset.command_buffer == VK_NULL_HANDLE)
    {
        VkCommandBufferAllocateInfo alloc_info = {};
        alloc_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        alloc_info.pNext                       = nullptr;
        alloc_info.commandPool                 = command_pool_;
        alloc_info.level                       = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        alloc_info.commandBufferCount          = 1;
        VkResult result = injected->AllocateCommandBuffers(device_, &alloc_info, &submit_asset.command_buffer);
        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("VulkanAddressReplacer: internal command-buffer creation failed");
            return false;
        }

        // Because this command buffer was not allocated through the loader, it must be assigned a dispatch table.
        graphics::copy_dispatch_table_from_device(device_, submit_asset.command_buffer);
    }

    // create a fence
    if (submit_asset.fence == VK_NULL_HANDLE)
    {
        VkFenceCreateInfo fence_create_info;
        fence_create_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fence_create_info.pNext = nullptr;
        fence_create_info.flags = VK_FENCE_CREATE_SIGNALED_BIT;
        VkResult result         = injected->CreateFence(device_, &fence_create_info, nullptr, &submit_asset.fence);
        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("VulkanAddressReplacer: internal fence creation failed");
            return false;
        }
    }

    // create a signal-semaphore
    if (submit_asset.signal_semaphore.semaphore == VK_NULL_HANDLE)
    {
        VkSemaphoreCreateInfo semaphore_create_info = {};
        semaphore_create_info.sType                 = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        VkResult result                             = injected->CreateSemaphore(
            device_, &semaphore_create_info, nullptr, &submit_asset.signal_semaphore.semaphore);
        if (result != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("VulkanAddressReplacer: internal semaphore creation failed");
            return false;
        }
    }
    return true;
}

void VulkanAddressReplacer::run_compute_replace(const VulkanCommandBufferInfo*    command_buffer_info,
                                                const std::span<VkDeviceAddress>  addresses,
                                                const VulkanDeviceAddressTracker& address_tracker,
                                                VkPipelineStageFlags              sync_stage,
                                                std::span<const VkCommandBuffer>  clone_command_buffers)
{
    if (addresses.empty() || storage_bda_binary_.empty())
    {
        return;
    }

    // sort array to allow binary-search
    std::sort(storage_bda_binary_.begin(), storage_bda_binary_.end());

    std::unordered_set<VkBuffer> buffer_set;
    for (const VkDeviceAddress address : addresses)
    {

        if (auto* buffer_info = address_tracker.GetBufferByReplayDeviceAddress(address);
            buffer_info != nullptr && buffer_info->replay_address != 0)
        {
            // keep track of used handles
            buffer_set.insert(buffer_info->handle);
        }
    }

    auto injected = device_table_->Open();

    if (pipeline_bda_ == VK_NULL_HANDLE && !init_pipeline())
    {
        GFXRECON_LOG_WARNING_ONCE("VulkanAddressReplacer::run_compute_replace(): internal pipeline-creation failed")
        return;
    }

    // retrieve a storage-context
    auto& pipeline_context_bda = pipeline_context_map_[command_buffer_info->handle].emplace_back();

    // init/resize/rehash hashmap storage if necessary
    update_global_hashmap(command_buffer_info->handle);

    if (!create_buffer(pipeline_context_bda.storage_array,
                       sizeof(bda_element_t) * storage_bda_binary_.size(),
                       0,
                       0,
                       true,
                       "GFXR VulkanAddressReplacer storage_bda_binary_"))
    {
        GFXRECON_LOG_ERROR("VulkanAddressReplacer: storage-buffer creation failed");
        return;
    }

    memcpy(pipeline_context_bda.storage_array.mapped_data,
           storage_bda_binary_.data(),
           sizeof(bda_element_t) * storage_bda_binary_.size());

    size_t num_bytes = addresses.size() * sizeof(VkDeviceAddress);

    // create a buffer holding input-handles
    if (!create_buffer(pipeline_context_bda.input_handle_buffer,
                       num_bytes,
                       0,
                       0,
                       true,
                       "GFXR VulkanAddressReplacer input_handle_buffer_bda"))
    {
        GFXRECON_LOG_ERROR("VulkanAddressReplacer: input-handle-buffer creation failed");
        return;
    }
    memcpy(pipeline_context_bda.input_handle_buffer.mapped_data, addresses.data(), num_bytes);

    // a sorted array of bda_element_t
    replacer_params_bda_t replacer_params = {};
    replacer_params.address_array.storage = pipeline_context_bda.storage_array.device_address;
    GFXRECON_NARROWING_ASSIGN(replacer_params.address_array.size, storage_bda_binary_.size());

    // blacklist hashmap
    replacer_params.address_blacklist = hashmap_control_block_bda_binary_.device_address;

    // in-place
    replacer_params.input_handles  = pipeline_context_bda.input_handle_buffer.device_address;
    replacer_params.output_handles = pipeline_context_bda.input_handle_buffer.device_address;

    GFXRECON_NARROWING_ASSIGN(replacer_params.num_handles, addresses.size());

    // record into a command buffer that holds the state of command_buffer_info, e.g. one of its clones
    const auto record = [&](VkCommandBuffer command_buffer) {
        // pre memory-barrier
        for (const auto& buf : buffer_set)
        {
            barrier(command_buffer,
                    buf,
                    VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                    VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT,
                    VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                    VK_ACCESS_SHADER_WRITE_BIT);
        }

        auto label = device_table_->Label(injected, command_buffer, "Address replacer");
        injected->CmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline_bda_);

        // NOTE: using push-constants here requires us to re-establish the previous data, if any
        injected->CmdPushConstants(command_buffer,
                                   pipeline_layout_,
                                   VK_SHADER_STAGE_COMPUTE_BIT,
                                   0,
                                   sizeof(replacer_params_bda_t),
                                   &replacer_params);
        // dispatch workgroups
        constexpr uint32_t wg_size = 32;
        injected->CmdDispatch(command_buffer, util::div_up(replacer_params.num_handles, wg_size), 1, 1);

        // post memory-barrier
        for (const auto& buf : buffer_set)
        {
            barrier(command_buffer,
                    buf,
                    VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                    VK_ACCESS_SHADER_WRITE_BIT,
                    sync_stage,
                    VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT);
        }

        // synchronize host-reads
        barrier(command_buffer,
                hashmap_control_block_bda_binary_.temp_buffer.handle,
                VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                VK_ACCESS_SHADER_WRITE_BIT,
                VK_PIPELINE_STAGE_HOST_BIT,
                VK_ACCESS_HOST_READ_BIT);

        // set previous compute-pipeline, if any
        if (command_buffer_info->bound_pipelines.contains(VK_PIPELINE_BIND_POINT_COMPUTE))
        {
            const auto* previous_pipeline = object_table_->GetVkPipelineInfo(
                command_buffer_info->bound_pipelines.at(VK_PIPELINE_BIND_POINT_COMPUTE));
            GFXRECON_ASSERT(previous_pipeline);

            if (previous_pipeline != nullptr && previous_pipeline->handle != VK_NULL_HANDLE)
            {
                injected->CmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_COMPUTE, previous_pipeline->handle);
            }
        }

        // set previous push-constant data, if any
        RecordPushConstants(injected, command_buffer, command_buffer_info->push_constants);
    };

    record(command_buffer_info->handle);
    for (VkCommandBuffer clone_command_buffer : clone_command_buffers)
    {
        record(clone_command_buffer);
    }
}

void VulkanAddressReplacer::update_global_hashmap(VkCommandBuffer command_buffer)
{
    auto injected = device_table_->Open();

    // blacklist hashmap storage  >= 16 bytes * 2^12 slots (64kB)
    constexpr uint32_t hashmap_elem_size     = 2 * sizeof(VkDeviceSize);
    constexpr uint32_t hashmap_min_num_slots = 1U << 12U;

    //! define a maximum load_factor and grow factor for hashmap_storage_bda_binary_
    constexpr float max_load_factor = 0.25f;
    constexpr float grow_factor     = 2.f;

    std::optional<buffer_context_t> previous_hashmap_storage_bda_binary;
    std::optional<buffer_context_t> previous_hashmap_control_block;

    auto create_control_block = [this, hashmap_min_num_slots = hashmap_min_num_slots]() {
        // if that buffer already existed we read back some values
        bool init_address_blacklist = hashmap_control_block_bda_binary_.temp_buffer.handle == VK_NULL_HANDLE;

        // init hashmap control-block
        if (!create_buffer(hashmap_control_block_bda_binary_,
                           sizeof(gpu_array_t),
                           0,
                           0,
                           true,
                           "GFXR VulkanAddressReplacer hashmap_control_block_bda_binary_"))
        {
            return false;
        }
        auto& hashmap_control_block = *static_cast<gpu_array_t*>(hashmap_control_block_bda_binary_.mapped_data);

        if (init_address_blacklist)
        {
            hashmap_control_block.size     = 0;
            hashmap_control_block.capacity = hashmap_min_num_slots;
        }
        return true;
    };

    auto create_storage = [this, hashmap_elem_size = hashmap_elem_size](uint32_t capacity) {
        GFXRECON_ASSERT(util::is_pow_2(capacity));

        // global/device-mem hashmap-storage with atomic access, contains addresses which have already been replaced
        return create_buffer(hashmap_storage_bda_binary_,
                             hashmap_elem_size * capacity,
                             VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                             0,
                             false,
                             "GFXR VulkanAddressReplacer hashmap_storage_bda_binary_");
    };

    auto init_storage = [this, &injected, hashmap_elem_size = hashmap_elem_size](VkCommandBuffer command_buffer) {
        injected->CmdFillBuffer(command_buffer,
                                hashmap_storage_bda_binary_.temp_buffer.handle,
                                0,
                                hashmap_storage_bda_binary_.num_bytes,
                                0);
        barrier(command_buffer,
                hashmap_storage_bda_binary_.temp_buffer.handle,
                VK_PIPELINE_STAGE_TRANSFER_BIT,
                VK_ACCESS_TRANSFER_WRITE_BIT,
                VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT);

        auto& current_control_block    = *static_cast<gpu_array_t*>(hashmap_control_block_bda_binary_.mapped_data);
        current_control_block.capacity = hashmap_storage_bda_binary_.num_bytes / hashmap_elem_size;
        current_control_block.storage  = hashmap_storage_bda_binary_.device_address;
    };

    // if that buffer already existed we read back some values
    bool init_address_blacklist = hashmap_control_block_bda_binary_.temp_buffer.handle == VK_NULL_HANDLE;

    if (!create_control_block())
    {
        GFXRECON_LOG_ERROR("VulkanAddressReplacer: hashmap_control_block_bda_binary_ creation failed");
        return;
    }

    auto prev_buffer = hashmap_storage_bda_binary_.temp_buffer.handle;

    auto& hashmap_control_block = *reinterpret_cast<gpu_array_t*>(hashmap_control_block_bda_binary_.mapped_data);

    if (!create_storage(hashmap_control_block.capacity))
    {
        GFXRECON_LOG_ERROR("VulkanAddressReplacer: hashmap_storage_bda_binary_ creation failed");
        return;
    }

    if (!init_address_blacklist)
    {
        const float load_factor =
            static_cast<float>(hashmap_control_block.size) / static_cast<float>(hashmap_control_block.capacity);
        if (load_factor > max_load_factor)
        {
            // store previous storage
            previous_hashmap_storage_bda_binary = std::move(hashmap_storage_bda_binary_);
            previous_hashmap_control_block      = std::move(hashmap_control_block_bda_binary_);

            GFXRECON_LOG_DEBUG(
                "%s(): hashmap_control_block_bda_binary_: %d / %d (load-factor: %.2f) -> Resize (x %.1f) + Rehashing",
                __func__,
                hashmap_control_block.size,
                hashmap_control_block.capacity,
                hashmap_control_block.size / static_cast<float>(hashmap_control_block.capacity),
                grow_factor);
        }
    }

    // init hashmap storage
    if (prev_buffer != hashmap_storage_bda_binary_.temp_buffer.handle)
    {
        std::optional<QueueSubmitHelper> queue_submit_helper;

        if (command_buffer != submit_asset_.command_buffer)
        {
            if (!init_queue_assets())
            {
                GFXRECON_LOG_ERROR("%s(): cannot initialize a local command-buffer", __func__);
            }

            // reset/submit/sync command-buffer
            queue_submit_helper = QueueSubmitHelper(
                device_table_.get(), device_, submit_asset_.command_buffer, queue_, submit_asset_.fence);
            command_buffer = submit_asset_.command_buffer;
        }

        if (init_address_blacklist)
        {
            init_storage(command_buffer);
        }
        else
        {
            // we need a bigger boat. this will require running a local rehashing-dispatch
            GFXRECON_ASSERT(previous_hashmap_control_block && previous_hashmap_storage_bda_binary);
            GFXRECON_ASSERT(hashmap_control_block_bda_binary_.temp_buffer.handle == VK_NULL_HANDLE &&
                            hashmap_storage_bda_binary_.temp_buffer.handle == VK_NULL_HANDLE);

            // defer cleanup of previous control-block
            hashmap_control_block_bda_binary_prev_ = std::move(*previous_hashmap_control_block);

            const auto& previous_control_block =
                *static_cast<gpu_array_t*>(hashmap_control_block_bda_binary_prev_.mapped_data);

            // create new storage- and control-blocks
            create_control_block();
            create_storage(static_cast<uint32_t>(static_cast<float>(previous_control_block.capacity) * grow_factor));
            init_storage(command_buffer);

            struct rehash_params_t
            {
                VkDeviceAddress hashmap_old = 0;
                VkDeviceAddress hashmap_new = 0;
            };
            rehash_params_t rehash_params;
            rehash_params.hashmap_old = hashmap_control_block_bda_binary_prev_.device_address;
            rehash_params.hashmap_new = hashmap_control_block_bda_binary_.device_address;

            injected->CmdBindPipeline(
                submit_asset_.command_buffer, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline_bda_rehash_);
            injected->CmdPushConstants(submit_asset_.command_buffer,
                                       pipeline_layout_,
                                       VK_SHADER_STAGE_COMPUTE_BIT,
                                       0,
                                       sizeof(rehash_params_t),
                                       &rehash_params);
            // dispatch workgroups
            constexpr uint32_t wg_size = 32;
            injected->CmdDispatch(
                submit_asset_.command_buffer, util::div_up(previous_control_block.capacity, wg_size), 1, 1);
        }
    }
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
