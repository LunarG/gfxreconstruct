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

#ifndef GFXRECON_TESTAPP_TRANSFORM_FEEDBACK_BYTE_COUNT_H
#define GFXRECON_TESTAPP_TRANSFORM_FEEDBACK_BYTE_COUNT_H

#include <test_app_base.h>

#include <application/application.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(transform_feedback_byte_count)

const size_t MAX_FRAMES_IN_FLIGHT = 2;

/**
 * Every frame has two render passes. The first one captures, with transform feedback, the vertices of a number of
 * triangles that grows with the frame number; nothing is rasterized. The second one draws the captured vertices with
 * vkCmdDrawIndirectByteCountEXT into a small offscreen render target. Each triangle covers the whole render target
 * and is blended additively, so the render target tells how many triangles were drawn.
 *
 * Nothing the draw call consumes goes through host memory: its vertex count exists only in the counter buffer the
 * transform feedback wrote, and its vertices only in the transform feedback buffer.
 *
 * This is the --dump-resources scenario of a draw call whose vertex count has to be read back from the GPU: the
 * output json must report the byte count and the vertex count the draw call was executed with, and the vertex
 * buffer dump must hold exactly those vertices.
 *
 * With DrawLevel::kSecondary the draw call is recorded in a secondary command buffer that the second render pass
 * executes twice.
 */
class App : public test::TestAppBase
{
  public:
    // The level of the command buffer the vkCmdDrawIndirectByteCountEXT is recorded in
    enum class DrawLevel
    {
        kPrimary,
        kSecondary
    };

    explicit App(DrawLevel draw_level) : draw_level_(draw_level) {}

  private:
    DrawLevel draw_level_;

    VkQueue graphics_queue_;
    VkQueue present_queue_;

    VkCommandPool command_pools_[MAX_FRAMES_IN_FLIGHT];

    size_t current_frame_ = 0;

    test::Sync sync_;

    VkPhysicalDeviceTransformFeedbackFeaturesEXT transform_feedback_features_ = {};

    // The offscreen render target the captured triangles are blended into
    VkImage        render_target_        = VK_NULL_HANDLE;
    VkDeviceMemory render_target_memory_ = VK_NULL_HANDLE;
    VkImageView    render_target_view_   = VK_NULL_HANDLE;
    VkRenderPass   render_pass_          = VK_NULL_HANDLE;
    VkFramebuffer  framebuffer_          = VK_NULL_HANDLE;

    VkShaderModule   capture_vertex_shader_ = VK_NULL_HANDLE;
    VkShaderModule   draw_vertex_shader_    = VK_NULL_HANDLE;
    VkShaderModule   draw_fragment_shader_  = VK_NULL_HANDLE;
    VkPipelineLayout pipeline_layout_       = VK_NULL_HANDLE;

    // Generates the triangles and captures them with transform feedback. Rasterization is discarded.
    VkPipeline capture_pipeline_ = VK_NULL_HANDLE;

    // Draws the captured triangles
    VkPipeline draw_pipeline_ = VK_NULL_HANDLE;

    // The transform feedback buffer, which is the vertex buffer of the vkCmdDrawIndirectByteCountEXT
    VkBuffer       feedback_buffer_        = VK_NULL_HANDLE;
    VkDeviceMemory feedback_buffer_memory_ = VK_NULL_HANDLE;

    // The buffer the transform feedback leaves its byte count in
    VkBuffer       counter_buffer_        = VK_NULL_HANDLE;
    VkDeviceMemory counter_buffer_memory_ = VK_NULL_HANDLE;

    void create_render_target();
    void create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, VkBuffer* buffer, VkDeviceMemory* memory);
    void create_buffers();
    void create_graphics_pipelines();
    void record_draw(VkCommandBuffer command_buffer);

    void configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector,
                                            vkmock::TestConfig*) override;
    void configure_device_builder(test::DeviceBuilder&        device_builder,
                                  test::PhysicalDevice const& physical_device,
                                  vkmock::TestConfig*) override;

    void cleanup() override;
    bool frame(const int frame_num) override;
    void setup() override;
};

GFXRECON_END_NAMESPACE(transform_feedback_byte_count)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_TRANSFORM_FEEDBACK_BYTE_COUNT_H
