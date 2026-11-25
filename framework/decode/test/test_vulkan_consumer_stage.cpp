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

// Catch must come before the Vulkan headers.
#include <catch2/catch.hpp>

#include "generated/generated_vulkan_consumer_stage.h"
#include "generated/generated_vulkan_decoder.h"
#include "generated/generated_vulkan_stage_command_buffer.h"

#include <cstring>
#include <string>
#include <vector>

using namespace gfxrecon::decode;
namespace format = gfxrecon::format;

namespace
{

class RecordingConsumer : public VulkanConsumer
{
  public:
    // Copying args is safe only because CmdDraw holds plain values and no arena pointers.
    void Process_vkCmdDraw(const ApiCallInfo&, args::CmdDraw& args) override { draws.push_back(args); }

    void Process_vkCmdDispatch(const ApiCallInfo&, args::CmdDispatch&) override { ++dispatches; }

    std::vector<args::CmdDraw> draws;
    uint32_t                   dispatches = 0;
};

class SuppressStage : public VulkanConsumerStage
{
  public:
    void Process_vkCmdDraw(const ApiCallInfo&, args::CmdDraw&) override { ++suppressed; }

    uint32_t suppressed = 0;
};

class EditStage : public VulkanConsumerStage
{
  public:
    void Process_vkCmdDraw(const ApiCallInfo& call_info, args::CmdDraw& args) override
    {
        args.vertexCount = 42;
        Forward(call_info, args);
    }
};

class IncrementStage : public VulkanConsumerStage
{
  public:
    void Process_vkCmdDraw(const ApiCallInfo& call_info, args::CmdDraw& args) override
    {
        ++args.vertexCount;
        Forward(call_info, args);
    }
};

class ExpandStage : public VulkanConsumerStage
{
  public:
    void Process_vkCmdDraw(const ApiCallInfo& call_info, args::CmdDraw& args) override
    {
        Forward(call_info, args);
        Forward(call_info, args);
    }
};

class TemplateUpdateCounter : public VulkanConsumer
{
  public:
    // Counts instead of copying, because args.pData points into the decode arena.
    void Process_vkUpdateDescriptorSetWithTemplate(const ApiCallInfo&, args::UpdateDescriptorSetWithTemplate&) override
    {
        ++updates;
    }

    uint32_t updates = 0;
};

class PushTemplateCounter : public VulkanConsumer
{
  public:
    void Process_vkCmdPushDescriptorSetWithTemplate(const ApiCallInfo&,
                                                    args::CmdPushDescriptorSetWithTemplate&) override
    {
        ++core;
    }

    void Process_vkCmdPushDescriptorSetWithTemplateKHR(const ApiCallInfo&,
                                                       args::CmdPushDescriptorSetWithTemplateKHR&) override
    {
        ++khr;
    }

    uint32_t core = 0;
    uint32_t khr  = 0;
};

// Logs the name of every hand-declared VulkanConsumerBase method it receives.
class HandDeclaredLog : public VulkanConsumer
{
  public:
    void StartLooping() override { names.push_back("StartLooping"); }

    void Process_vkUpdateDescriptorSetWithTemplate(const ApiCallInfo&, args::UpdateDescriptorSetWithTemplate&) override
    {
        names.push_back("UpdateDescriptorSetWithTemplate");
    }

    void Process_vkCmdPushDescriptorSetWithTemplate(const ApiCallInfo&,
                                                    args::CmdPushDescriptorSetWithTemplate&) override
    {
        names.push_back("CmdPushDescriptorSetWithTemplate");
    }

    void Process_vkCmdPushDescriptorSetWithTemplateKHR(const ApiCallInfo&,
                                                       args::CmdPushDescriptorSetWithTemplateKHR&) override
    {
        names.push_back("CmdPushDescriptorSetWithTemplateKHR");
    }

    void Process_vkUpdateDescriptorSetWithTemplateKHR(const ApiCallInfo&,
                                                      args::UpdateDescriptorSetWithTemplateKHR&) override
    {
        names.push_back("UpdateDescriptorSetWithTemplateKHR");
    }

    void Process_vkCmdPushDescriptorSetWithTemplate2(const ApiCallInfo&,
                                                     args::CmdPushDescriptorSetWithTemplate2&) override
    {
        names.push_back("CmdPushDescriptorSetWithTemplate2");
    }

