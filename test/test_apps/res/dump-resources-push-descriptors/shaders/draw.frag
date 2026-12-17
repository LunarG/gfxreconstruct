#version 450

// Every descriptor leaves its own mark in the color: red and green come from the two uniform buffers and blue is the
// sum of the image and the texel buffer

layout(set = 0, binding = 0) uniform Level { vec4 value; } u_levels[2];
layout(set = 0, binding = 1) uniform sampler u_sampler;
layout(set = 0, binding = 2) uniform texture2D u_texture;
layout(set = 0, binding = 3) uniform samplerBuffer u_texels;

layout(location = 0) out vec4 out_color;

void main()
{
    float texture_level = textureLod(sampler2D(u_texture, u_sampler), vec2(0.5), 0.0).r;
    float texel_level   = texelFetch(u_texels, 0).r;

    out_color = vec4(u_levels[0].value.r, u_levels[1].value.r, texture_level + texel_level, 1.0);
}
