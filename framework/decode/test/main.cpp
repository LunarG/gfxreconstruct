///////////////////////////////////////////////////////////////////////////////
// Copyright(c) 2019 Advanced Micro Devices, Inc.All rights reserved
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the "Software"),
// to deal in the Software without restriction, including without limitation
// the rights to use, copy, modify, merge, publish, distribute, sublicense,
// and/or sell copies of the Software, and to permit persons to whom the
// Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
// DEALINGS IN THE SOFTWARE.
//
/// \author AMD Developer Tools Team
/// \description gfxrecon_decode test main entry point
///////////////////////////////////////////////////////////////////////////////

#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>

#include "decode/referenced_resource_table.h"
#include "decode/screenshot_controller.h"
#include "decode/vulkan_screenshot_handler.h"
#include "decode/vulkan_handle_mapping_util.h"
#include "decode/vulkan_object_info.h"
#include "decode/vulkan_submit_info_helper.h"
#include "decode/common_object_info_table.h"
#include "format/format.h"
#include "format/format_util.h"
#include "graphics/vulkan_submit_info_util.h"
#include "graphics/vulkan_struct_get_pnext.h"

#include "decode/block_parser.h"
#include "decode/decode_allocator.h"
#include "decode/vulkan_pnext_node.h"

#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)
// Defined in the generated pNext decoder, which has no header.
size_t DecodePNextStruct(const uint8_t* buffer, size_t buffer_size, PNextNode** pNext);
GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

const VkBuffer                   kBufferHandles[] = { gfxrecon::format::FromHandleId<VkBuffer>(0xabcd),
                                                      gfxrecon::format::FromHandleId<VkBuffer>(0xbcda),
                                                      gfxrecon::format::FromHandleId<VkBuffer>(0xcdab),
                                                      gfxrecon::format::FromHandleId<VkBuffer>(0xdabc) };
const gfxrecon::format::HandleId kBufferIds[]     = { 12, 24, 48, 96 };
const gfxrecon::format::HandleId kDeviceId        = 6;

TEST_CASE("handle IDs need to be mapped to valid handles", "[wrapper]")
{
    gfxrecon::util::Log::Init(gfxrecon::util::LoggingSeverity::kError);

    gfxrecon::decode::CommonObjectInfoTable info_table;

    // Basic add.
    gfxrecon::decode::handle_mapping::AddHandle<gfxrecon::decode::VulkanBufferInfo>(
        kDeviceId,
        kBufferIds[0],
        kBufferHandles[0],
        &info_table,
        &gfxrecon::decode::CommonObjectInfoTable::AddVkBufferInfo);

    SECTION("Add a total of four entries to the object table")
    {
        // Basic array add.
        gfxrecon::decode::handle_mapping::AddHandleArray<gfxrecon::decode::VulkanBufferInfo>(
            kDeviceId,
            &kBufferIds[1],
            1,
            &kBufferHandles[1],
            1,
            &info_table,
            &gfxrecon::decode::CommonObjectInfoTable::AddVkBufferInfo);

        // Array add with info and different ID/handle counts.
        gfxrecon::decode::handle_mapping::AddHandleArray<gfxrecon::decode::VulkanBufferInfo>(
            kDeviceId,
            &kBufferIds[2],
            1,
            &kBufferHandles[2],
            2,
            std::vector<gfxrecon::decode::VulkanBufferInfo>(1),
            &info_table,
            &gfxrecon::decode::CommonObjectInfoTable::AddVkBufferInfo);

        // Add with info.
        gfxrecon::decode::handle_mapping::AddHandle<gfxrecon::decode::VulkanBufferInfo>(
            kDeviceId,
            kBufferIds[3],
            kBufferHandles[3],
            gfxrecon::decode::VulkanBufferInfo{},
            &info_table,
            &gfxrecon::decode::CommonObjectInfoTable::AddVkBufferInfo);

        std::vector<const gfxrecon::decode::VulkanBufferInfo*> buffers;
        info_table.VisitVkBufferInfo(
            [&buffers](const gfxrecon::decode::VulkanBufferInfo* info) { buffers.push_back(info); });

        REQUIRE(buffers.size() == 4);
    }

    SECTION("Add a duplicate entry to the object table, which is ignored")
    {
        gfxrecon::decode::handle_mapping::AddHandle<gfxrecon::decode::VulkanBufferInfo>(
            kDeviceId,
            kBufferIds[0],
            kBufferHandles[0],
            &info_table,
            &gfxrecon::decode::CommonObjectInfoTable::AddVkBufferInfo);

        std::vector<const gfxrecon::decode::VulkanBufferInfo*> buffers;
        info_table.VisitVkBufferInfo(
            [&buffers](const gfxrecon::decode::VulkanBufferInfo* info) { buffers.push_back(info); });

        REQUIRE(buffers.size() == 1);
    }

    SECTION("Remove an entry from the object table")
    {
        gfxrecon::decode::handle_mapping::RemoveHandle(
            kBufferIds[0], &info_table, &gfxrecon::decode::CommonObjectInfoTable::RemoveVkBufferInfo);

        std::vector<const gfxrecon::decode::VulkanBufferInfo*> buffers;
        info_table.VisitVkBufferInfo(
            [&buffers](const gfxrecon::decode::VulkanBufferInfo* info) { buffers.push_back(info); });

        REQUIRE(buffers.size() == 0);
    }

    SECTION("Buffer ID 12 maps to a valid buffer handle")
    {
        auto buffer = gfxrecon::decode::handle_mapping::MapHandle<gfxrecon::decode::VulkanBufferInfo>(
            kBufferIds[0], info_table, &gfxrecon::decode::CommonObjectInfoTable::GetVkBufferInfo);

        REQUIRE(buffer == kBufferHandles[0]);
    }

    SECTION("Invalid buffer ID 99 does not map to a valid buffer handle")
    {
        auto buffer = gfxrecon::decode::handle_mapping::MapHandle<gfxrecon::decode::VulkanBufferInfo>(
            99, info_table, &gfxrecon::decode::CommonObjectInfoTable::GetVkBufferInfo);

        REQUIRE(buffer == VK_NULL_HANDLE);
    }

    SECTION("An integer ID with value 12 and type VK_OBJECT_TYPE_BUFFER maps to a valid buffer handle represented as "
            "an integer")
    {
        auto object = gfxrecon::decode::handle_mapping::MapHandle(kBufferIds[0], VK_OBJECT_TYPE_BUFFER, info_table);

        REQUIRE(object == gfxrecon::format::ToHandleId(kBufferHandles[0]));
    }

    gfxrecon::util::Log::Release();
}