    void Process_vkCmdPushDescriptorSetWithTemplate2KHR(const ApiCallInfo&,
                                                        args::CmdPushDescriptorSetWithTemplate2KHR&) override
    {
        names.push_back("CmdPushDescriptorSetWithTemplate2KHR");
    }

    void Process_vkCreateRayTracingPipelinesKHR(const ApiCallInfo&, args::CreateRayTracingPipelinesKHR&) override
    {
        names.push_back("CreateRayTracingPipelinesKHR");
    }

    void ProcessSetTlasToBlasRelationCommand(format::HandleId                     tlas,
                                             const std::vector<format::HandleId>& blases) override
    {
        names.push_back("SetTlasToBlasRelation");
        last_tlas   = tlas;
        last_blases = blases;
    }

    std::vector<std::string>      names;
    format::HandleId              last_tlas = 0;
    std::vector<format::HandleId> last_blases;
};

// Logs the non-call stream events that a stage must broadcast.
class StreamEventLog : public VulkanConsumer
{
  public:
    void WaitDevicesIdle() override { names.push_back("WaitDevicesIdle"); }

    void ProcessStateBeginMarker(uint64_t frame) override { names.push_back("StateBegin " + std::to_string(frame)); }

    void ProcessStateEndMarker(uint64_t frame) override { names.push_back("StateEnd " + std::to_string(frame)); }

    void ProcessFrameEndMarker(uint64_t frame) override { names.push_back("FrameEnd " + std::to_string(frame)); }

    void ProcessSetEnvironmentVariablesCommand(const format::SetEnvironmentVariablesCommand&,
                                               const char* env_string) override
    {
        names.push_back(std::string("SetEnvironmentVariables ") + env_string);
    }

    void ProcessFillMemoryCommand(uint64_t memory_id, uint64_t offset, uint64_t size, const uint8_t* data) override
    {
        names.push_back("FillMemory " + std::to_string(memory_id) + " " + std::to_string(offset) + " " +
                        std::to_string(size));
        fill_data = data;
    }

    void ProcessExecuteBlocksFromFile(uint32_t, int64_t, const std::string& filename) override
    {
        names.push_back("ExecuteBlocksFromFile " + filename);
    }

    void SetCurrentBlockIndex(uint64_t block_index) override
    {
        names.push_back("BlockIndex " + std::to_string(block_index));
    }

    void SetCurrentFrameNumber(uint64_t frame_number) override
    {
        names.push_back("FrameNumber " + std::to_string(frame_number));
    }

    std::vector<std::string> names;
    const uint8_t*           fill_data = nullptr;
};

// Exposes the block index and frame number that the stage stores for itself.
class IndexedStage : public VulkanConsumerStage
{
  public:
    uint64_t BlockIndex() const { return block_index_; }
    uint64_t FrameNumber() const { return frame_number_; }
};

// Reports complete from a given block on, and counts the frames it receives.
class FinishingConsumer : public VulkanConsumer
{
  public:
    explicit FinishingConsumer(uint64_t last_block) : last_block_(last_block) {}

    bool IsComplete(uint64_t block_index) override { return block_index >= last_block_; }

    void ProcessFrameEndMarker(uint64_t) override { ++frames; }

    uint32_t frames = 0;

  private:
    uint64_t last_block_;
};

// Copies the call bytes that the stage holds while it processes vkCmdDraw.
class CallBytesProbe : public VulkanConsumerStage
{
  public:
    void Process_vkCmdDraw(const ApiCallInfo& call_info, args::CmdDraw& args) override
    {
        seen = GetCurrentCallBytes();
        VulkanConsumerStage::Process_vkCmdDraw(call_info, args);
    }

    const CallBytes& Current() const { return GetCurrentCallBytes(); }

    CallBytes seen;
};

// Logs which hook of the command buffer stage each vkCmd* reaches.
class HookLog : public VulkanStageCommandBuffer
{
  public:
    void OnCommand(const ApiCallInfo&, format::HandleId&) override { hooks.push_back("OnCommand"); }

    void OnDraw(const ApiCallInfo&, format::HandleId&) override { hooks.push_back("OnDraw"); }

    void OnStateCommand(const ApiCallInfo&, format::HandleId&) override { hooks.push_back("OnStateCommand"); }

    std::vector<std::string> hooks;
};

// Overrides OnCommand only, so draws and state commands reach it through the default hooks.
class CommandCounter : public VulkanStageCommandBuffer
{
  public:
    void OnCommand(const ApiCallInfo&, format::HandleId&) override { ++commands; }

