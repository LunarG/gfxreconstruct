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

#ifndef GFXRECON_DECODE_VULKAN_REPLAY_DUMP_RESOURCES_SNAPSHOT_H
#define GFXRECON_DECODE_VULKAN_REPLAY_DUMP_RESOURCES_SNAPSHOT_H

#include "decode/common_object_info_table.h"
#include "decode/vulkan_object_info.h"
#include "decode/vulkan_replay_dump_resources_common.h"
#include "decode/vulkan_replay_dump_resources_delegate_dumped_resources.h"
#include "decode/vulkan_replay_dump_resources_request.h"
#include "decode/vulkan_replay_options.h"
#include "format/format.h"
#include "generated/generated_vulkan_dispatch_table.h"
#include "graphics/vulkan_image_layout_map.h"
#include "graphics/vulkan_injected_calls.h"
#include "util/compressor.h"
#include "util/defines.h"

#include <cstddef>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan_core.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// The layouts that the commands of a command buffer leave images in, by capture ID of the image: what
// VulkanCommandBufferInfo::image_layout_barriers holds at some point of the recording. A subresource the commands did
// not transition is VK_IMAGE_LAYOUT_UNDEFINED there, which stands for "as it was".
using ImageLayoutOverlay = std::unordered_map<format::HandleId, graphics::ImageLayoutMap>;

// Applies the layouts of src on top of the ones of dst
void MergeImageLayoutOverlay(ImageLayoutOverlay& dst, const ImageLayoutOverlay& src);

// What a "Resources" snapshot dumped. The counterpart of the parameters the other dumping contexts keep for each of
// their commands.
struct ResourcesSnapshotParams
{
    // The options this snapshot is dumped with
    DumpResourcesCommandOptions options;

    DumpedResourcesInfo dumped_resources;
};

// A device whose resources are dumped, and what to call it with
struct ResourcesSnapshotDevice
{
    const VulkanDeviceInfo*              device_info{ nullptr };
    graphics::VulkanInjectedDeviceCalls  device_table;
    const graphics::VulkanInstanceTable* instance_table{ nullptr };
};

// This class handles the "Resources" snapshots: every live buffer, image and acceleration structure of a device, or
// the ones a request names. Each resource is read from the GPU as it is, handed to the delegate and released before
// the next one is read.
//
// For the snapshots that are taken inside a command buffer it owns the WindowSlot::Kind::kResources slots of the
// DumpingContextWindows of its (BeginCommandBuffer, QueueSubmit) pair. A snapshot is taken right after a command, so
// that command closes a window: once the windows have executed it, every resource holds exactly what the snapshot
// must show and is read as it is, the way the transfer context reads the destination of its commands. Nothing is
// recorded into the clones.
//
// The snapshots that are taken after a block which is not recorded in a command buffer have no command buffer to run
// through windows. One context, with windows that have no slots and on which BeginCommandBuffer is never called,
// takes all of them: see DumpBlockSnapshot.
class ResourcesDumpingContext : public DumpingContextBase
{
  public:
    // requested_ids holds the objects each snapshot taken inside a command buffer is restricted to.
    //
    // submission_layouts holds, while a queue submission is dumped, the layouts that the command buffers of that
    // submission which have already run left images in.
    ResourcesDumpingContext(std::shared_ptr<DumpingContextWindows>            windows,
                            Index                                             bcb_index,
                            Index                                             qs_index,
                            const ResourcesRequestedIds&                      requested_ids,
                            CommonObjectInfoTable&                            object_info_table,
                            const VulkanReplayOptions&                        options,
                            VulkanDumpResourcesDelegate&                      delegate,
                            const util::Compressor*                           compressor,
                            const DumpResourcesAccelerationStructuresContext& acceleration_structures_context,
                            const VulkanPerDeviceContexts&                    device_contexts,
                            const ImageLayoutOverlay&                         submission_layouts);

    ~ResourcesDumpingContext() override { Release(); }

    VkResult BeginCommandBuffer(const VulkanCommandBufferInfo*             orig_cmd_buf_info,
                                const graphics::VulkanInjectedDeviceCalls& dev_table,
                                const graphics::VulkanInstanceTable*       inst_table) override;

    // Called right after each command of the command buffer was recorded into the clone taking work. Closes the
    // window that ends with the command, if a snapshot was requested after it.
    void AfterCommand(Index index);

    // Called on the context of a command buffer right before a vkCmdExecuteCommands recorded in it is replayed, and
    // then once for each entry of its pCommandBuffers that was handled, in order, with the layouts the commands of
    // that secondary leave images in. Together they tell which layout an image is in when a snapshot is taken inside
    // one of the secondaries.
    void BeforeExecuteCommands();
    void AfterExecutedSecondary(const ImageLayoutOverlay& secondary_layouts);

    // Takes the snapshot requested after a block that is not recorded in a command buffer. Called on the context
    // that has no command buffer.
    //
    // devices are the ones that exist at that point. requested_ids restricts the snapshot to the named objects.
    // Empty: every live resource. dumping_options are the DumpingOptions of the snapshot in the request.
    //
    // The caller makes sure that everything submitted so far has executed. The images are read in the layouts the
    // replay tracks for them.
    VkResult DumpBlockSnapshot(Index                                       block_index,
                               const std::vector<DumpResourcesResourceId>& requested_ids,
                               const DumpResourcesDumpingOptions&          dumping_options,
                               std::span<const ResourcesSnapshotDevice>    devices);

    void Release();

