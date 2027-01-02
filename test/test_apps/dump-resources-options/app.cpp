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

#include "dump_resources_options_app.h"

#include <cstdio>
#include <cstring>
#include <stdexcept>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_options)

static const uint32_t kFrameCount = 3;

static const VkFormat kColorFormat    = VK_FORMAT_R8G8B8A8_UNORM;
static const VkFormat kDepthFormat    = VK_FORMAT_D16_UNORM;
static const uint32_t kTexelSize      = 4;
static const uint32_t kAttachmentSize = 64;

// The texture the transfer commands write and the draws read
static const uint32_t kTextureSize        = 16;
static const uint32_t kTextureMipLevels   = 2;
static const uint32_t kTextureArrayLayers = 2;

// The storage image and the counters the dispatches write. There is one counter for each texel of mip level 0,
// which is one for each invocation of the compute shader's only work group.
static const uint32_t     kStorageImageSize      = 16;
static const uint32_t     kStorageImageMipLevels = 2;
static const uint32_t     kCounterCount          = kStorageImageSize * kStorageImageSize;
static const VkDeviceSize kCountersSize          = kCounterCount * sizeof(uint32_t);
static const uint32_t     kDispatchesPerFrame    = 4;

// Two quads that cover the left and the right half of the render target, at different depths
static const float kVertices[] = {
    -1.0f, -1.0f, 0.25f, 0.0f, -1.0f, 0.25f, -1.0f, 1.0f, 0.25f, 0.0f, 1.0f, 0.25f,
    0.0f,  -1.0f, 0.75f, 1.0f, -1.0f, 0.75f, 0.0f,  1.0f, 0.75f, 1.0f, 1.0f, 0.75f,
};
static const uint32_t kVertexStride = 3 * sizeof(float);

static const uint16_t kIndices[]        = { 0, 1, 2, 2, 1, 3, 4, 5, 6, 6, 5, 7 };
static const uint32_t kQuadIndexCount   = 6;
static const uint32_t kRightQuadIndices = 6;

// One float for each vertex. Vertex binding 1 is bound to it and no vertex attribute reads it.
static const float kUnusedVertices[] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f };

// SPIR-V of the three shaders, compiled with glslangValidator -V -g0 --target-env vulkan1.0
//
// vertex:
//   #version 450
//   layout(location = 0) in vec3 position;
//   void main()
//   {
//       gl_Position = vec4(position, 1.0);
//   }
static const uint32_t kVertexShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000001b, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0007000f, 0x00000000,
    0x00000004, 0x6e69616d, 0x00000000, 0x0000000d, 0x00000012, 0x00030047, 0x0000000b, 0x00000002, 0x00050048,
    0x0000000b, 0x00000000, 0x0000000b, 0x00000000, 0x00050048, 0x0000000b, 0x00000001, 0x0000000b, 0x00000001,
    0x00050048, 0x0000000b, 0x00000002, 0x0000000b, 0x00000003, 0x00050048, 0x0000000b, 0x00000003, 0x0000000b,
    0x00000004, 0x00040047, 0x00000012, 0x0000001e, 0x00000000, 0x00020013, 0x00000002, 0x00030021, 0x00000003,
    0x00000002, 0x00030016, 0x00000006, 0x00000020, 0x00040017, 0x00000007, 0x00000006, 0x00000004, 0x00040015,
    0x00000008, 0x00000020, 0x00000000, 0x0004002b, 0x00000008, 0x00000009, 0x00000001, 0x0004001c, 0x0000000a,
    0x00000006, 0x00000009, 0x0006001e, 0x0000000b, 0x00000007, 0x00000006, 0x0000000a, 0x0000000a, 0x00040020,
    0x0000000c, 0x00000003, 0x0000000b, 0x0004003b, 0x0000000c, 0x0000000d, 0x00000003, 0x00040015, 0x0000000e,
    0x00000020, 0x00000001, 0x0004002b, 0x0000000e, 0x0000000f, 0x00000000, 0x00040017, 0x00000010, 0x00000006,
    0x00000003, 0x00040020, 0x00000011, 0x00000001, 0x00000010, 0x0004003b, 0x00000011, 0x00000012, 0x00000001,
    0x0004002b, 0x00000006, 0x00000014, 0x3f800000, 0x00040020, 0x00000019, 0x00000003, 0x00000007, 0x00050036,
    0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0004003d, 0x00000010, 0x00000013,
    0x00000012, 0x00050051, 0x00000006, 0x00000015, 0x00000013, 0x00000000, 0x00050051, 0x00000006, 0x00000016,
    0x00000013, 0x00000001, 0x00050051, 0x00000006, 0x00000017, 0x00000013, 0x00000002, 0x00070050, 0x00000007,
    0x00000018, 0x00000015, 0x00000016, 0x00000017, 0x00000014, 0x00050041, 0x00000019, 0x0000001a, 0x0000000d,
    0x0000000f, 0x0003003e, 0x0000001a, 0x00000018, 0x000100fd, 0x00010038,
};