    uint32_t commands = 0;
};

// Sends every draw to command buffer 9.
class RedirectDrawStage : public VulkanStageCommandBuffer
{
  public:
    void OnDraw(const ApiCallInfo&, format::HandleId& command_buffer) override { command_buffer = 9; }
};

// Encodes vkCmdDraw the way it sits in a capture file: a handle id, then four uint32_t.
std::vector<uint8_t> EncodeCmdDraw(format::HandleId command_buffer,
                                   uint32_t         vertex_count,
                                   uint32_t         instance_count,
                                   uint32_t         first_vertex,
                                   uint32_t         first_instance)
{
    std::vector<uint8_t> bytes(sizeof(format::HandleId) + 4 * sizeof(uint32_t));
    uint8_t*             out = bytes.data();

    std::memcpy(out, &command_buffer, sizeof(command_buffer));
    out += sizeof(command_buffer);

    for (uint32_t value : { vertex_count, instance_count, first_vertex, first_instance })
    {
        std::memcpy(out, &value, sizeof(value));
        out += sizeof(value);
    }

    return bytes;
}

// Sends a call knowing only its args type, the way generic stage code does.
template <typename ArgsT>
void SendByType(VulkanConsumer& consumer, ArgsT& args)
{
    consumer.Process(ApiCallInfo{}, args);
}

} // namespace

TEST_CASE("Stage forwards a call unchanged", "[stage]")
{
    VulkanConsumerStage stage;
    RecordingConsumer   recorder;
    stage.AddNext(&recorder);

    args::CmdDraw draw{ 1, 3, 1, 0, 0 };
    stage.Process_vkCmdDraw(ApiCallInfo{}, draw);

    REQUIRE(recorder.draws.size() == 1);
    CHECK(recorder.draws[0].commandBuffer == 1);
    CHECK(recorder.draws[0].vertexCount == 3);
}

TEST_CASE("Stage suppresses a call", "[stage]")
{
    SuppressStage     stage;
    RecordingConsumer recorder;
    stage.AddNext(&recorder);

    args::CmdDraw draw{};
    stage.Process_vkCmdDraw(ApiCallInfo{}, draw);

    CHECK(stage.suppressed == 1);
    CHECK(recorder.draws.empty());
}

TEST_CASE("Stage passes through calls it does not override", "[stage]")
{
    SuppressStage     stage;
    RecordingConsumer recorder;
    stage.AddNext(&recorder);

    args::CmdDraw     draw{};
    args::CmdDispatch dispatch{};
    stage.Process_vkCmdDraw(ApiCallInfo{}, draw);
    stage.Process_vkCmdDispatch(ApiCallInfo{}, dispatch);

    CHECK(recorder.draws.empty());
    CHECK(recorder.dispatches == 1);
}

TEST_CASE("Stage edits a call before forwarding", "[stage]")
{
    EditStage         stage;
    RecordingConsumer recorder;
    stage.AddNext(&recorder);

    args::CmdDraw draw{ 1, 3, 1, 0, 0 };
    stage.Process_vkCmdDraw(ApiCallInfo{}, draw);

    REQUIRE(recorder.draws.size() == 1);
    CHECK(recorder.draws[0].vertexCount == 42);

    // The edit is in place, so the caller's args change too.
    CHECK(draw.vertexCount == 42);
}

TEST_CASE("Stage expands one call into two", "[stage]")
{
    ExpandStage       stage;
    RecordingConsumer recorder;
    stage.AddNext(&recorder);

    args::CmdDraw draw{};
    stage.Process_vkCmdDraw(ApiCallInfo{}, draw);

    CHECK(recorder.draws.size() == 2);
}

TEST_CASE("Stage forks a call to every next consumer", "[stage]")
{
    VulkanConsumerStage stage;
    RecordingConsumer   first;
    RecordingConsumer   second;
    stage.AddNext(&first);
    stage.AddNext(&second);

    args::CmdDraw draw{};
    stage.Process_vkCmdDraw(ApiCallInfo{}, draw);

    CHECK(first.draws.size() == 1);
    CHECK(second.draws.size() == 1);
}

