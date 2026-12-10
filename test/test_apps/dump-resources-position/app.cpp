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

#include <vulkan/vulkan_core.h>

#include "dump_resources_position_app.h"

#include <cstring>
#include <stdexcept>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_position)

static const uint32_t kFrameCount  = 2;
static const uint32_t kImageSize   = 64;
static const VkFormat kColorFormat = VK_FORMAT_R8G8B8A8_UNORM;

// What one draw adds to its colour channel: 16 of the 255 levels of an 8 bit channel. The draws of a scenario add
// up to less than 255 in every channel, so a dumped image reads 16 times the number of executions.
static const float kColorStep = 16.0f / 255.0f;

// One element for each invocation of the compute shader's only work group
static const uint32_t     kCounterCount = 64;
static const VkDeviceSize kCountersSize = kCounterCount * sizeof(uint32_t);

// SPIR-V of the three shaders, compiled with glslangValidator -V --target-env vulkan1.0
//
// vertex: one triangle that covers the whole render target
//   #version 450
//   void main()
//   {
//       vec2 corner = vec2(float((gl_VertexIndex << 1) & 2), float(gl_VertexIndex & 2));
//       gl_Position = vec4(corner * 2.0 - 1.0, 0.0, 1.0);
//   }
static const uint32_t kVertexShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000002b, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0007000f, 0x00000000,
    0x00000004, 0x6e69616d, 0x00000000, 0x0000000c, 0x0000001d, 0x00030003, 0x00000002, 0x000001c2, 0x00040005,
    0x00000004, 0x6e69616d, 0x00000000, 0x00040005, 0x00000009, 0x6e726f63, 0x00007265, 0x00060005, 0x0000000c,
    0x565f6c67, 0x65747265, 0x646e4978, 0x00007865, 0x00060005, 0x0000001b, 0x505f6c67, 0x65567265, 0x78657472,
    0x00000000, 0x00060006, 0x0000001b, 0x00000000, 0x505f6c67, 0x7469736f, 0x006e6f69, 0x00070006, 0x0000001b,
    0x00000001, 0x505f6c67, 0x746e696f, 0x657a6953, 0x00000000, 0x00070006, 0x0000001b, 0x00000002, 0x435f6c67,
    0x4470696c, 0x61747369, 0x0065636e, 0x00070006, 0x0000001b, 0x00000003, 0x435f6c67, 0x446c6c75, 0x61747369,
    0x0065636e, 0x00030005, 0x0000001d, 0x00000000, 0x00040047, 0x0000000c, 0x0000000b, 0x0000002a, 0x00030047,
    0x0000001b, 0x00000002, 0x00050048, 0x0000001b, 0x00000000, 0x0000000b, 0x00000000, 0x00050048, 0x0000001b,
    0x00000001, 0x0000000b, 0x00000001, 0x00050048, 0x0000001b, 0x00000002, 0x0000000b, 0x00000003, 0x00050048,
    0x0000001b, 0x00000003, 0x0000000b, 0x00000004, 0x00020013, 0x00000002, 0x00030021, 0x00000003, 0x00000002,
    0x00030016, 0x00000006, 0x00000020, 0x00040017, 0x00000007, 0x00000006, 0x00000002, 0x00040020, 0x00000008,
    0x00000007, 0x00000007, 0x00040015, 0x0000000a, 0x00000020, 0x00000001, 0x00040020, 0x0000000b, 0x00000001,
    0x0000000a, 0x0004003b, 0x0000000b, 0x0000000c, 0x00000001, 0x0004002b, 0x0000000a, 0x0000000e, 0x00000001,
    0x0004002b, 0x0000000a, 0x00000010, 0x00000002, 0x00040017, 0x00000017, 0x00000006, 0x00000004, 0x00040015,
    0x00000018, 0x00000020, 0x00000000, 0x0004002b, 0x00000018, 0x00000019, 0x00000001, 0x0004001c, 0x0000001a,
    0x00000006, 0x00000019, 0x0006001e, 0x0000001b, 0x00000017, 0x00000006, 0x0000001a, 0x0000001a, 0x00040020,
    0x0000001c, 0x00000003, 0x0000001b, 0x0004003b, 0x0000001c, 0x0000001d, 0x00000003, 0x0004002b, 0x0000000a,
    0x0000001e, 0x00000000, 0x0004002b, 0x00000006, 0x00000020, 0x40000000, 0x0004002b, 0x00000006, 0x00000022,
    0x3f800000, 0x0004002b, 0x00000006, 0x00000025, 0x00000000, 0x00040020, 0x00000029, 0x00000003, 0x00000017,
    0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0004003b, 0x00000008,
    0x00000009, 0x00000007, 0x0004003d, 0x0000000a, 0x0000000d, 0x0000000c, 0x000500c4, 0x0000000a, 0x0000000f,
    0x0000000d, 0x0000000e, 0x000500c7, 0x0000000a, 0x00000011, 0x0000000f, 0x00000010, 0x0004006f, 0x00000006,
    0x00000012, 0x00000011, 0x0004003d, 0x0000000a, 0x00000013, 0x0000000c, 0x000500c7, 0x0000000a, 0x00000014,
    0x00000013, 0x00000010, 0x0004006f, 0x00000006, 0x00000015, 0x00000014, 0x00050050, 0x00000007, 0x00000016,
    0x00000012, 0x00000015, 0x0003003e, 0x00000009, 0x00000016, 0x0004003d, 0x00000007, 0x0000001f, 0x00000009,
    0x0005008e, 0x00000007, 0x00000021, 0x0000001f, 0x00000020, 0x00050050, 0x00000007, 0x00000023, 0x00000022,
    0x00000022, 0x00050083, 0x00000007, 0x00000024, 0x00000021, 0x00000023, 0x00050051, 0x00000006, 0x00000026,
    0x00000024, 0x00000000, 0x00050051, 0x00000006, 0x00000027, 0x00000024, 0x00000001, 0x00070050, 0x00000017,
    0x00000028, 0x00000026, 0x00000027, 0x00000025, 0x00000022, 0x00050041, 0x00000029, 0x0000002a, 0x0000001d,
    0x0000001e, 0x0003003e, 0x0000002a, 0x00000028, 0x000100fd, 0x00010038,
};