    // DumpingContextBase
    VkResult DumpSlot(const WindowSlot& slot,
                      size_t            window_index,
                      VkQueue           queue,
                      Index             submit_info_index,
                      Index             submit_info_cmd_buf_index) override;

    void ResetDumpedResources() override;

    void PrepareSecondary(DumpingContextBase& secondary_owner) override;

    void ExecuteSecondarySlot(DumpingContextBase& secondary_owner,
                              const WindowSlot&   secondary_slot,
                              Index               execute_cmd_index,
                              Index               command_buffer_execute_index) override;

  private:
    // A snapshot that was reached while the command buffer was recorded
    struct Snapshot
    {
        // The objects the snapshot is restricted to. Null: every live resource.
        const std::vector<DumpResourcesResourceId>* requested_ids{ nullptr };

        // The layouts the commands of the command buffer left images in when the snapshot was reached
        ImageLayoutOverlay layouts;

        ResourcesSnapshotParams params;
    };

    // Used by the context of a primary: an execution of a snapshot of a secondary, by a vkCmdExecuteCommands
    struct SecondaryExecution
    {
        SecondaryIdentifiers identifiers;

        // The layouts the commands of the primary, and of the secondaries executed before this one, left images in
        // when the secondary was executed
        ImageLayoutOverlay layouts;
    };

    // Called from vkCmdExecuteCommands on the context of the primary: shares the snapshot of the secondary and stores
    // under which window of the primary and which vkCmdExecuteCommands this execution of it runs.
    void MergeSecondarySnapshot(ResourcesDumpingContext& secondary_context,
                                Index                    cmd_index,
                                Index                    window_index,
                                Index                    execute_cmd_index,
                                Index                    command_buffer_execute_index);

    using SkippedType = SkippedSnapshotResource::Type;

    // The resources to dump
    struct Candidates
    {
        std::vector<const VulkanBufferInfo*> buffers;

        // An image and the subresources asked of it, if any were
        std::vector<std::pair<const VulkanImageInfo*, const ImageSubresourceRanges*>> images;

        std::vector<const VulkanAccelerationStructureKHRInfo*> acceleration_structures;
    };

    // Dumps a snapshot. The work it must include has executed, and nothing else is using the resources.
    //
    // location says which snapshot this is: the block index it is taken after and, for one taken inside a command
    // buffer, which execution of that command buffer.
    //
    // requested_ids restricts the snapshot to the named objects. Null or empty: every live resource.
    //
    // layout_overlays are applied in order on top of the layouts that the queue submissions replayed so far left the
    // images in. Together they give the layout each image is in right now, which is the layout it is read in.
    //
    // A resource that cannot be read is listed in the output with the reason. The only errors returned are the ones
    // nothing can be dumped after, like a lost device.
    VkResult DumpSnapshot(const DumpedResourceBase&                   location,
                          const std::vector<DumpResourcesResourceId>* requested_ids,
                          std::span<const ResourcesSnapshotDevice>    devices,
                          std::span<const ImageLayoutOverlay* const>  layout_overlays,
                          ResourcesSnapshotParams&                    params);

    void CollectLiveResources(const ResourcesSnapshotDevice& device, Candidates& candidates) const;

    // The requested objects that belong to the device. An object of none of the devices is reported as skipped.
    void CollectRequestedResources(const std::vector<DumpResourcesResourceId>& requested_ids,
                                   std::span<const ResourcesSnapshotDevice>    devices,
                                   const ResourcesSnapshotDevice&              device,
                                   bool                                        first_device,
                                   Candidates&                                 candidates,
                                   DumpedResourcesInfo&                        dumped_resources) const;

    VkResult DumpBufferResource(const DumpedResourceBase&      location,
                                const ResourcesSnapshotDevice& device,
                                const VulkanBufferInfo*        buffer_info,
                                ResourcesSnapshotParams&       params);

    VkResult DumpImageResource(const DumpedResourceBase&                  location,
                               const ResourcesSnapshotDevice&             device,
                               const VulkanImageInfo*                     image_info,
                               const ImageSubresourceRanges*              requested_range,
                               std::span<const ImageLayoutOverlay* const> layout_overlays,
                               ResourcesSnapshotParams&                   params);

    VkResult DumpAccelerationStructureResource(const DumpedResourceBase&                 location,
                                               const ResourcesSnapshotDevice&            device,
                                               const VulkanAccelerationStructureKHRInfo* as_info,
                                               ResourcesSnapshotParams&                  params);

    static void Skip(DumpedResourcesInfo& dumped_resources,
                     format::HandleId     capture_id,
                     SkippedType          type,
                     const std::string&   reason);

    // Block index of the command a snapshot is taken after : the snapshot. Shared with the context of the primary
    // that executes the command buffer, when this is the context of a secondary.
    std::map<Index, std::shared_ptr<Snapshot>> snapshots_;

    // Keyed by the window of this primary that the execution runs in. Filled in by MergeSecondarySnapshot.
    std::map<Index, SecondaryExecution> secondary_executions_;

    // The layouts set by this command buffer before the vkCmdExecuteCommands that is being replayed, and by the
    // secondaries of it that were executed so far
    ImageLayoutOverlay execute_commands_layouts_;

    // What the last snapshot taken by DumpBlockSnapshot dumped
    ResourcesSnapshotParams block_snapshot_params_;

    const ResourcesRequestedIds& requested_ids_;
    const ImageLayoutOverlay&    submission_layouts_;

    const VulkanDeviceInfo* device_info_;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_REPLAY_DUMP_RESOURCES_SNAPSHOT_H