TEST_CASE("Process overload reaches the per-command virtual", "[stage]")
{
    RecordingConsumer recorder;

    args::CmdDraw draw{ 1, 3, 1, 0, 0 };
    SendByType(recorder, draw);

    REQUIRE(recorder.draws.size() == 1);
    CHECK(recorder.draws[0].vertexCount == 3);
}

TEST_CASE("Process overload reaches a hand-declared virtual", "[stage]")
{
    TemplateUpdateCounter counter;

    args::UpdateDescriptorSetWithTemplate update{};
    SendByType(counter, update);

    CHECK(counter.updates == 1);
}

TEST_CASE("Process overload keeps a KHR call apart from its core twin", "[stage]")
{
    PushTemplateCounter counter;

    // The KHR args derive from the core args, so both overloads accept a KHR call.
    // The exact match must win.
    args::CmdPushDescriptorSetWithTemplate    push{};
    args::CmdPushDescriptorSetWithTemplateKHR push_khr{};
    SendByType(counter, push);
    SendByType(counter, push_khr);

    CHECK(counter.core == 1);
    CHECK(counter.khr == 1);
}

TEST_CASE("Stage passes through hand-declared Vulkan methods", "[stage]")
{
    VulkanConsumerStage stage;
    HandDeclaredLog     log;
    stage.AddNext(&log);

    args::UpdateDescriptorSetWithTemplate      update{};
    args::CmdPushDescriptorSetWithTemplate     push{};
    args::CmdPushDescriptorSetWithTemplateKHR  push_khr{};
    args::UpdateDescriptorSetWithTemplateKHR   update_khr{};
    args::CmdPushDescriptorSetWithTemplate2    push2{};
    args::CmdPushDescriptorSetWithTemplate2KHR push2_khr{};
    args::CreateRayTracingPipelinesKHR         pipelines{};

    stage.StartLooping();
    stage.Process_vkUpdateDescriptorSetWithTemplate(ApiCallInfo{}, update);
    stage.Process_vkCmdPushDescriptorSetWithTemplate(ApiCallInfo{}, push);
    stage.Process_vkCmdPushDescriptorSetWithTemplateKHR(ApiCallInfo{}, push_khr);
    stage.Process_vkUpdateDescriptorSetWithTemplateKHR(ApiCallInfo{}, update_khr);
    stage.Process_vkCmdPushDescriptorSetWithTemplate2(ApiCallInfo{}, push2);
    stage.Process_vkCmdPushDescriptorSetWithTemplate2KHR(ApiCallInfo{}, push2_khr);
    stage.Process_vkCreateRayTracingPipelinesKHR(ApiCallInfo{}, pipelines);
    stage.ProcessSetTlasToBlasRelationCommand(7, { 8, 9 });

    CHECK(log.names == std::vector<std::string>{ "StartLooping",
                                                 "UpdateDescriptorSetWithTemplate",
                                                 "CmdPushDescriptorSetWithTemplate",
                                                 "CmdPushDescriptorSetWithTemplateKHR",
                                                 "UpdateDescriptorSetWithTemplateKHR",
                                                 "CmdPushDescriptorSetWithTemplate2",
                                                 "CmdPushDescriptorSetWithTemplate2KHR",
                                                 "CreateRayTracingPipelinesKHR",
                                                 "SetTlasToBlasRelation" });
    CHECK(log.last_tlas == 7);
    CHECK(log.last_blases == std::vector<format::HandleId>{ 8, 9 });
}

TEST_CASE("Stage broadcasts markers and metadata", "[stage]")
{
    VulkanConsumerStage stage;
    StreamEventLog      log;
    stage.AddNext(&log);

    const uint8_t                          fill[4] = {};
    format::SetEnvironmentVariablesCommand env_header{};

    stage.WaitDevicesIdle();
    stage.ProcessStateBeginMarker(1);
    stage.ProcessStateEndMarker(1);
    stage.ProcessFrameEndMarker(2);
    stage.ProcessSetEnvironmentVariablesCommand(env_header, "A=1");
    stage.ProcessFillMemoryCommand(3, 16, sizeof(fill), fill);
    stage.ProcessExecuteBlocksFromFile(5, 0, "other.gfxr");

    CHECK(log.names == std::vector<std::string>{ "WaitDevicesIdle",
                                                 "StateBegin 1",
                                                 "StateEnd 1",
                                                 "FrameEnd 2",
                                                 "SetEnvironmentVariables A=1",
                                                 "FillMemory 3 16 4",
                                                 "ExecuteBlocksFromFile other.gfxr" });
    CHECK(log.fill_data == fill);
}