// fragment: white. The blend state turns it into kColorStep added to one channel.
//   #version 450
//   layout(location = 0) out vec4 out_color;
//   void main() { out_color = vec4(1.0); }
static const uint32_t kFragmentShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000000c, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0006000f, 0x00000004,
    0x00000004, 0x6e69616d, 0x00000000, 0x00000009, 0x00030010, 0x00000004, 0x00000007, 0x00030003, 0x00000002,
    0x000001c2, 0x00040005, 0x00000004, 0x6e69616d, 0x00000000, 0x00050005, 0x00000009, 0x5f74756f, 0x6f6c6f63,
    0x00000072, 0x00040047, 0x00000009, 0x0000001e, 0x00000000, 0x00020013, 0x00000002, 0x00030021, 0x00000003,
    0x00000002, 0x00030016, 0x00000006, 0x00000020, 0x00040017, 0x00000007, 0x00000006, 0x00000004, 0x00040020,
    0x00000008, 0x00000003, 0x00000007, 0x0004003b, 0x00000008, 0x00000009, 0x00000003, 0x0004002b, 0x00000006,
    0x0000000a, 0x3f800000, 0x0007002c, 0x00000007, 0x0000000b, 0x0000000a, 0x0000000a, 0x0000000a, 0x0000000a,
    0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0003003e, 0x00000009,
    0x0000000b, 0x000100fd, 0x00010038,
};

// compute: one added to every counter
//   #version 450
//   layout(local_size_x = 64, local_size_y = 1, local_size_z = 1) in;
//   layout(set = 0, binding = 0) buffer Counters { uint values[]; } counters;
//   void main() { counters.values[gl_GlobalInvocationID.x] += 1u; }
static const uint32_t kComputeShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000001c, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0006000f, 0x00000005,
    0x00000004, 0x6e69616d, 0x00000000, 0x0000000f, 0x00060010, 0x00000004, 0x00000011, 0x00000040, 0x00000001,
    0x00000001, 0x00030003, 0x00000002, 0x000001c2, 0x00040005, 0x00000004, 0x6e69616d, 0x00000000, 0x00050005,
    0x00000008, 0x6e756f43, 0x73726574, 0x00000000, 0x00050006, 0x00000008, 0x00000000, 0x756c6176, 0x00007365,
    0x00050005, 0x0000000a, 0x6e756f63, 0x73726574, 0x00000000, 0x00080005, 0x0000000f, 0x475f6c67, 0x61626f6c,
    0x766e496c, 0x7461636f, 0x496e6f69, 0x00000044, 0x00040047, 0x00000007, 0x00000006, 0x00000004, 0x00030047,
    0x00000008, 0x00000003, 0x00050048, 0x00000008, 0x00000000, 0x00000023, 0x00000000, 0x00040047, 0x0000000a,
    0x00000021, 0x00000000, 0x00040047, 0x0000000a, 0x00000022, 0x00000000, 0x00040047, 0x0000000f, 0x0000000b,
    0x0000001c, 0x00040047, 0x0000001b, 0x0000000b, 0x00000019, 0x00020013, 0x00000002, 0x00030021, 0x00000003,
    0x00000002, 0x00040015, 0x00000006, 0x00000020, 0x00000000, 0x0003001d, 0x00000007, 0x00000006, 0x0003001e,
    0x00000008, 0x00000007, 0x00040020, 0x00000009, 0x00000002, 0x00000008, 0x0004003b, 0x00000009, 0x0000000a,
    0x00000002, 0x00040015, 0x0000000b, 0x00000020, 0x00000001, 0x0004002b, 0x0000000b, 0x0000000c, 0x00000000,
    0x00040017, 0x0000000d, 0x00000006, 0x00000003, 0x00040020, 0x0000000e, 0x00000001, 0x0000000d, 0x0004003b,
    0x0000000e, 0x0000000f, 0x00000001, 0x0004002b, 0x00000006, 0x00000010, 0x00000000, 0x00040020, 0x00000011,
    0x00000001, 0x00000006, 0x0004002b, 0x00000006, 0x00000014, 0x00000001, 0x00040020, 0x00000015, 0x00000002,
    0x00000006, 0x0004002b, 0x00000006, 0x0000001a, 0x00000040, 0x0006002c, 0x0000000d, 0x0000001b, 0x0000001a,
    0x00000014, 0x00000014, 0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005,
    0x00050041, 0x00000011, 0x00000012, 0x0000000f, 0x00000010, 0x0004003d, 0x00000006, 0x00000013, 0x00000012,
    0x00060041, 0x00000015, 0x00000016, 0x0000000a, 0x0000000c, 0x00000013, 0x0004003d, 0x00000006, 0x00000017,
    0x00000016, 0x00050080, 0x00000006, 0x00000018, 0x00000017, 0x00000014, 0x00060041, 0x00000015, 0x00000019,
    0x0000000a, 0x0000000c, 0x00000013, 0x0003003e, 0x00000019, 0x00000018, 0x000100fd, 0x00010038,
};

