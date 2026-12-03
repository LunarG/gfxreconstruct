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

#include <transform_feedback_byte_count_app.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(transform_feedback_byte_count)

// SPIR-V (glslangValidator -V) of the vertex shader below: every three vertices make one triangle that covers the
// whole render target. The position is captured by transform feedback.
//
//   #version 450
//
//   layout(xfb_buffer = 0, xfb_offset = 0, xfb_stride = 16, location = 0) out vec4 out_position;
//
//   void main()
//   {
//       // Every three vertices make one triangle that covers the whole render target
//       int  corner  = gl_VertexIndex % 3;
//       vec2 pos     = vec2((corner << 1) & 2, corner & 2);
//       out_position = vec4(pos * 2.0 - 1.0, 0.0, 1.0);
//       gl_Position  = out_position;
//   }
static const uint32_t kCaptureVertexShaderSpirv[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x00000032, 0x00000000, 0x00020011, 0x00000001, 0x00020011, 0x00000035,
    0x0006000b, 0x00000001, 0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001,
    0x0008000f, 0x00000000, 0x00000004, 0x6e69616d, 0x00000000, 0x0000000a, 0x0000001e, 0x0000002e, 0x00030010,
    0x00000004, 0x0000000b, 0x00030003, 0x00000002, 0x000001c2, 0x00040005, 0x00000004, 0x6e69616d, 0x00000000,
    0x00040005, 0x00000008, 0x6e726f63, 0x00007265, 0x00060005, 0x0000000a, 0x565f6c67, 0x65747265, 0x646e4978,
    0x00007865, 0x00030005, 0x00000011, 0x00736f70, 0x00060005, 0x0000001e, 0x5f74756f, 0x69736f70, 0x6e6f6974,
    0x00000000, 0x00060005, 0x0000002c, 0x505f6c67, 0x65567265, 0x78657472, 0x00000000, 0x00060006, 0x0000002c,
    0x00000000, 0x505f6c67, 0x7469736f, 0x006e6f69, 0x00070006, 0x0000002c, 0x00000001, 0x505f6c67, 0x746e696f,
    0x657a6953, 0x00000000, 0x00070006, 0x0000002c, 0x00000002, 0x435f6c67, 0x4470696c, 0x61747369, 0x0065636e,
    0x00070006, 0x0000002c, 0x00000003, 0x435f6c67, 0x446c6c75, 0x61747369, 0x0065636e, 0x00030005, 0x0000002e,
    0x00000000, 0x00040047, 0x0000000a, 0x0000000b, 0x0000002a, 0x00040047, 0x0000001e, 0x0000001e, 0x00000000,
    0x00040047, 0x0000001e, 0x00000023, 0x00000000, 0x00040047, 0x0000001e, 0x00000024, 0x00000000, 0x00040047,
    0x0000001e, 0x00000025, 0x00000010, 0x00030047, 0x0000002c, 0x00000002, 0x00050048, 0x0000002c, 0x00000000,
    0x0000000b, 0x00000000, 0x00050048, 0x0000002c, 0x00000001, 0x0000000b, 0x00000001, 0x00050048, 0x0000002c,
    0x00000002, 0x0000000b, 0x00000003, 0x00050048, 0x0000002c, 0x00000003, 0x0000000b, 0x00000004, 0x00040047,
    0x0000002e, 0x00000024, 0x00000000, 0x00040047, 0x0000002e, 0x00000025, 0x00000010, 0x00020013, 0x00000002,
    0x00030021, 0x00000003, 0x00000002, 0x00040015, 0x00000006, 0x00000020, 0x00000001, 0x00040020, 0x00000007,
    0x00000007, 0x00000006, 0x00040020, 0x00000009, 0x00000001, 0x00000006, 0x0004003b, 0x00000009, 0x0000000a,
    0x00000001, 0x0004002b, 0x00000006, 0x0000000c, 0x00000003, 0x00030016, 0x0000000e, 0x00000020, 0x00040017,
    0x0000000f, 0x0000000e, 0x00000002, 0x00040020, 0x00000010, 0x00000007, 0x0000000f, 0x0004002b, 0x00000006,
    0x00000013, 0x00000001, 0x0004002b, 0x00000006, 0x00000015, 0x00000002, 0x00040017, 0x0000001c, 0x0000000e,
    0x00000004, 0x00040020, 0x0000001d, 0x00000003, 0x0000001c, 0x0004003b, 0x0000001d, 0x0000001e, 0x00000003,
    0x0004002b, 0x0000000e, 0x00000020, 0x40000000, 0x0004002b, 0x0000000e, 0x00000022, 0x3f800000, 0x0004002b,
    0x0000000e, 0x00000025, 0x00000000, 0x00040015, 0x00000029, 0x00000020, 0x00000000, 0x0004002b, 0x00000029,
    0x0000002a, 0x00000001, 0x0004001c, 0x0000002b, 0x0000000e, 0x0000002a, 0x0006001e, 0x0000002c, 0x0000001c,
    0x0000000e, 0x0000002b, 0x0000002b, 0x00040020, 0x0000002d, 0x00000003, 0x0000002c, 0x0004003b, 0x0000002d,
    0x0000002e, 0x00000003, 0x0004002b, 0x00000006, 0x0000002f, 0x00000000, 0x00050036, 0x00000002, 0x00000004,
    0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0004003b, 0x00000007, 0x00000008, 0x00000007, 0x0004003b,
    0x00000010, 0x00000011, 0x00000007, 0x0004003d, 0x00000006, 0x0000000b, 0x0000000a, 0x0005008b, 0x00000006,
    0x0000000d, 0x0000000b, 0x0000000c, 0x0003003e, 0x00000008, 0x0000000d, 0x0004003d, 0x00000006, 0x00000012,
    0x00000008, 0x000500c4, 0x00000006, 0x00000014, 0x00000012, 0x00000013, 0x000500c7, 0x00000006, 0x00000016,
    0x00000014, 0x00000015, 0x0004006f, 0x0000000e, 0x00000017, 0x00000016, 0x0004003d, 0x00000006, 0x00000018,
    0x00000008, 0x000500c7, 0x00000006, 0x00000019, 0x00000018, 0x00000015, 0x0004006f, 0x0000000e, 0x0000001a,
    0x00000019, 0x00050050, 0x0000000f, 0x0000001b, 0x00000017, 0x0000001a, 0x0003003e, 0x00000011, 0x0000001b,
    0x0004003d, 0x0000000f, 0x0000001f, 0x00000011, 0x0005008e, 0x0000000f, 0x00000021, 0x0000001f, 0x00000020,
    0x00050050, 0x0000000f, 0x00000023, 0x00000022, 0x00000022, 0x00050083, 0x0000000f, 0x00000024, 0x00000021,
    0x00000023, 0x00050051, 0x0000000e, 0x00000026, 0x00000024, 0x00000000, 0x00050051, 0x0000000e, 0x00000027,
    0x00000024, 0x00000001, 0x00070050, 0x0000001c, 0x00000028, 0x00000026, 0x00000027, 0x00000025, 0x00000022,
    0x0003003e, 0x0000001e, 0x00000028, 0x0004003d, 0x0000001c, 0x00000030, 0x0000001e, 0x00050041, 0x0000001d,
    0x00000031, 0x0000002e, 0x0000002f, 0x0003003e, 0x00000031, 0x00000030, 0x000100fd, 0x00010038
};

