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

#ifndef GFXRECON_TESTAPP_DUMP_RESOURCES_PUSH_DESCRIPTORS_APP_H
#define GFXRECON_TESTAPP_DUMP_RESOURCES_PUSH_DESCRIPTORS_APP_H

#include <test_app_base.h>

#include <util/defines.h>

#include <string>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_push_descriptors)

/**
 * @brief Pushes descriptors with update templates, for gfxrecon-replay --dump-resources.
 *
 * Everything is offscreen. The commands of a scenario share one pipeline and one command buffer. Before each
 * command some descriptors are pushed, either all of them (full) or only a few (partial). After a partial push the
 * rest of the descriptors are still the ones pushed earlier.
 *
 * The draw and dispatch scenarios have one frame. The trace rays scenario has two identical ones and the second is
 * the one to dump.
 *
 * Draw scenario. Needs Vulkan 1.4 because it also uses the core entry points. One render pass with five draws, and
 * each draw overwrites the whole render target with a color that tells which descriptors it used. All push
 * descriptors are in set 0: binding 0 is an array of two uniform buffers (U), binding 1 a sampler, binding 2 a
 * sampled image (I) and binding 3 a uniform texel buffer (T). Colors are in units of 16 / 255:
 *
 *   draw  pushed with                             pushed           descriptors used    color
 *   0     vkCmdPushDescriptorSetWithTemplateKHR   full             U0, U1, I0, T0      (1, 2, 5)
 *   1     vkCmdPushDescriptorSetWithTemplate2KHR  binding 0 [1]    U0, U2, I0, T0      (1, 3, 5)
 *   2     vkCmdPushDescriptorSetWithTemplate      full             U3, U4, I1, T1      (4, 5, 10)
 *   3     vkCmdPushDescriptorSetWithTemplate2     binding 0 [1]    U3, U5, I1, T1      (4, 6, 10)
 *   4     vkCmdPushDescriptorSetKHR               binding 0 [0]    U6, U5, I1, T1      (7, 6, 10)
 *
 * Dispatch scenario. Set 0 is a normal descriptor set, written with vkUpdateDescriptorSetWithTemplate. Its only
 * binding is a uniform buffer with the number 32. Set 1 has the push descriptors: binding 0 is the input buffer
 * (N), binding 1 the output buffer (O), binding 2 a storage image (I) and binding 3 a storage texel buffer (T).
 * Element i of N0 is i and of N1 is i + 64. A dispatch writes input + 32 to O and to the red of I and
 * input + 33 to T:
 *
 *   dispatch  pushed with                             pushed           descriptors used    O[i]
 *   0         vkCmdPushDescriptorSetWithTemplateKHR   full             N0, O0, I0, T0      i + 32
 *   1         vkCmdPushDescriptorSetWithTemplate2KHR  bindings 0, 1    N1, O1, I0, T0      i + 96
 *   2         vkCmdPushDescriptorSetWithTemplateKHR   full             N0, O2, I1, T1      i + 32
 *
 * Trace rays scenario. All push descriptors are in set 0: binding 0 is a top level acceleration structure (A) and
 * binding 1 the output buffer (O). Eight rays are traced. The triangle of A0 is hit by the first four and the
 * triangle of A1 by the last four. O[i] is one if ray i hits:
 *
 *   trace rays  pushed with                             pushed       descriptors used    O
 *   0           vkCmdPushDescriptorSetWithTemplateKHR   full         A0, O0              1 1 1 1 0 0 0 0
 *   1           vkCmdPushDescriptorSetWithTemplate2KHR  binding 1    A0, O1              1 1 1 1 0 0 0 0
 *   2           vkCmdPushDescriptorSetWithTemplateKHR   full         A1, O2              0 0 0 0 1 1 1 1
 *
 * The output buffers of the dispatch and trace rays scenarios are checked at the end.
 */
class App : public gfxrecon::test::TestAppBase
{
  public:
    enum class Scenario
    {
        kDraw,
        kDispatch,
        kTraceRays
    };

    explicit App(Scenario scenario) : scenario_(scenario) {}

  private:
    enum class EntryPoint
    {
        kTemplate,
        kTemplateKHR,
        kTemplate2,
        kTemplate2KHR
    };

    struct Buffer
    {
        VkBuffer       buffer{ VK_NULL_HANDLE };
        VkDeviceMemory memory{ VK_NULL_HANDLE };
        VkBufferView   view{ VK_NULL_HANDLE };

        // Null when the memory is not host visible
        void* mapped{ nullptr };
    };

    struct Image
    {
        VkImage        image{ VK_NULL_HANDLE };
        VkDeviceMemory memory{ VK_NULL_HANDLE };
        VkImageView    view{ VK_NULL_HANDLE };
    };

    struct AccelerationStructure
    {
        VkAccelerationStructureKHR handle{ VK_NULL_HANDLE };
        Buffer                     storage;
        Buffer                     scratch;
        VkDeviceAddress            scratch_address{ 0 };
    };

