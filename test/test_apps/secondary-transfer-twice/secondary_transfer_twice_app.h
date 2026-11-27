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

#ifndef GFXRECON_TESTAPP_SECONDARY_TRANSFER_TWICE_H
#define GFXRECON_TESTAPP_SECONDARY_TRANSFER_TWICE_H

#include <test_app_base.h>

#include <application/application.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(secondary_transfer_twice)

const size_t MAX_FRAMES_IN_FLIGHT = 2;

/**
 * A secondary command buffer that holds two transfer commands is executed twice by the same primary, through two
 * vkCmdExecuteCommands, with different contents in the source buffer each time:
 *
 *   secondary:  vkCmdCopyBuffer      source -> destination   (two regions)
 *               vkCmdCopyBuffer2KHR  source -> destination   (one region)
 *
 *   primary:    vkCmdCopyBuffer      seed[first half]  -> source
 *               vkCmdExecuteCommands(secondary)
 *               vkCmdCopyBuffer      destination -> snapshot[first half]
 *               vkCmdCopyBuffer      seed[second half] -> source
 *               vkCmdExecuteCommands(secondary)
 *               vkCmdCopyBuffer      destination -> snapshot[second half]
 *
 * Both command buffers are recorded once, in setup, and the primary is submitted every frame, together with a
 * command buffer of the frame's own that prepares the swapchain image for presentation. The host writes the seed
 * buffer before every submission: source element i holds ((execution + 1) << 24) | ((frame + 1) << 16) | i, so what
 * a transfer command wrote tells which execution and which frame it comes from. After the submission the host reads
 * the snapshot buffer back and checks it.
 *
 * This is the --dump-resources scenario where a transfer command of a secondary has several executions in the same
 * submission: each one must get its own entry in the output json, tagged with its vkCmdExecuteCommands, with the
 * contents its destination had right before and right after that execution.
 */
class App : public test::TestAppBase
{
    struct Buffer
    {
        VkBuffer       buffer = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
        uint32_t*      mapped = nullptr; // Only for the host visible buffers, mapped until cleanup
    };

    VkQueue graphics_queue_;
    VkQueue present_queue_;

    // Reset every frame: they only hold the command buffer that prepares the swapchain image
    VkCommandPool command_pools_[MAX_FRAMES_IN_FLIGHT];

    // Never reset: holds the secondary and the primary, which are recorded once
    VkCommandPool   recorded_once_pool_ = VK_NULL_HANDLE;
    VkCommandBuffer secondary_          = VK_NULL_HANDLE;
    VkCommandBuffer primary_            = VK_NULL_HANDLE;

    size_t current_frame_ = 0;

    test::Sync sync_;

    // Written by the host before every submission: what the source holds in each execution
    Buffer seed_;

    // The buffers the transfer commands of the secondary read from and write to
    Buffer source_;
    Buffer destination_;

    // The destination after each execution, read back by the host
    Buffer snapshot_;

    void create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer);
    void destroy_buffer(Buffer* buffer);
    void create_buffers();
    void initialize_buffers();
    void transfer_barrier(VkCommandBuffer command_buffer);
    void record_secondary();
    void record_primary();
    void write_seed(const int frame_num);
    void verify_snapshot(const int frame_num);
    void cleanup() override;
    bool frame(const int frame_num) override;
    void setup() override;
    void configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector,
                                            vkmock::TestConfig*) override;
};

GFXRECON_END_NAMESPACE(secondary_transfer_twice)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_SECONDARY_TRANSFER_TWICE_H
