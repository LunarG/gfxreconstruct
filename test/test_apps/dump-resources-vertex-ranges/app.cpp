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

#include <dump_resources_vertex_ranges_app.h>

#include <cstddef>
#include <cstring>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_vertex_ranges)

// SPIR-V (glslangValidator -V -g0) of the vertex shader below
//
//   #version 450
//
//   layout(location = 0) in vec2 in_position;
//   layout(location = 1) in vec4 in_color;
//
//   layout(location = 0) flat out vec4 out_color;
//
//   void main()
//   {
//       gl_Position = vec4(in_position, 0.0, 1.0);
//       out_color   = in_color;
//   }
static const uint32_t kVertexShaderSpirv[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000001f, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0009000f, 0x00000000,
    0x00000004, 0x6e69616d, 0x00000000, 0x0000000d, 0x00000012, 0x0000001b, 0x0000001d, 0x00030047, 0x0000000b,
    0x00000002, 0x00050048, 0x0000000b, 0x00000000, 0x0000000b, 0x00000000, 0x00050048, 0x0000000b, 0x00000001,
    0x0000000b, 0x00000001, 0x00050048, 0x0000000b, 0x00000002, 0x0000000b, 0x00000003, 0x00050048, 0x0000000b,
    0x00000003, 0x0000000b, 0x00000004, 0x00040047, 0x00000012, 0x0000001e, 0x00000000, 0x00030047, 0x0000001b,
    0x0000000e, 0x00040047, 0x0000001b, 0x0000001e, 0x00000000, 0x00040047, 0x0000001d, 0x0000001e, 0x00000001,
    0x00020013, 0x00000002, 0x00030021, 0x00000003, 0x00000002, 0x00030016, 0x00000006, 0x00000020, 0x00040017,
    0x00000007, 0x00000006, 0x00000004, 0x00040015, 0x00000008, 0x00000020, 0x00000000, 0x0004002b, 0x00000008,
    0x00000009, 0x00000001, 0x0004001c, 0x0000000a, 0x00000006, 0x00000009, 0x0006001e, 0x0000000b, 0x00000007,
    0x00000006, 0x0000000a, 0x0000000a, 0x00040020, 0x0000000c, 0x00000003, 0x0000000b, 0x0004003b, 0x0000000c,
    0x0000000d, 0x00000003, 0x00040015, 0x0000000e, 0x00000020, 0x00000001, 0x0004002b, 0x0000000e, 0x0000000f,
    0x00000000, 0x00040017, 0x00000010, 0x00000006, 0x00000002, 0x00040020, 0x00000011, 0x00000001, 0x00000010,
    0x0004003b, 0x00000011, 0x00000012, 0x00000001, 0x0004002b, 0x00000006, 0x00000014, 0x00000000, 0x0004002b,
    0x00000006, 0x00000015, 0x3f800000, 0x00040020, 0x00000019, 0x00000003, 0x00000007, 0x0004003b, 0x00000019,
    0x0000001b, 0x00000003, 0x00040020, 0x0000001c, 0x00000001, 0x00000007, 0x0004003b, 0x0000001c, 0x0000001d,
    0x00000001, 0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0004003d,
    0x00000010, 0x00000013, 0x00000012, 0x00050051, 0x00000006, 0x00000016, 0x00000013, 0x00000000, 0x00050051,
    0x00000006, 0x00000017, 0x00000013, 0x00000001, 0x00070050, 0x00000007, 0x00000018, 0x00000016, 0x00000017,
    0x00000014, 0x00000015, 0x00050041, 0x00000019, 0x0000001a, 0x0000000d, 0x0000000f, 0x0003003e, 0x0000001a,
    0x00000018, 0x0004003d, 0x00000007, 0x0000001e, 0x0000001d, 0x0003003e, 0x0000001b, 0x0000001e, 0x000100fd,
    0x00010038
};

