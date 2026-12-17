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

#include "dump_resources_push_descriptors_app.h"

#include <cstddef>
#include <cstring>
#include <stdexcept>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_push_descriptors)

static const VkFormat kColorFormat      = VK_FORMAT_R8G8B8A8_UNORM;
static const uint32_t kRenderTargetSize = 64;

// The unit of the colors in the draw scenario
static const float kColorStep = 16.0f / 255.0f;

// One element for each invocation of the compute shader's only work group, and one pixel of an 8x8 image
static const uint32_t     kElementCount     = 64;
static const uint32_t     kStorageImageSize = 8;
static const VkDeviceSize kElementsSize     = kElementCount * sizeof(uint32_t);
static const uint32_t     kOffset           = 32;

static const uint32_t     kRayCount       = 8;
static const VkDeviceSize kRayResultsSize = kRayCount * sizeof(uint32_t);

// What the templates read. The members are not in the order of the bindings on purpose.
struct DrawData
{
    VkDescriptorImageInfo  sampler;
    VkDescriptorImageInfo  image;
    VkDescriptorBufferInfo uniforms[2];
    VkBufferView           texels;
};

struct DispatchData
{
    VkBufferView           texels;
    VkDescriptorBufferInfo output;
    VkDescriptorBufferInfo input;
    VkDescriptorImageInfo  image;
};

struct TraceRaysData
{
    VkDescriptorBufferInfo     output;
    VkAccelerationStructureKHR scene;
};

// SPIR-V of the six shaders, compiled with glslangValidator -V -g0. The ray tracing shaders also need
// --target-env vulkan1.2
//
// vertex: one triangle that covers the whole render target
//   #version 450
//
//   void main()
//   {
//       vec2 corner = vec2(float((gl_VertexIndex << 1) & 2), float(gl_VertexIndex & 2));
//       gl_Position = vec4(corner * 2.0 - 1.0, 0.0, 1.0);
//   }
static const uint32_t kVertexShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000002b, 0x00000000, 0x00020011, 0x00000001, 0x0006000b, 0x00000001,
    0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0007000f, 0x00000000,
    0x00000004, 0x6e69616d, 0x00000000, 0x0000000c, 0x0000001d, 0x00040047, 0x0000000c, 0x0000000b, 0x0000002a,
    0x00030047, 0x0000001b, 0x00000002, 0x00050048, 0x0000001b, 0x00000000, 0x0000000b, 0x00000000, 0x00050048,
    0x0000001b, 0x00000001, 0x0000000b, 0x00000001, 0x00050048, 0x0000001b, 0x00000002, 0x0000000b, 0x00000003,
    0x00050048, 0x0000001b, 0x00000003, 0x0000000b, 0x00000004, 0x00020013, 0x00000002, 0x00030021, 0x00000003,
    0x00000002, 0x00030016, 0x00000006, 0x00000020, 0x00040017, 0x00000007, 0x00000006, 0x00000002, 0x00040020,
    0x00000008, 0x00000007, 0x00000007, 0x00040015, 0x0000000a, 0x00000020, 0x00000001, 0x00040020, 0x0000000b,
    0x00000001, 0x0000000a, 0x0004003b, 0x0000000b, 0x0000000c, 0x00000001, 0x0004002b, 0x0000000a, 0x0000000e,
    0x00000001, 0x0004002b, 0x0000000a, 0x00000010, 0x00000002, 0x00040017, 0x00000017, 0x00000006, 0x00000004,
    0x00040015, 0x00000018, 0x00000020, 0x00000000, 0x0004002b, 0x00000018, 0x00000019, 0x00000001, 0x0004001c,
    0x0000001a, 0x00000006, 0x00000019, 0x0006001e, 0x0000001b, 0x00000017, 0x00000006, 0x0000001a, 0x0000001a,
    0x00040020, 0x0000001c, 0x00000003, 0x0000001b, 0x0004003b, 0x0000001c, 0x0000001d, 0x00000003, 0x0004002b,
    0x0000000a, 0x0000001e, 0x00000000, 0x0004002b, 0x00000006, 0x00000020, 0x40000000, 0x0004002b, 0x00000006,
    0x00000022, 0x3f800000, 0x0004002b, 0x00000006, 0x00000025, 0x00000000, 0x00040020, 0x00000029, 0x00000003,
    0x00000017, 0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0004003b,
    0x00000008, 0x00000009, 0x00000007, 0x0004003d, 0x0000000a, 0x0000000d, 0x0000000c, 0x000500c4, 0x0000000a,
    0x0000000f, 0x0000000d, 0x0000000e, 0x000500c7, 0x0000000a, 0x00000011, 0x0000000f, 0x00000010, 0x0004006f,
    0x00000006, 0x00000012, 0x00000011, 0x0004003d, 0x0000000a, 0x00000013, 0x0000000c, 0x000500c7, 0x0000000a,
    0x00000014, 0x00000013, 0x00000010, 0x0004006f, 0x00000006, 0x00000015, 0x00000014, 0x00050050, 0x00000007,
    0x00000016, 0x00000012, 0x00000015, 0x0003003e, 0x00000009, 0x00000016, 0x0004003d, 0x00000007, 0x0000001f,
    0x00000009, 0x0005008e, 0x00000007, 0x00000021, 0x0000001f, 0x00000020, 0x00050050, 0x00000007, 0x00000023,
    0x00000022, 0x00000022, 0x00050083, 0x00000007, 0x00000024, 0x00000021, 0x00000023, 0x00050051, 0x00000006,
    0x00000026, 0x00000024, 0x00000000, 0x00050051, 0x00000006, 0x00000027, 0x00000024, 0x00000001, 0x00070050,
    0x00000017, 0x00000028, 0x00000026, 0x00000027, 0x00000025, 0x00000022, 0x00050041, 0x00000029, 0x0000002a,
    0x0000001d, 0x0000001e, 0x0003003e, 0x0000002a, 0x00000028, 0x000100fd, 0x00010038,
};