TEST_CASE("BlockParser basic usage", "[wrapper]")
{
    bool err_triggered = false;
    auto err_handler   = [&err_triggered](gfxrecon::decode::BlockIOError, const char*) { err_triggered = true; };

    gfxrecon::decode::BlockParser block_parser(err_handler, nullptr);

    // this should trigger some error
    block_parser.HandleBlockReadError(gfxrecon::decode::BlockIOError::kErrorReadingBlockData, "fatal fake error");
    REQUIRE(err_triggered);
}

TEST_CASE("Test a roundtrip between SubmitInfo2Translator and SubmitInfoTranslator", "[]")
{
    const VkSemaphore     wait_semaphores[2]   = { gfxrecon::format::FromHandleId<VkSemaphore>(0x11),
                                                   gfxrecon::format::FromHandleId<VkSemaphore>(0x12) };
    const VkSemaphore     signal_semaphores[1] = { gfxrecon::format::FromHandleId<VkSemaphore>(0x21) };
    const VkCommandBuffer command_buffers[1]   = { gfxrecon::format::FromHandleId<VkCommandBuffer>(0x31) };

    const VkPipelineStageFlags wait_stages[2] = { VK_PIPELINE_STAGE_VERTEX_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT };

    // Values carried by the three pNext structures that must be translated into VkSubmitInfo2 fields and removed from
    // the chain.
    const uint64_t wait_values[2]           = { 7, 8 };
    const uint64_t signal_values[1]         = { 42 };
    const uint32_t wait_device_indices[2]   = { 1, 0 };
    const uint32_t signal_device_indices[1] = { 1 };
    const uint32_t command_buffer_masks[1]  = { 0x2 };

    const VkDeviceGroupSubmitInfo device_group{ VK_STRUCTURE_TYPE_DEVICE_GROUP_SUBMIT_INFO,
                                                nullptr,
                                                2,
                                                wait_device_indices,
                                                1,
                                                command_buffer_masks,
                                                1,
                                                signal_device_indices };
    const VkProtectedSubmitInfo   protected_info{ VK_STRUCTURE_TYPE_PROTECTED_SUBMIT_INFO, &device_group, VK_TRUE };
    const VkTimelineSemaphoreSubmitInfo timeline{
        VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO, &protected_info, 2, wait_values, 1, signal_values
    };

    const VkSubmitInfo submit_info{ VK_STRUCTURE_TYPE_SUBMIT_INFO,
                                    &timeline,
                                    2,
                                    wait_semaphores,
                                    wait_stages,
                                    1,
                                    command_buffers,
                                    1,
                                    signal_semaphores };

    const std::vector<VkSubmitInfo>                 infos_v1{ submit_info };
    const gfxrecon::graphics::SubmitInfo2Translator v1_to_v2_translator(infos_v1);
    const auto&                                     infos_v2 = v1_to_v2_translator.GetSubmitInfos2();

    REQUIRE(infos_v1.size() == infos_v2.size());

    const VkSubmitInfo2& submit_info2 = infos_v2[0];
    REQUIRE(submit_info2.sType == VK_STRUCTURE_TYPE_SUBMIT_INFO_2);

    // Verify protected submission flag
    REQUIRE((submit_info2.flags & VK_SUBMIT_PROTECTED_BIT) != 0);

    // Verify Wait semaphores
    REQUIRE(submit_info2.waitSemaphoreInfoCount == 2);
    REQUIRE(submit_info2.pWaitSemaphoreInfos[0].semaphore == wait_semaphores[0]);
    REQUIRE(submit_info2.pWaitSemaphoreInfos[0].stageMask == static_cast<VkPipelineStageFlags2>(wait_stages[0]));
    REQUIRE(submit_info2.pWaitSemaphoreInfos[0].value == wait_values[0]);
    REQUIRE(submit_info2.pWaitSemaphoreInfos[0].deviceIndex == wait_device_indices[0]);
    REQUIRE(submit_info2.pWaitSemaphoreInfos[1].semaphore == wait_semaphores[1]);
    REQUIRE(submit_info2.pWaitSemaphoreInfos[1].stageMask == static_cast<VkPipelineStageFlags2>(wait_stages[1]));
    REQUIRE(submit_info2.pWaitSemaphoreInfos[1].value == wait_values[1]);
    REQUIRE(submit_info2.pWaitSemaphoreInfos[1].deviceIndex == wait_device_indices[1]);

    // Verify command buffers
    REQUIRE(submit_info2.commandBufferInfoCount == 1);
    REQUIRE(submit_info2.pCommandBufferInfos[0].commandBuffer == command_buffers[0]);
    REQUIRE(submit_info2.pCommandBufferInfos[0].deviceMask == command_buffer_masks[0]);

    // Signal semaphores signal at ALL_COMMANDS and carry the timeline value and device index.
    REQUIRE(submit_info2.signalSemaphoreInfoCount == 1);
    REQUIRE(submit_info2.pSignalSemaphoreInfos[0].semaphore == signal_semaphores[0]);
    REQUIRE(submit_info2.pSignalSemaphoreInfos[0].stageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    REQUIRE(submit_info2.pSignalSemaphoreInfos[0].value == signal_values[0]);
    REQUIRE(submit_info2.pSignalSemaphoreInfos[0].deviceIndex == signal_device_indices[0]);

    // All three translated structures must be stripped from the VkSubmitInfo2 pNext-chain.
    REQUIRE(gfxrecon::graphics::vulkan_struct_get_pnext<VkTimelineSemaphoreSubmitInfo>(&submit_info2) == nullptr);
    REQUIRE(gfxrecon::graphics::vulkan_struct_get_pnext<VkProtectedSubmitInfo>(&submit_info2) == nullptr);
    REQUIRE(gfxrecon::graphics::vulkan_struct_get_pnext<VkDeviceGroupSubmitInfo>(&submit_info2) == nullptr);

    // Round-trip: narrow the VkSubmitInfo2 back into a VkSubmitInfo. The result must be equivalent to the original
    // VkSubmitInfo, with the timeline/device-group/protected information reconstructed into pNext structures.
    const gfxrecon::graphics::SubmitInfoTranslator v2_to_v1_translator(infos_v2);
    const auto&                                    infos_v1_roundtrip = v2_to_v1_translator.GetSubmitInfos();

    REQUIRE(infos_v1_roundtrip.size() == infos_v2.size());

    const VkSubmitInfo& r = infos_v1_roundtrip[0];
    REQUIRE(r.sType == VK_STRUCTURE_TYPE_SUBMIT_INFO);

    // Verify wait semaphores
    REQUIRE(r.waitSemaphoreCount == submit_info.waitSemaphoreCount);
    for (uint32_t i = 0; i < submit_info.waitSemaphoreCount; ++i)
    {
        REQUIRE(r.pWaitSemaphores[i] == submit_info.pWaitSemaphores[i]);
        REQUIRE(r.pWaitDstStageMask[i] == submit_info.pWaitDstStageMask[i]);
    }

    REQUIRE(r.commandBufferCount == submit_info.commandBufferCount);
    for (uint32_t i = 0; i < submit_info.commandBufferCount; ++i)
    {
        REQUIRE(r.pCommandBuffers[i] == submit_info.pCommandBuffers[i]);
    }

    REQUIRE(r.signalSemaphoreCount == submit_info.signalSemaphoreCount);
    for (uint32_t i = 0; i < submit_info.signalSemaphoreCount; ++i)
    {
        REQUIRE(r.pSignalSemaphores[i] == submit_info.pSignalSemaphores[i]);
    }

    // Verify that the protected flag has turned into a VkProtectedSubmitInfo.
    const auto* r_protected = gfxrecon::graphics::vulkan_struct_get_pnext<VkProtectedSubmitInfo>(&r);
    REQUIRE(r_protected != nullptr);
    REQUIRE(r_protected->protectedSubmit == protected_info.protectedSubmit);

    // Verify that the timeline values have turned into a VkTimelineSemaphoreSubmitInfo.
    const auto* r_timeline = gfxrecon::graphics::vulkan_struct_get_pnext<VkTimelineSemaphoreSubmitInfo>(&r);
    REQUIRE(r_timeline != nullptr);
    REQUIRE(r_timeline->waitSemaphoreValueCount == submit_info.waitSemaphoreCount);
    for (uint32_t i = 0; i < submit_info.waitSemaphoreCount; ++i)
    {
        REQUIRE(r_timeline->pWaitSemaphoreValues[i] == wait_values[i]);
    }
    REQUIRE(r_timeline->signalSemaphoreValueCount == submit_info.signalSemaphoreCount);
    for (uint32_t i = 0; i < submit_info.signalSemaphoreCount; ++i)
    {
        REQUIRE(r_timeline->pSignalSemaphoreValues[i] == signal_values[i]);
    }

    // Verify that the device-group indices/masks have turned into a VkDeviceGroupSubmitInfo.
    const auto* r_device_group = gfxrecon::graphics::vulkan_struct_get_pnext<VkDeviceGroupSubmitInfo>(&r);
    REQUIRE(r_device_group != nullptr);
    REQUIRE(r_device_group->waitSemaphoreCount == submit_info.waitSemaphoreCount);
    for (uint32_t i = 0; i < submit_info.waitSemaphoreCount; ++i)
    {
        REQUIRE(r_device_group->pWaitSemaphoreDeviceIndices[i] == wait_device_indices[i]);
    }
    REQUIRE(r_device_group->commandBufferCount == submit_info.commandBufferCount);
    for (uint32_t i = 0; i < submit_info.commandBufferCount; ++i)
    {
        REQUIRE(r_device_group->pCommandBufferDeviceMasks[i] == command_buffer_masks[i]);
    }
    REQUIRE(r_device_group->signalSemaphoreCount == submit_info.signalSemaphoreCount);
    for (uint32_t i = 0; i < submit_info.signalSemaphoreCount; ++i)
    {
        REQUIRE(r_device_group->pSignalSemaphoreDeviceIndices[i] == signal_device_indices[i]);
    }
}

TEST_CASE("FilterSemaphores omits the filtered semaphores", "[semaphore]")
{
    using gfxrecon::format::FromHandleId;

    constexpr uint32_t kSubmitCount = 2;
    constexpr uint32_t kWaitCount   = 4;
    constexpr uint32_t kSignalCount = 3;

    const VkSemaphore kept_waits[4]      = { FromHandleId<VkSemaphore>(0x11),
                                             FromHandleId<VkSemaphore>(0x12),
                                             FromHandleId<VkSemaphore>(0x13),
                                             FromHandleId<VkSemaphore>(0x14) };
    const VkSemaphore removed_waits[2]   = { FromHandleId<VkSemaphore>(0x21), FromHandleId<VkSemaphore>(0x22) };
    const VkSemaphore kept_signals[3]    = { FromHandleId<VkSemaphore>(0x31),
                                             FromHandleId<VkSemaphore>(0x32),
                                             FromHandleId<VkSemaphore>(0x33) };
    const VkSemaphore removed_signals[2] = { FromHandleId<VkSemaphore>(0x41), FromHandleId<VkSemaphore>(0x42) };

    // Semaphores and wait stages to submit. Kept and removed semaphores are interleaved so the kept ones have to move,
    // and each wait in a submit has its own stage.
    const VkSemaphore entry_waits[kSubmitCount][kWaitCount] = {
        { kept_waits[0], removed_waits[0], kept_waits[1], removed_waits[1] },
        { removed_waits[1], kept_waits[2], removed_waits[0], kept_waits[3] }
    };
    const VkPipelineStageFlags entry_wait_stages[kSubmitCount][kWaitCount] = {
        { VK_PIPELINE_STAGE_VERTEX_SHADER_BIT,
          VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
          VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
          VK_PIPELINE_STAGE_TRANSFER_BIT },
        { VK_PIPELINE_STAGE_TRANSFER_BIT,
          VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
          VK_PIPELINE_STAGE_VERTEX_SHADER_BIT,
          VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT }
    };
    const VkSemaphore entry_signals[kSubmitCount][kSignalCount] = {
        { removed_signals[0], kept_signals[0], removed_signals[1] },
        { kept_signals[1], removed_signals[1], kept_signals[2] }
    };

    std::unordered_map<uint32_t, gfxrecon::decode::SemaphoreFilter> filters;
    for (uint32_t i = 0; i < kSubmitCount; ++i)
    {
        filters[i].waits   = { removed_waits[0], removed_waits[1] };
        filters[i].signals = { removed_signals[0], removed_signals[1] };
    }

    // Semaphores and wait stages expected to still be in each modified submit after filtering.
    const std::vector<VkSemaphore>          expected_waits[kSubmitCount]       = { { kept_waits[0], kept_waits[1] },
                                                                                   { kept_waits[2], kept_waits[3] } };
    const std::vector<VkPipelineStageFlags> expected_wait_stages[kSubmitCount] = {
        { VK_PIPELINE_STAGE_VERTEX_SHADER_BIT, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT },
        { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT }
    };
    const std::vector<VkSemaphore> expected_signals[kSubmitCount] = { { kept_signals[0] },
                                                                      { kept_signals[1], kept_signals[2] } };

    const auto to_vector = [](const auto* values, uint32_t count) { return std::vector(values, values + count); };

    SECTION("VkSubmitInfo")
    {
        std::vector<VkSubmitInfo> submit_infos(kSubmitCount);
        for (uint32_t i = 0; i < kSubmitCount; ++i)
        {
            submit_infos[i].sType                = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            submit_infos[i].waitSemaphoreCount   = kWaitCount;
            submit_infos[i].pWaitSemaphores      = entry_waits[i];
            submit_infos[i].pWaitDstStageMask    = entry_wait_stages[i];
            submit_infos[i].signalSemaphoreCount = kSignalCount;
            submit_infos[i].pSignalSemaphores    = entry_signals[i];
        }

        std::vector<std::unique_ptr<gfxrecon::decode::VulkanSubmitInfoHelper>> helpers;
        gfxrecon::decode::FilterSemaphores(submit_infos, filters, helpers);

        for (uint32_t i = 0; i < kSubmitCount; ++i)
        {
            const VkSubmitInfo& info = submit_infos[i];
            REQUIRE(to_vector(info.pWaitSemaphores, info.waitSemaphoreCount) == expected_waits[i]);
            // pWaitDstStageMask has one entry per wait semaphore, so it shares waitSemaphoreCount.
            REQUIRE(to_vector(info.pWaitDstStageMask, info.waitSemaphoreCount) == expected_wait_stages[i]);
            REQUIRE(to_vector(info.pSignalSemaphores, info.signalSemaphoreCount) == expected_signals[i]);

            // The submits have no VkTimelineSemaphoreSubmitInfo.
            REQUIRE(info.pNext == nullptr);
        }
    }

    SECTION("VkSubmitInfo2")
    {
        VkSemaphoreSubmitInfo wait_infos[kSubmitCount][kWaitCount]     = {};
        VkSemaphoreSubmitInfo signal_infos[kSubmitCount][kSignalCount] = {};
        for (uint32_t i = 0; i < kSubmitCount; ++i)
        {
            for (uint32_t j = 0; j < kWaitCount; ++j)
            {
                wait_infos[i][j].sType     = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
                wait_infos[i][j].semaphore = entry_waits[i][j];
                wait_infos[i][j].stageMask = entry_wait_stages[i][j];
            }
            for (uint32_t j = 0; j < kSignalCount; ++j)
            {
                signal_infos[i][j].sType     = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
                signal_infos[i][j].semaphore = entry_signals[i][j];
            }
        }

        std::vector<VkSubmitInfo2> submit_infos(kSubmitCount);
        for (uint32_t i = 0; i < kSubmitCount; ++i)
        {
            submit_infos[i].sType                    = VK_STRUCTURE_TYPE_SUBMIT_INFO_2;
            submit_infos[i].waitSemaphoreInfoCount   = kWaitCount;
            submit_infos[i].pWaitSemaphoreInfos      = wait_infos[i];
            submit_infos[i].signalSemaphoreInfoCount = kSignalCount;
            submit_infos[i].pSignalSemaphoreInfos    = signal_infos[i];
        }

        std::vector<std::unique_ptr<gfxrecon::decode::VulkanSubmitInfo2Helper>> helpers;
        gfxrecon::decode::FilterSemaphores(submit_infos, filters, helpers);

        for (uint32_t i = 0; i < kSubmitCount; ++i)
        {
            const VkSubmitInfo2& info = submit_infos[i];

            // VkSubmitInfo2 keeps each wait stage in its VkSemaphoreSubmitInfo, so the stage moves with the semaphore.
            std::vector<VkSemaphore>          waits;
            std::vector<VkPipelineStageFlags> wait_stages;
            for (uint32_t j = 0; j < info.waitSemaphoreInfoCount; ++j)
            {
                waits.push_back(info.pWaitSemaphoreInfos[j].semaphore);
                wait_stages.push_back(static_cast<VkPipelineStageFlags>(info.pWaitSemaphoreInfos[j].stageMask));
            }

            std::vector<VkSemaphore> signals;
            for (uint32_t j = 0; j < info.signalSemaphoreInfoCount; ++j)
            {
                signals.push_back(info.pSignalSemaphoreInfos[j].semaphore);
            }

            REQUIRE(waits == expected_waits[i]);
            REQUIRE(wait_stages == expected_wait_stages[i]);
            REQUIRE(signals == expected_signals[i]);
        }
    }

    SECTION("VkBindSparseInfo")
    {
        // VkBindSparseInfo has no wait stages.
        std::vector<VkBindSparseInfo> bind_infos(kSubmitCount);
        for (uint32_t i = 0; i < kSubmitCount; ++i)
        {
            bind_infos[i].sType                = VK_STRUCTURE_TYPE_BIND_SPARSE_INFO;
            bind_infos[i].waitSemaphoreCount   = kWaitCount;
            bind_infos[i].pWaitSemaphores      = entry_waits[i];
            bind_infos[i].signalSemaphoreCount = kSignalCount;
            bind_infos[i].pSignalSemaphores    = entry_signals[i];
        }

        std::vector<std::unique_ptr<gfxrecon::decode::VulkanBindSparseInfoHelper>> helpers;
        gfxrecon::decode::FilterSemaphores(bind_infos, filters, helpers);

        for (uint32_t i = 0; i < kSubmitCount; ++i)
        {
            const VkBindSparseInfo& info = bind_infos[i];
            REQUIRE(to_vector(info.pWaitSemaphores, info.waitSemaphoreCount) == expected_waits[i]);
            REQUIRE(to_vector(info.pSignalSemaphores, info.signalSemaphoreCount) == expected_signals[i]);
        }
    }
}

// Fake device calls so a VulkanInjectedSemaphore can be created without a device.
static VKAPI_ATTR VkResult VKAPI_CALL FakeCreateSemaphore(VkDevice,
                                                          const VkSemaphoreCreateInfo*,
                                                          const VkAllocationCallbacks*,
                                                          VkSemaphore* semaphore)
{
    *semaphore = gfxrecon::format::FromHandleId<VkSemaphore>(0x31);
    return VK_SUCCESS;
}

static VKAPI_ATTR void VKAPI_CALL FakeDestroySemaphore(VkDevice, VkSemaphore, const VkAllocationCallbacks*) {}

static VKAPI_ATTR VkResult VKAPI_CALL FakeGetSemaphoreCounterValue(VkDevice, VkSemaphore, uint64_t* value)
{
    // Report the target value as reached so destroying the semaphore does not log an error.
    *value = UINT64_MAX;
    return VK_SUCCESS;
}

TEST_CASE("Submit helpers keep one timeline value per semaphore", "[semaphore]")
{
    using gfxrecon::format::FromHandleId;

    // All app semaphores are binary, so the chained VkTimelineSemaphoreSubmitInfo counts do not have to match the
    // semaphore counts (VUID-VkSubmitInfo-pNext-03240/03241 only apply when a timeline semaphore is present).
    const VkSemaphore waits[3]         = { FromHandleId<VkSemaphore>(0x11),
                                           FromHandleId<VkSemaphore>(0x12),
                                           FromHandleId<VkSemaphore>(0x13) };
    const VkSemaphore signals[2]       = { FromHandleId<VkSemaphore>(0x21), FromHandleId<VkSemaphore>(0x22) };
    const uint64_t    garbage          = 0xbad;
    const uint64_t    wait_values[4]   = { 7, 8, 9, garbage }; // More values than wait semaphores.
    const uint64_t    signal_values[1] = { 5 };                // Fewer values than signal semaphores.

    VkTimelineSemaphoreSubmitInfo app_timeline_info{ VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO };
    app_timeline_info.waitSemaphoreValueCount   = 4;
    app_timeline_info.pWaitSemaphoreValues      = wait_values;
    app_timeline_info.signalSemaphoreValueCount = 1;
    app_timeline_info.pSignalSemaphoreValues    = signal_values;

    gfxrecon::decode::SemaphoreFilter filter;
    filter.waits   = { waits[1] };
    filter.signals = { signals[0] };

    const auto get_values = [](const uint64_t* values, uint32_t count) {
        return std::vector<uint64_t>(values, values + count);
    };

    // Checks the counts and values of the timeline info a helper chained in place of app_timeline_info.
    const auto require_timeline_values = [&](const auto&                  info,
                                             const std::vector<uint64_t>& expected_wait_values,
                                             const std::vector<uint64_t>& expected_signal_values) {
        const auto* timeline_info = gfxrecon::graphics::vulkan_struct_get_pnext<VkTimelineSemaphoreSubmitInfo>(&info);
        REQUIRE(timeline_info != nullptr);
        REQUIRE(timeline_info != &app_timeline_info);
        REQUIRE(timeline_info->waitSemaphoreValueCount == info.waitSemaphoreCount);
        REQUIRE(timeline_info->signalSemaphoreValueCount == info.signalSemaphoreCount);
        REQUIRE(get_values(timeline_info->pWaitSemaphoreValues, timeline_info->waitSemaphoreValueCount) ==
                expected_wait_values);
        REQUIRE(get_values(timeline_info->pSignalSemaphoreValues, timeline_info->signalSemaphoreValueCount) ==
                expected_signal_values);
    };

    const auto require_semaphores = [&](const auto& info) {
        REQUIRE(std::vector<VkSemaphore>(info.pWaitSemaphores, info.pWaitSemaphores + info.waitSemaphoreCount) ==
                std::vector<VkSemaphore>{ waits[0], waits[2] });
        REQUIRE(std::vector<VkSemaphore>(info.pSignalSemaphores, info.pSignalSemaphores + info.signalSemaphoreCount) ==
                std::vector<VkSemaphore>{ signals[1] });
    };

    VkSubmitInfo submit_info{ VK_STRUCTURE_TYPE_SUBMIT_INFO };
    submit_info.pNext                = &app_timeline_info;
    submit_info.waitSemaphoreCount   = 3;
    submit_info.pWaitSemaphores      = waits;
    submit_info.signalSemaphoreCount = 2;
    submit_info.pSignalSemaphores    = signals;

    // Fake device for the sections that inject a timeline semaphore.
    gfxrecon::graphics::VulkanDeviceTable device_table;
    device_table.CreateSemaphore          = FakeCreateSemaphore;
    device_table.DestroySemaphore         = FakeDestroySemaphore;
    device_table.GetSemaphoreCounterValue = FakeGetSemaphoreCounterValue;

    gfxrecon::decode::VulkanDeviceInfo device_info;
    device_info.handle = FromHandleId<VkDevice>(kDeviceId);

    SECTION("VkSubmitInfo RemoveSemaphores")
    {
        gfxrecon::decode::VulkanSubmitInfoHelper helper(submit_info);
        require_timeline_values(submit_info, { 7, 8, 9 }, { 5, 0 });

        helper.RemoveSemaphores(filter);
        require_semaphores(submit_info);
        REQUIRE(submit_info.pWaitDstStageMask != nullptr);
        require_timeline_values(submit_info, { 7, 9 }, { 0 });
    }

    SECTION("VkSubmitInfo InjectSemaphore")
    {
        gfxrecon::decode::VulkanInjectedSemaphore injected(
            &device_info, gfxrecon::graphics::VulkanInjectedDeviceCalls(&device_table));
        injected.IncreaseTargetValue(); // Keep the injected values distinct from the zero padding.

        gfxrecon::decode::VulkanSubmitInfoHelper helper(submit_info);
        helper.InjectSemaphore(injected);

        // The injected timeline semaphore makes the driver read the values, so each injected value must sit at the
        // injected semaphore's index rather than after the app's extra or missing values.
        REQUIRE(submit_info.waitSemaphoreCount == 4);
        REQUIRE(submit_info.pWaitSemaphores[3] == injected.GetHandle());
        REQUIRE(submit_info.signalSemaphoreCount == 3);
        REQUIRE(submit_info.pSignalSemaphores[2] == injected.GetHandle());
        require_timeline_values(submit_info, { 7, 8, 9, 1 }, { 5, 0, 2 });
    }

    SECTION("VkBindSparseInfo RemoveSemaphores")
    {
        // Also cover a NULL values pointer with a nonzero count.
        app_timeline_info.pSignalSemaphoreValues = nullptr;

        VkBindSparseInfo bind_info{ VK_STRUCTURE_TYPE_BIND_SPARSE_INFO };
        bind_info.pNext                = &app_timeline_info;
        bind_info.waitSemaphoreCount   = 3;
        bind_info.pWaitSemaphores      = waits;
        bind_info.signalSemaphoreCount = 2;
        bind_info.pSignalSemaphores    = signals;

        gfxrecon::decode::VulkanBindSparseInfoHelper helper(bind_info);
        require_timeline_values(bind_info, { 7, 8, 9 }, { 0, 0 });

        helper.RemoveSemaphores(filter);
        require_semaphores(bind_info);
        require_timeline_values(bind_info, { 7, 9 }, { 0 });
    }
}

TEST_CASE("ReferencedResourceTable classifies destroyed command buffers", "[optimize]")
{
    using gfxrecon::decode::ReferencedResourceTable;
    using gfxrecon::format::HandleId;

    constexpr HandleId kPool     = 1;
    constexpr HandleId kCmd      = 2;
    constexpr HandleId kPipeline = 3;

    ReferencedResourceTable table;
    table.AddResource(kPipeline);
    table.AddUser(kPool, kCmd);
    table.AddResourceToUser(kCmd, kPipeline);

    std::unordered_set<HandleId> unreferenced;

    SECTION("recorded, never submitted, then freed: user and resource are both unreferenced")
    {
        // The recorded blocks of a destroyed command buffer stay in the capture file, so the user must still be
        // classified as unreferenced for those blocks to be removed together with the pipeline creation call.
        table.RemoveUser(kCmd); // vkFreeCommandBuffers

        table.GetReferencedHandleIds(nullptr, &unreferenced);
        REQUIRE(unreferenced.count(kCmd) == 1);
        REQUIRE(unreferenced.count(kPipeline) == 1);
    }

    SECTION("recorded, never submitted, then pool destroyed: user and resource are both unreferenced")
    {
        table.ClearUsers(kPool); // vkDestroyCommandPool

        table.GetReferencedHandleIds(nullptr, &unreferenced);
        REQUIRE(unreferenced.count(kCmd) == 1);
        REQUIRE(unreferenced.count(kPipeline) == 1);
    }

    SECTION("submitted and then freed: user and resource are both referenced")
    {
        table.ProcessUserSubmission(kCmd);
        table.RemoveUser(kCmd);

        table.GetReferencedHandleIds(nullptr, &unreferenced);
        REQUIRE(unreferenced.count(kCmd) == 0);
        REQUIRE(unreferenced.count(kPipeline) == 0);
    }
}

TEST_CASE("ReferencedResourceTable marks resources recorded into a previously submitted user", "[optimize]")
{
    using gfxrecon::decode::ReferencedResourceTable;
    using gfxrecon::format::HandleId;

    constexpr HandleId kPool      = 1;
    constexpr HandleId kCmd       = 2;
    constexpr HandleId kPipeline1 = 3;
    constexpr HandleId kPipeline2 = 4;

    ReferencedResourceTable table;
    table.AddUser(kPool, kCmd);
    table.AddResource(kPipeline1);
    table.AddResourceToUser(kCmd, kPipeline1);
    table.ProcessUserSubmission(kCmd);

    // Re-record the command buffer with a new pipeline, without a following submission (e.g. the capture ended
    // between recording and submission).  All blocks of the submitted command buffer stay in the capture file,
    // including the new recording, so the new pipeline must be classified as referenced.
    table.ResetUser(kCmd); // vkBeginCommandBuffer
    table.AddResource(kPipeline2);
    table.AddResourceToUser(kCmd, kPipeline2);

    std::unordered_set<HandleId> unreferenced;
    table.GetReferencedHandleIds(nullptr, &unreferenced);
    REQUIRE(unreferenced.count(kPipeline1) == 0);
    REQUIRE(unreferenced.count(kPipeline2) == 0);
}

TEST_CASE("ReferencedResourceTable processes executed secondary command buffers", "[optimize]")
{
    using gfxrecon::decode::ReferencedResourceTable;
    using gfxrecon::format::HandleId;

    constexpr HandleId kPool      = 1;
    constexpr HandleId kPrimary   = 2;
    constexpr HandleId kSecondary = 3;
    constexpr HandleId kNested    = 4;
    constexpr HandleId kPipeline  = 5;

    ReferencedResourceTable table;
    table.AddUser(kPool, kPrimary);
    table.AddUser(kPool, kSecondary);

    std::unordered_set<HandleId> unreferenced;

    SECTION("nested secondaries of a submitted primary are marked recursively")
    {
        table.AddUser(kPool, kNested);
        table.AddResource(kPipeline);
        table.AddResourceToUser(kNested, kPipeline);
        table.AddUserToUser(kSecondary, kNested);  // vkCmdExecuteCommands in the secondary
        table.AddUserToUser(kPrimary, kSecondary); // vkCmdExecuteCommands in the primary
        table.ProcessUserSubmission(kPrimary);

        table.GetReferencedHandleIds(nullptr, &unreferenced);
        REQUIRE(unreferenced.count(kSecondary) == 0);
        REQUIRE(unreferenced.count(kNested) == 0);
        REQUIRE(unreferenced.count(kPipeline) == 0);
    }

    SECTION("execute-commands recorded into an already submitted primary marks the secondary")
    {
        table.ProcessUserSubmission(kPrimary);

        // Trailing recording without a following submission: the primary's blocks all stay in the capture file,
        // so the executed secondary and its resources must be classified as referenced.
        table.AddResource(kPipeline);
        table.AddResourceToUser(kSecondary, kPipeline);
        table.AddUserToUser(kPrimary, kSecondary);

        table.GetReferencedHandleIds(nullptr, &unreferenced);
        REQUIRE(unreferenced.count(kSecondary) == 0);
        REQUIRE(unreferenced.count(kPipeline) == 0);
    }
}

// ScreenshotController holds every part of a screenshot that is not an API
// call.  None of this had a test: the frame selection lived in
// ScreenshotHandlerBase and the rest lived in the Vulkan consumer.
TEST_CASE("ScreenshotController selects the frames it was asked for", "[screenshot]")
{
    using gfxrecon::decode::ReplayOptions;
    using gfxrecon::decode::ScreenshotController;
    using gfxrecon::decode::ScreenshotRange;

    SECTION("no range asked for")
    {
        ReplayOptions        options;
        ScreenshotController controller(options);

        REQUIRE_FALSE(controller.Enabled());
        REQUIRE_FALSE(controller.IsScreenshotFrame());
    }

    SECTION("one closed range")
    {
        ReplayOptions options;
        options.screenshot_ranges = { ScreenshotRange{ 3, 5 } };

        ScreenshotController controller(options);
        REQUIRE(controller.Enabled());

        // Frames 1 and 2 are outside it, 3 to 5 are inside, 6 is past it.
        const bool expected[] = { false, false, true, true, true, false };
        for (uint32_t frame = 1; frame <= 6; ++frame)
        {
            REQUIRE(controller.GetCurrentFrame() == frame);
            REQUIRE(controller.IsScreenshotFrame() == expected[frame - 1]);
            controller.EndFrame();
        }
    }

    SECTION("an interval counts from the start of the range")
    {
        ReplayOptions options;
        options.screenshot_ranges   = { ScreenshotRange{ 2, 8 } };
        options.screenshot_interval = 3;

        ScreenshotController controller(options);

        // 2, 5 and 8: every third frame counting from the first of the range,
        // not from frame 1.
        const bool expected[] = { false, true, false, false, true, false, false, true };
        for (uint32_t frame = 1; frame <= 8; ++frame)
        {
            REQUIRE(controller.IsScreenshotFrame() == expected[frame - 1]);
            controller.EndFrame();
        }
    }

    SECTION("two ranges are taken in turn")
    {
        ReplayOptions options;
        options.screenshot_ranges = { ScreenshotRange{ 1, 2 }, ScreenshotRange{ 4, 4 } };

        ScreenshotController controller(options);

        const bool expected[] = { true, true, false, true, false };
        for (uint32_t frame = 1; frame <= 5; ++frame)
        {
            REQUIRE(controller.IsScreenshotFrame() == expected[frame - 1]);
            controller.EndFrame();
        }
    }

    SECTION("an interval of zero does not divide by zero")
    {
        ReplayOptions options;
        options.screenshot_ranges   = { ScreenshotRange{ 1, 2 } };
        options.screenshot_interval = 0;

        ScreenshotController controller(options);
        REQUIRE(controller.IsScreenshotFrame());
    }
}

TEST_CASE("ScreenshotController names one file per presented image", "[screenshot]")
{
    using gfxrecon::decode::ReplayOptions;
    using gfxrecon::decode::ScreenshotController;
    using gfxrecon::decode::ScreenshotRange;

    ReplayOptions options;
    options.screenshot_ranges      = { ScreenshotRange{ 1, 4 } };
    options.screenshot_file_prefix = "shot";

    ScreenshotController controller(options);

    // One image in the frame: the name says nothing about a swapchain, which is
    // the name these files have always had.
    REQUIRE(controller.FilenameFor() == "shot_frame_1");

    // More than one: each gets its own name.
    REQUIRE(controller.FilenameFor(0, 2) == "shot_swapchain_0_frame_1");
    REQUIRE(controller.FilenameFor(1, 2) == "shot_swapchain_1_frame_1");

    controller.EndFrame();
    REQUIRE(controller.FilenameFor() == "shot_frame_2");
}

// The one rule that was written down twice, with opposite emphasis:
// tools/replay/replay_settings.h says --screenshot-size is ignored when a scale
// is given, and android/scripts/gfxrecon.py says the scale overrides the size.
// Same rule; this is the executable statement of it.
TEST_CASE("ScreenshotController resolves a scale, and a scale beats a size", "[screenshot]")
{
    using gfxrecon::decode::ReplayOptions;
    using gfxrecon::decode::ScreenshotController;

    SECTION("neither given: the image is read at its own size")
    {
        ReplayOptions options;
        REQUIRE_FALSE(ScreenshotController(options).ResolveScale(800, 600).has_value());
    }

    SECTION("a scale is used as given, both axes")
    {
        ReplayOptions options;
        options.screenshot_scale = std::array<float, 2>{ 0.5f, -1.0f };

        const auto scale = ScreenshotController(options).ResolveScale(800, 600);
        REQUIRE(scale.has_value());
        REQUIRE(scale.value()[0] == 0.5f);

        // A negative factor is how an axis is flipped, thus the sign has to
        // survive.
        REQUIRE(scale.value()[1] == -1.0f);
    }

    SECTION("a size becomes the scale that reaches it")
    {
        ReplayOptions options;
        options.screenshot_width  = 400;
        options.screenshot_height = 300;

        const auto scale = ScreenshotController(options).ResolveScale(800, 600);
        REQUIRE(scale.has_value());
        REQUIRE(scale.value()[0] == 0.5f);
        REQUIRE(scale.value()[1] == 0.5f);
    }

    SECTION("a size need not keep the aspect ratio")
    {
        ReplayOptions options;
        options.screenshot_width  = 800;
        options.screenshot_height = 300;

        const auto scale = ScreenshotController(options).ResolveScale(800, 600);
        REQUIRE(scale.has_value());
        REQUIRE(scale.value()[0] == 1.0f);
        REQUIRE(scale.value()[1] == 0.5f);
    }

    SECTION("both given: the scale wins and the size is ignored")
    {
        ReplayOptions options;
        options.screenshot_scale  = std::array<float, 2>{ 0.25f, 0.25f };
        options.screenshot_width  = 400;
        options.screenshot_height = 300;

        const auto scale = ScreenshotController(options).ResolveScale(800, 600);
        REQUIRE(scale.has_value());
        REQUIRE(scale.value()[0] == 0.25f);
        REQUIRE(scale.value()[1] == 0.25f);
    }

    SECTION("half a size is no size at all")
    {
        ReplayOptions options;
        options.screenshot_width = 400; // and no height

        REQUIRE_FALSE(ScreenshotController(options).ResolveScale(800, 600).has_value());
    }
}

TEST_CASE("ScreenshotController writes the file, rotating when asked", "[screenshot]")
{
    using gfxrecon::decode::CpuImage;
    using gfxrecon::decode::ReplayOptions;
    using gfxrecon::decode::Rotation;
    using gfxrecon::decode::ScreenshotController;
    namespace imagewriter = gfxrecon::util::imagewriter;

    const uint32_t        width  = 4;
    const uint32_t        height = 2;
    std::vector<uint32_t> pixels(width * height);
    for (size_t i = 0; i < pixels.size(); ++i)
    {
        pixels[i] = static_cast<uint32_t>(0xff000000u | (i * 0x010203u));
    }

    CpuImage image;
    image.width  = width;
    image.height = height;
    image.pitch  = width * 4;
    image.format = imagewriter::kFormat_BGRA;
    image.pixels = pixels.data();

    ReplayOptions options;
    options.screenshot_format = gfxrecon::util::ScreenshotFormat::kBmp;

    SECTION("no rotation")
    {
        ScreenshotController controller(options);
        REQUIRE(controller.Finish("screenshot_controller_plain", image, Rotation{}));
    }

    SECTION("a quarter turn swaps the sides")
    {
        ScreenshotController controller(options);

        Rotation rotation;
        rotation.rotation = imagewriter::ImageRotation::DEG_90;

        REQUIRE(controller.Finish("screenshot_controller_turned", image, rotation));
    }

    SECTION("an image that was never read back is refused")
    {
        ScreenshotController controller(options);

        CpuImage empty;
        REQUIRE_FALSE(controller.Finish("screenshot_controller_empty", empty, Rotation{}));
    }
}

TEST_CASE("DecodePNextStruct decodes a pNext value at an unaligned offset", "[pnext]")
{
    using gfxrecon::format::PointerAttributes;

    // Nothing aligns a value in a parameter buffer; a pNext value that follows an odd-length string starts at an odd
    // offset. A decoder that dereferences the buffer in place makes misaligned loads, which -fsanitize=alignment
    // reports.
    const uint32_t attrib = PointerAttributes::kIsSingle | PointerAttributes::kIsStruct |
                            PointerAttributes::kHasAddress | PointerAttributes::kHasData;
    const gfxrecon::format::AddressEncodeType address     = 0x1000;
    const gfxrecon::format::EnumEncodeType    s_type      = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_16BIT_STORAGE_FEATURES;
    const uint32_t                            no_pnext    = PointerAttributes::kIsNull;
    const uint32_t                            features[4] = { VK_TRUE, VK_FALSE, VK_TRUE, VK_FALSE };

    std::vector<uint8_t> buffer(1, 0);
    auto                 append = [&buffer](const auto& value) {
        const auto* bytes = reinterpret_cast<const uint8_t*>(&value);
        buffer.insert(buffer.end(), bytes, bytes + sizeof(value));
    };
    append(attrib);
    append(address);
    append(s_type);
    append(no_pnext);
    append(features);

    const uint8_t* encoded      = buffer.data() + 1;
    const size_t   encoded_size = buffer.size() - 1;

    gfxrecon::decode::DecodeAllocator::Begin();

    gfxrecon::decode::PNextNode* pnext      = nullptr;
    const size_t                 bytes_read = gfxrecon::decode::DecodePNextStruct(encoded, encoded_size, &pnext);

    REQUIRE(bytes_read == encoded_size);
    REQUIRE(pnext != nullptr);

    const auto* decoded = static_cast<const VkPhysicalDevice16BitStorageFeatures*>(pnext->GetPointer());
    CHECK(decoded->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_16BIT_STORAGE_FEATURES);
    CHECK(decoded->pNext == nullptr);
    CHECK(decoded->storageBuffer16BitAccess == VK_TRUE);
    CHECK(decoded->uniformAndStorageBuffer16BitAccess == VK_FALSE);
    CHECK(decoded->storagePushConstant16 == VK_TRUE);
    CHECK(decoded->storageInputOutput16 == VK_FALSE);

    gfxrecon::decode::DecodeAllocator::End();
}