// SPIR-V (glslangValidator -V -g0) of the fragment shader below
//
//   #version 450
//
//   layout(location = 0) flat in vec4 in_color;
//
//   layout(location = 0) out vec4 out_color;
//
//   void main()
//   {
//       out_color = in_color;
//   }
static const uint32_t kFragmentShaderSpirv[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000000d, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0007000f, 0x00000004,
    0x00000004, 0x6e69616d, 0x00000000, 0x00000009, 0x0000000b, 0x00030010, 0x00000004, 0x00000007, 0x00040047,
    0x00000009, 0x0000001e, 0x00000000, 0x00030047, 0x0000000b, 0x0000000e, 0x00040047, 0x0000000b, 0x0000001e,
    0x00000000, 0x00020013, 0x00000002, 0x00030021, 0x00000003, 0x00000002, 0x00030016, 0x00000006, 0x00000020,
    0x00040017, 0x00000007, 0x00000006, 0x00000004, 0x00040020, 0x00000008, 0x00000003, 0x00000007, 0x0004003b,
    0x00000008, 0x00000009, 0x00000003, 0x00040020, 0x0000000a, 0x00000001, 0x00000007, 0x0004003b, 0x0000000a,
    0x0000000b, 0x00000001, 0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005,
    0x0004003d, 0x00000007, 0x0000000c, 0x0000000b, 0x0003003e, 0x00000009, 0x0000000c, 0x000100fd, 0x00010038
};

// The render target is small, so that dumping it stays cheap
const uint32_t RENDER_TARGET_SIZE   = 64;
const VkFormat RENDER_TARGET_FORMAT = VK_FORMAT_R8G8B8A8_UNORM;

struct Vertex
{
    float x;
    float y;
};

struct Color
{
    float r;
    float g;
    float b;
    float a;
};

const uint32_t VERTEX_BINDING   = 0;
const uint32_t INSTANCE_BINDING = 1;
const uint32_t BINDING_COUNT    = 2;

const uint32_t QUAD_COUNT        = 5;
const uint32_t VERTICES_PER_QUAD = 6;
const uint32_t VERTEX_COUNT      = QUAD_COUNT * VERTICES_PER_QUAD;
const uint32_t COLOR_COUNT       = 5;

// Quads are placed in a grid with 3 columns and 2 rows. The last cell is left empty
const uint32_t GRID_COLUMNS = 3;
const uint32_t GRID_ROWS    = 2;

// One color per instance
const Color kColors[COLOR_COUNT] = { { 1.0f, 1.0f, 1.0f, 1.0f },
                                     { 1.0f, 0.0f, 0.0f, 1.0f },
                                     { 0.0f, 1.0f, 0.0f, 1.0f },
                                     { 0.0f, 0.0f, 1.0f, 1.0f },
                                     { 1.0f, 1.0f, 0.0f, 1.0f } };

const uint32_t COMMAND_COUNT = 5;

// Layout of the indirect buffer
struct IndirectData
{
    VkDrawIndirectCommand        quad_commands[QUAD_COUNT];
    VkDrawIndirectCommand        commands[COMMAND_COUNT];
    VkDrawIndexedIndirectCommand indexed_commands[COMMAND_COUNT];
    uint32_t                     draw_count;
};

const IndirectData kIndirectData = {
    // One command per quad. Only firstVertex changes
    { { VERTICES_PER_QUAD, 1, 0, 0 },
      { VERTICES_PER_QUAD, 1, 6, 0 },
      { VERTICES_PER_QUAD, 1, 12, 0 },
      { VERTICES_PER_QUAD, 1, 18, 0 },
      { VERTICES_PER_QUAD, 1, 24, 0 } },

    // Quads 1 to 3 with instances 3, 1 and 2. The last two commands draw nothing, so quads 0 and 4 and instances 0 and
    // 4 should not be dumped
    { { VERTICES_PER_QUAD, 1, 6, 3 },
      { VERTICES_PER_QUAD, 1, 12, 1 },
      { VERTICES_PER_QUAD, 1, 18, 2 },
      { VERTICES_PER_QUAD, 0, 24, 0 },
      { 0, 1, 0, 4 } },

    // Same quads and instances. vertexOffset is added to the first two
    { { VERTICES_PER_QUAD, 1, 0, 6, 3 },
      { VERTICES_PER_QUAD, 1, 6, 6, 1 },
      { VERTICES_PER_QUAD, 1, 18, 0, 2 },
      { VERTICES_PER_QUAD, 0, 24, 0, 0 },
      { 0, 1, 0, 0, 4 } },

    // Draw count for the vkCmdDraw*IndirectCount calls
    2
};