// fragment: every descriptor leaves its own mark in the color. Red and green come from the two uniform buffers and
// blue is the sum of the image and the texel buffer.
//   #version 450
//
//   layout(set = 0, binding = 0) uniform Level { vec4 value; } u_levels[2];
//   layout(set = 0, binding = 1) uniform sampler u_sampler;
//   layout(set = 0, binding = 2) uniform texture2D u_texture;
//   layout(set = 0, binding = 3) uniform samplerBuffer u_texels;
//
//   layout(location = 0) out vec4 out_color;
//
//   void main()
//   {
//       float texture_level = textureLod(sampler2D(u_texture, u_sampler), vec2(0.5), 0.0).r;
//       float texel_level   = texelFetch(u_texels, 0).r;
//
//       out_color = vec4(u_levels[0].value.r, u_levels[1].value.r, texture_level + texel_level, 1.0);
//   }
static const uint32_t kFragmentShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x00000039, 0x00000000, 0x00020011, 0x00000001, 0x00020011, 0x0000002e,
    0x0006000b, 0x00000001, 0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001,
    0x0006000f, 0x00000004, 0x00000004, 0x6e69616d, 0x00000000, 0x00000028, 0x00030010, 0x00000004, 0x00000007,
    0x00040047, 0x0000000b, 0x00000021, 0x00000002, 0x00040047, 0x0000000b, 0x00000022, 0x00000000, 0x00040047,
    0x0000000f, 0x00000021, 0x00000001, 0x00040047, 0x0000000f, 0x00000022, 0x00000000, 0x00040047, 0x00000020,
    0x00000021, 0x00000003, 0x00040047, 0x00000020, 0x00000022, 0x00000000, 0x00040047, 0x00000028, 0x0000001e,
    0x00000000, 0x00030047, 0x00000029, 0x00000002, 0x00050048, 0x00000029, 0x00000000, 0x00000023, 0x00000000,
    0x00040047, 0x0000002d, 0x00000021, 0x00000000, 0x00040047, 0x0000002d, 0x00000022, 0x00000000, 0x00020013,
    0x00000002, 0x00030021, 0x00000003, 0x00000002, 0x00030016, 0x00000006, 0x00000020, 0x00040020, 0x00000007,
    0x00000007, 0x00000006, 0x00090019, 0x00000009, 0x00000006, 0x00000001, 0x00000000, 0x00000000, 0x00000000,
    0x00000001, 0x00000000, 0x00040020, 0x0000000a, 0x00000000, 0x00000009, 0x0004003b, 0x0000000a, 0x0000000b,
    0x00000000, 0x0002001a, 0x0000000d, 0x00040020, 0x0000000e, 0x00000000, 0x0000000d, 0x0004003b, 0x0000000e,
    0x0000000f, 0x00000000, 0x0003001b, 0x00000011, 0x00000009, 0x00040017, 0x00000013, 0x00000006, 0x00000002,
    0x0004002b, 0x00000006, 0x00000014, 0x3f000000, 0x0005002c, 0x00000013, 0x00000015, 0x00000014, 0x00000014,
    0x0004002b, 0x00000006, 0x00000016, 0x00000000, 0x00040017, 0x00000017, 0x00000006, 0x00000004, 0x00040015,
    0x00000019, 0x00000020, 0x00000000, 0x0004002b, 0x00000019, 0x0000001a, 0x00000000, 0x00090019, 0x0000001d,
    0x00000006, 0x00000005, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00000000, 0x0003001b, 0x0000001e,
    0x0000001d, 0x00040020, 0x0000001f, 0x00000000, 0x0000001e, 0x0004003b, 0x0000001f, 0x00000020, 0x00000000,
    0x00040015, 0x00000022, 0x00000020, 0x00000001, 0x0004002b, 0x00000022, 0x00000023, 0x00000000, 0x00040020,
    0x00000027, 0x00000003, 0x00000017, 0x0004003b, 0x00000027, 0x00000028, 0x00000003, 0x0003001e, 0x00000029,
    0x00000017, 0x0004002b, 0x00000019, 0x0000002a, 0x00000002, 0x0004001c, 0x0000002b, 0x00000029, 0x0000002a,
    0x00040020, 0x0000002c, 0x00000002, 0x0000002b, 0x0004003b, 0x0000002c, 0x0000002d, 0x00000002, 0x00040020,
    0x0000002e, 0x00000002, 0x00000006, 0x0004002b, 0x00000022, 0x00000031, 0x00000001, 0x0004002b, 0x00000006,
    0x00000037, 0x3f800000, 0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005,
    0x0004003b, 0x00000007, 0x00000008, 0x00000007, 0x0004003b, 0x00000007, 0x0000001c, 0x00000007, 0x0004003d,
    0x00000009, 0x0000000c, 0x0000000b, 0x0004003d, 0x0000000d, 0x00000010, 0x0000000f, 0x00050056, 0x00000011,
    0x00000012, 0x0000000c, 0x00000010, 0x00070058, 0x00000017, 0x00000018, 0x00000012, 0x00000015, 0x00000002,
    0x00000016, 0x00050051, 0x00000006, 0x0000001b, 0x00000018, 0x00000000, 0x0003003e, 0x00000008, 0x0000001b,
    0x0004003d, 0x0000001e, 0x00000021, 0x00000020, 0x00040064, 0x0000001d, 0x00000024, 0x00000021, 0x0005005f,
    0x00000017, 0x00000025, 0x00000024, 0x00000023, 0x00050051, 0x00000006, 0x00000026, 0x00000025, 0x00000000,
    0x0003003e, 0x0000001c, 0x00000026, 0x00070041, 0x0000002e, 0x0000002f, 0x0000002d, 0x00000023, 0x00000023,
    0x0000001a, 0x0004003d, 0x00000006, 0x00000030, 0x0000002f, 0x00070041, 0x0000002e, 0x00000032, 0x0000002d,
    0x00000031, 0x00000023, 0x0000001a, 0x0004003d, 0x00000006, 0x00000033, 0x00000032, 0x0004003d, 0x00000006,
    0x00000034, 0x00000008, 0x0004003d, 0x00000006, 0x00000035, 0x0000001c, 0x00050081, 0x00000006, 0x00000036,
    0x00000034, 0x00000035, 0x00070050, 0x00000017, 0x00000038, 0x00000030, 0x00000033, 0x00000036, 0x00000037,
    0x0003003e, 0x00000028, 0x00000038, 0x000100fd, 0x00010038,
};

// compute: adds the offset, which comes from a descriptor set, to the input and writes the result to the three
// outputs. The input and the outputs are push descriptors.
//   #version 450
//
//   layout(local_size_x = 64) in;
//
//   layout(set = 0, binding = 0) uniform Offset { uint offset; };
//
//   layout(set = 1, binding = 0) readonly buffer Input { uint in_values[]; };
//   layout(set = 1, binding = 1) writeonly buffer Output { uint out_values[]; };
//   layout(set = 1, binding = 2, rgba8) writeonly uniform image2D u_image;
//   layout(set = 1, binding = 3, r32ui) writeonly uniform uimageBuffer u_texels;
//
//   void main()
//   {
//       uint i     = gl_GlobalInvocationID.x;
//       uint value = in_values[i] + offset;
//
//       out_values[i] = value;
//       imageStore(u_image, ivec2(i % 8, i / 8), vec4(float(value) / 255.0, 0.0, 0.0, 1.0));
//       imageStore(u_texels, int(i), uvec4(value + 1));
//   }
static const uint32_t kComputeShader[] = {
    0x07230203, 0x00010000, 0x0008000b, 0x0000004b, 0x00000000, 0x00020011, 0x00000001, 0x00020011, 0x0000002f,
    0x0006000b, 0x00000001, 0x4c534c47, 0x6474732e, 0x3035342e, 0x00000000, 0x0003000e, 0x00000000, 0x00000001,
    0x0006000f, 0x00000005, 0x00000004, 0x6e69616d, 0x00000000, 0x0000000b, 0x00060010, 0x00000004, 0x00000011,
    0x00000040, 0x00000001, 0x00000001, 0x00040047, 0x0000000b, 0x0000000b, 0x0000001c, 0x00040047, 0x00000011,
    0x00000006, 0x00000004, 0x00030047, 0x00000012, 0x00000003, 0x00040048, 0x00000012, 0x00000000, 0x00000018,
    0x00050048, 0x00000012, 0x00000000, 0x00000023, 0x00000000, 0x00030047, 0x00000014, 0x00000018, 0x00040047,
    0x00000014, 0x00000021, 0x00000000, 0x00040047, 0x00000014, 0x00000022, 0x00000001, 0x00030047, 0x0000001b,
    0x00000002, 0x00050048, 0x0000001b, 0x00000000, 0x00000023, 0x00000000, 0x00040047, 0x0000001d, 0x00000021,
    0x00000000, 0x00040047, 0x0000001d, 0x00000022, 0x00000000, 0x00040047, 0x00000021, 0x00000006, 0x00000004,
    0x00030047, 0x00000022, 0x00000003, 0x00040048, 0x00000022, 0x00000000, 0x00000019, 0x00050048, 0x00000022,
    0x00000000, 0x00000023, 0x00000000, 0x00030047, 0x00000024, 0x00000019, 0x00040047, 0x00000024, 0x00000021,
    0x00000001, 0x00040047, 0x00000024, 0x00000022, 0x00000001, 0x00030047, 0x0000002b, 0x00000019, 0x00040047,
    0x0000002b, 0x00000021, 0x00000002, 0x00040047, 0x0000002b, 0x00000022, 0x00000001, 0x00030047, 0x00000040,
    0x00000019, 0x00040047, 0x00000040, 0x00000021, 0x00000003, 0x00040047, 0x00000040, 0x00000022, 0x00000001,
    0x00040047, 0x0000004a, 0x0000000b, 0x00000019, 0x00020013, 0x00000002, 0x00030021, 0x00000003, 0x00000002,
    0x00040015, 0x00000006, 0x00000020, 0x00000000, 0x00040020, 0x00000007, 0x00000007, 0x00000006, 0x00040017,
    0x00000009, 0x00000006, 0x00000003, 0x00040020, 0x0000000a, 0x00000001, 0x00000009, 0x0004003b, 0x0000000a,
    0x0000000b, 0x00000001, 0x0004002b, 0x00000006, 0x0000000c, 0x00000000, 0x00040020, 0x0000000d, 0x00000001,
    0x00000006, 0x0003001d, 0x00000011, 0x00000006, 0x0003001e, 0x00000012, 0x00000011, 0x00040020, 0x00000013,
    0x00000002, 0x00000012, 0x0004003b, 0x00000013, 0x00000014, 0x00000002, 0x00040015, 0x00000015, 0x00000020,
    0x00000001, 0x0004002b, 0x00000015, 0x00000016, 0x00000000, 0x00040020, 0x00000018, 0x00000002, 0x00000006,
    0x0003001e, 0x0000001b, 0x00000006, 0x00040020, 0x0000001c, 0x00000002, 0x0000001b, 0x0004003b, 0x0000001c,
    0x0000001d, 0x00000002, 0x0003001d, 0x00000021, 0x00000006, 0x0003001e, 0x00000022, 0x00000021, 0x00040020,
    0x00000023, 0x00000002, 0x00000022, 0x0004003b, 0x00000023, 0x00000024, 0x00000002, 0x00030016, 0x00000028,
    0x00000020, 0x00090019, 0x00000029, 0x00000028, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000004, 0x00040020, 0x0000002a, 0x00000000, 0x00000029, 0x0004003b, 0x0000002a, 0x0000002b, 0x00000000,
    0x0004002b, 0x00000006, 0x0000002e, 0x00000008, 0x00040017, 0x00000034, 0x00000015, 0x00000002, 0x0004002b,
    0x00000028, 0x00000038, 0x437f0000, 0x0004002b, 0x00000028, 0x0000003a, 0x00000000, 0x0004002b, 0x00000028,
    0x0000003b, 0x3f800000, 0x00040017, 0x0000003c, 0x00000028, 0x00000004, 0x00090019, 0x0000003e, 0x00000006,
    0x00000005, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000021, 0x00040020, 0x0000003f, 0x00000000,
    0x0000003e, 0x0004003b, 0x0000003f, 0x00000040, 0x00000000, 0x0004002b, 0x00000006, 0x00000045, 0x00000001,
    0x00040017, 0x00000047, 0x00000006, 0x00000004, 0x0004002b, 0x00000006, 0x00000049, 0x00000040, 0x0006002c,
    0x00000009, 0x0000004a, 0x00000049, 0x00000045, 0x00000045, 0x00050036, 0x00000002, 0x00000004, 0x00000000,
    0x00000003, 0x000200f8, 0x00000005, 0x0004003b, 0x00000007, 0x00000008, 0x00000007, 0x0004003b, 0x00000007,
    0x00000010, 0x00000007, 0x00050041, 0x0000000d, 0x0000000e, 0x0000000b, 0x0000000c, 0x0004003d, 0x00000006,
    0x0000000f, 0x0000000e, 0x0003003e, 0x00000008, 0x0000000f, 0x0004003d, 0x00000006, 0x00000017, 0x00000008,
    0x00060041, 0x00000018, 0x00000019, 0x00000014, 0x00000016, 0x00000017, 0x0004003d, 0x00000006, 0x0000001a,
    0x00000019, 0x00050041, 0x00000018, 0x0000001e, 0x0000001d, 0x00000016, 0x0004003d, 0x00000006, 0x0000001f,
    0x0000001e, 0x00050080, 0x00000006, 0x00000020, 0x0000001a, 0x0000001f, 0x0003003e, 0x00000010, 0x00000020,
    0x0004003d, 0x00000006, 0x00000025, 0x00000008, 0x0004003d, 0x00000006, 0x00000026, 0x00000010, 0x00060041,
    0x00000018, 0x00000027, 0x00000024, 0x00000016, 0x00000025, 0x0003003e, 0x00000027, 0x00000026, 0x0004003d,
    0x00000029, 0x0000002c, 0x0000002b, 0x0004003d, 0x00000006, 0x0000002d, 0x00000008, 0x00050089, 0x00000006,
    0x0000002f, 0x0000002d, 0x0000002e, 0x0004007c, 0x00000015, 0x00000030, 0x0000002f, 0x0004003d, 0x00000006,
    0x00000031, 0x00000008, 0x00050086, 0x00000006, 0x00000032, 0x00000031, 0x0000002e, 0x0004007c, 0x00000015,
    0x00000033, 0x00000032, 0x00050050, 0x00000034, 0x00000035, 0x00000030, 0x00000033, 0x0004003d, 0x00000006,
    0x00000036, 0x00000010, 0x00040070, 0x00000028, 0x00000037, 0x00000036, 0x00050088, 0x00000028, 0x00000039,
    0x00000037, 0x00000038, 0x00070050, 0x0000003c, 0x0000003d, 0x00000039, 0x0000003a, 0x0000003a, 0x0000003b,
    0x00040063, 0x0000002c, 0x00000035, 0x0000003d, 0x0004003d, 0x0000003e, 0x00000041, 0x00000040, 0x0004003d,
    0x00000006, 0x00000042, 0x00000008, 0x0004007c, 0x00000015, 0x00000043, 0x00000042, 0x0004003d, 0x00000006,
    0x00000044, 0x00000010, 0x00050080, 0x00000006, 0x00000046, 0x00000044, 0x00000045, 0x00070050, 0x00000047,
    0x00000048, 0x00000046, 0x00000046, 0x00000046, 0x00000046, 0x00040063, 0x00000041, 0x00000043, 0x00000048,
    0x000100fd, 0x00010038,
};