static VkShaderModule create_shader_module(vkb::DispatchTable const& disp, const uint32_t* code, size_t code_size)
{
    VkShaderModuleCreateInfo shader_info = {};
    shader_info.sType                    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    shader_info.codeSize                 = code_size;
    shader_info.pCode                    = code;

    VkShaderModule shader_module = VK_NULL_HANDLE;
    auto           result        = disp.createShaderModule(&shader_info, nullptr, &shader_module);
    VERIFY_VK_RESULT("failed to create shader module", result);

    return shader_module;
}

void App::configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig* test_config)
{
    // Offscreen: there is no swapchain and nothing is presented
    instance_builder.set_headless(true);

    TestAppBase::configure_instance_builder(instance_builder, test_config);
}

void App::create_color_target()
{
    VkImageCreateInfo image_info = {};
    image_info.sType             = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_info.imageType         = VK_IMAGE_TYPE_2D;
    image_info.format            = kColorFormat;
    image_info.extent            = { kImageSize, kImageSize, 1 };
    image_info.mipLevels         = 1;
    image_info.arrayLayers       = 1;
    image_info.samples           = VK_SAMPLE_COUNT_1_BIT;
    image_info.tiling            = VK_IMAGE_TILING_OPTIMAL;
    // Transfer destination for the clear that starts every channel from zero, transfer source for the readback
    // that dumping the attachment needs.
    image_info.usage =
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    image_info.sharingMode   = VK_SHARING_MODE_EXCLUSIVE;
    image_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    auto result = init.disp.createImage(&image_info, nullptr, &color_image_);
    VERIFY_VK_RESULT("failed to create color image", result);

    VkMemoryRequirements requirements;
    init.disp.getImageMemoryRequirements(color_image_, &requirements);

    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = requirements.size;
    allocate_info.memoryTypeIndex = find_memory_type(requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

    result = init.disp.allocateMemory(&allocate_info, nullptr, &color_memory_);
    VERIFY_VK_RESULT("failed to allocate color image memory", result);

    result = init.disp.bindImageMemory(color_image_, color_memory_, 0);
    VERIFY_VK_RESULT("failed to bind color image memory", result);

    VkImageViewCreateInfo view_info = {};
    view_info.sType                 = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view_info.image                 = color_image_;
    view_info.viewType              = VK_IMAGE_VIEW_TYPE_2D;
    view_info.format                = kColorFormat;
    view_info.subresourceRange      = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

    result = init.disp.createImageView(&view_info, nullptr, &color_view_);
    VERIFY_VK_RESULT("failed to create color image view", result);
}

void App::create_render_pass()
{
    // The attachment is loaded, never cleared: what earlier draws added has to survive every render pass instance.
    VkAttachmentDescription attachment = {};
    attachment.format                  = kColorFormat;
    attachment.samples                 = VK_SAMPLE_COUNT_1_BIT;
    attachment.loadOp                  = VK_ATTACHMENT_LOAD_OP_LOAD;
    attachment.storeOp                 = VK_ATTACHMENT_STORE_OP_STORE;
    attachment.stencilLoadOp           = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    attachment.stencilStoreOp          = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    attachment.initialLayout           = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    attachment.finalLayout             = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkAttachmentReference color_reference = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };

    VkSubpassDescription subpass = {};
    subpass.pipelineBindPoint    = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments    = &color_reference;

    VkRenderPassCreateInfo render_pass_info = {};
    render_pass_info.sType                  = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    render_pass_info.attachmentCount        = 1;
    render_pass_info.pAttachments           = &attachment;
    render_pass_info.subpassCount           = 1;
    render_pass_info.pSubpasses             = &subpass;

    auto result = init.disp.createRenderPass(&render_pass_info, nullptr, &render_pass_);
    VERIFY_VK_RESULT("failed to create render pass", result);

    VkFramebufferCreateInfo framebuffer_info = {};
    framebuffer_info.sType                   = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebuffer_info.renderPass              = render_pass_;
    framebuffer_info.attachmentCount         = 1;
    framebuffer_info.pAttachments            = &color_view_;
    framebuffer_info.width                   = kImageSize;
    framebuffer_info.height                  = kImageSize;
    framebuffer_info.layers                  = 1;

    result = init.disp.createFramebuffer(&framebuffer_info, nullptr, &framebuffer_);
    VERIFY_VK_RESULT("failed to create framebuffer", result);
}

