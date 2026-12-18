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

#include "generated/generated_vulkan_dispatch_table.h"
#include "graphics/vulkan_device_util.h"
#include "graphics/vulkan_resources_util.h"
#include "graphics/vulkan_util.h"

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(graphics)

namespace
{

// Records which queue function the code under test calls.
// The dispatch table holds plain function pointers, so the fakes write to this global and DeviceQueueFixture resets it.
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

// Gives each test case a device table with the fake queue functions.
// Catch builds a new fixture for each test case, so every case starts with zero recorded calls.
struct DeviceQueueFixture
{
    DeviceQueueFixture()
    {
        driver_calls          = {};
        table.GetDeviceQueue  = FakeGetDeviceQueue;
        table.GetDeviceQueue2 = FakeGetDeviceQueue2;
    }

    VulkanDeviceTable table;
};

// Enables graphics family 0. The keys of family_queue_counts are its create flags, as in
// VulkanQueueFamilyFlags::queue_family_queue_counts.
VulkanQueueFamilyFlags MakeFamily0(std::map<VkDeviceQueueCreateFlags, uint32_t> family_queue_counts)
{
    VulkanQueueFamilyFlags families;
    families.queue_family_queue_counts[0]     = std::move(family_queue_counts);
    families.queue_family_properties_flags[0] = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
    families.queue_family_index_enabled       = { true };
    return families;
}

// The fakes never dereference the device, so any non-null handle works.
void*          device_storage = nullptr;
const VkDevice kDevice        = reinterpret_cast<VkDevice>(&device_storage);

} // namespace

TEST_CASE_METHOD(DeviceQueueFixture,
                 "GetQueue calls vkGetDeviceQueue for a family with only flags 0",
                 "[vulkan-resources-util][get-queue]")
{
    VulkanResourcesUtil::GetQueue(&table, kDevice, MakeFamily0({ { 0, 1 } }), 0, 0);

    CHECK(driver_calls.get_device_queue == 1);
    CHECK(driver_calls.get_device_queue2 == 0);
}

TEST_CASE_METHOD(DeviceQueueFixture,
                 "GetQueue calls vkGetDeviceQueue2 with flags 0 for a family that also has protected queues",
                 "[vulkan-resources-util][get-queue]")
{
    VulkanResourcesUtil::GetQueue(
        &table, kDevice, MakeFamily0({ { 0, 1 }, { VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT, 1 } }), 0, 0);

    CHECK(driver_calls.get_device_queue == 0);
    CHECK(driver_calls.get_device_queue2 == 1);
    CHECK(driver_calls.get_device_queue2_flags == 0);
}

TEST_CASE_METHOD(DeviceQueueFixture,
                 "GetQueue calls vkGetDeviceQueue2 with the protected flag for a family with only protected queues",
                 "[vulkan-resources-util][get-queue]")
{
    VulkanResourcesUtil::GetQueue(&table, kDevice, MakeFamily0({ { VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT, 2 } }), 0, 0);

    CHECK(driver_calls.get_device_queue == 0);
    CHECK(driver_calls.get_device_queue2 == 1);
    CHECK(driver_calls.get_device_queue2_flags == VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT);
}

// Screenshots read images through VulkanResourcesUtil, and the devices of many Android captures create their
// graphics family with protected queues only. A buffer read takes the same queue and needs fewer fakes.
TEST_CASE_METHOD(
    DeviceQueueFixture,
    "A VulkanResourcesUtil reads a buffer on a family with only protected queues through vkGetDeviceQueue2",
    "[vulkan-resources-util][get-queue]")
{
    const VulkanInstanceTable              instance_table{};
    const VulkanDevicePropertyFeatureInfo  property_feature_info{};
    const VulkanDeviceVersionExtensionInfo version_extension_info{};
    const VulkanQueueFamilyFlags           families = MakeFamily0({ { VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT, 2 } });

    VulkanResourcesUtil resources_util(
        kDevice, VK_NULL_HANDLE, table, instance_table, property_feature_info, version_extension_info, families);

    // The fake returns no queue, so the read stops right after it asks for one.
    std::vector<uint8_t> data;
    CHECK(resources_util.ReadFromBufferResource(UINT64_TO_VK_HANDLE(VkBuffer, 1), 4, 0, data) ==
          VK_ERROR_INITIALIZATION_FAILED);

    CHECK(driver_calls.get_device_queue == 0);
    CHECK(driver_calls.get_device_queue2 == 1);
    CHECK(driver_calls.get_device_queue2_flags == VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT);
}

GFXRECON_END_NAMESPACE(graphics)
GFXRECON_END_NAMESPACE(gfxrecon)