// ray generation: ray x starts above the middle of the cell [x, x + 1] and goes straight down. The output tells
// which rays hit.
//   #version 460
//   #extension GL_EXT_ray_tracing : require
//
//   layout(set = 0, binding = 0) uniform accelerationStructureEXT u_scene;
//   layout(set = 0, binding = 1) writeonly buffer Output { uint out_values[]; };
//
//   layout(location = 0) rayPayloadEXT uint payload;
//
//   void main()
//   {
//       vec3 origin = vec3(float(gl_LaunchIDEXT.x) + 0.5, 0.5, 1.0);
//       traceRayEXT(u_scene, gl_RayFlagsOpaqueEXT, 0xff, 0, 0, 0, origin, 0.0, vec3(0.0, 0.0, -1.0), 10.0, 0);
//
//       out_values[gl_LaunchIDEXT.x] = payload;
//   }
static const uint32_t kRayGenShader[] = {
    0x07230203, 0x00010500, 0x0008000b, 0x0000002f, 0x00000000, 0x00020011, 0x0000117f, 0x0006000a, 0x5f565053,
    0x5f52484b, 0x5f796172, 0x63617274, 0x00676e69, 0x0006000b, 0x00000001, 0x4c534c47, 0x6474732e, 0x3035342e,
    0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0009000f, 0x000014c1, 0x00000004, 0x6e69616d, 0x00000000,
    0x0000000d, 0x00000019, 0x00000025, 0x00000029, 0x00040047, 0x0000000d, 0x0000000b, 0x000014c7, 0x00040047,
    0x00000019, 0x00000021, 0x00000000, 0x00040047, 0x00000019, 0x00000022, 0x00000000, 0x00040047, 0x00000026,
    0x00000006, 0x00000004, 0x00030047, 0x00000027, 0x00000002, 0x00040048, 0x00000027, 0x00000000, 0x00000019,
    0x00050048, 0x00000027, 0x00000000, 0x00000023, 0x00000000, 0x00030047, 0x00000029, 0x00000019, 0x00040047,
    0x00000029, 0x00000021, 0x00000001, 0x00040047, 0x00000029, 0x00000022, 0x00000000, 0x00020013, 0x00000002,
    0x00030021, 0x00000003, 0x00000002, 0x00030016, 0x00000006, 0x00000020, 0x00040017, 0x00000007, 0x00000006,
    0x00000003, 0x00040020, 0x00000008, 0x00000007, 0x00000007, 0x00040015, 0x0000000a, 0x00000020, 0x00000000,
    0x00040017, 0x0000000b, 0x0000000a, 0x00000003, 0x00040020, 0x0000000c, 0x00000001, 0x0000000b, 0x0004003b,
    0x0000000c, 0x0000000d, 0x00000001, 0x0004002b, 0x0000000a, 0x0000000e, 0x00000000, 0x00040020, 0x0000000f,
    0x00000001, 0x0000000a, 0x0004002b, 0x00000006, 0x00000013, 0x3f000000, 0x0004002b, 0x00000006, 0x00000015,
    0x3f800000, 0x000214dd, 0x00000017, 0x00040020, 0x00000018, 0x00000000, 0x00000017, 0x0004003b, 0x00000018,
    0x00000019, 0x00000000, 0x0004002b, 0x0000000a, 0x0000001b, 0x00000001, 0x0004002b, 0x0000000a, 0x0000001c,
    0x000000ff, 0x0004002b, 0x00000006, 0x0000001e, 0x00000000, 0x0004002b, 0x00000006, 0x0000001f, 0xbf800000,
    0x0006002c, 0x00000007, 0x00000020, 0x0000001e, 0x0000001e, 0x0000001f, 0x0004002b, 0x00000006, 0x00000021,
    0x41200000, 0x00040015, 0x00000022, 0x00000020, 0x00000001, 0x0004002b, 0x00000022, 0x00000023, 0x00000000,
    0x00040020, 0x00000024, 0x000014da, 0x0000000a, 0x0004003b, 0x00000024, 0x00000025, 0x000014da, 0x0003001d,
    0x00000026, 0x0000000a, 0x0003001e, 0x00000027, 0x00000026, 0x00040020, 0x00000028, 0x0000000c, 0x00000027,
    0x0004003b, 0x00000028, 0x00000029, 0x0000000c, 0x00040020, 0x0000002d, 0x0000000c, 0x0000000a, 0x00050036,
    0x00000002, 0x00000004, 0x00000000, 0x00000003, 0x000200f8, 0x00000005, 0x0004003b, 0x00000008, 0x00000009,
    0x00000007, 0x00050041, 0x0000000f, 0x00000010, 0x0000000d, 0x0000000e, 0x0004003d, 0x0000000a, 0x00000011,
    0x00000010, 0x00040070, 0x00000006, 0x00000012, 0x00000011, 0x00050081, 0x00000006, 0x00000014, 0x00000012,
    0x00000013, 0x00060050, 0x00000007, 0x00000016, 0x00000014, 0x00000013, 0x00000015, 0x0003003e, 0x00000009,
    0x00000016, 0x0004003d, 0x00000017, 0x0000001a, 0x00000019, 0x0004003d, 0x00000007, 0x0000001d, 0x00000009,
    0x000c115d, 0x0000001a, 0x0000001b, 0x0000001c, 0x0000000e, 0x0000000e, 0x0000000e, 0x0000001d, 0x0000001e,
    0x00000020, 0x00000021, 0x00000025, 0x00050041, 0x0000000f, 0x0000002a, 0x0000000d, 0x0000000e, 0x0004003d,
    0x0000000a, 0x0000002b, 0x0000002a, 0x0004003d, 0x0000000a, 0x0000002c, 0x00000025, 0x00060041, 0x0000002d,
    0x0000002e, 0x00000029, 0x00000023, 0x0000002b, 0x0003003e, 0x0000002e, 0x0000002c, 0x000100fd, 0x00010038,
};