const int NUM_FRAMES = 2;
#define IS_RUNNING(frame_num) frame_num < NUM_FRAMES;

void App::configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig* test_config)
{
    // vkCmdBindVertexBuffers2 is core in Vulkan 1.3
    instance_builder.require_api_version(1, 3, 0);
    TestAppBase::configure_instance_builder(instance_builder, test_config);
}

void App::configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector, vkmock::TestConfig*)
{
    phys_device_selector.set_minimum_version(1, 3);

    VkPhysicalDeviceFeatures features  = {};
    features.multiDrawIndirect         = VK_TRUE;
    features.drawIndirectFirstInstance = VK_TRUE;
    phys_device_selector.set_required_features(features);

    VkPhysicalDeviceVulkan12Features features_12 = {};
    features_12.drawIndirectCount                = VK_TRUE;
    phys_device_selector.set_required_features_12(features_12);
}

void App::create_render_target()
{
    VkImageCreateInfo image_info = {};
    image_info.sType             = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_info.imageType         = VK_IMAGE_TYPE_2D;
    image_info.format            = RENDER_TARGET_FORMAT;
    image_info.extent            = { RENDER_TARGET_SIZE, RENDER_TARGET_SIZE, 1 };
    image_info.mipLevels         = 1;
    image_info.arrayLayers       = 1;
    image_info.samples           = VK_SAMPLE_COUNT_1_BIT;
    image_info.tiling            = VK_IMAGE_TILING_OPTIMAL;
    image_info.usage             = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    image_info.sharingMode       = VK_SHARING_MODE_EXCLUSIVE;
    image_info.initialLayout     = VK_IMAGE_LAYOUT_UNDEFINED;
    VERIFY_VK_RESULT("failed to create render target", init.disp.createImage(&image_info, nullptr, &render_target_));

    VkMemoryRequirements memory_requirements;
    init.disp.getImageMemoryRequirements(render_target_, &memory_requirements);

    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = memory_requirements.size;
    allocate_info.memoryTypeIndex =
        find_memory_type(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    VERIFY_VK_RESULT("failed to allocate render target memory",
                     init.disp.allocateMemory(&allocate_info, nullptr, &render_target_memory_));
    VERIFY_VK_RESULT("failed to bind render target memory",
                     init.disp.bindImageMemory(render_target_, render_target_memory_, 0));

    VkImageViewCreateInfo view_info = {};
    view_info.sType                 = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view_info.image                 = render_target_;
    view_info.viewType              = VK_IMAGE_VIEW_TYPE_2D;
    view_info.format                = RENDER_TARGET_FORMAT;
    view_info.subresourceRange      = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
    VERIFY_VK_RESULT("failed to create render target view",
                     init.disp.createImageView(&view_info, nullptr, &render_target_view_));

    VkAttachmentDescription attachment = {};
    attachment.format                  = RENDER_TARGET_FORMAT;
    attachment.samples                 = VK_SAMPLE_COUNT_1_BIT;
    attachment.loadOp                  = VK_ATTACHMENT_LOAD_OP_CLEAR;
    attachment.storeOp                 = VK_ATTACHMENT_STORE_OP_STORE;
    attachment.stencilLoadOp           = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    attachment.stencilStoreOp          = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    attachment.initialLayout           = VK_IMAGE_LAYOUT_UNDEFINED;
    attachment.finalLayout             = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;

    VkAttachmentReference color_reference = {};
    color_reference.attachment            = 0;
    color_reference.layout                = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass = {};
    subpass.pipelineBindPoint    = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments    = &color_reference;

    // All frames use the same render target. Wait for the previous frame
    VkSubpassDependency dependency = {};
    dependency.srcSubpass          = VK_SUBPASS_EXTERNAL;
    dependency.dstSubpass          = 0;
    dependency.srcStageMask        = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.dstStageMask        = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.srcAccessMask       = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    dependency.dstAccessMask       = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

    VkRenderPassCreateInfo render_pass_info = {};
    render_pass_info.sType                  = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    render_pass_info.attachmentCount        = 1;
    render_pass_info.pAttachments           = &attachment;
    render_pass_info.subpassCount           = 1;
    render_pass_info.pSubpasses             = &subpass;
    render_pass_info.dependencyCount        = 1;
    render_pass_info.pDependencies          = &dependency;
    VERIFY_VK_RESULT("failed to create render pass",
                     init.disp.createRenderPass(&render_pass_info, nullptr, &render_pass_));

    VkFramebufferCreateInfo framebuffer_info = {};
    framebuffer_info.sType                   = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebuffer_info.renderPass              = render_pass_;
    framebuffer_info.attachmentCount         = 1;
    framebuffer_info.pAttachments            = &render_target_view_;
    framebuffer_info.width                   = RENDER_TARGET_SIZE;
    framebuffer_info.height                  = RENDER_TARGET_SIZE;
    framebuffer_info.layers                  = 1;
    VERIFY_VK_RESULT("failed to create framebuffer",
                     init.disp.createFramebuffer(&framebuffer_info, nullptr, &framebuffer_));
}

void App::create_buffer(const void* data, VkDeviceSize size, VkBufferUsageFlags usage, Buffer* buffer)
{
    VkBufferCreateInfo buffer_info = {};
    buffer_info.sType              = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_info.size               = size;
    buffer_info.usage              = usage;
    buffer_info.sharingMode        = VK_SHARING_MODE_EXCLUSIVE;
    VERIFY_VK_RESULT("failed to create buffer", init.disp.createBuffer(&buffer_info, nullptr, &buffer->buffer));

    VkMemoryRequirements memory_requirements;
    init.disp.getBufferMemoryRequirements(buffer->buffer, &memory_requirements);

    // Host coherent memory is always host visible as well
    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = memory_requirements.size;
    allocate_info.memoryTypeIndex =
        find_memory_type(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    VERIFY_VK_RESULT("failed to allocate buffer memory",
                     init.disp.allocateMemory(&allocate_info, nullptr, &buffer->memory));
    VERIFY_VK_RESULT("failed to bind buffer memory", init.disp.bindBufferMemory(buffer->buffer, buffer->memory, 0));

    void* mapped = nullptr;
    VERIFY_VK_RESULT("failed to map buffer memory", init.disp.mapMemory(buffer->memory, 0, VK_WHOLE_SIZE, 0, &mapped));
    memcpy(mapped, data, static_cast<size_t>(size));
    init.disp.unmapMemory(buffer->memory);
}

void App::destroy_buffer(Buffer* buffer)
{
    init.disp.destroyBuffer(buffer->buffer, nullptr);
    init.disp.freeMemory(buffer->memory, nullptr);
    *buffer = Buffer();
}

void App::create_buffers()
{
    Vertex   vertices[VERTEX_COUNT];
    uint16_t indices[VERTEX_COUNT];

    const float width  = 2.0f / GRID_COLUMNS;
    const float height = 2.0f / GRID_ROWS;
    for (uint32_t q = 0; q < QUAD_COUNT; ++q)
    {
        const float left   = -1.0f + (q % GRID_COLUMNS) * width;
        const float top    = -1.0f + (q / GRID_COLUMNS) * height;
        const float right  = left + width;
        const float bottom = top + height;

        Vertex* quad = &vertices[q * VERTICES_PER_QUAD];
        quad[0]      = { left, top };
        quad[1]      = { right, top };
        quad[2]      = { left, bottom };
        quad[3]      = { right, top };
        quad[4]      = { right, bottom };
        quad[5]      = { left, bottom };
    }

    for (uint32_t i = 0; i < VERTEX_COUNT; ++i)
    {
        indices[i] = static_cast<uint16_t>(i);
    }

    create_buffer(vertices, sizeof(vertices), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, &vertex_buffer_);
    create_buffer(kColors, sizeof(kColors), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, &instance_buffer_);
    create_buffer(indices, sizeof(indices), VK_BUFFER_USAGE_INDEX_BUFFER_BIT, &index_buffer_);
    create_buffer(&kIndirectData, sizeof(kIndirectData), VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT, &indirect_buffer_);
}

void App::create_graphics_pipelines()
{
    VkShaderModuleCreateInfo shader_info = {};
    shader_info.sType                    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    shader_info.codeSize                 = sizeof(kVertexShaderSpirv);
    shader_info.pCode                    = kVertexShaderSpirv;
    VERIFY_VK_RESULT("failed to create vertex shader module",
                     init.disp.createShaderModule(&shader_info, nullptr, &vertex_shader_));

    shader_info.codeSize = sizeof(kFragmentShaderSpirv);
    shader_info.pCode    = kFragmentShaderSpirv;
    VERIFY_VK_RESULT("failed to create fragment shader module",
                     init.disp.createShaderModule(&shader_info, nullptr, &fragment_shader_));

    VkPipelineLayoutCreateInfo pipeline_layout_info = {};
    pipeline_layout_info.sType                      = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    VERIFY_VK_RESULT("failed to create pipeline layout",
                     init.disp.createPipelineLayout(&pipeline_layout_info, nullptr, &pipeline_layout_));

    VkPipelineShaderStageCreateInfo stages[2] = {};
    stages[0].sType                           = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage                           = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module                          = vertex_shader_;
    stages[0].pName                           = "main";
    stages[1].sType                           = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[1].stage                           = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module                          = fragment_shader_;
    stages[1].pName                           = "main";

    const VkVertexInputBindingDescription bindings[BINDING_COUNT] = {
        { VERTEX_BINDING, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX },
        { INSTANCE_BINDING, sizeof(Color), VK_VERTEX_INPUT_RATE_INSTANCE }
    };
    const VkVertexInputAttributeDescription attributes[] = {
        { 0, VERTEX_BINDING, VK_FORMAT_R32G32_SFLOAT, 0 }, { 1, INSTANCE_BINDING, VK_FORMAT_R32G32B32A32_SFLOAT, 0 }
    };

    VkPipelineVertexInputStateCreateInfo vertex_input = {};
    vertex_input.sType                                = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertex_input.vertexBindingDescriptionCount        = BINDING_COUNT;
    vertex_input.pVertexBindingDescriptions           = bindings;
    vertex_input.vertexAttributeDescriptionCount      = 2;
    vertex_input.pVertexAttributeDescriptions         = attributes;

    VkPipelineInputAssemblyStateCreateInfo input_assembly = {};
    input_assembly.sType                                  = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    input_assembly.topology                               = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    const float      size     = static_cast<float>(RENDER_TARGET_SIZE);
    const VkViewport viewport = { 0.0f, 0.0f, size, size, 0.0f, 1.0f };
    const VkRect2D   scissor  = { { 0, 0 }, { RENDER_TARGET_SIZE, RENDER_TARGET_SIZE } };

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
    rasterization.frontFace                              = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterization.lineWidth                              = 1.0f;

    VkPipelineMultisampleStateCreateInfo multisample = {};
    multisample.sType                                = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisample.rasterizationSamples                 = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineColorBlendAttachmentState blend_attachment = {};
    blend_attachment.colorWriteMask =
        VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

    VkPipelineColorBlendStateCreateInfo blend = {};
    blend.sType                               = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    blend.attachmentCount                     = 1;
    blend.pAttachments                        = &blend_attachment;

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
    pipeline_info.layout                       = pipeline_layout_;
    pipeline_info.renderPass                   = render_pass_;
    pipeline_info.subpass                      = 0;
    VERIFY_VK_RESULT(
        "failed to create static stride pipeline",
        init.disp.createGraphicsPipelines(VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &static_stride_pipeline_));

    const VkDynamicState dynamic_state = VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE;

    VkPipelineDynamicStateCreateInfo dynamic_state_info = {};
    dynamic_state_info.sType                            = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamic_state_info.dynamicStateCount                = 1;
    dynamic_state_info.pDynamicStates                   = &dynamic_state;

    pipeline_info.pDynamicState = &dynamic_state_info;
    VERIFY_VK_RESULT(
        "failed to create dynamic stride pipeline",
        init.disp.createGraphicsPipelines(VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &dynamic_stride_pipeline_));
}

void App::record_draws(VkCommandBuffer command_buffer)
{
    const VkBuffer     buffers[BINDING_COUNT] = { vertex_buffer_.buffer, instance_buffer_.buffer };
    const VkDeviceSize offsets[BINDING_COUNT] = { 0, 0 };

    init.disp.cmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, static_stride_pipeline_);
    init.disp.cmdBindVertexBuffers(command_buffer, 0, BINDING_COUNT, buffers, offsets);
    init.disp.cmdBindIndexBuffer(command_buffer, index_buffer_.buffer, 0, VK_INDEX_TYPE_UINT16);

    // 1. All quads
    init.disp.cmdDrawIndirect(command_buffer,
                              indirect_buffer_.buffer,
                              offsetof(IndirectData, quad_commands),
                              QUAD_COUNT,
                              sizeof(VkDrawIndirectCommand));

    // 2. Quads 1 to 3
    init.disp.cmdDrawIndirect(command_buffer,
                              indirect_buffer_.buffer,
                              offsetof(IndirectData, commands),
                              COMMAND_COUNT,
                              sizeof(VkDrawIndirectCommand));

    // 3. Quads 1 and 2
    init.disp.cmdDrawIndirectCount(command_buffer,
                                   indirect_buffer_.buffer,
                                   offsetof(IndirectData, commands),
                                   indirect_buffer_.buffer,
                                   offsetof(IndirectData, draw_count),
                                   COMMAND_COUNT,
                                   sizeof(VkDrawIndirectCommand));

    // 4. Quads 1 to 3
    init.disp.cmdDrawIndexedIndirect(command_buffer,
                                     indirect_buffer_.buffer,
                                     offsetof(IndirectData, indexed_commands),
                                     COMMAND_COUNT,
                                     sizeof(VkDrawIndexedIndirectCommand));

    // 5. Quads 1 and 2
    init.disp.cmdDrawIndexedIndirectCount(command_buffer,
                                          indirect_buffer_.buffer,
                                          offsetof(IndirectData, indexed_commands),
                                          indirect_buffer_.buffer,
                                          offsetof(IndirectData, draw_count),
                                          COMMAND_COUNT,
                                          sizeof(VkDrawIndexedIndirectCommand));

    // 6. and 7. According to spec indexCount and instanceCount can be zero
    init.disp.cmdDrawIndexed(command_buffer, 0, 1, 0, 0, 0);
    init.disp.cmdDrawIndexed(command_buffer, VERTICES_PER_QUAD, 0, 0, 0, 0);

    // Leave out the first quad and the first color. The bound range reaches the end of each buffer, so the replay reads
    // out of bounds if it adds the first vertex or instance to the offset but doesn't subtract it from the size
    const VkDeviceSize strides[BINDING_COUNT]       = { sizeof(Vertex), sizeof(Color) };
    const VkDeviceSize bound_offsets[BINDING_COUNT] = { VERTICES_PER_QUAD * sizeof(Vertex), sizeof(Color) };
    const VkDeviceSize bound_sizes[BINDING_COUNT]   = { (VERTEX_COUNT - VERTICES_PER_QUAD) * sizeof(Vertex),
                                                        (COLOR_COUNT - 1) * sizeof(Color) };

    init.disp.cmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, dynamic_stride_pipeline_);
    init.disp.cmdBindVertexBuffers2(command_buffer, 0, BINDING_COUNT, buffers, bound_offsets, bound_sizes, strides);

    // 8. Quads 2 and 3 with instances 2 and 3
    init.disp.cmdDraw(command_buffer, 2 * VERTICES_PER_QUAD, 2, VERTICES_PER_QUAD, 1);

    // 9. Quads 2 to 4
    init.disp.cmdDrawIndirect(command_buffer,
                              indirect_buffer_.buffer,
                              offsetof(IndirectData, commands),
                              COMMAND_COUNT,
                              sizeof(VkDrawIndirectCommand));
}

