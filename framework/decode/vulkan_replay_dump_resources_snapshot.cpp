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

#include "decode/vulkan_replay_dump_resources_snapshot.h"

#include "decode/vulkan_replay_dump_resources_as.h"
#include "decode/vulkan_replay_dump_resources_delegate.h"
#include "decode/vulkan_replay_dump_resources_windows.h"
#include "generated/generated_vulkan_enum_to_string.h"
#include "graphics/vulkan_resources_util.h"
#include "util/logging.h"
#include "util/options.h"

#include <algorithm>
#include <cinttypes>
#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

void MergeImageLayoutOverlay(ImageLayoutOverlay& dst, const ImageLayoutOverlay& src)
{
    for (const auto& [image_id, src_layouts] : src)
    {
        graphics::ImageLayoutMap& dst_layouts = dst[image_id];
        if (dst_layouts.IsInitialized())
        {
            dst_layouts.MergeFrom(src_layouts);
        }
        else
        {
            dst_layouts = src_layouts;
        }
    }
}

// The layouts the subresources of the image are in: the ones the queue submissions replayed so far left it in, with
// the overlays applied on top, in order.
static graphics::ImageLayoutMap CurrentImageLayouts(const VulkanImageInfo*                     image_info,
                                                    std::span<const ImageLayoutOverlay* const> layout_overlays)
{
    graphics::ImageLayoutMap layouts = image_info->subresource_layouts;
    for (const ImageLayoutOverlay* overlay : layout_overlays)
    {
        if (overlay == nullptr)
        {
            continue;
        }

        const auto entry = overlay->find(image_info->capture_id);
        if (entry != overlay->end())
        {
            layouts.MergeFrom(entry->second);
        }
    }

    return layouts;
}

// True when every subresource of the image is in the same layout, which is returned in layout
static bool FindUniformLayout(const graphics::ImageLayoutMap& layouts, VkImageLayout& layout)
{
    bool found = false;
    for (const VkImageAspectFlagBits aspect : graphics::kLayoutMapAspects)
    {
        if ((layouts.GetAspects() & aspect) == 0)
        {
            continue;
        }

        for (uint32_t mip = 0; mip < layouts.GetMipLevels(); ++mip)
        {
            for (uint32_t layer = 0; layer < layouts.GetArrayLayers(); ++layer)
            {
                const VkImageLayout subresource_layout = layouts.GetSubresourceLayout(aspect, mip, layer);
                if (!found)
                {
                    layout = subresource_layout;
                    found  = true;
                }
                else if (subresource_layout != layout)
                {
                    return false;
                }
            }
        }
    }

    return found;
}

static const char* ImageDumpResultToReason(ImageDumpResult result)
{
    switch (result)
    {
        case ImageDumpResult::kCanNotResolve:
            return "multisampled image cannot be resolved";
        case ImageDumpResult::kFormatNotSupported:
            return "format not supported";
        case ImageDumpResult::kNoGraphicsQueue:
            return "no graphics queue family that can access the image";
        default:
            return "cannot be dumped";
    }
}

// After these nothing else can be read either
static bool IsFatalError(VkResult result)
{
    return result == VK_ERROR_DEVICE_LOST;
}

ResourcesDumpingContext::ResourcesDumpingContext(
    std::shared_ptr<DumpingContextWindows>            windows,
    Index                                             bcb_index,
    Index                                             qs_index,
    const ResourcesRequestedIds&                      requested_ids,
    CommonObjectInfoTable&                            object_info_table,
    const VulkanReplayOptions&                        options,
    VulkanDumpResourcesDelegate&                      delegate,
    const util::Compressor*                           compressor,
    const DumpResourcesAccelerationStructuresContext& acceleration_structures_context,
    const VulkanPerDeviceContexts&                    device_contexts,
    const ImageLayoutOverlay&                         submission_layouts) :
    DumpingContextBase(std::move(windows),
                       bcb_index,
                       qs_index,
                       object_info_table,
                       options,
                       delegate,
                       compressor,
                       acceleration_structures_context,
                       device_contexts),
    requested_ids_(requested_ids), submission_layouts_(submission_layouts), device_info_(nullptr)
{}

