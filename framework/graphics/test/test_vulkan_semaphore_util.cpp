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

// Catch must come before the Vulkan headers because Xlib defines None and Always as macros.
#include <catch2/catch.hpp>

#include "format/format_util.h"
#include "graphics/vulkan_semaphore_util.h"

#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(graphics)

namespace
{

const VkSemaphore kSemaphoreA = format::FromHandleId<VkSemaphore>(0x11);
const VkSemaphore kSemaphoreB = format::FromHandleId<VkSemaphore>(0x12);

VkSubmitInfo MakeSubmitInfo(const VkSemaphore* wait_semaphores, uint32_t wait_semaphore_count, const void* next)
{
    VkSubmitInfo submit_info       = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    submit_info.pNext              = next;
    submit_info.waitSemaphoreCount = wait_semaphore_count;
    submit_info.pWaitSemaphores    = wait_semaphores;
    return submit_info;
}

VkTimelineSemaphoreSubmitInfo MakeTimelineInfo(const uint64_t* wait_values, uint32_t wait_value_count)
{
    VkTimelineSemaphoreSubmitInfo timeline_info = { VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO };
    timeline_info.waitSemaphoreValueCount       = wait_value_count;
    timeline_info.pWaitSemaphoreValues          = wait_values;
    return timeline_info;
}

void CheckStripped(const VkSubmitInfo& submit_info, const VkTimelineSemaphoreSubmitInfo& timeline_info)
{
    CHECK(submit_info.waitSemaphoreCount == 0);
    CHECK(submit_info.pWaitSemaphores == nullptr);
    CHECK(timeline_info.waitSemaphoreValueCount == 0);
    CHECK(timeline_info.pWaitSemaphoreValues == nullptr);
}

} // namespace

TEST_CASE("StripWaitSemaphores copies one timeline value per wait-semaphore", "[semaphore-util]")
{
    const VkSemaphore wait_semaphores[] = { kSemaphoreA, kSemaphoreB };
    const uint64_t    wait_values[]     = { 5, 7 };

    VkTimelineSemaphoreSubmitInfo timeline_info = MakeTimelineInfo(wait_values, 2);
    VkSubmitInfo                  submit_info   = MakeSubmitInfo(wait_semaphores, 2, &timeline_info);

    const std::vector<VulkanSemaphore> stripped = StripWaitSemaphores(&submit_info);

    REQUIRE(stripped.size() == 2);
    CHECK(stripped[0].semaphore == kSemaphoreA);
    CHECK(stripped[0].timeline_value == 5);
    CHECK(stripped[1].semaphore == kSemaphoreB);
    CHECK(stripped[1].timeline_value == 7);
    CheckStripped(submit_info, timeline_info);
}

TEST_CASE("StripWaitSemaphores ignores extra values for binary wait-semaphores", "[semaphore-util]")
{
    // With only binary wait-semaphores, waitSemaphoreValueCount does not have to match waitSemaphoreCount.
    const VkSemaphore wait_semaphores[] = { kSemaphoreA };
    const uint64_t    wait_values[]     = { 3, 4, 5 };

    VkTimelineSemaphoreSubmitInfo timeline_info = MakeTimelineInfo(wait_values, 3);
    VkSubmitInfo                  submit_info   = MakeSubmitInfo(wait_semaphores, 1, &timeline_info);

    const std::vector<VulkanSemaphore> stripped = StripWaitSemaphores(&submit_info);

    REQUIRE(stripped.size() == 1);
    CHECK(stripped[0].semaphore == kSemaphoreA);
    CHECK(stripped[0].timeline_value == 3);
    CheckStripped(submit_info, timeline_info);
}

TEST_CASE("StripWaitSemaphores keeps the default value when there are fewer values than wait-semaphores",
          "[semaphore-util]")
{
    const VkSemaphore wait_semaphores[] = { kSemaphoreA, kSemaphoreB };

    SECTION("no values")
    {
        VkTimelineSemaphoreSubmitInfo timeline_info = MakeTimelineInfo(nullptr, 0);
        VkSubmitInfo                  submit_info   = MakeSubmitInfo(wait_semaphores, 2, &timeline_info);

        const std::vector<VulkanSemaphore> stripped = StripWaitSemaphores(&submit_info);

        REQUIRE(stripped.size() == 2);
        CHECK(stripped[0].timeline_value == 1);
        CHECK(stripped[1].timeline_value == 1);
        CheckStripped(submit_info, timeline_info);
    }

    SECTION("one value")
    {
        const uint64_t wait_values[] = { 9 };

        VkTimelineSemaphoreSubmitInfo timeline_info = MakeTimelineInfo(wait_values, 1);
        VkSubmitInfo                  submit_info   = MakeSubmitInfo(wait_semaphores, 2, &timeline_info);

        const std::vector<VulkanSemaphore> stripped = StripWaitSemaphores(&submit_info);

        REQUIRE(stripped.size() == 2);
        CHECK(stripped[0].timeline_value == 9);
        CHECK(stripped[1].timeline_value == 1);
        CheckStripped(submit_info, timeline_info);
    }
}

TEST_CASE("StripWaitSemaphores copies the semaphores and values of a VkSubmitInfo2", "[semaphore-util]")
{
    VkSemaphoreSubmitInfo wait_infos[2] = { { VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO },
                                            { VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO } };
    wait_infos[0].semaphore             = kSemaphoreA;
    wait_infos[0].value                 = 2;
    wait_infos[1].semaphore             = kSemaphoreB;
    wait_infos[1].value                 = 0;

    VkSubmitInfo2 submit_info          = { VK_STRUCTURE_TYPE_SUBMIT_INFO_2 };
    submit_info.waitSemaphoreInfoCount = 2;
    submit_info.pWaitSemaphoreInfos    = wait_infos;

    const std::vector<VulkanSemaphore> stripped = StripWaitSemaphores(&submit_info);

    REQUIRE(stripped.size() == 2);
    CHECK(stripped[0].semaphore == kSemaphoreA);
    CHECK(stripped[0].timeline_value == 2);
    CHECK(stripped[1].semaphore == kSemaphoreB);
    CHECK(stripped[1].timeline_value == 0);
    CHECK(submit_info.waitSemaphoreInfoCount == 0);
    CHECK(submit_info.pWaitSemaphoreInfos == nullptr);
}

GFXRECON_END_NAMESPACE(graphics)
GFXRECON_END_NAMESPACE(gfxrecon)
