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

#include "decode/decode_allocator.h"
#include "decode/vulkan_address_replacer.h"
#include "format/format_util.h"
#include "generated/generated_vulkan_struct_decoders.h"

#include <cstring>
#include <memory>
#include <vector>

using namespace gfxrecon;

namespace
{
using BufferReferenceInfo     = util::SpirVParsingUtil::BufferReferenceInfo;
using BufferReferenceLocation = util::SpirVParsingUtil::BufferReferenceLocation;

struct RecordedPush
{
    VkPipelineLayout     layout;
    VkShaderStageFlags   stage_flags;
    uint32_t             offset;
    std::vector<uint8_t> data;
};
std::vector<RecordedPush> recorded_pushes;

VKAPI_ATTR void VKAPI_CALL RecordCmdPushConstants(VkCommandBuffer,
                                                  VkPipelineLayout   layout,
                                                  VkShaderStageFlags stage_flags,
                                                  uint32_t           offset,
                                                  uint32_t           size,
                                                  const void*        values)
{
    const auto* bytes = static_cast<const uint8_t*>(values);
    recorded_pushes.push_back({ layout, stage_flags, offset, { bytes, bytes + size } });
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL NullGetDeviceProcAddr(VkDevice, const char*)
{
    return nullptr;
}

VkDeviceAddress ReadAddress(const std::vector<uint8_t>& data, size_t offset)
{
    VkDeviceAddress address = 0;
    REQUIRE(offset + sizeof(address) <= data.size());
    memcpy(&address, data.data() + offset, sizeof(address));
    return address;
}

const auto kGraphicsLayout = format::FromHandleId<VkPipelineLayout>(0x100);
const auto kComputeLayout  = format::FromHandleId<VkPipelineLayout>(0x101);

constexpr format::HandleId kGraphicsPipeline = 10;
constexpr format::HandleId kComputePipeline  = 11;

// the replay-address of the first buffer lies in the captured range of the second
constexpr VkDeviceAddress kCaptureAddress = 0x10000;
constexpr VkDeviceAddress kReplayAddress  = 0x20000;
constexpr VkDeviceSize    kBufferSize     = 0x1000;

class PushConstantFixture
{
  public:
    PushConstantFixture() : tracker_(objects_)
    {
        recorded_pushes.clear();
        device_table_.CmdPushConstants  = RecordCmdPushConstants;
        device_table_.GetDeviceProcAddr = NullGetDeviceProcAddr;
        device_info_.handle             = format::FromHandleId<VkDevice>(0x1);
        device_info_.capture_id         = 1;
        device_info_.parent_id          = 2;
        command_buffer_.handle          = format::FromHandleId<VkCommandBuffer>(0x3);
        decode::VulkanPhysicalDeviceInfo physical_device;
        physical_device.handle     = format::FromHandleId<VkPhysicalDevice>(0x2);
        physical_device.capture_id = 2;
        objects_.AddVkPhysicalDeviceInfo(std::move(physical_device));

        AddBuffer(20, kCaptureAddress, kReplayAddress);
        AddBuffer(21, kReplayAddress, 0x30000);

        replacer_ = std::make_unique<decode::VulkanAddressReplacer>(
            &device_info_, graphics::VulkanInjectedDeviceCalls(&device_table_), &instance_table_, objects_);
    }

  protected:
    void AddBuffer(format::HandleId id, VkDeviceAddress capture_address, VkDeviceAddress replay_address)
    {
        decode::VulkanBufferInfo buffer;
        buffer.handle          = format::FromHandleId<VkBuffer>(id);
        buffer.capture_id      = id;
        buffer.size            = kBufferSize;
        buffer.capture_address = capture_address;
        buffer.replay_address  = replay_address;
        objects_.AddVkBufferInfo(std::move(buffer));
        tracker_.TrackBuffer(objects_.GetVkBufferInfo(id));
    }

    //! a pipeline using provided buffer-references
    void AddPipeline(format::HandleId id, const BufferReferenceInfo& reference)
    {
        decode::VulkanPipelineInfo pipeline;
        pipeline.handle     = format::FromHandleId<VkPipeline>(id);
        pipeline.capture_id = id;
        pipeline.buffer_reference_infos.insert(reference);
        objects_.AddVkPipelineInfo(std::move(pipeline));
    }

    //! a pipeline reading an address from push-constants at 'offset'
    void AddPipeline(format::HandleId id, uint32_t offset)
    {
        BufferReferenceInfo reference;
        reference.source        = BufferReferenceLocation::PUSH_CONSTANT_BLOCK;
        reference.buffer_offset = offset;
        AddPipeline(id, reference);
    }

    void Bind(VkPipelineBindPoint bind_point, format::HandleId id)
    {
        command_buffer_.bound_pipelines[bind_point] = id;
        replacer_->ProcessCmdBindPipeline(&command_buffer_, bind_point, tracker_);
    }

    //! same steps as OverrideCmdPushConstants, returns the data passed on to the driver
    std::vector<uint8_t>
    Push(VkPipelineLayout layout, VkShaderStageFlags stage_flags, uint32_t offset, std::vector<uint8_t> data)
    {
        const auto size = static_cast<uint32_t>(data.size());
        command_buffer_.push_constants.Push({ layout, stage_flags, offset, size }, data.data());
        replacer_->ProcessCmdPushConstants(&command_buffer_, offset, size, data.data(), tracker_);
        memcpy(command_buffer_.push_constants.replay_data.data() + offset, data.data(), size);
        return data;
    }

    //! all locations that would be replaced before submitting the command-buffer
    std::vector<VkDeviceAddress> SubmitLocations()
    {
        constexpr format::HandleId id  = 30;
        constexpr uint32_t attributes  = format::PointerAttributes::kIsArray | format::PointerAttributes::kHasData;
        constexpr uint64_t num_handles = 1;

        auto command_buffer       = command_buffer_;
        command_buffer.capture_id = id;
        objects_.AddVkCommandBufferInfo(std::move(command_buffer));

        // an encoded array with one handle
        std::vector<uint8_t> encoded(sizeof(attributes) + sizeof(num_handles) + sizeof(id));
        memcpy(encoded.data(), &attributes, sizeof(attributes));
        memcpy(encoded.data() + sizeof(attributes), &num_handles, sizeof(num_handles));
        memcpy(encoded.data() + sizeof(attributes) + sizeof(num_handles), &id, sizeof(id));

        decode::DecoderAllocGuard<true> guard;
        decode::Decoded_VkSubmitInfo    submit_info;
        submit_info.pCommandBuffers.Decode(encoded.data(), encoded.size());
        return replacer_->ResolveBufferAddresses(submit_info, tracker_).first;
    }

    static std::vector<uint8_t> DataWithAddress(size_t size, size_t offset, VkDeviceAddress address)
    {
        std::vector<uint8_t> data(size, 0xab);
        memcpy(data.data() + offset, &address, sizeof(address));
        return data;
    }

    graphics::VulkanDeviceTable                    device_table_;
    graphics::VulkanInstanceTable                  instance_table_;
    decode::CommonObjectInfoTable                  objects_;
    decode::VulkanDeviceAddressTracker             tracker_;
    decode::VulkanDeviceInfo                       device_info_;
    decode::VulkanCommandBufferInfo                command_buffer_;
    std::unique_ptr<decode::VulkanAddressReplacer> replacer_;
};
} // namespace

TEST_CASE_METHOD(PushConstantFixture,
                 "A shorter push keeps the push-constants behind it",
                 "[address_replacer][push_constants]")
{
    AddPipeline(kGraphicsPipeline, 8);

    Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, DataWithAddress(16, 8, kCaptureAddress + 4));
    Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, { 1, 2, 3, 4 });
    Bind(VK_PIPELINE_BIND_POINT_GRAPHICS, kGraphicsPipeline);

    REQUIRE(recorded_pushes.size() == 2);
    REQUIRE(ReadAddress(recorded_pushes[0].data, 8) == kReplayAddress + 4);
    REQUIRE(recorded_pushes[1].data == std::vector<uint8_t>{ 1, 2, 3, 4 });
}