    // The number of each resource in the tables above
    static const uint32_t kDrawUniformCount     = 7;
    static const uint32_t kImageCount           = 2;
    static const uint32_t kTexelBufferCount     = 2;
    static const uint32_t kDispatchInputCount   = 2;
    static const uint32_t kOutputCount          = 3;
    static const uint32_t kTopLevelCount        = 2;
    static const uint32_t kRayTracingGroupCount = 3;

    void configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig* test_config) override;
    void configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector,
                                            vkmock::TestConfig*           test_config) override;
    void setup() override;
    bool frame(const int frame_num) override;
    void cleanup() override;

    VkShaderModule load_shader(const std::string& name);

    void create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer);
    void create_texel_buffer(VkDeviceSize size, VkBufferUsageFlags usage, VkFormat format, Buffer* buffer);
    void destroy_buffer(Buffer* buffer);
    void create_image(uint32_t size, VkImageUsageFlags usage, Image* image);
    void destroy_image(Image* image);

    VkDeviceAddress get_buffer_address(const Buffer& buffer);

    VkDescriptorSetLayout      create_set_layout(const std::vector<VkDescriptorSetLayoutBinding>& bindings,
                                                 VkDescriptorSetLayoutCreateFlags                 flags);
    VkPipelineLayout           create_pipeline_layout(const std::vector<VkDescriptorSetLayout>& set_layouts);
    VkDescriptorUpdateTemplate create_push_template(const std::vector<VkDescriptorUpdateTemplateEntry>& entries,
                                                    VkPipelineBindPoint                                 bind_point,
                                                    uint32_t                                            set);

    void push_descriptors(EntryPoint                 entry_point,
                          VkDescriptorUpdateTemplate update_template,
                          uint32_t                   set,
                          const void*                data);

    void begin_command_buffer();
    void submit_command_buffer();
    void memory_barrier();
    void clear_image(const Image& image, float red, VkImageLayout layout);

    void create_draw_resources();
    void create_draw_pipeline();
    void record_draws();

    void create_dispatch_resources();
    void create_dispatch_pipeline();
    void record_dispatches();

    void create_acceleration_structure(const VkAccelerationStructureGeometryKHR& geometry,
                                       VkAccelerationStructureTypeKHR            type,
                                       AccelerationStructure*                    acceleration_structure);
    void destroy_acceleration_structure(AccelerationStructure* acceleration_structure);
    void create_trace_rays_resources();
    void create_trace_rays_pipeline();
    void record_trace_rays();

    void check_output(uint32_t output, const std::vector<uint32_t>& expected);

    Scenario scenario_;

    VkQueue         queue_{ VK_NULL_HANDLE };
    VkCommandPool   command_pool_{ VK_NULL_HANDLE };
    VkCommandBuffer command_buffer_{ VK_NULL_HANDLE };

    // The layout of the push descriptors, the pipeline that uses it and the two templates of the scenario
    VkDescriptorSetLayout      push_set_layout_{ VK_NULL_HANDLE };
    VkPipelineLayout           pipeline_layout_{ VK_NULL_HANDLE };
    VkPipeline                 pipeline_{ VK_NULL_HANDLE };
    VkDescriptorUpdateTemplate full_template_{ VK_NULL_HANDLE };
    VkDescriptorUpdateTemplate partial_template_{ VK_NULL_HANDLE };

    // Draw and dispatch scenarios
    Image  images_[kImageCount];
    Buffer texel_buffers_[kTexelBufferCount];

    // Dispatch and trace rays scenarios
    Buffer outputs_[kOutputCount];

    // Draw scenario
    Buffer        uniforms_[kDrawUniformCount];
    VkSampler     sampler_{ VK_NULL_HANDLE };
    Image         render_target_;
    VkRenderPass  render_pass_{ VK_NULL_HANDLE };
    VkFramebuffer framebuffer_{ VK_NULL_HANDLE };

    // Dispatch scenario
    Buffer                     inputs_[kDispatchInputCount];
    Buffer                     offset_;
    VkDescriptorSetLayout      offset_set_layout_{ VK_NULL_HANDLE };
    VkDescriptorPool           descriptor_pool_{ VK_NULL_HANDLE };
    VkDescriptorSet            offset_set_{ VK_NULL_HANDLE };
    VkDescriptorUpdateTemplate offset_template_{ VK_NULL_HANDLE };

    // Trace rays scenario
    Buffer                          vertices_;
    Buffer                          instances_[kTopLevelCount];
    AccelerationStructure           bottom_level_;
    AccelerationStructure           top_levels_[kTopLevelCount];
    Buffer                          shader_binding_table_;
    VkStridedDeviceAddressRegionKHR shader_regions_[kRayTracingGroupCount] = {};
};

GFXRECON_END_NAMESPACE(dump_resources_push_descriptors)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_DUMP_RESOURCES_PUSH_DESCRIPTORS_APP_H
