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

#ifndef GFXRECON_TESTAPP_DUMP_RESOURCES_OPTIONS_APP_H
#define GFXRECON_TESTAPP_DUMP_RESOURCES_OPTIONS_APP_H

#include <test_app_base.h>

#include <util/defines.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_options)

/**
 * @brief Records commands of every kind that gfxrecon-replay --dump-resources can dump, with resources that make
 *        each dumping option visible, so that the "DumpingOptions" of a single command can be tested.
 *
 * Everything is offscreen. The command buffers are recorded once and submitted in every frame. The app runs for
 * three frames and submits once in each, then waits for the submission with vkWaitForFences.
 *
 * P is the primary, W and R the secondaries it executes. The barriers and the commands that bind state are left
 * out:
 *
 *   P:  vkCmdCopyBufferToImage    staging -> texture, 2 mip levels x 2 array layers
 *       vkCmdCopyImage            texture mip level 0 -> texture copy, 2 array layers
 *       vkCmdCopyBuffer           staging -> staging copy
 *       vkCmdDispatch
 *       vkCmdDispatch
 *       vkCmdDispatch
 *       vkCmdBeginRenderPass      2 colour attachments and a depth attachment, cleared
 *       vkCmdDrawIndexed          left quad
 *       vkCmdDrawIndexed          right quad
 *       vkCmdDraw                 first triangle of the left quad
 *       vkCmdDrawIndexed          right quad
 *       vkCmdEndRenderPass
 *       vkCmdExecuteCommands([ W ])
 *       vkCmdBeginRenderPass
 *       vkCmdExecuteCommands([ R ])
 *       vkCmdEndRenderPass
 *
 *   W:  vkCmdDispatch
 *       vkCmdCopyBuffer           counters -> counters copy
 *
 *   R:  vkCmdDrawIndexed          left quad
 *
 * What the commands leave, so that a dump can be checked:
 *
 *  - Texture: every texel of mip level m, array layer l is (64 * (m + 1), 64 * (l + 1), 32, 128). The texture copy
 *    holds mip level 0 of it.
 *  - A dispatch adds one to each of the 256 counters and stores (16 * counter, 16 * x, 16 * y, 128) in texel (x, y)
 *    of mip level 0 of the storage image. Mip level 1 is never written and stays (0, 0, 0, 128). There are four
 *    dispatches in a frame, so after frame f (0, 1, 2) every counter is 4 * (f + 1).
 *  - A draw writes texel (0, 0) of mip level 0, array layer 0 of the texture, which is (64, 64, 32, 128), to colour
 *    attachment 0 and (255, 255, 255, 255) to colour attachment 1, over what it covers. The attachments are cleared
 *    to (0, 0, 0, 0) and (0, 0, 0, 255). The left quad is at depth 0.25, the right one at 0.75 and the depth
 *    attachment is cleared to 1.
 *
 * And what each dumping option needs:
 *
 *   Scale, ImageFormat, DumpRawImages    any of the images
 *   DumpSeparateAlpha                    every image has an alpha channel that is not 255 everywhere
 *   DumpAllImageSubresources             the texture (2 mip levels x 2 array layers), the storage image (2 mip levels)
 *   ColorAttachmentIndex, DumpDepth      the render pass has 2 colour attachments and a depth attachment
 *   DumpVertexIndexBuffer                the indexed draws use the index buffer, vkCmdDraw does not
 *   DumpUnusedVertexBindings             vertex binding 1 is bound, and no vertex attribute reads it
 *   DumpAllDescriptors                   a draw reads a uniform buffer and the texture, a dispatch writes the
 *                                        storage image and the counters
 *
 * After every submission the host checks the counters, the copy of the counters and the copy of the staging buffer.
 *
 * There are no acceleration structures, so DumpBuildAccelerationStructuresInputBuffers has nothing to show here.
 */
class App : public gfxrecon::test::TestAppBase
{
  private:
    struct Buffer
    {
        VkBuffer       buffer{ VK_NULL_HANDLE };
        VkDeviceMemory memory{ VK_NULL_HANDLE };

        // Only for the host visible buffers, mapped until cleanup
        void* mapped{ nullptr };
    };