void App::create_graphics_pipelines()
{
    VkShaderModule vertex_shader   = create_shader_module(init.disp, kVertexShader, sizeof(kVertexShader));
    VkShaderModule fragment_shader = create_shader_module(init.disp, kFragmentShader, sizeof(kFragmentShader));

    VkPipelineShaderStageCreateInfo stages[2] = {};
    stages[0].sType                           = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage                           = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module                          = vertex_shader;
    stages[0].pName                           = "main";
    stages[1].sType                           = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[1].stage                           = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module                          = fragment_shader;
    stages[1].pName                           = "main";

    VkPipelineVertexInputStateCreateInfo vertex_input = {};
    vertex_input.sType                                = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

    VkPipelineInputAssemblyStateCreateInfo input_assembly = {};
    input_assembly.sType                                  = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    input_assembly.topology                               = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    const VkViewport viewport = {
        0.0f, 0.0f, static_cast<float>(kImageSize), static_cast<float>(kImageSize), 0.0f, 1.0f
    };
    const VkRect2D scissor = { { 0, 0 }, { kImageSize, kImageSize } };

    VkPipelineViewportStateCreateInfo viewport_state = {};
    viewport_state.sType                             = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewport_state.viewportCount                     = 1;
    viewport_state.pViewports                        = &viewport;
    viewport_state.scissorCount                      = 1;
    viewport_state.pScissors                         = &scissor;

    VkPipelineRasterizationStateCreateInfo rasterization = {};
    rasterization.sType                                  = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterization.polygonMode                            = VK_POLYGON_MODE_FILL;
    rasterization.cullMode                               = VK_CULL_MODE_NONE;
    rasterization.lineWidth                              = 1.0f;

    VkPipelineMultisampleStateCreateInfo multisample = {};
    multisample.sType                                = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisample.rasterizationSamples                 = VK_SAMPLE_COUNT_1_BIT;

    // destination + white * kColorStep: every draw adds the same amount to what the channel already holds
    VkPipelineColorBlendAttachmentState blend_attachment = {};
    blend_attachment.blendEnable                         = VK_TRUE;
    blend_attachment.srcColorBlendFactor                 = VK_BLEND_FACTOR_CONSTANT_COLOR;
    blend_attachment.dstColorBlendFactor                 = VK_BLEND_FACTOR_ONE;
    blend_attachment.colorBlendOp                        = VK_BLEND_OP_ADD;
    blend_attachment.srcAlphaBlendFactor                 = VK_BLEND_FACTOR_ZERO;
    blend_attachment.dstAlphaBlendFactor                 = VK_BLEND_FACTOR_ONE;
    blend_attachment.alphaBlendOp                        = VK_BLEND_OP_ADD;

    VkPipelineColorBlendStateCreateInfo blend = {};
    blend.sType                               = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    blend.attachmentCount                     = 1;
    blend.pAttachments                        = &blend_attachment;
    blend.blendConstants[0]                   = kColorStep;
    blend.blendConstants[1]                   = kColorStep;
    blend.blendConstants[2]                   = kColorStep;
    blend.blendConstants[3]                   = kColorStep;

    VkPipelineLayoutCreateInfo layout_info = {};
    layout_info.sType                      = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;

    auto result = init.disp.createPipelineLayout(&layout_info, nullptr, &graphics_layout_);
    VERIFY_VK_RESULT("failed to create graphics pipeline layout", result);

    VkGraphicsPipelineCreateInfo pipeline_info = {};
    pipeline_info.sType                        = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipeline_info.stageCount                   = 2;
    pipeline_info.pStages                      = stages;
    pipeline_info.pVertexInputState            = &vertex_input;
    pipeline_info.pInputAssemblyState          = &input_assembly;
    pipeline_info.pViewportState               = &viewport_state;
    pipeline_info.pRasterizationState          = &rasterization;
    pipeline_info.pMultisampleState            = &multisample;
    pipeline_info.pColorBlendState             = &blend;
    pipeline_info.layout                       = graphics_layout_;
    pipeline_info.renderPass                   = render_pass_;

    // One pipeline for each colour channel. They differ in the channel they write and in nothing else.
    const VkColorComponentFlags channel_masks[kChannelCount] = { VK_COLOR_COMPONENT_R_BIT,
                                                                 VK_COLOR_COMPONENT_G_BIT,
                                                                 VK_COLOR_COMPONENT_B_BIT };
    for (uint32_t channel = 0; channel < kChannelCount; ++channel)
    {
        blend_attachment.colorWriteMask = channel_masks[channel];

        result = init.disp.createGraphicsPipelines(
            VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &graphics_pipelines_[channel]);
        VERIFY_VK_RESULT("failed to create graphics pipeline", result);
    }

    init.disp.destroyShaderModule(fragment_shader, nullptr);
    init.disp.destroyShaderModule(vertex_shader, nullptr);
}