// SPIR-V (glslangValidator -V) of the vertex shader below: it passes on the captured position, which it gets as a
// vertex attribute.
//
//   #version 450
//
//   layout(location = 0) in vec4 in_position;
//
//   void main()
//   {
//       gl_Position = in_position;
//   }
static const uint32_t kDrawVertexShaderSpirv[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x00000015, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0007000f, 0x00000000,
    0x00000004, 0x6e69616d, 0x00000000, 0x0000000d, 0x00000011, 0x00030003, 0x00000002, 0x000001c2, 0x00040005,
    0x00000004, 0x6e69616d, 0x00000000, 0x00060005, 0x0000000b, 0x505f6c67, 0x65567265, 0x78657472, 0x00000000,
    0x00060006, 0x0000000b, 0x00000000, 0x505f6c67, 0x7469736f, 0x006e6f69, 0x00070006, 0x0000000b, 0x00000001,
    0x505f6c67, 0x746e696f, 0x657a6953, 0x00000000, 0x00070006, 0x0000000b, 0x00000002, 0x435f6c67, 0x4470696c,
    0x61747369, 0x0065636e, 0x00070006, 0x0000000b, 0x00000003, 0x435f6c67, 0x446c6c75, 0x61747369, 0x0065636e,
    0x00030005, 0x0000000d, 0x00000000, 0x00050005, 0x00000011, 0x705f6e69, 0x7469736f, 0x006e6f69, 0x00030047,
    0x0000000b, 0x00000002, 0x00050048, 0x0000000b, 0x00000000, 0x0000000b, 0x00000000, 0x00050048, 0x0000000b,
    0x00000001, 0x0000000b, 0x00000001, 0x00050048, 0x0000000b, 0x00000002, 0x0000000b, 0x00000003, 0x00050048,
    0x0000000b, 0x00000003, 0x0000000b, 0x00000004, 0x00040047, 0x00000011, 0x0000001e, 0x00000000, 0x00020013,
    0x00000002, 0x00030021, 0x00000003, 0x00000002, 0x00030016, 0x00000006, 0x00000020, 0x00040017, 0x00000007,
    0x00000006, 0x00000004, 0x00040015, 0x00000008, 0x00000020, 0x00000000, 0x0004002b, 0x00000008, 0x00000009,
    0x00000001, 0x0004001c, 0x0000000a, 0x00000006, 0x00000009, 0x0006001e, 0x0000000b, 0x00000007, 0x00000006,
    0x0000000a, 0x0000000a, 0x00040020, 0x0000000c, 0x00000003, 0x0000000b, 0x0004003b, 0x0000000c, 0x0000000d,
    0x00000003, 0x00040015, 0x0000000e, 0x00000020, 0x00000001, 0x0004002b, 0x0000000e, 0x0000000f, 0x00000000,
    0x00040020, 0x00000010, 0x00000001, 0x00000007, 0x0004003b, 0x00000010, 0x00000011, 0x00000001, 0x00040020,
    0x00000013, 0x00000003, 0x00000007, 0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8,
    0x00000005, 0x0004003d, 0x00000007, 0x00000012, 0x00000011, 0x00050041, 0x00000013, 0x00000014, 0x0000000d,
    0x0000000f, 0x0003003e, 0x00000014, 0x00000012, 0x000100fd, 0x00010038
};