    struct Image
    {
        VkImage        image{ VK_NULL_HANDLE };
        VkDeviceMemory memory{ VK_NULL_HANDLE };
        VkImageView    view{ VK_NULL_HANDLE };
    };

    static const uint32_t kColorAttachmentCount = 2;

    void configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig* test_config) override;
    void setup() override;
    bool frame(const int frame_num) override;
    void cleanup() override;

    void create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer);
    void destroy_buffer(Buffer* buffer);
    void create_image(VkFormat              format,
                      uint32_t              extent,
                      uint32_t              mip_levels,
                      uint32_t              array_layers,
                      VkImageUsageFlags     usage,
                      VkImageViewType       view_type,
                      VkImageAspectFlagBits aspect,
                      Image*                image);
    void destroy_image(Image* image);

    VkCommandBuffer allocate_command_buffer(VkCommandBufferLevel level);
    void            begin_primary(VkCommandBuffer command_buffer);
    void            begin_secondary(VkCommandBuffer command_buffer, bool inside_render_pass);
    void            end(VkCommandBuffer command_buffer);
    void            submit_and_wait(VkCommandBuffer command_buffer);

    void create_transfer_resources();
    void create_dispatch_resources();
    void create_draw_resources();
    void create_descriptor_sets();
    void create_compute_pipeline();
    void create_graphics_pipeline();
    void initialize_storage_image();
    void image_barrier(VkCommandBuffer      command_buffer,
                       const Image&         image,
                       VkImageLayout        old_layout,
                       VkImageLayout        new_layout,
                       VkAccessFlags        src_access,
                       VkAccessFlags        dst_access,
                       VkPipelineStageFlags src_stage,
                       VkPipelineStageFlags dst_stage);
    void dispatch_barrier(VkCommandBuffer command_buffer);
    void bind_compute_state(VkCommandBuffer command_buffer);
    void bind_graphics_state(VkCommandBuffer command_buffer);
    void begin_render_pass(VkCommandBuffer command_buffer, VkSubpassContents contents);
    void record_work_secondary();
    void record_render_secondary();
    void record_primary();
    void verify(const int frame_num);

    VkQueue       queue_{ VK_NULL_HANDLE };
    VkCommandPool command_pool_{ VK_NULL_HANDLE };
    VkFence       fence_{ VK_NULL_HANDLE };

    // The primary P and the secondaries W and R. All recorded once, in setup().
    VkCommandBuffer primary_{ VK_NULL_HANDLE };
    VkCommandBuffer work_secondary_{ VK_NULL_HANDLE };
    VkCommandBuffer render_secondary_{ VK_NULL_HANDLE };

    // Transfers: the texels of every mip level and array layer of the texture, written once by the host
    Buffer staging_;
    Buffer staging_copy_;
    Image  texture_;
    Image  texture_copy_;

    // Dispatches
    Image  storage_image_;
    Buffer counters_;
    Buffer counters_copy_;

    // Draws
    Buffer        uniform_buffer_;
    Buffer        vertices_;
    Buffer        unused_vertices_;
    Buffer        indices_;
    Image         color_attachments_[kColorAttachmentCount];
    Image         depth_attachment_;
    VkSampler     sampler_{ VK_NULL_HANDLE };
    VkRenderPass  render_pass_{ VK_NULL_HANDLE };
    VkFramebuffer framebuffer_{ VK_NULL_HANDLE };

    VkDescriptorPool      descriptor_pool_{ VK_NULL_HANDLE };
    VkDescriptorSetLayout compute_set_layout_{ VK_NULL_HANDLE };
    VkDescriptorSetLayout graphics_set_layout_{ VK_NULL_HANDLE };
    VkDescriptorSet       compute_set_{ VK_NULL_HANDLE };
    VkDescriptorSet       graphics_set_{ VK_NULL_HANDLE };
    VkPipelineLayout      compute_layout_{ VK_NULL_HANDLE };
    VkPipelineLayout      graphics_layout_{ VK_NULL_HANDLE };
    VkPipeline            compute_pipeline_{ VK_NULL_HANDLE };
    VkPipeline            graphics_pipeline_{ VK_NULL_HANDLE };
};

GFXRECON_END_NAMESPACE(dump_resources_options)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_DUMP_RESOURCES_OPTIONS_APP_H