void ResourcesDumpingContext::Release()
{
    snapshots_.clear();
    secondary_executions_.clear();
    execute_commands_layouts_.clear();
    block_snapshot_params_.dumped_resources.Reset();
    original_command_buffer_info_ = nullptr;
}

VkResult ResourcesDumpingContext::BeginCommandBuffer(const VulkanCommandBufferInfo*             orig_cmd_buf_info,
                                                     const graphics::VulkanInjectedDeviceCalls& dev_table,
                                                     const graphics::VulkanInstanceTable*       inst_table)
{
    // The windows' clones are the only execution of this command buffer, so there is nothing to allocate here
    const VkResult res = DumpingContextBase::BeginCommandBuffer(orig_cmd_buf_info, dev_table, inst_table);
    if (res != VK_SUCCESS)
    {
        return res;
    }

    device_info_ = object_info_table_.GetVkDeviceInfo(original_command_buffer_info_->parent_id);
    GFXRECON_ASSERT(device_info_ != nullptr);

    return VK_SUCCESS;
}

void ResourcesDumpingContext::Skip(DumpedResourcesInfo& dumped_resources,
                                   format::HandleId     capture_id,
                                   SkippedType          type,
                                   const std::string&   reason)
{
    dumped_resources.skipped_snapshot_resources.push_back({ capture_id, type, reason });
}

void ResourcesDumpingContext::CollectLiveResources(const ResourcesSnapshotDevice& device, Candidates& candidates) const
{
    const format::HandleId device_id = device.device_info->capture_id;

    object_info_table_.VisitVkBufferInfo([&](const VulkanBufferInfo* buffer_info) {
        if (buffer_info->parent_id == device_id)
        {
            candidates.buffers.push_back(buffer_info);
        }
    });

    object_info_table_.VisitVkImageInfo([&](const VulkanImageInfo* image_info) {
        if (image_info->parent_id == device_id)
        {
            candidates.images.emplace_back(image_info, nullptr);
        }
    });

    object_info_table_.VisitVkAccelerationStructureKHRInfo([&](const VulkanAccelerationStructureKHRInfo* as_info) {
        if (as_info->parent_id == device_id)
        {
            candidates.acceleration_structures.push_back(as_info);
        }
    });

    // The tables are not ordered. Dump in creation order, so that two replays of a capture list the same resources
    // in the same order.
    std::sort(candidates.buffers.begin(),
              candidates.buffers.end(),
              [](const VulkanBufferInfo* a, const VulkanBufferInfo* b) { return a->capture_id < b->capture_id; });
    std::sort(candidates.images.begin(), candidates.images.end(), [](const auto& a, const auto& b) {
        return a.first->capture_id < b.first->capture_id;
    });
    std::sort(candidates.acceleration_structures.begin(),
              candidates.acceleration_structures.end(),
              [](const VulkanAccelerationStructureKHRInfo* a, const VulkanAccelerationStructureKHRInfo* b) {
                  return a->capture_id < b->capture_id;
              });
}

