/*
** Copyright (c) 2024-2025 LunarG, Inc.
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

#include "decode/custom_vulkan_struct_decoders.h"
#include "decode/vulkan_descriptor_utils.h"
#include "decode/vulkan_device_address_tracker.h"
#include "decode/vulkan_replay_dump_resources_common.h"
#include "decode/vulkan_replay_dump_resources_compute_ray_tracing.h"
#include "decode/vulkan_replay_dump_resources_delegate.h"
#include "decode/vulkan_replay_dump_resources_draw_calls.h"
#include "decode/vulkan_replay_dump_resources_transfer.h"
#include "decode/vulkan_object_info.h"
#include "decode/vulkan_replay_options.h"
#include "format/format.h"
#include "format/format_util.h"
#include "generated/generated_vulkan_enum_to_string.h"
#include "generated/generated_vulkan_struct_decoders.h"
#include "graphics/vulkan_submit_info_util.h"
#include "vulkan_replay_dump_resources.h"
#include "decode/vulkan_pnext_node.h"
#include "graphics/vulkan_struct_get_pnext.h"
#include "util/logging.h"

#include <algorithm>
#include <cinttypes>
#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <vulkan/vulkan_core.h>

#if !defined(_WIN32)
#include <dirent.h>
#endif

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// The entries of pCommandBuffers at which a secondary is dumped when the given vkCmdExecuteCommands of its parent
// executes it. A request that names none asks for the first appearance of the secondary: UNDEFINED_INDEX.
static std::vector<Index> RequestedExecutePositions(const VulkanReplayOptions& options,
                                                    Index                      parent_bcb_index,
                                                    Index                      qs_index,
                                                    Index                      execute_commands_index,
                                                    Index                      secondary_bcb_index)
{
    const auto entry = options.ExecuteCommands_Positions.find(
        ExecuteCommandsLocation{ parent_bcb_index, qs_index, execute_commands_index, secondary_bcb_index });
    if (entry == options.ExecuteCommands_Positions.end() || entry->second.empty())
    {
        return { UNDEFINED_INDEX };
    }

    return std::vector<Index>(entry->second.begin(), entry->second.end());
}

// The number of commands the request dumps. A command is dumped once for each time its command buffer is dumped: at
// each requested appearance of a primary in its vkQueueSubmit and, for a secondary, at each requested appearance in
// each vkCmdExecuteCommands that executes it, for every appearance of the command buffer that makes that call. A
// snapshot of the resources counts as a command.
static uint64_t CountDumpedCommands(const VulkanReplayOptions& options)
{
    const auto& rows = options.BeginCommandBufferQueueSubmit_Indices;

    const auto submit_appearances = [&options](const BeginCmdBufQueueSubmitPair& bcb_qs_pair) -> uint64_t {
        const auto entry = options.QueueSubmit_Positions.find(bcb_qs_pair);
        return (entry != options.QueueSubmit_Positions.end() && !entry->second.empty()) ? entry->second.size() : 1;
    };

    // How many times each secondary is dumped
    std::map<BeginCmdBufQueueSubmitPair, uint64_t> secondary_executions;
    for (size_t i = 0; i < rows.size() && i < options.ExecuteCommands_Indices.size(); ++i)
    {
        const auto& [bcb_index, qs_index] = rows[i];
        const uint64_t parent_appearances = submit_appearances(rows[i]);

        for (const auto& [execute_commands_index, secondary_bcbs] : options.ExecuteCommands_Indices[i])
        {
            for (const Index secondary_bcb : secondary_bcbs)
            {
                secondary_executions[{ secondary_bcb, qs_index }] +=
                    parent_appearances *
                    RequestedExecutePositions(options, bcb_index, qs_index, execute_commands_index, secondary_bcb)
                        .size();
            }
        }
    }

    const auto row_size = [](const std::vector<CommandIndices>& indices, size_t row) -> uint64_t {
        return row < indices.size() ? indices[row].size() : 0;
    };

    // The snapshots after a block that is not recorded in a command buffer are taken once each
    uint64_t total = options.TopLevelResources.size();
    for (size_t i = 0; i < rows.size(); ++i)
    {
        const uint64_t commands = row_size(options.Draw_Indices, i) + row_size(options.Dispatch_Indices, i) +
                                  row_size(options.TraceRays_Indices, i) + row_size(options.Transfer_Indices, i) +
                                  row_size(options.Resources_Indices, i);

        const auto secondary = secondary_executions.find(rows[i]);
        total += commands * (secondary != secondary_executions.end() ? secondary->second : submit_appearances(rows[i]));
    }

    return total;
}

// The build input buffers of an acceleration structure are cloned when it is built. This can be long before the
// command that dumps it. For that reason they are cloned if any command or snapshot of the request asks for them.
static bool AnyCommandDumpsBuildInputBuffers(const VulkanReplayOptions& options)
{
    if (options.dump_resources_dump_build_AS_input_buffers)
    {
        return true;
    }

    const auto asks_for_them = [](const DumpResourcesDumpingOptions& dumping_options) {
        return dumping_options.dump_build_as_input_buffers.value_or(false);
    };

    for (const CommandDumpingOptionsMap* commands_options :
         { &options.CommandDumpingOptions, &options.ResourcesDumpingOptions })
    {
        for (const auto& [location, dumping_options] : *commands_options)
        {
            if (asks_for_them(dumping_options))
            {
                return true;
            }
        }
    }

    for (const DumpResourcesResourceRequest& snapshot : options.TopLevelResources)
    {
        if (asks_for_them(snapshot.dumping_options))
        {
            return true;
        }
    }

    return false;
}

VulkanReplayDumpResourcesBase::VulkanReplayDumpResourcesBase(const VulkanReplayOptions&     options,
                                                             CommonObjectInfoTable*         object_info_table,
                                                             const VulkanPerDeviceContexts& device_contexts,
                                                             const graphics::InstanceDispatchTablesMap& instance_tables,
                                                             const graphics::DeviceDispatchTablesMap&   device_tables) :
    BeginCommandBufferQueueSubmit_Indices_(options.BeginCommandBufferQueueSubmit_Indices),
    submit_positions_(options.QueueSubmit_Positions), pending_block_snapshots_(options.TopLevelResources),
    active_contexts_(0), dump_resources_before_(options.dump_resources_before), object_info_table_(object_info_table),
    output_json_per_command(options.dump_resources_json_per_command), default_delegate_(nullptr),
    user_delegate_(nullptr), active_delegate_(nullptr), device_contexts_(device_contexts),
    instance_tables_(instance_tables), device_tables_(device_tables),
    dump_as_build_input_buffers_(AnyCommandDumpsBuildInputBuffers(options))
{
    capture_filename = std::filesystem::path(options.capture_filename).stem().string();

    if (options.dump_resources_binary_file_compression_type != format::CompressionType::kNone)
    {
        compressor_ = std::unique_ptr<util::Compressor>(
            format::CreateCompressor(options.dump_resources_binary_file_compression_type));
    }

    if (options.Draw_Indices.empty() && options.Dispatch_Indices.empty() && options.TraceRays_Indices.empty() &&
        options.Transfer_Indices.empty() && options.Resources_Indices.empty() && options.TopLevelResources.empty())
    {
        Release();
        return;
    }

    // Total targeted commands across the operation; each is counted once as it is dumped (DumpResourcesProgress).
    DumpResourcesProgress::Begin(CountDumpedCommands(options));

    if (user_delegate_ != nullptr)
    {
        active_delegate_ = user_delegate_;
    }
    else
    {
        // Use a default delegate if none was provided.
        default_delegate_ = std::make_unique<DefaultVulkanDumpResourcesDelegate>(options, *object_info_table);
        active_delegate_  = default_delegate_.get();
    }

    if (!options.dump_resources_json_per_command)
    {
        active_delegate_->Open();
    }

    // The snapshots after a block that is not recorded in a command buffer are not part of any command buffer. One
    // context takes all of them: it has no (BeginCommandBuffer, QueueSubmit) pair and its windows have no slots.
    if (!pending_block_snapshots_.empty())
    {
        auto no_slots = std::make_shared<DumpingContextWindows>(
            nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, *object_info_table_, options);
        block_snapshot_context_ = std::make_unique<ResourcesDumpingContext>(std::move(no_slots),
                                                                            0,
                                                                            0,
                                                                            options.Resources_RequestedIds,
                                                                            *object_info_table_,
                                                                            options,
                                                                            *active_delegate_,
                                                                            compressor_.get(),
                                                                            acceleration_structures_context_,
                                                                            device_contexts,
                                                                            submission_layouts_);
    }

    // The windows are the only execution of a command buffer that draw calls, dispatches, trace rays or transfer
    // commands are dumped from, or that a snapshot of the resources is taken in, and every dumped command of it is a
    // slot. The dumping contexts own the slots of their commands.
    const auto create_windows = [&](const CommandIndices* draw_indices,
                                    const CommandIndices* dispatch_indices,
                                    const CommandIndices* trace_rays_indices,
                                    const CommandIndices* transfer_indices,
                                    const CommandIndices* resources_indices,
                                    size_t                dump_args_row,
                                    decode::Index         bcb_index,
                                    decode::Index         qs_index) {
        const auto* renderpass_indices =
            dump_args_row < options.RenderPass_Indices.size() ? &options.RenderPass_Indices[dump_args_row] : nullptr;
        const auto& windows = std::make_shared<DumpingContextWindows>(draw_indices,
                                                                      dispatch_indices,
                                                                      trace_rays_indices,
                                                                      transfer_indices,
                                                                      resources_indices,
                                                                      renderpass_indices,
                                                                      *object_info_table,
                                                                      options);
        dumping_context_windows_.emplace(std::make_pair(bcb_index, qs_index), windows);
        return windows;
    };

    const auto create_draw_call_context =
        [&](const std::shared_ptr<DumpingContextWindows>& windows, decode::Index bcb_index, decode::Index qs_index) {
            auto dc_context = std::make_shared<DrawCallsDumpingContext>(windows,
                                                                        bcb_index,
                                                                        qs_index,
                                                                        options.DrawSubresources,
                                                                        *object_info_table,
                                                                        options,
                                                                        *active_delegate_,
                                                                        compressor_.get(),
                                                                        acceleration_structures_context_,
                                                                        device_contexts);
            windows->SetSlotOwner(WindowSlot::Kind::kDraw, dc_context);
            draw_call_contexts_.emplace(std::make_pair(bcb_index, qs_index), dc_context);
        };

    const auto create_dispatch_trace_rays_context =
        [&](const std::shared_ptr<DumpingContextWindows>& windows, decode::Index bcb_index, decode::Index qs_index) {
            auto dr_context = std::make_shared<DispatchTraceRaysDumpingContext>(windows,
                                                                                options.DispatchSubresources,
                                                                                bcb_index,
                                                                                qs_index,
                                                                                options.TraceRaysSubresources,
                                                                                *object_info_table_,
                                                                                options,
                                                                                *active_delegate_,
                                                                                compressor_.get(),
                                                                                acceleration_structures_context_,
                                                                                device_contexts);
            windows->SetSlotOwner(WindowSlot::Kind::kDispatch, dr_context);
            windows->SetSlotOwner(WindowSlot::Kind::kTraceRays, dr_context);
            dispatch_ray_contexts_.emplace(std::make_pair(bcb_index, qs_index), dr_context);
        };

    const auto create_transfer_context =
        [&](const std::shared_ptr<DumpingContextWindows>& windows, decode::Index bcb_index, decode::Index qs_index) {
            auto transfer_context = std::make_shared<TransferDumpingContext>(windows,
                                                                             bcb_index,
                                                                             qs_index,
                                                                             *object_info_table_,
                                                                             options,
                                                                             *active_delegate_,
                                                                             compressor_.get(),
                                                                             acceleration_structures_context_,
                                                                             replaced_acceleration_structures_context_,
                                                                             device_contexts);
            windows->SetSlotOwner(WindowSlot::Kind::kTransfer, transfer_context);
            transfer_contexts_.emplace(std::make_pair(bcb_index, qs_index), transfer_context);
        };

    const auto create_resources_context =
        [&](const std::shared_ptr<DumpingContextWindows>& windows, decode::Index bcb_index, decode::Index qs_index) {
            auto resources_context = std::make_shared<ResourcesDumpingContext>(windows,
                                                                               bcb_index,
                                                                               qs_index,
                                                                               options.Resources_RequestedIds,
                                                                               *object_info_table_,
                                                                               options,
                                                                               *active_delegate_,
                                                                               compressor_.get(),
                                                                               acceleration_structures_context_,
                                                                               device_contexts,
                                                                               submission_layouts_);
            windows->SetSlotOwner(WindowSlot::Kind::kResources, resources_context);
            resources_contexts_.emplace(std::make_pair(bcb_index, qs_index), resources_context);
        };

    for (size_t i = 0; i < BeginCommandBufferQueueSubmit_Indices_.size(); ++i)
    {
        const decode::Index qs_index  = BeginCommandBufferQueueSubmit_Indices_[i].second;
        const decode::Index bcb_index = BeginCommandBufferQueueSubmit_Indices_[i].first;
        const bool          has_draw  = i < options.Draw_Indices.size() && options.Draw_Indices[i].size();
        const bool has_dispatch       = (i < options.Dispatch_Indices.size() && options.Dispatch_Indices[i].size()) ||
                                  (i < options.TraceRays_Indices.size() && options.TraceRays_Indices[i].size());
        const bool has_transfer = i < options.Transfer_Indices.size() && options.Transfer_Indices[i].size();

        const CommandIndices* draw_indices = has_draw ? &options.Draw_Indices[i] : nullptr;
        const CommandIndices* dispatch_indices =
            (i < options.Dispatch_Indices.size() && options.Dispatch_Indices[i].size()) ? &options.Dispatch_Indices[i]
                                                                                        : nullptr;
        const CommandIndices* trace_rays_indices =
            (i < options.TraceRays_Indices.size() && options.TraceRays_Indices[i].size())
                ? &options.TraceRays_Indices[i]
                : nullptr;

        // Zero BeginCommandBuffer and QueueSubmit indices indicates that there is request to dump transfer commands
        // from the state setup section.
        const bool state_setup = !qs_index && !bcb_index;

        // The transfer commands of a command buffer are slots of its windows, like every other dumped command. The
        // meta commands of the state setup section are not recorded in a command buffer, so they have no windows.
        const CommandIndices* transfer_indices =
            (has_transfer && !state_setup) ? &options.Transfer_Indices[i] : nullptr;

        // The snapshots taken inside the command buffer are slots too
        const CommandIndices* resources_indices =
            (i < options.Resources_Indices.size() && options.Resources_Indices[i].size() && !state_setup)
                ? &options.Resources_Indices[i]
                : nullptr;

        if (has_draw || has_dispatch || transfer_indices != nullptr || resources_indices != nullptr)
        {
            const std::shared_ptr<DumpingContextWindows> windows = create_windows(draw_indices,
                                                                                  dispatch_indices,
                                                                                  trace_rays_indices,
                                                                                  transfer_indices,
                                                                                  resources_indices,
                                                                                  i,
                                                                                  bcb_index,
                                                                                  qs_index);

            if (has_draw)
            {
                create_draw_call_context(windows, bcb_index, qs_index);
            }

            if (has_dispatch)
            {
                create_dispatch_trace_rays_context(windows, bcb_index, qs_index);
            }

            if (transfer_indices != nullptr)
            {
                create_transfer_context(windows, bcb_index, qs_index);
            }

            if (resources_indices != nullptr)
            {
                create_resources_context(windows, bcb_index, qs_index);
            }
        }

        if (has_transfer && state_setup)
        {
            // The meta commands of the state setup section are not recorded in a command buffer
            state_setup_transfer_context_ =
                std::make_unique<StateSetupTransferDumpingContext>(&options.Transfer_Indices[i],
                                                                   *object_info_table_,
                                                                   instance_tables,
                                                                   device_tables,
                                                                   options,
                                                                   *active_delegate_,
                                                                   device_contexts,
                                                                   acceleration_structures_context_,
                                                                   compressor_.get());
        }

        if (state_setup)
        {
            active_contexts_ = 1;
        }
    }

    // Once all contexts are created do a second pass and assign the secondaries to the primaries they are executed
    // from. For each pair (BCBp, QS) for a primary that executes a secondary there should be the secondary's
    // corresponding (BCBs, QS) pair. QS is the same block index for both Primary and Secondary since in the end they
    // are submitted in the same QueueSubmit index. A primary that has one BCB but is submitted in multiple QS is a
    // different context and should be paired with the corresponding secondary's context (if that secondary is marked
    // for dumping too).
    //
    // An example:
    // (BCBp, QS0), (BCBp, QS1), (BCBs, QS0), (BCBs, QS1)
    // The same recorded primary (BSBp) is marked for dumping in two different queue submissions (QS0 and QS1).
    // The primary executes the secondary recorded in BCBs. This request will create 4 windows:
    // (BCBp, QS0): Primary windows 0 (PW0)
    // (BCBp, QS1): Primary windows 1 (PW1)
    // (BCBs, QS0): Secondary windows 0 (SW0)
    // (BCBs, QS1): Secondary windows 1 (SW1)
    // PW0 must be assigned with SW0 and PW1 with SW1.
    for (size_t i = 0;
         i < options.BeginCommandBufferQueueSubmit_Indices.size() && i < options.ExecuteCommands_Indices.size();
         ++i)
    {
        if (options.ExecuteCommands_Indices[i].empty())
        {
            continue;
        }

        const decode::Index bcb_index = BeginCommandBufferQueueSubmit_Indices_[i].first;
        const decode::Index qs_index  = BeginCommandBufferQueueSubmit_Indices_[i].second;

        std::shared_ptr<DumpingContextWindows> primary_windows =
            FindContext(dumping_context_windows_, bcb_index, qs_index);
        for (auto& [execute_commands_index, secondary_bcbs] : options.ExecuteCommands_Indices[i])
        {
            for (auto& secondary_bcb : secondary_bcbs)
            {
                std::shared_ptr<DumpingContextWindows> secondary_windows =
                    FindContext(dumping_context_windows_, secondary_bcb, qs_index);
                if (secondary_windows == nullptr)
                {
                    continue;
                }

                // If a primary has not been marked for dumping but executes a secondary that has been marked, then
                // that primary will not have windows created. Create them now.
                if (primary_windows == nullptr)
                {
                    primary_windows =
                        create_windows(nullptr, nullptr, nullptr, nullptr, nullptr, i, bcb_index, qs_index);
                }

                // The slots of the secondary become slots of the primary, which is the one submitted and dumped. So
                // the primary needs a dumping context for every kind of command its secondaries dump, even if none
                // of its own commands are dumped.
                if (secondary_windows->HasSlotOwner(WindowSlot::Kind::kDraw) &&
                    !primary_windows->HasSlotOwner(WindowSlot::Kind::kDraw))
                {
                    create_draw_call_context(primary_windows, bcb_index, qs_index);
                }

                if (secondary_windows->HasSlotOwner(WindowSlot::Kind::kDispatch) &&
                    !primary_windows->HasSlotOwner(WindowSlot::Kind::kDispatch))
                {
                    create_dispatch_trace_rays_context(primary_windows, bcb_index, qs_index);
                }

                if (secondary_windows->HasSlotOwner(WindowSlot::Kind::kTransfer) &&
                    !primary_windows->HasSlotOwner(WindowSlot::Kind::kTransfer))
                {
                    create_transfer_context(primary_windows, bcb_index, qs_index);
                }

                if (secondary_windows->HasSlotOwner(WindowSlot::Kind::kResources) &&
                    !primary_windows->HasSlotOwner(WindowSlot::Kind::kResources))
                {
                    create_resources_context(primary_windows, bcb_index, qs_index);
                }

                // One assignment for each appearance of the secondary that is dumped in this call: every execution
                // gets slots of its own in the primary.
                for (const Index position :
                     RequestedExecutePositions(options, bcb_index, qs_index, execute_commands_index, secondary_bcb))
                {
                    primary_windows->AssignSecondary(execute_commands_index, secondary_windows, position);
                }
            }
        }
    }

    // Number of command buffers of the windows need to be recalculated when dumping resources from
    // secondaries. This is done in a separate pass since we need to be sure that all assignments have been completed.
    if (!options.ExecuteCommands_Indices.empty())
    {
        for (size_t i = 0;
             i < BeginCommandBufferQueueSubmit_Indices_.size() && i < options.ExecuteCommands_Indices.size();
             ++i)
        {
            if (options.ExecuteCommands_Indices[i].empty())
            {
                continue;
            }

            const uint64_t bcb_index = BeginCommandBufferQueueSubmit_Indices_[i].first;
            const uint64_t qs_index  = BeginCommandBufferQueueSubmit_Indices_[i].second;

            std::shared_ptr<DumpingContextWindows> primary_windows =
                FindContext(dumping_context_windows_, bcb_index, qs_index);
            if (primary_windows != nullptr)
            {
                primary_windows->RecalculateCommandBuffers();
            }
        }
    }

    // Append the tail clones last: every context and secondary assignment exists by now, the command buffer
    // counts are final, and nothing has been recorded yet. Each primary does it for its whole family.
    for (auto& [bcb_qs_pair, windows] : dumping_context_windows_)
    {
        if (windows->IsPrimary())
        {
            windows->AppendTailClones();
        }
    }

    // A command buffer of the request that has no windows by now has nothing to dump: no command of its own, and no
    // secondary that has any.
    std::erase_if(BeginCommandBufferQueueSubmit_Indices_, [this](const BeginCmdBufQueueSubmitPair& bcb_qs_pair) {
        const bool state_setup = !bcb_qs_pair.first && !bcb_qs_pair.second;
        if (state_setup || dumping_context_windows_.contains(bcb_qs_pair))
        {
            return false;
        }

        submit_positions_.erase(bcb_qs_pair);
        return true;
    });
}

VulkanReplayDumpResourcesBase::~VulkanReplayDumpResourcesBase()
{
    Release();
}

void VulkanReplayDumpResourcesBase::Release()
{
    // active_delegate_ could be nullptr because constructor could return before creating delegate.
    if (active_delegate_)
    {
        active_delegate_->Close();
        active_delegate_  = nullptr;
        default_delegate_ = nullptr;
    }
    draw_call_contexts_.clear();
    dispatch_ray_contexts_.clear();
    transfer_contexts_.clear();
    resources_contexts_.clear();
    dumping_context_windows_.clear();
    submission_layouts_.clear();

    // Whatever is still pending by now is not going to be dumped: the replay ended, or failed, before its block
    for (const DumpResourcesResourceRequest& snapshot : pending_block_snapshots_)
    {
        GFXRECON_LOG_ERROR("Dump resources: the Resources snapshot requested after block index %" PRIu64
                           " was not taken.",
                           snapshot.index);
    }
    pending_block_snapshots_.clear();
    block_snapshot_context_.reset();
    state_setup_transfer_context_.reset();
    cb_bcb_map_.clear();
    BeginCommandBufferQueueSubmit_Indices_.clear();
    submit_positions_.clear();

    replaced_acceleration_structures_context_.clear();
    acceleration_structures_context_.clear();
}

std::vector<std::shared_ptr<DumpingContextWindows>>
VulkanReplayDumpResourcesBase::FindDumpingContextWindows(VkCommandBuffer original_command_buffer)
{
    const auto begin_entry = cb_bcb_map_.find(original_command_buffer);
    if (begin_entry == cb_bcb_map_.end())
    {
        return {};
    }

    return FindDumpingContextWindows(begin_entry->second);
}

std::shared_ptr<DumpingContextWindows>
VulkanReplayDumpResourcesBase::FindDumpingContextWindows(VkCommandBuffer original_command_buffer,
                                                         decode::Index   qs_index)
{
    const auto begin_entry = cb_bcb_map_.find(original_command_buffer);
    if (begin_entry == cb_bcb_map_.end())
    {
        return nullptr;
    }

    return FindContext(dumping_context_windows_, begin_entry->second, qs_index);
}

std::vector<std::shared_ptr<DumpingContextWindows>>
VulkanReplayDumpResourcesBase::FindDumpingContextWindows(uint64_t bcb_id)
{
    std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts;

    for (auto it = dumping_context_windows_.begin(); it != dumping_context_windows_.end(); ++it)
    {
        if (it->first.first == bcb_id)
        {
            windows_contexts.push_back(it->second);
        }
    }

    return windows_contexts;
}

std::vector<std::shared_ptr<DrawCallsDumpingContext>>
VulkanReplayDumpResourcesBase::FindDrawCallDumpingContexts(VkCommandBuffer original_command_buffer)
{
    const auto begin_entry = cb_bcb_map_.find(original_command_buffer);
    if (begin_entry == cb_bcb_map_.end())
    {
        return {};
    }

    return FindDrawCallDumpingContexts(begin_entry->second);
}

std::vector<std::shared_ptr<DrawCallsDumpingContext>>
VulkanReplayDumpResourcesBase::FindDrawCallDumpingContexts(uint64_t bcb_id)
{
    std::vector<std::shared_ptr<DrawCallsDumpingContext>> contexts;

    for (auto it = draw_call_contexts_.begin(); it != draw_call_contexts_.end(); ++it)
    {
        if (it->first.first == bcb_id)
        {
            contexts.push_back(it->second);
        }
    }

    return contexts;
}

std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>>
VulkanReplayDumpResourcesBase::FindDispatchTraceRaysContexts(uint64_t bcb_id)
{
    std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> contexts;

    for (auto it = dispatch_ray_contexts_.begin(); it != dispatch_ray_contexts_.end(); ++it)
    {
        if (it->first.first == bcb_id)
        {
            contexts.push_back(it->second);
        }
    }

    return contexts;
}

std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>>
VulkanReplayDumpResourcesBase::FindDispatchTraceRaysContexts(VkCommandBuffer original_command_buffer)
{
    std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> contexts;

    auto bcb_entry = cb_bcb_map_.find(original_command_buffer);
    if (bcb_entry == cb_bcb_map_.end())
    {
        return contexts;
    }

    const decode::Index bcb_index = bcb_entry->second;
    for (auto it = dispatch_ray_contexts_.begin(); it != dispatch_ray_contexts_.end(); ++it)
    {
        if (it->first.first == bcb_index)
        {
            contexts.push_back(it->second);
        }
    }

    return contexts;
}

std::vector<std::shared_ptr<TransferDumpingContext>>
VulkanReplayDumpResourcesBase::FindTransferContexts(VkCommandBuffer original_command_buffer)
{
    const auto begin_entry = cb_bcb_map_.find(original_command_buffer);
    if (begin_entry == cb_bcb_map_.end())
    {
        return {};
    }

    return FindTransferContexts(begin_entry->second);
}

std::vector<std::shared_ptr<TransferDumpingContext>>
VulkanReplayDumpResourcesBase::FindTransferContexts(uint64_t bcb_id)
{
    std::vector<std::shared_ptr<TransferDumpingContext>> contexts;

    for (auto it = transfer_contexts_.begin(); it != transfer_contexts_.end(); ++it)
    {
        if (it->first.first == bcb_id)
        {
            contexts.push_back(it->second);
        }
    }

    return contexts;
}

std::vector<std::shared_ptr<ResourcesDumpingContext>>
VulkanReplayDumpResourcesBase::FindResourcesContexts(VkCommandBuffer original_command_buffer)
{
    const auto begin_entry = cb_bcb_map_.find(original_command_buffer);
    if (begin_entry == cb_bcb_map_.end())
    {
        return {};
    }

    return FindResourcesContexts(begin_entry->second);
}

std::vector<std::shared_ptr<ResourcesDumpingContext>>
VulkanReplayDumpResourcesBase::FindResourcesContexts(uint64_t bcb_id)
{
    std::vector<std::shared_ptr<ResourcesDumpingContext>> contexts;

    for (auto it = resources_contexts_.begin(); it != resources_contexts_.end(); ++it)
    {
        if (it->first.first == bcb_id)
        {
            contexts.push_back(it->second);
        }
    }

    return contexts;
}

const VulkanCommandBufferInfo*
VulkanReplayDumpResourcesBase::FindCommandBufferInfo(VkCommandBuffer command_buffer) const
{
    // The table is keyed by capture ID. This is only used where a snapshot of the resources needs the image layouts
    // of a command buffer that nothing is dumped from.
    const VulkanCommandBufferInfo* found = nullptr;
    object_info_table_->VisitVkCommandBufferInfo([&](const VulkanCommandBufferInfo* command_buffer_info) {
        if (command_buffer_info->handle == command_buffer)
        {
            found = command_buffer_info;
        }
    });

    return found;
}

template <typename MapOfContexts>
void VulkanReplayDumpResourcesBase::ReleaseDumpingContexts(MapOfContexts& contexts, decode::Index qs_index)
{
    const auto count = std::erase_if(contexts, [qs_index](const auto& item) {
        const auto& [bcb_qs_pair, context] = item;
        return bcb_qs_pair.second == qs_index;
    });
    GFXRECON_ASSERT(count <= active_contexts_);
    active_contexts_ -= count;
}

void VulkanReplayDumpResourcesBase::ReleaseDumpingContexts(decode::Index qs_index)
{
    ReleaseDumpingContexts(draw_call_contexts_, qs_index);
    ReleaseDumpingContexts(dispatch_ray_contexts_, qs_index);
    ReleaseDumpingContexts(dumping_context_windows_, qs_index);
    ReleaseDumpingContexts(transfer_contexts_, qs_index);
    ReleaseDumpingContexts(resources_contexts_, qs_index);

    BeginCommandBufferQueueSubmit_Indices_.erase(
        std::remove_if(
            BeginCommandBufferQueueSubmit_Indices_.begin(),
            BeginCommandBufferQueueSubmit_Indices_.end(),
            [qs_index](const BeginCmdBufQueueSubmitPair& index_pair) { return index_pair.second == qs_index; }),
        BeginCommandBufferQueueSubmit_Indices_.end());

    // Once all submissions are complete, and no snapshot after a block outside of the command buffers is left to
    // take, release resources
    if (IsDone())
    {
        GFXRECON_ASSERT(!active_contexts_);
        Release();
    }
}

VkResult VulkanReplayDumpResourcesBase::BeginCommandBuffer(uint64_t                 bcb_index,
                                                           VulkanCommandBufferInfo* original_command_buffer_info,
                                                           const graphics::VulkanInjectedDeviceCalls& device_table,
                                                           const graphics::VulkanInstanceTable*       inst_table,
                                                           const VkCommandBufferBeginInfo*            begin_info)
{
    GFXRECON_ASSERT(device_table.IsValid());
    assert(inst_table);

    // The windows clone the command buffer. The dumping contexts that own their slots record into those clones.
    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts = FindDumpingContextWindows(bcb_index);
    for (const auto& windows : windows_contexts)
    {
        VkResult res = windows->BeginCommandBuffer(original_command_buffer_info, device_table, begin_info);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Cloning command buffer for dumping resources failed (%s).",
                               util::ToString<VkResult>(res).c_str())
            return res;
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts = FindDrawCallDumpingContexts(bcb_index);
    for (auto dc_context : dc_contexts)
    {
        VkResult res = dc_context->BeginCommandBuffer(original_command_buffer_info, device_table, inst_table);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Beginning command buffer for dumping draw calls failed (%s).",
                               util::ToString<VkResult>(res).c_str())
            return res;
        }
    }

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(bcb_index);
    for (auto dr_context : dr_contexts)
    {
        VkResult res = dr_context->BeginCommandBuffer(original_command_buffer_info, device_table, inst_table);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Beginning command buffer for dumping compute/ray tracing failed (%s).",
                               util::ToString<VkResult>(res).c_str())
            return res;
        }
    }

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(bcb_index);
    for (const auto& transf_context : transf_contexts)
    {
        VkResult res = transf_context->BeginCommandBuffer(original_command_buffer_info, device_table, inst_table);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Beginning command buffer for dumping transfer commands failed (%s).",
                               util::ToString<VkResult>(res).c_str())
            return res;
        }
    }

    const std::vector<std::shared_ptr<ResourcesDumpingContext>> resources_contexts = FindResourcesContexts(bcb_index);
    for (const auto& resources_context : resources_contexts)
    {
        VkResult res = resources_context->BeginCommandBuffer(original_command_buffer_info, device_table, inst_table);
        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Beginning command buffer for dumping resources snapshots failed (%s).",
                               util::ToString<VkResult>(res).c_str())
            return res;
        }
    }

    if (!windows_contexts.empty() || !transf_contexts.empty())
    {
        active_contexts_ += windows_contexts.size() + dr_contexts.size() + dc_contexts.size() + transf_contexts.size() +
                            resources_contexts.size();
        cb_bcb_map_[original_command_buffer_info->handle] = bcb_index;
    }

    return VK_SUCCESS;
}

void VulkanReplayDumpResourcesBase::OverrideCmdDraw(const ApiCallInfo& call_info,
                                                    PFN_vkCmdDraw      func,
                                                    VkCommandBuffer    original_command_buffer,
                                                    uint32_t           vertex_count,
                                                    uint32_t           instance_count,
                                                    uint32_t           first_vertex,
                                                    uint32_t           first_instance)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (const auto& dc_context : dc_contexts)
    {
        dc_context->BeforeDraw(call_info.index, vertex_count, instance_count, first_vertex, first_instance);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, vertex_count, instance_count, first_vertex, first_instance);
    });

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->AfterDraw(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdDrawIndexed(const ApiCallInfo&   call_info,
                                                           PFN_vkCmdDrawIndexed func,
                                                           VkCommandBuffer      original_command_buffer,
                                                           uint32_t             index_count,
                                                           uint32_t             instance_count,
                                                           uint32_t             first_index,
                                                           int32_t              vertex_offset,
                                                           uint32_t             first_instance)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->BeforeDrawIndexed(
            call_info.index, index_count, instance_count, first_index, vertex_offset, first_instance);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, index_count, instance_count, first_index, vertex_offset, first_instance);
    });

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->AfterDraw(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdDrawIndirect(const ApiCallInfo&      call_info,
                                                            PFN_vkCmdDrawIndirect   func,
                                                            VkCommandBuffer         original_command_buffer,
                                                            const VulkanBufferInfo* buffer_info,
                                                            VkDeviceSize            offset,
                                                            uint32_t                draw_count,
                                                            uint32_t                stride)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->BeforeDrawIndirect(call_info.index, buffer_info, offset, draw_count, stride);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, buffer_info->handle, offset, draw_count, stride);
    });

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->AfterDraw(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdDrawIndexedIndirect(const ApiCallInfo&           call_info,
                                                                   PFN_vkCmdDrawIndexedIndirect func,
                                                                   VkCommandBuffer              original_command_buffer,
                                                                   const VulkanBufferInfo*      buffer_info,
                                                                   VkDeviceSize                 offset,
                                                                   uint32_t                     draw_count,
                                                                   uint32_t                     stride)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->BeforeDrawIndexedIndirect(call_info.index, buffer_info, offset, draw_count, stride);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, buffer_info->handle, offset, draw_count, stride);
    });

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->AfterDraw(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::HandleCmdDrawIndirectCount(const ApiCallInfo&         call_info,
                                                               PFN_vkCmdDrawIndirectCount func,
                                                               VkCommandBuffer            original_command_buffer,
                                                               const VulkanBufferInfo*    buffer_info,
                                                               VkDeviceSize               offset,
                                                               const VulkanBufferInfo*    count_buffer_info,
                                                               VkDeviceSize               count_buffer_offset,
                                                               uint32_t                   max_draw_count,
                                                               uint32_t                   stride,
                                                               DrawCallsDumpingContext::DrawCallType drawcall_type)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (const auto& dc_context : dc_contexts)
    {
        dc_context->BeforeDrawIndirectCount(call_info.index,
                                            buffer_info,
                                            offset,
                                            count_buffer_info,
                                            count_buffer_offset,
                                            max_draw_count,
                                            stride,
                                            drawcall_type);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer,
             buffer_info->handle,
             offset,
             count_buffer_info->handle,
             count_buffer_offset,
             max_draw_count,
             stride);
    });

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->AfterDraw(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::HandleCmdDrawIndexedIndirectCount(
    const ApiCallInfo&                    call_info,
    PFN_vkCmdDrawIndirectCountKHR         func,
    VkCommandBuffer                       original_command_buffer,
    const VulkanBufferInfo*               buffer_info,
    VkDeviceSize                          offset,
    const VulkanBufferInfo*               count_buffer_info,
    VkDeviceSize                          count_buffer_offset,
    uint32_t                              max_draw_count,
    uint32_t                              stride,
    DrawCallsDumpingContext::DrawCallType drawcall_type)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (const auto& dc_context : dc_contexts)
    {
        dc_context->BeforeDrawIndexedIndirectCount(call_info.index,
                                                   buffer_info,
                                                   offset,
                                                   count_buffer_info,
                                                   count_buffer_offset,
                                                   max_draw_count,
                                                   stride,
                                                   drawcall_type);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer,
             buffer_info->handle,
             offset,
             count_buffer_info->handle,
             count_buffer_offset,
             max_draw_count,
             stride);
    });

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->AfterDraw(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdDrawIndirectByteCountEXT(const ApiCallInfo&                call_info,
                                                                        PFN_vkCmdDrawIndirectByteCountEXT func,
                                                                        VkCommandBuffer         original_command_buffer,
                                                                        uint32_t                instance_count,
                                                                        uint32_t                first_instance,
                                                                        const VulkanBufferInfo* counter_buffer_info,
                                                                        VkDeviceSize            counter_buffer_offset,
                                                                        uint32_t                counter_offset,
                                                                        uint32_t                vertex_stride)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (const auto& dc_context : dc_contexts)
    {
        dc_context->BeforeDrawIndirectByteCount(call_info.index,
                                                instance_count,
                                                first_instance,
                                                counter_buffer_info,
                                                counter_buffer_offset,
                                                counter_offset,
                                                vertex_stride);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer,
             instance_count,
             first_instance,
             counter_buffer_info->handle,
             counter_buffer_offset,
             counter_offset,
             vertex_stride);
    });

    for (const auto& dc_context : dc_contexts)
    {
        dc_context->AfterDraw(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBeginRenderPass(
    const ApiCallInfo&                                   call_info,
    PFN_vkCmdBeginRenderPass                             func,
    VkCommandBuffer                                      original_command_buffer,
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* pRenderPassBegin,
    VkSubpassContents                                    contents)
{
    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            const auto render_pass_info_meta = pRenderPassBegin->GetMetaStructPointer();
            auto       framebuffer_id        = render_pass_info_meta->framebuffer;
            auto       render_pass_id        = render_pass_info_meta->renderPass;

            const VulkanFramebufferInfo* framebuffer_info = object_info_table_->GetVkFramebufferInfo(framebuffer_id);
            assert(framebuffer_info);

            VulkanRenderPassInfo* render_pass_info = object_info_table_->GetVkRenderPassInfo(render_pass_id);
            assert(render_pass_info);

            // The attachments for imageless framebuffers are provided in the pNext chain of vkCmdBeginRenderPass
            if ((framebuffer_info->framebuffer_flags & VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT) ==
                VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT)
            {
                const auto* attachment_begin_info = GetPNextMetaStruct<Decoded_VkRenderPassAttachmentBeginInfo>(
                    pRenderPassBegin->GetMetaStructPointer()->pNext);
                GFXRECON_ASSERT(attachment_begin_info);

                const auto num_attachments =
                    GFXRECON_NARROWING_CAST(uint32_t, attachment_begin_info->pAttachments.GetLength());
                const format::HandleId* handle_ids = attachment_begin_info->pAttachments.GetPointer();

                GFXRECON_ASSERT(num_attachments == render_pass_info->attachment_description_final_layouts.size());
                render_pass_info->begin_renderpass_override_attachments.assign(handle_ids,
                                                                               handle_ids + num_attachments);
            }

            // Do not record vkCmdBeginRenderPass commands in the window clones as they are.
            // It will be handled by DumpingContextWindows::BeginRenderPass
            const auto* renderpass_begin_info = pRenderPassBegin->GetPointer();
            VkResult    res                   = windows->BeginRenderPass(
                call_info.index, render_pass_info, framebuffer_info, renderpass_begin_info, contents);
            assert(res == VK_SUCCESS);
        }
        else
        {
            func(windows->GetWorkCommandBuffer(), pRenderPassBegin->GetPointer(), contents);
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBeginRenderPass2(
    const ApiCallInfo&                                   call_info,
    PFN_vkCmdBeginRenderPass2                            func,
    VkCommandBuffer                                      original_command_buffer,
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo>* pRenderPassBegin,
    StructPointerDecoder<Decoded_VkSubpassBeginInfo>*    pSubpassBeginInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            const auto render_pass_info_meta = pRenderPassBegin->GetMetaStructPointer();
            auto       framebuffer_id        = render_pass_info_meta->framebuffer;
            auto       render_pass_id        = render_pass_info_meta->renderPass;

            const VulkanFramebufferInfo* framebuffer_info = object_info_table_->GetVkFramebufferInfo(framebuffer_id);
            assert(framebuffer_info);

            VulkanRenderPassInfo* render_pass_info = object_info_table_->GetVkRenderPassInfo(render_pass_id);
            assert(render_pass_info);

            if ((framebuffer_info->framebuffer_flags & VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT) ==
                VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT)
            {
                // The attachments for imageless framebuffers are provided in the pNext chain of vkCmdBeginRenderPass
                const auto* attachment_begin_info = GetPNextMetaStruct<Decoded_VkRenderPassAttachmentBeginInfo>(
                    pRenderPassBegin->GetMetaStructPointer()->pNext);
                GFXRECON_ASSERT(attachment_begin_info);

                const auto num_attachments =
                    GFXRECON_NARROWING_CAST(uint32_t, attachment_begin_info->pAttachments.GetLength());
                const format::HandleId* handle_ids = attachment_begin_info->pAttachments.GetPointer();

                GFXRECON_ASSERT(num_attachments == render_pass_info->attachment_description_final_layouts.size());
                render_pass_info->begin_renderpass_override_attachments.assign(handle_ids,
                                                                               handle_ids + num_attachments);
            }

            // Do not record vkCmdBeginRenderPass commands in the window clones as they are.
            // It will be handled by DumpingContextWindows::BeginRenderPass
            const auto* renderpass_begin_info = pRenderPassBegin->GetPointer();
            VkResult    res                   = windows->BeginRenderPass(call_info.index,
                                                    render_pass_info,
                                                    framebuffer_info,
                                                    renderpass_begin_info,
                                                    pSubpassBeginInfo->GetPointer()->contents);

            assert(res == VK_SUCCESS);
        }
        else
        {
            func(windows->GetWorkCommandBuffer(), pRenderPassBegin->GetPointer(), pSubpassBeginInfo->GetPointer());
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdNextSubpass(const ApiCallInfo&   call_info,
                                                           PFN_vkCmdNextSubpass func,
                                                           VkCommandBuffer      original_command_buffer,
                                                           VkSubpassContents    contents)
{
    assert(original_command_buffer != VK_NULL_HANDLE);
    GFXRECON_ASSERT(IsRecording());

    // Do not record NextSubpass commands in the window clones as they are.
    // It will be handled by DumpingContextWindows::NextSubpass
    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            windows->NextSubpass(contents);
        }
        else
        {
            func(windows->GetWorkCommandBuffer(), contents);
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdNextSubpass2(
    const ApiCallInfo&                                call_info,
    PFN_vkCmdNextSubpass2                             func,
    VkCommandBuffer                                   original_command_buffer,
    StructPointerDecoder<Decoded_VkSubpassBeginInfo>* pSubpassBeginInfo,
    StructPointerDecoder<Decoded_VkSubpassEndInfo>*   pSubpassEndInfo)
{
    assert(original_command_buffer != VK_NULL_HANDLE);
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);

    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            // Do not record NextSubpass commands in the window clones as they are.
            // It will be handled by DumpingContextWindows::NextSubpass
            windows->NextSubpass(pSubpassBeginInfo->GetPointer()->contents);
        }
        else
        {
            func(windows->GetWorkCommandBuffer(), pSubpassBeginInfo->GetPointer(), pSubpassEndInfo->GetPointer());
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdEndRenderPass(const ApiCallInfo&     call_info,
                                                             PFN_vkCmdEndRenderPass func,
                                                             VkCommandBuffer        original_command_buffer)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            // Do not record EndRenderPass commands in the window clones as they are.
            // It will be handled by DumpingContextWindows::EndRenderPass
            windows->EndRenderPass();
        }
        else
        {
            func(windows->GetWorkCommandBuffer());
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdEndRenderPass2(
    const ApiCallInfo&                              call_info,
    PFN_vkCmdEndRenderPass2                         func,
    VkCommandBuffer                                 original_command_buffer,
    StructPointerDecoder<Decoded_VkSubpassEndInfo>* pSubpassEndInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            // Do not record EndRenderPass commands in the window clones as they are.
            // It will be handled by DumpingContextWindows::EndRenderPass
            windows->EndRenderPass();
        }
        else
        {
            func(windows->GetWorkCommandBuffer(), pSubpassEndInfo->GetPointer());
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBindPipeline(const ApiCallInfo&        call_info,
                                                            PFN_vkCmdBindPipeline     func,
                                                            VkCommandBuffer           original_command_buffer,
                                                            VkPipelineBindPoint       pipelineBindPoint,
                                                            const VulkanPipelineInfo* pipeline)
{
    assert(pipeline);
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, pipelineBindPoint, pipeline->handle);
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->BindPipeline(pipelineBindPoint, pipeline);
    }

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (auto dr_context : dr_contexts)
    {
        dr_context->BindPipeline(pipelineBindPoint, pipeline);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBindDescriptorSets(const ApiCallInfo&          call_info,
                                                                  PFN_vkCmdBindDescriptorSets func,
                                                                  VkCommandBuffer             original_command_buffer,
                                                                  VkPipelineBindPoint         pipeline_bind_point,
                                                                  const VulkanPipelineLayoutInfo* layout_info,
                                                                  uint32_t                        first_set,
                                                                  uint32_t                        descriptor_sets_count,
                                                                  const format::HandleId*         descriptor_sets_ids,
                                                                  uint32_t                        dynamicOffsetCount,
                                                                  const uint32_t*                 pDynamicOffsets)
{
    GFXRECON_ASSERT(IsRecording());
    assert(descriptor_sets_ids);

    std::vector<VkDescriptorSet>                desc_set_handles(descriptor_sets_count, VK_NULL_HANDLE);
    std::vector<const VulkanDescriptorSetInfo*> desc_set_infos(descriptor_sets_count, nullptr);

    for (uint32_t i = 0; i < descriptor_sets_count; ++i)
    {
        const VulkanDescriptorSetInfo* desc_set_info =
            object_info_table_->GetVkDescriptorSetInfo(descriptor_sets_ids[i]);
        desc_set_infos[i]   = desc_set_info;
        desc_set_handles[i] = (desc_set_info != nullptr) ? desc_set_info->handle : VK_NULL_HANDLE;
    }

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it,
                 pipeline_bind_point,
                 layout_info->handle,
                 first_set,
                 descriptor_sets_count,
                 desc_set_handles.data(),
                 dynamicOffsetCount,
                 pDynamicOffsets);
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->BindDescriptorSets(
            pipeline_bind_point, first_set, desc_set_infos, dynamicOffsetCount, pDynamicOffsets);
    }

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (auto dr_context : dr_contexts)
    {
        dr_context->BindDescriptorSets(
            pipeline_bind_point, first_set, desc_set_infos, dynamicOffsetCount, pDynamicOffsets);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdPushDescriptorSet(
    const ApiCallInfo&                                  call_info,
    PFN_vkCmdPushDescriptorSet                          func,
    VkCommandBuffer                                     original_command_buffer,
    VkPipelineBindPoint                                 pipeline_bind_point,
    const VulkanPipelineLayoutInfo*                     layout_info,
    uint32_t                                            set,
    uint32_t                                            descriptor_write_count,
    StructPointerDecoder<Decoded_VkWriteDescriptorSet>* p_descriptor_writes)
{
    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it,
                 pipeline_bind_point,
                 layout_info->handle,
                 set,
                 descriptor_write_count,
                 p_descriptor_writes->GetPointer());
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->PushDescriptorSet(
            PipelineBindPointToShaderStageFlags(pipeline_bind_point), set, descriptor_write_count, p_descriptor_writes);
    }

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (auto dr_context : dr_contexts)
    {
        dr_context->PushDescriptorSet(
            PipelineBindPointToShaderStageFlags(pipeline_bind_point), set, descriptor_write_count, p_descriptor_writes);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdPushDescriptorSetKHR(
    const ApiCallInfo&                                  call_info,
    PFN_vkCmdPushDescriptorSet                          func,
    VkCommandBuffer                                     original_command_buffer,
    VkPipelineBindPoint                                 pipeline_bind_point,
    const VulkanPipelineLayoutInfo*                     layout_info,
    uint32_t                                            set,
    uint32_t                                            descriptor_write_count,
    StructPointerDecoder<Decoded_VkWriteDescriptorSet>* p_descriptor_writes)
{
    OverrideCmdPushDescriptorSet(call_info,
                                 func,
                                 original_command_buffer,
                                 pipeline_bind_point,
                                 layout_info,
                                 set,
                                 descriptor_write_count,
                                 p_descriptor_writes);
}

void VulkanReplayDumpResourcesBase::OverrideCmdPushDescriptorSet2(
    const ApiCallInfo&                                     call_info,
    PFN_vkCmdPushDescriptorSet2                            func,
    VkCommandBuffer                                        original_command_buffer,
    StructPointerDecoder<Decoded_VkPushDescriptorSetInfo>* pPushDescriptorSetInfo)
{
    const auto* set_info_meta = pPushDescriptorSetInfo->GetMetaStructPointer();
    GFXRECON_ASSERT(set_info_meta != nullptr);

    const auto* set_info = pPushDescriptorSetInfo->GetPointer();
    GFXRECON_ASSERT(set_info != nullptr);

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, set_info);
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->PushDescriptorSet(
            set_info->stageFlags, set_info->set, set_info->descriptorWriteCount, set_info_meta->pDescriptorWrites);
    }

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (auto dr_context : dr_contexts)
    {
        dr_context->PushDescriptorSet(
            set_info->stageFlags, set_info->set, set_info->descriptorWriteCount, set_info_meta->pDescriptorWrites);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdPushDescriptorSet2KHR(
    const ApiCallInfo&                                     call_info,
    PFN_vkCmdPushDescriptorSet2KHR                         func,
    VkCommandBuffer                                        original_command_buffer,
    StructPointerDecoder<Decoded_VkPushDescriptorSetInfo>* pPushDescriptorSetInfo)
{
    OverrideCmdPushDescriptorSet2(call_info, func, original_command_buffer, pPushDescriptorSetInfo);
}

void VulkanReplayDumpResourcesBase::OverrideCmdPushDescriptorSetWithTemplate(
    const ApiCallInfo&                        call_info,
    PFN_vkCmdPushDescriptorSetWithTemplate    func,
    VkCommandBuffer                           original_command_buffer,
    const VulkanDescriptorUpdateTemplateInfo* template_info,
    const VulkanPipelineLayoutInfo*           layout_info,
    uint32_t                                  set,
    const DescriptorUpdateTemplateDecoder*    data)
{
    GFXRECON_ASSERT(template_info != nullptr);
    GFXRECON_ASSERT(layout_info != nullptr);
    GFXRECON_ASSERT(data != nullptr);

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, template_info->handle, layout_info->handle, set, data->GetPointer());
        }
    }

    UpdatePushDescriptorsWithTemplate(original_command_buffer, template_info, set, data);
}

void VulkanReplayDumpResourcesBase::OverrideCmdPushDescriptorSetWithTemplate2(
    const ApiCallInfo&                                                 call_info,
    PFN_vkCmdPushDescriptorSetWithTemplate2                            func,
    VkCommandBuffer                                                    original_command_buffer,
    StructPointerDecoder<Decoded_VkPushDescriptorSetWithTemplateInfo>* pPushDescriptorSetWithTemplateInfo)
{
    const auto* set_info_meta = pPushDescriptorSetWithTemplateInfo->GetMetaStructPointer();
    GFXRECON_ASSERT(set_info_meta != nullptr);

    const auto* set_info = pPushDescriptorSetWithTemplateInfo->GetPointer();
    GFXRECON_ASSERT(set_info != nullptr);

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, set_info);
        }
    }

    const VulkanDescriptorUpdateTemplateInfo* template_info =
        object_info_table_->GetVkDescriptorUpdateTemplateInfo(set_info_meta->descriptorUpdateTemplate);
    GFXRECON_ASSERT(template_info != nullptr);

    UpdatePushDescriptorsWithTemplate(original_command_buffer, template_info, set_info->set, &set_info_meta->pData);
}

void VulkanReplayDumpResourcesBase::UpdatePushDescriptorsWithTemplate(
    VkCommandBuffer                           original_command_buffer,
    const VulkanDescriptorUpdateTemplateInfo* template_info,
    uint32_t                                  set,
    const DescriptorUpdateTemplateDecoder*    data)
{
    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->PushDescriptorSetWithTemplate(template_info, set, data);
    }

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (auto dr_context : dr_contexts)
    {
        dr_context->PushDescriptorSetWithTemplate(template_info, set, data);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBindDescriptorSets2(
    const ApiCallInfo&                                      call_info,
    PFN_vkCmdBindDescriptorSets2                            func,
    VkCommandBuffer                                         original_command_buffer,
    StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo>* pBindDescriptorSetsInfo)
{
    const auto bind_meta = pBindDescriptorSetsInfo->GetMetaStructPointer();

    std::vector<VkPipelineBindPoint> bind_points =
        graphics::ShaderStageFlagsToPipelineBindPoints(bind_meta->decoded_value->stageFlags);

    const auto layout_info = object_info_table_->GetVkPipelineLayoutInfo(bind_meta->layout);

    std::vector<const VulkanDescriptorSetInfo*> desc_set_infos(bind_meta->decoded_value->descriptorSetCount, nullptr);

    for (uint32_t i = 0; i < bind_meta->decoded_value->descriptorSetCount; ++i)
    {
        const VulkanDescriptorSetInfo* desc_set_info =
            object_info_table_->GetVkDescriptorSetInfo(bind_meta->pDescriptorSets.GetPointer()[i]);
        desc_set_infos[i] = desc_set_info;
    }

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, pBindDescriptorSetsInfo->GetPointer());
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        for (const auto bind_point : bind_points)
        {
            dc_context->BindDescriptorSets(bind_point,
                                           bind_meta->decoded_value->firstSet,
                                           desc_set_infos,
                                           bind_meta->decoded_value->dynamicOffsetCount,
                                           bind_meta->decoded_value->pDynamicOffsets);
        }
    }

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (auto dr_context : dr_contexts)
    {
        for (const auto bind_point : bind_points)
        {
            dr_context->BindDescriptorSets(bind_point,
                                           bind_meta->decoded_value->firstSet,
                                           desc_set_infos,
                                           bind_meta->decoded_value->dynamicOffsetCount,
                                           bind_meta->decoded_value->pDynamicOffsets);
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBindIndexBuffer(const ApiCallInfo&       call_info,
                                                               PFN_vkCmdBindIndexBuffer func,
                                                               VkCommandBuffer          original_command_buffer,
                                                               const VulkanBufferInfo*  buffer,
                                                               VkDeviceSize             offset,
                                                               VkIndexType              indexType)
{
    // buffer can be VK_NULL_HANDLE/NULL
    VkBuffer buffer_handle = buffer != nullptr ? buffer->handle : VK_NULL_HANDLE;

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, buffer_handle, offset, indexType);
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->BindIndexBuffer(call_info.index, buffer, offset, indexType);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBindIndexBuffer2KHR(const ApiCallInfo&           call_info,
                                                                   PFN_vkCmdBindIndexBuffer2KHR func,
                                                                   VkCommandBuffer              original_command_buffer,
                                                                   const VulkanBufferInfo*      buffer,
                                                                   VkDeviceSize                 offset,
                                                                   VkDeviceSize                 size,
                                                                   VkIndexType                  indexType)
{
    // buffer can be VK_NULL_HANDLE/NULL
    VkBuffer buffer_handle = buffer != nullptr ? buffer->handle : VK_NULL_HANDLE;

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, buffer_handle, offset, size, indexType);
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->BindIndexBuffer(call_info.index, buffer, offset, indexType, size);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBindVertexBuffers(const ApiCallInfo&         call_info,
                                                                 PFN_vkCmdBindVertexBuffers func,
                                                                 VkCommandBuffer            original_command_buffer,
                                                                 uint32_t                   firstBinding,
                                                                 uint32_t                   bindingCount,
                                                                 const format::HandleId*    buffer_ids,
                                                                 const VkDeviceSize*        pOffsets)
{
    std::vector<const VulkanBufferInfo*> buffer_infos(bindingCount, nullptr);
    std::vector<VkBuffer>                buffer_handles(bindingCount, VK_NULL_HANDLE);
    for (uint32_t i = 0; i < bindingCount; ++i)
    {
        // Buffer can be VK_NULL_HANDLE
        const VulkanBufferInfo* buffer_info = object_info_table_->GetVkBufferInfo(buffer_ids[i]);

        buffer_infos[i]   = buffer_info;
        buffer_handles[i] = buffer_info != nullptr ? buffer_info->handle : VK_NULL_HANDLE;
    }

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, firstBinding, bindingCount, buffer_handles.data(), pOffsets);
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        GFXRECON_ASSERT(buffer_infos.size() == bindingCount);
        dc_context->BindVertexBuffers(call_info.index, firstBinding, buffer_infos, pOffsets);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdSetVertexInputEXT(
    const ApiCallInfo&                                                   call_info,
    PFN_vkCmdSetVertexInputEXT                                           func,
    VkCommandBuffer                                                      original_command_buffer,
    uint32_t                                                             vertexBindingDescriptionCount,
    StructPointerDecoder<Decoded_VkVertexInputBindingDescription2EXT>*   pVertexBindingDescriptions,
    uint32_t                                                             vertexAttributeDescriptionCount,
    StructPointerDecoder<Decoded_VkVertexInputAttributeDescription2EXT>* pVertexAttributeDescriptions)
{
    const VkVertexInputBindingDescription2EXT* in_pVertexBindingDescriptions = pVertexBindingDescriptions->GetPointer();
    const VkVertexInputAttributeDescription2EXT* in_pVertexAttributeDescriptions =
        pVertexAttributeDescriptions->GetPointer();

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it,
                 vertexBindingDescriptionCount,
                 in_pVertexBindingDescriptions,
                 vertexAttributeDescriptionCount,
                 in_pVertexAttributeDescriptions);
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->SetVertexInput(vertexBindingDescriptionCount,
                                   in_pVertexBindingDescriptions,
                                   vertexAttributeDescriptionCount,
                                   in_pVertexAttributeDescriptions);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBindVertexBuffers2EXT(const ApiCallInfo&             call_info,
                                                                     PFN_vkCmdBindVertexBuffers2EXT func,
                                                                     VkCommandBuffer         original_command_buffer,
                                                                     uint32_t                firstBinding,
                                                                     uint32_t                bindingCount,
                                                                     const format::HandleId* pBuffers_ids,
                                                                     const VkDeviceSize*     pOffsets,
                                                                     const VkDeviceSize*     pSizes,
                                                                     const VkDeviceSize*     pStrides)
{
    HandleCmdBindVertexBuffers2(
        call_info, func, original_command_buffer, firstBinding, bindingCount, pBuffers_ids, pOffsets, pSizes, pStrides);
}

void VulkanReplayDumpResourcesBase::OverrideCmdBindVertexBuffers2(const ApiCallInfo&          call_info,
                                                                  PFN_vkCmdBindVertexBuffers2 func,
                                                                  VkCommandBuffer             original_command_buffer,
                                                                  uint32_t                    firstBinding,
                                                                  uint32_t                    bindingCount,
                                                                  const format::HandleId*     pBuffers_ids,
                                                                  const VkDeviceSize*         pOffsets,
                                                                  const VkDeviceSize*         pSizes,
                                                                  const VkDeviceSize*         pStrides)
{
    HandleCmdBindVertexBuffers2(
        call_info, func, original_command_buffer, firstBinding, bindingCount, pBuffers_ids, pOffsets, pSizes, pStrides);
}

void VulkanReplayDumpResourcesBase::HandleCmdBindVertexBuffers2(const ApiCallInfo&          call_info,
                                                                PFN_vkCmdBindVertexBuffers2 func,
                                                                VkCommandBuffer             original_command_buffer,
                                                                uint32_t                    firstBinding,
                                                                uint32_t                    bindingCount,
                                                                const format::HandleId*     pBuffers_ids,
                                                                const VkDeviceSize*         pOffsets,
                                                                const VkDeviceSize*         pSizes,
                                                                const VkDeviceSize*         pStrides)
{
    std::vector<VkBuffer> buffer_handles(bindingCount);
    for (uint32_t i = 0; i < bindingCount; ++i)
    {
        const VulkanBufferInfo* buffer_info = object_info_table_->GetVkBufferInfo(pBuffers_ids[i]);
        buffer_handles[i]                   = (buffer_info != nullptr) ? buffer_info->handle : VK_NULL_HANDLE;
    }

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        CommandBufferIterator first, last;
        windows->GetActiveCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, firstBinding, bindingCount, buffer_handles.data(), pOffsets, pSizes, pStrides);
        }
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        if (dc_context != nullptr && bindingCount)
        {
            std::vector<const VulkanBufferInfo*> buffer_infos(bindingCount);

            for (uint32_t i = 0; i < bindingCount; ++i)
            {
                const VulkanBufferInfo* buffer_info = object_info_table_->GetVkBufferInfo(pBuffers_ids[i]);

                buffer_infos[i] = buffer_info;
            }

            dc_context->BindVertexBuffers2(call_info.index, firstBinding, buffer_infos, pOffsets, pSizes, pStrides);
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdDispatch(const ApiCallInfo& call_info,
                                                        PFN_vkCmdDispatch  func,
                                                        VkCommandBuffer    original_command_buffer,
                                                        uint32_t           groupCountX,
                                                        uint32_t           groupCountY,
                                                        uint32_t           groupCountZ)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (const auto& dr_context : dr_contexts)
    {
        dr_context->BeforeDispatch(call_info.index, groupCountX, groupCountY, groupCountZ);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, groupCountX, groupCountY, groupCountZ);
    });

    for (const auto& dr_context : dr_contexts)
    {
        dr_context->AfterDispatch(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdDispatchIndirect(const ApiCallInfo&        call_info,
                                                                PFN_vkCmdDispatchIndirect func,
                                                                VkCommandBuffer           original_command_buffer,
                                                                const VulkanBufferInfo*   buffer_info,
                                                                VkDeviceSize              offset)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (const auto& dr_context : dr_contexts)
    {
        dr_context->BeforeDispatchIndirect(call_info.index, buffer_info, offset);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, buffer_info->handle, offset);
    });

    for (const auto& dr_context : dr_contexts)
    {
        dr_context->AfterDispatch(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdTraceRaysKHR(
    const ApiCallInfo&                                             call_info,
    PFN_vkCmdTraceRaysKHR                                          func,
    VkCommandBuffer                                                original_command_buffer,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pRaygenShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pMissShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pHitShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pCallableShaderBindingTable,
    uint32_t                                                       width,
    uint32_t                                                       height,
    uint32_t                                                       depth)
{
    GFXRECON_ASSERT(IsRecording());

    const VkStridedDeviceAddressRegionKHR* in_pRaygenShaderBindingTable   = pRaygenShaderBindingTable->GetPointer();
    const VkStridedDeviceAddressRegionKHR* in_pMissShaderBindingTable     = pMissShaderBindingTable->GetPointer();
    const VkStridedDeviceAddressRegionKHR* in_pHitShaderBindingTable      = pHitShaderBindingTable->GetPointer();
    const VkStridedDeviceAddressRegionKHR* in_pCallableShaderBindingTable = pCallableShaderBindingTable->GetPointer();

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (const auto& dr_context : dr_contexts)
    {
        dr_context->BeforeTraceRays(call_info.index,
                                    in_pRaygenShaderBindingTable,
                                    in_pMissShaderBindingTable,
                                    in_pHitShaderBindingTable,
                                    in_pCallableShaderBindingTable,
                                    width,
                                    height,
                                    depth);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer,
             in_pRaygenShaderBindingTable,
             in_pMissShaderBindingTable,
             in_pHitShaderBindingTable,
             in_pCallableShaderBindingTable,
             width,
             height,
             depth);
    });

    for (const auto& dr_context : dr_contexts)
    {
        dr_context->AfterTraceRays(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdTraceRaysIndirectKHR(
    const ApiCallInfo&                                             call_info,
    PFN_vkCmdTraceRaysIndirectKHR                                  func,
    VkCommandBuffer                                                original_command_buffer,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pRaygenShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pMissShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pHitShaderBindingTable,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR>* pCallableShaderBindingTable,
    VkDeviceAddress                                                indirectDeviceAddress)
{
    GFXRECON_ASSERT(IsRecording());

    const VkStridedDeviceAddressRegionKHR* in_pRaygenShaderBindingTable   = pRaygenShaderBindingTable->GetPointer();
    const VkStridedDeviceAddressRegionKHR* in_pMissShaderBindingTable     = pMissShaderBindingTable->GetPointer();
    const VkStridedDeviceAddressRegionKHR* in_pHitShaderBindingTable      = pHitShaderBindingTable->GetPointer();
    const VkStridedDeviceAddressRegionKHR* in_pCallableShaderBindingTable = pCallableShaderBindingTable->GetPointer();

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (const auto& dr_context : dr_contexts)
    {
        dr_context->BeforeTraceRaysIndirect(call_info.index,
                                            in_pRaygenShaderBindingTable,
                                            in_pMissShaderBindingTable,
                                            in_pHitShaderBindingTable,
                                            in_pCallableShaderBindingTable,
                                            indirectDeviceAddress);
    }

    ForEachWorkCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer,
             in_pRaygenShaderBindingTable,
             in_pMissShaderBindingTable,
             in_pHitShaderBindingTable,
             in_pCallableShaderBindingTable,
             indirectDeviceAddress);
    });

    for (const auto& dr_context : dr_contexts)
    {
        dr_context->AfterTraceRays(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdTraceRaysIndirect2KHR(const ApiCallInfo&             call_info,
                                                                     PFN_vkCmdTraceRaysIndirect2KHR func,
                                                                     VkCommandBuffer original_command_buffer,
                                                                     VkDeviceAddress indirectDeviceAddress)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (const auto& dr_context : dr_contexts)
    {
        dr_context->BeforeTraceRaysIndirect2(call_info.index, indirectDeviceAddress);
    }

    ForEachWorkCommandBuffer(original_command_buffer,
                             [&](VkCommandBuffer command_buffer) { func(command_buffer, indirectDeviceAddress); });

    for (const auto& dr_context : dr_contexts)
    {
        dr_context->AfterTraceRays(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBeginRendering(
    const ApiCallInfo&                             call_info,
    PFN_vkCmdBeginRendering                        func,
    VkCommandBuffer                                original_command_buffer,
    StructPointerDecoder<Decoded_VkRenderingInfo>* pRenderingInfo)
{
    assert(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            const auto   rendering_info_meta    = pRenderingInfo->GetMetaStructPointer();
            const size_t n_color_attachments    = rendering_info_meta->pColorAttachments->GetLength();
            const auto   color_attachments_meta = rendering_info_meta->pColorAttachments->GetMetaStructPointer();

            std::vector<VulkanImageInfo*> color_attachments(n_color_attachments);
            std::vector<VkImageLayout>    color_attachment_layouts(n_color_attachments);
            for (size_t i = 0; i < n_color_attachments; ++i)
            {
                const VulkanImageViewInfo* img_view_info =
                    object_info_table_->GetVkImageViewInfo(color_attachments_meta[i].imageView);
                assert(img_view_info != nullptr);

                VulkanImageInfo* img_info = object_info_table_->GetVkImageInfo(img_view_info->image_id);
                assert(img_info != nullptr);

                color_attachments[i]        = img_info;
                color_attachment_layouts[i] = color_attachments_meta[i].decoded_value->imageLayout;
            }

            VulkanImageInfo* depth_attachment;
            VkImageLayout    depth_attachment_layout;
            if (rendering_info_meta->pDepthAttachment != nullptr &&
                rendering_info_meta->pDepthAttachment->GetMetaStructPointer() != nullptr)
            {
                const auto depth_attachment_meta = rendering_info_meta->pDepthAttachment->GetMetaStructPointer();
                const VulkanImageViewInfo* img_view_info =
                    object_info_table_->GetVkImageViewInfo(depth_attachment_meta->imageView);
                assert(img_view_info != nullptr);

                VulkanImageInfo* img_info = object_info_table_->GetVkImageInfo(img_view_info->image_id);
                assert(img_info != nullptr);

                depth_attachment        = img_info;
                depth_attachment_layout = depth_attachment_meta->decoded_value->imageLayout;
            }
            else
            {
                depth_attachment        = nullptr;
                depth_attachment_layout = VK_IMAGE_LAYOUT_GENERAL;
            }

            // Do not record vkCmdBeginRendering commands in the window clones as they are.
            // It will be handled by DumpingContextWindows::BeginRendering
            windows->BeginRendering(call_info.index,
                                    pRenderingInfo->GetPointer(),
                                    color_attachments,
                                    color_attachment_layouts,
                                    depth_attachment,
                                    depth_attachment_layout);
        }
        else
        {
            windows->RecordCmdBeginRendering(windows->GetWorkCommandBuffer(), pRenderingInfo->GetPointer());
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBeginRenderingKHR(
    const ApiCallInfo&                             call_info,
    PFN_vkCmdBeginRenderingKHR                     func,
    VkCommandBuffer                                original_command_buffer,
    StructPointerDecoder<Decoded_VkRenderingInfo>* pRenderingInfo)
{
    OverrideCmdBeginRendering(call_info, func, original_command_buffer, pRenderingInfo);
}

void VulkanReplayDumpResourcesBase::OverrideCmdEndRendering(const ApiCallInfo&    call_info,
                                                            PFN_vkCmdEndRendering func,
                                                            VkCommandBuffer       original_command_buffer)
{
    assert(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            windows->EndRendering();
        }
        else
        {
            windows->RecordCmdEndRendering(windows->GetWorkCommandBuffer());
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdEndRenderingKHR(const ApiCallInfo&       call_info,
                                                               PFN_vkCmdEndRenderingKHR func,
                                                               VkCommandBuffer          original_command_buffer)
{
    OverrideCmdEndRendering(call_info, func, original_command_buffer);
}

void VulkanReplayDumpResourcesBase::OverrideCmdEndRendering2KHR(
    const ApiCallInfo&                                   call_info,
    PFN_vkCmdEndRendering2KHR                            func,
    VkCommandBuffer                                      original_command_buffer,
    StructPointerDecoder<Decoded_VkRenderingEndInfoKHR>* pRenderingEndInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        if (windows->ShouldHandleRenderPass(call_info.index))
        {
            windows->EndRendering(func, pRenderingEndInfo->GetPointer());
        }
        else
        {
            func(windows->GetWorkCommandBuffer(), pRenderingEndInfo->GetPointer());
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdSetRenderingAttachmentLocations(
    const ApiCallInfo&                                               call_info,
    PFN_vkCmdSetRenderingAttachmentLocations                         func,
    VkCommandBuffer                                                  original_command_buffer,
    StructPointerDecoder<Decoded_VkRenderingAttachmentLocationInfo>* pLocationInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        // State, but it may only be recorded inside a rendering instance
        CommandBufferIterator first, last;
        windows->GetRenderPassCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, pLocationInfo->GetPointer());
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdSetRenderingInputAttachmentIndices(
    const ApiCallInfo&                                                 call_info,
    PFN_vkCmdSetRenderingInputAttachmentIndices                        func,
    VkCommandBuffer                                                    original_command_buffer,
    StructPointerDecoder<Decoded_VkRenderingInputAttachmentIndexInfo>* pInputAttachmentIndexInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        // State, but it may only be recorded inside a rendering instance
        CommandBufferIterator first, last;
        windows->GetRenderPassCommandBuffers(first, last);
        for (CommandBufferIterator it = first; it < last; ++it)
        {
            func(*it, pInputAttachmentIndexInfo->GetPointer());
        }
    }
}

VkResult VulkanReplayDumpResourcesBase::QueueSubmit(std::span<const VkSubmitInfo>              submit_infos,
                                                    const graphics::VulkanInjectedDeviceCalls& device_table,
                                                    const VulkanQueueInfo*                     queue,
                                                    VkFence                                    fence,
                                                    uint64_t                                   index)
{
    // Losslessly widen each VkSubmitInfo into a VkSubmitInfo2 and forward to the canonical QueueSubmit2 implementation.
    // The translator owns the storage referenced by the produced VkSubmitInfo2 array and must outlive the submit call.
    graphics::SubmitInfo2Translator translated(submit_infos);

    return QueueSubmit2(translated.GetSubmitInfos2(), device_table, queue, fence, index);
}

VkResult VulkanReplayDumpResourcesBase::QueueSubmit2(std::span<const VkSubmitInfo2>             submit_infos,
                                                     const graphics::VulkanInjectedDeviceCalls& device_table,
                                                     const VulkanQueueInfo*                     queue_info,
                                                     VkFence                                    fence,
                                                     uint64_t                                   qs_index)
{
#define CHECK_VK_ERROR(_res_, _func_)                                                                               \
    if (_res_ != VK_SUCCESS)                                                                                        \
    {                                                                                                               \
        GFXRECON_LOG_ERROR("[%s:%u] %s failed with %s", __FILE__, __LINE__, _func_, util::ToString(_res_).c_str()); \
        Release();                                                                                                  \
        return _res_;                                                                                               \
    }

    const VulkanDeviceInfo* device_info = object_info_table_->GetVkDeviceInfo(queue_info->parent_id);
    GFXRECON_ASSERT(device_info != nullptr);

    // Before the mode-specific DumpStart below, so the operation start is reported in both output modes.
    DumpResourcesProgress::Announce();

    if (!output_json_per_command)
    {
        active_delegate_->DumpStart();
    }

    // The command buffers of the request that this submission has listed so far, to tell the first appearance of
    // each, and the appearances that were dumped.
    std::unordered_set<Index>                  appeared;
    std::set<std::pair<Index, SubmitPosition>> dumped_appearances;

    // Whether the appearance of a command buffer at pSubmits[si].pCommandBuffers[cb] is one to dump. A request
    // without a Position asks for the first one.
    const auto must_dump_appearance = [this, qs_index](Index bcb_index, uint32_t si, uint32_t cb, bool first) {
        const auto positions = submit_positions_.find({ bcb_index, qs_index });
        if (positions == submit_positions_.end() || positions->second.empty())
        {
            return first;
        }

        return std::binary_search(positions->second.begin(), positions->second.end(), SubmitPosition(si, cb));
    };

    // The replay updates the layouts it tracks for the images once the whole submission is done. A snapshot of the
    // resources reads the images in between, so it needs the layouts that each command buffer of the submission
    // which has already run left them in.
    submission_layouts_.clear();
    const bool has_snapshots       = std::any_of(resources_contexts_.begin(),
                                           resources_contexts_.end(),
                                           [qs_index](const auto& entry) { return entry.first.second == qs_index; });
    const auto command_buffer_done = [this, has_snapshots](VkCommandBuffer command_buffer) {
        if (!has_snapshots)
        {
            return;
        }

        const VulkanCommandBufferInfo* command_buffer_info = FindCommandBufferInfo(command_buffer);
        if (command_buffer_info != nullptr)
        {
            MergeImageLayoutOverlay(submission_layouts_, command_buffer_info->image_layout_barriers);
        }
    };

    const size_t submit_count = submit_infos.size();
    for (size_t si = 0; si < submit_count; ++si)
    {
        std::vector<VkCommandBufferSubmitInfo> submit_cbs;
        VkResult                               res = VK_SUCCESS;

        // For each VkSubmitInfo2 we shall create a different fence. The provided fence will be used only in the last
        // VkSubmitInfo2. If none is provided then we will create one.
        const bool     last_submit_info  = (si == submit_count - 1);
        const bool     create_temp_fence = (!last_submit_info) || (last_submit_info && (fence == VK_NULL_HANDLE));
        TemporaryFence submission_fence(create_temp_fence ? VK_NULL_HANDLE : fence, queue_info->parent, device_table);

        VkSubmitInfo2 modified_submit_info = submit_infos[si];

        // Hands the command buffers gathered so far to the queue and waits for them, so that the windows that come
        // next run after them.
        const auto flush = [&]() -> VkResult {
            if (submit_cbs.empty())
            {
                return VK_SUCCESS;
            }

            modified_submit_info.commandBufferInfoCount = static_cast<uint32_t>(submit_cbs.size());
            modified_submit_info.pCommandBufferInfos    = submit_cbs.data();
            VkResult flush_res                          = SubmitInfo2OnQueue(
                device_table, *device_info, queue_info->handle, modified_submit_info, submission_fence.handle);
            if (flush_res != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("QueueSubmit failed with %s", util::ToString(flush_res).c_str());
                return flush_res;
            }

            flush_res = submission_fence.Wait();
            if (flush_res != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("WaitForFences failed with %s", util::ToString(flush_res).c_str());
                return flush_res;
            }

            // The fence is used again: by the next flush, or by the submission that closes this VkSubmitInfo2. When
            // it is the fence of the application that last submission is the one that leaves it signaled.
            flush_res = submission_fence.Reset();
            if (flush_res != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("ResetFences failed with %s", util::ToString(flush_res).c_str());
                return flush_res;
            }

            // The semaphores have been used up by the submission. Don't use them again.
            modified_submit_info.waitSemaphoreInfoCount   = 0;
            modified_submit_info.pWaitSemaphoreInfos      = nullptr;
            modified_submit_info.signalSemaphoreInfoCount = 0;
            modified_submit_info.pSignalSemaphoreInfos    = nullptr;
            submit_cbs.clear();

            return VK_SUCCESS;
        };

        for (uint32_t cb = 0; cb < submit_infos[si].commandBufferInfoCount; ++cb)
        {
            const VkCommandBuffer           command_buffer = submit_infos[si].pCommandBufferInfos[cb].commandBuffer;
            const VkCommandBufferSubmitInfo original{
                VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, nullptr, command_buffer, 0
            };

            // The windows run every command of the original, so they stand in for it at the appearances that are
            // dumped. The original itself is submitted when there are no windows for it in this queue submit: it is
            // not marked for dumping, or it is marked for another queue submit.
            const auto& windows = FindDumpingContextWindows(command_buffer, qs_index);
            if (windows == nullptr)
            {
                submit_cbs.push_back(original);
                command_buffer_done(command_buffer);
                continue;
            }

            // A command buffer can be listed more than once in the submission. It runs as the application recorded
            // it at the appearances that were not asked for.
            const Index bcb_index        = cb_bcb_map_.at(command_buffer);
            const bool  first_appearance = appeared.insert(bcb_index).second;
            if (!must_dump_appearance(bcb_index, static_cast<uint32_t>(si), cb, first_appearance))
            {
                submit_cbs.push_back(original);
                command_buffer_done(command_buffer);
                continue;
            }

            dumped_appearances.emplace(bcb_index, SubmitPosition(static_cast<uint32_t>(si), cb));

            // The windows are submitted one after the other and the dumping context that owns the slot of each one
            // dumps it. Submit previous command buffers from this VkSubmitInfo before running the windows.
            res = flush();
            CHECK_VK_ERROR(res, "QueueSubmit")

            res = windows->SubmitAndDump(
                queue_info->handle, modified_submit_info, static_cast<Index>(si), static_cast<Index>(cb));
            CHECK_VK_ERROR(res, "SubmitAndDump")

            command_buffer_done(command_buffer);

            // The semaphores have been used up by the submission. Don't use them again.
            modified_submit_info.waitSemaphoreInfoCount   = 0;
            modified_submit_info.pWaitSemaphoreInfos      = nullptr;
            modified_submit_info.signalSemaphoreInfoCount = 0;
            modified_submit_info.pSignalSemaphoreInfos    = nullptr;
        }

        // clones 'may' have contained all the work already.
        // in that case an empty submission signals the application's fence.
        const bool holds_application_fence = !create_temp_fence;

        if (!submit_cbs.empty() || holds_application_fence)
        {
            modified_submit_info.commandBufferInfoCount = static_cast<uint32_t>(submit_cbs.size());
            modified_submit_info.pCommandBufferInfos    = submit_cbs.data();
            res                                         = SubmitInfo2OnQueue(
                device_table, *device_info, queue_info->handle, modified_submit_info, submission_fence.handle);
            CHECK_VK_ERROR(res, "QueueSubmit")

            res = submission_fence.Wait();
            CHECK_VK_ERROR(res, "WaitForFences")

            submit_cbs.clear();
        }
    }

    // A Position is only known to be wrong once the submission is replayed
    for (const auto& [bcb_qs_pair, positions] : submit_positions_)
    {
        if (bcb_qs_pair.second != qs_index)
        {
            continue;
        }

        for (const SubmitPosition& position : positions)
        {
            if (!dumped_appearances.contains({ bcb_qs_pair.first, position }))
            {
                GFXRECON_LOG_ERROR("Dump resources: Position [%u, %u] of vkQueueSubmit %" PRIu64
                                   " does not hold the command buffer of vkBeginCommandBuffer %" PRIu64
                                   ". Nothing was dumped for it.",
                                   position.first,
                                   position.second,
                                   qs_index,
                                   bcb_qs_pair.first);
            }
        }
    }

    if (!output_json_per_command)
    {
        active_delegate_->DumpEnd();
    }

    submission_layouts_.clear();

    ReleaseDumpingContexts(qs_index);

    return VK_SUCCESS;
}

bool VulkanReplayDumpResourcesBase::MustDumpQueueSubmitIndex(uint64_t index) const
{
    for (auto it = BeginCommandBufferQueueSubmit_Indices_.begin(); it != BeginCommandBufferQueueSubmit_Indices_.end();
         ++it)
    {
        if (it->second == index)
        {
            return true;
        }
    }

    return false;
}

void VulkanReplayDumpResourcesBase::ResetCommandBuffer(VkCommandBuffer original_command_buffer)
{
    const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
        FindDumpingContextWindows(original_command_buffer);
    for (const auto& windows : windows_contexts)
    {
        windows->Release();
    }

    const std::vector<std::shared_ptr<DrawCallsDumpingContext>> dc_contexts =
        FindDrawCallDumpingContexts(original_command_buffer);
    for (auto dc_context : dc_contexts)
    {
        dc_context->Release();
    }

    const std::vector<std::shared_ptr<DispatchTraceRaysDumpingContext>> dr_contexts =
        FindDispatchTraceRaysContexts(original_command_buffer);
    for (auto dr_context : dr_contexts)
    {
        dr_context->Release();
    }

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts =
        FindTransferContexts(original_command_buffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->Release();
    }

    const std::vector<std::shared_ptr<ResourcesDumpingContext>> resources_contexts =
        FindResourcesContexts(original_command_buffer);
    for (const auto& resources_context : resources_contexts)
    {
        resources_context->Release();
    }
}

void VulkanReplayDumpResourcesBase::DumpGraphicsPipelineInfos(
    const StructPointerDecoder<Decoded_VkGraphicsPipelineCreateInfo>* pCreateInfos,
    uint32_t                                                          createInfoCount,
    HandlePointerDecoder<VkPipeline>*                                 pPipelines)
{
    const VkGraphicsPipelineCreateInfo*         in_p_create_infos = pCreateInfos->GetPointer();
    const Decoded_VkGraphicsPipelineCreateInfo* create_info_meta  = pCreateInfos->GetMetaStructPointer();

    for (uint32_t i = 0; i < createInfoCount; ++i)
    {
        VulkanPipelineInfo* pipeline_info = reinterpret_cast<VulkanPipelineInfo*>(pPipelines->GetConsumerData(i));

        // Copy vertex input state information
        if (in_p_create_infos != nullptr && in_p_create_infos[i].pVertexInputState)
        {
            // Vertex binding info
            for (uint32_t vb = 0; vb < in_p_create_infos[i].pVertexInputState->vertexBindingDescriptionCount; ++vb)
            {
                VulkanPipelineInfo::InputBindingDescription info{
                    in_p_create_infos[i].pVertexInputState->pVertexBindingDescriptions[vb].stride,
                    in_p_create_infos[i].pVertexInputState->pVertexBindingDescriptions[vb].inputRate
                };

                uint32_t binding = in_p_create_infos[i].pVertexInputState->pVertexBindingDescriptions[vb].binding;
                pipeline_info->vertex_input_binding_map.emplace(binding, info);
            }

            // Vertex attribute info
            for (uint32_t va = 0; va < in_p_create_infos[i].pVertexInputState->vertexAttributeDescriptionCount; ++va)
            {
                VulkanPipelineInfo::InputAttributeDescription info{
                    in_p_create_infos[i].pVertexInputState->pVertexAttributeDescriptions[va].binding,
                    in_p_create_infos[i].pVertexInputState->pVertexAttributeDescriptions[va].format,
                    in_p_create_infos[i].pVertexInputState->pVertexAttributeDescriptions[va].offset
                };

                uint32_t location = in_p_create_infos[i].pVertexInputState->pVertexAttributeDescriptions[va].location;
                pipeline_info->vertex_input_attribute_map.emplace(location, info);
            }
        }

        // Dynamic state
        if (in_p_create_infos != nullptr && in_p_create_infos[i].pDynamicState)
        {
            for (uint32_t ds = 0; ds < in_p_create_infos[i].pDynamicState->dynamicStateCount; ++ds)
            {
                if (in_p_create_infos[i].pDynamicState->pDynamicStates[ds] == VK_DYNAMIC_STATE_VERTEX_INPUT_EXT)
                {
                    pipeline_info->dynamic_vertex_input = true;
                }
                else if (in_p_create_infos[i].pDynamicState->pDynamicStates[ds] ==
                         VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE_EXT)
                {
                    pipeline_info->dynamic_vertex_binding_stride = true;
                }
            }
        }

        // handle optional VkGraphicsPipelineLibraryCreateInfoEXT
        const auto* gpl_info =
            graphics::vulkan_struct_get_pnext<VkGraphicsPipelineLibraryCreateInfoEXT>(in_p_create_infos);
        if (gpl_info != nullptr)
        {
            pipeline_info->gpl_flags = gpl_info->flags;
        }

        // handle optional VkPipelineLibraryCreateInfoKHR
        const auto* pipeline_library_info =
            GetPNextMetaStruct<Decoded_VkPipelineLibraryCreateInfoKHR>(create_info_meta->pNext);
        if (pipeline_library_info != nullptr)
        {
            const auto library_count = GFXRECON_NARROWING_CAST(uint32_t, pipeline_library_info->pLibraries.GetLength());
            const format::HandleId* ppl_ids = pipeline_library_info->pLibraries.GetPointer();

            for (uint32_t lib_idx = 0; lib_idx < library_count; ++lib_idx)
            {
                const VulkanPipelineInfo* gpl_ppl = object_info_table_->GetVkPipelineInfo(ppl_ids[lib_idx]);

                if ((gpl_ppl->gpl_flags & VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT) ==
                    VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT)
                {
                    pipeline_info->vertex_input_attribute_map    = gpl_ppl->vertex_input_attribute_map;
                    pipeline_info->vertex_input_binding_map      = gpl_ppl->vertex_input_binding_map;
                    pipeline_info->dynamic_vertex_input          = gpl_ppl->dynamic_vertex_input;
                    pipeline_info->dynamic_vertex_binding_stride = gpl_ppl->dynamic_vertex_binding_stride;
                }

                // Accumulate shader stages from the other pipelines from the library
                pipeline_info->shader_stages |= gpl_ppl->shader_stages;
            }
        }

        // Copy pipeline layout information
        if (create_info_meta != nullptr)
        {
            const auto ppl_layout_info = object_info_table_->GetVkPipelineLayoutInfo(create_info_meta[i].layout);
            if (ppl_layout_info != nullptr)
            {
                pipeline_info->desc_set_layouts = ppl_layout_info->desc_set_layouts;
            }
        }

        // Aggregate used shader stages flags
        for (uint32_t ss = 0; ss < in_p_create_infos[i].stageCount; ++ss)
        {
            pipeline_info->shader_stages |= static_cast<VkShaderStageFlags>(in_p_create_infos[i].pStages[ss].stage);
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideEndCommandBuffer(const ApiCallInfo&     call_info,
                                                             PFN_vkEndCommandBuffer func,
                                                             VkCommandBuffer        commandBuffer)
{
    if (IsRecording())
    {
        const std::vector<std::shared_ptr<DumpingContextWindows>> windows_contexts =
            FindDumpingContextWindows(commandBuffer);
        for (const auto& windows : windows_contexts)
        {
            windows->EndCommandBuffer();
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdExecuteCommands(const ApiCallInfo&       call_info,
                                                               PFN_vkCmdExecuteCommands func,
                                                               VkCommandBuffer          commandBuffer,
                                                               uint32_t                 commandBufferCount,
                                                               const VkCommandBuffer*   pCommandBuffers)
{
    // Every dumped secondary has windows of its own, which the primary's windows execute in place of the original.
    // The bookkeeping of the dumped commands of the executed secondaries happens in UpdateSecondaries, through the
    // dumping contexts that own the slots.
    const std::vector<std::shared_ptr<DumpingContextWindows>> primary_windows_contexts =
        FindDumpingContextWindows(commandBuffer);

    // The commands of a secondary are dumped through the windows of the primary that executes it, at a
    // vkCmdExecuteCommands listed in the request. Windows that no primary was assigned are never run: this command
    // buffer executes the original as it was recorded, and nothing is dumped from it.
    for (uint32_t i = 0; i < commandBufferCount; ++i)
    {
        for (const auto& secondary_windows : FindDumpingContextWindows(pCommandBuffers[i]))
        {
            if (secondary_windows->IsPrimary())
            {
                GFXRECON_LOG_ERROR("Dump resources: commands are requested from a command buffer that is executed "
                                   "as a secondary by the vkCmdExecuteCommands with block index %" PRIu64
                                   ", but the request does not list that vkCmdExecuteCommands under the primary "
                                   "command buffer. They will not be dumped.",
                                   call_info.index);
            }
        }
    }

    for (auto primary_windows : primary_windows_contexts)
    {
        CommandBufferIterator primary_first, primary_last;
        primary_windows->GetActiveCommandBuffers(primary_first, primary_last);

        std::vector<SecondaryExecution> secondaries_to_execute = primary_windows->SecondariesToExecute(call_info.index);

        // A snapshot of the resources taken inside one of the secondaries needs the layouts that the secondaries
        // executed before it leave images in
        const std::shared_ptr<ResourcesDumpingContext> resources_context =
            std::static_pointer_cast<ResourcesDumpingContext>(
                primary_windows->GetSlotOwner(WindowSlot::Kind::kResources));
        const auto secondary_executed = [this, &resources_context](VkCommandBuffer secondary) {
            if (resources_context == nullptr)
            {
                return;
            }

            const VulkanCommandBufferInfo* secondary_info = FindCommandBufferInfo(secondary);
            if (secondary_info != nullptr)
            {
                resources_context->AfterExecutedSecondary(secondary_info->image_layout_barriers);
            }
        };

        // The windows of the secondaries run in the primary's windows of the slots that were merged for this
        // vkCmdExecuteCommands. When a command requested before it was never replayed, the primary is still at the
        // window of that command, which stays open until the command buffer ends, and nothing more is dumped from
        // this command buffer (see DumpingContextWindows::EndCommandBuffer). The secondaries are plain work then.
        if (!secondaries_to_execute.empty() && !primary_windows->IsNextSlotOfExecuteCommands(call_info.index))
        {
            secondaries_to_execute.clear();
        }

        if (!secondaries_to_execute.empty())
        {
            // The secondary that is dumped at each entry of pCommandBuffers, if any. A secondary that is listed
            // several times in pCommandBuffers is dumped at the appearances the request asks for, its first one by
            // default. Its other appearances are plain work.
            const std::vector<std::shared_ptr<DumpingContextWindows>> dumped_secondaries =
                primary_windows->ResolveSecondaryExecutions(call_info.index, commandBufferCount, pCommandBuffers);

            // Reorder this primary's slots to follow the pCommandBuffers order in
            // which the slots will actually be finalized.
            {
                std::vector<std::shared_ptr<DumpingContextWindows>> execution_order;
                for (const auto& dumped_secondary : dumped_secondaries)
                {
                    if (dumped_secondary != nullptr)
                    {
                        execution_order.push_back(dumped_secondary);
                    }
                }

                GFXRECON_ASSERT(execution_order.size() <= secondaries_to_execute.size());
                primary_windows->ReorderSecondaries(call_info.index, execution_order);
            }

            // Each secondary window runs once, in the primary window that follows it, so the primary needs
            // neither an accumulator nor a fan-out into the primaries that come after.
            uint32_t finalized_primaries = 0;
            for (uint32_t i = 0; (i < commandBufferCount); ++i)
            {
                // Handle the executed secondaries that are marked for dumping separately
                const std::shared_ptr<DumpingContextWindows>& secondary_to_execute = dumped_secondaries[i];
                if (secondary_to_execute != nullptr)
                {
                    const std::vector<VkCommandBuffer>& secondaries_command_buffers =
                        secondary_to_execute->GetCommandBuffers();

                    const size_t window_count = secondary_to_execute->GetWindowCount();
                    GFXRECON_ASSERT(window_count <= primary_last - (primary_first + finalized_primaries));
                    for (size_t scb = 0; scb < window_count; ++scb)
                    {
                        func(*(primary_first + finalized_primaries), 1, &secondaries_command_buffers[scb]);
                        ++finalized_primaries;
                    }

                    // The work the secondary recorded after its last target draw belongs to the window the
                    // next target draw is in. There is no such window past the primary's last target draw,
                    // and nothing needs that work any more either.
                    const VkCommandBuffer tail = secondary_to_execute->GetTailCommandBuffer();
                    if (tail != VK_NULL_HANDLE && (primary_first + finalized_primaries) < primary_last)
                    {
                        func(*(primary_first + finalized_primaries), 1, &tail);
                    }

                    primary_windows->UpdateSecondaries(*secondary_to_execute, call_info.index, i);
                    secondary_executed(pCommandBuffers[i]);

                    // All primaries have been finalized. Nothing else to do
                    if (finalized_primaries == primary_last - primary_first)
                    {
                        break;
                    }
                }
                else
                {
                    // The command buffer either has no dumping context, its context belongs to a different
                    // vkCmdExecuteCommands call, or this is an appearance of it that is not dumped. Plain work, so
                    // it runs once, in the window it was recorded in.
                    if ((primary_first + finalized_primaries) < primary_last)
                    {
                        func(*(primary_first + finalized_primaries), 1, &pCommandBuffers[i]);
                    }

                    secondary_executed(pCommandBuffers[i]);
                }
            }

            // The slots reserved for an execution that no entry of pCommandBuffers runs are still open. Close
            // them, with nothing dumped, so that the commands requested after this vkCmdExecuteCommands line up
            // with their windows again.
            primary_windows->CloseUnplacedSecondarySlots(call_info.index);
        }
        else
        {
            // No executed secondary has a dumping context, so this is plain work for the primary.
            func(primary_windows->GetWorkCommandBuffer(), commandBufferCount, pCommandBuffers);
        }
    }
}

// Handles population of acceleration_structures_context_ map. For each AS that is build an entry in that map is
// created and the input buffers are cloned
void VulkanReplayDumpResourcesBase::OverrideCmdBuildAccelerationStructuresKHR(
    const VulkanCommandBufferInfo*                                             original_command_buffer,
    const graphics::VulkanInjectedDeviceCalls&                                 device_table,
    uint32_t                                                                   infoCount,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos)
{
    auto*                                                  p_infos_meta = pInfos->GetMetaStructPointer();
    const auto*                                            p_infos      = pInfos->GetPointer();
    const VkAccelerationStructureBuildRangeInfoKHR* const* range_infos  = ppBuildRangeInfos->GetPointer();

    const std::vector<VkCommandBuffer> command_buffers = AllExecutionsOfCommandBuffer(original_command_buffer);

    replaced_acceleration_structures_context_.clear();

    for (uint32_t i = 0; i < infoCount; ++i)
    {
        const auto* dst_as =
            object_info_table_->GetVkAccelerationStructureKHRInfo(p_infos_meta[i].dstAccelerationStructure);
        GFXRECON_ASSERT(dst_as != nullptr);

        auto entry = acceleration_structures_context_.find(dst_as);
        KeepReplacedAccelerationStructureContext(
            dst_as, entry != acceleration_structures_context_.end() ? entry->second : nullptr);

        if (entry != acceleration_structures_context_.end())
        {
            // Call destructor to release any resources
            acceleration_structures_context_.erase(entry);
        }

        auto new_entry =
            acceleration_structures_context_.emplace(dst_as,
                                                     std::make_shared<AccelerationStructureDumpResourcesContext>(
                                                         dst_as, device_table, *object_info_table_, device_contexts_));

        VkResult res = new_entry.first->second->CloneBuildAccelerationStructuresInputBuffers(
            command_buffers, p_infos[i], range_infos[i], dump_as_build_input_buffers_, false);
        if (res != VK_SUCCESS)
        {
            return;
        }
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyAccelerationStructureKHR(
    const graphics::VulkanInjectedDeviceCalls& device_table,
    const VulkanCommandBufferInfo*             original_command_buffer,
    const VulkanAccelerationStructureKHRInfo*  src,
    const VulkanAccelerationStructureKHRInfo*  dst)
{
    GFXRECON_ASSERT(src != nullptr);
    GFXRECON_ASSERT(dst != nullptr);

    replaced_acceleration_structures_context_.clear();

    const auto src_context_entry = acceleration_structures_context_.find(src);
    if (src_context_entry == acceleration_structures_context_.end())
    {
        return;
    }

    const auto dst_context_entry = acceleration_structures_context_.find(dst);
    KeepReplacedAccelerationStructureContext(
        dst, dst_context_entry != acceleration_structures_context_.end() ? dst_context_entry->second : nullptr);

    if (dst_context_entry != acceleration_structures_context_.end())
    {
        acceleration_structures_context_.erase(dst_context_entry);
    }

    auto new_entry =
        acceleration_structures_context_.emplace(dst,
                                                 std::make_shared<AccelerationStructureDumpResourcesContext>(
                                                     dst, device_table, *object_info_table_, device_contexts_));
    new_entry.first->second->CloneBuildAccelerationStructuresInputBuffers(
        AllExecutionsOfCommandBuffer(original_command_buffer),
        *src_context_entry->second,
        dump_as_build_input_buffers_);
}

void VulkanReplayDumpResourcesBase::KeepReplacedAccelerationStructureContext(
    const VulkanAccelerationStructureKHRInfo*                         as_info,
    const std::shared_ptr<AccelerationStructureDumpResourcesContext>& replaced_context)
{
    // Only a transfer context dumping the command before it executes needs what the command replaces, and it is
    // told about the command right after this, while the contexts are still recording
    if (dump_resources_before_ && IsRecording())
    {
        replaced_acceleration_structures_context_[as_info] = replaced_context;
    }
}

std::vector<VkCommandBuffer>
VulkanReplayDumpResourcesBase::AllExecutionsOfCommandBuffer(const VulkanCommandBufferInfo* original_command_buffer)
{
    // The meta commands of the state setup section are not recorded in a command buffer
    if (original_command_buffer == nullptr)
    {
        return {};
    }

    // A command buffer that is dumped from is executed through its windows and never as the application recorded it,
    // so what is injected into the original alone would not run for those submissions. The original is still what
    // runs in every queue submit it is not dumped from.
    std::vector<VkCommandBuffer> command_buffers{ original_command_buffer->handle };
    if (IsRecording())
    {
        const std::vector<VkCommandBuffer> work_command_buffers =
            GetWorkCommandBuffers(original_command_buffer->handle);
        command_buffers.insert(command_buffers.end(), work_command_buffers.begin(), work_command_buffers.end());
    }

    return command_buffers;
}

void VulkanReplayDumpResourcesBase::HandleDestroyAccelerationStructureKHR(
    const VulkanAccelerationStructureKHRInfo* as_info)
{
    if (as_info != nullptr)
    {
        const auto& entry = acceleration_structures_context_.find(as_info);
        if (entry != acceleration_structures_context_.end())
        {
            acceleration_structures_context_.erase(entry);
        }
    }
}

void VulkanReplayDumpResourcesBase::ProcessInitBufferCommand(
    uint64_t cmd_index, format::HandleId device_id, format::HandleId buffer_id, uint64_t data_size, const uint8_t* data)
{
    if (state_setup_transfer_context_ != nullptr)
    {
        state_setup_transfer_context_->HandleInitBufferCommand(cmd_index, device_id, buffer_id, data_size, data);
    }
}

void VulkanReplayDumpResourcesBase::ProcessInitImageCommand(uint64_t                     cmd_index,
                                                            format::HandleId             device_id,
                                                            format::HandleId             image_id,
                                                            uint64_t                     data_size,
                                                            uint32_t                     aspect,
                                                            uint32_t                     layout,
                                                            const std::vector<uint64_t>& level_sizes,
                                                            const uint8_t*               data)
{
    // The image is read when the state setup section ends, so the data it is initialized with is not needed
    GFXRECON_UNREFERENCED_PARAMETER(data_size);
    GFXRECON_UNREFERENCED_PARAMETER(level_sizes);
    GFXRECON_UNREFERENCED_PARAMETER(data);

    if (state_setup_transfer_context_ != nullptr)
    {
        state_setup_transfer_context_->HandleInitImageCommand(cmd_index,
                                                              device_id,
                                                              image_id,
                                                              static_cast<VkImageAspectFlagBits>(aspect),
                                                              static_cast<VkImageLayout>(layout));
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyBuffer(const ApiCallInfo&                          call_info,
                                                          PFN_vkCmdCopyBuffer                         func,
                                                          VkCommandBuffer                             commandBuffer,
                                                          const VulkanBufferInfo*                     srcBuffer,
                                                          const VulkanBufferInfo*                     dstBuffer,
                                                          uint32_t                                    regionCount,
                                                          StructPointerDecoder<Decoded_VkBufferCopy>* pRegions)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyBuffer(call_info.index, srcBuffer, dstBuffer, regionCount, pRegions->GetPointer());
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, srcBuffer->handle, dstBuffer->handle, regionCount, pRegions->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyBuffer2(
    const ApiCallInfo&                               call_info,
    PFN_vkCmdCopyBuffer2                             func,
    VkCommandBuffer                                  commandBuffer,
    StructPointerDecoder<Decoded_VkCopyBufferInfo2>* pCopyBufferInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyBuffer2(call_info.index, pCopyBufferInfo);
    }

    ForEachWorkCommandBuffer(
        commandBuffer, [&](VkCommandBuffer command_buffer) { func(command_buffer, pCopyBufferInfo->GetPointer()); });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyBuffer2KHR(
    const ApiCallInfo&                               call_info,
    PFN_vkCmdCopyBuffer2KHR                          func,
    VkCommandBuffer                                  commandBuffer,
    StructPointerDecoder<Decoded_VkCopyBufferInfo2>* pCopyBufferInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyBuffer2(call_info.index, pCopyBufferInfo);
    }

    ForEachWorkCommandBuffer(
        commandBuffer, [&](VkCommandBuffer command_buffer) { func(command_buffer, pCopyBufferInfo->GetPointer()); });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyBufferToImage(
    const ApiCallInfo&                               call_info,
    PFN_vkCmdCopyBufferToImage                       func,
    VkCommandBuffer                                  commandBuffer,
    const VulkanBufferInfo*                          srcBuffer,
    const VulkanImageInfo*                           dstImage,
    VkImageLayout                                    dstImageLayout,
    uint32_t                                         regionCount,
    StructPointerDecoder<Decoded_VkBufferImageCopy>* pRegions)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyBufferToImage(
            call_info.index, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions->GetPointer());
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, srcBuffer->handle, dstImage->handle, dstImageLayout, regionCount, pRegions->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyBufferToImage2(
    const ApiCallInfo&                                      call_info,
    PFN_vkCmdCopyBufferToImage2                             func,
    VkCommandBuffer                                         commandBuffer,
    StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2>* pCopyBufferToImageInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyBufferToImage2(call_info.index, pCopyBufferToImageInfo);
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, pCopyBufferToImageInfo->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyBufferToImage2KHR(
    const ApiCallInfo&                                      call_info,
    PFN_vkCmdCopyBufferToImage2KHR                          func,
    VkCommandBuffer                                         commandBuffer,
    StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2>* pCopyBufferToImageInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyBufferToImage2(call_info.index, pCopyBufferToImageInfo);
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, pCopyBufferToImageInfo->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyImage(const ApiCallInfo&                         call_info,
                                                         PFN_vkCmdCopyImage                         func,
                                                         VkCommandBuffer                            commandBuffer,
                                                         const VulkanImageInfo*                     srcImage,
                                                         VkImageLayout                              srcImageLayout,
                                                         const VulkanImageInfo*                     dstImage,
                                                         VkImageLayout                              dstImageLayout,
                                                         uint32_t                                   regionCount,
                                                         StructPointerDecoder<Decoded_VkImageCopy>* pRegions)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyImage(
            call_info.index, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions->GetPointer());
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer,
             srcImage->handle,
             srcImageLayout,
             dstImage->handle,
             dstImageLayout,
             regionCount,
             pRegions->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyImage2(
    const ApiCallInfo&                              call_info,
    PFN_vkCmdCopyImage2                             func,
    VkCommandBuffer                                 commandBuffer,
    StructPointerDecoder<Decoded_VkCopyImageInfo2>* pCopyImageInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyImage2(call_info.index, pCopyImageInfo);
    }

    ForEachWorkCommandBuffer(
        commandBuffer, [&](VkCommandBuffer command_buffer) { func(command_buffer, pCopyImageInfo->GetPointer()); });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyImage2KHR(
    const ApiCallInfo&                              call_info,
    PFN_vkCmdCopyImage2KHR                          func,
    VkCommandBuffer                                 commandBuffer,
    StructPointerDecoder<Decoded_VkCopyImageInfo2>* pCopyImageInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyImage2(call_info.index, pCopyImageInfo);
    }

    ForEachWorkCommandBuffer(
        commandBuffer, [&](VkCommandBuffer command_buffer) { func(command_buffer, pCopyImageInfo->GetPointer()); });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyImageToBuffer(
    const ApiCallInfo&                               call_info,
    PFN_vkCmdCopyImageToBuffer                       func,
    VkCommandBuffer                                  commandBuffer,
    const VulkanImageInfo*                           srcImage,
    VkImageLayout                                    srcImageLayout,
    const VulkanBufferInfo*                          dstBuffer,
    uint32_t                                         regionCount,
    StructPointerDecoder<Decoded_VkBufferImageCopy>* pRegions)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyImageToBuffer(
            call_info.index, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions->GetPointer());
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, srcImage->handle, srcImageLayout, dstBuffer->handle, regionCount, pRegions->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyImageToBuffer2(
    const ApiCallInfo&                                      call_info,
    PFN_vkCmdCopyImageToBuffer2                             func,
    VkCommandBuffer                                         commandBuffer,
    StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2>* pCopyImageToBufferInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyImageToBuffer2(call_info.index, pCopyImageToBufferInfo);
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, pCopyImageToBufferInfo->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyImageToBuffer2KHR(
    const ApiCallInfo&                                      call_info,
    PFN_vkCmdCopyImageToBuffer2                             func,
    VkCommandBuffer                                         commandBuffer,
    StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2>* pCopyImageToBufferInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyImageToBuffer2(call_info.index, pCopyImageToBufferInfo);
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, pCopyImageToBufferInfo->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBlitImage(const ApiCallInfo&                         call_info,
                                                         PFN_vkCmdBlitImage                         func,
                                                         VkCommandBuffer                            commandBuffer,
                                                         const VulkanImageInfo*                     srcImage,
                                                         VkImageLayout                              srcImageLayout,
                                                         const VulkanImageInfo*                     dstImage,
                                                         VkImageLayout                              dstImageLayout,
                                                         uint32_t                                   regionCount,
                                                         StructPointerDecoder<Decoded_VkImageBlit>* pRegions,
                                                         VkFilter                                   filter)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeBlitImage(call_info.index,
                                        srcImage,
                                        srcImageLayout,
                                        dstImage,
                                        dstImageLayout,
                                        regionCount,
                                        pRegions->GetPointer(),
                                        filter);
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer,
             srcImage->handle,
             srcImageLayout,
             dstImage->handle,
             dstImageLayout,
             regionCount,
             pRegions->GetPointer(),
             filter);
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBlitImage2(
    const ApiCallInfo&                              call_info,
    PFN_vkCmdBlitImage2                             func,
    VkCommandBuffer                                 commandBuffer,
    StructPointerDecoder<Decoded_VkBlitImageInfo2>* pBlitImageInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeBlitImage2(call_info.index, pBlitImageInfo);
    }

    ForEachWorkCommandBuffer(
        commandBuffer, [&](VkCommandBuffer command_buffer) { func(command_buffer, pBlitImageInfo->GetPointer()); });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBlitImage2KHR(
    const ApiCallInfo&                              call_info,
    PFN_vkCmdBlitImage2KHR                          func,
    VkCommandBuffer                                 commandBuffer,
    StructPointerDecoder<Decoded_VkBlitImageInfo2>* pBlitImageInfo)
{
    GFXRECON_ASSERT(IsRecording());

    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeBlitImage2(call_info.index, pBlitImageInfo);
    }

    ForEachWorkCommandBuffer(
        commandBuffer, [&](VkCommandBuffer command_buffer) { func(command_buffer, pBlitImageInfo->GetPointer()); });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterTransfer(call_info.index);
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBuildAccelerationStructuresKHR(
    const ApiCallInfo&                                                         call_info,
    PFN_vkCmdBuildAccelerationStructuresKHR                                    func,
    VkCommandBuffer                                                            commandBuffer,
    uint32_t                                                                   infoCount,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos)
{
    GFXRECON_ASSERT(IsRecording());

    // The build meta command of the state setup section. It has no command buffer and has already been executed.
    if (commandBuffer == VK_NULL_HANDLE)
    {
        if (state_setup_transfer_context_ != nullptr)
        {
            state_setup_transfer_context_->HandleBuildAccelerationStructures(
                call_info.index, infoCount, pInfos, ppBuildRangeInfos);
        }

        replaced_acceleration_structures_context_.clear();
        return;
    }

    // The consumer has already replayed the command: acceleration_structures_context_ holds the new entries of the
    // destinations, the ones they replaced are in replaced_acceleration_structures_context_, and the address replacer
    // has run on the build infos, so they hold replay addresses.
    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeBuildAccelerationStructures(call_info.index, infoCount, pInfos, ppBuildRangeInfos);
    }

    ForEachWorkCommandBuffer(commandBuffer, [&](VkCommandBuffer command_buffer) {
        func(command_buffer, infoCount, pInfos->GetPointer(), ppBuildRangeInfos->GetPointer());
    });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterBuildAccelerationStructures(call_info.index, infoCount, pInfos, ppBuildRangeInfos);
    }

    replaced_acceleration_structures_context_.clear();
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyAccelerationStructureKHR(
    const ApiCallInfo&                                                call_info,
    PFN_vkCmdCopyAccelerationStructureKHR                             func,
    VkCommandBuffer                                                   commandBuffer,
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* pInfo)
{
    GFXRECON_ASSERT(IsRecording());

    // The consumer has already replayed the command: acceleration_structures_context_ holds the new entry of the
    // destination and the one it replaced is in replaced_acceleration_structures_context_.
    const std::vector<std::shared_ptr<TransferDumpingContext>> transf_contexts = FindTransferContexts(commandBuffer);
    for (const auto& transf_context : transf_contexts)
    {
        transf_context->BeforeCopyAccelerationStructure(call_info.index, pInfo);
    }

    ForEachWorkCommandBuffer(commandBuffer,
                             [&](VkCommandBuffer command_buffer) { func(command_buffer, pInfo->GetPointer()); });

    for (const auto& transf_context : transf_contexts)
    {
        transf_context->AfterCopyAccelerationStructure(call_info.index, pInfo);
    }

    replaced_acceleration_structures_context_.clear();
}

void VulkanReplayDumpResourcesBase::ProcessStateEndMarker()
{
    if (state_setup_transfer_context_ != nullptr)
    {
        VkResult res = state_setup_transfer_context_->Dump();
        if (res != VK_SUCCESS)
        {
            Release();
            GFXRECON_LOG_FATAL("Dumping transfer commands from state setup section failed (%s)",
                               util::ToString<VkResult>(res).c_str());
            return;
        }

        // ProcessStateEndMarker marks the end of the state setup section. The context that was assigned to dump
        // transfer commands from there now becomes inactive.
        state_setup_transfer_context_.reset();
        GFXRECON_ASSERT(active_contexts_);
        --active_contexts_;
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBeginQuery(const ApiCallInfo&         call_info,
                                                          PFN_vkCmdBeginQuery        func,
                                                          VkCommandBuffer            original_command_buffer,
                                                          const VulkanQueryPoolInfo* queryPool,
                                                          uint32_t                   query,
                                                          VkQueryControlFlags        flags)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, queryPool->handle, query, flags);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdEndQuery(const ApiCallInfo&         call_info,
                                                        PFN_vkCmdEndQuery          func,
                                                        VkCommandBuffer            original_command_buffer,
                                                        const VulkanQueryPoolInfo* queryPool,
                                                        uint32_t                   query)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, queryPool->handle, query);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdResetQueryPool(const ApiCallInfo&         call_info,
                                                              PFN_vkCmdResetQueryPool    func,
                                                              VkCommandBuffer            original_command_buffer,
                                                              const VulkanQueryPoolInfo* queryPool,
                                                              uint32_t                   firstQuery,
                                                              uint32_t                   queryCount)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, queryPool->handle, firstQuery, queryCount);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdWriteTimestamp(const ApiCallInfo&         call_info,
                                                              PFN_vkCmdWriteTimestamp    func,
                                                              VkCommandBuffer            original_command_buffer,
                                                              VkPipelineStageFlagBits    pipelineStage,
                                                              const VulkanQueryPoolInfo* queryPool,
                                                              uint32_t                   query)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, pipelineStage, queryPool->handle, query);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyQueryPoolResults(const ApiCallInfo&            call_info,
                                                                    PFN_vkCmdCopyQueryPoolResults func,
                                                                    VkCommandBuffer            original_command_buffer,
                                                                    const VulkanQueryPoolInfo* queryPool,
                                                                    uint32_t                   firstQuery,
                                                                    uint32_t                   queryCount,
                                                                    const VulkanBufferInfo*    dstBuffer,
                                                                    VkDeviceSize               dstOffset,
                                                                    VkDeviceSize               stride,
                                                                    VkQueryResultFlags         flags)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(
                command_buffer, queryPool->handle, firstQuery, queryCount, dstBuffer->handle, dstOffset, stride, flags);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdCopyQueryPoolResultsToMemoryKHR(
    const ApiCallInfo&                                            call_info,
    PFN_vkCmdCopyQueryPoolResultsToMemoryKHR                      func,
    VkCommandBuffer                                               original_command_buffer,
    const VulkanQueryPoolInfo*                                    queryPool,
    uint32_t                                                      firstQuery,
    uint32_t                                                      queryCount,
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRangeKHR>* pDstRange,
    VkAddressCommandFlagsKHR                                      dstFlags,
    VkQueryResultFlags                                            queryResultFlags)
{
    if (IsRecording())
    {
        const VkStridedDeviceAddressRangeKHR* dst_range = pDstRange->GetPointer();
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, queryPool->handle, firstQuery, queryCount, dst_range, dstFlags, queryResultFlags);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdWriteTimestamp2(const ApiCallInfo&         call_info,
                                                               PFN_vkCmdWriteTimestamp2   func,
                                                               VkCommandBuffer            original_command_buffer,
                                                               VkPipelineStageFlags2      stage,
                                                               const VulkanQueryPoolInfo* queryPool,
                                                               uint32_t                   query)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, stage, queryPool->handle, query);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdWriteTimestamp2KHR(const ApiCallInfo&          call_info,
                                                                  PFN_vkCmdWriteTimestamp2KHR func,
                                                                  VkCommandBuffer             original_command_buffer,
                                                                  VkPipelineStageFlags2       stage,
                                                                  const VulkanQueryPoolInfo*  queryPool,
                                                                  uint32_t                    query)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, stage, queryPool->handle, query);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdBeginQueryIndexedEXT(const ApiCallInfo&            call_info,
                                                                    PFN_vkCmdBeginQueryIndexedEXT func,
                                                                    VkCommandBuffer            original_command_buffer,
                                                                    const VulkanQueryPoolInfo* queryPool,
                                                                    uint32_t                   query,
                                                                    VkQueryControlFlags        flags,
                                                                    uint32_t                   index)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, queryPool->handle, query, flags, index);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdEndQueryIndexedEXT(const ApiCallInfo&          call_info,
                                                                  PFN_vkCmdEndQueryIndexedEXT func,
                                                                  VkCommandBuffer             original_command_buffer,
                                                                  const VulkanQueryPoolInfo*  queryPool,
                                                                  uint32_t                    query,
                                                                  uint32_t                    index)
{
    if (IsRecording())
    {
        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, queryPool->handle, query, index);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdWriteAccelerationStructuresPropertiesNV(
    const ApiCallInfo&                               call_info,
    PFN_vkCmdWriteAccelerationStructuresPropertiesNV func,
    VkCommandBuffer                                  original_command_buffer,
    uint32_t                                         accelerationStructureCount,
    const format::HandleId*                          pAccelerationStructures,
    VkQueryType                                      queryType,
    const VulkanQueryPoolInfo*                       queryPool,
    uint32_t                                         firstQuery)
{
    if (IsRecording())
    {
        std::vector<VkAccelerationStructureNV> acceleration_structures(accelerationStructureCount, VK_NULL_HANDLE);
        for (uint32_t i = 0; i < accelerationStructureCount; ++i)
        {
            const VulkanAccelerationStructureNVInfo* as_info =
                object_info_table_->GetVkAccelerationStructureNVInfo(pAccelerationStructures[i]);
            acceleration_structures[i] = (as_info != nullptr) ? as_info->handle : VK_NULL_HANDLE;
        }

        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer,
                 accelerationStructureCount,
                 acceleration_structures.data(),
                 queryType,
                 queryPool->handle,
                 firstQuery);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdWriteMicromapsPropertiesEXT(const ApiCallInfo& call_info,
                                                                           PFN_vkCmdWriteMicromapsPropertiesEXT func,
                                                                           VkCommandBuffer original_command_buffer,
                                                                           uint32_t        micromapCount,
                                                                           const format::HandleId*    pMicromaps,
                                                                           VkQueryType                queryType,
                                                                           const VulkanQueryPoolInfo* queryPool,
                                                                           uint32_t                   firstQuery)
{
    if (IsRecording())
    {
        std::vector<VkMicromapEXT> micromaps(micromapCount, VK_NULL_HANDLE);
        for (uint32_t i = 0; i < micromapCount; ++i)
        {
            const VulkanMicromapEXTInfo* micromap_info = object_info_table_->GetVkMicromapEXTInfo(pMicromaps[i]);
            micromaps[i] = (micromap_info != nullptr) ? micromap_info->handle : VK_NULL_HANDLE;
        }

        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer, micromapCount, micromaps.data(), queryType, queryPool->handle, firstQuery);
        });
    }
}

void VulkanReplayDumpResourcesBase::OverrideCmdWriteAccelerationStructuresPropertiesKHR(
    const ApiCallInfo&                                call_info,
    PFN_vkCmdWriteAccelerationStructuresPropertiesKHR func,
    VkCommandBuffer                                   original_command_buffer,
    uint32_t                                          accelerationStructureCount,
    const format::HandleId*                           pAccelerationStructures,
    VkQueryType                                       queryType,
    const VulkanQueryPoolInfo*                        queryPool,
    uint32_t                                          firstQuery)
{
    if (IsRecording())
    {
        std::vector<VkAccelerationStructureKHR> acceleration_structures(accelerationStructureCount, VK_NULL_HANDLE);
        for (uint32_t i = 0; i < accelerationStructureCount; ++i)
        {
            const VulkanAccelerationStructureKHRInfo* as_info =
                object_info_table_->GetVkAccelerationStructureKHRInfo(pAccelerationStructures[i]);
            acceleration_structures[i] = (as_info != nullptr) ? as_info->handle : VK_NULL_HANDLE;
        }

        ForEachStateCommandBuffer(original_command_buffer, [&](VkCommandBuffer command_buffer) {
            func(command_buffer,
                 accelerationStructureCount,
                 acceleration_structures.data(),
                 queryType,
                 queryPool->handle,
                 firstQuery);
        });
    }
}

void VulkanReplayDumpResourcesBase::AfterCommand(Index index, VkCommandBuffer original_command_buffer)
{
    // Called for every command of every command buffer that is recorded while dumping
    if (resources_contexts_.empty())
    {
        return;
    }

    const auto begin_entry = cb_bcb_map_.find(original_command_buffer);
    if (begin_entry == cb_bcb_map_.end())
    {
        return;
    }

    for (const auto& [bcb_qs_pair, resources_context] : resources_contexts_)
    {
        if (bcb_qs_pair.first == begin_entry->second)
        {
            resources_context->AfterCommand(index);
        }
    }
}

void VulkanReplayDumpResourcesBase::BeforeExecuteCommands(VkCommandBuffer original_command_buffer)
{
    if (resources_contexts_.empty() || !IsRecording())
    {
        return;
    }

    const std::vector<std::shared_ptr<ResourcesDumpingContext>> resources_contexts =
        FindResourcesContexts(original_command_buffer);
    for (const auto& resources_context : resources_contexts)
    {
        resources_context->BeforeExecuteCommands();
    }
}

void VulkanReplayDumpResourcesBase::ProcessBlockBoundary(Index next_block_index)
{
    // The snapshots are sorted by block index
    if (pending_block_snapshots_.empty() || pending_block_snapshots_.front().index >= next_block_index)
    {
        return;
    }

    GFXRECON_ASSERT(block_snapshot_context_ != nullptr);
    GFXRECON_ASSERT(active_delegate_ != nullptr);
    if (block_snapshot_context_ == nullptr || active_delegate_ == nullptr)
    {
        pending_block_snapshots_.clear();
        return;
    }

    // The devices that exist at this point, and what to call them with
    std::vector<ResourcesSnapshotDevice> devices;
    object_info_table_->VisitVkDeviceInfo([&](const VulkanDeviceInfo* device_info) {
        if (device_info->handle == VK_NULL_HANDLE)
        {
            return;
        }

        const auto device_table = device_tables_.find(graphics::GetVulkanDispatchKey(device_info->handle));
        const VulkanPhysicalDeviceInfo* physical_device_info =
            object_info_table_->GetVkPhysicalDeviceInfo(device_info->parent_id);
        if (device_table == device_tables_.end() || physical_device_info == nullptr)
        {
            return;
        }

        const auto instance_table = instance_tables_.find(graphics::GetVulkanDispatchKey(physical_device_info->handle));
        if (instance_table == instance_tables_.end())
        {
            return;
        }

        devices.push_back(
            { device_info, graphics::VulkanInjectedDeviceCalls(&device_table->second), &instance_table->second });
    });
    std::sort(devices.begin(), devices.end(), [](const ResourcesSnapshotDevice& a, const ResourcesSnapshotDevice& b) {
        return a.device_info->capture_id < b.device_info->capture_id;
    });

    DumpResourcesProgress::Announce();

    while (!pending_block_snapshots_.empty() && pending_block_snapshots_.front().index < next_block_index)
    {
        const DumpResourcesResourceRequest snapshot = std::move(pending_block_snapshots_.front());
        pending_block_snapshots_.erase(pending_block_snapshots_.begin());

        // There is no command buffer to wait for here: the snapshot shows the resources once everything that was
        // submitted up to this block has executed.
        for (const ResourcesSnapshotDevice& device : devices)
        {
            auto           injected = device.device_table.Open();
            const VkResult res      = injected->DeviceWaitIdle(device.device_info->handle);
            if (res != VK_SUCCESS)
            {
                GFXRECON_LOG_ERROR("Dump resources: DeviceWaitIdle failed with %s before the snapshot after block "
                                   "index %" PRIu64,
                                   util::ToString<VkResult>(res).c_str(),
                                   snapshot.index);
            }
        }

        if (!output_json_per_command)
        {
            active_delegate_->DumpStart();
        }

        const VkResult res =
            block_snapshot_context_->DumpBlockSnapshot(snapshot.index, snapshot.ids, snapshot.dumping_options, devices);

        if (!output_json_per_command)
        {
            active_delegate_->DumpEnd();
        }

        if (res != VK_SUCCESS)
        {
            GFXRECON_LOG_ERROR("Dumping the resources snapshot after block index %" PRIu64 " failed (%s)",
                               snapshot.index,
                               util::ToString<VkResult>(res).c_str());
            Release();
            return;
        }

        DumpResourcesProgress::Advance();
    }

    block_snapshot_context_->ResetDumpedResources();

    // Once everything that was requested has been dumped release resources
    if (IsDone())
    {
        GFXRECON_ASSERT(!active_contexts_);
        Release();
    }
}

GFXRECON_END_NAMESPACE(gfxrecon)
GFXRECON_END_NAMESPACE(decode)