void App::create_counters()
{
    VkDescriptorSetLayoutBinding binding = {};
    binding.binding                      = 0;
    binding.descriptorType               = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    binding.descriptorCount              = 1;
    binding.stageFlags                   = VK_SHADER_STAGE_COMPUTE_BIT;

    VkDescriptorSetLayoutCreateInfo layout_info = {};
    layout_info.sType                           = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout_info.bindingCount                    = 1;
    layout_info.pBindings                       = &binding;

    auto result = init.disp.createDescriptorSetLayout(&layout_info, nullptr, &counters_layout_);
    VERIFY_VK_RESULT("failed to create descriptor set layout", result);

    const VkDescriptorPoolSize pool_size = { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, kCounterBufferCount };

    VkDescriptorPoolCreateInfo pool_info = {};
    pool_info.sType                      = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool_info.maxSets                    = kCounterBufferCount;
    pool_info.poolSizeCount              = 1;
    pool_info.pPoolSizes                 = &pool_size;

    result = init.disp.createDescriptorPool(&pool_info, nullptr, &descriptor_pool_);
    VERIFY_VK_RESULT("failed to create descriptor pool", result);

    for (Counters& counters : counters_)
    {
        VkBufferCreateInfo buffer_info = {};
        buffer_info.sType              = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        buffer_info.size               = kCountersSize;
        buffer_info.usage              = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
        buffer_info.sharingMode        = VK_SHARING_MODE_EXCLUSIVE;

        result = init.disp.createBuffer(&buffer_info, nullptr, &counters.buffer);
        VERIFY_VK_RESULT("failed to create counter buffer", result);

        VkMemoryRequirements requirements;
        init.disp.getBufferMemoryRequirements(counters.buffer, &requirements);

        VkMemoryAllocateInfo allocate_info = {};
        allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocate_info.allocationSize       = requirements.size;
        allocate_info.memoryTypeIndex      = find_memory_type(
            requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

        result = init.disp.allocateMemory(&allocate_info, nullptr, &counters.memory);
        VERIFY_VK_RESULT("failed to allocate counter buffer memory", result);

        result = init.disp.bindBufferMemory(counters.buffer, counters.memory, 0);
        VERIFY_VK_RESULT("failed to bind counter buffer memory", result);

        // The counters start at zero and only the dispatches write them
        void* data = nullptr;
        result     = init.disp.mapMemory(counters.memory, 0, kCountersSize, 0, &data);
        VERIFY_VK_RESULT("failed to map counter buffer memory", result);
        std::memset(data, 0, kCountersSize);
        init.disp.unmapMemory(counters.memory);

        VkDescriptorSetAllocateInfo set_info = {};
        set_info.sType                       = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        set_info.descriptorPool              = descriptor_pool_;
        set_info.descriptorSetCount          = 1;
        set_info.pSetLayouts                 = &counters_layout_;

        result = init.disp.allocateDescriptorSets(&set_info, &counters.descriptor_set);
        VERIFY_VK_RESULT("failed to allocate descriptor set", result);

        const VkDescriptorBufferInfo descriptor_buffer = { counters.buffer, 0, kCountersSize };

        VkWriteDescriptorSet write = {};
        write.sType                = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.dstSet               = counters.descriptor_set;
        write.dstBinding           = 0;
        write.descriptorCount      = 1;
        write.descriptorType       = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        write.pBufferInfo          = &descriptor_buffer;

        init.disp.updateDescriptorSets(1, &write, 0, nullptr);
    }
}

void App::create_counters_copies()
{
    for (CountersCopy& copy : counters_copies_)
    {
        // Transfer source for the readback that dumping the destination of the copy needs
        VkBufferCreateInfo buffer_info = {};
        buffer_info.sType              = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        buffer_info.size               = kCountersSize;
        buffer_info.usage              = VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
        buffer_info.sharingMode        = VK_SHARING_MODE_EXCLUSIVE;

        auto result = init.disp.createBuffer(&buffer_info, nullptr, &copy.buffer);
        VERIFY_VK_RESULT("failed to create the buffer the counters are copied to", result);

        VkMemoryRequirements requirements;
        init.disp.getBufferMemoryRequirements(copy.buffer, &requirements);

        VkMemoryAllocateInfo allocate_info = {};
        allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocate_info.allocationSize       = requirements.size;
        allocate_info.memoryTypeIndex      = find_memory_type(
            requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

        result = init.disp.allocateMemory(&allocate_info, nullptr, &copy.memory);
        VERIFY_VK_RESULT("failed to allocate memory for the copy of the counters", result);

        result = init.disp.bindBufferMemory(copy.buffer, copy.memory, 0);
        VERIFY_VK_RESULT("failed to bind memory for the copy of the counters", result);

        // Zero like the counters, so that the destination reads the same before the first copy as the counters
        // did before the first dispatch
        void* data = nullptr;
        result     = init.disp.mapMemory(copy.memory, 0, kCountersSize, 0, &data);
        VERIFY_VK_RESULT("failed to map memory for the copy of the counters", result);
        std::memset(data, 0, kCountersSize);
        init.disp.unmapMemory(copy.memory);
    }
}

void App::create_compute_pipeline()
{
    VkPipelineLayoutCreateInfo layout_info = {};
    layout_info.sType                      = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout_info.setLayoutCount             = 1;
    layout_info.pSetLayouts                = &counters_layout_;

    auto result = init.disp.createPipelineLayout(&layout_info, nullptr, &compute_layout_);
    VERIFY_VK_RESULT("failed to create compute pipeline layout", result);

    VkShaderModule compute_shader = create_shader_module(init.disp, kComputeShader, sizeof(kComputeShader));

    VkComputePipelineCreateInfo pipeline_info = {};
    pipeline_info.sType                       = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    pipeline_info.stage.sType                 = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    pipeline_info.stage.stage                 = VK_SHADER_STAGE_COMPUTE_BIT;
    pipeline_info.stage.module                = compute_shader;
    pipeline_info.stage.pName                 = "main";
    pipeline_info.layout                      = compute_layout_;

    result = init.disp.createComputePipelines(VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &compute_pipeline_);
    VERIFY_VK_RESULT("failed to create compute pipeline", result);

    init.disp.destroyShaderModule(compute_shader, nullptr);
}

VkCommandBuffer App::allocate_command_buffer(VkCommandBufferLevel level)
{
    VkCommandBufferAllocateInfo allocate_info = {};
    allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandPool                 = command_pool_;
    allocate_info.level                       = level;
    allocate_info.commandBufferCount          = 1;

    VkCommandBuffer command_buffer = VK_NULL_HANDLE;
    auto            result         = init.disp.allocateCommandBuffers(&allocate_info, &command_buffer);
    VERIFY_VK_RESULT("failed to allocate command buffer", result);

    return command_buffer;
}

void App::begin_primary(VkCommandBuffer command_buffer, VkCommandBufferUsageFlags usage)
{
    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = usage;

    auto result = init.disp.beginCommandBuffer(command_buffer, &begin_info);
    VERIFY_VK_RESULT("failed to begin command buffer", result);
}

void App::begin_secondary(VkCommandBuffer command_buffer, VkCommandBufferUsageFlags usage, bool inside_render_pass)
{
    VkCommandBufferInheritanceInfo inheritance_info = {};
    inheritance_info.sType                          = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;

    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = usage;
    begin_info.pInheritanceInfo         = &inheritance_info;

    if (inside_render_pass)
    {
        inheritance_info.renderPass  = render_pass_;
        inheritance_info.subpass     = 0;
        inheritance_info.framebuffer = framebuffer_;
        begin_info.flags |= VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT;
    }

    auto result = init.disp.beginCommandBuffer(command_buffer, &begin_info);
    VERIFY_VK_RESULT("failed to begin secondary command buffer", result);
}

void App::end(VkCommandBuffer command_buffer)
{
    auto result = init.disp.endCommandBuffer(command_buffer);
    VERIFY_VK_RESULT("failed to end command buffer", result);
}

void App::clear_color_target()
{
    const VkImageSubresourceRange color_range = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

    VkCommandBuffer command_buffer = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(command_buffer, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT);

    VkImageMemoryBarrier barrier = {};
    barrier.sType                = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.srcAccessMask        = VK_ACCESS_NONE;
    barrier.dstAccessMask        = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.oldLayout            = VK_IMAGE_LAYOUT_UNDEFINED;
    barrier.newLayout            = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barrier.srcQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    barrier.image                = color_image_;
    barrier.subresourceRange     = color_range;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &barrier);

    // Every colour channel starts from zero. Alpha is never written afterwards.
    const VkClearColorValue black = { { 0.0f, 0.0f, 0.0f, 1.0f } };
    init.disp.cmdClearColorImage(
        command_buffer, color_image_, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &color_range);

    // The layout every render pass instance begins and ends in
    barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    barrier.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barrier.newLayout     = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &barrier);

    end(command_buffer);

    VkSubmitInfo submit_info       = {};
    submit_info.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers    = &command_buffer;

    auto result = init.disp.queueSubmit(queue_, 1, &submit_info, VK_NULL_HANDLE);
    VERIFY_VK_RESULT("failed to submit the clear of the color target", result);

    result = init.disp.queueWaitIdle(queue_);
    VERIFY_VK_RESULT("failed to wait for the queue", result);

    init.disp.freeCommandBuffers(command_pool_, 1, &command_buffer);
}