TEST_CASE("Stage keeps its own block index and frame number", "[stage]")
{
    IndexedStage   stage;
    StreamEventLog log;
    stage.AddNext(&log);

    stage.SetCurrentBlockIndex(10);
    stage.SetCurrentFrameNumber(3);

    CHECK(stage.BlockIndex() == 10);
    CHECK(stage.FrameNumber() == 3);

    // Each next consumer hears each setter exactly once.
    CHECK(log.names == std::vector<std::string>{ "BlockIndex 10", "FrameNumber 3" });
}

TEST_CASE("Stage stops sending to a finished consumer", "[stage]")
{
    VulkanConsumerStage stage;
    FinishingConsumer   tap(100);
    FinishingConsumer   replay(200);
    stage.AddNext(&tap);
    stage.AddNext(&replay);

    // The tap finishes and leaves the list, but the replay consumer still runs.
    CHECK_FALSE(stage.IsComplete(100));

    stage.ProcessFrameEndMarker(1);
    CHECK(tap.frames == 0);
    CHECK(replay.frames == 1);

    CHECK(stage.IsComplete(200));
}

TEST_CASE("Chained stages apply in order", "[stage]")
{
    EditStage         outer;
    IncrementStage    inner;
    RecordingConsumer recorder;
    outer.AddNext(&inner);
    inner.AddNext(&recorder);

    args::CmdDraw draw{ 1, 3, 1, 0, 0 };
    outer.Process_vkCmdDraw(ApiCallInfo{}, draw);

    // The outer stage sets 42 and the inner one adds 1. The reverse order would give 42.
    REQUIRE(recorder.draws.size() == 1);
    CHECK(recorder.draws[0].vertexCount == 43);
}

TEST_CASE("Chained stage completes when the consumer at the end does", "[stage]")
{
    VulkanConsumerStage outer;
    VulkanConsumerStage inner;
    FinishingConsumer   replay(200);
    outer.AddNext(&inner);
    inner.AddNext(&replay);

    CHECK_FALSE(outer.IsComplete(100));

    // The inner stage drops the finished consumer and reports complete,
    // so the outer stage drops the inner one.
    CHECK(outer.IsComplete(200));
}

TEST_CASE("Decoder hands each call's bytes to every stage", "[stage]")
{
    CallBytesProbe    first;
    CallBytesProbe    second;
    RecordingConsumer recorder;
    first.AddNext(&second);
    second.AddNext(&recorder);

    VulkanDecoder decoder;
    decoder.AddConsumer(&first);

    const auto bytes = EncodeCmdDraw(1, 3, 1, 0, 0);
    decoder.DecodeFunctionCall(format::ApiCall_vkCmdDraw, ApiCallInfo{}, bytes);

    for (const CallBytesProbe* stage : { &first, &second })
    {
        CHECK(stage->seen.call_id == format::ApiCall_vkCmdDraw);
        CHECK(stage->seen.parameter_buffer == bytes.data());
        CHECK(stage->seen.buffer_size == bytes.size());
    }

    // The same bytes decode to the call that reached the recorder.
    REQUIRE(recorder.draws.size() == 1);
    CHECK(recorder.draws[0].commandBuffer == 1);
    CHECK(recorder.draws[0].vertexCount == 3);
}

TEST_CASE("Decoder hands over the bytes before it picks a decode function", "[stage]")
{
    CallBytesProbe stage;
    VulkanDecoder  decoder;
    decoder.AddConsumer(&stage);

    CHECK(stage.Current().parameter_buffer == nullptr);
    CHECK(stage.Current().buffer_size == 0);

    // An unknown id falls through the generated switch to VulkanDecoderBase, like the hand-written calls.
    const uint8_t bytes[4] = {};
    decoder.DecodeFunctionCall(format::ApiCall_Unknown, ApiCallInfo{}, bytes);

    CHECK(stage.Current().buffer_size == sizeof(bytes));
}

