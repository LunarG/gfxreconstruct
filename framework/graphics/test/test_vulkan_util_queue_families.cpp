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

#include "graphics/vulkan_util.h"

#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(graphics)

namespace
{

constexpr uint32_t kGraphics     = 0; // graphics, compute and transfer
constexpr uint32_t kCompute      = 1; // compute and transfer
constexpr uint32_t kTransfer     = 2; // transfer only
constexpr uint32_t kNotEnabled   = 3; // a graphics family of the physical device that the device did not enable
constexpr uint32_t kVideo        = 4; // enabled, but cannot copy
constexpr uint32_t kOutOfRange   = 9;
constexpr uint32_t kNoneSuitable = VK_QUEUE_FAMILY_IGNORED;

VulkanQueueFamilyFlags MakeFamilies()
{
    VulkanQueueFamilyFlags families;
    families.queue_family_index_enabled              = std::vector<bool>(kVideo + 1, true);
    families.queue_family_index_enabled[kNotEnabled] = false;

    families.queue_family_properties_flags[kGraphics] =
        VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
    families.queue_family_properties_flags[kCompute]    = VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
    families.queue_family_properties_flags[kTransfer]   = VK_QUEUE_TRANSFER_BIT;
    families.queue_family_properties_flags[kNotEnabled] = VK_QUEUE_GRAPHICS_BIT;
    families.queue_family_properties_flags[kVideo]      = VK_QUEUE_VIDEO_DECODE_BIT_KHR;

    return families;
}

} // namespace

TEST_CASE("GetConcurrentQueueFamilyIndices reads the queue families of concurrent resources only",
          "[vulkan-util][queue-families]")
{
    const uint32_t indices[] = { kCompute, kTransfer };

    CHECK(GetConcurrentQueueFamilyIndices(VK_SHARING_MODE_CONCURRENT, 2, indices) ==
          std::vector<uint32_t>{ kCompute, kTransfer });

    // The queue families of an exclusive resource are ignored, and so is a pointer that cannot be read.
    CHECK(GetConcurrentQueueFamilyIndices(VK_SHARING_MODE_EXCLUSIVE, 2, indices).empty());
    CHECK(
        GetConcurrentQueueFamilyIndices(VK_SHARING_MODE_EXCLUSIVE, 2, reinterpret_cast<const uint32_t*>(0x1)).empty());

    CHECK(GetConcurrentQueueFamilyIndices(VK_SHARING_MODE_CONCURRENT, 0, indices).empty());
    CHECK(GetConcurrentQueueFamilyIndices(VK_SHARING_MODE_CONCURRENT, 2, nullptr).empty());
}

TEST_CASE("QueueFamilySupportsGraphics requires an enabled graphics family", "[vulkan-util][queue-families]")
{
    const VulkanQueueFamilyFlags families = MakeFamilies();

    CHECK(QueueFamilySupportsGraphics(families, kGraphics));
    CHECK_FALSE(QueueFamilySupportsGraphics(families, kCompute));
    CHECK_FALSE(QueueFamilySupportsGraphics(families, kNotEnabled));
    CHECK_FALSE(QueueFamilySupportsGraphics(families, kOutOfRange));
    CHECK_FALSE(QueueFamilySupportsGraphics(families, VK_QUEUE_FAMILY_IGNORED));
}

TEST_CASE("FindResourceQueueFamilyIndex keeps the default family for a resource with no restriction",
          "[vulkan-util][queue-families]")
{
    const VulkanQueueFamilyFlags families = MakeFamilies();

    CHECK(FindResourceQueueFamilyIndex(families, {}, kGraphics) == kGraphics);
    CHECK(FindResourceQueueFamilyIndex(families, {}, kTransfer) == kTransfer);
    CHECK(FindResourceQueueFamilyIndex(families, {}, kNoneSuitable) == kNoneSuitable);
}

TEST_CASE("FindResourceQueueFamilyIndex keeps the default family when the resource was created with it",
          "[vulkan-util][queue-families]")
{
    const VulkanQueueFamilyFlags families = MakeFamilies();
    const std::vector<uint32_t>  resource = { kTransfer, kGraphics };

    CHECK(FindResourceQueueFamilyIndex(families, resource, kGraphics) == kGraphics);
    CHECK(FindResourceQueueFamilyIndex(families, resource, kTransfer) == kTransfer);
}

TEST_CASE("FindResourceQueueFamilyIndex picks a family of the resource when the default is not one of them",
          "[vulkan-util][queue-families]")
{
    const VulkanQueueFamilyFlags families = MakeFamilies();

    SECTION("the family that supports the most comes first, whatever the order of the resource")
    {
        CHECK(FindResourceQueueFamilyIndex(families, std::vector<uint32_t>{ kTransfer, kCompute }, kGraphics) ==
              kCompute);
        CHECK(FindResourceQueueFamilyIndex(families, std::vector<uint32_t>{ kTransfer, kCompute, kGraphics }, kVideo) ==
              kGraphics);
        CHECK(FindResourceQueueFamilyIndex(families, std::vector<uint32_t>{ kVideo, kTransfer }, kGraphics) ==
              kTransfer);
    }

    SECTION("a family that the device did not enable is never picked")
    {
        CHECK(FindResourceQueueFamilyIndex(families, std::vector<uint32_t>{ kNotEnabled, kTransfer }, kGraphics) ==
              kTransfer);
        CHECK(FindResourceQueueFamilyIndex(families, std::vector<uint32_t>{ kOutOfRange, kCompute }, kGraphics) ==
              kCompute);
    }

    SECTION("no family when none of the resource can copy")
    {
        CHECK(FindResourceQueueFamilyIndex(families, std::vector<uint32_t>{ kNotEnabled, kVideo }, kGraphics) ==
              kNoneSuitable);
        CHECK(FindResourceQueueFamilyIndex(families, std::vector<uint32_t>{ kNotEnabled, kOutOfRange }, kGraphics) ==
              kNoneSuitable);
    }
}

GFXRECON_END_NAMESPACE(graphics)
GFXRECON_END_NAMESPACE(gfxrecon)