void ResourcesDumpingContext::CollectRequestedResources(const std::vector<DumpResourcesResourceId>& requested_ids,
                                                        std::span<const ResourcesSnapshotDevice>    devices,
                                                        const ResourcesSnapshotDevice&              device,
                                                        bool                                        first_device,
                                                        Candidates&                                 candidates,
                                                        DumpedResourcesInfo& dumped_resources) const
{
    const format::HandleId device_id = device.device_info->capture_id;

    const auto belongs_to_snapshot = [&devices](format::HandleId parent_id) {
        return std::any_of(devices.begin(), devices.end(), [parent_id](const ResourcesSnapshotDevice& other) {
            return other.device_info->capture_id == parent_id;
        });
    };

    for (const DumpResourcesResourceId& requested : requested_ids)
    {
        const ImageSubresourceRanges* requested_range =
            requested.subresource_range.has_value() ? &requested.subresource_range.value() : nullptr;

        format::HandleId parent_id = format::kNullHandleId;
        SkippedType      type      = SkippedType::kUnknown;

        const CommonObjectInfoTable& object_info_table = object_info_table_;
        if (const VulkanBufferInfo* buffer_info = object_info_table.GetVkBufferInfo(requested.id))
        {
            parent_id = buffer_info->parent_id;
            type      = SkippedType::kBuffer;
            if (parent_id == device_id)
            {
                candidates.buffers.push_back(buffer_info);
            }
        }
        else if (const VulkanImageInfo* image_info = object_info_table.GetVkImageInfo(requested.id))
        {
            parent_id = image_info->parent_id;
            type      = SkippedType::kImage;
            if (parent_id == device_id)
            {
                candidates.images.emplace_back(image_info, requested_range);
            }
        }
        else if (const VulkanAccelerationStructureKHRInfo* as_info =
                     object_info_table.GetVkAccelerationStructureKHRInfo(requested.id))
        {
            parent_id = as_info->parent_id;
            type      = SkippedType::kAccelerationStructure;
            if (parent_id == device_id)
            {
                candidates.acceleration_structures.push_back(as_info);
            }
        }
        else
        {
            // Reported once, not once for each device
            if (first_device)
            {
                GFXRECON_LOG_WARNING("Dump resources: object %" PRIu64
                                     " requested for the snapshot after block %" PRIu64
                                     " is not a live buffer, image or acceleration structure there",
                                     requested.id,
                                     dumped_resources.cmd_index);
                Skip(dumped_resources,
                     requested.id,
                     type,
                     "not a live buffer, image or acceleration structure at this point");
            }
            continue;
        }

        if (first_device)
        {
            if (!belongs_to_snapshot(parent_id))
            {
                Skip(dumped_resources, requested.id, type, "belongs to another device");
            }

            if (requested_range != nullptr && type != SkippedType::kImage)
            {
                GFXRECON_LOG_WARNING("Dump resources: object %" PRIu64
                                     " requested for the snapshot after block %" PRIu64
                                     " is not an image. Its SubresourceRange is ignored.",
                                     requested.id,
                                     dumped_resources.cmd_index);
            }
        }
    }
}

VkResult ResourcesDumpingContext::DumpBufferResource(const DumpedResourceBase&      location,
                                                     const ResourcesSnapshotDevice& device,
                                                     const VulkanBufferInfo*        buffer_info,
                                                     ResourcesSnapshotParams&       params)
{
    DumpedResourcesInfo& dumped_resources = params.dumped_resources;

    const auto skip = [&](const std::string& reason) {
        Skip(dumped_resources, buffer_info->capture_id, SkippedType::kBuffer, reason);
        return VK_SUCCESS;
    };

    if (buffer_info->handle == VK_NULL_HANDLE || buffer_info->size == 0)
    {
        return skip("no buffer");
    }

    // A non zero value implies a successful vkBindBufferMemory. A buffer with sparse binding has none: what is
    // bound to it, and where, is not tracked.
    if (buffer_info->memory_property_flags == 0)
    {
        return skip(buffer_info->sparse_memory_property_flags.empty() ? "no memory bound" : "sparse binding");
    }

    // The snapshot also reads resources that the application does not use anymore. Their memory might be gone
    if (IsMemoryFreed(object_info_table_, buffer_info->memory_id))
    {
        return skip("memory was freed");
    }

    DumpedSnapshotResource& dumped = dumped_resources.dumped_snapshot_resources.emplace_back(
        location, DumpResourceType::kSnapshotBuffer, buffer_info->handle, buffer_info->capture_id, buffer_info->size);
    const DumpedBuffer& dumped_buffer = std::get<DumpedBuffer>(dumped.dumped_resource);

    VulkanDelegateDumpResourceContext res_info(device.instance_table, device.device_table, compressor_);
    res_info.dumped_resource    = &dumped;
    res_info.command_parameters = &params;
    res_info.dumped_data        = VulkanDelegateBufferDumpedData();
    auto& host_data             = std::get<VulkanDelegateBufferDumpedData>(res_info.dumped_data);

    const VkResult res = DumpBuffer(dumped_buffer,
                                    host_data.data,
                                    device.device_info,
                                    device.device_table,
                                    device.instance_table,
                                    object_info_table_);
    if (res != VK_SUCCESS)
    {
        dumped_resources.dumped_snapshot_resources.pop_back();
        if (IsFatalError(res))
        {
            return res;
        }

        return skip("read failed (" + util::ToString<VkResult>(res) + ")");
    }

    delegate_.DumpResource(res_info);

    return VK_SUCCESS;
}