bool App::frame(const int frame_num)
{
    init.disp.waitForFences(1, &sync_.in_flight_fences[current_frame_], VK_TRUE, UINT64_MAX);

    uint32_t image_index = 0;
    VkResult result      = init.disp.acquireNextImageKHR(
        init.swapchain, UINT64_MAX, sync_.available_semaphores[current_frame_], VK_NULL_HANDLE, &image_index);

    if (result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        recreate_swapchain(true);
        return IS_RUNNING(frame_num);
    }
    else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
    {
        throw test::vulkan_exception("failed to acquire next image", result);
    }

    if (sync_.image_in_flight[image_index] != VK_NULL_HANDLE)
    {
        init.disp.waitForFences(1, &sync_.image_in_flight[image_index], VK_TRUE, UINT64_MAX);
    }
    sync_.image_in_flight[image_index] = sync_.in_flight_fences[current_frame_];

    init.disp.resetCommandPool(command_pools_[current_frame_], 0);
    VkCommandBufferAllocateInfo allocate_info = {};
    allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandBufferCount          = 1;
    allocate_info.commandPool                 = command_pools_[current_frame_];
    allocate_info.level                       = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    VkCommandBuffer command_buffer;
    result = init.disp.allocateCommandBuffers(&allocate_info, &command_buffer);
    VERIFY_VK_RESULT("failed to allocate command buffer", result);

    {
        VkCommandBufferBeginInfo begin_info = {};
        begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        result                              = init.disp.beginCommandBuffer(command_buffer, &begin_info);
        VERIFY_VK_RESULT("failed to begin command buffer", result);

        // Nothing is drawn to the swapchain image. Transition it so it can be presented
        {
            VkImageMemoryBarrier image_barrier        = {};
            image_barrier.sType                       = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            image_barrier.image                       = init.swapchain_images[image_index];
            image_barrier.oldLayout                   = VK_IMAGE_LAYOUT_UNDEFINED;
            image_barrier.newLayout                   = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
            image_barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            image_barrier.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;
            image_barrier.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
            image_barrier.srcAccessMask               = VK_ACCESS_NONE;
            image_barrier.dstAccessMask               = VK_ACCESS_NONE;
            init.disp.cmdPipelineBarrier(command_buffer,
                                         VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                         VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                                         0,
                                         0,
                                         nullptr,
                                         0,
                                         nullptr,
                                         1,
                                         &image_barrier);
        }

        VkClearValue clear_value = {};

        VkRenderPassBeginInfo render_pass_begin = {};
        render_pass_begin.sType                 = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        render_pass_begin.renderPass            = render_pass_;
        render_pass_begin.framebuffer           = framebuffer_;
        render_pass_begin.renderArea            = { { 0, 0 }, { RENDER_TARGET_SIZE, RENDER_TARGET_SIZE } };
        render_pass_begin.clearValueCount       = 1;
        render_pass_begin.pClearValues          = &clear_value;

        init.disp.cmdBeginRenderPass(command_buffer, &render_pass_begin, VK_SUBPASS_CONTENTS_INLINE);
        record_draws(command_buffer);
        init.disp.cmdEndRenderPass(command_buffer);

        result = init.disp.endCommandBuffer(command_buffer);
        VERIFY_VK_RESULT("failed to end command buffer", result);
    }

    VkSubmitInfo submit_info = {};
    submit_info.sType        = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkSemaphore          wait_semaphores[] = { sync_.available_semaphores[current_frame_] };
    VkPipelineStageFlags wait_stages[]     = { VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT };
    submit_info.waitSemaphoreCount         = 1;
    submit_info.pWaitSemaphores            = wait_semaphores;
    submit_info.pWaitDstStageMask          = wait_stages;

    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers    = &command_buffer;

    VkSemaphore signal_semaphores[]  = { sync_.finished_semaphore[image_index] };
    submit_info.signalSemaphoreCount = 1;
    submit_info.pSignalSemaphores    = signal_semaphores;

    init.disp.resetFences(1, &sync_.in_flight_fences[current_frame_]);

    result = init.disp.queueSubmit(graphics_queue_, 1, &submit_info, sync_.in_flight_fences[current_frame_]);
    VERIFY_VK_RESULT("failed to submit queue", result);

    VkPresentInfoKHR present_info = {};
    present_info.sType            = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

    present_info.waitSemaphoreCount = 1;
    present_info.pWaitSemaphores    = signal_semaphores;

    VkSwapchainKHR swapchains[] = { init.swapchain };
    present_info.swapchainCount = 1;
    present_info.pSwapchains    = swapchains;

    present_info.pImageIndices = &image_index;

    result = init.disp.queuePresentKHR(present_queue_, &present_info);
    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
    {
        recreate_swapchain(true);
        return IS_RUNNING(frame_num);
    }
    VERIFY_VK_RESULT("failed to present queue", result);

    current_frame_ = (current_frame_ + 1) % MAX_FRAMES_IN_FLIGHT;

    return IS_RUNNING(frame_num);
}