// fragment:
//   #version 450
//   layout(set = 0, binding = 0) uniform Tint { vec4 tint; } ubo;
//   layout(set = 0, binding = 1) uniform sampler2DArray tex;
//   layout(location = 0) out vec4 out_color0;
//   layout(location = 1) out vec4 out_color1;
//   void main()
//   {
//       out_color0 = texelFetch(tex, ivec3(0, 0, 0), 0) * ubo.tint;
//       out_color1 = ubo.tint;
//   }
static const uint32_t kFragmentShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000001f, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0007000f, 0x00000004,
    0x00000004, 0x6e69616d, 0x00000000, 0x00000009, 0x0000001c, 0x00030010, 0x00000004, 0x00000007, 0x00040047,
    0x00000009, 0x0000001e, 0x00000000, 0x00040047, 0x0000000d, 0x00000021, 0x00000001, 0x00040047, 0x0000000d,
    0x00000022, 0x00000000, 0x00030047, 0x00000015, 0x00000002, 0x00050048, 0x00000015, 0x00000000, 0x00000023,
    0x00000000, 0x00040047, 0x00000017, 0x00000021, 0x00000000, 0x00040047, 0x00000017, 0x00000022, 0x00000000,
    0x00040047, 0x0000001c, 0x0000001e, 0x00000001, 0x00020013, 0x00000002, 0x00030021, 0x00000003, 0x00000002,
    0x00030016, 0x00000006, 0x00000020, 0x00040017, 0x00000007, 0x00000006, 0x00000004, 0x00040020, 0x00000008,
    0x00000003, 0x00000007, 0x0004003b, 0x00000008, 0x00000009, 0x00000003, 0x00090019, 0x0000000a, 0x00000006,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x0003001b, 0x0000000b, 0x0000000a,
    0x00040020, 0x0000000c, 0x00000000, 0x0000000b, 0x0004003b, 0x0000000c, 0x0000000d, 0x00000000, 0x00040015,
    0x0000000f, 0x00000020, 0x00000001, 0x00040017, 0x00000010, 0x0000000f, 0x00000003, 0x0004002b, 0x0000000f,
    0x00000011, 0x00000000, 0x0006002c, 0x00000010, 0x00000012, 0x00000011, 0x00000011, 0x00000011, 0x0003001e,
    0x00000015, 0x00000007, 0x00040020, 0x00000016, 0x00000002, 0x00000015, 0x0004003b, 0x00000016, 0x00000017,
    0x00000002, 0x00040020, 0x00000018, 0x00000002, 0x00000007, 0x0004003b, 0x00000008, 0x0000001c, 0x00000003,
    0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0004003d, 0x0000000b,
    0x0000000e, 0x0000000d, 0x00040064, 0x0000000a, 0x00000013, 0x0000000e, 0x0007005f, 0x00000007, 0x00000014,
    0x00000013, 0x00000012, 0x00000002, 0x00000011, 0x00050041, 0x00000018, 0x00000019, 0x00000017, 0x00000011,
    0x0004003d, 0x00000007, 0x0000001a, 0x00000019, 0x00050085, 0x00000007, 0x0000001b, 0x00000014, 0x0000001a,
    0x0003003e, 0x00000009, 0x0000001b, 0x00050041, 0x00000018, 0x0000001d, 0x00000017, 0x00000011, 0x0004003d,
    0x00000007, 0x0000001e, 0x0000001d, 0x0003003e, 0x0000001c, 0x0000001e, 0x000100fd, 0x00010038,
};

// compute:
//   #version 450
//   layout(local_size_x = 16, local_size_y = 16, local_size_z = 1) in;
//   layout(set = 0, binding = 0, rgba8) uniform writeonly image2D image;
//   layout(set = 0, binding = 1) buffer Counters { uint values[]; } counters;
//   void main()
//   {
//       ivec2 texel = ivec2(gl_GlobalInvocationID.xy);
//       uint index = uint(texel.y * 16 + texel.x);
//       counters.values[index] += 1u;
//       imageStore(image, texel, vec4(float(counters.values[index] * 16u), float(texel.x * 16),
//                                     float(texel.y * 16), 128.0) / 255.0);
//   }
static const uint32_t kComputeShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x00000045, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0006000f, 0x00000005,
    0x00000004, 0x6e69616d, 0x00000000, 0x0000000d, 0x00060010, 0x00000004, 0x00000011, 0x00000010, 0x00000010,
    0x00000001, 0x00040047, 0x0000000d, 0x0000000b, 0x0000001c, 0x00040047, 0x0000001f, 0x00000006, 0x00000004,
    0x00030047, 0x00000020, 0x00000003, 0x00050048, 0x00000020, 0x00000000, 0x00000023, 0x00000000, 0x00040047,
    0x00000022, 0x00000021, 0x00000001, 0x00040047, 0x00000022, 0x00000022, 0x00000000, 0x00030047, 0x0000002d,
    0x00000019, 0x00040047, 0x0000002d, 0x00000021, 0x00000000, 0x00040047, 0x0000002d, 0x00000022, 0x00000000,
    0x00040047, 0x00000044, 0x0000000b, 0x00000019, 0x00020013, 0x00000002, 0x00030021, 0x00000003, 0x00000002,
    0x00040015, 0x00000006, 0x00000020, 0x00000001, 0x00040017, 0x00000007, 0x00000006, 0x00000002, 0x00040020,
    0x00000008, 0x00000007, 0x00000007, 0x00040015, 0x0000000a, 0x00000020, 0x00000000, 0x00040017, 0x0000000b,
    0x0000000a, 0x00000003, 0x00040020, 0x0000000c, 0x00000001, 0x0000000b, 0x0004003b, 0x0000000c, 0x0000000d,
    0x00000001, 0x00040017, 0x0000000e, 0x0000000a, 0x00000002, 0x00040020, 0x00000012, 0x00000007, 0x0000000a,
    0x0004002b, 0x0000000a, 0x00000014, 0x00000001, 0x00040020, 0x00000015, 0x00000007, 0x00000006, 0x0004002b,
    0x00000006, 0x00000018, 0x00000010, 0x0004002b, 0x0000000a, 0x0000001a, 0x00000000, 0x0003001d, 0x0000001f,
    0x0000000a, 0x0003001e, 0x00000020, 0x0000001f, 0x00040020, 0x00000021, 0x00000002, 0x00000020, 0x0004003b,
    0x00000021, 0x00000022, 0x00000002, 0x0004002b, 0x00000006, 0x00000023, 0x00000000, 0x00040020, 0x00000025,
    0x00000002, 0x0000000a, 0x00030016, 0x0000002a, 0x00000020, 0x00090019, 0x0000002b, 0x0000002a, 0x00000001,
    0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000004, 0x00040020, 0x0000002c, 0x00000000, 0x0000002b,
    0x0004003b, 0x0000002c, 0x0000002d, 0x00000000, 0x0004002b, 0x0000000a, 0x00000033, 0x00000010, 0x0004002b,
    0x0000002a, 0x0000003e, 0x43000000, 0x00040017, 0x0000003f, 0x0000002a, 0x00000004, 0x0004002b, 0x0000002a,
    0x00000041, 0x437f0000, 0x0006002c, 0x0000000b, 0x00000044, 0x00000033, 0x00000033, 0x00000014, 0x00050036,
    0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0004003b, 0x00000008, 0x00000009,
    0x00000007, 0x0004003b, 0x00000012, 0x00000013, 0x00000007, 0x0004003d, 0x0000000b, 0x0000000f, 0x0000000d,
    0x0007004f, 0x0000000e, 0x00000010, 0x0000000f, 0x0000000f, 0x00000000, 0x00000001, 0x0004007c, 0x00000007,
    0x00000011, 0x00000010, 0x0003003e, 0x00000009, 0x00000011, 0x00050041, 0x00000015, 0x00000016, 0x00000009,
    0x00000014, 0x0004003d, 0x00000006, 0x00000017, 0x00000016, 0x00050084, 0x00000006, 0x00000019, 0x00000017,
    0x00000018, 0x00050041, 0x00000015, 0x0000001b, 0x00000009, 0x0000001a, 0x0004003d, 0x00000006, 0x0000001c,
    0x0000001b, 0x00050080, 0x00000006, 0x0000001d, 0x00000019, 0x0000001c, 0x0004007c, 0x0000000a, 0x0000001e,
    0x0000001d, 0x0003003e, 0x00000013, 0x0000001e, 0x0004003d, 0x0000000a, 0x00000024, 0x00000013, 0x00060041,
    0x00000025, 0x00000026, 0x00000022, 0x00000023, 0x00000024, 0x0004003d, 0x0000000a, 0x00000027, 0x00000026,
    0x00050080, 0x0000000a, 0x00000028, 0x00000027, 0x00000014, 0x00060041, 0x00000025, 0x00000029, 0x00000022,
    0x00000023, 0x00000024, 0x0003003e, 0x00000029, 0x00000028, 0x0004003d, 0x0000002b, 0x0000002e, 0x0000002d,
    0x0004003d, 0x00000007, 0x0000002f, 0x00000009, 0x0004003d, 0x0000000a, 0x00000030, 0x00000013, 0x00060041,
    0x00000025, 0x00000031, 0x00000022, 0x00000023, 0x00000030, 0x0004003d, 0x0000000a, 0x00000032, 0x00000031,
    0x00050084, 0x0000000a, 0x00000034, 0x00000032, 0x00000033, 0x00040070, 0x0000002a, 0x00000035, 0x00000034,
    0x00050041, 0x00000015, 0x00000036, 0x00000009, 0x0000001a, 0x0004003d, 0x00000006, 0x00000037, 0x00000036,
    0x00050084, 0x00000006, 0x00000038, 0x00000037, 0x00000018, 0x0004006f, 0x0000002a, 0x00000039, 0x00000038,
    0x00050041, 0x00000015, 0x0000003a, 0x00000009, 0x00000014, 0x0004003d, 0x00000006, 0x0000003b, 0x0000003a,
    0x00050084, 0x00000006, 0x0000003c, 0x0000003b, 0x00000018, 0x0004006f, 0x0000002a, 0x0000003d, 0x0000003c,
    0x00070050, 0x0000003f, 0x00000040, 0x00000035, 0x00000039, 0x0000003d, 0x0000003e, 0x00070050, 0x0000003f,
    0x00000042, 0x00000041, 0x00000041, 0x00000041, 0x00000041, 0x00050088, 0x0000003f, 0x00000043, 0x00000040,
    0x00000042, 0x00040063, 0x0000002e, 0x0000002f, 0x00000043, 0x000100fd, 0x00010038,
};