// SPIR-V (glslangValidator -V) of the fragment shader below: a constant color, which the pipeline adds to what the
// render target already holds.
//
//   #version 450
//
//   layout(location = 0) out vec4 out_color;
//
//   void main()
//   {
//       out_color = vec4(0.125);
//   }
static const uint32_t kDrawFragmentShaderSpirv[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000000c, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0006000f, 0x00000004,
    0x00000004, 0x6e69616d, 0x00000000, 0x00000009, 0x00030010, 0x00000004, 0x00000007, 0x00030003, 0x00000002,
    0x000001c2, 0x00040005, 0x00000004, 0x6e69616d, 0x00000000, 0x00050005, 0x00000009, 0x5f74756f, 0x6f6c6f63,
    0x00000072, 0x00040047, 0x00000009, 0x0000001e, 0x00000000, 0x00020013, 0x00000002, 0x00030021, 0x00000003,
    0x00000002, 0x00030016, 0x00000006, 0x00000020, 0x00040017, 0x00000007, 0x00000006, 0x00000004, 0x00040020,
    0x00000008, 0x00000003, 0x00000007, 0x0004003b, 0x00000008, 0x00000009, 0x00000003, 0x0004002b, 0x00000006,
    0x0000000a, 0x3e000000, 0x0007002c, 0x00000007, 0x0000000b, 0x0000000a, 0x0000000a, 0x0000000a, 0x0000000a,
    0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0003003e, 0x00000009,
    0x0000000b, 0x000100fd, 0x00010038
};

// The render target is small, so that dumping it stays cheap
const uint32_t RENDER_TARGET_SIZE   = 64;
const VkFormat RENDER_TARGET_FORMAT = VK_FORMAT_R8G8B8A8_UNORM;

// A captured vertex is the vec4 position that the capture shader writes
const uint32_t VERTEX_STRIDE         = 4 * sizeof(float);
const uint32_t VERTICES_PER_TRIANGLE = 3;

// The byte count is kept away from the start of its buffer, for the draw call to have a counterBufferOffset
const VkDeviceSize COUNTER_BUFFER_SIZE   = 16;
const VkDeviceSize COUNTER_BUFFER_OFFSET = 8;

