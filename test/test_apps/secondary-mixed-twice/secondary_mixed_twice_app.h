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

#ifndef GFXRECON_TESTAPP_SECONDARY_MIXED_TWICE_H
#define GFXRECON_TESTAPP_SECONDARY_MIXED_TWICE_H

#include <test_app_base.h>

#include <application/application.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(secondary_mixed_twice)

const size_t MAX_FRAMES_IN_FLIGHT = 2;

/**
 * A primary command buffer runs transfer commands, a dispatch and a draw call that come from two secondaries, mixed
 * with transfer commands of its own. The "work" secondary is executed twice, through two vkCmdExecuteCommands, with
 * different contents in the input buffer each time, and the "draw" secondary once, inside the render pass that the
 * primary begins between them:
 *
 *   work secondary:  vkCmdCopyBuffer   input -> data
 *                    vkCmdDispatch     data[i] += add + i    (add comes from a uniform buffer)
 *                    vkCmdCopyBuffer   data -> result
 *
 *   draw secondary:  vkCmdDraw         a triangle that covers the render target, blended additively
 *
 *   primary:         vkCmdCopyBuffer   seed[first half]  -> input
 *                    vkCmdExecuteCommands(work secondary)
 *                    vkCmdCopyBuffer   result -> snapshot[first half]
 *                    vkCmdBeginRenderPass
 *                    vkCmdExecuteCommands(draw secondary)
 *                    vkCmdEndRenderPass
 *                    vkCmdCopyBuffer   seed[second half] -> input
 *                    vkCmdExecuteCommands(work secondary)
 *                    vkCmdCopyBuffer   result -> snapshot[second half]
 *                    vkCmdCopyImageToBuffer   render target -> image readback
 *
 * All the command buffers are recorded every frame. The host writes the seed buffer before every submission:
 * element i holds ((execution + 1) << 24) | ((frame + 1) << 16) | (i << 8). After the submission the host reads the
 * snapshot and the image readback buffers back and checks them.
 *
 * This is the --dump-resources scenario where the commands dumped from one command buffer are of every kind and
 * come from several secondaries, one of which has several executions in the same submission, with a render pass
 * between them.
 */
class App : public test::TestAppBase
{
    struct Buffer
    {
        VkBuffer       buffer = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
        void*          mapped = nullptr; // Only for the host visible buffers, mapped until cleanup
    };

    VkQueue graphics_queue_;
    VkQueue present_queue_;

    VkCommandPool command_pools_[MAX_FRAMES_IN_FLIGHT];

    size_t current_frame_ = 0;

    test::Sync sync_;

    VkDescriptorPool descriptor_pool_ = VK_NULL_HANDLE;

    // The dispatch of the work secondary
    VkShaderModule        compute_shader_          = VK_NULL_HANDLE;
    VkDescriptorSetLayout compute_set_layout_      = VK_NULL_HANDLE;
    VkPipelineLayout      compute_pipeline_layout_ = VK_NULL_HANDLE;
    VkPipeline            compute_pipeline_        = VK_NULL_HANDLE;
    VkDescriptorSet       compute_set_             = VK_NULL_HANDLE;

    // The draw call of the draw secondary
    VkShaderModule        vertex_shader_            = VK_NULL_HANDLE;
    VkShaderModule        fragment_shader_          = VK_NULL_HANDLE;
    VkDescriptorSetLayout graphics_set_layout_      = VK_NULL_HANDLE;
    VkPipelineLayout      graphics_pipeline_layout_ = VK_NULL_HANDLE;
    VkPipeline            graphics_pipeline_        = VK_NULL_HANDLE;
    VkDescriptorSet       graphics_set_             = VK_NULL_HANDLE;

    // The offscreen render target the draw call renders to
    VkImage        render_target_        = VK_NULL_HANDLE;
    VkDeviceMemory render_target_memory_ = VK_NULL_HANDLE;
    VkImageView    render_target_view_   = VK_NULL_HANDLE;
    VkRenderPass   render_pass_          = VK_NULL_HANDLE;
    VkFramebuffer  framebuffer_          = VK_NULL_HANDLE;

    // Written by the host before every submission: what the input holds in each execution of the work secondary
    Buffer seed_;

    // The buffers the work secondary uses: what it copies to the storage buffer, the storage buffer the dispatch
    // updates in place, the value the dispatch adds, and where it copies the storage buffer to
    Buffer input_;
    Buffer data_;
    Buffer add_;
    Buffer result_;

    // The color the draw call adds to the render target
    Buffer color_;

    // The result after each execution of the work secondary and the render target, read back by the host
    Buffer snapshot_;
    Buffer image_readback_;

    void create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer);
    void destroy_buffer(Buffer* buffer);
    void create_buffers();
    void create_render_target();
    void create_descriptor_sets();
    void create_compute_pipeline();
    void create_graphics_pipeline();
    void initialize_buffers();
    void transfer_barrier(VkCommandBuffer command_buffer);
    void record_work_secondary(VkCommandBuffer secondary);
    void record_draw_secondary(VkCommandBuffer secondary);
    void record_primary(VkCommandBuffer primary,
                        VkCommandBuffer work_secondary,
                        VkCommandBuffer draw_secondary,
                        uint32_t        image_index);
    void write_seed(const int frame_num);
    void verify_results(const int frame_num);
    void cleanup() override;
    bool frame(const int frame_num) override;
    void setup() override;
};

GFXRECON_END_NAMESPACE(secondary_mixed_twice)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_SECONDARY_MIXED_TWICE_H