void App::cleanup()
{
    init.disp.destroyPipeline(static_stride_pipeline_, nullptr);
    init.disp.destroyPipeline(dynamic_stride_pipeline_, nullptr);
    init.disp.destroyPipelineLayout(pipeline_layout_, nullptr);
    init.disp.destroyShaderModule(vertex_shader_, nullptr);
    init.disp.destroyShaderModule(fragment_shader_, nullptr);

    destroy_buffer(&vertex_buffer_);
    destroy_buffer(&instance_buffer_);
    destroy_buffer(&index_buffer_);
    destroy_buffer(&indirect_buffer_);

    init.disp.destroyFramebuffer(framebuffer_, nullptr);
    init.disp.destroyRenderPass(render_pass_, nullptr);
    init.disp.destroyImageView(render_target_view_, nullptr);
    init.disp.destroyImage(render_target_, nullptr);
    init.disp.freeMemory(render_target_memory_, nullptr);

    for (size_t i = 0; i < sync_.finished_semaphore.size(); ++i)
    {
        init.disp.destroySemaphore(sync_.finished_semaphore[i], nullptr);
    }
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        init.disp.destroySemaphore(sync_.available_semaphores[i], nullptr);
        init.disp.destroyFence(sync_.in_flight_fences[i], nullptr);
    }

    for (auto command_pool : command_pools_)
    {
        init.disp.destroyCommandPool(command_pool, nullptr);
    }
}

void App::setup()
{
    auto graphics_queue = init.device.get_queue(test::QueueType::graphics);
    if (!graphics_queue.has_value())
        throw std::runtime_error("could not get graphics queue");
    graphics_queue_ = *graphics_queue;

    auto present_queue = init.device.get_queue(test::QueueType::present);
    if (!present_queue.has_value())
        throw std::runtime_error("could not get present queue");
    present_queue_ = *present_queue;

    auto queue_family_index = init.device.get_queue_index(test::QueueType::graphics);
    if (!queue_family_index)
        throw std::runtime_error("could not find graphics queue");
    for (auto& command_pool : command_pools_)
    {
        command_pool = test::create_command_pool(init.disp, *queue_family_index);
    }

    sync_ = test::create_sync_objects(init.swapchain, init.disp, MAX_FRAMES_IN_FLIGHT);

    create_render_target();
    create_buffers();
    create_graphics_pipelines();
}

GFXRECON_END_NAMESPACE(dump_resources_vertex_ranges)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