// The counterOffset of the draw call: the bytes of one triangle are left out of the byte count, so the draw call
// always draws one triangle less than what was captured
const uint32_t COUNTER_OFFSET = VERTICES_PER_TRIANGLE * VERTEX_STRIDE;

const int NUM_FRAMES = 2;
#define IS_RUNNING(frame_num) frame_num < NUM_FRAMES;

// Frame N captures N + 2 triangles and draws N + 1 of them. The last frame is frame NUM_FRAMES.
const uint32_t     MAX_CAPTURED_TRIANGLES = NUM_FRAMES + 2;
const VkDeviceSize FEEDBACK_BUFFER_SIZE   = MAX_CAPTURED_TRIANGLES * VERTICES_PER_TRIANGLE * VERTEX_STRIDE;

// How many times the primary executes the secondary that holds the draw call (DrawLevel::kSecondary)
const uint32_t EXECUTION_COUNT = 2;

void App::configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector, vkmock::TestConfig*)
{
    phys_device_selector.add_required_extension(VK_EXT_TRANSFORM_FEEDBACK_EXTENSION_NAME);
}

void App::configure_device_builder(test::DeviceBuilder&        device_builder,
                                   test::PhysicalDevice const& physical_device,
                                   vkmock::TestConfig*)
{
    transform_feedback_features_.sType             = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT;
    transform_feedback_features_.pNext             = nullptr;
    transform_feedback_features_.transformFeedback = VK_TRUE;
    device_builder.add_pNext(&transform_feedback_features_);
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

    // Both render passes of a frame are instances of this one. It clears the render target, so the triangles of a
    // frame always add up from zero.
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

    VkRenderPassCreateInfo render_pass_info = {};
    render_pass_info.sType                  = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    render_pass_info.attachmentCount        = 1;
    render_pass_info.pAttachments           = &attachment;
    render_pass_info.subpassCount           = 1;
    render_pass_info.pSubpasses             = &subpass;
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

void App::create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, VkBuffer* buffer, VkDeviceMemory* memory)
{
    VkBufferCreateInfo buffer_info = {};
    buffer_info.sType              = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_info.size               = size;
    buffer_info.usage              = usage;
    buffer_info.sharingMode        = VK_SHARING_MODE_EXCLUSIVE;
    VERIFY_VK_RESULT("failed to create buffer", init.disp.createBuffer(&buffer_info, nullptr, buffer));

    VkMemoryRequirements memory_requirements;
    init.disp.getBufferMemoryRequirements(*buffer, &memory_requirements);

    // Device-local only: the buffers are written by transform feedback, so nothing of them goes through host memory
    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = memory_requirements.size;
    allocate_info.memoryTypeIndex =
        find_memory_type(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    VERIFY_VK_RESULT("failed to allocate buffer memory", init.disp.allocateMemory(&allocate_info, nullptr, memory));

    VERIFY_VK_RESULT("failed to bind buffer memory", init.disp.bindBufferMemory(*buffer, *memory, 0));
}

void App::create_buffers()
{
    create_buffer(FEEDBACK_BUFFER_SIZE,
                  VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                  &feedback_buffer_,
                  &feedback_buffer_memory_);

    create_buffer(COUNTER_BUFFER_SIZE,
                  VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT | VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT,
                  &counter_buffer_,
                  &counter_buffer_memory_);
}

void App::create_graphics_pipelines()
{
    VkShaderModuleCreateInfo shader_info = {};
    shader_info.sType                    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    shader_info.codeSize                 = sizeof(kCaptureVertexShaderSpirv);
    shader_info.pCode                    = kCaptureVertexShaderSpirv;
    VERIFY_VK_RESULT("failed to create capture vertex shader module",
                     init.disp.createShaderModule(&shader_info, nullptr, &capture_vertex_shader_));

    shader_info.codeSize = sizeof(kDrawVertexShaderSpirv);
    shader_info.pCode    = kDrawVertexShaderSpirv;
    VERIFY_VK_RESULT("failed to create draw vertex shader module",
                     init.disp.createShaderModule(&shader_info, nullptr, &draw_vertex_shader_));

    shader_info.codeSize = sizeof(kDrawFragmentShaderSpirv);
    shader_info.pCode    = kDrawFragmentShaderSpirv;
    VERIFY_VK_RESULT("failed to create draw fragment shader module",
                     init.disp.createShaderModule(&shader_info, nullptr, &draw_fragment_shader_));

    VkPipelineLayoutCreateInfo pipeline_layout_info = {};
    pipeline_layout_info.sType                      = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    VERIFY_VK_RESULT("failed to create pipeline layout",
                     init.disp.createPipelineLayout(&pipeline_layout_info, nullptr, &pipeline_layout_));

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

    // Additive blending: every triangle adds the color of the fragment shader to the render target
    VkPipelineColorBlendAttachmentState blend_attachment = {};
    blend_attachment.blendEnable                         = VK_TRUE;
    blend_attachment.srcColorBlendFactor                 = VK_BLEND_FACTOR_ONE;
    blend_attachment.dstColorBlendFactor                 = VK_BLEND_FACTOR_ONE;
    blend_attachment.colorBlendOp                        = VK_BLEND_OP_ADD;
    blend_attachment.srcAlphaBlendFactor                 = VK_BLEND_FACTOR_ONE;
    blend_attachment.dstAlphaBlendFactor                 = VK_BLEND_FACTOR_ONE;
    blend_attachment.alphaBlendOp                        = VK_BLEND_OP_ADD;
    blend_attachment.colorWriteMask =
        VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

    VkPipelineColorBlendStateCreateInfo blend = {};
    blend.sType                               = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    blend.attachmentCount                     = 1;
    blend.pAttachments                        = &blend_attachment;

    // The capture pipeline: the vertices come from the vertex index and are captured by transform feedback. Nothing
    // is rasterized.
    {
        VkPipelineShaderStageCreateInfo stage = {};
        stage.sType                           = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stage.stage                           = VK_SHADER_STAGE_VERTEX_BIT;
        stage.module                          = capture_vertex_shader_;
        stage.pName                           = "main";

        VkPipelineVertexInputStateCreateInfo vertex_input = {};
        vertex_input.sType                                = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

        VkPipelineRasterizationStateCreateInfo discard = rasterization;
        discard.rasterizerDiscardEnable                = VK_TRUE;

        VkGraphicsPipelineCreateInfo pipeline_info = {};
        pipeline_info.sType                        = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipeline_info.stageCount                   = 1;
        pipeline_info.pStages                      = &stage;
        pipeline_info.pVertexInputState            = &vertex_input;
        pipeline_info.pInputAssemblyState          = &input_assembly;
        pipeline_info.pRasterizationState          = &discard;
        pipeline_info.layout                       = pipeline_layout_;
        pipeline_info.renderPass                   = render_pass_;
        pipeline_info.subpass                      = 0;
        VERIFY_VK_RESULT(
            "failed to create capture pipeline",
            init.disp.createGraphicsPipelines(VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &capture_pipeline_));
    }

    // The draw pipeline: the transform feedback buffer is its vertex buffer
    {
        VkPipelineShaderStageCreateInfo stages[2] = {};
        stages[0].sType                           = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[0].stage                           = VK_SHADER_STAGE_VERTEX_BIT;
        stages[0].module                          = draw_vertex_shader_;
        stages[0].pName                           = "main";
        stages[1].sType                           = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[1].stage                           = VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[1].module                          = draw_fragment_shader_;
        stages[1].pName                           = "main";

        const VkVertexInputBindingDescription   binding   = { 0, VERTEX_STRIDE, VK_VERTEX_INPUT_RATE_VERTEX };
        const VkVertexInputAttributeDescription attribute = { 0, 0, VK_FORMAT_R32G32B32A32_SFLOAT, 0 };

        VkPipelineVertexInputStateCreateInfo vertex_input = {};
        vertex_input.sType                                = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        vertex_input.vertexBindingDescriptionCount        = 1;
        vertex_input.pVertexBindingDescriptions           = &binding;
        vertex_input.vertexAttributeDescriptionCount      = 1;
        vertex_input.pVertexAttributeDescriptions         = &attribute;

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
            "failed to create draw pipeline",
            init.disp.createGraphicsPipelines(VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &draw_pipeline_));
    }
}