VkResult ResourcesDumpingContext::DumpImageResource(const DumpedResourceBase&                  location,
                                                    const ResourcesSnapshotDevice&             device,
                                                    const VulkanImageInfo*                     image_info,
                                                    const ImageSubresourceRanges*              requested_range,
                                                    std::span<const ImageLayoutOverlay* const> layout_overlays,
                                                    ResourcesSnapshotParams&                   params)
{
    DumpedResourcesInfo& dumped_resources = params.dumped_resources;

    const auto skip = [&](const std::string& reason) {
        Skip(dumped_resources, image_info->capture_id, SkippedType::kImage, reason);
        return VK_SUCCESS;
    };

    if (image_info->handle == VK_NULL_HANDLE)
    {
        return skip("no image");
    }

    // The images of the virtual swapchain are images like any other. The images of a real swapchain can only be
    // accessed while the application has them acquired, which is not known here.
    const bool is_swapchain_image = image_info->swapchain_id != format::kNullHandleId;
    if (is_swapchain_image)
    {
        if (options_.swapchain_option != util::SwapchainOption::kVirtual)
        {
            return skip("swapchain image");
        }
    }
    else if (image_info->memory_property_flags == 0)
    {
        // A non zero value implies a successful vkBindImageMemory
        return skip(image_info->sparse_memory_property_flags.empty() ? "no memory bound" : "sparse binding");
    }
    else if (IsMemoryFreed(object_info_table_, image_info->memory_id))
    {
        return skip("memory was freed");
    }

    // The replay adds VK_IMAGE_USAGE_TRANSFER_SRC_BIT to every image when resources are dumped, but for these
    if ((image_info->usage & VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT) != 0)
    {
        return skip("transient attachment");
    }

    const ImageDumpResult can_dump = CanDumpImage(device.instance_table,
                                                  device.device_info->parent,
                                                  image_info,
                                                  device.device_info->property_feature_info,
                                                  device.device_info->version_extension_info,
                                                  device.device_info->enabled_queue_family_flags);
    if (can_dump != ImageDumpResult::kCanDump)
    {
        return skip(ImageDumpResultToReason(can_dump));
    }

    // An image is read in one layout, and is left in it. That is only right when the whole image is in that layout,
    // and it is only possible for a layout an image can be transitioned to.
    const graphics::ImageLayoutMap layouts = CurrentImageLayouts(image_info, layout_overlays);
    VkImageLayout                  layout  = VK_IMAGE_LAYOUT_UNDEFINED;
    if (!layouts.IsInitialized())
    {
        return skip("unknown layout");
    }

    if (!FindUniformLayout(layouts, layout))
    {
        return skip("mixed subresource layouts");
    }

    if (layout == VK_IMAGE_LAYOUT_UNDEFINED)
    {
        return skip("undefined layout");
    }

    if (layout == VK_IMAGE_LAYOUT_PREINITIALIZED)
    {
        return skip("preinitialized layout");
    }

    // The subresources that were asked for. Otherwise the first one, or all of them, as for the images the commands
    // dump.
    ImageSubresourceRanges subresource_range;
    if (requested_range != nullptr)
    {
        subresource_range = *requested_range;
    }
    else
    {
        const bool all_subresources = params.options.dump_all_image_subresources;

        subresource_range.aspect_mask      = graphics::GetFormatAspects(image_info->format);
        subresource_range.base_mip_level   = 0;
        subresource_range.level_count      = all_subresources ? VK_REMAINING_MIP_LEVELS : 1;
        subresource_range.base_array_layer = 0;
        subresource_range.layer_count      = all_subresources ? VK_REMAINING_ARRAY_LAYERS : 1;
        subresource_range.base_z           = 0;
        subresource_range.z_count          = all_subresources ? REMAINING_Z_INDICES : 1;
    }

    DumpedSnapshotResource& dumped = dumped_resources.dumped_snapshot_resources.emplace_back(
        location, DumpResourceType::kSnapshotImage, image_info, can_dump, layout);
    DumpedImage& dumped_image = std::get<DumpedImage>(dumped.dumped_resource);

    VulkanDelegateDumpResourceContext res_info(device.instance_table, device.device_table, compressor_);
    res_info.dumped_resource    = &dumped;
    res_info.command_parameters = &params;
    res_info.dumped_data        = VulkanDelegateImageDumpedData();
    auto& host_data             = std::get<VulkanDelegateImageDumpedData>(res_info.dumped_data);

    const VkResult res = DumpImage(dumped_image,
                                   layout,
                                   params.options.scale,
                                   params.options.dump_raw_images,
                                   subresource_range,
                                   host_data.data,
                                   device.device_info,
                                   device.device_table,
                                   device.instance_table,
                                   object_info_table_);
    if (res != VK_SUCCESS)
    {
        dumped_resources.dumped_snapshot_resources.pop_back();
        if (IsFatalError(res))
        {
            return res;
        }

        return skip("read failed (" + util::ToString<VkResult>(res) + ")");
    }

    // DumpImage succeeds without reading anything for a format it cannot fetch
    if (dumped_image.dumped_subresources.empty() || dumped_image.dumped_subresources.size() != host_data.data.size())
    {
        dumped_resources.dumped_snapshot_resources.pop_back();
        return skip("format cannot be read");
    }

    delegate_.DumpResource(res_info);

    return VK_SUCCESS;
}

