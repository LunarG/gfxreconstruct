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

#ifndef GFXRECON_TESTAPP_DUMP_RESOURCES_SNAPSHOT_H
#define GFXRECON_TESTAPP_DUMP_RESOURCES_SNAPSHOT_H

#include <test_app_base.h>

#include <application/application.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_snapshot)

const size_t MAX_FRAMES_IN_FLIGHT = 2;

/**
 * The --dump-resources scenario for "Resources": snapshots of the live buffers and images, taken right after a block
 * of the capture. Two buffers and an image go through a known sequence of contents, so that a snapshot taken at any
 * point of it can be checked against what the commands before that point left.
 *
 * Every frame records and submits a secondary and a primary. In frame f (0, 1, 2) the element of a buffer written
 * by step s holds VALUE(f, s) = ((f + 1) << 24) | (s << 16) | 0xABCD, and the image is cleared to
 * COLOR(f, n) = R: (f + 1) * 16, G: n * 64, B: 0, A: 255.
 *
 *   secondary:   S1  vkCmdFillBuffer        b = VALUE(f, 3)
 *                S2  vkCmdPipelineBarrier
 *                S3  vkCmdFillBuffer        a = VALUE(f, 4)
 *
 *   primary:     P1  vkCmdFillBuffer        a = VALUE(f, 1)
 *                P2  vkCmdPipelineBarrier
 *                P3  vkCmdCopyBuffer        a -> b
 *                P4  vkCmdPipelineBarrier
 *                P5  vkCmdFillBuffer        a = VALUE(f, 2)
 *                P6  vkCmdPipelineBarrier   image: UNDEFINED -> TRANSFER_DST_OPTIMAL
 *                P7  vkCmdClearColorImage   mip 0 = COLOR(f, 1)
 *                P8  vkCmdClearColorImage   mip 1 = COLOR(f, 2)
 *                P9  vkCmdPipelineBarrier   mip 0: TRANSFER_DST_OPTIMAL -> TRANSFER_SRC_OPTIMAL
 *                P10 vkCmdPipelineBarrier   mip 0 and mip 1 -> SHADER_READ_ONLY_OPTIMAL
 *                P11 vkCmdExecuteCommands(secondary)
 *                P12 vkCmdPipelineBarrier
 *                P13 vkCmdBeginRenderPass   clears mip 0 to COLOR(f, 3)
 *                P14 vkCmdSetViewport
 *                P15 vkCmdEndRenderPass
 *                P16 vkCmdCopyBuffer        a -> readback[first half]
 *                P17 vkCmdCopyBuffer        b -> readback[second half]
 *
 * What a snapshot must show, right after:
 *
 *   P3    a = VALUE(f, 1), b = VALUE(f, 1)
 *   P9    a = VALUE(f, 2), b = VALUE(f, 1); the image is skipped: its two mip levels are in different layouts
 *   P10   a = VALUE(f, 2), b = VALUE(f, 1), mip 0 = COLOR(f, 1), mip 1 = COLOR(f, 2)
 *   S1    a = VALUE(f, 2), b = VALUE(f, 3), image as after P10 (the snapshot is taken inside the secondary)
 *   P14   nothing: the command is inside a render pass instance
 *   P15   a = VALUE(f, 4), b = VALUE(f, 3), mip 0 = COLOR(f, 3), mip 1 = COLOR(f, 2)
 *   the vkWaitForFences that follows the submission (not recorded in a command buffer):
 *         as after P15, and readback = a followed by b
 *
 * The primary is submitted together with a command buffer of the frame's own, listed before it, that prepares the
 * swapchain image for presentation:
 *
 *   transition:  T1  vkCmdPipelineBarrier   swapchain image: UNDEFINED -> TRANSFER_DST_OPTIMAL
 *                T2  vkCmdClearColorImage   swapchain image = red, green or blue, for f % 3 = 0, 1, 2
 *                T3  vkCmdPipelineBarrier   swapchain image: TRANSFER_DST_OPTIMAL -> PRESENT_SRC_KHR
 *
 * So every snapshot of the primary also finds the swapchain image of the frame cleared, by a command buffer of the
 * same submission. After the submission the host reads the readback buffer and checks it.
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

    // Reset every frame. The command buffers are allocated once and recorded every frame.
    VkCommandPool   command_pools_[MAX_FRAMES_IN_FLIGHT];
    VkCommandBuffer present_transitions_[MAX_FRAMES_IN_FLIGHT];
    VkCommandBuffer secondaries_[MAX_FRAMES_IN_FLIGHT];
    VkCommandBuffer primaries_[MAX_FRAMES_IN_FLIGHT];

    size_t current_frame_ = 0;

    test::Sync sync_;

    // The buffers the commands write
    Buffer a_;
    Buffer b_;

    // a and b as the primary leaves them, read back by the host
    Buffer readback_;

    // Two mip levels, cleared by the primary. The first one is also the attachment of the render pass.
    VkImage        image_           = VK_NULL_HANDLE;
    VkDeviceMemory image_memory_    = VK_NULL_HANDLE;
    VkImageView    attachment_view_ = VK_NULL_HANDLE;
    VkRenderPass   render_pass_     = VK_NULL_HANDLE;
    VkFramebuffer  framebuffer_     = VK_NULL_HANDLE;

    void create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer);
    void destroy_buffer(Buffer* buffer);
    void create_buffers();
    void create_image();
    void create_render_pass();
    void allocate_command_buffers();
    void transfer_barrier(VkCommandBuffer command_buffer);
    void record_present_transition(VkCommandBuffer command_buffer, VkImage swapchain_image, const int frame_num);
    void record_secondary(VkCommandBuffer command_buffer, const int frame_num);
    void record_primary(VkCommandBuffer command_buffer, VkCommandBuffer secondary, const int frame_num);
    void verify_readback(const int frame_num);
    void cleanup() override;
    bool frame(const int frame_num) override;
    void setup() override;
    void configure_swapchain_builder(test::SwapchainBuilder& swapchain_builder, vkmock::TestConfig*) override;
};

GFXRECON_END_NAMESPACE(dump_resources_snapshot)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_DUMP_RESOURCES_SNAPSHOT_H