TEST_CASE_METHOD(PushConstantFixture,
                 "Push-constant ranges are re-issued with their own layout and stages",
                 "[address_replacer][push_constants]")
{
    AddPipeline(kGraphicsPipeline, 0);

    Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, DataWithAddress(8, 0, kCaptureAddress));
    Push(kComputeLayout, VK_SHADER_STAGE_COMPUTE_BIT, 32, { 5, 6, 7, 8 });
    Bind(VK_PIPELINE_BIND_POINT_GRAPHICS, kGraphicsPipeline);

    REQUIRE(recorded_pushes.size() == 2);
    REQUIRE(recorded_pushes[0].layout == kGraphicsLayout);
    REQUIRE(recorded_pushes[0].stage_flags == VK_SHADER_STAGE_VERTEX_BIT);
    REQUIRE(recorded_pushes[0].offset == 0);
    REQUIRE(ReadAddress(recorded_pushes[0].data, 0) == kReplayAddress);
    REQUIRE(recorded_pushes[1].layout == kComputeLayout);
    REQUIRE(recorded_pushes[1].stage_flags == VK_SHADER_STAGE_COMPUTE_BIT);
    REQUIRE(recorded_pushes[1].offset == 32);
    REQUIRE(recorded_pushes[1].data == std::vector<uint8_t>{ 5, 6, 7, 8 });
}