// miss: the payload is 0
//   #version 460
//   #extension GL_EXT_ray_tracing : require
//
//   layout(location = 0) rayPayloadInEXT uint payload;
//
//   void main()
//   {
//       payload = 0;
//   }
static const uint32_t kMissShader[] = {
    0x07230203, 0x00010500, 0x0008000b, 0x0000000a, 0x00000000, 0x00020011, 0x0000117f, 0x0006000a, 0x5f565053,
    0x5f52484b, 0x5f796172, 0x63617274, 0x00676e69, 0x0006000b, 0x00000001, 0x4c534c47, 0x6474732e, 0x3035342e,
    0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0006000f, 0x000014c5, 0x00000004, 0x6e69616d, 0x00000000,
    0x00000008, 0x00020013, 0x00000002, 0x00030021, 0x00000003, 0x00000002, 0x00040015, 0x00000006, 0x00000020,
    0x00000000, 0x00040020, 0x00000007, 0x000014de, 0x00000006, 0x0004003b, 0x00000007, 0x00000008, 0x000014de,
    0x0004002b, 0x00000006, 0x00000009, 0x00000000, 0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003,
    0x000200f8, 0x00000005, 0x0003003e, 0x00000008, 0x00000009, 0x000100fd, 0x00010038,
};

// closest hit: the payload is 1
//   #version 460
//   #extension GL_EXT_ray_tracing : require
//
//   layout(location = 0) rayPayloadInEXT uint payload;
//
//   void main()
//   {
//       payload = 1;
//   }
static const uint32_t kClosestHitShader[] = {
    0x07230203, 0x00010500, 0x0008000b, 0x0000000a, 0x00000000, 0x00020011, 0x0000117f, 0x0006000a, 0x5f565053,
    0x5f52484b, 0x5f796172, 0x63617274, 0x00676e69, 0x0006000b, 0x00000001, 0x4c534c47, 0x6474732e, 0x3035342e,
    0x00000000, 0x0003000e, 0x00000000, 0x00000001, 0x0006000f, 0x000014c4, 0x00000004, 0x6e69616d, 0x00000000,
    0x00000008, 0x00020013, 0x00000002, 0x00030021, 0x00000003, 0x00000002, 0x00040015, 0x00000006, 0x00000020,
    0x00000000, 0x00040020, 0x00000007, 0x000014de, 0x00000006, 0x0004003b, 0x00000007, 0x00000008, 0x000014de,
    0x0004002b, 0x00000006, 0x00000009, 0x00000001, 0x00050036, 0x00000002, 0x00000004, 0x00000000, 0x00000003,
    0x000200f8, 0x00000005, 0x0003003e, 0x00000008, 0x00000009, 0x000100fd, 0x00010038,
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

static VkDeviceSize align_up(VkDeviceSize value, VkDeviceSize alignment)
{
    return (value + alignment - 1) / alignment * alignment;
}

void App::configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig* test_config)
{
    // Offscreen: there is no swapchain and nothing is presented
    instance_builder.set_headless(true);

    // The draw scenario uses the core entry points too, which are part of Vulkan 1.4. The rest need only buffer
    // device addresses.
    instance_builder.require_api_version(1, scenario_ == Scenario::kDraw ? 4 : 2, 0);

    TestAppBase::configure_instance_builder(instance_builder, test_config);
}