void App::record_draw(VkCommandBuffer command_buffer)
{
    const VkDeviceSize vertex_buffer_offset = 0;

    init.disp.cmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, draw_pipeline_);
    init.disp.cmdBindVertexBuffers(command_buffer, 0, 1, &feedback_buffer_, &vertex_buffer_offset);
    init.disp.cmdDrawIndirectByteCountEXT(
        command_buffer, 1, 0, counter_buffer_, COUNTER_BUFFER_OFFSET, COUNTER_OFFSET, VERTEX_STRIDE);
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
    VkCommandBuffer primary;
    result = init.disp.allocateCommandBuffers(&allocate_info, &primary);
    VERIFY_VK_RESULT("failed to allocate primary command buffer", result);

    // The secondary holds the draw call and the state it needs, and continues the second render pass of the primary.
    // It is recorded once and executed EXECUTION_COUNT times, which is what SIMULTANEOUS_USE is required for.
    VkCommandBuffer secondary = VK_NULL_HANDLE;
    if (draw_level_ == DrawLevel::kSecondary)
    {
        allocate_info.level = VK_COMMAND_BUFFER_LEVEL_SECONDARY;
        result              = init.disp.allocateCommandBuffers(&allocate_info, &secondary);
        VERIFY_VK_RESULT("failed to allocate secondary command buffer", result);

        VkCommandBufferInheritanceInfo inheritance_info = {};
        inheritance_info.sType                          = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;
        inheritance_info.renderPass                     = render_pass_;
        inheritance_info.subpass                        = 0;
        inheritance_info.framebuffer                    = framebuffer_;

        VkCommandBufferBeginInfo begin_info = {};
        begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        begin_info.flags =
            VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT | VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT;
        begin_info.pInheritanceInfo = &inheritance_info;
        result                      = init.disp.beginCommandBuffer(secondary, &begin_info);
        VERIFY_VK_RESULT("failed to begin secondary command buffer", result);

        record_draw(secondary);

        result = init.disp.endCommandBuffer(secondary);
        VERIFY_VK_RESULT("failed to end secondary command buffer", result);
    }

    {
        VkCommandBufferBeginInfo begin_info = {};
        begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        result                              = init.disp.beginCommandBuffer(primary, &begin_info);
        VERIFY_VK_RESULT("failed to begin primary command buffer", result);

        // The test renders offscreen: transition the acquired image straight to PRESENT_SRC so it can be presented.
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
            init.disp.cmdPipelineBarrier(primary,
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

        // First render pass: capture the triangles of this frame. The transform feedback starts at the beginning of
        // its buffer and leaves the number of bytes it wrote in the counter buffer.
        {
            const uint32_t     captured_triangles     = static_cast<uint32_t>(frame_num) + 2;
            const VkDeviceSize feedback_buffer_offset = 0;

            init.disp.cmdBeginRenderPass(primary, &render_pass_begin, VK_SUBPASS_CONTENTS_INLINE);
            init.disp.cmdBindPipeline(primary, VK_PIPELINE_BIND_POINT_GRAPHICS, capture_pipeline_);
            init.disp.cmdBindTransformFeedbackBuffersEXT(
                primary, 0, 1, &feedback_buffer_, &feedback_buffer_offset, nullptr);
            init.disp.cmdBeginTransformFeedbackEXT(primary, 0, 0, nullptr, nullptr);
            init.disp.cmdDraw(primary, captured_triangles * VERTICES_PER_TRIANGLE, 1, 0, 0);
            init.disp.cmdEndTransformFeedbackEXT(primary, 0, 1, &counter_buffer_, &COUNTER_BUFFER_OFFSET);
            init.disp.cmdEndRenderPass(primary);
        }

        // What the transform feedback wrote is read by the draw call: the vertices and the byte count
        {
            VkBufferMemoryBarrier buffer_barriers[2] = {};
            buffer_barriers[0].sType                 = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
            buffer_barriers[0].srcAccessMask         = VK_ACCESS_TRANSFORM_FEEDBACK_WRITE_BIT_EXT;
            buffer_barriers[0].dstAccessMask         = VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT;
            buffer_barriers[0].srcQueueFamilyIndex   = VK_QUEUE_FAMILY_IGNORED;
            buffer_barriers[0].dstQueueFamilyIndex   = VK_QUEUE_FAMILY_IGNORED;
            buffer_barriers[0].buffer                = feedback_buffer_;
            buffer_barriers[0].size                  = VK_WHOLE_SIZE;
            buffer_barriers[1].sType                 = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
            buffer_barriers[1].srcAccessMask         = VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT;
            buffer_barriers[1].dstAccessMask         = VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT;
            buffer_barriers[1].srcQueueFamilyIndex   = VK_QUEUE_FAMILY_IGNORED;
            buffer_barriers[1].dstQueueFamilyIndex   = VK_QUEUE_FAMILY_IGNORED;
            buffer_barriers[1].buffer                = counter_buffer_;
            buffer_barriers[1].size                  = VK_WHOLE_SIZE;
            init.disp.cmdPipelineBarrier(primary,
                                         VK_PIPELINE_STAGE_TRANSFORM_FEEDBACK_BIT_EXT,
                                         VK_PIPELINE_STAGE_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT,
                                         0,
                                         0,
                                         nullptr,
                                         2,
                                         buffer_barriers,
                                         0,
                                         nullptr);
        }

        // Second render pass: draw what was captured
        if (draw_level_ == DrawLevel::kPrimary)
        {
            init.disp.cmdBeginRenderPass(primary, &render_pass_begin, VK_SUBPASS_CONTENTS_INLINE);
            record_draw(primary);
            init.disp.cmdEndRenderPass(primary);
        }
        else
        {
            // Each execution is a separate vkCmdExecuteCommands
            init.disp.cmdBeginRenderPass(primary, &render_pass_begin, VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS);
            for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
            {
                init.disp.cmdExecuteCommands(primary, 1, &secondary);
            }
            init.disp.cmdEndRenderPass(primary);
        }

        result = init.disp.endCommandBuffer(primary);
        VERIFY_VK_RESULT("failed to end primary command buffer", result);
    }

    VkSubmitInfo submitInfo = {};
    submitInfo.sType        = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkSemaphore          wait_semaphores[] = { sync_.available_semaphores[current_frame_] };
    VkPipelineStageFlags wait_stages[]     = { VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT };
    submitInfo.waitSemaphoreCount          = 1;
    submitInfo.pWaitSemaphores             = wait_semaphores;
    submitInfo.pWaitDstStageMask           = wait_stages;

    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers    = &primary;

    VkSemaphore signal_semaphores[] = { sync_.finished_semaphore[image_index] };
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores    = signal_semaphores;

    init.disp.resetFences(1, &sync_.in_flight_fences[current_frame_]);

    result = init.disp.queueSubmit(graphics_queue_, 1, &submitInfo, sync_.in_flight_fences[current_frame_]);
    VERIFY_VK_RESULT("failed to submit queue", result);

    VkPresentInfoKHR present_info = {};
    present_info.sType            = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

    present_info.waitSemaphoreCount = 1;
    present_info.pWaitSemaphores    = signal_semaphores;

    VkSwapchainKHR swapChains[] = { init.swapchain };
    present_info.swapchainCount = 1;
    present_info.pSwapchains    = swapChains;

    present_info.pImageIndices = &image_index;

    result = init.disp.queuePresentKHR(present_queue_, &present_info);
    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
    {
        recreate_swapchain(true);
        return frame_num >= NUM_FRAMES;
    }
    VERIFY_VK_RESULT("failed to present queue", result);

    current_frame_ = (current_frame_ + 1) % MAX_FRAMES_IN_FLIGHT;

    return IS_RUNNING(frame_num);
}

void App::cleanup()
{
    init.disp.destroyPipeline(capture_pipeline_, nullptr);
    init.disp.destroyPipeline(draw_pipeline_, nullptr);
    init.disp.destroyPipelineLayout(pipeline_layout_, nullptr);
    init.disp.destroyShaderModule(capture_vertex_shader_, nullptr);
    init.disp.destroyShaderModule(draw_vertex_shader_, nullptr);
    init.disp.destroyShaderModule(draw_fragment_shader_, nullptr);

    init.disp.destroyBuffer(feedback_buffer_, nullptr);
    init.disp.freeMemory(feedback_buffer_memory_, nullptr);
    init.disp.destroyBuffer(counter_buffer_, nullptr);
    init.disp.freeMemory(counter_buffer_memory_, nullptr);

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

GFXRECON_END_NAMESPACE(transform_feedback_byte_count)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
