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

#ifndef GFXRECON_TESTAPP_SECONDARY_TRANSFER_IMAGES_TWICE_H
#define GFXRECON_TESTAPP_SECONDARY_TRANSFER_IMAGES_TWICE_H

#include <test_app_base.h>

#include <application/application.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(secondary_transfer_images_twice)

const size_t MAX_FRAMES_IN_FLIGHT = 2;

/**
 * A secondary command buffer that holds one transfer command of every kind with an image in it is executed twice by
 * the same primary, through two vkCmdExecuteCommands, with different texels in the upload buffer each time:
 *
 *   secondary:  vkCmdCopyBufferToImage       upload -> texture          (two regions: mip 0 and mip 1)
 *               vkCmdBlitImage               texture mip 0 -> blit target (scaled up, nearest)
 *               vkCmdCopyImage               texture -> array image     (two regions: mip 0 to layer 1, and mip 1 to
 *                                                                        a rectangle of layer 0)
 *               vkCmdCopyImageToBuffer       array image -> readback    (two regions: layer 1, and that rectangle)
 *               vkCmdCopyImageToBuffer2KHR   blit target -> readback
 *
 *   primary:    vkCmdCopyBuffer       seed[first half]  -> upload
 *               vkCmdExecuteCommands(secondary)
 *               vkCmdCopyBuffer       readback -> snapshot[first half]
 *               vkCmdCopyBuffer       seed[second half] -> upload
 *               vkCmdExecuteCommands(secondary)
 *               vkCmdCopyBuffer       readback -> snapshot[second half]
 *
 * The secondary transitions the images between the layouts its commands need and leaves them as it found them, so
 * it can be executed again. Both command buffers are recorded every frame. The host writes the seed buffer before
 * every submission: the red and green components of a texel tell where it is and the blue one which execution and
 * which frame it was uploaded in. After the submission the host reads the snapshot buffer back and checks it.
 *
 * This is the --dump-resources scenario where the transfer commands of a secondary with image destinations have
 * several executions in the same submission: for each execution, each destination must be dumped with what it
 * held right before and right after the command, in the layout the command uses it in.
 */
class App : public test::TestAppBase
{
    struct Buffer
    {
        VkBuffer       buffer = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
        uint8_t*       mapped = nullptr; // Only for the host visible buffers, mapped until cleanup
    };

    struct Image
    {
        VkImage        image  = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
    };

    VkQueue graphics_queue_;
    VkQueue present_queue_;

    VkCommandPool command_pools_[MAX_FRAMES_IN_FLIGHT];

    size_t current_frame_ = 0;

    test::Sync sync_;

    // Written by the host before every submission: the texels of the two mip levels for each execution
    Buffer seed_;

    // What vkCmdCopyBufferToImage reads from. The primary fills it from the seed before each execution.
    Buffer upload_;

    // The images the transfer commands of the secondary write to
    Image texture_;
    Image blit_target_;
    Image array_image_;

    // What the vkCmdCopyImageToBuffer commands write to, and its contents after each execution, read back by the host
    Buffer readback_;
    Buffer snapshot_;

    void create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer);
    void destroy_buffer(Buffer* buffer);
    void create_image(uint32_t size, uint32_t mip_levels, uint32_t array_layers, Image* image);
    void destroy_image(Image* image);
    void create_resources();
    void initialize_resources();
    void transfer_barrier(VkCommandBuffer command_buffer);
    void
    image_barrier(VkCommandBuffer command_buffer, VkImage image, VkImageLayout old_layout, VkImageLayout new_layout);
    void record_secondary(VkCommandBuffer secondary);
    void record_primary(VkCommandBuffer primary, VkCommandBuffer secondary, uint32_t image_index);
    void write_seed(const int frame_num);
    void verify_snapshot(const int frame_num);
    void cleanup() override;
    bool frame(const int frame_num) override;
    void setup() override;
    void configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector,
                                            vkmock::TestConfig*) override;
};

GFXRECON_END_NAMESPACE(secondary_transfer_images_twice)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_SECONDARY_TRANSFER_IMAGES_TWICE_H