VkResult ResourcesDumpingContext::DumpAccelerationStructureResource(const DumpedResourceBase&                 location,
                                                                    const ResourcesSnapshotDevice&            device,
                                                                    const VulkanAccelerationStructureKHRInfo* as_info,
                                                                    ResourcesSnapshotParams&                  params)
{
    DumpedResourcesInfo& dumped_resources = params.dumped_resources;

    const auto skip = [&](const std::string& reason) {
        Skip(dumped_resources, as_info->capture_id, SkippedType::kAccelerationStructure, reason);
        return VK_SUCCESS;
    };

    if (as_info->handle == VK_NULL_HANDLE)
    {
        return skip("no acceleration structure");
    }

    if (IsMemoryFreed(object_info_table_, *as_info))
    {
        return skip("buffer was destroyed or its memory was freed");
    }

    // What the acceleration structure was last built from, when the build was replayed with dump resources
    // enabled. One that was built before that, in the state setup section of a trimmed capture for instance, is only
    // serialized.
    std::shared_ptr<AccelerationStructureDumpResourcesContext> as_context;
    const auto context_entry = acceleration_structures_context_.find(as_info);
    if (context_entry != acceleration_structures_context_.end() && context_entry->second != nullptr)
    {
        as_context = context_entry->second;
    }
    else
    {
        as_context = std::make_shared<AccelerationStructureDumpResourcesContext>(
            as_info, device.device_table, object_info_table_, device_contexts_);
    }

    DumpedSnapshotResource& dumped =
        dumped_resources.dumped_snapshot_resources.emplace_back(location,
                                                                DumpResourceType::kSnapshotAccelerationStructure,
                                                                as_info,
                                                                params.options.dump_build_as_input_buffers);
    DumpedAccelerationStructure& dumped_as = std::get<DumpedAccelerationStructure>(dumped.dumped_resource);

    VulkanDelegateDumpResourceContext res_info(device.instance_table, device.device_table, compressor_);
    res_info.dumped_resource    = &dumped;
    res_info.command_parameters = &params;
    res_info.dumped_data        = VulkanDelegateAccelerationStructureDumpedData();
    auto& host_data             = std::get<VulkanDelegateAccelerationStructureDumpedData>(res_info.dumped_data);

    const VkResult res = DumpAccelerationStructure(dumped_as,
                                                   host_data.data,
                                                   as_context.get(),
                                                   acceleration_structures_context_,
                                                   device.device_info,
                                                   device.device_table,
                                                   object_info_table_,
                                                   *device.instance_table,
                                                   device_contexts_);
    if (res != VK_SUCCESS)
    {
        dumped_resources.dumped_snapshot_resources.pop_back();
        if (IsFatalError(res))
        {
            return res;
        }

        return skip("read failed (" + util::ToString<VkResult>(res) + ")");
    }

    delegate_.DumpResource(res_info);

    return VK_SUCCESS;
}

