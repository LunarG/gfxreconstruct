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

#ifndef GFXRECON_TESTAPP_DUMP_RESOURCES_POSITION_APP_H
#define GFXRECON_TESTAPP_DUMP_RESOURCES_POSITION_APP_H

#include <test_app_base.h>

#include <util/defines.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_position)

/**
 * @brief Lists the same command buffer more than once in a vkQueueSubmit, or the same secondary more than once in a
 *        vkCmdExecuteCommands, so that gfxrecon-replay --dump-resources can be asked for a "Position".
 *
 * Everything is offscreen and every command buffer is recorded once, with SIMULTANEOUS_USE where it is listed more
 * than once. Each execution of a command leaves a mark that a dump can be checked against:
 *
 *  - A draw covers the whole colour target and adds kColorStep to one colour channel. The channel says which draw
 *    it was, the value how many times that draw has run.
 *  - A dispatch adds one to every element of a counter buffer. Each dispatch command has a counter buffer of its
 *    own, so the buffer reads how many times that dispatch has run.
 *  - A copy (vkCmdCopyBuffer) follows a dispatch and copies its counter buffer into a buffer of its own. That
 *    buffer reads how many times the dispatch had run when the copy last ran, and right before the copy runs it
 *    still reads one less.
 *
 * The app runs for two frames and submits once in each.
 *
 * Primary scenarios. P is the command buffer that is listed more than once, Q another one that is listed once:
 *
 *   both frames: vkQueueSubmit(pSubmits[0].pCommandBuffers = [ P, Q, P ], pSubmits[1].pCommandBuffers = [ P ])
 *
 *   kPrimaryDraw       P: render pass { draw red }, dispatch counter 0, render pass { draw green }
 *                      Q: render pass { draw blue }
 *   kPrimaryDispatch   P: dispatch counter 0, dispatch counter 1
 *                      Q: dispatch counter 2
 *
 * Secondary scenarios. A and B are secondaries, P the primary that executes them:
 *
 *   frame 0: vkQueueSubmit(pSubmits[0].pCommandBuffers = [ P ])
 *   frame 1: vkQueueSubmit(pSubmits[0].pCommandBuffers = [ P, P ])
 *
 *   kSecondaryDraw     A: draw red                                 B: draw green
 *                      P: render pass { vkCmdExecuteCommands([ A, B, A, A ]), vkCmdExecuteCommands([ B, A ]) },
 *                         render pass { draw blue }
 *   kSecondaryDispatch A: dispatch counter 0                       B: dispatch counter 1
 *                      P: vkCmdExecuteCommands([ A, B, A, A ]), dispatch counter 2, vkCmdExecuteCommands([ B, A ])
 *   kSecondaryTransfer A: dispatch counter 0, copy counter 0       B: dispatch counter 1, copy counter 1
 *                      P: vkCmdExecuteCommands([ A, B, A, A ]), dispatch counter 2, copy counter 2,
 *                         vkCmdExecuteCommands([ B, A ])
 */
class App : public gfxrecon::test::TestAppBase
{
  public:
    enum class Scenario
    {
        kPrimaryDraw,
        kPrimaryDispatch,
        kSecondaryDraw,
        kSecondaryDispatch,
        kSecondaryTransfer
    };

    explicit App(Scenario scenario) : scenario_(scenario) {}

  private:
    // The colour channel a draw adds to
    enum Channel : uint32_t
    {
        kRed = 0,
        kGreen,
        kBlue,
        kChannelCount
    };

    static const uint32_t kCounterBufferCount = 3;

    struct Counters
    {
        VkBuffer        buffer{ VK_NULL_HANDLE };
        VkDeviceMemory  memory{ VK_NULL_HANDLE };
        VkDescriptorSet descriptor_set{ VK_NULL_HANDLE };
    };

    // The destination of the copy of a counter buffer
    struct CountersCopy
    {
        VkBuffer       buffer{ VK_NULL_HANDLE };
        VkDeviceMemory memory{ VK_NULL_HANDLE };
    };

    void configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig* test_config) override;
    void setup() override;
    bool frame(const int frame_num) override;
    void cleanup() override;

    bool uses_draws() const { return scenario_ == Scenario::kPrimaryDraw || scenario_ == Scenario::kSecondaryDraw; }
    bool uses_dispatches() const { return scenario_ != Scenario::kSecondaryDraw; }
    bool uses_copies() const { return scenario_ == Scenario::kSecondaryTransfer; }
    bool uses_secondaries() const
    {
        return scenario_ == Scenario::kSecondaryDraw || scenario_ == Scenario::kSecondaryDispatch ||
               scenario_ == Scenario::kSecondaryTransfer;
    }

    void create_color_target();
    void create_render_pass();
    void create_graphics_pipelines();
    void create_counters();
    void create_counters_copies();
    void create_compute_pipeline();
    void clear_color_target();

    VkCommandBuffer allocate_command_buffer(VkCommandBufferLevel level);
    void            begin_primary(VkCommandBuffer command_buffer, VkCommandBufferUsageFlags usage);
    void begin_secondary(VkCommandBuffer command_buffer, VkCommandBufferUsageFlags usage, bool inside_render_pass);
    void end(VkCommandBuffer command_buffer);

    void begin_render_pass(VkCommandBuffer command_buffer, VkSubpassContents contents);
    void draw(VkCommandBuffer command_buffer, Channel channel);
    void dispatch(VkCommandBuffer command_buffer, uint32_t counters);
    void copy_counters(VkCommandBuffer command_buffer, uint32_t counters);

    void record_primary_draw();
    void record_primary_dispatch();
    void record_secondary_draw();
    void record_secondary_dispatch();
    void record_secondary_transfer();

    Scenario scenario_;

    VkQueue       queue_{ VK_NULL_HANDLE };
    VkCommandPool command_pool_{ VK_NULL_HANDLE };

    // Draws
    VkImage          color_image_{ VK_NULL_HANDLE };
    VkDeviceMemory   color_memory_{ VK_NULL_HANDLE };
    VkImageView      color_view_{ VK_NULL_HANDLE };
    VkRenderPass     render_pass_{ VK_NULL_HANDLE };
    VkFramebuffer    framebuffer_{ VK_NULL_HANDLE };
    VkPipelineLayout graphics_layout_{ VK_NULL_HANDLE };
    VkPipeline       graphics_pipelines_[kChannelCount] = {};

    // Dispatches
    Counters              counters_[kCounterBufferCount];
    VkDescriptorSetLayout counters_layout_{ VK_NULL_HANDLE };
    VkDescriptorPool      descriptor_pool_{ VK_NULL_HANDLE };
    VkPipelineLayout      compute_layout_{ VK_NULL_HANDLE };
    VkPipeline            compute_pipeline_{ VK_NULL_HANDLE };

    // Copies: counters_copies_[i] is the destination of the copy of counters_[i]
    CountersCopy counters_copies_[kCounterBufferCount];

    // P and Q of the scenario, and the secondaries A and B. All recorded once, in setup().
    VkCommandBuffer repeated_{ VK_NULL_HANDLE };
    VkCommandBuffer other_{ VK_NULL_HANDLE };
    VkCommandBuffer secondary_a_{ VK_NULL_HANDLE };
    VkCommandBuffer secondary_b_{ VK_NULL_HANDLE };
};

GFXRECON_END_NAMESPACE(dump_resources_position)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_DUMP_RESOURCES_POSITION_APP_H
