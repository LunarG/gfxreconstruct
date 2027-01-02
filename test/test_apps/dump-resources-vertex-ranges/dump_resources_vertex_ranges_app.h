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

#ifndef GFXRECON_TESTAPP_DUMP_RESOURCES_VERTEX_RANGES_H
#define GFXRECON_TESTAPP_DUMP_RESOURCES_VERTEX_RANGES_H

#include <test_app_base.h>

#include <application/application.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_vertex_ranges)

const size_t MAX_FRAMES_IN_FLIGHT = 2;

// Every frame draws the same quads with different kinds of draw calls, all in one render pass. The vertex buffer has
// 5 quads of 6 vertices each. The instance buffer has 5 colors.
//
// This is a --dump-resources scenario for the part of the vertex buffers that is dumped for each draw call. The size
// and offset that the output json must report are these:
//
//   Draw call                                                vertices        instances       indices
//                                                            offset  size    offset  size    size
//   1. vkCmdDrawIndirect, one command per quad                    0   240         0    16
//   2. vkCmdDrawIndirect, quads 1 to 3 and empty commands        48   144        16    48
//   3. vkCmdDrawIndirectCount, the first 2 commands of 2         48    96        16    48
//   4. vkCmdDrawIndexedIndirect, same quads as 2                 48   144        16    48      48
//   5. vkCmdDrawIndexedIndirectCount, same quads as 3            48    96        16    48      24
//   6. vkCmdDrawIndexed, indexCount is zero                  nothing
//   7. vkCmdDrawIndexed, instanceCount is zero               nothing
//   8. vkCmdDraw after vkCmdBindVertexBuffers2                   96   144        32    48
//   9. vkCmdDrawIndirect after vkCmdBindVertexBuffers2           96   144        32    48
class App : public test::TestAppBase
{
  private:
    struct Buffer
    {
        VkBuffer       buffer = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
    };

    VkQueue graphics_queue_;
    VkQueue present_queue_;

    VkCommandPool command_pools_[MAX_FRAMES_IN_FLIGHT];

    size_t current_frame_ = 0;

    test::Sync sync_;

    // The offscreen render target of all draw calls
    VkImage        render_target_        = VK_NULL_HANDLE;
    VkDeviceMemory render_target_memory_ = VK_NULL_HANDLE;
    VkImageView    render_target_view_   = VK_NULL_HANDLE;
    VkRenderPass   render_pass_          = VK_NULL_HANDLE;
    VkFramebuffer  framebuffer_          = VK_NULL_HANDLE;

    VkShaderModule   vertex_shader_   = VK_NULL_HANDLE;
    VkShaderModule   fragment_shader_ = VK_NULL_HANDLE;
    VkPipelineLayout pipeline_layout_ = VK_NULL_HANDLE;

    // Gets the strides of the vertex buffers from the pipeline
    VkPipeline static_stride_pipeline_ = VK_NULL_HANDLE;

    // Gets the strides of the vertex buffers from vkCmdBindVertexBuffers2
    VkPipeline dynamic_stride_pipeline_ = VK_NULL_HANDLE;

    Buffer vertex_buffer_;
    Buffer instance_buffer_;
    Buffer index_buffer_;

    // Indirect commands and draw count
    Buffer indirect_buffer_;

    void create_render_target();
    void create_buffer(const void* data, VkDeviceSize size, VkBufferUsageFlags usage, Buffer* buffer);
    void destroy_buffer(Buffer* buffer);
    void create_buffers();
    void create_graphics_pipelines();
    void record_draws(VkCommandBuffer command_buffer);

    void configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig*) override;
    void configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector,
                                            vkmock::TestConfig*) override;

    void cleanup() override;
    bool frame(const int frame_num) override;
    void setup() override;
};

GFXRECON_END_NAMESPACE(dump_resources_vertex_ranges)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_DUMP_RESOURCES_VERTEX_RANGES_H