void App::begin_render_pass(VkCommandBuffer command_buffer, VkSubpassContents contents)
{
    VkRenderPassBeginInfo render_pass_info = {};
    render_pass_info.sType                 = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    render_pass_info.renderPass            = render_pass_;
    render_pass_info.framebuffer           = framebuffer_;
    render_pass_info.renderArea            = { { 0, 0 }, { kImageSize, kImageSize } };

    init.disp.cmdBeginRenderPass(command_buffer, &render_pass_info, contents);
}

void App::draw(VkCommandBuffer command_buffer, Channel channel)
{
    init.disp.cmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, graphics_pipelines_[channel]);
    init.disp.cmdDraw(command_buffer, 3, 1, 0, 0);
}

void App::dispatch(VkCommandBuffer command_buffer, uint32_t counters)
{
    // What the previous execution of a dispatch wrote to the counters has to be visible to this one
    VkMemoryBarrier barrier = {};
    barrier.sType           = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    barrier.srcAccessMask   = VK_ACCESS_SHADER_WRITE_BIT;
    barrier.dstAccessMask   = VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                                 VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                                 0,
                                 1,
                                 &barrier,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr);

    init.disp.cmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_COMPUTE, compute_pipeline_);
    init.disp.cmdBindDescriptorSets(command_buffer,
                                    VK_PIPELINE_BIND_POINT_COMPUTE,
                                    compute_layout_,
                                    0,
                                    1,
                                    &counters_[counters].descriptor_set,
                                    0,
                                    nullptr);
    init.disp.cmdDispatch(command_buffer, 1, 1, 1);
}

