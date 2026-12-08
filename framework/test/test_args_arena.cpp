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

#include <catch2/catch.hpp>

#include "decode/api_decoder.h"
#include "encode/parameter_buffer.h"
#include "encode/parameter_encoder.h"
#include "encode/struct_pointer_encoder.h"
#include "format/api_call_id.h"
#include "generated/generated_vulkan_consumer.h"
#include "generated/generated_vulkan_decoder.h"
#include "generated/generated_vulkan_struct_encoders.h"

#include "vulkan/vulkan.h"

namespace
{

// Copies what the decoder handed it, so the test can check the values after the call.
class RenderingRecorder : public gfxrecon::decode::VulkanConsumer
{
  public:
    void Process_vkCmdBeginRendering(const gfxrecon::decode::ApiCallInfo&       call_info,
                                     gfxrecon::decode::args::CmdBeginRendering& args) override
    {
        command_buffer   = args.commandBuffer;
        rendering_info   = *args.pRenderingInfo.GetPointer();
        color_attachment = rendering_info.pColorAttachments[0];
    }

    gfxrecon::format::HandleId command_buffer{ gfxrecon::format::kNullHandleId };
    VkRenderingInfo            rendering_info{};
    VkRenderingAttachmentInfo  color_attachment{};
};

} // namespace

TEST_CASE("A Vulkan call decodes with no block open", "[args_arena]")
{
    using namespace gfxrecon;

    VkRenderingAttachmentInfo color_attachment{ VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    color_attachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    color_attachment.loadOp      = VK_ATTACHMENT_LOAD_OP_CLEAR;
    color_attachment.storeOp     = VK_ATTACHMENT_STORE_OP_STORE;

    VkRenderingInfo rendering_info{ VK_STRUCTURE_TYPE_RENDERING_INFO };
    rendering_info.renderArea           = { { 0, 0 }, { 64, 32 } };
    rendering_info.layerCount           = 1;
    rendering_info.colorAttachmentCount = 1;
    rendering_info.pColorAttachments    = &color_attachment;

    encode::ParameterBuffer  buffer;
    encode::ParameterEncoder encoder(&buffer);
    encoder.EncodeHandleIdValue(42);
    encode::EncodeStructPtr(&encoder, &rendering_info);

    RenderingRecorder     recorder;
    decode::VulkanDecoder decoder;
    decoder.AddConsumer(&recorder);

    // The args own the memory of their wrappers, so the decoder needs no DecodeAllocator::Begin.
    decode::ApiCallInfo call_info{};
    decoder.DecodeFunctionCall(
        format::ApiCallId::ApiCall_vkCmdBeginRendering, call_info, buffer.GetData(), buffer.GetDataSize());

    REQUIRE(recorder.command_buffer == 42);
    REQUIRE(recorder.rendering_info.renderArea.extent.width == 64);
    REQUIRE(recorder.rendering_info.renderArea.extent.height == 32);
    REQUIRE(recorder.rendering_info.layerCount == 1);
    REQUIRE(recorder.rendering_info.colorAttachmentCount == 1);
    REQUIRE(recorder.color_attachment.loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR);
    REQUIRE(recorder.color_attachment.storeOp == VK_ATTACHMENT_STORE_OP_STORE);
}