TEST_CASE_METHOD(PushConstantFixture,
                 "Addresses in push-constants are mapped only once",
                 "[address_replacer][push_constants]")
{
    AddPipeline(kGraphicsPipeline, 0);
    AddPipeline(kComputePipeline, 0);
    Bind(VK_PIPELINE_BIND_POINT_GRAPHICS, kGraphicsPipeline);

    SECTION("with two pipelines bound")
    {
        Bind(VK_PIPELINE_BIND_POINT_COMPUTE, kComputePipeline);
        const auto data = Push(kGraphicsLayout, VK_SHADER_STAGE_ALL, 0, DataWithAddress(8, 0, kCaptureAddress));
        REQUIRE(ReadAddress(data, 0) == kReplayAddress);
    }

    SECTION("with a pipeline bound after the push")
    {
        const auto data = Push(kGraphicsLayout, VK_SHADER_STAGE_ALL, 0, DataWithAddress(8, 0, kCaptureAddress));
        REQUIRE(ReadAddress(data, 0) == kReplayAddress);
        Bind(VK_PIPELINE_BIND_POINT_COMPUTE, kComputePipeline);
        REQUIRE(recorded_pushes.empty());
    }
}

TEST_CASE_METHOD(PushConstantFixture,
                 "All elements of an address array in push-constants are mapped",
                 "[address_replacer][push_constants]")
{
    BufferReferenceInfo reference;
    reference.source        = BufferReferenceLocation::PUSH_CONSTANT_BLOCK;
    reference.buffer_offset = 8;
    reference.array_stride  = 16;
    AddPipeline(kGraphicsPipeline, reference);
    Bind(VK_PIPELINE_BIND_POINT_GRAPHICS, kGraphicsPipeline);

    // elements at 8, 24, 40 and an address between them that is not part of the array
    auto                  values  = DataWithAddress(48, 8, kCaptureAddress);
    const VkDeviceAddress address = kCaptureAddress;
    memcpy(values.data() + 16, &address, sizeof(address));
    memcpy(values.data() + 24, &address, sizeof(address));
    memcpy(values.data() + 40, &address, sizeof(address));

    const auto data = Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, values);
    REQUIRE(ReadAddress(data, 8) == kReplayAddress);
    REQUIRE(ReadAddress(data, 16) == kCaptureAddress);
    REQUIRE(ReadAddress(data, 24) == kReplayAddress);
    REQUIRE(ReadAddress(data, 40) == kReplayAddress);

    // a push starting inside the array
    const auto partial = Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 20, DataWithAddress(16, 4, kCaptureAddress));
    REQUIRE(ReadAddress(partial, 4) == kReplayAddress);
}