void App::copy_counters(VkCommandBuffer command_buffer, uint32_t counters)
{
    // The copy has to read what the dispatch before it wrote to the counters, and to come after the previous
    // execution of the copy, which wrote the same destination
    VkMemoryBarrier barrier = {};
    barrier.sType           = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    barrier.srcAccessMask   = VK_ACCESS_SHADER_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask   = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 1,
                                 &barrier,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr);

    const VkBufferCopy region = { 0, 0, kCountersSize };
    init.disp.cmdCopyBuffer(command_buffer, counters_[counters].buffer, counters_copies_[counters].buffer, 1, &region);
}

void App::record_primary_draw()
{
    // P: a draw, a dispatch and another draw. Every time it runs red and green go up by one step each and counter
    // buffer 0 by one.
    repeated_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(repeated_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);

    begin_render_pass(repeated_, VK_SUBPASS_CONTENTS_INLINE);
    draw(repeated_, kRed);
    init.disp.cmdEndRenderPass(repeated_);

    dispatch(repeated_, 0);

    begin_render_pass(repeated_, VK_SUBPASS_CONTENTS_INLINE);
    draw(repeated_, kGreen);
    init.disp.cmdEndRenderPass(repeated_);

    end(repeated_);

    // Q: listed once, between two appearances of P. Blue goes up by one step.
    other_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(other_, 0);

    begin_render_pass(other_, VK_SUBPASS_CONTENTS_INLINE);
    draw(other_, kBlue);
    init.disp.cmdEndRenderPass(other_);

    end(other_);
}

void App::record_primary_dispatch()
{
    // P: two dispatches, each on a counter buffer of its own
    repeated_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(repeated_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);
    dispatch(repeated_, 0);
    dispatch(repeated_, 1);
    end(repeated_);

    // Q: listed once, between two appearances of P
    other_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(other_, 0);
    dispatch(other_, 2);
    end(other_);
}

void App::record_secondary_draw()
{
    // A adds to red and B to green. Both run inside the render pass of the primary.
    secondary_a_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_SECONDARY);
    begin_secondary(secondary_a_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT, true);
    draw(secondary_a_, kRed);
    end(secondary_a_);

    secondary_b_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_SECONDARY);
    begin_secondary(secondary_b_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT, true);
    draw(secondary_b_, kGreen);
    end(secondary_b_);

    // P: A is at positions 0, 2 and 3 of the first vkCmdExecuteCommands and at position 1 of the second
    const VkCommandBuffer first_execution[]  = { secondary_a_, secondary_b_, secondary_a_, secondary_a_ };
    const VkCommandBuffer second_execution[] = { secondary_b_, secondary_a_ };

    repeated_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(repeated_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);

    begin_render_pass(repeated_, VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS);
    init.disp.cmdExecuteCommands(repeated_, 4, first_execution);
    init.disp.cmdExecuteCommands(repeated_, 2, second_execution);
    init.disp.cmdEndRenderPass(repeated_);

    // A draw of the primary itself, after the secondaries. Blue goes up by one step.
    begin_render_pass(repeated_, VK_SUBPASS_CONTENTS_INLINE);
    draw(repeated_, kBlue);
    init.disp.cmdEndRenderPass(repeated_);

    end(repeated_);
}

void App::record_secondary_dispatch()
{
    // A adds to counter buffer 0 and B to counter buffer 1
    secondary_a_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_SECONDARY);
    begin_secondary(secondary_a_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT, false);
    dispatch(secondary_a_, 0);
    end(secondary_a_);

    secondary_b_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_SECONDARY);
    begin_secondary(secondary_b_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT, false);
    dispatch(secondary_b_, 1);
    end(secondary_b_);

    // P: A is at positions 0, 2 and 3 of the first vkCmdExecuteCommands and at position 1 of the second. Between
    // the two the primary dispatches on counter buffer 2 itself.
    const VkCommandBuffer first_execution[]  = { secondary_a_, secondary_b_, secondary_a_, secondary_a_ };
    const VkCommandBuffer second_execution[] = { secondary_b_, secondary_a_ };

    repeated_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(repeated_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);
    init.disp.cmdExecuteCommands(repeated_, 4, first_execution);
    dispatch(repeated_, 2);
    init.disp.cmdExecuteCommands(repeated_, 2, second_execution);
    end(repeated_);
}

void App::record_secondary_transfer()
{
    // A adds to counter buffer 0 and copies it, B does the same with counter buffer 1. Every execution of a copy
    // leaves a different value in its destination.
    secondary_a_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_SECONDARY);
    begin_secondary(secondary_a_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT, false);
    dispatch(secondary_a_, 0);
    copy_counters(secondary_a_, 0);
    end(secondary_a_);

    secondary_b_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_SECONDARY);
    begin_secondary(secondary_b_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT, false);
    dispatch(secondary_b_, 1);
    copy_counters(secondary_b_, 1);
    end(secondary_b_);

    // P: A is at positions 0, 2 and 3 of the first vkCmdExecuteCommands and at position 1 of the second. Between
    // the two the primary dispatches on counter buffer 2 and copies it itself.
    const VkCommandBuffer first_execution[]  = { secondary_a_, secondary_b_, secondary_a_, secondary_a_ };
    const VkCommandBuffer second_execution[] = { secondary_b_, secondary_a_ };

    repeated_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(repeated_, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);
    init.disp.cmdExecuteCommands(repeated_, 4, first_execution);
    dispatch(repeated_, 2);
    copy_counters(repeated_, 2);
    init.disp.cmdExecuteCommands(repeated_, 2, second_execution);
    end(repeated_);
}