// The side of a mip level of the texture, and the size and offset of one of its array layers in the staging buffer
static uint32_t texture_mip_size(uint32_t mip_level)
{
    return kTextureSize >> mip_level;
}

static VkDeviceSize texture_layer_size(uint32_t mip_level)
{
    return static_cast<VkDeviceSize>(texture_mip_size(mip_level)) * texture_mip_size(mip_level) * kTexelSize;
}

static VkDeviceSize texture_layer_offset(uint32_t mip_level, uint32_t array_layer)
{
    VkDeviceSize offset = 0;
    for (uint32_t mip = 0; mip < mip_level; ++mip)
    {
        offset += kTextureArrayLayers * texture_layer_size(mip);
    }
    return offset + array_layer * texture_layer_size(mip_level);
}

static VkDeviceSize staging_size()
{
    return texture_layer_offset(kTextureMipLevels, 0);
}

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

void App::create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer)
{
    VkBufferCreateInfo buffer_info = {};
    buffer_info.sType              = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_info.size               = size;
    buffer_info.usage              = usage;
    buffer_info.sharingMode        = VK_SHARING_MODE_EXCLUSIVE;

    auto result = init.disp.createBuffer(&buffer_info, nullptr, &buffer->buffer);
    VERIFY_VK_RESULT("failed to create buffer", result);

    VkMemoryRequirements requirements;
    init.disp.getBufferMemoryRequirements(buffer->buffer, &requirements);

    // Host coherent memory is always host visible as well
    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = requirements.size;
    allocate_info.memoryTypeIndex =
        find_memory_type(requirements.memoryTypeBits,
                         host_visible ? VK_MEMORY_PROPERTY_HOST_COHERENT_BIT : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

    result = init.disp.allocateMemory(&allocate_info, nullptr, &buffer->memory);
    VERIFY_VK_RESULT("failed to allocate buffer memory", result);

    result = init.disp.bindBufferMemory(buffer->buffer, buffer->memory, 0);
    VERIFY_VK_RESULT("failed to bind buffer memory", result);

    if (host_visible)
    {
        result = init.disp.mapMemory(buffer->memory, 0, VK_WHOLE_SIZE, 0, &buffer->mapped);
        VERIFY_VK_RESULT("failed to map buffer memory", result);
        std::memset(buffer->mapped, 0, static_cast<size_t>(size));
    }
}

void App::destroy_buffer(Buffer* buffer)
{
    // Freeing the memory unmaps it
    init.disp.destroyBuffer(buffer->buffer, nullptr);
    init.disp.freeMemory(buffer->memory, nullptr);
    *buffer = Buffer();
}

void App::create_image(VkFormat              format,
                       uint32_t              extent,
                       uint32_t              mip_levels,
                       uint32_t              array_layers,
                       VkImageUsageFlags     usage,
                       VkImageViewType       view_type,
                       VkImageAspectFlagBits aspect,
                       Image*                image)
{
    VkImageCreateInfo image_info = {};
    image_info.sType             = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_info.imageType         = VK_IMAGE_TYPE_2D;
    image_info.format            = format;
    image_info.extent            = { extent, extent, 1 };
    image_info.mipLevels         = mip_levels;
    image_info.arrayLayers       = array_layers;
    image_info.samples           = VK_SAMPLE_COUNT_1_BIT;
    image_info.tiling            = VK_IMAGE_TILING_OPTIMAL;
    image_info.usage             = usage;
    image_info.sharingMode       = VK_SHARING_MODE_EXCLUSIVE;
    image_info.initialLayout     = VK_IMAGE_LAYOUT_UNDEFINED;

    auto result = init.disp.createImage(&image_info, nullptr, &image->image);
    VERIFY_VK_RESULT("failed to create image", result);

    VkMemoryRequirements requirements;
    init.disp.getImageMemoryRequirements(image->image, &requirements);

    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = requirements.size;
    allocate_info.memoryTypeIndex = find_memory_type(requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

    result = init.disp.allocateMemory(&allocate_info, nullptr, &image->memory);
    VERIFY_VK_RESULT("failed to allocate image memory", result);

    result = init.disp.bindImageMemory(image->image, image->memory, 0);
    VERIFY_VK_RESULT("failed to bind image memory", result);

    // The view covers every mip level and array layer
    VkImageViewCreateInfo view_info = {};
    view_info.sType                 = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view_info.image                 = image->image;
    view_info.viewType              = view_type;
    view_info.format                = format;
    view_info.subresourceRange      = { static_cast<VkImageAspectFlags>(aspect), 0, mip_levels, 0, array_layers };

    result = init.disp.createImageView(&view_info, nullptr, &image->view);
    VERIFY_VK_RESULT("failed to create image view", result);
}

void App::destroy_image(Image* image)
{
    init.disp.destroyImageView(image->view, nullptr);
    init.disp.destroyImage(image->image, nullptr);
    init.disp.freeMemory(image->memory, nullptr);
    *image = Image();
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

void App::begin_primary(VkCommandBuffer command_buffer)
{
    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    auto result = init.disp.beginCommandBuffer(command_buffer, &begin_info);
    VERIFY_VK_RESULT("failed to begin command buffer", result);
}

void App::begin_secondary(VkCommandBuffer command_buffer, bool inside_render_pass)
{
    VkCommandBufferInheritanceInfo inheritance_info = {};
    inheritance_info.sType                          = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;

    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.pInheritanceInfo         = &inheritance_info;

    if (inside_render_pass)
    {
        inheritance_info.renderPass  = render_pass_;
        inheritance_info.subpass     = 0;
        inheritance_info.framebuffer = framebuffer_;
        begin_info.flags             = VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT;
    }

    auto result = init.disp.beginCommandBuffer(command_buffer, &begin_info);
    VERIFY_VK_RESULT("failed to begin secondary command buffer", result);
}

void App::end(VkCommandBuffer command_buffer)
{
    auto result = init.disp.endCommandBuffer(command_buffer);
    VERIFY_VK_RESULT("failed to end command buffer", result);
}

void App::submit_and_wait(VkCommandBuffer command_buffer)
{
    VkSubmitInfo submit_info       = {};
    submit_info.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers    = &command_buffer;

    auto result = init.disp.resetFences(1, &fence_);
    VERIFY_VK_RESULT("failed to reset fence", result);

    result = init.disp.queueSubmit(queue_, 1, &submit_info, fence_);
    VERIFY_VK_RESULT("failed to submit queue", result);

    result = init.disp.waitForFences(1, &fence_, VK_TRUE, UINT64_MAX);
    VERIFY_VK_RESULT("failed to wait for the submission", result);
}

void App::create_transfer_resources()
{
    create_buffer(staging_size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, &staging_);
    create_buffer(
        staging_size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, true, &staging_copy_);

    // Every texel of a mip level and array layer is the same, and says which mip level and array layer it is in
    uint8_t* texels = static_cast<uint8_t*>(staging_.mapped);
    for (uint32_t mip_level = 0; mip_level < kTextureMipLevels; ++mip_level)
    {
        for (uint32_t array_layer = 0; array_layer < kTextureArrayLayers; ++array_layer)
        {
            uint8_t*           layer       = texels + texture_layer_offset(mip_level, array_layer);
            const VkDeviceSize texel_count = texture_layer_size(mip_level) / kTexelSize;
            for (VkDeviceSize texel = 0; texel < texel_count; ++texel)
            {
                layer[texel * kTexelSize + 0] = static_cast<uint8_t>(64 * (mip_level + 1));
                layer[texel * kTexelSize + 1] = static_cast<uint8_t>(64 * (array_layer + 1));
                layer[texel * kTexelSize + 2] = 32;
                layer[texel * kTexelSize + 3] = 128;
            }
        }
    }

    // Transfer source for the copy to the texture copy, and for the readback that dumping an image needs
    create_image(kColorFormat,
                 kTextureSize,
                 kTextureMipLevels,
                 kTextureArrayLayers,
                 VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                 VK_IMAGE_VIEW_TYPE_2D_ARRAY,
                 VK_IMAGE_ASPECT_COLOR_BIT,
                 &texture_);

    // Nothing samples the copy. An image view needs one usage besides the transfer ones.
    create_image(kColorFormat,
                 kTextureSize,
                 1,
                 kTextureArrayLayers,
                 VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                 VK_IMAGE_VIEW_TYPE_2D_ARRAY,
                 VK_IMAGE_ASPECT_COLOR_BIT,
                 &texture_copy_);
}

void App::create_dispatch_resources()
{
    create_image(kColorFormat,
                 kStorageImageSize,
                 kStorageImageMipLevels,
                 1,
                 VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                 VK_IMAGE_VIEW_TYPE_2D,
                 VK_IMAGE_ASPECT_COLOR_BIT,
                 &storage_image_);

    // The counters start at zero and only the dispatches write them
    create_buffer(
        kCountersSize, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, &counters_);
    create_buffer(
        kCountersSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, true, &counters_copy_);
}

void App::create_draw_resources()
{
    // Every buffer is also a transfer source, for the readback that dumping it needs
    const float tint[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    create_buffer(
        sizeof(tint), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, &uniform_buffer_);
    std::memcpy(uniform_buffer_.mapped, tint, sizeof(tint));

    create_buffer(
        sizeof(kVertices), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, &vertices_);
    std::memcpy(vertices_.mapped, kVertices, sizeof(kVertices));

    create_buffer(sizeof(kUnusedVertices),
                  VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                  true,
                  &unused_vertices_);
    std::memcpy(unused_vertices_.mapped, kUnusedVertices, sizeof(kUnusedVertices));

    create_buffer(
        sizeof(kIndices), VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, &indices_);
    std::memcpy(indices_.mapped, kIndices, sizeof(kIndices));

    for (Image& color_attachment : color_attachments_)
    {
        create_image(kColorFormat,
                     kAttachmentSize,
                     1,
                     1,
                     VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                     VK_IMAGE_VIEW_TYPE_2D,
                     VK_IMAGE_ASPECT_COLOR_BIT,
                     &color_attachment);
    }

    create_image(kDepthFormat,
                 kAttachmentSize,
                 1,
                 1,
                 VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                 VK_IMAGE_VIEW_TYPE_2D,
                 VK_IMAGE_ASPECT_DEPTH_BIT,
                 &depth_attachment_);

    // The fragment shader fetches a texel. It does not filter.
    VkSamplerCreateInfo sampler_info = {};
    sampler_info.sType               = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sampler_info.magFilter           = VK_FILTER_NEAREST;
    sampler_info.minFilter           = VK_FILTER_NEAREST;
    sampler_info.mipmapMode          = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    sampler_info.addressModeU        = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sampler_info.addressModeV        = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sampler_info.addressModeW        = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sampler_info.maxLod              = static_cast<float>(kTextureMipLevels);

    auto result = init.disp.createSampler(&sampler_info, nullptr, &sampler_);
    VERIFY_VK_RESULT("failed to create sampler", result);

    // Every instance of the render pass clears its attachments
    VkAttachmentDescription attachments[kColorAttachmentCount + 1] = {};
    VkAttachmentReference   color_references[kColorAttachmentCount];
    for (uint32_t i = 0; i < kColorAttachmentCount; ++i)
    {
        attachments[i].format         = kColorFormat;
        attachments[i].samples        = VK_SAMPLE_COUNT_1_BIT;
        attachments[i].loadOp         = VK_ATTACHMENT_LOAD_OP_CLEAR;
        attachments[i].storeOp        = VK_ATTACHMENT_STORE_OP_STORE;
        attachments[i].stencilLoadOp  = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        attachments[i].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachments[i].initialLayout  = VK_IMAGE_LAYOUT_UNDEFINED;
        attachments[i].finalLayout    = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        color_references[i] = { i, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    }

    VkAttachmentDescription& depth = attachments[kColorAttachmentCount];
    depth.format                   = kDepthFormat;
    depth.samples                  = VK_SAMPLE_COUNT_1_BIT;
    depth.loadOp                   = VK_ATTACHMENT_LOAD_OP_CLEAR;
    depth.storeOp                  = VK_ATTACHMENT_STORE_OP_STORE;
    depth.stencilLoadOp            = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    depth.stencilStoreOp           = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    depth.initialLayout            = VK_IMAGE_LAYOUT_UNDEFINED;
    depth.finalLayout              = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    const VkAttachmentReference depth_reference = { kColorAttachmentCount,
                                                    VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL };

    VkSubpassDescription subpass    = {};
    subpass.pipelineBindPoint       = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount    = kColorAttachmentCount;
    subpass.pColorAttachments       = color_references;
    subpass.pDepthStencilAttachment = &depth_reference;

    VkRenderPassCreateInfo render_pass_info = {};
    render_pass_info.sType                  = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    render_pass_info.attachmentCount        = kColorAttachmentCount + 1;
    render_pass_info.pAttachments           = attachments;
    render_pass_info.subpassCount           = 1;
    render_pass_info.pSubpasses             = &subpass;

    result = init.disp.createRenderPass(&render_pass_info, nullptr, &render_pass_);
    VERIFY_VK_RESULT("failed to create render pass", result);

    VkImageView views[kColorAttachmentCount + 1];
    for (uint32_t i = 0; i < kColorAttachmentCount; ++i)
    {
        views[i] = color_attachments_[i].view;
    }
    views[kColorAttachmentCount] = depth_attachment_.view;

    VkFramebufferCreateInfo framebuffer_info = {};
    framebuffer_info.sType                   = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebuffer_info.renderPass              = render_pass_;
    framebuffer_info.attachmentCount         = kColorAttachmentCount + 1;
    framebuffer_info.pAttachments            = views;
    framebuffer_info.width                   = kAttachmentSize;
    framebuffer_info.height                  = kAttachmentSize;
    framebuffer_info.layers                  = 1;

    result = init.disp.createFramebuffer(&framebuffer_info, nullptr, &framebuffer_);
    VERIFY_VK_RESULT("failed to create framebuffer", result);
}

void App::create_descriptor_sets()
{
    // The dispatches: the storage image and the counters
    VkDescriptorSetLayoutBinding compute_bindings[2] = {};
    compute_bindings[0].binding                      = 0;
    compute_bindings[0].descriptorType               = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
    compute_bindings[0].descriptorCount              = 1;
    compute_bindings[0].stageFlags                   = VK_SHADER_STAGE_COMPUTE_BIT;
    compute_bindings[1].binding                      = 1;
    compute_bindings[1].descriptorType               = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    compute_bindings[1].descriptorCount              = 1;
    compute_bindings[1].stageFlags                   = VK_SHADER_STAGE_COMPUTE_BIT;

    // The draws: the uniform buffer and the texture
    VkDescriptorSetLayoutBinding graphics_bindings[2] = {};
    graphics_bindings[0].binding                      = 0;
    graphics_bindings[0].descriptorType               = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    graphics_bindings[0].descriptorCount              = 1;
    graphics_bindings[0].stageFlags                   = VK_SHADER_STAGE_FRAGMENT_BIT;
    graphics_bindings[1].binding                      = 1;
    graphics_bindings[1].descriptorType               = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    graphics_bindings[1].descriptorCount              = 1;
    graphics_bindings[1].stageFlags                   = VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutCreateInfo layout_info = {};
    layout_info.sType                           = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout_info.bindingCount                    = 2;

    layout_info.pBindings = compute_bindings;
    auto result           = init.disp.createDescriptorSetLayout(&layout_info, nullptr, &compute_set_layout_);
    VERIFY_VK_RESULT("failed to create descriptor set layout", result);

    layout_info.pBindings = graphics_bindings;
    result                = init.disp.createDescriptorSetLayout(&layout_info, nullptr, &graphics_set_layout_);
    VERIFY_VK_RESULT("failed to create descriptor set layout", result);

    const VkDescriptorPoolSize pool_sizes[] = { { VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1 },
                                                { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1 },
                                                { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1 },
                                                { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1 } };

    VkDescriptorPoolCreateInfo pool_info = {};
    pool_info.sType                      = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool_info.maxSets                    = 2;
    pool_info.poolSizeCount              = 4;
    pool_info.pPoolSizes                 = pool_sizes;

    result = init.disp.createDescriptorPool(&pool_info, nullptr, &descriptor_pool_);
    VERIFY_VK_RESULT("failed to create descriptor pool", result);

    VkDescriptorSetAllocateInfo set_info = {};
    set_info.sType                       = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    set_info.descriptorPool              = descriptor_pool_;
    set_info.descriptorSetCount          = 1;

    set_info.pSetLayouts = &compute_set_layout_;
    result               = init.disp.allocateDescriptorSets(&set_info, &compute_set_);
    VERIFY_VK_RESULT("failed to allocate descriptor set", result);

    set_info.pSetLayouts = &graphics_set_layout_;
    result               = init.disp.allocateDescriptorSets(&set_info, &graphics_set_);
    VERIFY_VK_RESULT("failed to allocate descriptor set", result);

    const VkDescriptorImageInfo  storage_image   = { VK_NULL_HANDLE, storage_image_.view, VK_IMAGE_LAYOUT_GENERAL };
    const VkDescriptorBufferInfo counters_buffer = { counters_.buffer, 0, kCountersSize };
    const VkDescriptorBufferInfo uniform_buffer  = { uniform_buffer_.buffer, 0, VK_WHOLE_SIZE };
    const VkDescriptorImageInfo  texture = { sampler_, texture_.view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };

    VkWriteDescriptorSet writes[4] = {};
    for (VkWriteDescriptorSet& write : writes)
    {
        write.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.descriptorCount = 1;
    }

    writes[0].dstSet         = compute_set_;
    writes[0].dstBinding     = 0;
    writes[0].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
    writes[0].pImageInfo     = &storage_image;

    writes[1].dstSet         = compute_set_;
    writes[1].dstBinding     = 1;
    writes[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    writes[1].pBufferInfo    = &counters_buffer;

    writes[2].dstSet         = graphics_set_;
    writes[2].dstBinding     = 0;
    writes[2].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    writes[2].pBufferInfo    = &uniform_buffer;

    writes[3].dstSet         = graphics_set_;
    writes[3].dstBinding     = 1;
    writes[3].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    writes[3].pImageInfo     = &texture;

    init.disp.updateDescriptorSets(4, writes, 0, nullptr);
}

void App::create_compute_pipeline()
{
    VkPipelineLayoutCreateInfo layout_info = {};
    layout_info.sType                      = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout_info.setLayoutCount             = 1;
    layout_info.pSetLayouts                = &compute_set_layout_;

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

void App::create_graphics_pipeline()
{
    VkPipelineLayoutCreateInfo layout_info = {};
    layout_info.sType                      = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout_info.setLayoutCount             = 1;
    layout_info.pSetLayouts                = &graphics_set_layout_;

    auto result = init.disp.createPipelineLayout(&layout_info, nullptr, &graphics_layout_);
    VERIFY_VK_RESULT("failed to create graphics pipeline layout", result);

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

    // Two vertex bindings and one attribute. Nothing reads binding 1.
    const VkVertexInputBindingDescription   bindings[] = { { 0, kVertexStride, VK_VERTEX_INPUT_RATE_VERTEX },
                                                           { 1, sizeof(float), VK_VERTEX_INPUT_RATE_VERTEX } };
    const VkVertexInputAttributeDescription attribute  = { 0, 0, VK_FORMAT_R32G32B32_SFLOAT, 0 };

    VkPipelineVertexInputStateCreateInfo vertex_input = {};
    vertex_input.sType                                = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertex_input.vertexBindingDescriptionCount        = 2;
    vertex_input.pVertexBindingDescriptions           = bindings;
    vertex_input.vertexAttributeDescriptionCount      = 1;
    vertex_input.pVertexAttributeDescriptions         = &attribute;

    VkPipelineInputAssemblyStateCreateInfo input_assembly = {};
    input_assembly.sType                                  = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    input_assembly.topology                               = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    const VkViewport viewport = { 0.0f, 0.0f, static_cast<float>(kAttachmentSize), static_cast<float>(kAttachmentSize),
                                  0.0f, 1.0f };
    const VkRect2D   scissor  = { { 0, 0 }, { kAttachmentSize, kAttachmentSize } };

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

    // Every draw writes its depth, whatever the attachment holds
    VkPipelineDepthStencilStateCreateInfo depth_stencil = {};
    depth_stencil.sType                                 = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depth_stencil.depthTestEnable                       = VK_TRUE;
    depth_stencil.depthWriteEnable                      = VK_TRUE;
    depth_stencil.depthCompareOp                        = VK_COMPARE_OP_ALWAYS;

    // No blending: a draw replaces what the colour attachments hold, alpha included
    VkPipelineColorBlendAttachmentState blend_attachments[kColorAttachmentCount] = {};
    for (VkPipelineColorBlendAttachmentState& blend_attachment : blend_attachments)
    {
        blend_attachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    }

    VkPipelineColorBlendStateCreateInfo blend = {};
    blend.sType                               = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    blend.attachmentCount                     = kColorAttachmentCount;
    blend.pAttachments                        = blend_attachments;

    VkGraphicsPipelineCreateInfo pipeline_info = {};
    pipeline_info.sType                        = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipeline_info.stageCount                   = 2;
    pipeline_info.pStages                      = stages;
    pipeline_info.pVertexInputState            = &vertex_input;
    pipeline_info.pInputAssemblyState          = &input_assembly;
    pipeline_info.pViewportState               = &viewport_state;
    pipeline_info.pRasterizationState          = &rasterization;
    pipeline_info.pMultisampleState            = &multisample;
    pipeline_info.pDepthStencilState           = &depth_stencil;
    pipeline_info.pColorBlendState             = &blend;
    pipeline_info.layout                       = graphics_layout_;
    pipeline_info.renderPass                   = render_pass_;

    result = init.disp.createGraphicsPipelines(VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &graphics_pipeline_);
    VERIFY_VK_RESULT("failed to create graphics pipeline", result);

    init.disp.destroyShaderModule(fragment_shader, nullptr);
    init.disp.destroyShaderModule(vertex_shader, nullptr);
}

void App::image_barrier(VkCommandBuffer      command_buffer,
                        const Image&         image,
                        VkImageLayout        old_layout,
                        VkImageLayout        new_layout,
                        VkAccessFlags        src_access,
                        VkAccessFlags        dst_access,
                        VkPipelineStageFlags src_stage,
                        VkPipelineStageFlags dst_stage)
{
    // The whole image changes layout
    VkImageMemoryBarrier barrier = {};
    barrier.sType                = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.srcAccessMask        = src_access;
    barrier.dstAccessMask        = dst_access;
    barrier.oldLayout            = old_layout;
    barrier.newLayout            = new_layout;
    barrier.srcQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    barrier.image                = image.image;
    barrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS };

    init.disp.cmdPipelineBarrier(command_buffer, src_stage, dst_stage, 0, 0, nullptr, 0, nullptr, 1, &barrier);
}

void App::initialize_storage_image()
{
    // Only mip level 0 is written by the dispatches. Both mip levels start from a known value, in the layout the
    // dispatches need.
    VkCommandBuffer command_buffer = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(command_buffer);

    image_barrier(command_buffer,
                  storage_image_,
                  VK_IMAGE_LAYOUT_UNDEFINED,
                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                  VK_ACCESS_NONE,
                  VK_ACCESS_TRANSFER_WRITE_BIT,
                  VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT);

    const VkClearColorValue       color       = { { 0.0f, 0.0f, 0.0f, 128.0f / 255.0f } };
    const VkImageSubresourceRange whole_image = { VK_IMAGE_ASPECT_COLOR_BIT, 0, kStorageImageMipLevels, 0, 1 };
    init.disp.cmdClearColorImage(
        command_buffer, storage_image_.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &color, 1, &whole_image);

    image_barrier(command_buffer,
                  storage_image_,
                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                  VK_IMAGE_LAYOUT_GENERAL,
                  VK_ACCESS_TRANSFER_WRITE_BIT,
                  VK_ACCESS_SHADER_WRITE_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT,
                  VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT);

    end(command_buffer);
    submit_and_wait(command_buffer);

    init.disp.freeCommandBuffers(command_pool_, 1, &command_buffer);
}

void App::dispatch_barrier(VkCommandBuffer command_buffer)
{
    // What the previous dispatch wrote to the counters and to the storage image has to be visible to the next one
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
}

void App::bind_compute_state(VkCommandBuffer command_buffer)
{
    init.disp.cmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_COMPUTE, compute_pipeline_);
    init.disp.cmdBindDescriptorSets(
        command_buffer, VK_PIPELINE_BIND_POINT_COMPUTE, compute_layout_, 0, 1, &compute_set_, 0, nullptr);
}

void App::bind_graphics_state(VkCommandBuffer command_buffer)
{
    init.disp.cmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, graphics_pipeline_);
    init.disp.cmdBindDescriptorSets(
        command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, graphics_layout_, 0, 1, &graphics_set_, 0, nullptr);

    const VkBuffer     vertex_buffers[] = { vertices_.buffer, unused_vertices_.buffer };
    const VkDeviceSize offsets[]        = { 0, 0 };
    init.disp.cmdBindVertexBuffers(command_buffer, 0, 2, vertex_buffers, offsets);
    init.disp.cmdBindIndexBuffer(command_buffer, indices_.buffer, 0, VK_INDEX_TYPE_UINT16);
}

void App::begin_render_pass(VkCommandBuffer command_buffer, VkSubpassContents contents)
{
    VkClearValue clear_values[kColorAttachmentCount + 1]   = {};
    clear_values[0].color                                  = { { 0.0f, 0.0f, 0.0f, 0.0f } };
    clear_values[1].color                                  = { { 0.0f, 0.0f, 0.0f, 1.0f } };
    clear_values[kColorAttachmentCount].depthStencil.depth = 1.0f;

    VkRenderPassBeginInfo render_pass_info = {};
    render_pass_info.sType                 = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    render_pass_info.renderPass            = render_pass_;
    render_pass_info.framebuffer           = framebuffer_;
    render_pass_info.renderArea            = { { 0, 0 }, { kAttachmentSize, kAttachmentSize } };
    render_pass_info.clearValueCount       = kColorAttachmentCount + 1;
    render_pass_info.pClearValues          = clear_values;

    init.disp.cmdBeginRenderPass(command_buffer, &render_pass_info, contents);
}

void App::record_work_secondary()
{
    // W: executed outside of any render pass, right after the dispatches of the primary
    work_secondary_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_SECONDARY);
    begin_secondary(work_secondary_, false);

    dispatch_barrier(work_secondary_);
    bind_compute_state(work_secondary_);
    init.disp.cmdDispatch(work_secondary_, 1, 1, 1);

    // The copy reads what the dispatch wrote
    VkMemoryBarrier barrier = {};
    barrier.sType           = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    barrier.srcAccessMask   = VK_ACCESS_SHADER_WRITE_BIT;
    barrier.dstAccessMask   = VK_ACCESS_TRANSFER_READ_BIT;
    init.disp.cmdPipelineBarrier(work_secondary_,
                                 VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 1,
                                 &barrier,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr);

    const VkBufferCopy region = { 0, 0, kCountersSize };
    init.disp.cmdCopyBuffer(work_secondary_, counters_.buffer, counters_copy_.buffer, 1, &region);

    end(work_secondary_);
}

void App::record_render_secondary()
{
    // R: executed inside the second render pass instance of the primary. A secondary inherits no state.
    render_secondary_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_SECONDARY);
    begin_secondary(render_secondary_, true);

    bind_graphics_state(render_secondary_);
    init.disp.cmdDrawIndexed(render_secondary_, kQuadIndexCount, 1, 0, 0, 0);

    end(render_secondary_);
}

void App::record_primary()
{
    primary_ = allocate_command_buffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    begin_primary(primary_);

    // The transfer commands. What the texture and its copy held in the previous frame is not needed.
    image_barrier(primary_,
                  texture_,
                  VK_IMAGE_LAYOUT_UNDEFINED,
                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                  VK_ACCESS_NONE,
                  VK_ACCESS_TRANSFER_WRITE_BIT,
                  VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT);
    image_barrier(primary_,
                  texture_copy_,
                  VK_IMAGE_LAYOUT_UNDEFINED,
                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                  VK_ACCESS_NONE,
                  VK_ACCESS_TRANSFER_WRITE_BIT,
                  VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT);

    // One region for each mip level and array layer of the texture
    VkBufferImageCopy texture_regions[kTextureMipLevels * kTextureArrayLayers] = {};
    for (uint32_t mip_level = 0; mip_level < kTextureMipLevels; ++mip_level)
    {
        for (uint32_t array_layer = 0; array_layer < kTextureArrayLayers; ++array_layer)
        {
            VkBufferImageCopy& region = texture_regions[mip_level * kTextureArrayLayers + array_layer];
            region.bufferOffset       = texture_layer_offset(mip_level, array_layer);
            region.imageSubresource   = { VK_IMAGE_ASPECT_COLOR_BIT, mip_level, array_layer, 1 };
            region.imageExtent        = { texture_mip_size(mip_level), texture_mip_size(mip_level), 1 };
        }
    }
    init.disp.cmdCopyBufferToImage(primary_,
                                   staging_.buffer,
                                   texture_.image,
                                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                   kTextureMipLevels * kTextureArrayLayers,
                                   texture_regions);

    image_barrier(primary_,
                  texture_,
                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                  VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                  VK_ACCESS_TRANSFER_WRITE_BIT,
                  VK_ACCESS_TRANSFER_READ_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT);

    // Both array layers of mip level 0
    VkImageCopy copy_region    = {};
    copy_region.srcSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, kTextureArrayLayers };
    copy_region.dstSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, kTextureArrayLayers };
    copy_region.extent         = { kTextureSize, kTextureSize, 1 };
    init.disp.cmdCopyImage(primary_,
                           texture_.image,
                           VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           texture_copy_.image,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                           1,
                           &copy_region);

    const VkBufferCopy staging_region = { 0, 0, staging_size() };
    init.disp.cmdCopyBuffer(primary_, staging_.buffer, staging_copy_.buffer, 1, &staging_region);

    // The draws read the texture
    image_barrier(primary_,
                  texture_,
                  VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                  VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                  VK_ACCESS_TRANSFER_READ_BIT,
                  VK_ACCESS_SHADER_READ_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT,
                  VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);

    // The dispatches. The fourth one of the frame is in the work secondary.
    bind_compute_state(primary_);
    init.disp.cmdDispatch(primary_, 1, 1, 1);
    dispatch_barrier(primary_);
    init.disp.cmdDispatch(primary_, 1, 1, 1);
    dispatch_barrier(primary_);
    init.disp.cmdDispatch(primary_, 1, 1, 1);

    // The draws: the left quad, the right quad, the first triangle of the left quad without the index buffer, and
    // the right quad again
    begin_render_pass(primary_, VK_SUBPASS_CONTENTS_INLINE);
    bind_graphics_state(primary_);
    init.disp.cmdDrawIndexed(primary_, kQuadIndexCount, 1, 0, 0, 0);
    init.disp.cmdDrawIndexed(primary_, kQuadIndexCount, 1, kRightQuadIndices, 0, 0);
    init.disp.cmdDraw(primary_, 3, 1, 0, 0);
    init.disp.cmdDrawIndexed(primary_, kQuadIndexCount, 1, kRightQuadIndices, 0, 0);
    init.disp.cmdEndRenderPass(primary_);

    init.disp.cmdExecuteCommands(primary_, 1, &work_secondary_);

    begin_render_pass(primary_, VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS);
    init.disp.cmdExecuteCommands(primary_, 1, &render_secondary_);
    init.disp.cmdEndRenderPass(primary_);

    end(primary_);
}

