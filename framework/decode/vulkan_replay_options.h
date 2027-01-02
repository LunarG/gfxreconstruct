/*
** Copyright (c) 2019-2020 Valve Corporation
** Copyright (c) 2019-2025 LunarG, Inc.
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

#ifndef GFXRECON_DECODE_VULKAN_REPLAY_OPTIONS_H
#define GFXRECON_DECODE_VULKAN_REPLAY_OPTIONS_H

#include "decode/replay_options.h"
#include "decode/vulkan_replay_dump_resources_request.h"

#include "decode/vulkan_resource_allocator.h"
#include "format/format.h"
#include "util/defines.h"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>
#include <optional>
#include <vulkan/vulkan_core.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

typedef std::function<VulkanResourceAllocator*()> CreateResourceAllocator;

enum class SkipGetFenceStatus
{
    NoSkip,
    SkipUnsuccessful,
    SkipAll,
    COUNT
};

// Default color attachment index selection for dump resources feature.
// This default value essentially defines to dump all attachments.
static constexpr int kUnspecifiedColorAttachment = -1;

struct VulkanReplayOptions : public ReplayOptions
{
    bool                    capture{ false };
    bool                    omit_pipeline_cache_data{ false };
    bool                    use_colorspace_fallback{ false };
    bool                    offscreen_swapchain_frame_boundary{ false };
    util::SwapchainOption   swapchain_option{ util::SwapchainOption::kVirtual };
    util::PresentModeOption present_mode_option{ util::PresentModeOption::kCapture };
    bool                    virtual_swapchain_skip_blit{ false };
    bool                    annotate_injected_commands{ false };

    // optionally override swapchain-images by providing an image debug-utils name
    std::string present_override_image_name;

    int32_t                      override_gpu_group_index{ -1 };
    int32_t                      surface_index{ -1 };
    CreateResourceAllocator      create_resource_allocator;
    std::string                  replace_shader_dir;
    SkipGetFenceStatus           skip_get_fence_status{ SkipGetFenceStatus::NoSkip };
    std::vector<util::UintRange> skip_get_fence_ranges;
    bool                         wait_before_present{ false };
    VkFlags                      debug_message_severity{ VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                    VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT };

    // Dumping resources related configurable replay options
    std::vector<BeginCmdBufQueueSubmitPair> BeginCommandBufferQueueSubmit_Indices;

    std::vector<RenderPassIndices> RenderPass_Indices;
    std::vector<CommandIndices>    Draw_Indices;
    CommandImageSubresource        DrawSubresources;

    std::vector<CommandIndices> Dispatch_Indices;
    CommandImageSubresource     DispatchSubresources;

    std::vector<CommandIndices> TraceRays_Indices;
    CommandImageSubresource     TraceRaysSubresources;

    std::vector<CommandIndices> Transfer_Indices;
    CommandImageSubresource     TransferSubresources;

    // "Resources" of the tree-shaped input json: snapshots of the live buffers, images and acceleration structures.
    //
    // Resources_Indices holds the snapshots taken inside a command buffer, right after the command with each block
    // index. A snapshot restricted to a list of objects has an entry in Resources_RequestedIds, the others dump
    // every live resource. TopLevelResources holds the snapshots taken right after a block that is not recorded in
    // a command buffer, sorted by block index.
    std::vector<CommandIndices>               Resources_Indices;
    ResourcesRequestedIds                     Resources_RequestedIds;
    std::vector<DumpResourcesResourceRequest> TopLevelResources;

    // ExecuteCommands block index : vector or BeginCommandBuffer indices of secondary cbs.
    std::vector<ExecuteCommands> ExecuteCommands_Indices;

    // "Position" of the tree-shaped input json: which appearances of a command buffer are dumped when it is listed
    // more than once in the pSubmits of a vkQueueSubmit or in the pCommandBuffers of a vkCmdExecuteCommands. Only
    // command buffers that were given a Position have an entry; the others are dumped at their first appearance.
    SubmitPositions  QueueSubmit_Positions;
    ExecutePositions ExecuteCommands_Positions;

    // "DumpingOptions" of the commands of the tree-shaped input json. CommandDumpingOptions holds the ones of the
    // Draw, Dispatch, TraceRays and Transfer entries and ResourcesDumpingOptions the ones of the snapshots taken
    // inside a command buffer. They are kept apart because the same block index can be both a dumped command and
    // a snapshot. The options of a snapshot in TopLevelResources are in its own entry.
    CommandDumpingOptionsMap CommandDumpingOptions;
    CommandDumpingOptionsMap ResourcesDumpingOptions;

    // The request as written in the tree-shaped input json, when that schema was used. The index vectors above are
    // always filled, for both schemas.
    std::optional<DumpResourcesRequest> dump_resources_request;

    std::string            dump_resources_block_indices;
    util::ScreenshotFormat dump_resources_image_format{ util::ScreenshotFormat::kBmp };

    // Flag to quickly check whether the feature is enabled or not
    bool  dumping_resources{ false };
    bool  dump_resources_dump_depth{ false };
    int   dump_resources_color_attachment_index{ kUnspecifiedColorAttachment };
    float dump_resources_scale{ 1.0f };
    bool  dump_resources_dump_vertex_index_buffer{ false };
    bool  dump_resources_json_per_command{ false };
    bool  dump_all_descriptors{ false };
    bool  dump_resources_dump_all_image_subresources{ false };
    bool  dump_resources_dump_raw_images{ false };
    bool  dump_resources_dump_separate_alpha{ false };
    bool  dump_resources_dump_unused_vertex_bindings{ false };
    bool  dump_resources_dump_build_AS_input_buffers{ false };

    // Schema version of the --dump-resources input json: the "SchemaVersion" of a tree-shaped file (1.0 when the key
    // is absent), 0.0 for the legacy flat schema. Reported in the header of the output json.
    uint8_t input_json_schema_major{ 0 };
    uint8_t input_json_schema_minor{ 0 };

    format::CompressionType dump_resources_binary_file_compression_type{ format::CompressionType::kNone };

    bool preload_measurement_range{ false };

    std::string load_pipeline_cache_filename;
    std::string save_pipeline_cache_filename;
    bool        add_new_pipeline_caches;

    // Time of instantiation of this struct.
    std::chrono::high_resolution_clock::time_point start_time{ std::chrono::high_resolution_clock::now() };

    // Milliseconds to wait before first queue submit.
    uint32_t wait_before_first_submit{ 0 };

    /// Wait for the GPU to become idle before each submit.
    bool idle_before_submit{ false };

    /// Serialize render passes by injecting an execution barrier before each render pass begin.
    bool serialize_render_passes{ false };

    /// Path to SPIR-V binary used for the compute dispatch warm-up pass.
    std::string frame_warm_up_spirv_path;

    // Workload scale factor for the compute dispatch warm-up pass.
    // A bigger `frame_warm_up_load` means more synthetic GPU work to ramp/stabilize GPU clocks before replay.
    uint32_t frame_warm_up_load{ 0 };

    /// Milliseconds to wait before starting to replay each frame.
    uint32_t wait_before_frame{ 0 };

    /// Serialize submit entries within one vkQueueSubmit/vkQueueSubmit2 call by chaining them with semaphores.
    bool serialize_queue_submissions{ false };

    /// Path to a replay event plugin library to load.
    std::string replay_event_plugin_path;

    /// Parameters to pass to the replay event plugin.
    std::string replay_event_plugin_params;

    /// Isolate render passes by splitting the command buffer into multiple submits.
    bool isolate_render_passes{ false };

    /// Prevent compute dispatches from overlapping adjacent transfer work by injecting
    /// a barrier before and after each dispatch.
    bool serialize_compute_and_transfer{ false };

    // Prevent querying properties of AHardwareBuffer that couldn't be re-created at replay time.
    bool omit_null_hardware_buffers{ false };
};

// Returns the options a command or a resource snapshot is dumped with. These are the top-level options with the
// DumpingOptions of the command applied on top. Pass nullptr for a command with no options of its own.
inline DumpResourcesCommandOptions GetCommandDumpingOptions(const VulkanReplayOptions&         options,
                                                            const DumpResourcesDumpingOptions* overrides = nullptr)
{
    DumpResourcesCommandOptions command_options;
    command_options.scale                       = options.dump_resources_scale;
    command_options.image_format                = options.dump_resources_image_format;
    command_options.color_attachment_index      = options.dump_resources_color_attachment_index;
    command_options.dump_depth                  = options.dump_resources_dump_depth;
    command_options.dump_vertex_index_buffer    = options.dump_resources_dump_vertex_index_buffer;
    command_options.dump_all_descriptors        = options.dump_all_descriptors;
    command_options.dump_all_image_subresources = options.dump_resources_dump_all_image_subresources;
    command_options.dump_raw_images             = options.dump_resources_dump_raw_images;
    command_options.dump_separate_alpha         = options.dump_resources_dump_separate_alpha;
    command_options.dump_unused_vertex_bindings = options.dump_resources_dump_unused_vertex_bindings;
    command_options.dump_build_as_input_buffers = options.dump_resources_dump_build_AS_input_buffers;

    if (overrides == nullptr)
    {
        return command_options;
    }

    // A key set on the command wins. The rest keep the top-level value
    command_options.scale        = overrides->scale.value_or(command_options.scale);
    command_options.image_format = overrides->image_format.value_or(command_options.image_format);
    command_options.color_attachment_index =
        overrides->color_attachment_index.value_or(command_options.color_attachment_index);
    command_options.dump_depth = overrides->dump_depth.value_or(command_options.dump_depth);
    command_options.dump_vertex_index_buffer =
        overrides->dump_vertex_index_buffer.value_or(command_options.dump_vertex_index_buffer);
    command_options.dump_all_descriptors =
        overrides->dump_all_descriptors.value_or(command_options.dump_all_descriptors);
    command_options.dump_all_image_subresources =
        overrides->dump_all_image_subresources.value_or(command_options.dump_all_image_subresources);
    command_options.dump_raw_images     = overrides->dump_raw_images.value_or(command_options.dump_raw_images);
    command_options.dump_separate_alpha = overrides->dump_separate_alpha.value_or(command_options.dump_separate_alpha);
    command_options.dump_unused_vertex_bindings =
        overrides->dump_unused_vertex_bindings.value_or(command_options.dump_unused_vertex_bindings);
    command_options.dump_build_as_input_buffers =
        overrides->dump_build_as_input_buffers.value_or(command_options.dump_build_as_input_buffers);

    return command_options;
}

// Same for the command at the given location, looked up in CommandDumpingOptions or ResourcesDumpingOptions
inline DumpResourcesCommandOptions GetCommandDumpingOptions(const VulkanReplayOptions&      options,
                                                            const CommandDumpingOptionsMap& commands_options,
                                                            const CommandLocation&          location)
{
    const auto entry = commands_options.find(location);
    return GetCommandDumpingOptions(options, entry != commands_options.end() ? &entry->second : nullptr);
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_REPLAY_OPTIONS_H