void App::setup()
{
    auto queue = init.device.get_queue(test::QueueType::graphics);
    if (!queue.has_value())
        throw std::runtime_error("could not get graphics queue");
    queue_ = *queue;

    auto queue_family_index = init.device.get_queue_index(test::QueueType::graphics);
    if (!queue_family_index)
        throw std::runtime_error("could not find graphics queue");
    command_pool_ = test::create_command_pool(init.disp, *queue_family_index);

    if (uses_draws())
    {
        create_color_target();
        create_render_pass();
        create_graphics_pipelines();
        clear_color_target();
    }

    if (uses_dispatches())
    {
        create_counters();
        create_compute_pipeline();
    }

    if (uses_copies())
    {
        create_counters_copies();
    }

    switch (scenario_)
    {
        case Scenario::kPrimaryDraw:
            record_primary_draw();
            break;
        case Scenario::kPrimaryDispatch:
            record_primary_dispatch();
            break;
        case Scenario::kSecondaryDraw:
            record_secondary_draw();
            break;
        case Scenario::kSecondaryDispatch:
            record_secondary_dispatch();
            break;
        case Scenario::kSecondaryTransfer:
            record_secondary_transfer();
            break;
    }
}

bool App::frame(const int frame_num)
{
    // The command buffers of pSubmits[0] and pSubmits[1]
    std::vector<VkCommandBuffer> first;
    std::vector<VkCommandBuffer> second;

    if (uses_secondaries())
    {
        // The primary is listed once in the first frame and twice in the second
        first.assign((frame_num == 0) ? 1 : 2, repeated_);
    }
    else
    {
        first  = { repeated_, other_, repeated_ };
        second = { repeated_ };
    }

    VkSubmitInfo submit_infos[2]       = {};
    submit_infos[0].sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_infos[0].commandBufferCount = static_cast<uint32_t>(first.size());
    submit_infos[0].pCommandBuffers    = first.data();
    submit_infos[1].sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_infos[1].commandBufferCount = static_cast<uint32_t>(second.size());
    submit_infos[1].pCommandBuffers    = second.data();

    const uint32_t submit_count = second.empty() ? 1 : 2;

    if (frame_num == 0)
    {
        auto result = init.disp.queueSubmit(queue_, submit_count, submit_infos, VK_NULL_HANDLE);
        VERIFY_VK_RESULT("failed to submit queue", result);

        result = init.disp.queueWaitIdle(queue_);
        VERIFY_VK_RESULT("failed to wait for the queue", result);
    }
    else
    {
        // The other way an application waits for a submission
        VkFenceCreateInfo fence_info = {};
        fence_info.sType             = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;

        VkFence fence  = VK_NULL_HANDLE;
        auto    result = init.disp.createFence(&fence_info, nullptr, &fence);
        VERIFY_VK_RESULT("failed to create fence", result);

        result = init.disp.queueSubmit(queue_, submit_count, submit_infos, fence);
        VERIFY_VK_RESULT("failed to submit queue", result);

        result = init.disp.waitForFences(1, &fence, VK_TRUE, UINT64_MAX);
        VERIFY_VK_RESULT("failed to wait for the fence", result);

        init.disp.destroyFence(fence, nullptr);
    }

    return (static_cast<uint32_t>(frame_num) + 1) < kFrameCount;
}

void App::cleanup()
{
    // Frees the command buffers as well
    init.disp.destroyCommandPool(command_pool_, nullptr);

    if (uses_copies())
    {
        for (CountersCopy& copy : counters_copies_)
        {
            init.disp.destroyBuffer(copy.buffer, nullptr);
            init.disp.freeMemory(copy.memory, nullptr);
        }
    }

    if (uses_dispatches())
    {
        init.disp.destroyPipeline(compute_pipeline_, nullptr);
        init.disp.destroyPipelineLayout(compute_layout_, nullptr);
        init.disp.destroyDescriptorPool(descriptor_pool_, nullptr);
        init.disp.destroyDescriptorSetLayout(counters_layout_, nullptr);
        for (Counters& counters : counters_)
        {
            init.disp.destroyBuffer(counters.buffer, nullptr);
            init.disp.freeMemory(counters.memory, nullptr);
        }
    }

    if (uses_draws())
    {
        for (VkPipeline pipeline : graphics_pipelines_)
        {
            init.disp.destroyPipeline(pipeline, nullptr);
        }
        init.disp.destroyPipelineLayout(graphics_layout_, nullptr);
        init.disp.destroyFramebuffer(framebuffer_, nullptr);
        init.disp.destroyRenderPass(render_pass_, nullptr);
        init.disp.destroyImageView(color_view_, nullptr);
        init.disp.destroyImage(color_image_, nullptr);
        init.disp.freeMemory(color_memory_, nullptr);
    }
}

GFXRECON_END_NAMESPACE(dump_resources_position)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