void App::configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector, vkmock::TestConfig*)
{
    phys_device_selector.set_minimum_version(1, scenario_ == Scenario::kDraw ? 4 : 2);
    phys_device_selector.add_required_extension(VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME);

    // For vkCmdPushDescriptorSetWithTemplate2KHR
    phys_device_selector.add_required_extension(VK_KHR_MAINTENANCE_6_EXTENSION_NAME);

    VkPhysicalDeviceMaintenance6FeaturesKHR maintenance_6_features = {};
    maintenance_6_features.sType        = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_FEATURES_KHR;
    maintenance_6_features.maintenance6 = VK_TRUE;
    phys_device_selector.add_required_extension_features(maintenance_6_features);

    if (scenario_ == Scenario::kTraceRays)
    {
        phys_device_selector.add_required_extension(VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME);
        phys_device_selector.add_required_extension(VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME);
        phys_device_selector.add_required_extension(VK_KHR_RAY_TRACING_PIPELINE_EXTENSION_NAME);

        VkPhysicalDeviceVulkan12Features features_12 = {};
        features_12.bufferDeviceAddress              = VK_TRUE;
        phys_device_selector.set_required_features_12(features_12);

        VkPhysicalDeviceAccelerationStructureFeaturesKHR acceleration_structure_features = {};
        acceleration_structure_features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR;
        acceleration_structure_features.accelerationStructure = VK_TRUE;
        phys_device_selector.add_required_extension_features(acceleration_structure_features);

        VkPhysicalDeviceRayTracingPipelineFeaturesKHR ray_tracing_features = {};
        ray_tracing_features.sType              = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR;
        ray_tracing_features.rayTracingPipeline = VK_TRUE;
        phys_device_selector.add_required_extension_features(ray_tracing_features);
    }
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

    VkMemoryAllocateFlagsInfo flags_info = {};
    flags_info.sType                     = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO;
    flags_info.flags                     = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;

    // Host coherent memory is always host visible as well
    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.pNext                = (usage & VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT) ? &flags_info : nullptr;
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

void App::create_texel_buffer(VkDeviceSize size, VkBufferUsageFlags usage, VkFormat format, Buffer* buffer)
{
    create_buffer(size, usage, true, buffer);

    VkBufferViewCreateInfo view_info = {};
    view_info.sType                  = VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO;
    view_info.buffer                 = buffer->buffer;
    view_info.format                 = format;
    view_info.range                  = VK_WHOLE_SIZE;

    auto result = init.disp.createBufferView(&view_info, nullptr, &buffer->view);
    VERIFY_VK_RESULT("failed to create buffer view", result);
}

void App::destroy_buffer(Buffer* buffer)
{
    // Freeing the memory unmaps it
    init.disp.destroyBufferView(buffer->view, nullptr);
    init.disp.destroyBuffer(buffer->buffer, nullptr);
    init.disp.freeMemory(buffer->memory, nullptr);
    *buffer = Buffer();
}

void App::create_image(uint32_t size, VkImageUsageFlags usage, Image* image)
{
    VkImageCreateInfo image_info = {};
    image_info.sType             = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_info.imageType         = VK_IMAGE_TYPE_2D;
    image_info.format            = kColorFormat;
    image_info.extent            = { size, size, 1 };
    image_info.mipLevels         = 1;
    image_info.arrayLayers       = 1;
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

    VkImageViewCreateInfo view_info = {};
    view_info.sType                 = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view_info.image                 = image->image;
    view_info.viewType              = VK_IMAGE_VIEW_TYPE_2D;
    view_info.format                = kColorFormat;
    view_info.subresourceRange      = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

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

VkDeviceAddress App::get_buffer_address(const Buffer& buffer)
{
    VkBufferDeviceAddressInfo address_info = {};
    address_info.sType                     = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
    address_info.buffer                    = buffer.buffer;
    return init.disp.getBufferDeviceAddress(&address_info);
}

VkDescriptorSetLayout App::create_set_layout(const std::vector<VkDescriptorSetLayoutBinding>& bindings,
                                             VkDescriptorSetLayoutCreateFlags                 flags)
{
    VkDescriptorSetLayoutCreateInfo layout_info = {};
    layout_info.sType                           = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout_info.flags                           = flags;
    layout_info.bindingCount                    = static_cast<uint32_t>(bindings.size());
    layout_info.pBindings                       = bindings.data();

    VkDescriptorSetLayout set_layout = VK_NULL_HANDLE;
    auto                  result     = init.disp.createDescriptorSetLayout(&layout_info, nullptr, &set_layout);
    VERIFY_VK_RESULT("failed to create descriptor set layout", result);

    return set_layout;
}

VkPipelineLayout App::create_pipeline_layout(const std::vector<VkDescriptorSetLayout>& set_layouts)
{
    VkPipelineLayoutCreateInfo layout_info = {};
    layout_info.sType                      = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout_info.setLayoutCount             = static_cast<uint32_t>(set_layouts.size());
    layout_info.pSetLayouts                = set_layouts.data();

    VkPipelineLayout pipeline_layout = VK_NULL_HANDLE;
    auto             result          = init.disp.createPipelineLayout(&layout_info, nullptr, &pipeline_layout);
    VERIFY_VK_RESULT("failed to create pipeline layout", result);

    return pipeline_layout;
}

VkDescriptorUpdateTemplate App::create_push_template(const std::vector<VkDescriptorUpdateTemplateEntry>& entries,
                                                     VkPipelineBindPoint                                 bind_point,
                                                     uint32_t                                            set)
{
    VkDescriptorUpdateTemplateCreateInfo template_info = {};
    template_info.sType                                = VK_STRUCTURE_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_CREATE_INFO;
    template_info.descriptorUpdateEntryCount           = static_cast<uint32_t>(entries.size());
    template_info.pDescriptorUpdateEntries             = entries.data();
    template_info.templateType                         = VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_PUSH_DESCRIPTORS_KHR;
    template_info.pipelineBindPoint                    = bind_point;
    template_info.pipelineLayout                       = pipeline_layout_;
    template_info.set                                  = set;

    VkDescriptorUpdateTemplate update_template = VK_NULL_HANDLE;
    auto result = init.disp.createDescriptorUpdateTemplate(&template_info, nullptr, &update_template);
    VERIFY_VK_RESULT("failed to create descriptor update template", result);

    return update_template;
}

void App::push_descriptors(EntryPoint                 entry_point,
                           VkDescriptorUpdateTemplate update_template,
                           uint32_t                   set,
                           const void*                data)
{
    VkPushDescriptorSetWithTemplateInfoKHR push_info = {};
    push_info.sType                                  = VK_STRUCTURE_TYPE_PUSH_DESCRIPTOR_SET_WITH_TEMPLATE_INFO_KHR;
    push_info.descriptorUpdateTemplate               = update_template;
    push_info.layout                                 = pipeline_layout_;
    push_info.set                                    = set;
    push_info.pData                                  = data;

    switch (entry_point)
    {
        case EntryPoint::kTemplate:
            init.disp.cmdPushDescriptorSetWithTemplate(command_buffer_, update_template, pipeline_layout_, set, data);
            break;
        case EntryPoint::kTemplateKHR:
            init.disp.cmdPushDescriptorSetWithTemplateKHR(
                command_buffer_, update_template, pipeline_layout_, set, data);
            break;
        case EntryPoint::kTemplate2:
            init.disp.cmdPushDescriptorSetWithTemplate2(command_buffer_, &push_info);
            break;
        case EntryPoint::kTemplate2KHR:
            init.disp.cmdPushDescriptorSetWithTemplate2KHR(command_buffer_, &push_info);
            break;
    }
}

void App::begin_command_buffer()
{
    VkCommandBufferAllocateInfo allocate_info = {};
    allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandPool                 = command_pool_;
    allocate_info.level                       = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocate_info.commandBufferCount          = 1;

    auto result = init.disp.allocateCommandBuffers(&allocate_info, &command_buffer_);
    VERIFY_VK_RESULT("failed to allocate command buffer", result);

    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    result = init.disp.beginCommandBuffer(command_buffer_, &begin_info);
    VERIFY_VK_RESULT("failed to begin command buffer", result);
}

void App::submit_command_buffer()
{
    auto result = init.disp.endCommandBuffer(command_buffer_);
    VERIFY_VK_RESULT("failed to end command buffer", result);

    VkSubmitInfo submit_info       = {};
    submit_info.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers    = &command_buffer_;

    result = init.disp.queueSubmit(queue_, 1, &submit_info, VK_NULL_HANDLE);
    VERIFY_VK_RESULT("failed to submit queue", result);

    result = init.disp.queueWaitIdle(queue_);
    VERIFY_VK_RESULT("failed to wait for the queue", result);

    init.disp.freeCommandBuffers(command_pool_, 1, &command_buffer_);
    command_buffer_ = VK_NULL_HANDLE;
}

void App::memory_barrier()
{
    // Everything recorded so far has to finish, and what it wrote has to be visible to what comes next
    VkMemoryBarrier barrier = {};
    barrier.sType           = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    barrier.srcAccessMask   = VK_ACCESS_MEMORY_WRITE_BIT;
    barrier.dstAccessMask   = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    init.disp.cmdPipelineBarrier(command_buffer_,
                                 VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                 VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                 0,
                                 1,
                                 &barrier,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr);
}

void App::clear_image(const Image& image, float red, VkImageLayout layout)
{
    const VkImageSubresourceRange color_range = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

    VkImageMemoryBarrier barrier = {};
    barrier.sType                = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.srcAccessMask        = VK_ACCESS_NONE;
    barrier.dstAccessMask        = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.oldLayout            = VK_IMAGE_LAYOUT_UNDEFINED;
    barrier.newLayout            = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barrier.srcQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    barrier.image                = image.image;
    barrier.subresourceRange     = color_range;
    init.disp.cmdPipelineBarrier(command_buffer_,
                                 VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &barrier);

    const VkClearColorValue color = { { red, 0.0f, 0.0f, 1.0f } };
    init.disp.cmdClearColorImage(
        command_buffer_, image.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &color, 1, &color_range);

    barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    barrier.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barrier.newLayout     = layout;
    init.disp.cmdPipelineBarrier(command_buffer_,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &barrier);
}

void App::create_draw_resources()
{
    // Uniform buffer i holds i + 1 color steps, image i the same and texel buffer i four times as many. This way
    // the sum of an image and a texel buffer is different for every pair.
    for (uint32_t i = 0; i < kDrawUniformCount; ++i)
    {
        const float value[4] = { static_cast<float>(i + 1) * kColorStep, 0.0f, 0.0f, 0.0f };
        create_buffer(sizeof(value), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, true, &uniforms_[i]);
        std::memcpy(uniforms_[i].mapped, value, sizeof(value));
    }

    for (uint32_t i = 0; i < kTexelBufferCount; ++i)
    {
        const float value[4] = { static_cast<float>((i + 1) * 4) * kColorStep, 0.0f, 0.0f, 0.0f };
        create_texel_buffer(
            sizeof(value), VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT, VK_FORMAT_R32G32B32A32_SFLOAT, &texel_buffers_[i]);
        std::memcpy(texel_buffers_[i].mapped, value, sizeof(value));
    }

    for (uint32_t i = 0; i < kImageCount; ++i)
    {
        create_image(kStorageImageSize, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT, &images_[i]);
        clear_image(images_[i], static_cast<float>(i + 1) * kColorStep, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    }

    VkSamplerCreateInfo sampler_info = {};
    sampler_info.sType               = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sampler_info.addressModeU        = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sampler_info.addressModeV        = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sampler_info.addressModeW        = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;

    auto result = init.disp.createSampler(&sampler_info, nullptr, &sampler_);
    VERIFY_VK_RESULT("failed to create sampler", result);

    create_image(kRenderTargetSize, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, &render_target_);

    VkAttachmentDescription attachment = {};
    attachment.format                  = kColorFormat;
    attachment.samples                 = VK_SAMPLE_COUNT_1_BIT;
    attachment.loadOp                  = VK_ATTACHMENT_LOAD_OP_CLEAR;
    attachment.storeOp                 = VK_ATTACHMENT_STORE_OP_STORE;
    attachment.stencilLoadOp           = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    attachment.stencilStoreOp          = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    attachment.initialLayout           = VK_IMAGE_LAYOUT_UNDEFINED;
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

    result = init.disp.createRenderPass(&render_pass_info, nullptr, &render_pass_);
    VERIFY_VK_RESULT("failed to create render pass", result);

    VkFramebufferCreateInfo framebuffer_info = {};
    framebuffer_info.sType                   = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebuffer_info.renderPass              = render_pass_;
    framebuffer_info.attachmentCount         = 1;
    framebuffer_info.pAttachments            = &render_target_.view;
    framebuffer_info.width                   = kRenderTargetSize;
    framebuffer_info.height                  = kRenderTargetSize;
    framebuffer_info.layers                  = 1;

    result = init.disp.createFramebuffer(&framebuffer_info, nullptr, &framebuffer_);
    VERIFY_VK_RESULT("failed to create framebuffer", result);
}

void App::create_draw_pipeline()
{
    push_set_layout_ =
        create_set_layout({ { 0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 2, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr },
                            { 1, VK_DESCRIPTOR_TYPE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr },
                            { 2, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr },
                            { 3, VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr } },
                          VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR);
    pipeline_layout_ = create_pipeline_layout({ push_set_layout_ });

    full_template_ = create_push_template(
        { { 1, 0, 1, VK_DESCRIPTOR_TYPE_SAMPLER, offsetof(DrawData, sampler), 0 },
          { 2, 0, 1, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, offsetof(DrawData, image), 0 },
          { 0, 0, 2, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, offsetof(DrawData, uniforms), sizeof(VkDescriptorBufferInfo) },
          { 3, 0, 1, VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, offsetof(DrawData, texels), 0 } },
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        0);

    // Only the second uniform buffer
    partial_template_ = create_push_template(
        { { 0, 1, 1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 0, 0 } }, VK_PIPELINE_BIND_POINT_GRAPHICS, 0);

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

    const float      size     = static_cast<float>(kRenderTargetSize);
    const VkViewport viewport = { 0.0f, 0.0f, size, size, 0.0f, 1.0f };
    const VkRect2D   scissor  = { { 0, 0 }, { kRenderTargetSize, kRenderTargetSize } };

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

    // No blending: the render target holds only the color of the last draw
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

    auto result = init.disp.createGraphicsPipelines(VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &pipeline_);
    VERIFY_VK_RESULT("failed to create graphics pipeline", result);

    init.disp.destroyShaderModule(fragment_shader, nullptr);
    init.disp.destroyShaderModule(vertex_shader, nullptr);
}

void App::record_draws()
{
    // The resources of the two full pushes
    DrawData data[2] = {};
    for (uint32_t i = 0; i < 2; ++i)
    {
        data[i].sampler.sampler   = sampler_;
        data[i].image.imageView   = images_[i].view;
        data[i].image.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        data[i].uniforms[0]       = { uniforms_[i * 3].buffer, 0, VK_WHOLE_SIZE };
        data[i].uniforms[1]       = { uniforms_[i * 3 + 1].buffer, 0, VK_WHOLE_SIZE };
        data[i].texels            = texel_buffers_[i].view;
    }

    // The resource of the two partial pushes
    const VkDescriptorBufferInfo partial_data[2] = { { uniforms_[2].buffer, 0, VK_WHOLE_SIZE },
                                                     { uniforms_[5].buffer, 0, VK_WHOLE_SIZE } };

    const VkClearValue clear_value = {};

    VkRenderPassBeginInfo render_pass_info = {};
    render_pass_info.sType                 = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    render_pass_info.renderPass            = render_pass_;
    render_pass_info.framebuffer           = framebuffer_;
    render_pass_info.renderArea            = { { 0, 0 }, { kRenderTargetSize, kRenderTargetSize } };
    render_pass_info.clearValueCount       = 1;
    render_pass_info.pClearValues          = &clear_value;
    init.disp.cmdBeginRenderPass(command_buffer_, &render_pass_info, VK_SUBPASS_CONTENTS_INLINE);
    init.disp.cmdBindPipeline(command_buffer_, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);

    push_descriptors(EntryPoint::kTemplateKHR, full_template_, 0, &data[0]);
    init.disp.cmdDraw(command_buffer_, 3, 1, 0, 0);

    push_descriptors(EntryPoint::kTemplate2KHR, partial_template_, 0, &partial_data[0]);
    init.disp.cmdDraw(command_buffer_, 3, 1, 0, 0);

    push_descriptors(EntryPoint::kTemplate, full_template_, 0, &data[1]);
    init.disp.cmdDraw(command_buffer_, 3, 1, 0, 0);

    push_descriptors(EntryPoint::kTemplate2, partial_template_, 0, &partial_data[1]);
    init.disp.cmdDraw(command_buffer_, 3, 1, 0, 0);

    // A push without a template, on top of what the templates pushed
    const VkDescriptorBufferInfo uniform_info = { uniforms_[6].buffer, 0, VK_WHOLE_SIZE };

    VkWriteDescriptorSet write = {};
    write.sType                = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    write.dstBinding           = 0;
    write.dstArrayElement      = 0;
    write.descriptorCount      = 1;
    write.descriptorType       = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    write.pBufferInfo          = &uniform_info;
    init.disp.cmdPushDescriptorSetKHR(command_buffer_, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_layout_, 0, 1, &write);
    init.disp.cmdDraw(command_buffer_, 3, 1, 0, 0);

    init.disp.cmdEndRenderPass(command_buffer_);
}

void App::create_dispatch_resources()
{
    for (uint32_t i = 0; i < kDispatchInputCount; ++i)
    {
        create_buffer(kElementsSize, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, true, &inputs_[i]);

        uint32_t* values = static_cast<uint32_t*>(inputs_[i].mapped);
        for (uint32_t element = 0; element < kElementCount; ++element)
        {
            values[element] = element + i * kElementCount;
        }
    }

    for (Buffer& output : outputs_)
    {
        create_buffer(kElementsSize, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, true, &output);
    }

    for (Buffer& texel_buffer : texel_buffers_)
    {
        create_texel_buffer(kElementsSize, VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT, VK_FORMAT_R32_UINT, &texel_buffer);
    }

    for (Image& image : images_)
    {
        create_image(kStorageImageSize, VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT, &image);
        clear_image(image, 0.0f, VK_IMAGE_LAYOUT_GENERAL);
    }

    create_buffer(sizeof(kOffset), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, true, &offset_);
    std::memcpy(offset_.mapped, &kOffset, sizeof(kOffset));

    // The normal descriptor set
    offset_set_layout_ =
        create_set_layout({ { 0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr } }, 0);

    const VkDescriptorPoolSize pool_size = { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1 };

    VkDescriptorPoolCreateInfo pool_info = {};
    pool_info.sType                      = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool_info.maxSets                    = 1;
    pool_info.poolSizeCount              = 1;
    pool_info.pPoolSizes                 = &pool_size;

    auto result = init.disp.createDescriptorPool(&pool_info, nullptr, &descriptor_pool_);
    VERIFY_VK_RESULT("failed to create descriptor pool", result);

    VkDescriptorSetAllocateInfo set_info = {};
    set_info.sType                       = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    set_info.descriptorPool              = descriptor_pool_;
    set_info.descriptorSetCount          = 1;
    set_info.pSetLayouts                 = &offset_set_layout_;

    result = init.disp.allocateDescriptorSets(&set_info, &offset_set_);
    VERIFY_VK_RESULT("failed to allocate descriptor set", result);

    const VkDescriptorUpdateTemplateEntry entry = { 0, 0, 1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 0, 0 };

    VkDescriptorUpdateTemplateCreateInfo template_info = {};
    template_info.sType                                = VK_STRUCTURE_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_CREATE_INFO;
    template_info.descriptorUpdateEntryCount           = 1;
    template_info.pDescriptorUpdateEntries             = &entry;
    template_info.templateType                         = VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_DESCRIPTOR_SET;
    template_info.descriptorSetLayout                  = offset_set_layout_;

    result = init.disp.createDescriptorUpdateTemplate(&template_info, nullptr, &offset_template_);
    VERIFY_VK_RESULT("failed to create descriptor update template", result);

    const VkDescriptorBufferInfo offset_info = { offset_.buffer, 0, VK_WHOLE_SIZE };
    init.disp.updateDescriptorSetWithTemplate(offset_set_, offset_template_, &offset_info);
}

void App::create_dispatch_pipeline()
{
    push_set_layout_ =
        create_set_layout({ { 0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr },
                            { 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr },
                            { 2, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr },
                            { 3, VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr } },
                          VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR);
    pipeline_layout_ = create_pipeline_layout({ offset_set_layout_, push_set_layout_ });

    const VkDescriptorUpdateTemplateEntry input_entry = {
        0, 0, 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, offsetof(DispatchData, input), 0
    };
    const VkDescriptorUpdateTemplateEntry output_entry = {
        1, 0, 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, offsetof(DispatchData, output), 0
    };
    const VkDescriptorUpdateTemplateEntry image_entry = {
        2, 0, 1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, offsetof(DispatchData, image), 0
    };
    const VkDescriptorUpdateTemplateEntry texels_entry = {
        3, 0, 1, VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, offsetof(DispatchData, texels), 0
    };

    full_template_ = create_push_template(
        { texels_entry, output_entry, input_entry, image_entry }, VK_PIPELINE_BIND_POINT_COMPUTE, 1);
    partial_template_ = create_push_template({ output_entry, input_entry }, VK_PIPELINE_BIND_POINT_COMPUTE, 1);

    VkShaderModule compute_shader = create_shader_module(init.disp, kComputeShader, sizeof(kComputeShader));

    VkComputePipelineCreateInfo pipeline_info = {};
    pipeline_info.sType                       = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    pipeline_info.stage.sType                 = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    pipeline_info.stage.stage                 = VK_SHADER_STAGE_COMPUTE_BIT;
    pipeline_info.stage.module                = compute_shader;
    pipeline_info.stage.pName                 = "main";
    pipeline_info.layout                      = pipeline_layout_;

    auto result = init.disp.createComputePipelines(VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &pipeline_);
    VERIFY_VK_RESULT("failed to create compute pipeline", result);

    init.disp.destroyShaderModule(compute_shader, nullptr);
}

void App::record_dispatches()
{
    // The partial push reads only the input and the output
    const uint32_t inputs[kOutputCount] = { 0, 1, 0 };
    const uint32_t images[kOutputCount] = { 0, 0, 1 };

    init.disp.cmdBindPipeline(command_buffer_, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline_);
    init.disp.cmdBindDescriptorSets(
        command_buffer_, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline_layout_, 0, 1, &offset_set_, 0, nullptr);

    for (uint32_t i = 0; i < kOutputCount; ++i)
    {
        DispatchData data      = {};
        data.input             = { inputs_[inputs[i]].buffer, 0, VK_WHOLE_SIZE };
        data.output            = { outputs_[i].buffer, 0, VK_WHOLE_SIZE };
        data.image.imageView   = images_[images[i]].view;
        data.image.imageLayout = VK_IMAGE_LAYOUT_GENERAL;
        data.texels            = texel_buffers_[images[i]].view;

        if (i == 1)
        {
            push_descriptors(EntryPoint::kTemplate2KHR, partial_template_, 1, &data);
        }
        else
        {
            push_descriptors(EntryPoint::kTemplateKHR, full_template_, 1, &data);
        }

        init.disp.cmdDispatch(command_buffer_, 1, 1, 1);
        memory_barrier();
    }
}

void App::create_acceleration_structure(const VkAccelerationStructureGeometryKHR& geometry,
                                        VkAccelerationStructureTypeKHR            type,
                                        AccelerationStructure*                    acceleration_structure)
{
    // Every acceleration structure of the test has one geometry with one primitive: a triangle or an instance
    VkAccelerationStructureBuildGeometryInfoKHR build_info = {};
    build_info.sType         = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
    build_info.type          = type;
    build_info.flags         = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;
    build_info.mode          = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
    build_info.geometryCount = 1;
    build_info.pGeometries   = &geometry;

    const uint32_t primitive_count = 1;

    VkAccelerationStructureBuildSizesInfoKHR sizes = {};
    sizes.sType                                    = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;
    init.disp.getAccelerationStructureBuildSizesKHR(
        VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &build_info, &primitive_count, &sizes);

    create_buffer(sizes.accelerationStructureSize,
                  VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                  false,
                  &acceleration_structure->storage);

    VkAccelerationStructureCreateInfoKHR create_info = {};
    create_info.sType                                = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR;
    create_info.buffer                               = acceleration_structure->storage.buffer;
    create_info.size                                 = sizes.accelerationStructureSize;
    create_info.type                                 = type;

    auto result = init.disp.createAccelerationStructureKHR(&create_info, nullptr, &acceleration_structure->handle);
    VERIFY_VK_RESULT("failed to create acceleration structure", result);

    VkPhysicalDeviceAccelerationStructurePropertiesKHR acceleration_structure_properties = {};
    acceleration_structure_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR;

    VkPhysicalDeviceProperties2 properties = {};
    properties.sType                       = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
    properties.pNext                       = &acceleration_structure_properties;
    init.inst_disp.getPhysicalDeviceProperties2(init.physical_device, &properties);

    // The scratch address must be aligned. The buffer has room to round its own address up.
    const VkDeviceSize alignment = acceleration_structure_properties.minAccelerationStructureScratchOffsetAlignment;
    create_buffer(sizes.buildScratchSize + alignment,
                  VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                  false,
                  &acceleration_structure->scratch);
    acceleration_structure->scratch_address = align_up(get_buffer_address(acceleration_structure->scratch), alignment);

    build_info.dstAccelerationStructure  = acceleration_structure->handle;
    build_info.scratchData.deviceAddress = acceleration_structure->scratch_address;

    VkAccelerationStructureBuildRangeInfoKHR range = {};
    range.primitiveCount                           = primitive_count;

    const VkAccelerationStructureBuildRangeInfoKHR* ranges = &range;
    init.disp.cmdBuildAccelerationStructuresKHR(command_buffer_, 1, &build_info, &ranges);
    memory_barrier();
}

void App::destroy_acceleration_structure(AccelerationStructure* acceleration_structure)
{
    init.disp.destroyAccelerationStructureKHR(acceleration_structure->handle, nullptr);
    destroy_buffer(&acceleration_structure->storage);
    destroy_buffer(&acceleration_structure->scratch);
    acceleration_structure->handle = VK_NULL_HANDLE;
}

void App::create_trace_rays_resources()
{
    const VkBufferUsageFlags build_input_usage = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR |
                                                 VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;

    // The rays go down at y = 0.5 and x = 0.5, 1.5, 2.5 and so on. There the triangle is 3.75 wide, so it is hit by
    // four of them.
    const float vertices[3][3] = { { 0.0f, 0.0f, 0.0f }, { 5.0f, 0.0f, 0.0f }, { 0.0f, 2.0f, 0.0f } };
    create_buffer(sizeof(vertices), build_input_usage, true, &vertices_);
    std::memcpy(vertices_.mapped, vertices, sizeof(vertices));

    VkAccelerationStructureGeometryKHR triangle_geometry = {};
    triangle_geometry.sType                              = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
    triangle_geometry.geometryType                       = VK_GEOMETRY_TYPE_TRIANGLES_KHR;
    triangle_geometry.flags                              = VK_GEOMETRY_OPAQUE_BIT_KHR;

    VkAccelerationStructureGeometryTrianglesDataKHR& triangles = triangle_geometry.geometry.triangles;
    triangles.sType                    = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR;
    triangles.vertexFormat             = VK_FORMAT_R32G32B32_SFLOAT;
    triangles.vertexData.deviceAddress = get_buffer_address(vertices_);
    triangles.vertexStride             = sizeof(vertices[0]);
    triangles.maxVertex                = 2;
    triangles.indexType                = VK_INDEX_TYPE_NONE_KHR;
    create_acceleration_structure(triangle_geometry, VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR, &bottom_level_);

    VkAccelerationStructureDeviceAddressInfoKHR address_info = {};
    address_info.sType                 = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR;
    address_info.accelerationStructure = bottom_level_.handle;

    for (uint32_t i = 0; i < kTopLevelCount; ++i)
    {
        // The second top level acceleration structure has the triangle four rays further
        VkAccelerationStructureInstanceKHR instance = {};
        instance.transform.matrix[0][0]             = 1.0f;
        instance.transform.matrix[1][1]             = 1.0f;
        instance.transform.matrix[2][2]             = 1.0f;
        instance.transform.matrix[0][3]             = static_cast<float>(i * 4);
        instance.mask                               = 0xff;
        instance.flags                              = VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR;
        instance.accelerationStructureReference     = init.disp.getAccelerationStructureDeviceAddressKHR(&address_info);
        create_buffer(sizeof(instance), build_input_usage, true, &instances_[i]);
        std::memcpy(instances_[i].mapped, &instance, sizeof(instance));

        VkAccelerationStructureGeometryKHR instance_geometry = {};
        instance_geometry.sType                              = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
        instance_geometry.geometryType                       = VK_GEOMETRY_TYPE_INSTANCES_KHR;
        instance_geometry.flags                              = VK_GEOMETRY_OPAQUE_BIT_KHR;

        VkAccelerationStructureGeometryInstancesDataKHR& instances = instance_geometry.geometry.instances;
        instances.sType              = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR;
        instances.data.deviceAddress = get_buffer_address(instances_[i]);
        create_acceleration_structure(instance_geometry, VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR, &top_levels_[i]);
    }

    for (Buffer& output : outputs_)
    {
        create_buffer(kRayResultsSize, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, true, &output);
    }
}

void App::create_trace_rays_pipeline()
{
    push_set_layout_ = create_set_layout(
        { { 0, VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, 1, VK_SHADER_STAGE_RAYGEN_BIT_KHR, nullptr },
          { 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_RAYGEN_BIT_KHR, nullptr } },
        VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR);
    pipeline_layout_ = create_pipeline_layout({ push_set_layout_ });

    const VkDescriptorUpdateTemplateEntry output_entry = {
        1, 0, 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, offsetof(TraceRaysData, output), 0
    };
    const VkDescriptorUpdateTemplateEntry scene_entry = {
        0, 0, 1, VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, offsetof(TraceRaysData, scene), 0
    };

    full_template_    = create_push_template({ output_entry, scene_entry }, VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR, 0);
    partial_template_ = create_push_template({ output_entry }, VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR, 0);

    const VkShaderStageFlagBits shader_stages[kRayTracingGroupCount] = { VK_SHADER_STAGE_RAYGEN_BIT_KHR,
                                                                         VK_SHADER_STAGE_MISS_BIT_KHR,
                                                                         VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR };

    const uint32_t* const shader_codes[kRayTracingGroupCount] = { kRayGenShader, kMissShader, kClosestHitShader };

    const size_t shader_code_sizes[kRayTracingGroupCount] = { sizeof(kRayGenShader),
                                                              sizeof(kMissShader),
                                                              sizeof(kClosestHitShader) };

    // One shader in each group. The last one is the hit group.
    VkPipelineShaderStageCreateInfo      stages[kRayTracingGroupCount] = {};
    VkRayTracingShaderGroupCreateInfoKHR groups[kRayTracingGroupCount] = {};
    for (uint32_t i = 0; i < kRayTracingGroupCount; ++i)
    {
        stages[i].sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[i].stage  = shader_stages[i];
        stages[i].module = create_shader_module(init.disp, shader_codes[i], shader_code_sizes[i]);
        stages[i].pName  = "main";

        const bool is_hit_group      = shader_stages[i] == VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR;
        groups[i].sType              = VK_STRUCTURE_TYPE_RAY_TRACING_SHADER_GROUP_CREATE_INFO_KHR;
        groups[i].type               = is_hit_group ? VK_RAY_TRACING_SHADER_GROUP_TYPE_TRIANGLES_HIT_GROUP_KHR
                                                    : VK_RAY_TRACING_SHADER_GROUP_TYPE_GENERAL_KHR;
        groups[i].generalShader      = is_hit_group ? VK_SHADER_UNUSED_KHR : i;
        groups[i].closestHitShader   = is_hit_group ? i : VK_SHADER_UNUSED_KHR;
        groups[i].anyHitShader       = VK_SHADER_UNUSED_KHR;
        groups[i].intersectionShader = VK_SHADER_UNUSED_KHR;
    }

    VkRayTracingPipelineCreateInfoKHR pipeline_info = {};
    pipeline_info.sType                             = VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CREATE_INFO_KHR;
    pipeline_info.stageCount                        = kRayTracingGroupCount;
    pipeline_info.pStages                           = stages;
    pipeline_info.groupCount                        = kRayTracingGroupCount;
    pipeline_info.pGroups                           = groups;
    pipeline_info.maxPipelineRayRecursionDepth      = 1;
    pipeline_info.layout                            = pipeline_layout_;

    auto result =
        init.disp.createRayTracingPipelinesKHR(VK_NULL_HANDLE, VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &pipeline_);
    VERIFY_VK_RESULT("failed to create ray tracing pipeline", result);

    for (const VkPipelineShaderStageCreateInfo& stage : stages)
    {
        init.disp.destroyShaderModule(stage.module, nullptr);
    }

    VkPhysicalDeviceRayTracingPipelinePropertiesKHR ray_tracing_properties = {};
    ray_tracing_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_PROPERTIES_KHR;

    VkPhysicalDeviceProperties2 properties = {};
    properties.sType                       = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
    properties.pNext                       = &ray_tracing_properties;
    init.inst_disp.getPhysicalDeviceProperties2(init.physical_device, &properties);

    const uint32_t       handle_size = ray_tracing_properties.shaderGroupHandleSize;
    std::vector<uint8_t> handles(kRayTracingGroupCount * handle_size);
    result = init.disp.getRayTracingShaderGroupHandlesKHR(
        pipeline_, 0, kRayTracingGroupCount, handles.size(), handles.data());
    VERIFY_VK_RESULT("failed to get shader group handles", result);

    // Every region has one record and its address must be aligned. The buffer has room to round its own address up.
    const VkDeviceSize alignment = ray_tracing_properties.shaderGroupBaseAlignment;
    const VkDeviceSize stride    = align_up(handle_size, alignment);
    create_buffer(kRayTracingGroupCount * stride + alignment,
                  VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                  true,
                  &shader_binding_table_);

    const VkDeviceAddress address         = get_buffer_address(shader_binding_table_);
    const VkDeviceAddress aligned_address = align_up(address, alignment);
    uint8_t*              records = static_cast<uint8_t*>(shader_binding_table_.mapped) + (aligned_address - address);
    for (uint32_t i = 0; i < kRayTracingGroupCount; ++i)
    {
        std::memcpy(records + i * stride, handles.data() + i * handle_size, handle_size);
        shader_regions_[i] = { aligned_address + i * stride, stride, stride };
    }
}

void App::record_trace_rays()
{
    // The partial push reads only the output
    const uint32_t scenes[kOutputCount] = { 0, 0, 1 };

    const VkStridedDeviceAddressRegionKHR no_callable_shaders = {};

    init.disp.cmdBindPipeline(command_buffer_, VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR, pipeline_);

    for (uint32_t i = 0; i < kOutputCount; ++i)
    {
        TraceRaysData data = {};
        data.output        = { outputs_[i].buffer, 0, VK_WHOLE_SIZE };
        data.scene         = top_levels_[scenes[i]].handle;

        if (i == 1)
        {
            push_descriptors(EntryPoint::kTemplate2KHR, partial_template_, 0, &data);
        }
        else
        {
            push_descriptors(EntryPoint::kTemplateKHR, full_template_, 0, &data);
        }

        init.disp.cmdTraceRaysKHR(command_buffer_,
                                  &shader_regions_[0],
                                  &shader_regions_[1],
                                  &shader_regions_[2],
                                  &no_callable_shaders,
                                  kRayCount,
                                  1,
                                  1);
        memory_barrier();
    }
}

void App::check_output(uint32_t output, const std::vector<uint32_t>& expected)
{
    VERIFY_CONDITION("an output buffer does not have the expected values",
                     std::memcmp(outputs_[output].mapped, expected.data(), expected.size() * sizeof(uint32_t)) == 0);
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

    // Images are cleared and acceleration structures are built in a command buffer of their own
    begin_command_buffer();

    switch (scenario_)
    {
        case Scenario::kDraw:
            create_draw_resources();
            create_draw_pipeline();
            break;
        case Scenario::kDispatch:
            create_dispatch_resources();
            create_dispatch_pipeline();
            break;
        case Scenario::kTraceRays:
            create_trace_rays_resources();
            create_trace_rays_pipeline();
            break;
    }

    submit_command_buffer();
}

bool App::frame(const int frame_num)
{
    // The outputs start from zero in every frame. The draw scenario does not have any.
    for (Buffer& output : outputs_)
    {
        if (output.mapped != nullptr)
        {
            std::memset(output.mapped, 0, scenario_ == Scenario::kDispatch ? kElementsSize : kRayResultsSize);
        }
    }

    begin_command_buffer();

    switch (scenario_)
    {
        case Scenario::kDraw:
            record_draws();
            break;
        case Scenario::kDispatch:
            record_dispatches();
            break;
        case Scenario::kTraceRays:
            record_trace_rays();
            break;
    }

    submit_command_buffer();

    if (scenario_ == Scenario::kDispatch)
    {
        std::vector<uint32_t> first(kElementCount);
        std::vector<uint32_t> second(kElementCount);
        for (uint32_t i = 0; i < kElementCount; ++i)
        {
            first[i]  = i + kOffset;
            second[i] = i + kElementCount + kOffset;
        }

        check_output(0, first);
        check_output(1, second);
        check_output(2, first);
    }
    else if (scenario_ == Scenario::kTraceRays)
    {
        check_output(0, { 1, 1, 1, 1, 0, 0, 0, 0 });
        check_output(1, { 1, 1, 1, 1, 0, 0, 0, 0 });
        check_output(2, { 0, 0, 0, 0, 1, 1, 1, 1 });
    }

    // With -m rebind the replay patches the shader binding table in the first command buffer that traces rays. This
    // is lost if that command buffer is dumped, so trace rays need a second frame to dump.
    const int frame_count = scenario_ == Scenario::kTraceRays ? 2 : 1;
    return (frame_num + 1) < frame_count;
}

void App::cleanup()
{
    init.disp.destroyCommandPool(command_pool_, nullptr);

    init.disp.destroyPipeline(pipeline_, nullptr);
    init.disp.destroyDescriptorUpdateTemplate(partial_template_, nullptr);
    init.disp.destroyDescriptorUpdateTemplate(full_template_, nullptr);
    init.disp.destroyPipelineLayout(pipeline_layout_, nullptr);
    init.disp.destroyDescriptorSetLayout(push_set_layout_, nullptr);

    // Destroying the null handles of the other scenarios is allowed for everything but the acceleration structures,
    // whose functions are there only when the extension is enabled
    for (Image& image : images_)
    {
        destroy_image(&image);
    }
    for (Buffer& texel_buffer : texel_buffers_)
    {
        destroy_buffer(&texel_buffer);
    }
    for (Buffer& output : outputs_)
    {
        destroy_buffer(&output);
    }

    init.disp.destroyFramebuffer(framebuffer_, nullptr);
    init.disp.destroyRenderPass(render_pass_, nullptr);
    destroy_image(&render_target_);
    init.disp.destroySampler(sampler_, nullptr);
    for (Buffer& uniform : uniforms_)
    {
        destroy_buffer(&uniform);
    }

    init.disp.destroyDescriptorUpdateTemplate(offset_template_, nullptr);
    init.disp.destroyDescriptorPool(descriptor_pool_, nullptr);
    init.disp.destroyDescriptorSetLayout(offset_set_layout_, nullptr);
    destroy_buffer(&offset_);
    for (Buffer& input : inputs_)
    {
        destroy_buffer(&input);
    }

    if (scenario_ == Scenario::kTraceRays)
    {
        for (AccelerationStructure& top_level : top_levels_)
        {
            destroy_acceleration_structure(&top_level);
        }
        destroy_acceleration_structure(&bottom_level_);
    }
    destroy_buffer(&shader_binding_table_);
    for (Buffer& instance : instances_)
    {
        destroy_buffer(&instance);
    }
    destroy_buffer(&vertices_);
}

GFXRECON_END_NAMESPACE(dump_resources_push_descriptors)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