TEST_CASE("Command buffer stage sends draws to OnDraw and other commands to OnCommand", "[stage]")
{
    HookLog log;

    args::CmdDraw                        draw{};
    args::CmdDrawIndexedIndirectCountKHR draw_count{};
    args::CmdDrawMeshTasksEXT            draw_mesh{};
    args::CmdCopyBuffer                  copy{};
    args::CmdDispatch                    dispatch{};
    args::CmdClearAttachments            clear{};
    args::CmdNextSubpass                 next_subpass{};
    args::CmdEndRenderPass               end{};

    log.Process_vkCmdDraw(ApiCallInfo{}, draw);
    log.Process_vkCmdDrawIndexedIndirectCountKHR(ApiCallInfo{}, draw_count);
    log.Process_vkCmdDrawMeshTasksEXT(ApiCallInfo{}, draw_mesh);
    log.Process_vkCmdCopyBuffer(ApiCallInfo{}, copy);
    log.Process_vkCmdDispatch(ApiCallInfo{}, dispatch);
    log.Process_vkCmdClearAttachments(ApiCallInfo{}, clear);
    log.Process_vkCmdNextSubpass(ApiCallInfo{}, next_subpass);
    log.Process_vkCmdEndRenderPass(ApiCallInfo{}, end);

    // vk.xml marks the last three as actions inside a render pass too, but none of them draws.
    CHECK(log.hooks ==
          std::vector<std::string>{
              "OnDraw", "OnDraw", "OnDraw", "OnCommand", "OnCommand", "OnCommand", "OnCommand", "OnCommand" });
}

TEST_CASE("Command buffer stage sends state commands to OnStateCommand", "[stage]")
{
    HookLog log;

    args::CmdBindPipeline                    bind{};
    args::CmdSetStencilReference             stencil_reference{};
    args::CmdBindResourceHeapEXT             resource_heap{};
    args::CmdBindInvocationMaskHUAWEI        invocation_mask{};
    args::CmdPushDescriptorSetWithTemplate   push_template{};
    args::CmdBeginDebugUtilsLabelEXT         label{};
    args::CmdBeginQuery                      query{};
    args::CmdSetRenderingAttachmentLocations attachment_locations{};
    args::CmdSetEvent                        event{};

    log.Process_vkCmdBindPipeline(ApiCallInfo{}, bind);
    log.Process_vkCmdSetStencilReference(ApiCallInfo{}, stencil_reference);
    log.Process_vkCmdBindResourceHeapEXT(ApiCallInfo{}, resource_heap);
    log.Process_vkCmdBindInvocationMaskHUAWEI(ApiCallInfo{}, invocation_mask);
    log.Process_vkCmdPushDescriptorSetWithTemplate(ApiCallInfo{}, push_template);
    log.Process_vkCmdBeginDebugUtilsLabelEXT(ApiCallInfo{}, label);
    log.Process_vkCmdBeginQuery(ApiCallInfo{}, query);
    log.Process_vkCmdSetRenderingAttachmentLocations(ApiCallInfo{}, attachment_locations);
    log.Process_vkCmdSetEvent(ApiCallInfo{}, event);

    // The invocation mask is valid only outside a render pass, and the template push is written by hand.
    // vk.xml marks the label and the query as state too, but the label is left out by name, the query also acts,
    // the attachment locations are valid only inside a render pass, and the event is synchronization.
    CHECK(log.hooks == std::vector<std::string>{ "OnStateCommand",
                                                 "OnStateCommand",
                                                 "OnStateCommand",
                                                 "OnStateCommand",
                                                 "OnStateCommand",
                                                 "OnCommand",
                                                 "OnCommand",
                                                 "OnCommand",
                                                 "OnCommand" });
}

TEST_CASE("Command buffer stage sends draws and state commands to OnCommand when their hooks are not overridden",
          "[stage]")
{
    CommandCounter counter;

    args::CmdDraw         draw{};
    args::CmdBindPipeline bind{};
    args::CmdDispatch     dispatch{};
    counter.Process_vkCmdDraw(ApiCallInfo{}, draw);
    counter.Process_vkCmdBindPipeline(ApiCallInfo{}, bind);
    counter.Process_vkCmdDispatch(ApiCallInfo{}, dispatch);

    CHECK(counter.commands == 3);
}

TEST_CASE("Command buffer stage forwards a draw to the command buffer that OnDraw picks", "[stage]")
{
    RedirectDrawStage stage;
    RecordingConsumer recorder;
    stage.AddNext(&recorder);

    args::CmdDraw draw{ 1, 3, 1, 0, 0 };
    stage.Process_vkCmdDraw(ApiCallInfo{}, draw);

    REQUIRE(recorder.draws.size() == 1);
    CHECK(recorder.draws[0].commandBuffer == 9);
}