void App::verify(const int frame_num)
{
    // Every dispatch of every frame so far added one to each counter. The copy was made after the last one.
    const uint32_t  expected      = kDispatchesPerFrame * (static_cast<uint32_t>(frame_num) + 1);
    const uint32_t* counters      = static_cast<const uint32_t*>(counters_.mapped);
    const uint32_t* counters_copy = static_cast<const uint32_t*>(counters_copy_.mapped);

    for (uint32_t i = 0; i < kCounterCount; ++i)
    {
        if ((counters[i] != expected) || (counters_copy[i] != expected))
        {
            char message[256];
            snprintf(message,
                     sizeof(message),
                     "frame %d: counter %u is %u and its copy is %u, expected %u",
                     frame_num,
                     i,
                     counters[i],
                     counters_copy[i],
                     expected);
            throw std::runtime_error(message);
        }
    }

    if (std::memcmp(staging_.mapped, staging_copy_.mapped, static_cast<size_t>(staging_size())) != 0)
    {
        char message[256];
        snprintf(message, sizeof(message), "frame %d: the copy of the staging buffer is different", frame_num);
        throw std::runtime_error(message);
    }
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

    // Every submission is waited for with this fence
    VkFenceCreateInfo fence_info = {};
    fence_info.sType             = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;

    auto result = init.disp.createFence(&fence_info, nullptr, &fence_);
    VERIFY_VK_RESULT("failed to create fence", result);

    create_transfer_resources();
    create_dispatch_resources();
    create_draw_resources();
    create_descriptor_sets();
    create_compute_pipeline();
    create_graphics_pipeline();
    initialize_storage_image();

    // The primary executes the secondaries, so they are recorded first
    record_work_secondary();
    record_render_secondary();
    record_primary();
}