VkResult ResourcesDumpingContext::DumpSnapshot(const DumpedResourceBase&                   location,
                                               const std::vector<DumpResourcesResourceId>* requested_ids,
                                               std::span<const ResourcesSnapshotDevice>    devices,
                                               std::span<const ImageLayoutOverlay* const>  layout_overlays,
                                               ResourcesSnapshotParams&                    params)
{
    GFXRECON_ASSERT(location.ppl_stage == DumpResourcesPipelineStage::kResources);

    DumpedResourcesInfo& dumped_resources = params.dumped_resources;
    dumped_resources.Reset();
    dumped_resources.SetLocation(location);

    const bool restricted = (requested_ids != nullptr) && !requested_ids->empty();

    GFXRECON_LOG_INFO("Dumping %s after block index %" PRIu64,
                      restricted ? "the requested resources" : "every live resource",
                      location.cmd_index);

    bool first_device = true;
    for (const ResourcesSnapshotDevice& device : devices)
    {
        GFXRECON_ASSERT(device.device_info != nullptr);
        GFXRECON_ASSERT(device.device_table.IsValid());
        GFXRECON_ASSERT(device.instance_table != nullptr);

        Candidates candidates;
        if (restricted)
        {
            CollectRequestedResources(*requested_ids, devices, device, first_device, candidates, dumped_resources);
        }
        else
        {
            CollectLiveResources(device, candidates);
        }
        first_device = false;

        for (const VulkanBufferInfo* buffer_info : candidates.buffers)
        {
            const VkResult res = DumpBufferResource(location, device, buffer_info, params);
            if (res != VK_SUCCESS)
            {
                return res;
            }
        }

        for (const auto& [image_info, requested_range] : candidates.images)
        {
            const VkResult res =
                DumpImageResource(location, device, image_info, requested_range, layout_overlays, params);
            if (res != VK_SUCCESS)
            {
                return res;
            }
        }

        for (const VulkanAccelerationStructureKHRInfo* as_info : candidates.acceleration_structures)
        {
            const VkResult res = DumpAccelerationStructureResource(location, device, as_info, params);
            if (res != VK_SUCCESS)
            {
                return res;
            }
        }
    }

    if (devices.empty())
    {
        GFXRECON_LOG_WARNING("Dump resources: there is no device at the snapshot after block index %" PRIu64
                             ". Nothing was dumped for it.",
                             location.cmd_index);
    }

    GFXRECON_LOG_INFO("Dumped %zu resource(s), skipped %zu",
                      dumped_resources.dumped_snapshot_resources.size(),
                      dumped_resources.skipped_snapshot_resources.size());

    // The info of the snapshot goes out once everything is in place
    const VulkanDelegateDumpDrawCallContext snapshot_info{ DumpResourcesPipelineStage::kResources,
                                                           devices.empty() ? nullptr : devices.front().instance_table,
                                                           devices.empty() ? graphics::VulkanInjectedDeviceCalls()
                                                                           : devices.front().device_table,
                                                           &params };
    delegate_.DumpDrawCallInfo(snapshot_info);

    return VK_SUCCESS;
}

VkResult ResourcesDumpingContext::DumpBlockSnapshot(Index                                       block_index,
                                                    const std::vector<DumpResourcesResourceId>& requested_ids,
                                                    const DumpResourcesDumpingOptions&          dumping_options,
                                                    std::span<const ResourcesSnapshotDevice>    devices)
{
    // This is the context that has no command buffer
    GFXRECON_ASSERT(original_command_buffer_info_ == nullptr);

    block_snapshot_params_.options = GetCommandDumpingOptions(options_, &dumping_options);

    // Both indices of the (BeginCommandBuffer, QueueSubmit) pair are zero for a snapshot that is not taken inside a
    // command buffer, and there is no submit info to index into either.
    const DumpedResourceBase location(DumpResourcesPipelineStage::kResources,
                                      bcb_index_,
                                      block_index,
                                      qs_index_,
                                      0,
                                      0,
                                      UNDEFINED_INDEX,
                                      UNDEFINED_INDEX);

    // Nothing was recorded since the last queue submission that the replay does not know about, so the images are
    // in the layouts it tracks for them.
    return DumpSnapshot(location, &requested_ids, devices, {}, block_snapshot_params_);
}

