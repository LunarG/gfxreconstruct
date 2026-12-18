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

#include "decode/decoder_util.h"
#include "decode/vulkan_object_info.h"
#include "generated/generated_vulkan_dispatch_table.h"

#include <cstdint>
#include <map>
#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{

// Records which queue function GetDeviceQueue calls.
// The dispatch table holds plain function pointers, so the fakes write to this global and each test resets it.
struct DriverCalls
{
    uint32_t                 get_device_queue{ 0 };
    uint32_t                 get_device_queue2{ 0 };
    VkDeviceQueueCreateFlags get_device_queue2_flags{ 0 };
};

DriverCalls driver_calls;

VKAPI_ATTR void VKAPI_CALL FakeGetDeviceQueue(VkDevice, uint32_t, uint32_t, VkQueue*)
{
    ++driver_calls.get_device_queue;
}

VKAPI_ATTR void VKAPI_CALL FakeGetDeviceQueue2(VkDevice, const VkDeviceQueueInfo2* queue_info, VkQueue*)
{
    ++driver_calls.get_device_queue2;
    driver_calls.get_device_queue2_flags = queue_info->flags;
}

// Asks for queue 0 of family 0. The keys of family_queue_counts are the create flags of family 0, as in
// VulkanQueueFamilyFlags::queue_family_queue_counts.
void GetQueueOfFamily0(std::map<VkDeviceQueueCreateFlags, uint32_t> family_queue_counts)
{
    driver_calls = {};

    graphics::VulkanDeviceTable table;
    table.GetDeviceQueue  = FakeGetDeviceQueue;
    table.GetDeviceQueue2 = FakeGetDeviceQueue2;

    VulkanDeviceInfo device_info;
    device_info.enabled_queue_family_flags.queue_family_queue_counts[0] = std::move(family_queue_counts);

    GetDeviceQueue(&table, &device_info, 0, 0);
}

} // namespace

TEST_CASE("GetDeviceQueue calls vkGetDeviceQueue for a family with only flags 0", "[decoder_util]")
{
    GetQueueOfFamily0({ { 0, 1 } });

    CHECK(driver_calls.get_device_queue == 1);
    CHECK(driver_calls.get_device_queue2 == 0);
}

TEST_CASE("GetDeviceQueue calls vkGetDeviceQueue2 with flags 0 for a family that also has protected queues",
          "[decoder_util]")
{
    GetQueueOfFamily0({ { 0, 1 }, { VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT, 1 } });

    CHECK(driver_calls.get_device_queue == 0);
    CHECK(driver_calls.get_device_queue2 == 1);
    CHECK(driver_calls.get_device_queue2_flags == 0);
}

TEST_CASE("GetDeviceQueue calls vkGetDeviceQueue2 with the protected flag for a family with only protected queues",
          "[decoder_util]")
{
    GetQueueOfFamily0({ { VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT, 2 } });

    CHECK(driver_calls.get_device_queue == 0);
    CHECK(driver_calls.get_device_queue2 == 1);
    CHECK(driver_calls.get_device_queue2_flags == VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT);
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