bool App::frame(const int frame_num)
{
    submit_and_wait(primary_);
    verify(frame_num);

    return (static_cast<uint32_t>(frame_num) + 1) < kFrameCount;
}

void App::cleanup()
{
    init.disp.destroyFence(fence_, nullptr);

    // Frees the command buffers as well
    init.disp.destroyCommandPool(command_pool_, nullptr);

    init.disp.destroyPipeline(graphics_pipeline_, nullptr);
    init.disp.destroyPipeline(compute_pipeline_, nullptr);
    init.disp.destroyPipelineLayout(graphics_layout_, nullptr);
    init.disp.destroyPipelineLayout(compute_layout_, nullptr);
    init.disp.destroyDescriptorPool(descriptor_pool_, nullptr);
    init.disp.destroyDescriptorSetLayout(graphics_set_layout_, nullptr);
    init.disp.destroyDescriptorSetLayout(compute_set_layout_, nullptr);

    init.disp.destroyFramebuffer(framebuffer_, nullptr);
    init.disp.destroyRenderPass(render_pass_, nullptr);
    init.disp.destroySampler(sampler_, nullptr);
    destroy_image(&depth_attachment_);
    for (Image& color_attachment : color_attachments_)
    {
        destroy_image(&color_attachment);
    }
    destroy_buffer(&indices_);
    destroy_buffer(&unused_vertices_);
    destroy_buffer(&vertices_);
    destroy_buffer(&uniform_buffer_);

    destroy_buffer(&counters_copy_);
    destroy_buffer(&counters_);
    destroy_image(&storage_image_);

    destroy_image(&texture_copy_);
    destroy_image(&texture_);
    destroy_buffer(&staging_copy_);
    destroy_buffer(&staging_);
}

GFXRECON_END_NAMESPACE(dump_resources_options)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