// Every snapshot is a slot of the windows: the command it is taken after ends the clone taking work (window), so
// that the resources can be read right after that window executed, before the next one runs.
//
// With --dump-resources-before every slot has two windows. A snapshot has no "before": its second window is closed
// right away, empty, and the snapshot is dumped once that one has executed.
void ResourcesDumpingContext::AfterCommand(Index index)
{
    if (original_command_buffer_info_ == nullptr || !windows_->IsNextSlot(index, WindowSlot::Kind::kResources))
    {
        return;
    }

    // A command buffer cannot end inside a render pass instance, so a window cannot either. The slot is left open:
    // the windows close it when the command buffer ends, and report what else is not dumped because of it.
    if (original_command_buffer_info_->in_rendering_scope)
    {
        GFXRECON_LOG_ERROR("Dump resources: a Resources snapshot is requested after block index %" PRIu64
                           ", which is inside a render pass instance. A snapshot can only be taken outside of "
                           "render pass instances.",
                           index);
        return;
    }

    auto snapshot            = std::make_shared<Snapshot>();
    snapshot->params.options = SnapshotOptions(index);

    const auto requested_ids = requested_ids_.find(CommandLocation(bcb_index_, qs_index_, index));
    if (requested_ids != requested_ids_.end() && !requested_ids->second.empty())
    {
        snapshot->requested_ids = &requested_ids->second;
    }

    // The layouts the commands recorded so far leave images in. The command buffer has not executed yet: what the
    // images are in when it does is only known when it is submitted.
    snapshot->layouts = original_command_buffer_info_->image_layout_barriers;

    snapshots_.insert_or_assign(index, std::move(snapshot));

    windows_->FinalizeWindow();
    if (options_.dump_resources_before)
    {
        windows_->FinalizeWindow();
    }
}

void ResourcesDumpingContext::BeforeExecuteCommands()
{
    if (original_command_buffer_info_ != nullptr)
    {
        execute_commands_layouts_ = original_command_buffer_info_->image_layout_barriers;
    }
}

void ResourcesDumpingContext::AfterExecutedSecondary(const ImageLayoutOverlay& secondary_layouts)
{
    MergeImageLayoutOverlay(execute_commands_layouts_, secondary_layouts);
}

VkResult ResourcesDumpingContext::DumpSlot(const WindowSlot& slot,
                                           size_t            window_index,
                                           VkQueue           queue,
                                           Index             submit_info_index,
                                           Index             submit_info_cmd_buf_index)
{
    GFXRECON_UNREFERENCED_PARAMETER(queue);
    GFXRECON_ASSERT(slot.kind == WindowSlot::Kind::kResources);

    // With --dump-resources-before the snapshot is dumped after the second window of its slot, which is empty
    if (options_.dump_resources_before && !(window_index % 2))
    {
        return VK_SUCCESS;
    }

    const auto entry = snapshots_.find(slot.index);
    if (entry == snapshots_.end())
    {
        GFXRECON_LOG_ERROR("Could not find the snapshot requested after the command with index %" PRIu64, slot.index);
        GFXRECON_ASSERT(0);
        return VK_ERROR_UNKNOWN;
    }

    Snapshot& snapshot = *entry->second;

    // A snapshot taken inside a secondary: which vkCmdExecuteCommands ran this execution of it, and the layouts the
    // images were in when it did
    SecondaryIdentifiers      secondary_indices;
    const ImageLayoutOverlay* execute_commands_layouts = nullptr;
    if (slot.execute_index != UNDEFINED_INDEX)
    {
        // This map is filled in by MergeSecondarySnapshot, keyed by the primary's window
        const auto execution_entry = secondary_executions_.find(window_index);
        GFXRECON_ASSERT(execution_entry != secondary_executions_.end());
        if (execution_entry != secondary_executions_.end())
        {
            secondary_indices        = execution_entry->second.identifiers;
            execute_commands_layouts = &execution_entry->second.layouts;
        }
    }

    const DumpedResourceBase location(DumpResourcesPipelineStage::kResources,
                                      bcb_index_,
                                      slot.index,
                                      qs_index_,
                                      submit_info_index,
                                      submit_info_cmd_buf_index,
                                      secondary_indices.execute_cmds_index,
                                      secondary_indices.execute_cmds_cmd_buf_index);

    // The window that has just executed ends with the command of the snapshot. The images are in the layouts that
    // the submissions before this one left them in, then the command buffers of this submission that already ran,
    // then (for a secondary) the primary up to the vkCmdExecuteCommands, then this command buffer up to the command.
    const ImageLayoutOverlay* const layout_overlays[] = { &submission_layouts_,
                                                          execute_commands_layouts,
                                                          &snapshot.layouts };

    const ResourcesSnapshotDevice device{ device_info_, device_table_, instance_table_ };

    const VkResult res = DumpSnapshot(location,
                                      snapshot.requested_ids,
                                      std::span<const ResourcesSnapshotDevice>(&device, 1),
                                      layout_overlays,
                                      snapshot.params);
    if (res != VK_SUCCESS)
    {
        GFXRECON_LOG_ERROR("Error dumping the resources snapshot after block index %" PRIu64 " (%s)",
                           slot.index,
                           util::ToString<VkResult>(res).c_str());
        return res;
    }

    DumpResourcesProgress::Advance();

    return VK_SUCCESS;
}