TEST_CASE_METHOD(PushConstantFixture,
                 "Addresses in buffers referenced by push-constants are collected",
                 "[address_replacer][push_constants]")
{
    BufferReferenceInfo reference;
    reference.source        = BufferReferenceLocation::PUSH_CONSTANT_BLOCK;
    reference.buffer_offset = 8;
    reference.chain         = true;
    reference.chain_offset  = 16;

    // inside a rendering-scope addresses are replaced before submit
    command_buffer_.in_rendering_scope = true;
    const auto values                  = DataWithAddress(16, 8, kCaptureAddress + kBufferSize - 100);
    const auto root                    = kReplayAddress + kBufferSize - 100;

    SECTION("a single address")
    {
        AddPipeline(kGraphicsPipeline, reference);
        Bind(VK_PIPELINE_BIND_POINT_GRAPHICS, kGraphicsPipeline);
        Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, values);
        REQUIRE(SubmitLocations() == std::vector<VkDeviceAddress>{ root + 16 });
    }

    SECTION("an array, up to the end of the buffer")
    {
        reference.chain_stride = 32;
        AddPipeline(kGraphicsPipeline, reference);
        Bind(VK_PIPELINE_BIND_POINT_GRAPHICS, kGraphicsPipeline);
        Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, values);
        REQUIRE(SubmitLocations() == std::vector<VkDeviceAddress>{ root + 16, root + 48, root + 80 });

        // repeated pushes don't add anything
        Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, values);
        REQUIRE(command_buffer_.addresses_to_replace.size() == 1);
    }

    SECTION("overlapping arrays, every location once")
    {
        reference.chain_stride = 32;
        AddPipeline(kGraphicsPipeline, reference);
        Bind(VK_PIPELINE_BIND_POINT_GRAPHICS, kGraphicsPipeline);
        Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, values);

        // one element further, and in between
        Push(kGraphicsLayout,
             VK_SHADER_STAGE_VERTEX_BIT,
             0,
             DataWithAddress(16, 8, kCaptureAddress + kBufferSize - 100 + 32));
        Push(kGraphicsLayout,
             VK_SHADER_STAGE_VERTEX_BIT,
             0,
             DataWithAddress(16, 8, kCaptureAddress + kBufferSize - 100 + 8));
        REQUIRE(SubmitLocations() ==
                std::vector<VkDeviceAddress>{ root + 16, root + 24, root + 48, root + 56, root + 80, root + 88 });
    }

    SECTION("with a pipeline bound after the push")
    {
        AddPipeline(kGraphicsPipeline, reference);
        Push(kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, values);
        REQUIRE(command_buffer_.addresses_to_replace.empty());
        Bind(VK_PIPELINE_BIND_POINT_GRAPHICS, kGraphicsPipeline);
        REQUIRE(SubmitLocations() == std::vector<VkDeviceAddress>{ root + 16 });
    }
}

TEST_CASE("PushConstantState drops ranges that are fully overwritten", "[push_constants]")
{
    const std::vector<uint8_t> data(16, 1);

    decode::PushConstantState state;
    state.Push({ kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 4, 8 }, data.data());
    state.Push({ kGraphicsLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, 16 }, data.data());
    REQUIRE(state.ranges.size() == 1);

    // other stages still need the previous range
    state.Push({ kGraphicsLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, 16 }, data.data());
    REQUIRE(state.ranges.size() == 2);
}