void ResourcesDumpingContext::ResetDumpedResources()
{
    for (auto& [cmd_index, snapshot] : snapshots_)
    {
        snapshot->params.dumped_resources.Reset();
    }

    block_snapshot_params_.dumped_resources.Reset();
}

void ResourcesDumpingContext::PrepareSecondary(DumpingContextBase& secondary_owner)
{
    // A snapshot depends on no state of its command buffer, so a secondary inherits nothing from its primary
    GFXRECON_UNREFERENCED_PARAMETER(secondary_owner);
}

void ResourcesDumpingContext::ExecuteSecondarySlot(DumpingContextBase& secondary_owner,
                                                   const WindowSlot&   secondary_slot,
                                                   Index               execute_cmd_index,
                                                   Index               command_buffer_execute_index)
{
    GFXRECON_ASSERT(secondary_slot.kind == WindowSlot::Kind::kResources);

    auto& secondary_context = static_cast<ResourcesDumpingContext&>(secondary_owner);

    // With --dump-resources-before the slot has two windows, and the snapshot is dumped after the second one
    if (options_.dump_resources_before)
    {
        windows_->FinalizeWindow();
    }

    // The execution is keyed by the window of the primary that the snapshot is dumped after
    MergeSecondarySnapshot(secondary_context,
                           secondary_slot.index,
                           windows_->GetCurrentWindowIndex(),
                           execute_cmd_index,
                           command_buffer_execute_index);
    windows_->FinalizeWindow();
}

void ResourcesDumpingContext::MergeSecondarySnapshot(ResourcesDumpingContext& secondary_context,
                                                     Index                    cmd_index,
                                                     Index                    window_index,
                                                     Index                    execute_cmd_index,
                                                     Index                    command_buffer_execute_index)
{
    GFXRECON_ASSERT(windows_->GetCommandBufferLevel() == DumpResourcesCommandBufferLevel::kPrimary);

    // Share the snapshot of the secondary with the primary, which is the one submitted and dumped, and remember
    // under which of its windows and which vkCmdExecuteCommands this execution of it runs.
    const auto secondary_entry = secondary_context.snapshots_.find(cmd_index);
    if (secondary_entry == secondary_context.snapshots_.end())
    {
        GFXRECON_LOG_ERROR("Could not find the snapshot requested after the command with index %" PRIu64
                           " of a secondary command buffer",
                           cmd_index);
        GFXRECON_ASSERT(0);
        return;
    }

    snapshots_.insert_or_assign(cmd_index, secondary_entry->second);

    // Kept in this context and not with the snapshot: another primary that executes the same secondary shares it,
    // and its windows have the same indices.
    SecondaryExecution& execution                    = secondary_executions_[window_index];
    execution.identifiers.execute_cmds_index         = execute_cmd_index;
    execution.identifiers.execute_cmds_cmd_buf_index = command_buffer_execute_index;
    execution.layouts                                = execute_commands_layouts_;
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
