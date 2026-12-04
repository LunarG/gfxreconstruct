/*
** Copyright (c) 2018-2023 Valve Corporation
** Copyright (c) 2018-2026 LunarG, Inc.
** Copyright (c) 2023 Advanced Micro Devices, Inc.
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

/*
** This file is generated from the Khronos Vulkan XML API Registry.
**
*/

#include "generated_vulkan_enum_to_json.h"
#include "util/to_string.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)
using util::JsonOptions;
using util::to_hex_fixed_width;

template<typename TFlags, typename ToStringFunctionType>
std::string ExpandFlags(TFlags flags, ToStringFunctionType toString)
{
    if (flags == 0)
    {
        return to_hex_fixed_width(flags);
    }
    uint32_t bit_number = 0;
    bool first = true;
    std::ostringstream ostr;
    while (flags != 0)
    {
        if (flags & 1)
        {
            if (!first) ostr << "|";
            ostr << toString((flags & 1) << bit_number);
            first = false;
        }
        bit_number++;
        flags = flags >> 1;
    }
    return ostr.str();
}


void to_json(nlohmann::ordered_json& jdata, const VkAccessFlagBits2_t& value)
{
    switch (static_cast<VkAccessFlagBits2>(value)) {
        case VK_ACCESS_2_NONE:
            jdata = "VK_ACCESS_2_NONE";
            break;
        case VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT:
            jdata = "VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT";
            break;
        case VK_ACCESS_2_INDEX_READ_BIT:
            jdata = "VK_ACCESS_2_INDEX_READ_BIT";
            break;
        case VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT:
            jdata = "VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT";
            break;
        case VK_ACCESS_2_UNIFORM_READ_BIT:
            jdata = "VK_ACCESS_2_UNIFORM_READ_BIT";
            break;
        case VK_ACCESS_2_INPUT_ATTACHMENT_READ_BIT:
            jdata = "VK_ACCESS_2_INPUT_ATTACHMENT_READ_BIT";
            break;
        case VK_ACCESS_2_SHADER_READ_BIT:
            jdata = "VK_ACCESS_2_SHADER_READ_BIT";
            break;
        case VK_ACCESS_2_SHADER_WRITE_BIT:
            jdata = "VK_ACCESS_2_SHADER_WRITE_BIT";
            break;
        case VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT:
            jdata = "VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT";
            break;
        case VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT:
            jdata = "VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT";
            break;
        case VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT:
            jdata = "VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT";
            break;
        case VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT:
            jdata = "VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT";
            break;
        case VK_ACCESS_2_TRANSFER_READ_BIT:
            jdata = "VK_ACCESS_2_TRANSFER_READ_BIT";
            break;
        case VK_ACCESS_2_TRANSFER_WRITE_BIT:
            jdata = "VK_ACCESS_2_TRANSFER_WRITE_BIT";
            break;
        case VK_ACCESS_2_HOST_READ_BIT:
            jdata = "VK_ACCESS_2_HOST_READ_BIT";
            break;
        case VK_ACCESS_2_HOST_WRITE_BIT:
            jdata = "VK_ACCESS_2_HOST_WRITE_BIT";
            break;
        case VK_ACCESS_2_MEMORY_READ_BIT:
            jdata = "VK_ACCESS_2_MEMORY_READ_BIT";
            break;
        case VK_ACCESS_2_MEMORY_WRITE_BIT:
            jdata = "VK_ACCESS_2_MEMORY_WRITE_BIT";
            break;
        case VK_ACCESS_2_SHADER_SAMPLED_READ_BIT:
            jdata = "VK_ACCESS_2_SHADER_SAMPLED_READ_BIT";
            break;
        case VK_ACCESS_2_SHADER_STORAGE_READ_BIT:
            jdata = "VK_ACCESS_2_SHADER_STORAGE_READ_BIT";
            break;
        case VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT:
            jdata = "VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT";
            break;
        case VK_ACCESS_2_VIDEO_DECODE_READ_BIT_KHR:
            jdata = "VK_ACCESS_2_VIDEO_DECODE_READ_BIT_KHR";
            break;
        case VK_ACCESS_2_VIDEO_DECODE_WRITE_BIT_KHR:
            jdata = "VK_ACCESS_2_VIDEO_DECODE_WRITE_BIT_KHR";
            break;
        case VK_ACCESS_2_SAMPLER_HEAP_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_SAMPLER_HEAP_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_RESOURCE_HEAP_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_RESOURCE_HEAP_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_VIDEO_ENCODE_READ_BIT_KHR:
            jdata = "VK_ACCESS_2_VIDEO_ENCODE_READ_BIT_KHR";
            break;
        case VK_ACCESS_2_VIDEO_ENCODE_WRITE_BIT_KHR:
            jdata = "VK_ACCESS_2_VIDEO_ENCODE_WRITE_BIT_KHR";
            break;
        case VK_ACCESS_2_SHADER_TILE_ATTACHMENT_READ_BIT_QCOM:
            jdata = "VK_ACCESS_2_SHADER_TILE_ATTACHMENT_READ_BIT_QCOM";
            break;
        case VK_ACCESS_2_SHADER_TILE_ATTACHMENT_WRITE_BIT_QCOM:
            jdata = "VK_ACCESS_2_SHADER_TILE_ATTACHMENT_WRITE_BIT_QCOM";
            break;
        case VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT:
            jdata = "VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT";
            break;
        case VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT:
            jdata = "VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT";
            break;
        case VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_COMMAND_PREPROCESS_WRITE_BIT_EXT:
            jdata = "VK_ACCESS_2_COMMAND_PREPROCESS_WRITE_BIT_EXT";
            break;
        case VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR:
            jdata = "VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR";
            break;
        case VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR:
            jdata = "VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR";
            break;
        case VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR:
            jdata = "VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR";
            break;
        case VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT:
            jdata = "VK_ACCESS_2_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT";
            break;
        case VK_ACCESS_2_DESCRIPTOR_BUFFER_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_DESCRIPTOR_BUFFER_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_INVOCATION_MASK_READ_BIT_HUAWEI:
            jdata = "VK_ACCESS_2_INVOCATION_MASK_READ_BIT_HUAWEI";
            break;
        case VK_ACCESS_2_SHADER_BINDING_TABLE_READ_BIT_KHR:
            jdata = "VK_ACCESS_2_SHADER_BINDING_TABLE_READ_BIT_KHR";
            break;
        case VK_ACCESS_2_MICROMAP_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_MICROMAP_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_MICROMAP_WRITE_BIT_EXT:
            jdata = "VK_ACCESS_2_MICROMAP_WRITE_BIT_EXT";
            break;
        case VK_ACCESS_2_OPTICAL_FLOW_READ_BIT_NV:
            jdata = "VK_ACCESS_2_OPTICAL_FLOW_READ_BIT_NV";
            break;
        case VK_ACCESS_2_OPTICAL_FLOW_WRITE_BIT_NV:
            jdata = "VK_ACCESS_2_OPTICAL_FLOW_WRITE_BIT_NV";
            break;
        case VK_ACCESS_2_DATA_GRAPH_READ_BIT_ARM:
            jdata = "VK_ACCESS_2_DATA_GRAPH_READ_BIT_ARM";
            break;
        case VK_ACCESS_2_DATA_GRAPH_WRITE_BIT_ARM:
            jdata = "VK_ACCESS_2_DATA_GRAPH_WRITE_BIT_ARM";
            break;
        case VK_ACCESS_2_MEMORY_DECOMPRESSION_READ_BIT_EXT:
            jdata = "VK_ACCESS_2_MEMORY_DECOMPRESSION_READ_BIT_EXT";
            break;
        case VK_ACCESS_2_MEMORY_DECOMPRESSION_WRITE_BIT_EXT:
            jdata = "VK_ACCESS_2_MEMORY_DECOMPRESSION_WRITE_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkAccessFlagBits2>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccessFlagBits3KHR_t& value)
{
    switch (static_cast<VkAccessFlagBits3KHR>(value)) {
        case VK_ACCESS_3_NONE_KHR:
            jdata = "VK_ACCESS_3_NONE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkAccessFlagBits3KHR>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBufferUsageFlagBits2_t& value)
{
    switch (static_cast<VkBufferUsageFlagBits2>(value)) {
        case VK_BUFFER_USAGE_2_TRANSFER_SRC_BIT:
            jdata = "VK_BUFFER_USAGE_2_TRANSFER_SRC_BIT";
            break;
        case VK_BUFFER_USAGE_2_TRANSFER_DST_BIT:
            jdata = "VK_BUFFER_USAGE_2_TRANSFER_DST_BIT";
            break;
        case VK_BUFFER_USAGE_2_UNIFORM_TEXEL_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_2_UNIFORM_TEXEL_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_2_STORAGE_TEXEL_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_2_STORAGE_TEXEL_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_2_UNIFORM_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_2_UNIFORM_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_2_INDEX_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_2_INDEX_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_2_VERTEX_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_2_VERTEX_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_2_SHADER_DEVICE_ADDRESS_BIT:
            jdata = "VK_BUFFER_USAGE_2_SHADER_DEVICE_ADDRESS_BIT";
            break;
        case VK_BUFFER_USAGE_2_EXECUTION_GRAPH_SCRATCH_BIT_AMDX:
            jdata = "VK_BUFFER_USAGE_2_EXECUTION_GRAPH_SCRATCH_BIT_AMDX";
            break;
        case VK_BUFFER_USAGE_2_DESCRIPTOR_HEAP_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_DESCRIPTOR_HEAP_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_MICROMAP_STORAGE_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_MICROMAP_STORAGE_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_CONDITIONAL_RENDERING_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_CONDITIONAL_RENDERING_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_SHADER_BINDING_TABLE_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_2_SHADER_BINDING_TABLE_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_2_VIDEO_DECODE_DST_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_2_VIDEO_DECODE_DST_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_2_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_COMPRESSED_DATA_DGF1_BIT_AMDX:
            jdata = "VK_BUFFER_USAGE_2_COMPRESSED_DATA_DGF1_BIT_AMDX";
            break;
        case VK_BUFFER_USAGE_2_DATA_GRAPH_FOREIGN_DESCRIPTOR_BIT_ARM:
            jdata = "VK_BUFFER_USAGE_2_DATA_GRAPH_FOREIGN_DESCRIPTOR_BIT_ARM";
            break;
        case VK_BUFFER_USAGE_2_TILE_MEMORY_BIT_QCOM:
            jdata = "VK_BUFFER_USAGE_2_TILE_MEMORY_BIT_QCOM";
            break;
        case VK_BUFFER_USAGE_2_MEMORY_DECOMPRESSION_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_MEMORY_DECOMPRESSION_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_2_PREPROCESS_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_2_PREPROCESS_BUFFER_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkBufferUsageFlagBits2>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelineDispatchFlagBitsARM_t& value)
{
    jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkDataGraphPipelineDispatchFlagBitsARM>(value));
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelineSessionCreateFlagBitsARM_t& value)
{
    switch (static_cast<VkDataGraphPipelineSessionCreateFlagBitsARM>(value)) {
        case VK_DATA_GRAPH_PIPELINE_SESSION_CREATE_PROTECTED_BIT_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_SESSION_CREATE_PROTECTED_BIT_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_SESSION_CREATE_OPTICAL_FLOW_CACHE_BIT_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_SESSION_CREATE_OPTICAL_FLOW_CACHE_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkDataGraphPipelineSessionCreateFlagBitsARM>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFormatFeatureFlagBits2_t& value)
{
    switch (static_cast<VkFormatFeatureFlagBits2>(value)) {
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_BIT";
            break;
        case VK_FORMAT_FEATURE_2_STORAGE_IMAGE_BIT:
            jdata = "VK_FORMAT_FEATURE_2_STORAGE_IMAGE_BIT";
            break;
        case VK_FORMAT_FEATURE_2_STORAGE_IMAGE_ATOMIC_BIT:
            jdata = "VK_FORMAT_FEATURE_2_STORAGE_IMAGE_ATOMIC_BIT";
            break;
        case VK_FORMAT_FEATURE_2_UNIFORM_TEXEL_BUFFER_BIT:
            jdata = "VK_FORMAT_FEATURE_2_UNIFORM_TEXEL_BUFFER_BIT";
            break;
        case VK_FORMAT_FEATURE_2_STORAGE_TEXEL_BUFFER_BIT:
            jdata = "VK_FORMAT_FEATURE_2_STORAGE_TEXEL_BUFFER_BIT";
            break;
        case VK_FORMAT_FEATURE_2_STORAGE_TEXEL_BUFFER_ATOMIC_BIT:
            jdata = "VK_FORMAT_FEATURE_2_STORAGE_TEXEL_BUFFER_ATOMIC_BIT";
            break;
        case VK_FORMAT_FEATURE_2_VERTEX_BUFFER_BIT:
            jdata = "VK_FORMAT_FEATURE_2_VERTEX_BUFFER_BIT";
            break;
        case VK_FORMAT_FEATURE_2_COLOR_ATTACHMENT_BIT:
            jdata = "VK_FORMAT_FEATURE_2_COLOR_ATTACHMENT_BIT";
            break;
        case VK_FORMAT_FEATURE_2_COLOR_ATTACHMENT_BLEND_BIT:
            jdata = "VK_FORMAT_FEATURE_2_COLOR_ATTACHMENT_BLEND_BIT";
            break;
        case VK_FORMAT_FEATURE_2_DEPTH_STENCIL_ATTACHMENT_BIT:
            jdata = "VK_FORMAT_FEATURE_2_DEPTH_STENCIL_ATTACHMENT_BIT";
            break;
        case VK_FORMAT_FEATURE_2_BLIT_SRC_BIT:
            jdata = "VK_FORMAT_FEATURE_2_BLIT_SRC_BIT";
            break;
        case VK_FORMAT_FEATURE_2_BLIT_DST_BIT:
            jdata = "VK_FORMAT_FEATURE_2_BLIT_DST_BIT";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_LINEAR_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_LINEAR_BIT";
            break;
        case VK_FORMAT_FEATURE_2_TRANSFER_SRC_BIT:
            jdata = "VK_FORMAT_FEATURE_2_TRANSFER_SRC_BIT";
            break;
        case VK_FORMAT_FEATURE_2_TRANSFER_DST_BIT:
            jdata = "VK_FORMAT_FEATURE_2_TRANSFER_DST_BIT";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_MINMAX_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_MINMAX_BIT";
            break;
        case VK_FORMAT_FEATURE_2_MIDPOINT_CHROMA_SAMPLES_BIT:
            jdata = "VK_FORMAT_FEATURE_2_MIDPOINT_CHROMA_SAMPLES_BIT";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_LINEAR_FILTER_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_LINEAR_FILTER_BIT";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_SEPARATE_RECONSTRUCTION_FILTER_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_SEPARATE_RECONSTRUCTION_FILTER_BIT";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_BIT";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_FORCEABLE_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_FORCEABLE_BIT";
            break;
        case VK_FORMAT_FEATURE_2_DISJOINT_BIT:
            jdata = "VK_FORMAT_FEATURE_2_DISJOINT_BIT";
            break;
        case VK_FORMAT_FEATURE_2_COSITED_CHROMA_SAMPLES_BIT:
            jdata = "VK_FORMAT_FEATURE_2_COSITED_CHROMA_SAMPLES_BIT";
            break;
        case VK_FORMAT_FEATURE_2_STORAGE_READ_WITHOUT_FORMAT_BIT:
            jdata = "VK_FORMAT_FEATURE_2_STORAGE_READ_WITHOUT_FORMAT_BIT";
            break;
        case VK_FORMAT_FEATURE_2_STORAGE_WRITE_WITHOUT_FORMAT_BIT:
            jdata = "VK_FORMAT_FEATURE_2_STORAGE_WRITE_WITHOUT_FORMAT_BIT";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_DEPTH_COMPARISON_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_DEPTH_COMPARISON_BIT";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_CUBIC_BIT:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_CUBIC_BIT";
            break;
        case VK_FORMAT_FEATURE_2_HOST_IMAGE_TRANSFER_BIT:
            jdata = "VK_FORMAT_FEATURE_2_HOST_IMAGE_TRANSFER_BIT";
            break;
        case VK_FORMAT_FEATURE_2_VIDEO_DECODE_OUTPUT_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_VIDEO_DECODE_OUTPUT_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_VIDEO_DECODE_DPB_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_VIDEO_DECODE_DPB_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_FRAGMENT_DENSITY_MAP_BIT_EXT:
            jdata = "VK_FORMAT_FEATURE_2_FRAGMENT_DENSITY_MAP_BIT_EXT";
            break;
        case VK_FORMAT_FEATURE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_VIDEO_ENCODE_INPUT_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_VIDEO_ENCODE_INPUT_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_VIDEO_ENCODE_DPB_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_VIDEO_ENCODE_DPB_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_BLOCK_MATCHING_SXD_BIT_QCOM:
            jdata = "VK_FORMAT_FEATURE_2_BLOCK_MATCHING_SXD_BIT_QCOM";
            break;
        case VK_FORMAT_FEATURE_2_ACCELERATION_STRUCTURE_RADIUS_BUFFER_BIT_NV:
            jdata = "VK_FORMAT_FEATURE_2_ACCELERATION_STRUCTURE_RADIUS_BUFFER_BIT_NV";
            break;
        case VK_FORMAT_FEATURE_2_LINEAR_COLOR_ATTACHMENT_BIT_NV:
            jdata = "VK_FORMAT_FEATURE_2_LINEAR_COLOR_ATTACHMENT_BIT_NV";
            break;
        case VK_FORMAT_FEATURE_2_WEIGHT_IMAGE_BIT_QCOM:
            jdata = "VK_FORMAT_FEATURE_2_WEIGHT_IMAGE_BIT_QCOM";
            break;
        case VK_FORMAT_FEATURE_2_WEIGHT_SAMPLED_IMAGE_BIT_QCOM:
            jdata = "VK_FORMAT_FEATURE_2_WEIGHT_SAMPLED_IMAGE_BIT_QCOM";
            break;
        case VK_FORMAT_FEATURE_2_BLOCK_MATCHING_BIT_QCOM:
            jdata = "VK_FORMAT_FEATURE_2_BLOCK_MATCHING_BIT_QCOM";
            break;
        case VK_FORMAT_FEATURE_2_BOX_FILTER_SAMPLED_BIT_QCOM:
            jdata = "VK_FORMAT_FEATURE_2_BOX_FILTER_SAMPLED_BIT_QCOM";
            break;
        case VK_FORMAT_FEATURE_2_TENSOR_SHADER_BIT_ARM:
            jdata = "VK_FORMAT_FEATURE_2_TENSOR_SHADER_BIT_ARM";
            break;
        case VK_FORMAT_FEATURE_2_TENSOR_IMAGE_ALIASING_BIT_ARM:
            jdata = "VK_FORMAT_FEATURE_2_TENSOR_IMAGE_ALIASING_BIT_ARM";
            break;
        case VK_FORMAT_FEATURE_2_OPTICAL_FLOW_IMAGE_BIT_NV:
            jdata = "VK_FORMAT_FEATURE_2_OPTICAL_FLOW_IMAGE_BIT_NV";
            break;
        case VK_FORMAT_FEATURE_2_OPTICAL_FLOW_VECTOR_BIT_NV:
            jdata = "VK_FORMAT_FEATURE_2_OPTICAL_FLOW_VECTOR_BIT_NV";
            break;
        case VK_FORMAT_FEATURE_2_OPTICAL_FLOW_COST_BIT_NV:
            jdata = "VK_FORMAT_FEATURE_2_OPTICAL_FLOW_COST_BIT_NV";
            break;
        case VK_FORMAT_FEATURE_2_TENSOR_DATA_GRAPH_BIT_ARM:
            jdata = "VK_FORMAT_FEATURE_2_TENSOR_DATA_GRAPH_BIT_ARM";
            break;
        case VK_FORMAT_FEATURE_2_COPY_IMAGE_INDIRECT_DST_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_COPY_IMAGE_INDIRECT_DST_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_LINEAR_2D_BIT_IMG:
            jdata = "VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_LINEAR_2D_BIT_IMG";
            break;
        case VK_FORMAT_FEATURE_2_DEPTH_COPY_ON_COMPUTE_QUEUE_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_DEPTH_COPY_ON_COMPUTE_QUEUE_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_DEPTH_COPY_ON_TRANSFER_QUEUE_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_DEPTH_COPY_ON_TRANSFER_QUEUE_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_STENCIL_COPY_ON_COMPUTE_QUEUE_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_STENCIL_COPY_ON_COMPUTE_QUEUE_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_STENCIL_COPY_ON_TRANSFER_QUEUE_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_2_STENCIL_COPY_ON_TRANSFER_QUEUE_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_IMAGE_BIT_ARM:
            jdata = "VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_IMAGE_BIT_ARM";
            break;
        case VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_VECTOR_BIT_ARM:
            jdata = "VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_VECTOR_BIT_ARM";
            break;
        case VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_COST_BIT_ARM:
            jdata = "VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_COST_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkFormatFeatureFlagBits2>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFormatFeatureFlagBits4KHR_t& value)
{
    jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkFormatFeatureFlagBits4KHR>(value));
}

void to_json(nlohmann::ordered_json& jdata, const VkImageCreateFlagBits2KHR_t& value)
{
    switch (static_cast<VkImageCreateFlagBits2KHR>(value)) {
        case VK_IMAGE_CREATE_2_SPARSE_BINDING_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_SPARSE_BINDING_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_SPARSE_RESIDENCY_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_SPARSE_RESIDENCY_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_SPARSE_ALIASED_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_SPARSE_ALIASED_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_MUTABLE_FORMAT_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_MUTABLE_FORMAT_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_CUBE_COMPATIBLE_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_CUBE_COMPATIBLE_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_2D_ARRAY_COMPATIBLE_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_2D_ARRAY_COMPATIBLE_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_EXTENDED_USAGE_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_EXTENDED_USAGE_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_DISJOINT_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_DISJOINT_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_ALIAS_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_ALIAS_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_PROTECTED_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_PROTECTED_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_2_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_2_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_2_CORNER_SAMPLED_BIT_NV:
            jdata = "VK_IMAGE_CREATE_2_CORNER_SAMPLED_BIT_NV";
            break;
        case VK_IMAGE_CREATE_2_SUBSAMPLED_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_2_SUBSAMPLED_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_2_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_2_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_2_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_2_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_2_2D_VIEW_COMPATIBLE_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_2_2D_VIEW_COMPATIBLE_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_2_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_2_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_2_VIDEO_PROFILE_INDEPENDENT_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_2_VIDEO_PROFILE_INDEPENDENT_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkImageCreateFlagBits2KHR>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageUsageFlagBits2KHR_t& value)
{
    switch (static_cast<VkImageUsageFlagBits2KHR>(value)) {
        case VK_IMAGE_USAGE_2_TRANSFER_SRC_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_TRANSFER_SRC_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_TRANSFER_DST_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_TRANSFER_DST_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_SAMPLED_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_SAMPLED_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_STORAGE_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_STORAGE_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_COLOR_ATTACHMENT_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_COLOR_ATTACHMENT_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_DEPTH_STENCIL_ATTACHMENT_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_DEPTH_STENCIL_ATTACHMENT_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_TRANSIENT_ATTACHMENT_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_TRANSIENT_ATTACHMENT_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_INPUT_ATTACHMENT_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_INPUT_ATTACHMENT_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_FRAGMENT_DENSITY_MAP_BIT_EXT:
            jdata = "VK_IMAGE_USAGE_2_FRAGMENT_DENSITY_MAP_BIT_EXT";
            break;
        case VK_IMAGE_USAGE_2_VIDEO_DECODE_DST_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_VIDEO_DECODE_DST_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_VIDEO_DECODE_DPB_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_VIDEO_DECODE_DPB_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_VIDEO_ENCODE_DPB_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_VIDEO_ENCODE_DPB_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_INVOCATION_MASK_BIT_HUAWEI:
            jdata = "VK_IMAGE_USAGE_2_INVOCATION_MASK_BIT_HUAWEI";
            break;
        case VK_IMAGE_USAGE_2_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
            jdata = "VK_IMAGE_USAGE_2_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT";
            break;
        case VK_IMAGE_USAGE_2_SAMPLE_WEIGHT_BIT_QCOM:
            jdata = "VK_IMAGE_USAGE_2_SAMPLE_WEIGHT_BIT_QCOM";
            break;
        case VK_IMAGE_USAGE_2_SAMPLE_BLOCK_MATCH_BIT_QCOM:
            jdata = "VK_IMAGE_USAGE_2_SAMPLE_BLOCK_MATCH_BIT_QCOM";
            break;
        case VK_IMAGE_USAGE_2_HOST_TRANSFER_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_HOST_TRANSFER_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_TENSOR_ALIASING_BIT_ARM:
            jdata = "VK_IMAGE_USAGE_2_TENSOR_ALIASING_BIT_ARM";
            break;
        case VK_IMAGE_USAGE_2_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_2_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_2_TILE_MEMORY_BIT_QCOM:
            jdata = "VK_IMAGE_USAGE_2_TILE_MEMORY_BIT_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkImageUsageFlagBits2KHR>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryDecompressionMethodFlagBitsEXT_t& value)
{
    switch (static_cast<VkMemoryDecompressionMethodFlagBitsEXT>(value)) {
        case VK_MEMORY_DECOMPRESSION_METHOD_GDEFLATE_1_0_BIT_EXT:
            jdata = "VK_MEMORY_DECOMPRESSION_METHOD_GDEFLATE_1_0_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkMemoryDecompressionMethodFlagBitsEXT>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPhysicalDeviceSchedulingControlsFlagBitsARM_t& value)
{
    switch (static_cast<VkPhysicalDeviceSchedulingControlsFlagBitsARM>(value)) {
        case VK_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_SHADER_CORE_COUNT_ARM:
            jdata = "VK_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_SHADER_CORE_COUNT_ARM";
            break;
        case VK_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_DISPATCH_PARAMETERS_ARM:
            jdata = "VK_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_DISPATCH_PARAMETERS_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkPhysicalDeviceSchedulingControlsFlagBitsARM>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCreateFlagBits2_t& value)
{
    switch (static_cast<VkPipelineCreateFlagBits2>(value)) {
        case VK_PIPELINE_CREATE_2_DISABLE_OPTIMIZATION_BIT:
            jdata = "VK_PIPELINE_CREATE_2_DISABLE_OPTIMIZATION_BIT";
            break;
        case VK_PIPELINE_CREATE_2_ALLOW_DERIVATIVES_BIT:
            jdata = "VK_PIPELINE_CREATE_2_ALLOW_DERIVATIVES_BIT";
            break;
        case VK_PIPELINE_CREATE_2_DERIVATIVE_BIT:
            jdata = "VK_PIPELINE_CREATE_2_DERIVATIVE_BIT";
            break;
        case VK_PIPELINE_CREATE_2_VIEW_INDEX_FROM_DEVICE_INDEX_BIT:
            jdata = "VK_PIPELINE_CREATE_2_VIEW_INDEX_FROM_DEVICE_INDEX_BIT";
            break;
        case VK_PIPELINE_CREATE_2_DISPATCH_BASE_BIT:
            jdata = "VK_PIPELINE_CREATE_2_DISPATCH_BASE_BIT";
            break;
        case VK_PIPELINE_CREATE_2_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT:
            jdata = "VK_PIPELINE_CREATE_2_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT";
            break;
        case VK_PIPELINE_CREATE_2_EARLY_RETURN_ON_FAILURE_BIT:
            jdata = "VK_PIPELINE_CREATE_2_EARLY_RETURN_ON_FAILURE_BIT";
            break;
        case VK_PIPELINE_CREATE_2_NO_PROTECTED_ACCESS_BIT:
            jdata = "VK_PIPELINE_CREATE_2_NO_PROTECTED_ACCESS_BIT";
            break;
        case VK_PIPELINE_CREATE_2_PROTECTED_ACCESS_ONLY_BIT:
            jdata = "VK_PIPELINE_CREATE_2_PROTECTED_ACCESS_ONLY_BIT";
            break;
        case VK_PIPELINE_CREATE_2_EXECUTION_GRAPH_BIT_AMDX:
            jdata = "VK_PIPELINE_CREATE_2_EXECUTION_GRAPH_BIT_AMDX";
            break;
        case VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_SPHERES_AND_LINEAR_SWEPT_SPHERES_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_SPHERES_AND_LINEAR_SWEPT_SPHERES_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_2_ENABLE_LEGACY_DITHERING_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_ENABLE_LEGACY_DITHERING_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_DEFER_COMPILE_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_2_DEFER_COMPILE_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_2_CAPTURE_STATISTICS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_CAPTURE_STATISTICS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_LINK_TIME_OPTIMIZATION_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_LINK_TIME_OPTIMIZATION_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_LIBRARY_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_LIBRARY_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_AABBS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_AABBS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MOTION_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MOTION_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_2_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_DISALLOW_OPACITY_MICROMAP_BIT_ARM:
            jdata = "VK_PIPELINE_CREATE_2_DISALLOW_OPACITY_MICROMAP_BIT_ARM";
            break;
        case VK_PIPELINE_CREATE_2_INSTRUMENT_SHADERS_BIT_ARM:
            jdata = "VK_PIPELINE_CREATE_2_INSTRUMENT_SHADERS_BIT_ARM";
            break;
        case VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE:
            jdata = "VK_PIPELINE_CREATE_2_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_2_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_2_64_BIT_INDEXING_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_2_64_BIT_INDEXING_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MULTI_LEVEL_ACCELERATION_STRUCTURES_BIT_AMDX:
            jdata = "VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MULTI_LEVEL_ACCELERATION_STRUCTURES_BIT_AMDX";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkPipelineCreateFlagBits2>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineStageFlagBits2_t& value)
{
    switch (static_cast<VkPipelineStageFlagBits2>(value)) {
        case VK_PIPELINE_STAGE_2_NONE:
            jdata = "VK_PIPELINE_STAGE_2_NONE";
            break;
        case VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT:
            jdata = "VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT";
            break;
        case VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT:
            jdata = "VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT";
            break;
        case VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT:
            jdata = "VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT";
            break;
        case VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_2_TESSELLATION_EVALUATION_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_2_TESSELLATION_EVALUATION_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT:
            jdata = "VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT";
            break;
        case VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT:
            jdata = "VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT";
            break;
        case VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT:
            jdata = "VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT";
            break;
        case VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT:
            jdata = "VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT";
            break;
        case VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT:
            jdata = "VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT";
            break;
        case VK_PIPELINE_STAGE_2_HOST_BIT:
            jdata = "VK_PIPELINE_STAGE_2_HOST_BIT";
            break;
        case VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT:
            jdata = "VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT";
            break;
        case VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT:
            jdata = "VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT";
            break;
        case VK_PIPELINE_STAGE_2_COPY_BIT:
            jdata = "VK_PIPELINE_STAGE_2_COPY_BIT";
            break;
        case VK_PIPELINE_STAGE_2_RESOLVE_BIT:
            jdata = "VK_PIPELINE_STAGE_2_RESOLVE_BIT";
            break;
        case VK_PIPELINE_STAGE_2_BLIT_BIT:
            jdata = "VK_PIPELINE_STAGE_2_BLIT_BIT";
            break;
        case VK_PIPELINE_STAGE_2_CLEAR_BIT:
            jdata = "VK_PIPELINE_STAGE_2_CLEAR_BIT";
            break;
        case VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT:
            jdata = "VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT";
            break;
        case VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT:
            jdata = "VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT";
            break;
        case VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT:
            jdata = "VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT";
            break;
        case VK_PIPELINE_STAGE_2_VIDEO_DECODE_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_2_VIDEO_DECODE_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_2_VIDEO_ENCODE_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_2_VIDEO_ENCODE_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_2_FRAGMENT_DENSITY_PROCESS_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_FRAGMENT_DENSITY_PROCESS_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_2_TASK_SHADER_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_TASK_SHADER_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_2_MESH_SHADER_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_MESH_SHADER_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_2_SUBPASS_SHADER_BIT_HUAWEI:
            jdata = "VK_PIPELINE_STAGE_2_SUBPASS_SHADER_BIT_HUAWEI";
            break;
        case VK_PIPELINE_STAGE_2_INVOCATION_MASK_BIT_HUAWEI:
            jdata = "VK_PIPELINE_STAGE_2_INVOCATION_MASK_BIT_HUAWEI";
            break;
        case VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_2_MICROMAP_BUILD_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_MICROMAP_BUILD_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_2_CLUSTER_CULLING_SHADER_BIT_HUAWEI:
            jdata = "VK_PIPELINE_STAGE_2_CLUSTER_CULLING_SHADER_BIT_HUAWEI";
            break;
        case VK_PIPELINE_STAGE_2_OPTICAL_FLOW_BIT_NV:
            jdata = "VK_PIPELINE_STAGE_2_OPTICAL_FLOW_BIT_NV";
            break;
        case VK_PIPELINE_STAGE_2_DATA_GRAPH_BIT_ARM:
            jdata = "VK_PIPELINE_STAGE_2_DATA_GRAPH_BIT_ARM";
            break;
        case VK_PIPELINE_STAGE_2_COPY_INDIRECT_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_2_COPY_INDIRECT_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_2_MEMORY_DECOMPRESSION_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_MEMORY_DECOMPRESSION_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_2_CONVERT_COOPERATIVE_VECTOR_MATRIX_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_2_CONVERT_COOPERATIVE_VECTOR_MATRIX_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkPipelineStageFlagBits2>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkTensorCreateFlagBitsARM_t& value)
{
    switch (static_cast<VkTensorCreateFlagBitsARM>(value)) {
        case VK_TENSOR_CREATE_MUTABLE_FORMAT_BIT_ARM:
            jdata = "VK_TENSOR_CREATE_MUTABLE_FORMAT_BIT_ARM";
            break;
        case VK_TENSOR_CREATE_PROTECTED_BIT_ARM:
            jdata = "VK_TENSOR_CREATE_PROTECTED_BIT_ARM";
            break;
        case VK_TENSOR_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_ARM:
            jdata = "VK_TENSOR_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_ARM";
            break;
        case VK_TENSOR_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_ARM:
            jdata = "VK_TENSOR_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkTensorCreateFlagBitsARM>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkTensorUsageFlagBitsARM_t& value)
{
    switch (static_cast<VkTensorUsageFlagBitsARM>(value)) {
        case VK_TENSOR_USAGE_SHADER_BIT_ARM:
            jdata = "VK_TENSOR_USAGE_SHADER_BIT_ARM";
            break;
        case VK_TENSOR_USAGE_TRANSFER_SRC_BIT_ARM:
            jdata = "VK_TENSOR_USAGE_TRANSFER_SRC_BIT_ARM";
            break;
        case VK_TENSOR_USAGE_TRANSFER_DST_BIT_ARM:
            jdata = "VK_TENSOR_USAGE_TRANSFER_DST_BIT_ARM";
            break;
        case VK_TENSOR_USAGE_IMAGE_ALIASING_BIT_ARM:
            jdata = "VK_TENSOR_USAGE_IMAGE_ALIASING_BIT_ARM";
            break;
        case VK_TENSOR_USAGE_DATA_GRAPH_BIT_ARM:
            jdata = "VK_TENSOR_USAGE_DATA_GRAPH_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkTensorUsageFlagBitsARM>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkTensorViewCreateFlagBitsARM_t& value)
{
    switch (static_cast<VkTensorViewCreateFlagBitsARM>(value)) {
        case VK_TENSOR_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_ARM:
            jdata = "VK_TENSOR_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(static_cast<VkTensorViewCreateFlagBitsARM>(value));
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureCreateFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkAccelerationStructureCreateFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkAccelerationStructureCreateFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_ACCELERATION_STRUCTURE_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_KHR:
                return std::string("VK_ACCELERATION_STRUCTURE_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_KHR");
            case VK_ACCELERATION_STRUCTURE_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
                return std::string("VK_ACCELERATION_STRUCTURE_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT");
            case VK_ACCELERATION_STRUCTURE_CREATE_MOTION_BIT_NV:
                return std::string("VK_ACCELERATION_STRUCTURE_CREATE_MOTION_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureMotionInfoFlagsNV_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkAccelerationStructureMotionInfoFlagsNV>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureMotionInstanceFlagsNV_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkAccelerationStructureMotionInstanceFlagsNV>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkAccessFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkAccessFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkAccessFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_ACCESS_INDIRECT_COMMAND_READ_BIT:
                return std::string("VK_ACCESS_INDIRECT_COMMAND_READ_BIT");
            case VK_ACCESS_INDEX_READ_BIT:
                return std::string("VK_ACCESS_INDEX_READ_BIT");
            case VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT:
                return std::string("VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT");
            case VK_ACCESS_UNIFORM_READ_BIT:
                return std::string("VK_ACCESS_UNIFORM_READ_BIT");
            case VK_ACCESS_INPUT_ATTACHMENT_READ_BIT:
                return std::string("VK_ACCESS_INPUT_ATTACHMENT_READ_BIT");
            case VK_ACCESS_SHADER_READ_BIT:
                return std::string("VK_ACCESS_SHADER_READ_BIT");
            case VK_ACCESS_SHADER_WRITE_BIT:
                return std::string("VK_ACCESS_SHADER_WRITE_BIT");
            case VK_ACCESS_COLOR_ATTACHMENT_READ_BIT:
                return std::string("VK_ACCESS_COLOR_ATTACHMENT_READ_BIT");
            case VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT:
                return std::string("VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT");
            case VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT:
                return std::string("VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT");
            case VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT:
                return std::string("VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT");
            case VK_ACCESS_TRANSFER_READ_BIT:
                return std::string("VK_ACCESS_TRANSFER_READ_BIT");
            case VK_ACCESS_TRANSFER_WRITE_BIT:
                return std::string("VK_ACCESS_TRANSFER_WRITE_BIT");
            case VK_ACCESS_HOST_READ_BIT:
                return std::string("VK_ACCESS_HOST_READ_BIT");
            case VK_ACCESS_HOST_WRITE_BIT:
                return std::string("VK_ACCESS_HOST_WRITE_BIT");
            case VK_ACCESS_MEMORY_READ_BIT:
                return std::string("VK_ACCESS_MEMORY_READ_BIT");
            case VK_ACCESS_MEMORY_WRITE_BIT:
                return std::string("VK_ACCESS_MEMORY_WRITE_BIT");
            case VK_ACCESS_NONE:
                return std::string("VK_ACCESS_NONE");
            case VK_ACCESS_TRANSFORM_FEEDBACK_WRITE_BIT_EXT:
                return std::string("VK_ACCESS_TRANSFORM_FEEDBACK_WRITE_BIT_EXT");
            case VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT:
                return std::string("VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT");
            case VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT:
                return std::string("VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT");
            case VK_ACCESS_CONDITIONAL_RENDERING_READ_BIT_EXT:
                return std::string("VK_ACCESS_CONDITIONAL_RENDERING_READ_BIT_EXT");
            case VK_ACCESS_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT:
                return std::string("VK_ACCESS_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT");
            case VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR:
                return std::string("VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR");
            case VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR:
                return std::string("VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR");
            case VK_ACCESS_FRAGMENT_DENSITY_MAP_READ_BIT_EXT:
                return std::string("VK_ACCESS_FRAGMENT_DENSITY_MAP_READ_BIT_EXT");
            case VK_ACCESS_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR:
                return std::string("VK_ACCESS_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR");
            case VK_ACCESS_COMMAND_PREPROCESS_READ_BIT_EXT:
                return std::string("VK_ACCESS_COMMAND_PREPROCESS_READ_BIT_EXT");
            case VK_ACCESS_COMMAND_PREPROCESS_WRITE_BIT_EXT:
                return std::string("VK_ACCESS_COMMAND_PREPROCESS_WRITE_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkAccessFlags2_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkAccessFlags2>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkAccessFlags2>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_ACCESS_2_NONE:
                return std::string("VK_ACCESS_2_NONE");
            case VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT:
                return std::string("VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT");
            case VK_ACCESS_2_INDEX_READ_BIT:
                return std::string("VK_ACCESS_2_INDEX_READ_BIT");
            case VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT:
                return std::string("VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT");
            case VK_ACCESS_2_UNIFORM_READ_BIT:
                return std::string("VK_ACCESS_2_UNIFORM_READ_BIT");
            case VK_ACCESS_2_INPUT_ATTACHMENT_READ_BIT:
                return std::string("VK_ACCESS_2_INPUT_ATTACHMENT_READ_BIT");
            case VK_ACCESS_2_SHADER_READ_BIT:
                return std::string("VK_ACCESS_2_SHADER_READ_BIT");
            case VK_ACCESS_2_SHADER_WRITE_BIT:
                return std::string("VK_ACCESS_2_SHADER_WRITE_BIT");
            case VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT:
                return std::string("VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT");
            case VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT:
                return std::string("VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT");
            case VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT:
                return std::string("VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT");
            case VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT:
                return std::string("VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT");
            case VK_ACCESS_2_TRANSFER_READ_BIT:
                return std::string("VK_ACCESS_2_TRANSFER_READ_BIT");
            case VK_ACCESS_2_TRANSFER_WRITE_BIT:
                return std::string("VK_ACCESS_2_TRANSFER_WRITE_BIT");
            case VK_ACCESS_2_HOST_READ_BIT:
                return std::string("VK_ACCESS_2_HOST_READ_BIT");
            case VK_ACCESS_2_HOST_WRITE_BIT:
                return std::string("VK_ACCESS_2_HOST_WRITE_BIT");
            case VK_ACCESS_2_MEMORY_READ_BIT:
                return std::string("VK_ACCESS_2_MEMORY_READ_BIT");
            case VK_ACCESS_2_MEMORY_WRITE_BIT:
                return std::string("VK_ACCESS_2_MEMORY_WRITE_BIT");
            case VK_ACCESS_2_SHADER_SAMPLED_READ_BIT:
                return std::string("VK_ACCESS_2_SHADER_SAMPLED_READ_BIT");
            case VK_ACCESS_2_SHADER_STORAGE_READ_BIT:
                return std::string("VK_ACCESS_2_SHADER_STORAGE_READ_BIT");
            case VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT:
                return std::string("VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT");
            case VK_ACCESS_2_VIDEO_DECODE_READ_BIT_KHR:
                return std::string("VK_ACCESS_2_VIDEO_DECODE_READ_BIT_KHR");
            case VK_ACCESS_2_VIDEO_DECODE_WRITE_BIT_KHR:
                return std::string("VK_ACCESS_2_VIDEO_DECODE_WRITE_BIT_KHR");
            case VK_ACCESS_2_SAMPLER_HEAP_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_SAMPLER_HEAP_READ_BIT_EXT");
            case VK_ACCESS_2_RESOURCE_HEAP_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_RESOURCE_HEAP_READ_BIT_EXT");
            case VK_ACCESS_2_VIDEO_ENCODE_READ_BIT_KHR:
                return std::string("VK_ACCESS_2_VIDEO_ENCODE_READ_BIT_KHR");
            case VK_ACCESS_2_VIDEO_ENCODE_WRITE_BIT_KHR:
                return std::string("VK_ACCESS_2_VIDEO_ENCODE_WRITE_BIT_KHR");
            case VK_ACCESS_2_SHADER_TILE_ATTACHMENT_READ_BIT_QCOM:
                return std::string("VK_ACCESS_2_SHADER_TILE_ATTACHMENT_READ_BIT_QCOM");
            case VK_ACCESS_2_SHADER_TILE_ATTACHMENT_WRITE_BIT_QCOM:
                return std::string("VK_ACCESS_2_SHADER_TILE_ATTACHMENT_WRITE_BIT_QCOM");
            case VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT:
                return std::string("VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT");
            case VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT");
            case VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT:
                return std::string("VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT");
            case VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT");
            case VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT");
            case VK_ACCESS_2_COMMAND_PREPROCESS_WRITE_BIT_EXT:
                return std::string("VK_ACCESS_2_COMMAND_PREPROCESS_WRITE_BIT_EXT");
            case VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR:
                return std::string("VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR");
            case VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR:
                return std::string("VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR");
            case VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR:
                return std::string("VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR");
            case VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT");
            case VK_ACCESS_2_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT:
                return std::string("VK_ACCESS_2_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT");
            case VK_ACCESS_2_DESCRIPTOR_BUFFER_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_DESCRIPTOR_BUFFER_READ_BIT_EXT");
            case VK_ACCESS_2_INVOCATION_MASK_READ_BIT_HUAWEI:
                return std::string("VK_ACCESS_2_INVOCATION_MASK_READ_BIT_HUAWEI");
            case VK_ACCESS_2_SHADER_BINDING_TABLE_READ_BIT_KHR:
                return std::string("VK_ACCESS_2_SHADER_BINDING_TABLE_READ_BIT_KHR");
            case VK_ACCESS_2_MICROMAP_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_MICROMAP_READ_BIT_EXT");
            case VK_ACCESS_2_MICROMAP_WRITE_BIT_EXT:
                return std::string("VK_ACCESS_2_MICROMAP_WRITE_BIT_EXT");
            case VK_ACCESS_2_OPTICAL_FLOW_READ_BIT_NV:
                return std::string("VK_ACCESS_2_OPTICAL_FLOW_READ_BIT_NV");
            case VK_ACCESS_2_OPTICAL_FLOW_WRITE_BIT_NV:
                return std::string("VK_ACCESS_2_OPTICAL_FLOW_WRITE_BIT_NV");
            case VK_ACCESS_2_DATA_GRAPH_READ_BIT_ARM:
                return std::string("VK_ACCESS_2_DATA_GRAPH_READ_BIT_ARM");
            case VK_ACCESS_2_DATA_GRAPH_WRITE_BIT_ARM:
                return std::string("VK_ACCESS_2_DATA_GRAPH_WRITE_BIT_ARM");
            case VK_ACCESS_2_MEMORY_DECOMPRESSION_READ_BIT_EXT:
                return std::string("VK_ACCESS_2_MEMORY_DECOMPRESSION_READ_BIT_EXT");
            case VK_ACCESS_2_MEMORY_DECOMPRESSION_WRITE_BIT_EXT:
                return std::string("VK_ACCESS_2_MEMORY_DECOMPRESSION_WRITE_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkAccessFlags3KHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkAccessFlags3KHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkAccessFlags3KHR>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_ACCESS_3_NONE_KHR:
                return std::string("VK_ACCESS_3_NONE_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkAcquireProfilingLockFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkAcquireProfilingLockFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkAddressCommandFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkAddressCommandFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkAddressCommandFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_ADDRESS_COMMAND_PROTECTED_BIT_KHR:
                return std::string("VK_ADDRESS_COMMAND_PROTECTED_BIT_KHR");
            case VK_ADDRESS_COMMAND_FULLY_BOUND_BIT_KHR:
                return std::string("VK_ADDRESS_COMMAND_FULLY_BOUND_BIT_KHR");
            case VK_ADDRESS_COMMAND_STORAGE_BUFFER_USAGE_BIT_KHR:
                return std::string("VK_ADDRESS_COMMAND_STORAGE_BUFFER_USAGE_BIT_KHR");
            case VK_ADDRESS_COMMAND_UNKNOWN_STORAGE_BUFFER_USAGE_BIT_KHR:
                return std::string("VK_ADDRESS_COMMAND_UNKNOWN_STORAGE_BUFFER_USAGE_BIT_KHR");
            case VK_ADDRESS_COMMAND_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR:
                return std::string("VK_ADDRESS_COMMAND_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR");
            case VK_ADDRESS_COMMAND_UNKNOWN_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR:
                return std::string("VK_ADDRESS_COMMAND_UNKNOWN_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkAddressCopyFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkAddressCopyFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkAddressCopyFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_ADDRESS_COPY_DEVICE_LOCAL_BIT_KHR:
                return std::string("VK_ADDRESS_COPY_DEVICE_LOCAL_BIT_KHR");
            case VK_ADDRESS_COPY_SPARSE_BIT_KHR:
                return std::string("VK_ADDRESS_COPY_SPARSE_BIT_KHR");
            case VK_ADDRESS_COPY_PROTECTED_BIT_KHR:
                return std::string("VK_ADDRESS_COPY_PROTECTED_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkAndroidSurfaceCreateFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkAndroidSurfaceCreateFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkAttachmentDescriptionFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkAttachmentDescriptionFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkAttachmentDescriptionFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_ATTACHMENT_DESCRIPTION_MAY_ALIAS_BIT:
                return std::string("VK_ATTACHMENT_DESCRIPTION_MAY_ALIAS_BIT");
            case VK_ATTACHMENT_DESCRIPTION_RESOLVE_SKIP_TRANSFER_FUNCTION_BIT_KHR:
                return std::string("VK_ATTACHMENT_DESCRIPTION_RESOLVE_SKIP_TRANSFER_FUNCTION_BIT_KHR");
            case VK_ATTACHMENT_DESCRIPTION_RESOLVE_ENABLE_TRANSFER_FUNCTION_BIT_KHR:
                return std::string("VK_ATTACHMENT_DESCRIPTION_RESOLVE_ENABLE_TRANSFER_FUNCTION_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkBufferCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkBufferCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkBufferCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_BUFFER_CREATE_SPARSE_BINDING_BIT:
                return std::string("VK_BUFFER_CREATE_SPARSE_BINDING_BIT");
            case VK_BUFFER_CREATE_SPARSE_RESIDENCY_BIT:
                return std::string("VK_BUFFER_CREATE_SPARSE_RESIDENCY_BIT");
            case VK_BUFFER_CREATE_SPARSE_ALIASED_BIT:
                return std::string("VK_BUFFER_CREATE_SPARSE_ALIASED_BIT");
            case VK_BUFFER_CREATE_PROTECTED_BIT:
                return std::string("VK_BUFFER_CREATE_PROTECTED_BIT");
            case VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT:
                return std::string("VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT");
            case VK_BUFFER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
                return std::string("VK_BUFFER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT");
            case VK_BUFFER_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR:
                return std::string("VK_BUFFER_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkBufferUsageFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkBufferUsageFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkBufferUsageFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_BUFFER_USAGE_TRANSFER_SRC_BIT:
                return std::string("VK_BUFFER_USAGE_TRANSFER_SRC_BIT");
            case VK_BUFFER_USAGE_TRANSFER_DST_BIT:
                return std::string("VK_BUFFER_USAGE_TRANSFER_DST_BIT");
            case VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT");
            case VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT");
            case VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT");
            case VK_BUFFER_USAGE_STORAGE_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_STORAGE_BUFFER_BIT");
            case VK_BUFFER_USAGE_INDEX_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_INDEX_BUFFER_BIT");
            case VK_BUFFER_USAGE_VERTEX_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_VERTEX_BUFFER_BIT");
            case VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT");
            case VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT:
                return std::string("VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT");
            case VK_BUFFER_USAGE_VIDEO_DECODE_SRC_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_VIDEO_DECODE_SRC_BIT_KHR");
            case VK_BUFFER_USAGE_VIDEO_DECODE_DST_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_VIDEO_DECODE_DST_BIT_KHR");
            case VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT");
            case VK_BUFFER_USAGE_EXECUTION_GRAPH_SCRATCH_BIT_AMDX:
                return std::string("VK_BUFFER_USAGE_EXECUTION_GRAPH_SCRATCH_BIT_AMDX");
            case VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT");
            case VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR");
            case VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR");
            case VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR");
            case VK_BUFFER_USAGE_VIDEO_ENCODE_DST_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_VIDEO_ENCODE_DST_BIT_KHR");
            case VK_BUFFER_USAGE_VIDEO_ENCODE_SRC_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_VIDEO_ENCODE_SRC_BIT_KHR");
            case VK_BUFFER_USAGE_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT");
            case VK_BUFFER_USAGE_MICROMAP_STORAGE_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_MICROMAP_STORAGE_BIT_EXT");
            case VK_BUFFER_USAGE_TILE_MEMORY_BIT_QCOM:
                return std::string("VK_BUFFER_USAGE_TILE_MEMORY_BIT_QCOM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkBufferUsageFlags2_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkBufferUsageFlags2>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkBufferUsageFlags2>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_BUFFER_USAGE_2_TRANSFER_SRC_BIT:
                return std::string("VK_BUFFER_USAGE_2_TRANSFER_SRC_BIT");
            case VK_BUFFER_USAGE_2_TRANSFER_DST_BIT:
                return std::string("VK_BUFFER_USAGE_2_TRANSFER_DST_BIT");
            case VK_BUFFER_USAGE_2_UNIFORM_TEXEL_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_2_UNIFORM_TEXEL_BUFFER_BIT");
            case VK_BUFFER_USAGE_2_STORAGE_TEXEL_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_2_STORAGE_TEXEL_BUFFER_BIT");
            case VK_BUFFER_USAGE_2_UNIFORM_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_2_UNIFORM_BUFFER_BIT");
            case VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT");
            case VK_BUFFER_USAGE_2_INDEX_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_2_INDEX_BUFFER_BIT");
            case VK_BUFFER_USAGE_2_VERTEX_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_2_VERTEX_BUFFER_BIT");
            case VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT:
                return std::string("VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT");
            case VK_BUFFER_USAGE_2_SHADER_DEVICE_ADDRESS_BIT:
                return std::string("VK_BUFFER_USAGE_2_SHADER_DEVICE_ADDRESS_BIT");
            case VK_BUFFER_USAGE_2_EXECUTION_GRAPH_SCRATCH_BIT_AMDX:
                return std::string("VK_BUFFER_USAGE_2_EXECUTION_GRAPH_SCRATCH_BIT_AMDX");
            case VK_BUFFER_USAGE_2_DESCRIPTOR_HEAP_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_DESCRIPTOR_HEAP_BIT_EXT");
            case VK_BUFFER_USAGE_2_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT");
            case VK_BUFFER_USAGE_2_MICROMAP_STORAGE_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_MICROMAP_STORAGE_BIT_EXT");
            case VK_BUFFER_USAGE_2_CONDITIONAL_RENDERING_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_CONDITIONAL_RENDERING_BIT_EXT");
            case VK_BUFFER_USAGE_2_SHADER_BINDING_TABLE_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_2_SHADER_BINDING_TABLE_BIT_KHR");
            case VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR");
            case VK_BUFFER_USAGE_2_VIDEO_DECODE_DST_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_2_VIDEO_DECODE_DST_BIT_KHR");
            case VK_BUFFER_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR");
            case VK_BUFFER_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR");
            case VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR");
            case VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR:
                return std::string("VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR");
            case VK_BUFFER_USAGE_2_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_2_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_2_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_BUFFER_USAGE_2_COMPRESSED_DATA_DGF1_BIT_AMDX:
                return std::string("VK_BUFFER_USAGE_2_COMPRESSED_DATA_DGF1_BIT_AMDX");
            case VK_BUFFER_USAGE_2_DATA_GRAPH_FOREIGN_DESCRIPTOR_BIT_ARM:
                return std::string("VK_BUFFER_USAGE_2_DATA_GRAPH_FOREIGN_DESCRIPTOR_BIT_ARM");
            case VK_BUFFER_USAGE_2_TILE_MEMORY_BIT_QCOM:
                return std::string("VK_BUFFER_USAGE_2_TILE_MEMORY_BIT_QCOM");
            case VK_BUFFER_USAGE_2_MEMORY_DECOMPRESSION_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_MEMORY_DECOMPRESSION_BIT_EXT");
            case VK_BUFFER_USAGE_2_PREPROCESS_BUFFER_BIT_EXT:
                return std::string("VK_BUFFER_USAGE_2_PREPROCESS_BUFFER_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkBufferViewCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkBufferViewCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkBuildAccelerationStructureFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkBuildAccelerationStructureFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkBuildAccelerationStructureFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR");
            case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_COMPACTION_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_COMPACTION_BIT_KHR");
            case VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR");
            case VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR");
            case VK_BUILD_ACCELERATION_STRUCTURE_LOW_MEMORY_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_LOW_MEMORY_BIT_KHR");
            case VK_BUILD_ACCELERATION_STRUCTURE_MOTION_BIT_NV:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_MOTION_BIT_NV");
            case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_DATA_UPDATE_BIT_EXT:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_DATA_UPDATE_BIT_EXT");
            case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISPLACEMENT_MICROMAP_UPDATE_BIT_NV:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISPLACEMENT_MICROMAP_UPDATE_BIT_NV");
            case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_BIT_KHR");
            case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_CLUSTER_OPACITY_MICROMAPS_BIT_NV:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_CLUSTER_OPACITY_MICROMAPS_BIT_NV");
            case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_UPDATE_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_UPDATE_BIT_KHR");
            case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISABLE_OPACITY_MICROMAPS_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISABLE_OPACITY_MICROMAPS_BIT_KHR");
            case VK_BUILD_ACCELERATION_STRUCTURE_MICROMAP_LOSSY_BIT_KHR:
                return std::string("VK_BUILD_ACCELERATION_STRUCTURE_MICROMAP_LOSSY_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkBuildMicromapFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkBuildMicromapFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkBuildMicromapFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_BUILD_MICROMAP_PREFER_FAST_TRACE_BIT_EXT:
                return std::string("VK_BUILD_MICROMAP_PREFER_FAST_TRACE_BIT_EXT");
            case VK_BUILD_MICROMAP_PREFER_FAST_BUILD_BIT_EXT:
                return std::string("VK_BUILD_MICROMAP_PREFER_FAST_BUILD_BIT_EXT");
            case VK_BUILD_MICROMAP_ALLOW_COMPACTION_BIT_EXT:
                return std::string("VK_BUILD_MICROMAP_ALLOW_COMPACTION_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkColorComponentFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkColorComponentFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkColorComponentFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_COLOR_COMPONENT_R_BIT:
                return std::string("VK_COLOR_COMPONENT_R_BIT");
            case VK_COLOR_COMPONENT_G_BIT:
                return std::string("VK_COLOR_COMPONENT_G_BIT");
            case VK_COLOR_COMPONENT_B_BIT:
                return std::string("VK_COLOR_COMPONENT_B_BIT");
            case VK_COLOR_COMPONENT_A_BIT:
                return std::string("VK_COLOR_COMPONENT_A_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandBufferResetFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkCommandBufferResetFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkCommandBufferResetFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_COMMAND_BUFFER_RESET_RELEASE_RESOURCES_BIT:
                return std::string("VK_COMMAND_BUFFER_RESET_RELEASE_RESOURCES_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandBufferUsageFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkCommandBufferUsageFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkCommandBufferUsageFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT:
                return std::string("VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT");
            case VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT:
                return std::string("VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT");
            case VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT:
                return std::string("VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandPoolCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkCommandPoolCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkCommandPoolCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_COMMAND_POOL_CREATE_TRANSIENT_BIT:
                return std::string("VK_COMMAND_POOL_CREATE_TRANSIENT_BIT");
            case VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT:
                return std::string("VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT");
            case VK_COMMAND_POOL_CREATE_PROTECTED_BIT:
                return std::string("VK_COMMAND_POOL_CREATE_PROTECTED_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandPoolResetFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkCommandPoolResetFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkCommandPoolResetFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_COMMAND_POOL_RESET_RELEASE_RESOURCES_BIT:
                return std::string("VK_COMMAND_POOL_RESET_RELEASE_RESOURCES_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandPoolTrimFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkCommandPoolTrimFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkCompositeAlphaFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkCompositeAlphaFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkCompositeAlphaFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR:
                return std::string("VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR");
            case VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR:
                return std::string("VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR");
            case VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR:
                return std::string("VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR");
            case VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR:
                return std::string("VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkConditionalRenderingFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkConditionalRenderingFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkConditionalRenderingFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_CONDITIONAL_RENDERING_INVERTED_BIT_EXT:
                return std::string("VK_CONDITIONAL_RENDERING_INVERTED_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkCooperativeMatrixFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkCooperativeMatrixFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkCooperativeMatrixFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_COOPERATIVE_MATRIX_SATURATING_ACCUMULATION_BIT_EXT:
                return std::string("VK_COOPERATIVE_MATRIX_SATURATING_ACCUMULATION_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkCullModeFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkCullModeFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkCullModeFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_CULL_MODE_NONE:
                return std::string("VK_CULL_MODE_NONE");
            case VK_CULL_MODE_FRONT_BIT:
                return std::string("VK_CULL_MODE_FRONT_BIT");
            case VK_CULL_MODE_BACK_BIT:
                return std::string("VK_CULL_MODE_BACK_BIT");
            case VK_CULL_MODE_FRONT_AND_BACK:
                return std::string("VK_CULL_MODE_FRONT_AND_BACK");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowCreateFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDataGraphOpticalFlowCreateFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDataGraphOpticalFlowCreateFlagsARM>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_HINT_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_HINT_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_COST_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_COST_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_RESERVED_30_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_RESERVED_30_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowExecuteFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDataGraphOpticalFlowExecuteFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDataGraphOpticalFlowExecuteFlagsARM>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_DISABLE_TEMPORAL_HINTS_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_DISABLE_TEMPORAL_HINTS_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_INPUT_UNCHANGED_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_INPUT_UNCHANGED_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_REFERENCE_UNCHANGED_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_REFERENCE_UNCHANGED_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_INPUT_IS_PREVIOUS_REFERENCE_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_INPUT_IS_PREVIOUS_REFERENCE_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_REFERENCE_IS_PREVIOUS_INPUT_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_REFERENCE_IS_PREVIOUS_INPUT_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowGridSizeFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDataGraphOpticalFlowGridSizeFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDataGraphOpticalFlowGridSizeFlagsARM>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowImageUsageFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDataGraphOpticalFlowImageUsageFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDataGraphOpticalFlowImageUsageFlagsARM>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_UNKNOWN_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_UNKNOWN_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_INPUT_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_INPUT_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_OUTPUT_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_OUTPUT_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_HINT_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_HINT_BIT_ARM");
            case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_COST_BIT_ARM:
                return std::string("VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_COST_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelineDispatchFlagsARM_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDataGraphPipelineDispatchFlagsARM>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelineSessionCreateFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDataGraphPipelineSessionCreateFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDataGraphPipelineSessionCreateFlagsARM>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_DATA_GRAPH_PIPELINE_SESSION_CREATE_PROTECTED_BIT_ARM:
                return std::string("VK_DATA_GRAPH_PIPELINE_SESSION_CREATE_PROTECTED_BIT_ARM");
            case VK_DATA_GRAPH_PIPELINE_SESSION_CREATE_OPTICAL_FLOW_CACHE_BIT_ARM:
                return std::string("VK_DATA_GRAPH_PIPELINE_SESSION_CREATE_OPTICAL_FLOW_CACHE_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugReportFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDebugReportFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDebugReportFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEBUG_REPORT_INFORMATION_BIT_EXT:
                return std::string("VK_DEBUG_REPORT_INFORMATION_BIT_EXT");
            case VK_DEBUG_REPORT_WARNING_BIT_EXT:
                return std::string("VK_DEBUG_REPORT_WARNING_BIT_EXT");
            case VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT:
                return std::string("VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT");
            case VK_DEBUG_REPORT_ERROR_BIT_EXT:
                return std::string("VK_DEBUG_REPORT_ERROR_BIT_EXT");
            case VK_DEBUG_REPORT_DEBUG_BIT_EXT:
                return std::string("VK_DEBUG_REPORT_DEBUG_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugUtilsMessageSeverityFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDebugUtilsMessageSeverityFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDebugUtilsMessageSeverityFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
                return std::string("VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT");
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
                return std::string("VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT");
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
                return std::string("VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT");
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
                return std::string("VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugUtilsMessageTypeFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDebugUtilsMessageTypeFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDebugUtilsMessageTypeFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
                return std::string("VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT");
            case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
                return std::string("VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT");
            case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
                return std::string("VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT");
            case VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT:
                return std::string("VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugUtilsMessengerCallbackDataFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDebugUtilsMessengerCallbackDataFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugUtilsMessengerCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDebugUtilsMessengerCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDependencyFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDependencyFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDependencyFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEPENDENCY_BY_REGION_BIT:
                return std::string("VK_DEPENDENCY_BY_REGION_BIT");
            case VK_DEPENDENCY_DEVICE_GROUP_BIT:
                return std::string("VK_DEPENDENCY_DEVICE_GROUP_BIT");
            case VK_DEPENDENCY_VIEW_LOCAL_BIT:
                return std::string("VK_DEPENDENCY_VIEW_LOCAL_BIT");
            case VK_DEPENDENCY_FEEDBACK_LOOP_BIT_EXT:
                return std::string("VK_DEPENDENCY_FEEDBACK_LOOP_BIT_EXT");
            case VK_DEPENDENCY_QUEUE_FAMILY_OWNERSHIP_TRANSFER_USE_ALL_STAGES_BIT_KHR:
                return std::string("VK_DEPENDENCY_QUEUE_FAMILY_OWNERSHIP_TRANSFER_USE_ALL_STAGES_BIT_KHR");
            case VK_DEPENDENCY_ASYMMETRIC_EVENT_BIT_KHR:
                return std::string("VK_DEPENDENCY_ASYMMETRIC_EVENT_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorBindingFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDescriptorBindingFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDescriptorBindingFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT:
                return std::string("VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT");
            case VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT:
                return std::string("VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT");
            case VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT:
                return std::string("VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT");
            case VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT:
                return std::string("VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorPoolCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDescriptorPoolCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDescriptorPoolCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT:
                return std::string("VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT");
            case VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT:
                return std::string("VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT");
            case VK_DESCRIPTOR_POOL_CREATE_HOST_ONLY_BIT_EXT:
                return std::string("VK_DESCRIPTOR_POOL_CREATE_HOST_ONLY_BIT_EXT");
            case VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_SETS_BIT_NV:
                return std::string("VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_SETS_BIT_NV");
            case VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_POOLS_BIT_NV:
                return std::string("VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_POOLS_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorPoolResetFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDescriptorPoolResetFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorSetLayoutCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDescriptorSetLayoutCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDescriptorSetLayoutCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT:
                return std::string("VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT");
            case VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT:
                return std::string("VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT");
            case VK_DESCRIPTOR_SET_LAYOUT_CREATE_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_DESCRIPTOR_SET_LAYOUT_CREATE_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_DESCRIPTOR_SET_LAYOUT_CREATE_EMBEDDED_IMMUTABLE_SAMPLERS_BIT_EXT:
                return std::string("VK_DESCRIPTOR_SET_LAYOUT_CREATE_EMBEDDED_IMMUTABLE_SAMPLERS_BIT_EXT");
            case VK_DESCRIPTOR_SET_LAYOUT_CREATE_INDIRECT_BINDABLE_BIT_NV:
                return std::string("VK_DESCRIPTOR_SET_LAYOUT_CREATE_INDIRECT_BINDABLE_BIT_NV");
            case VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_EXT:
                return std::string("VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_EXT");
            case VK_DESCRIPTOR_SET_LAYOUT_CREATE_PER_STAGE_BIT_NV:
                return std::string("VK_DESCRIPTOR_SET_LAYOUT_CREATE_PER_STAGE_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorUpdateTemplateCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDescriptorUpdateTemplateCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceAddressBindingFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDeviceAddressBindingFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDeviceAddressBindingFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEVICE_ADDRESS_BINDING_INTERNAL_OBJECT_BIT_EXT:
                return std::string("VK_DEVICE_ADDRESS_BINDING_INTERNAL_OBJECT_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDeviceCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceDiagnosticsConfigFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDeviceDiagnosticsConfigFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDeviceDiagnosticsConfigFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_SHADER_DEBUG_INFO_BIT_NV:
                return std::string("VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_SHADER_DEBUG_INFO_BIT_NV");
            case VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_RESOURCE_TRACKING_BIT_NV:
                return std::string("VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_RESOURCE_TRACKING_BIT_NV");
            case VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_AUTOMATIC_CHECKPOINTS_BIT_NV:
                return std::string("VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_AUTOMATIC_CHECKPOINTS_BIT_NV");
            case VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_SHADER_ERROR_REPORTING_BIT_NV:
                return std::string("VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_SHADER_ERROR_REPORTING_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceFaultFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDeviceFaultFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDeviceFaultFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEVICE_FAULT_FLAG_DEVICE_LOST_KHR:
                return std::string("VK_DEVICE_FAULT_FLAG_DEVICE_LOST_KHR");
            case VK_DEVICE_FAULT_FLAG_MEMORY_ADDRESS_KHR:
                return std::string("VK_DEVICE_FAULT_FLAG_MEMORY_ADDRESS_KHR");
            case VK_DEVICE_FAULT_FLAG_INSTRUCTION_ADDRESS_KHR:
                return std::string("VK_DEVICE_FAULT_FLAG_INSTRUCTION_ADDRESS_KHR");
            case VK_DEVICE_FAULT_FLAG_VENDOR_KHR:
                return std::string("VK_DEVICE_FAULT_FLAG_VENDOR_KHR");
            case VK_DEVICE_FAULT_FLAG_WATCHDOG_TIMEOUT_KHR:
                return std::string("VK_DEVICE_FAULT_FLAG_WATCHDOG_TIMEOUT_KHR");
            case VK_DEVICE_FAULT_FLAG_OVERFLOW_KHR:
                return std::string("VK_DEVICE_FAULT_FLAG_OVERFLOW_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceGroupPresentModeFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDeviceGroupPresentModeFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDeviceGroupPresentModeFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_BIT_KHR:
                return std::string("VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_BIT_KHR");
            case VK_DEVICE_GROUP_PRESENT_MODE_REMOTE_BIT_KHR:
                return std::string("VK_DEVICE_GROUP_PRESENT_MODE_REMOTE_BIT_KHR");
            case VK_DEVICE_GROUP_PRESENT_MODE_SUM_BIT_KHR:
                return std::string("VK_DEVICE_GROUP_PRESENT_MODE_SUM_BIT_KHR");
            case VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_MULTI_DEVICE_BIT_KHR:
                return std::string("VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_MULTI_DEVICE_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceMemoryReportFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDeviceMemoryReportFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceQueueCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDeviceQueueCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDeviceQueueCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT:
                return std::string("VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT");
            case VK_DEVICE_QUEUE_CREATE_INTERNALLY_SYNCHRONIZED_BIT_KHR:
                return std::string("VK_DEVICE_QUEUE_CREATE_INTERNALLY_SYNCHRONIZED_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDirectDriverLoadingFlagsLUNARG_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDirectDriverLoadingFlagsLUNARG>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDirectFBSurfaceCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDirectFBSurfaceCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDisplayModeCreateFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDisplayModeCreateFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkDisplayPlaneAlphaFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkDisplayPlaneAlphaFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkDisplayPlaneAlphaFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_DISPLAY_PLANE_ALPHA_OPAQUE_BIT_KHR:
                return std::string("VK_DISPLAY_PLANE_ALPHA_OPAQUE_BIT_KHR");
            case VK_DISPLAY_PLANE_ALPHA_GLOBAL_BIT_KHR:
                return std::string("VK_DISPLAY_PLANE_ALPHA_GLOBAL_BIT_KHR");
            case VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_BIT_KHR:
                return std::string("VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_BIT_KHR");
            case VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_PREMULTIPLIED_BIT_KHR:
                return std::string("VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_PREMULTIPLIED_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkDisplaySurfaceCreateFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkDisplaySurfaceCreateFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkEventCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkEventCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkEventCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EVENT_CREATE_DEVICE_ONLY_BIT:
                return std::string("VK_EVENT_CREATE_DEVICE_ONLY_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalFenceFeatureFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkExternalFenceFeatureFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkExternalFenceFeatureFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EXTERNAL_FENCE_FEATURE_EXPORTABLE_BIT:
                return std::string("VK_EXTERNAL_FENCE_FEATURE_EXPORTABLE_BIT");
            case VK_EXTERNAL_FENCE_FEATURE_IMPORTABLE_BIT:
                return std::string("VK_EXTERNAL_FENCE_FEATURE_IMPORTABLE_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalFenceHandleTypeFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkExternalFenceHandleTypeFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkExternalFenceHandleTypeFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_FD_BIT:
                return std::string("VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_FD_BIT");
            case VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_WIN32_BIT:
                return std::string("VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_WIN32_BIT");
            case VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT:
                return std::string("VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT");
            case VK_EXTERNAL_FENCE_HANDLE_TYPE_SYNC_FD_BIT:
                return std::string("VK_EXTERNAL_FENCE_HANDLE_TYPE_SYNC_FD_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalMemoryFeatureFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkExternalMemoryFeatureFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkExternalMemoryFeatureFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EXTERNAL_MEMORY_FEATURE_DEDICATED_ONLY_BIT:
                return std::string("VK_EXTERNAL_MEMORY_FEATURE_DEDICATED_ONLY_BIT");
            case VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT:
                return std::string("VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT");
            case VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT:
                return std::string("VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalMemoryFeatureFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkExternalMemoryFeatureFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkExternalMemoryFeatureFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EXTERNAL_MEMORY_FEATURE_DEDICATED_ONLY_BIT_NV:
                return std::string("VK_EXTERNAL_MEMORY_FEATURE_DEDICATED_ONLY_BIT_NV");
            case VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT_NV:
                return std::string("VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT_NV");
            case VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT_NV:
                return std::string("VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalMemoryHandleTypeFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkExternalMemoryHandleTypeFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkExternalMemoryHandleTypeFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_TEXTURE_BIT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_TEXTURE_BIT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_TEXTURE_KMT_BIT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_TEXTURE_KMT_BIT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D12_HEAP_BIT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D12_HEAP_BIT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D12_RESOURCE_BIT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D12_RESOURCE_BIT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_MAPPED_FOREIGN_MEMORY_BIT_EXT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_MAPPED_FOREIGN_MEMORY_BIT_EXT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_ZIRCON_VMO_BIT_FUCHSIA:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_ZIRCON_VMO_BIT_FUCHSIA");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_RDMA_ADDRESS_BIT_NV:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_RDMA_ADDRESS_BIT_NV");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OH_NATIVE_BUFFER_BIT_OHOS:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_OH_NATIVE_BUFFER_BIT_OHOS");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_SCREEN_BUFFER_BIT_QNX:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_SCREEN_BUFFER_BIT_QNX");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLBUFFER_BIT_EXT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLBUFFER_BIT_EXT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLTEXTURE_BIT_EXT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLTEXTURE_BIT_EXT");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLHEAP_BIT_EXT:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLHEAP_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalMemoryHandleTypeFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkExternalMemoryHandleTypeFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkExternalMemoryHandleTypeFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT_NV:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT_NV");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT_NV:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT_NV");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_IMAGE_BIT_NV:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_IMAGE_BIT_NV");
            case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_IMAGE_KMT_BIT_NV:
                return std::string("VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_IMAGE_KMT_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalSemaphoreFeatureFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkExternalSemaphoreFeatureFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkExternalSemaphoreFeatureFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EXTERNAL_SEMAPHORE_FEATURE_EXPORTABLE_BIT:
                return std::string("VK_EXTERNAL_SEMAPHORE_FEATURE_EXPORTABLE_BIT");
            case VK_EXTERNAL_SEMAPHORE_FEATURE_IMPORTABLE_BIT:
                return std::string("VK_EXTERNAL_SEMAPHORE_FEATURE_IMPORTABLE_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalSemaphoreHandleTypeFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkExternalSemaphoreHandleTypeFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkExternalSemaphoreHandleTypeFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_FD_BIT:
                return std::string("VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_FD_BIT");
            case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_WIN32_BIT:
                return std::string("VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_WIN32_BIT");
            case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT:
                return std::string("VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT");
            case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_D3D12_FENCE_BIT:
                return std::string("VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_D3D12_FENCE_BIT");
            case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_SYNC_FD_BIT:
                return std::string("VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_SYNC_FD_BIT");
            case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_ZIRCON_EVENT_BIT_FUCHSIA:
                return std::string("VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_ZIRCON_EVENT_BIT_FUCHSIA");
            case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_DRM_SYNCOBJ_BIT_EXT:
                return std::string("VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_DRM_SYNCOBJ_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkFenceCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkFenceCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkFenceCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_FENCE_CREATE_SIGNALED_BIT:
                return std::string("VK_FENCE_CREATE_SIGNALED_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkFenceImportFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkFenceImportFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkFenceImportFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_FENCE_IMPORT_TEMPORARY_BIT:
                return std::string("VK_FENCE_IMPORT_TEMPORARY_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkFormatFeatureFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkFormatFeatureFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkFormatFeatureFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT:
                return std::string("VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT");
            case VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT:
                return std::string("VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT");
            case VK_FORMAT_FEATURE_STORAGE_IMAGE_ATOMIC_BIT:
                return std::string("VK_FORMAT_FEATURE_STORAGE_IMAGE_ATOMIC_BIT");
            case VK_FORMAT_FEATURE_UNIFORM_TEXEL_BUFFER_BIT:
                return std::string("VK_FORMAT_FEATURE_UNIFORM_TEXEL_BUFFER_BIT");
            case VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_BIT:
                return std::string("VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_BIT");
            case VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_ATOMIC_BIT:
                return std::string("VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_ATOMIC_BIT");
            case VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT:
                return std::string("VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT");
            case VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT:
                return std::string("VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT");
            case VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT:
                return std::string("VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT");
            case VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT:
                return std::string("VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT");
            case VK_FORMAT_FEATURE_BLIT_SRC_BIT:
                return std::string("VK_FORMAT_FEATURE_BLIT_SRC_BIT");
            case VK_FORMAT_FEATURE_BLIT_DST_BIT:
                return std::string("VK_FORMAT_FEATURE_BLIT_DST_BIT");
            case VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT:
                return std::string("VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT");
            case VK_FORMAT_FEATURE_TRANSFER_SRC_BIT:
                return std::string("VK_FORMAT_FEATURE_TRANSFER_SRC_BIT");
            case VK_FORMAT_FEATURE_TRANSFER_DST_BIT:
                return std::string("VK_FORMAT_FEATURE_TRANSFER_DST_BIT");
            case VK_FORMAT_FEATURE_MIDPOINT_CHROMA_SAMPLES_BIT:
                return std::string("VK_FORMAT_FEATURE_MIDPOINT_CHROMA_SAMPLES_BIT");
            case VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_LINEAR_FILTER_BIT:
                return std::string("VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_LINEAR_FILTER_BIT");
            case VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_SEPARATE_RECONSTRUCTION_FILTER_BIT:
                return std::string("VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_SEPARATE_RECONSTRUCTION_FILTER_BIT");
            case VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_BIT:
                return std::string("VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_BIT");
            case VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_FORCEABLE_BIT:
                return std::string("VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_FORCEABLE_BIT");
            case VK_FORMAT_FEATURE_DISJOINT_BIT:
                return std::string("VK_FORMAT_FEATURE_DISJOINT_BIT");
            case VK_FORMAT_FEATURE_COSITED_CHROMA_SAMPLES_BIT:
                return std::string("VK_FORMAT_FEATURE_COSITED_CHROMA_SAMPLES_BIT");
            case VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_MINMAX_BIT:
                return std::string("VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_MINMAX_BIT");
            case VK_FORMAT_FEATURE_VIDEO_DECODE_OUTPUT_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_VIDEO_DECODE_OUTPUT_BIT_KHR");
            case VK_FORMAT_FEATURE_VIDEO_DECODE_DPB_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_VIDEO_DECODE_DPB_BIT_KHR");
            case VK_FORMAT_FEATURE_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR");
            case VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_CUBIC_BIT_EXT:
                return std::string("VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_CUBIC_BIT_EXT");
            case VK_FORMAT_FEATURE_FRAGMENT_DENSITY_MAP_BIT_EXT:
                return std::string("VK_FORMAT_FEATURE_FRAGMENT_DENSITY_MAP_BIT_EXT");
            case VK_FORMAT_FEATURE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR");
            case VK_FORMAT_FEATURE_VIDEO_ENCODE_INPUT_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_VIDEO_ENCODE_INPUT_BIT_KHR");
            case VK_FORMAT_FEATURE_VIDEO_ENCODE_DPB_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_VIDEO_ENCODE_DPB_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkFormatFeatureFlags2_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkFormatFeatureFlags2>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkFormatFeatureFlags2>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_BIT");
            case VK_FORMAT_FEATURE_2_STORAGE_IMAGE_BIT:
                return std::string("VK_FORMAT_FEATURE_2_STORAGE_IMAGE_BIT");
            case VK_FORMAT_FEATURE_2_STORAGE_IMAGE_ATOMIC_BIT:
                return std::string("VK_FORMAT_FEATURE_2_STORAGE_IMAGE_ATOMIC_BIT");
            case VK_FORMAT_FEATURE_2_UNIFORM_TEXEL_BUFFER_BIT:
                return std::string("VK_FORMAT_FEATURE_2_UNIFORM_TEXEL_BUFFER_BIT");
            case VK_FORMAT_FEATURE_2_STORAGE_TEXEL_BUFFER_BIT:
                return std::string("VK_FORMAT_FEATURE_2_STORAGE_TEXEL_BUFFER_BIT");
            case VK_FORMAT_FEATURE_2_STORAGE_TEXEL_BUFFER_ATOMIC_BIT:
                return std::string("VK_FORMAT_FEATURE_2_STORAGE_TEXEL_BUFFER_ATOMIC_BIT");
            case VK_FORMAT_FEATURE_2_VERTEX_BUFFER_BIT:
                return std::string("VK_FORMAT_FEATURE_2_VERTEX_BUFFER_BIT");
            case VK_FORMAT_FEATURE_2_COLOR_ATTACHMENT_BIT:
                return std::string("VK_FORMAT_FEATURE_2_COLOR_ATTACHMENT_BIT");
            case VK_FORMAT_FEATURE_2_COLOR_ATTACHMENT_BLEND_BIT:
                return std::string("VK_FORMAT_FEATURE_2_COLOR_ATTACHMENT_BLEND_BIT");
            case VK_FORMAT_FEATURE_2_DEPTH_STENCIL_ATTACHMENT_BIT:
                return std::string("VK_FORMAT_FEATURE_2_DEPTH_STENCIL_ATTACHMENT_BIT");
            case VK_FORMAT_FEATURE_2_BLIT_SRC_BIT:
                return std::string("VK_FORMAT_FEATURE_2_BLIT_SRC_BIT");
            case VK_FORMAT_FEATURE_2_BLIT_DST_BIT:
                return std::string("VK_FORMAT_FEATURE_2_BLIT_DST_BIT");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_LINEAR_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_LINEAR_BIT");
            case VK_FORMAT_FEATURE_2_TRANSFER_SRC_BIT:
                return std::string("VK_FORMAT_FEATURE_2_TRANSFER_SRC_BIT");
            case VK_FORMAT_FEATURE_2_TRANSFER_DST_BIT:
                return std::string("VK_FORMAT_FEATURE_2_TRANSFER_DST_BIT");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_MINMAX_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_MINMAX_BIT");
            case VK_FORMAT_FEATURE_2_MIDPOINT_CHROMA_SAMPLES_BIT:
                return std::string("VK_FORMAT_FEATURE_2_MIDPOINT_CHROMA_SAMPLES_BIT");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_LINEAR_FILTER_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_LINEAR_FILTER_BIT");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_SEPARATE_RECONSTRUCTION_FILTER_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_SEPARATE_RECONSTRUCTION_FILTER_BIT");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_BIT");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_FORCEABLE_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_FORCEABLE_BIT");
            case VK_FORMAT_FEATURE_2_DISJOINT_BIT:
                return std::string("VK_FORMAT_FEATURE_2_DISJOINT_BIT");
            case VK_FORMAT_FEATURE_2_COSITED_CHROMA_SAMPLES_BIT:
                return std::string("VK_FORMAT_FEATURE_2_COSITED_CHROMA_SAMPLES_BIT");
            case VK_FORMAT_FEATURE_2_STORAGE_READ_WITHOUT_FORMAT_BIT:
                return std::string("VK_FORMAT_FEATURE_2_STORAGE_READ_WITHOUT_FORMAT_BIT");
            case VK_FORMAT_FEATURE_2_STORAGE_WRITE_WITHOUT_FORMAT_BIT:
                return std::string("VK_FORMAT_FEATURE_2_STORAGE_WRITE_WITHOUT_FORMAT_BIT");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_DEPTH_COMPARISON_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_DEPTH_COMPARISON_BIT");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_CUBIC_BIT:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_CUBIC_BIT");
            case VK_FORMAT_FEATURE_2_HOST_IMAGE_TRANSFER_BIT:
                return std::string("VK_FORMAT_FEATURE_2_HOST_IMAGE_TRANSFER_BIT");
            case VK_FORMAT_FEATURE_2_VIDEO_DECODE_OUTPUT_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_VIDEO_DECODE_OUTPUT_BIT_KHR");
            case VK_FORMAT_FEATURE_2_VIDEO_DECODE_DPB_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_VIDEO_DECODE_DPB_BIT_KHR");
            case VK_FORMAT_FEATURE_2_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR");
            case VK_FORMAT_FEATURE_2_FRAGMENT_DENSITY_MAP_BIT_EXT:
                return std::string("VK_FORMAT_FEATURE_2_FRAGMENT_DENSITY_MAP_BIT_EXT");
            case VK_FORMAT_FEATURE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR");
            case VK_FORMAT_FEATURE_2_VIDEO_ENCODE_INPUT_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_VIDEO_ENCODE_INPUT_BIT_KHR");
            case VK_FORMAT_FEATURE_2_VIDEO_ENCODE_DPB_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_VIDEO_ENCODE_DPB_BIT_KHR");
            case VK_FORMAT_FEATURE_2_BLOCK_MATCHING_SXD_BIT_QCOM:
                return std::string("VK_FORMAT_FEATURE_2_BLOCK_MATCHING_SXD_BIT_QCOM");
            case VK_FORMAT_FEATURE_2_ACCELERATION_STRUCTURE_RADIUS_BUFFER_BIT_NV:
                return std::string("VK_FORMAT_FEATURE_2_ACCELERATION_STRUCTURE_RADIUS_BUFFER_BIT_NV");
            case VK_FORMAT_FEATURE_2_LINEAR_COLOR_ATTACHMENT_BIT_NV:
                return std::string("VK_FORMAT_FEATURE_2_LINEAR_COLOR_ATTACHMENT_BIT_NV");
            case VK_FORMAT_FEATURE_2_WEIGHT_IMAGE_BIT_QCOM:
                return std::string("VK_FORMAT_FEATURE_2_WEIGHT_IMAGE_BIT_QCOM");
            case VK_FORMAT_FEATURE_2_WEIGHT_SAMPLED_IMAGE_BIT_QCOM:
                return std::string("VK_FORMAT_FEATURE_2_WEIGHT_SAMPLED_IMAGE_BIT_QCOM");
            case VK_FORMAT_FEATURE_2_BLOCK_MATCHING_BIT_QCOM:
                return std::string("VK_FORMAT_FEATURE_2_BLOCK_MATCHING_BIT_QCOM");
            case VK_FORMAT_FEATURE_2_BOX_FILTER_SAMPLED_BIT_QCOM:
                return std::string("VK_FORMAT_FEATURE_2_BOX_FILTER_SAMPLED_BIT_QCOM");
            case VK_FORMAT_FEATURE_2_TENSOR_SHADER_BIT_ARM:
                return std::string("VK_FORMAT_FEATURE_2_TENSOR_SHADER_BIT_ARM");
            case VK_FORMAT_FEATURE_2_TENSOR_IMAGE_ALIASING_BIT_ARM:
                return std::string("VK_FORMAT_FEATURE_2_TENSOR_IMAGE_ALIASING_BIT_ARM");
            case VK_FORMAT_FEATURE_2_OPTICAL_FLOW_IMAGE_BIT_NV:
                return std::string("VK_FORMAT_FEATURE_2_OPTICAL_FLOW_IMAGE_BIT_NV");
            case VK_FORMAT_FEATURE_2_OPTICAL_FLOW_VECTOR_BIT_NV:
                return std::string("VK_FORMAT_FEATURE_2_OPTICAL_FLOW_VECTOR_BIT_NV");
            case VK_FORMAT_FEATURE_2_OPTICAL_FLOW_COST_BIT_NV:
                return std::string("VK_FORMAT_FEATURE_2_OPTICAL_FLOW_COST_BIT_NV");
            case VK_FORMAT_FEATURE_2_TENSOR_DATA_GRAPH_BIT_ARM:
                return std::string("VK_FORMAT_FEATURE_2_TENSOR_DATA_GRAPH_BIT_ARM");
            case VK_FORMAT_FEATURE_2_COPY_IMAGE_INDIRECT_DST_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_COPY_IMAGE_INDIRECT_DST_BIT_KHR");
            case VK_FORMAT_FEATURE_2_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR");
            case VK_FORMAT_FEATURE_2_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR");
            case VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_LINEAR_2D_BIT_IMG:
                return std::string("VK_FORMAT_FEATURE_2_SAMPLED_IMAGE_FILTER_LINEAR_2D_BIT_IMG");
            case VK_FORMAT_FEATURE_2_DEPTH_COPY_ON_COMPUTE_QUEUE_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_DEPTH_COPY_ON_COMPUTE_QUEUE_BIT_KHR");
            case VK_FORMAT_FEATURE_2_DEPTH_COPY_ON_TRANSFER_QUEUE_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_DEPTH_COPY_ON_TRANSFER_QUEUE_BIT_KHR");
            case VK_FORMAT_FEATURE_2_STENCIL_COPY_ON_COMPUTE_QUEUE_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_STENCIL_COPY_ON_COMPUTE_QUEUE_BIT_KHR");
            case VK_FORMAT_FEATURE_2_STENCIL_COPY_ON_TRANSFER_QUEUE_BIT_KHR:
                return std::string("VK_FORMAT_FEATURE_2_STENCIL_COPY_ON_TRANSFER_QUEUE_BIT_KHR");
            case VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_IMAGE_BIT_ARM:
                return std::string("VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_IMAGE_BIT_ARM");
            case VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_VECTOR_BIT_ARM:
                return std::string("VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_VECTOR_BIT_ARM");
            case VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_COST_BIT_ARM:
                return std::string("VK_FORMAT_FEATURE_2_DATA_GRAPH_OPTICAL_FLOW_COST_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkFormatFeatureFlags4KHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkFormatFeatureFlags4KHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkFrameBoundaryFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkFrameBoundaryFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkFrameBoundaryFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_FRAME_BOUNDARY_FRAME_END_BIT_EXT:
                return std::string("VK_FRAME_BOUNDARY_FRAME_END_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkFramebufferCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkFramebufferCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkFramebufferCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT:
                return std::string("VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkGeometryFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkGeometryFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkGeometryFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_GEOMETRY_OPAQUE_BIT_KHR:
                return std::string("VK_GEOMETRY_OPAQUE_BIT_KHR");
            case VK_GEOMETRY_NO_DUPLICATE_ANY_HIT_INVOCATION_BIT_KHR:
                return std::string("VK_GEOMETRY_NO_DUPLICATE_ANY_HIT_INVOCATION_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkGeometryInstanceFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkGeometryInstanceFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkGeometryInstanceFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR:
                return std::string("VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR");
            case VK_GEOMETRY_INSTANCE_TRIANGLE_FLIP_FACING_BIT_KHR:
                return std::string("VK_GEOMETRY_INSTANCE_TRIANGLE_FLIP_FACING_BIT_KHR");
            case VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR:
                return std::string("VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR");
            case VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR:
                return std::string("VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR");
            case VK_GEOMETRY_INSTANCE_FORCE_OPACITY_MICROMAP_2_STATE_BIT_KHR:
                return std::string("VK_GEOMETRY_INSTANCE_FORCE_OPACITY_MICROMAP_2_STATE_BIT_KHR");
            case VK_GEOMETRY_INSTANCE_DISABLE_OPACITY_MICROMAPS_BIT_KHR:
                return std::string("VK_GEOMETRY_INSTANCE_DISABLE_OPACITY_MICROMAPS_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkGpaPerfBlockPropertiesFlagsAMD_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkGpaPerfBlockPropertiesFlagsAMD>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkGpaSqShaderStageFlagsAMD_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkGpaSqShaderStageFlagsAMD>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkGpaSqShaderStageFlagsAMD>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_GPA_SQ_SHADER_STAGE_PS_BIT_AMD:
                return std::string("VK_GPA_SQ_SHADER_STAGE_PS_BIT_AMD");
            case VK_GPA_SQ_SHADER_STAGE_VS_BIT_AMD:
                return std::string("VK_GPA_SQ_SHADER_STAGE_VS_BIT_AMD");
            case VK_GPA_SQ_SHADER_STAGE_GS_BIT_AMD:
                return std::string("VK_GPA_SQ_SHADER_STAGE_GS_BIT_AMD");
            case VK_GPA_SQ_SHADER_STAGE_ES_BIT_AMD:
                return std::string("VK_GPA_SQ_SHADER_STAGE_ES_BIT_AMD");
            case VK_GPA_SQ_SHADER_STAGE_HS_BIT_AMD:
                return std::string("VK_GPA_SQ_SHADER_STAGE_HS_BIT_AMD");
            case VK_GPA_SQ_SHADER_STAGE_LS_BIT_AMD:
                return std::string("VK_GPA_SQ_SHADER_STAGE_LS_BIT_AMD");
            case VK_GPA_SQ_SHADER_STAGE_CS_BIT_AMD:
                return std::string("VK_GPA_SQ_SHADER_STAGE_CS_BIT_AMD");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkGraphicsPipelineLibraryFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkGraphicsPipelineLibraryFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkGraphicsPipelineLibraryFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT:
                return std::string("VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT");
            case VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT:
                return std::string("VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT");
            case VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT:
                return std::string("VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT");
            case VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT:
                return std::string("VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkHeadlessSurfaceCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkHeadlessSurfaceCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkHostImageCopyFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkHostImageCopyFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkHostImageCopyFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_HOST_IMAGE_COPY_MEMCPY_BIT:
                return std::string("VK_HOST_IMAGE_COPY_MEMCPY_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkIOSSurfaceCreateFlagsMVK_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkIOSSurfaceCreateFlagsMVK>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkImageAspectFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkImageAspectFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkImageAspectFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_IMAGE_ASPECT_COLOR_BIT:
                return std::string("VK_IMAGE_ASPECT_COLOR_BIT");
            case VK_IMAGE_ASPECT_DEPTH_BIT:
                return std::string("VK_IMAGE_ASPECT_DEPTH_BIT");
            case VK_IMAGE_ASPECT_STENCIL_BIT:
                return std::string("VK_IMAGE_ASPECT_STENCIL_BIT");
            case VK_IMAGE_ASPECT_METADATA_BIT:
                return std::string("VK_IMAGE_ASPECT_METADATA_BIT");
            case VK_IMAGE_ASPECT_PLANE_0_BIT:
                return std::string("VK_IMAGE_ASPECT_PLANE_0_BIT");
            case VK_IMAGE_ASPECT_PLANE_1_BIT:
                return std::string("VK_IMAGE_ASPECT_PLANE_1_BIT");
            case VK_IMAGE_ASPECT_PLANE_2_BIT:
                return std::string("VK_IMAGE_ASPECT_PLANE_2_BIT");
            case VK_IMAGE_ASPECT_NONE:
                return std::string("VK_IMAGE_ASPECT_NONE");
            case VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT:
                return std::string("VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT");
            case VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT:
                return std::string("VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT");
            case VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT:
                return std::string("VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT");
            case VK_IMAGE_ASPECT_MEMORY_PLANE_3_BIT_EXT:
                return std::string("VK_IMAGE_ASPECT_MEMORY_PLANE_3_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkImageCompressionFixedRateFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkImageCompressionFixedRateFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkImageCompressionFixedRateFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_IMAGE_COMPRESSION_FIXED_RATE_NONE_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_NONE_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_1BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_1BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_2BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_2BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_3BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_3BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_4BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_4BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_5BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_5BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_6BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_6BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_7BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_7BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_8BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_8BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_9BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_9BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_10BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_10BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_11BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_11BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_12BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_12BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_13BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_13BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_14BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_14BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_15BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_15BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_16BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_16BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_17BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_17BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_18BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_18BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_19BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_19BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_20BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_20BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_21BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_21BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_22BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_22BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_23BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_23BPC_BIT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_24BPC_BIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_24BPC_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkImageCompressionFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkImageCompressionFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkImageCompressionFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_IMAGE_COMPRESSION_DEFAULT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_DEFAULT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_DEFAULT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_DEFAULT_EXT");
            case VK_IMAGE_COMPRESSION_FIXED_RATE_EXPLICIT_EXT:
                return std::string("VK_IMAGE_COMPRESSION_FIXED_RATE_EXPLICIT_EXT");
            case VK_IMAGE_COMPRESSION_DISABLED_EXT:
                return std::string("VK_IMAGE_COMPRESSION_DISABLED_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkImageCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkImageCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkImageCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_IMAGE_CREATE_SPARSE_BINDING_BIT:
                return std::string("VK_IMAGE_CREATE_SPARSE_BINDING_BIT");
            case VK_IMAGE_CREATE_SPARSE_RESIDENCY_BIT:
                return std::string("VK_IMAGE_CREATE_SPARSE_RESIDENCY_BIT");
            case VK_IMAGE_CREATE_SPARSE_ALIASED_BIT:
                return std::string("VK_IMAGE_CREATE_SPARSE_ALIASED_BIT");
            case VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT:
                return std::string("VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT");
            case VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT:
                return std::string("VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT");
            case VK_IMAGE_CREATE_ALIAS_BIT:
                return std::string("VK_IMAGE_CREATE_ALIAS_BIT");
            case VK_IMAGE_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT:
                return std::string("VK_IMAGE_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT");
            case VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT:
                return std::string("VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT");
            case VK_IMAGE_CREATE_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT:
                return std::string("VK_IMAGE_CREATE_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT");
            case VK_IMAGE_CREATE_EXTENDED_USAGE_BIT:
                return std::string("VK_IMAGE_CREATE_EXTENDED_USAGE_BIT");
            case VK_IMAGE_CREATE_PROTECTED_BIT:
                return std::string("VK_IMAGE_CREATE_PROTECTED_BIT");
            case VK_IMAGE_CREATE_DISJOINT_BIT:
                return std::string("VK_IMAGE_CREATE_DISJOINT_BIT");
            case VK_IMAGE_CREATE_CORNER_SAMPLED_BIT_NV:
                return std::string("VK_IMAGE_CREATE_CORNER_SAMPLED_BIT_NV");
            case VK_IMAGE_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_EXT");
            case VK_IMAGE_CREATE_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT");
            case VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT");
            case VK_IMAGE_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT");
            case VK_IMAGE_CREATE_2D_VIEW_COMPATIBLE_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_2D_VIEW_COMPATIBLE_BIT_EXT");
            case VK_IMAGE_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR");
            case VK_IMAGE_CREATE_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT");
            case VK_IMAGE_CREATE_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkImageCreateFlags2KHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkImageCreateFlags2KHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkImageCreateFlags2KHR>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_IMAGE_CREATE_2_SPARSE_BINDING_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_SPARSE_BINDING_BIT_KHR");
            case VK_IMAGE_CREATE_2_SPARSE_RESIDENCY_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_SPARSE_RESIDENCY_BIT_KHR");
            case VK_IMAGE_CREATE_2_SPARSE_ALIASED_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_SPARSE_ALIASED_BIT_KHR");
            case VK_IMAGE_CREATE_2_MUTABLE_FORMAT_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_MUTABLE_FORMAT_BIT_KHR");
            case VK_IMAGE_CREATE_2_CUBE_COMPATIBLE_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_CUBE_COMPATIBLE_BIT_KHR");
            case VK_IMAGE_CREATE_2_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR");
            case VK_IMAGE_CREATE_2_2D_ARRAY_COMPATIBLE_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_2D_ARRAY_COMPATIBLE_BIT_KHR");
            case VK_IMAGE_CREATE_2_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR");
            case VK_IMAGE_CREATE_2_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT_KHR");
            case VK_IMAGE_CREATE_2_EXTENDED_USAGE_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_EXTENDED_USAGE_BIT_KHR");
            case VK_IMAGE_CREATE_2_DISJOINT_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_DISJOINT_BIT_KHR");
            case VK_IMAGE_CREATE_2_ALIAS_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_ALIAS_BIT_KHR");
            case VK_IMAGE_CREATE_2_PROTECTED_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_PROTECTED_BIT_KHR");
            case VK_IMAGE_CREATE_2_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_2_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT");
            case VK_IMAGE_CREATE_2_CORNER_SAMPLED_BIT_NV:
                return std::string("VK_IMAGE_CREATE_2_CORNER_SAMPLED_BIT_NV");
            case VK_IMAGE_CREATE_2_SUBSAMPLED_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_2_SUBSAMPLED_BIT_EXT");
            case VK_IMAGE_CREATE_2_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_2_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT");
            case VK_IMAGE_CREATE_2_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_2_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT");
            case VK_IMAGE_CREATE_2_2D_VIEW_COMPATIBLE_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_2_2D_VIEW_COMPATIBLE_BIT_EXT");
            case VK_IMAGE_CREATE_2_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT:
                return std::string("VK_IMAGE_CREATE_2_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT");
            case VK_IMAGE_CREATE_2_VIDEO_PROFILE_INDEPENDENT_BIT_KHR:
                return std::string("VK_IMAGE_CREATE_2_VIDEO_PROFILE_INDEPENDENT_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkImagePipeSurfaceCreateFlagsFUCHSIA_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkImagePipeSurfaceCreateFlagsFUCHSIA>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkImageUsageFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkImageUsageFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkImageUsageFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_IMAGE_USAGE_TRANSFER_SRC_BIT:
                return std::string("VK_IMAGE_USAGE_TRANSFER_SRC_BIT");
            case VK_IMAGE_USAGE_TRANSFER_DST_BIT:
                return std::string("VK_IMAGE_USAGE_TRANSFER_DST_BIT");
            case VK_IMAGE_USAGE_SAMPLED_BIT:
                return std::string("VK_IMAGE_USAGE_SAMPLED_BIT");
            case VK_IMAGE_USAGE_STORAGE_BIT:
                return std::string("VK_IMAGE_USAGE_STORAGE_BIT");
            case VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT:
                return std::string("VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT");
            case VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT:
                return std::string("VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT");
            case VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT:
                return std::string("VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT");
            case VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT:
                return std::string("VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT");
            case VK_IMAGE_USAGE_HOST_TRANSFER_BIT:
                return std::string("VK_IMAGE_USAGE_HOST_TRANSFER_BIT");
            case VK_IMAGE_USAGE_VIDEO_DECODE_DST_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_VIDEO_DECODE_DST_BIT_KHR");
            case VK_IMAGE_USAGE_VIDEO_DECODE_SRC_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_VIDEO_DECODE_SRC_BIT_KHR");
            case VK_IMAGE_USAGE_VIDEO_DECODE_DPB_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_VIDEO_DECODE_DPB_BIT_KHR");
            case VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT:
                return std::string("VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT");
            case VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR");
            case VK_IMAGE_USAGE_VIDEO_ENCODE_DST_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_VIDEO_ENCODE_DST_BIT_KHR");
            case VK_IMAGE_USAGE_VIDEO_ENCODE_SRC_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_VIDEO_ENCODE_SRC_BIT_KHR");
            case VK_IMAGE_USAGE_VIDEO_ENCODE_DPB_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_VIDEO_ENCODE_DPB_BIT_KHR");
            case VK_IMAGE_USAGE_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
                return std::string("VK_IMAGE_USAGE_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT");
            case VK_IMAGE_USAGE_INVOCATION_MASK_BIT_HUAWEI:
                return std::string("VK_IMAGE_USAGE_INVOCATION_MASK_BIT_HUAWEI");
            case VK_IMAGE_USAGE_SAMPLE_WEIGHT_BIT_QCOM:
                return std::string("VK_IMAGE_USAGE_SAMPLE_WEIGHT_BIT_QCOM");
            case VK_IMAGE_USAGE_SAMPLE_BLOCK_MATCH_BIT_QCOM:
                return std::string("VK_IMAGE_USAGE_SAMPLE_BLOCK_MATCH_BIT_QCOM");
            case VK_IMAGE_USAGE_TENSOR_ALIASING_BIT_ARM:
                return std::string("VK_IMAGE_USAGE_TENSOR_ALIASING_BIT_ARM");
            case VK_IMAGE_USAGE_TILE_MEMORY_BIT_QCOM:
                return std::string("VK_IMAGE_USAGE_TILE_MEMORY_BIT_QCOM");
            case VK_IMAGE_USAGE_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR");
            case VK_IMAGE_USAGE_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkImageUsageFlags2KHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkImageUsageFlags2KHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkImageUsageFlags2KHR>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_IMAGE_USAGE_2_TRANSFER_SRC_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_TRANSFER_SRC_BIT_KHR");
            case VK_IMAGE_USAGE_2_TRANSFER_DST_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_TRANSFER_DST_BIT_KHR");
            case VK_IMAGE_USAGE_2_SAMPLED_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_SAMPLED_BIT_KHR");
            case VK_IMAGE_USAGE_2_STORAGE_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_STORAGE_BIT_KHR");
            case VK_IMAGE_USAGE_2_COLOR_ATTACHMENT_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_COLOR_ATTACHMENT_BIT_KHR");
            case VK_IMAGE_USAGE_2_DEPTH_STENCIL_ATTACHMENT_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_DEPTH_STENCIL_ATTACHMENT_BIT_KHR");
            case VK_IMAGE_USAGE_2_TRANSIENT_ATTACHMENT_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_TRANSIENT_ATTACHMENT_BIT_KHR");
            case VK_IMAGE_USAGE_2_INPUT_ATTACHMENT_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_INPUT_ATTACHMENT_BIT_KHR");
            case VK_IMAGE_USAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR");
            case VK_IMAGE_USAGE_2_FRAGMENT_DENSITY_MAP_BIT_EXT:
                return std::string("VK_IMAGE_USAGE_2_FRAGMENT_DENSITY_MAP_BIT_EXT");
            case VK_IMAGE_USAGE_2_VIDEO_DECODE_DST_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_VIDEO_DECODE_DST_BIT_KHR");
            case VK_IMAGE_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR");
            case VK_IMAGE_USAGE_2_VIDEO_DECODE_DPB_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_VIDEO_DECODE_DPB_BIT_KHR");
            case VK_IMAGE_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR");
            case VK_IMAGE_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR");
            case VK_IMAGE_USAGE_2_VIDEO_ENCODE_DPB_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_VIDEO_ENCODE_DPB_BIT_KHR");
            case VK_IMAGE_USAGE_2_INVOCATION_MASK_BIT_HUAWEI:
                return std::string("VK_IMAGE_USAGE_2_INVOCATION_MASK_BIT_HUAWEI");
            case VK_IMAGE_USAGE_2_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
                return std::string("VK_IMAGE_USAGE_2_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT");
            case VK_IMAGE_USAGE_2_SAMPLE_WEIGHT_BIT_QCOM:
                return std::string("VK_IMAGE_USAGE_2_SAMPLE_WEIGHT_BIT_QCOM");
            case VK_IMAGE_USAGE_2_SAMPLE_BLOCK_MATCH_BIT_QCOM:
                return std::string("VK_IMAGE_USAGE_2_SAMPLE_BLOCK_MATCH_BIT_QCOM");
            case VK_IMAGE_USAGE_2_HOST_TRANSFER_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_HOST_TRANSFER_BIT_KHR");
            case VK_IMAGE_USAGE_2_TENSOR_ALIASING_BIT_ARM:
                return std::string("VK_IMAGE_USAGE_2_TENSOR_ALIASING_BIT_ARM");
            case VK_IMAGE_USAGE_2_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR");
            case VK_IMAGE_USAGE_2_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR:
                return std::string("VK_IMAGE_USAGE_2_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR");
            case VK_IMAGE_USAGE_2_TILE_MEMORY_BIT_QCOM:
                return std::string("VK_IMAGE_USAGE_2_TILE_MEMORY_BIT_QCOM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkImageViewCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkImageViewCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkImageViewCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DYNAMIC_BIT_EXT:
                return std::string("VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DYNAMIC_BIT_EXT");
            case VK_IMAGE_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
                return std::string("VK_IMAGE_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT");
            case VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DEFERRED_BIT_EXT:
                return std::string("VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DEFERRED_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectCommandsInputModeFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkIndirectCommandsInputModeFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkIndirectCommandsInputModeFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_INDIRECT_COMMANDS_INPUT_MODE_VULKAN_INDEX_BUFFER_EXT:
                return std::string("VK_INDIRECT_COMMANDS_INPUT_MODE_VULKAN_INDEX_BUFFER_EXT");
            case VK_INDIRECT_COMMANDS_INPUT_MODE_DXGI_INDEX_BUFFER_EXT:
                return std::string("VK_INDIRECT_COMMANDS_INPUT_MODE_DXGI_INDEX_BUFFER_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectCommandsLayoutUsageFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkIndirectCommandsLayoutUsageFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkIndirectCommandsLayoutUsageFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_EXPLICIT_PREPROCESS_BIT_EXT:
                return std::string("VK_INDIRECT_COMMANDS_LAYOUT_USAGE_EXPLICIT_PREPROCESS_BIT_EXT");
            case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_EXT:
                return std::string("VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectCommandsLayoutUsageFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkIndirectCommandsLayoutUsageFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkIndirectCommandsLayoutUsageFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_EXPLICIT_PREPROCESS_BIT_NV:
                return std::string("VK_INDIRECT_COMMANDS_LAYOUT_USAGE_EXPLICIT_PREPROCESS_BIT_NV");
            case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_INDEXED_SEQUENCES_BIT_NV:
                return std::string("VK_INDIRECT_COMMANDS_LAYOUT_USAGE_INDEXED_SEQUENCES_BIT_NV");
            case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_NV:
                return std::string("VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectStateFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkIndirectStateFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkIndirectStateFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_INDIRECT_STATE_FLAG_FRONTFACE_BIT_NV:
                return std::string("VK_INDIRECT_STATE_FLAG_FRONTFACE_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkInstanceCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkInstanceCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkInstanceCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR:
                return std::string("VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkMacOSSurfaceCreateFlagsMVK_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkMacOSSurfaceCreateFlagsMVK>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryAllocateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkMemoryAllocateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkMemoryAllocateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_MEMORY_ALLOCATE_DEVICE_MASK_BIT:
                return std::string("VK_MEMORY_ALLOCATE_DEVICE_MASK_BIT");
            case VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT:
                return std::string("VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT");
            case VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT:
                return std::string("VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT");
            case VK_MEMORY_ALLOCATE_ZERO_INITIALIZE_BIT_EXT:
                return std::string("VK_MEMORY_ALLOCATE_ZERO_INITIALIZE_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryDecompressionMethodFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkMemoryDecompressionMethodFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkMemoryDecompressionMethodFlagsEXT>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_MEMORY_DECOMPRESSION_METHOD_GDEFLATE_1_0_BIT_EXT:
                return std::string("VK_MEMORY_DECOMPRESSION_METHOD_GDEFLATE_1_0_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryHeapFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkMemoryHeapFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkMemoryHeapFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_MEMORY_HEAP_DEVICE_LOCAL_BIT:
                return std::string("VK_MEMORY_HEAP_DEVICE_LOCAL_BIT");
            case VK_MEMORY_HEAP_MULTI_INSTANCE_BIT:
                return std::string("VK_MEMORY_HEAP_MULTI_INSTANCE_BIT");
            case VK_MEMORY_HEAP_TILE_MEMORY_BIT_QCOM:
                return std::string("VK_MEMORY_HEAP_TILE_MEMORY_BIT_QCOM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryMapFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkMemoryMapFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkMemoryMapFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_MEMORY_MAP_PLACED_BIT_EXT:
                return std::string("VK_MEMORY_MAP_PLACED_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryPropertyFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkMemoryPropertyFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkMemoryPropertyFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT:
                return std::string("VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT");
            case VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT:
                return std::string("VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT");
            case VK_MEMORY_PROPERTY_HOST_COHERENT_BIT:
                return std::string("VK_MEMORY_PROPERTY_HOST_COHERENT_BIT");
            case VK_MEMORY_PROPERTY_HOST_CACHED_BIT:
                return std::string("VK_MEMORY_PROPERTY_HOST_CACHED_BIT");
            case VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT:
                return std::string("VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT");
            case VK_MEMORY_PROPERTY_PROTECTED_BIT:
                return std::string("VK_MEMORY_PROPERTY_PROTECTED_BIT");
            case VK_MEMORY_PROPERTY_DEVICE_COHERENT_BIT_AMD:
                return std::string("VK_MEMORY_PROPERTY_DEVICE_COHERENT_BIT_AMD");
            case VK_MEMORY_PROPERTY_DEVICE_UNCACHED_BIT_AMD:
                return std::string("VK_MEMORY_PROPERTY_DEVICE_UNCACHED_BIT_AMD");
            case VK_MEMORY_PROPERTY_RDMA_CAPABLE_BIT_NV:
                return std::string("VK_MEMORY_PROPERTY_RDMA_CAPABLE_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryUnmapFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkMemoryUnmapFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkMemoryUnmapFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_MEMORY_UNMAP_RESERVE_BIT_EXT:
                return std::string("VK_MEMORY_UNMAP_RESERVE_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkMetalSurfaceCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkMetalSurfaceCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkMicromapCreateFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkMicromapCreateFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkMicromapCreateFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_MICROMAP_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_EXT:
                return std::string("VK_MICROMAP_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowExecuteFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkOpticalFlowExecuteFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkOpticalFlowExecuteFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_OPTICAL_FLOW_EXECUTE_DISABLE_TEMPORAL_HINTS_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_EXECUTE_DISABLE_TEMPORAL_HINTS_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowGridSizeFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkOpticalFlowGridSizeFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkOpticalFlowGridSizeFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_NV:
                return std::string("VK_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_NV");
            case VK_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_NV");
            case VK_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_NV");
            case VK_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_NV");
            case VK_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowSessionCreateFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkOpticalFlowSessionCreateFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkOpticalFlowSessionCreateFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_HINT_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_HINT_BIT_NV");
            case VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_COST_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_COST_BIT_NV");
            case VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_GLOBAL_FLOW_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_GLOBAL_FLOW_BIT_NV");
            case VK_OPTICAL_FLOW_SESSION_CREATE_ALLOW_REGIONS_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_SESSION_CREATE_ALLOW_REGIONS_BIT_NV");
            case VK_OPTICAL_FLOW_SESSION_CREATE_BOTH_DIRECTIONS_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_SESSION_CREATE_BOTH_DIRECTIONS_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowUsageFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkOpticalFlowUsageFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkOpticalFlowUsageFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_OPTICAL_FLOW_USAGE_UNKNOWN_NV:
                return std::string("VK_OPTICAL_FLOW_USAGE_UNKNOWN_NV");
            case VK_OPTICAL_FLOW_USAGE_INPUT_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_USAGE_INPUT_BIT_NV");
            case VK_OPTICAL_FLOW_USAGE_OUTPUT_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_USAGE_OUTPUT_BIT_NV");
            case VK_OPTICAL_FLOW_USAGE_HINT_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_USAGE_HINT_BIT_NV");
            case VK_OPTICAL_FLOW_USAGE_COST_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_USAGE_COST_BIT_NV");
            case VK_OPTICAL_FLOW_USAGE_GLOBAL_FLOW_BIT_NV:
                return std::string("VK_OPTICAL_FLOW_USAGE_GLOBAL_FLOW_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPartitionedAccelerationStructureInstanceFlagsNV_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPartitionedAccelerationStructureInstanceFlagsNV>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPartitionedAccelerationStructureInstanceFlagsNV>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_TRIANGLE_FACING_CULL_DISABLE_BIT_NV:
                return std::string("VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_TRIANGLE_FACING_CULL_DISABLE_BIT_NV");
            case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_TRIANGLE_FLIP_FACING_BIT_NV:
                return std::string("VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_TRIANGLE_FLIP_FACING_BIT_NV");
            case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_FORCE_OPAQUE_BIT_NV:
                return std::string("VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_FORCE_OPAQUE_BIT_NV");
            case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_FORCE_NO_OPAQUE_BIT_NV:
                return std::string("VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_FORCE_NO_OPAQUE_BIT_NV");
            case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_ENABLE_EXPLICIT_BOUNDING_BOX_NV:
                return std::string("VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_ENABLE_EXPLICIT_BOUNDING_BOX_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPastPresentationTimingFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPastPresentationTimingFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPastPresentationTimingFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PAST_PRESENTATION_TIMING_ALLOW_PARTIAL_RESULTS_BIT_EXT:
                return std::string("VK_PAST_PRESENTATION_TIMING_ALLOW_PARTIAL_RESULTS_BIT_EXT");
            case VK_PAST_PRESENTATION_TIMING_ALLOW_OUT_OF_ORDER_RESULTS_BIT_EXT:
                return std::string("VK_PAST_PRESENTATION_TIMING_ALLOW_OUT_OF_ORDER_RESULTS_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPeerMemoryFeatureFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPeerMemoryFeatureFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPeerMemoryFeatureFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PEER_MEMORY_FEATURE_COPY_SRC_BIT:
                return std::string("VK_PEER_MEMORY_FEATURE_COPY_SRC_BIT");
            case VK_PEER_MEMORY_FEATURE_COPY_DST_BIT:
                return std::string("VK_PEER_MEMORY_FEATURE_COPY_DST_BIT");
            case VK_PEER_MEMORY_FEATURE_GENERIC_SRC_BIT:
                return std::string("VK_PEER_MEMORY_FEATURE_GENERIC_SRC_BIT");
            case VK_PEER_MEMORY_FEATURE_GENERIC_DST_BIT:
                return std::string("VK_PEER_MEMORY_FEATURE_GENERIC_DST_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceCounterDescriptionFlagsARM_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPerformanceCounterDescriptionFlagsARM>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceCounterDescriptionFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPerformanceCounterDescriptionFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPerformanceCounterDescriptionFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PERFORMANCE_COUNTER_DESCRIPTION_PERFORMANCE_IMPACTING_BIT_KHR:
                return std::string("VK_PERFORMANCE_COUNTER_DESCRIPTION_PERFORMANCE_IMPACTING_BIT_KHR");
            case VK_PERFORMANCE_COUNTER_DESCRIPTION_CONCURRENTLY_IMPACTED_BIT_KHR:
                return std::string("VK_PERFORMANCE_COUNTER_DESCRIPTION_CONCURRENTLY_IMPACTED_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPhysicalDeviceGpaPropertiesFlagsAMD_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPhysicalDeviceGpaPropertiesFlagsAMD>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPhysicalDeviceSchedulingControlsFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPhysicalDeviceSchedulingControlsFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPhysicalDeviceSchedulingControlsFlagsARM>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_SHADER_CORE_COUNT_ARM:
                return std::string("VK_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_SHADER_CORE_COUNT_ARM");
            case VK_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_DISPATCH_PARAMETERS_ARM:
                return std::string("VK_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_DISPATCH_PARAMETERS_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCacheCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineCacheCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineCacheCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_CACHE_CREATE_EXTERNALLY_SYNCHRONIZED_BIT:
                return std::string("VK_PIPELINE_CACHE_CREATE_EXTERNALLY_SYNCHRONIZED_BIT");
            case VK_PIPELINE_CACHE_CREATE_INTERNALLY_SYNCHRONIZED_MERGE_BIT_KHR:
                return std::string("VK_PIPELINE_CACHE_CREATE_INTERNALLY_SYNCHRONIZED_MERGE_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineColorBlendStateCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineColorBlendStateCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineColorBlendStateCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_COLOR_BLEND_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_BIT_EXT:
                return std::string("VK_PIPELINE_COLOR_BLEND_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCompilerControlFlagsAMD_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineCompilerControlFlagsAMD>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCoverageModulationStateCreateFlagsNV_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineCoverageModulationStateCreateFlagsNV>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCoverageReductionStateCreateFlagsNV_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineCoverageReductionStateCreateFlagsNV>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCoverageToColorStateCreateFlagsNV_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineCoverageToColorStateCreateFlagsNV>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_CREATE_DISABLE_OPTIMIZATION_BIT:
                return std::string("VK_PIPELINE_CREATE_DISABLE_OPTIMIZATION_BIT");
            case VK_PIPELINE_CREATE_ALLOW_DERIVATIVES_BIT:
                return std::string("VK_PIPELINE_CREATE_ALLOW_DERIVATIVES_BIT");
            case VK_PIPELINE_CREATE_DERIVATIVE_BIT:
                return std::string("VK_PIPELINE_CREATE_DERIVATIVE_BIT");
            case VK_PIPELINE_CREATE_DISPATCH_BASE_BIT:
                return std::string("VK_PIPELINE_CREATE_DISPATCH_BASE_BIT");
            case VK_PIPELINE_CREATE_VIEW_INDEX_FROM_DEVICE_INDEX_BIT:
                return std::string("VK_PIPELINE_CREATE_VIEW_INDEX_FROM_DEVICE_INDEX_BIT");
            case VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT:
                return std::string("VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT");
            case VK_PIPELINE_CREATE_EARLY_RETURN_ON_FAILURE_BIT:
                return std::string("VK_PIPELINE_CREATE_EARLY_RETURN_ON_FAILURE_BIT");
            case VK_PIPELINE_CREATE_NO_PROTECTED_ACCESS_BIT:
                return std::string("VK_PIPELINE_CREATE_NO_PROTECTED_ACCESS_BIT");
            case VK_PIPELINE_CREATE_PROTECTED_ACCESS_ONLY_BIT:
                return std::string("VK_PIPELINE_CREATE_PROTECTED_ACCESS_ONLY_BIT");
            case VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR");
            case VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR");
            case VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR");
            case VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR");
            case VK_PIPELINE_CREATE_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR");
            case VK_PIPELINE_CREATE_RAY_TRACING_SKIP_AABBS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_SKIP_AABBS_BIT_KHR");
            case VK_PIPELINE_CREATE_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR");
            case VK_PIPELINE_CREATE_DEFER_COMPILE_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_DEFER_COMPILE_BIT_NV");
            case VK_PIPELINE_CREATE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT");
            case VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR");
            case VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR");
            case VK_PIPELINE_CREATE_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR");
            case VK_PIPELINE_CREATE_INDIRECT_BINDABLE_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_INDIRECT_BINDABLE_BIT_NV");
            case VK_PIPELINE_CREATE_LIBRARY_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_LIBRARY_BIT_KHR");
            case VK_PIPELINE_CREATE_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_PIPELINE_CREATE_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT");
            case VK_PIPELINE_CREATE_LINK_TIME_OPTIMIZATION_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_LINK_TIME_OPTIMIZATION_BIT_EXT");
            case VK_PIPELINE_CREATE_RAY_TRACING_ALLOW_MOTION_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_ALLOW_MOTION_BIT_NV");
            case VK_PIPELINE_CREATE_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT");
            case VK_PIPELINE_CREATE_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT");
            case VK_PIPELINE_CREATE_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV");
            case VK_PIPELINE_CREATE_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCreateFlags2_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineCreateFlags2>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineCreateFlags2>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_CREATE_2_DISABLE_OPTIMIZATION_BIT:
                return std::string("VK_PIPELINE_CREATE_2_DISABLE_OPTIMIZATION_BIT");
            case VK_PIPELINE_CREATE_2_ALLOW_DERIVATIVES_BIT:
                return std::string("VK_PIPELINE_CREATE_2_ALLOW_DERIVATIVES_BIT");
            case VK_PIPELINE_CREATE_2_DERIVATIVE_BIT:
                return std::string("VK_PIPELINE_CREATE_2_DERIVATIVE_BIT");
            case VK_PIPELINE_CREATE_2_VIEW_INDEX_FROM_DEVICE_INDEX_BIT:
                return std::string("VK_PIPELINE_CREATE_2_VIEW_INDEX_FROM_DEVICE_INDEX_BIT");
            case VK_PIPELINE_CREATE_2_DISPATCH_BASE_BIT:
                return std::string("VK_PIPELINE_CREATE_2_DISPATCH_BASE_BIT");
            case VK_PIPELINE_CREATE_2_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT:
                return std::string("VK_PIPELINE_CREATE_2_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT");
            case VK_PIPELINE_CREATE_2_EARLY_RETURN_ON_FAILURE_BIT:
                return std::string("VK_PIPELINE_CREATE_2_EARLY_RETURN_ON_FAILURE_BIT");
            case VK_PIPELINE_CREATE_2_NO_PROTECTED_ACCESS_BIT:
                return std::string("VK_PIPELINE_CREATE_2_NO_PROTECTED_ACCESS_BIT");
            case VK_PIPELINE_CREATE_2_PROTECTED_ACCESS_ONLY_BIT:
                return std::string("VK_PIPELINE_CREATE_2_PROTECTED_ACCESS_ONLY_BIT");
            case VK_PIPELINE_CREATE_2_EXECUTION_GRAPH_BIT_AMDX:
                return std::string("VK_PIPELINE_CREATE_2_EXECUTION_GRAPH_BIT_AMDX");
            case VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_SPHERES_AND_LINEAR_SWEPT_SPHERES_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_SPHERES_AND_LINEAR_SWEPT_SPHERES_BIT_NV");
            case VK_PIPELINE_CREATE_2_ENABLE_LEGACY_DITHERING_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_ENABLE_LEGACY_DITHERING_BIT_EXT");
            case VK_PIPELINE_CREATE_2_DEFER_COMPILE_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_2_DEFER_COMPILE_BIT_NV");
            case VK_PIPELINE_CREATE_2_CAPTURE_STATISTICS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_CAPTURE_STATISTICS_BIT_KHR");
            case VK_PIPELINE_CREATE_2_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR");
            case VK_PIPELINE_CREATE_2_LINK_TIME_OPTIMIZATION_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_LINK_TIME_OPTIMIZATION_BIT_EXT");
            case VK_PIPELINE_CREATE_2_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT");
            case VK_PIPELINE_CREATE_2_LIBRARY_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_LIBRARY_BIT_KHR");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_AABBS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_AABBS_BIT_KHR");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR");
            case VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_NV");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MOTION_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MOTION_BIT_NV");
            case VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR");
            case VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT");
            case VK_PIPELINE_CREATE_2_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT");
            case VK_PIPELINE_CREATE_2_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV");
            case VK_PIPELINE_CREATE_2_DESCRIPTOR_BUFFER_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_DESCRIPTOR_BUFFER_BIT_EXT");
            case VK_PIPELINE_CREATE_2_DISALLOW_OPACITY_MICROMAP_BIT_ARM:
                return std::string("VK_PIPELINE_CREATE_2_DISALLOW_OPACITY_MICROMAP_BIT_ARM");
            case VK_PIPELINE_CREATE_2_INSTRUMENT_SHADERS_BIT_ARM:
                return std::string("VK_PIPELINE_CREATE_2_INSTRUMENT_SHADERS_BIT_ARM");
            case VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR");
            case VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_EXT");
            case VK_PIPELINE_CREATE_2_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE:
                return std::string("VK_PIPELINE_CREATE_2_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR");
            case VK_PIPELINE_CREATE_2_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_KHR:
                return std::string("VK_PIPELINE_CREATE_2_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_KHR");
            case VK_PIPELINE_CREATE_2_64_BIT_INDEXING_BIT_EXT:
                return std::string("VK_PIPELINE_CREATE_2_64_BIT_INDEXING_BIT_EXT");
            case VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MULTI_LEVEL_ACCELERATION_STRUCTURES_BIT_AMDX:
                return std::string("VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MULTI_LEVEL_ACCELERATION_STRUCTURES_BIT_AMDX");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCreationFeedbackFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineCreationFeedbackFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineCreationFeedbackFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_CREATION_FEEDBACK_VALID_BIT:
                return std::string("VK_PIPELINE_CREATION_FEEDBACK_VALID_BIT");
            case VK_PIPELINE_CREATION_FEEDBACK_APPLICATION_PIPELINE_CACHE_HIT_BIT:
                return std::string("VK_PIPELINE_CREATION_FEEDBACK_APPLICATION_PIPELINE_CACHE_HIT_BIT");
            case VK_PIPELINE_CREATION_FEEDBACK_BASE_PIPELINE_ACCELERATION_BIT:
                return std::string("VK_PIPELINE_CREATION_FEEDBACK_BASE_PIPELINE_ACCELERATION_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineDepthStencilStateCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineDepthStencilStateCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineDepthStencilStateCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT:
                return std::string("VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT");
            case VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT:
                return std::string("VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineDiscardRectangleStateCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineDiscardRectangleStateCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineDynamicStateCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineDynamicStateCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineInputAssemblyStateCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineInputAssemblyStateCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineLayoutCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineLayoutCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineLayoutCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_LAYOUT_CREATE_INDEPENDENT_SETS_BIT_EXT:
                return std::string("VK_PIPELINE_LAYOUT_CREATE_INDEPENDENT_SETS_BIT_EXT");
            case VK_PIPELINE_LAYOUT_CREATE_NO_TASK_SHADER_BIT_KHR:
                return std::string("VK_PIPELINE_LAYOUT_CREATE_NO_TASK_SHADER_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineMultisampleStateCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineMultisampleStateCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineRasterizationConservativeStateCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineRasterizationConservativeStateCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineRasterizationDepthClipStateCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineRasterizationDepthClipStateCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineRasterizationStateCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineRasterizationStateCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineRasterizationStateStreamCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineRasterizationStateStreamCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineShaderStageCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineShaderStageCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineShaderStageCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT:
                return std::string("VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT");
            case VK_PIPELINE_SHADER_STAGE_CREATE_REQUIRE_FULL_SUBGROUPS_BIT:
                return std::string("VK_PIPELINE_SHADER_STAGE_CREATE_REQUIRE_FULL_SUBGROUPS_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineStageFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineStageFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineStageFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT:
                return std::string("VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT");
            case VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT:
                return std::string("VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT");
            case VK_PIPELINE_STAGE_VERTEX_INPUT_BIT:
                return std::string("VK_PIPELINE_STAGE_VERTEX_INPUT_BIT");
            case VK_PIPELINE_STAGE_VERTEX_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_VERTEX_SHADER_BIT");
            case VK_PIPELINE_STAGE_TESSELLATION_CONTROL_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_TESSELLATION_CONTROL_SHADER_BIT");
            case VK_PIPELINE_STAGE_TESSELLATION_EVALUATION_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_TESSELLATION_EVALUATION_SHADER_BIT");
            case VK_PIPELINE_STAGE_GEOMETRY_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_GEOMETRY_SHADER_BIT");
            case VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT");
            case VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT:
                return std::string("VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT");
            case VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT:
                return std::string("VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT");
            case VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT:
                return std::string("VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT");
            case VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT");
            case VK_PIPELINE_STAGE_TRANSFER_BIT:
                return std::string("VK_PIPELINE_STAGE_TRANSFER_BIT");
            case VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT:
                return std::string("VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT");
            case VK_PIPELINE_STAGE_HOST_BIT:
                return std::string("VK_PIPELINE_STAGE_HOST_BIT");
            case VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT:
                return std::string("VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT");
            case VK_PIPELINE_STAGE_ALL_COMMANDS_BIT:
                return std::string("VK_PIPELINE_STAGE_ALL_COMMANDS_BIT");
            case VK_PIPELINE_STAGE_NONE:
                return std::string("VK_PIPELINE_STAGE_NONE");
            case VK_PIPELINE_STAGE_TRANSFORM_FEEDBACK_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_TRANSFORM_FEEDBACK_BIT_EXT");
            case VK_PIPELINE_STAGE_CONDITIONAL_RENDERING_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_CONDITIONAL_RENDERING_BIT_EXT");
            case VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR");
            case VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR");
            case VK_PIPELINE_STAGE_FRAGMENT_DENSITY_PROCESS_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_FRAGMENT_DENSITY_PROCESS_BIT_EXT");
            case VK_PIPELINE_STAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR");
            case VK_PIPELINE_STAGE_TASK_SHADER_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_TASK_SHADER_BIT_EXT");
            case VK_PIPELINE_STAGE_MESH_SHADER_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_MESH_SHADER_BIT_EXT");
            case VK_PIPELINE_STAGE_COMMAND_PREPROCESS_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_COMMAND_PREPROCESS_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineStageFlags2_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPipelineStageFlags2>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPipelineStageFlags2>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_PIPELINE_STAGE_2_NONE:
                return std::string("VK_PIPELINE_STAGE_2_NONE");
            case VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT:
                return std::string("VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT");
            case VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT:
                return std::string("VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT");
            case VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT:
                return std::string("VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT");
            case VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT");
            case VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT");
            case VK_PIPELINE_STAGE_2_TESSELLATION_EVALUATION_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_2_TESSELLATION_EVALUATION_SHADER_BIT");
            case VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT");
            case VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT");
            case VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT:
                return std::string("VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT");
            case VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT:
                return std::string("VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT");
            case VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT:
                return std::string("VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT");
            case VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT:
                return std::string("VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT");
            case VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT:
                return std::string("VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT");
            case VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT:
                return std::string("VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT");
            case VK_PIPELINE_STAGE_2_HOST_BIT:
                return std::string("VK_PIPELINE_STAGE_2_HOST_BIT");
            case VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT:
                return std::string("VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT");
            case VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT:
                return std::string("VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT");
            case VK_PIPELINE_STAGE_2_COPY_BIT:
                return std::string("VK_PIPELINE_STAGE_2_COPY_BIT");
            case VK_PIPELINE_STAGE_2_RESOLVE_BIT:
                return std::string("VK_PIPELINE_STAGE_2_RESOLVE_BIT");
            case VK_PIPELINE_STAGE_2_BLIT_BIT:
                return std::string("VK_PIPELINE_STAGE_2_BLIT_BIT");
            case VK_PIPELINE_STAGE_2_CLEAR_BIT:
                return std::string("VK_PIPELINE_STAGE_2_CLEAR_BIT");
            case VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT:
                return std::string("VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT");
            case VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT:
                return std::string("VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT");
            case VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT:
                return std::string("VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT");
            case VK_PIPELINE_STAGE_2_VIDEO_DECODE_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_2_VIDEO_DECODE_BIT_KHR");
            case VK_PIPELINE_STAGE_2_VIDEO_ENCODE_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_2_VIDEO_ENCODE_BIT_KHR");
            case VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT");
            case VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT");
            case VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT");
            case VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR");
            case VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR");
            case VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR");
            case VK_PIPELINE_STAGE_2_FRAGMENT_DENSITY_PROCESS_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_FRAGMENT_DENSITY_PROCESS_BIT_EXT");
            case VK_PIPELINE_STAGE_2_TASK_SHADER_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_TASK_SHADER_BIT_EXT");
            case VK_PIPELINE_STAGE_2_MESH_SHADER_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_MESH_SHADER_BIT_EXT");
            case VK_PIPELINE_STAGE_2_SUBPASS_SHADER_BIT_HUAWEI:
                return std::string("VK_PIPELINE_STAGE_2_SUBPASS_SHADER_BIT_HUAWEI");
            case VK_PIPELINE_STAGE_2_INVOCATION_MASK_BIT_HUAWEI:
                return std::string("VK_PIPELINE_STAGE_2_INVOCATION_MASK_BIT_HUAWEI");
            case VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR");
            case VK_PIPELINE_STAGE_2_MICROMAP_BUILD_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_MICROMAP_BUILD_BIT_EXT");
            case VK_PIPELINE_STAGE_2_CLUSTER_CULLING_SHADER_BIT_HUAWEI:
                return std::string("VK_PIPELINE_STAGE_2_CLUSTER_CULLING_SHADER_BIT_HUAWEI");
            case VK_PIPELINE_STAGE_2_OPTICAL_FLOW_BIT_NV:
                return std::string("VK_PIPELINE_STAGE_2_OPTICAL_FLOW_BIT_NV");
            case VK_PIPELINE_STAGE_2_DATA_GRAPH_BIT_ARM:
                return std::string("VK_PIPELINE_STAGE_2_DATA_GRAPH_BIT_ARM");
            case VK_PIPELINE_STAGE_2_COPY_INDIRECT_BIT_KHR:
                return std::string("VK_PIPELINE_STAGE_2_COPY_INDIRECT_BIT_KHR");
            case VK_PIPELINE_STAGE_2_MEMORY_DECOMPRESSION_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_MEMORY_DECOMPRESSION_BIT_EXT");
            case VK_PIPELINE_STAGE_2_CONVERT_COOPERATIVE_VECTOR_MATRIX_BIT_EXT:
                return std::string("VK_PIPELINE_STAGE_2_CONVERT_COOPERATIVE_VECTOR_MATRIX_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineTessellationStateCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineTessellationStateCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineVertexInputStateCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineVertexInputStateCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineViewportStateCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineViewportStateCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineViewportSwizzleStateCreateFlagsNV_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkPipelineViewportSwizzleStateCreateFlagsNV>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentGravityFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPresentGravityFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPresentGravityFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PRESENT_GRAVITY_MIN_BIT_KHR:
                return std::string("VK_PRESENT_GRAVITY_MIN_BIT_KHR");
            case VK_PRESENT_GRAVITY_MAX_BIT_KHR:
                return std::string("VK_PRESENT_GRAVITY_MAX_BIT_KHR");
            case VK_PRESENT_GRAVITY_CENTERED_BIT_KHR:
                return std::string("VK_PRESENT_GRAVITY_CENTERED_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentScalingFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPresentScalingFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPresentScalingFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PRESENT_SCALING_ONE_TO_ONE_BIT_KHR:
                return std::string("VK_PRESENT_SCALING_ONE_TO_ONE_BIT_KHR");
            case VK_PRESENT_SCALING_ASPECT_RATIO_STRETCH_BIT_KHR:
                return std::string("VK_PRESENT_SCALING_ASPECT_RATIO_STRETCH_BIT_KHR");
            case VK_PRESENT_SCALING_STRETCH_BIT_KHR:
                return std::string("VK_PRESENT_SCALING_STRETCH_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentStageFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPresentStageFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPresentStageFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PRESENT_STAGE_QUEUE_OPERATIONS_END_BIT_EXT:
                return std::string("VK_PRESENT_STAGE_QUEUE_OPERATIONS_END_BIT_EXT");
            case VK_PRESENT_STAGE_REQUEST_DEQUEUED_BIT_EXT:
                return std::string("VK_PRESENT_STAGE_REQUEST_DEQUEUED_BIT_EXT");
            case VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_OUT_BIT_EXT:
                return std::string("VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_OUT_BIT_EXT");
            case VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_VISIBLE_BIT_EXT:
                return std::string("VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_VISIBLE_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentTimingInfoFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPresentTimingInfoFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPresentTimingInfoFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PRESENT_TIMING_INFO_PRESENT_AT_RELATIVE_TIME_BIT_EXT:
                return std::string("VK_PRESENT_TIMING_INFO_PRESENT_AT_RELATIVE_TIME_BIT_EXT");
            case VK_PRESENT_TIMING_INFO_PRESENT_AT_NEAREST_REFRESH_CYCLE_BIT_EXT:
                return std::string("VK_PRESENT_TIMING_INFO_PRESENT_AT_NEAREST_REFRESH_CYCLE_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkPrivateDataSlotCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkPrivateDataSlotCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkPrivateDataSlotCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_PRIVATE_DATA_SLOT_CREATE_BASE_OBJECT_HANDLE_BIT_NV:
                return std::string("VK_PRIVATE_DATA_SLOT_CREATE_BASE_OBJECT_HANDLE_BIT_NV");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryControlFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkQueryControlFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkQueryControlFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_QUERY_CONTROL_PRECISE_BIT:
                return std::string("VK_QUERY_CONTROL_PRECISE_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryPipelineStatisticFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkQueryPipelineStatisticFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkQueryPipelineStatisticFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_QUERY_PIPELINE_STATISTIC_INPUT_ASSEMBLY_VERTICES_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_INPUT_ASSEMBLY_VERTICES_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_INPUT_ASSEMBLY_PRIMITIVES_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_INPUT_ASSEMBLY_PRIMITIVES_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_VERTEX_SHADER_INVOCATIONS_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_VERTEX_SHADER_INVOCATIONS_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_GEOMETRY_SHADER_INVOCATIONS_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_GEOMETRY_SHADER_INVOCATIONS_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_GEOMETRY_SHADER_PRIMITIVES_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_GEOMETRY_SHADER_PRIMITIVES_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_CLIPPING_INVOCATIONS_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_CLIPPING_INVOCATIONS_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_CLIPPING_PRIMITIVES_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_CLIPPING_PRIMITIVES_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_FRAGMENT_SHADER_INVOCATIONS_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_FRAGMENT_SHADER_INVOCATIONS_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_TESSELLATION_CONTROL_SHADER_PATCHES_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_TESSELLATION_CONTROL_SHADER_PATCHES_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_TESSELLATION_EVALUATION_SHADER_INVOCATIONS_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_TESSELLATION_EVALUATION_SHADER_INVOCATIONS_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_COMPUTE_SHADER_INVOCATIONS_BIT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_COMPUTE_SHADER_INVOCATIONS_BIT");
            case VK_QUERY_PIPELINE_STATISTIC_TASK_SHADER_INVOCATIONS_BIT_EXT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_TASK_SHADER_INVOCATIONS_BIT_EXT");
            case VK_QUERY_PIPELINE_STATISTIC_MESH_SHADER_INVOCATIONS_BIT_EXT:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_MESH_SHADER_INVOCATIONS_BIT_EXT");
            case VK_QUERY_PIPELINE_STATISTIC_CLUSTER_CULLING_SHADER_INVOCATIONS_BIT_HUAWEI:
                return std::string("VK_QUERY_PIPELINE_STATISTIC_CLUSTER_CULLING_SHADER_INVOCATIONS_BIT_HUAWEI");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryPoolCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkQueryPoolCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkQueryPoolCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_QUERY_POOL_CREATE_RESET_BIT_KHR:
                return std::string("VK_QUERY_POOL_CREATE_RESET_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryResultFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkQueryResultFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkQueryResultFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_QUERY_RESULT_64_BIT:
                return std::string("VK_QUERY_RESULT_64_BIT");
            case VK_QUERY_RESULT_WAIT_BIT:
                return std::string("VK_QUERY_RESULT_WAIT_BIT");
            case VK_QUERY_RESULT_WITH_AVAILABILITY_BIT:
                return std::string("VK_QUERY_RESULT_WITH_AVAILABILITY_BIT");
            case VK_QUERY_RESULT_PARTIAL_BIT:
                return std::string("VK_QUERY_RESULT_PARTIAL_BIT");
            case VK_QUERY_RESULT_WITH_STATUS_BIT_KHR:
                return std::string("VK_QUERY_RESULT_WITH_STATUS_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkQueueFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkQueueFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkQueueFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_QUEUE_GRAPHICS_BIT:
                return std::string("VK_QUEUE_GRAPHICS_BIT");
            case VK_QUEUE_COMPUTE_BIT:
                return std::string("VK_QUEUE_COMPUTE_BIT");
            case VK_QUEUE_TRANSFER_BIT:
                return std::string("VK_QUEUE_TRANSFER_BIT");
            case VK_QUEUE_SPARSE_BINDING_BIT:
                return std::string("VK_QUEUE_SPARSE_BINDING_BIT");
            case VK_QUEUE_PROTECTED_BIT:
                return std::string("VK_QUEUE_PROTECTED_BIT");
            case VK_QUEUE_VIDEO_DECODE_BIT_KHR:
                return std::string("VK_QUEUE_VIDEO_DECODE_BIT_KHR");
            case VK_QUEUE_VIDEO_ENCODE_BIT_KHR:
                return std::string("VK_QUEUE_VIDEO_ENCODE_BIT_KHR");
            case VK_QUEUE_OPTICAL_FLOW_BIT_NV:
                return std::string("VK_QUEUE_OPTICAL_FLOW_BIT_NV");
            case VK_QUEUE_DATA_GRAPH_BIT_ARM:
                return std::string("VK_QUEUE_DATA_GRAPH_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkRenderPassCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkRenderPassCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkRenderPassCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_RENDER_PASS_CREATE_TRANSFORM_BIT_QCOM:
                return std::string("VK_RENDER_PASS_CREATE_TRANSFORM_BIT_QCOM");
            case VK_RENDER_PASS_CREATE_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE:
                return std::string("VK_RENDER_PASS_CREATE_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkRenderingAttachmentFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkRenderingAttachmentFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkRenderingAttachmentFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_RENDERING_ATTACHMENT_INPUT_ATTACHMENT_FEEDBACK_BIT_KHR:
                return std::string("VK_RENDERING_ATTACHMENT_INPUT_ATTACHMENT_FEEDBACK_BIT_KHR");
            case VK_RENDERING_ATTACHMENT_RESOLVE_SKIP_TRANSFER_FUNCTION_BIT_KHR:
                return std::string("VK_RENDERING_ATTACHMENT_RESOLVE_SKIP_TRANSFER_FUNCTION_BIT_KHR");
            case VK_RENDERING_ATTACHMENT_RESOLVE_ENABLE_TRANSFER_FUNCTION_BIT_KHR:
                return std::string("VK_RENDERING_ATTACHMENT_RESOLVE_ENABLE_TRANSFER_FUNCTION_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkRenderingFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkRenderingFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkRenderingFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_RENDERING_CONTENTS_SECONDARY_COMMAND_BUFFERS_BIT:
                return std::string("VK_RENDERING_CONTENTS_SECONDARY_COMMAND_BUFFERS_BIT");
            case VK_RENDERING_SUSPENDING_BIT:
                return std::string("VK_RENDERING_SUSPENDING_BIT");
            case VK_RENDERING_RESUMING_BIT:
                return std::string("VK_RENDERING_RESUMING_BIT");
            case VK_RENDERING_ENABLE_LEGACY_DITHERING_BIT_EXT:
                return std::string("VK_RENDERING_ENABLE_LEGACY_DITHERING_BIT_EXT");
            case VK_RENDERING_CONTENTS_INLINE_BIT_KHR:
                return std::string("VK_RENDERING_CONTENTS_INLINE_BIT_KHR");
            case VK_RENDERING_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE:
                return std::string("VK_RENDERING_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE");
            case VK_RENDERING_FRAGMENT_REGION_BIT_EXT:
                return std::string("VK_RENDERING_FRAGMENT_REGION_BIT_EXT");
            case VK_RENDERING_CUSTOM_RESOLVE_BIT_EXT:
                return std::string("VK_RENDERING_CUSTOM_RESOLVE_BIT_EXT");
            case VK_RENDERING_LOCAL_READ_CONCURRENT_ACCESS_CONTROL_BIT_KHR:
                return std::string("VK_RENDERING_LOCAL_READ_CONCURRENT_ACCESS_CONTROL_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkResolveImageFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkResolveImageFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkResolveImageFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_RESOLVE_IMAGE_SKIP_TRANSFER_FUNCTION_BIT_KHR:
                return std::string("VK_RESOLVE_IMAGE_SKIP_TRANSFER_FUNCTION_BIT_KHR");
            case VK_RESOLVE_IMAGE_ENABLE_TRANSFER_FUNCTION_BIT_KHR:
                return std::string("VK_RESOLVE_IMAGE_ENABLE_TRANSFER_FUNCTION_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkResolveModeFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkResolveModeFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkResolveModeFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_RESOLVE_MODE_NONE:
                return std::string("VK_RESOLVE_MODE_NONE");
            case VK_RESOLVE_MODE_SAMPLE_ZERO_BIT:
                return std::string("VK_RESOLVE_MODE_SAMPLE_ZERO_BIT");
            case VK_RESOLVE_MODE_AVERAGE_BIT:
                return std::string("VK_RESOLVE_MODE_AVERAGE_BIT");
            case VK_RESOLVE_MODE_MIN_BIT:
                return std::string("VK_RESOLVE_MODE_MIN_BIT");
            case VK_RESOLVE_MODE_MAX_BIT:
                return std::string("VK_RESOLVE_MODE_MAX_BIT");
            case VK_RESOLVE_MODE_EXTERNAL_FORMAT_DOWNSAMPLE_BIT_ANDROID:
                return std::string("VK_RESOLVE_MODE_EXTERNAL_FORMAT_DOWNSAMPLE_BIT_ANDROID");
            case VK_RESOLVE_MODE_CUSTOM_BIT_EXT:
                return std::string("VK_RESOLVE_MODE_CUSTOM_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSampleCountFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSampleCountFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSampleCountFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SAMPLE_COUNT_1_BIT:
                return std::string("VK_SAMPLE_COUNT_1_BIT");
            case VK_SAMPLE_COUNT_2_BIT:
                return std::string("VK_SAMPLE_COUNT_2_BIT");
            case VK_SAMPLE_COUNT_4_BIT:
                return std::string("VK_SAMPLE_COUNT_4_BIT");
            case VK_SAMPLE_COUNT_8_BIT:
                return std::string("VK_SAMPLE_COUNT_8_BIT");
            case VK_SAMPLE_COUNT_16_BIT:
                return std::string("VK_SAMPLE_COUNT_16_BIT");
            case VK_SAMPLE_COUNT_32_BIT:
                return std::string("VK_SAMPLE_COUNT_32_BIT");
            case VK_SAMPLE_COUNT_64_BIT:
                return std::string("VK_SAMPLE_COUNT_64_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSamplerCreateFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSamplerCreateFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSamplerCreateFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SAMPLER_CREATE_SUBSAMPLED_BIT_EXT:
                return std::string("VK_SAMPLER_CREATE_SUBSAMPLED_BIT_EXT");
            case VK_SAMPLER_CREATE_SUBSAMPLED_COARSE_RECONSTRUCTION_BIT_EXT:
                return std::string("VK_SAMPLER_CREATE_SUBSAMPLED_COARSE_RECONSTRUCTION_BIT_EXT");
            case VK_SAMPLER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
                return std::string("VK_SAMPLER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT");
            case VK_SAMPLER_CREATE_NON_SEAMLESS_CUBE_MAP_BIT_EXT:
                return std::string("VK_SAMPLER_CREATE_NON_SEAMLESS_CUBE_MAP_BIT_EXT");
            case VK_SAMPLER_CREATE_IMAGE_PROCESSING_BIT_QCOM:
                return std::string("VK_SAMPLER_CREATE_IMAGE_PROCESSING_BIT_QCOM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkScreenSurfaceCreateFlagsQNX_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkScreenSurfaceCreateFlagsQNX>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkSemaphoreCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkSemaphoreCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkSemaphoreImportFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSemaphoreImportFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSemaphoreImportFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SEMAPHORE_IMPORT_TEMPORARY_BIT:
                return std::string("VK_SEMAPHORE_IMPORT_TEMPORARY_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSemaphoreWaitFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSemaphoreWaitFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSemaphoreWaitFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SEMAPHORE_WAIT_ANY_BIT:
                return std::string("VK_SEMAPHORE_WAIT_ANY_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderCorePropertiesFlagsAMD_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkShaderCorePropertiesFlagsAMD>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderCreateFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkShaderCreateFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkShaderCreateFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SHADER_CREATE_LINK_STAGE_BIT_EXT:
                return std::string("VK_SHADER_CREATE_LINK_STAGE_BIT_EXT");
            case VK_SHADER_CREATE_DESCRIPTOR_HEAP_BIT_EXT:
                return std::string("VK_SHADER_CREATE_DESCRIPTOR_HEAP_BIT_EXT");
            case VK_SHADER_CREATE_INSTRUMENT_SHADER_BIT_ARM:
                return std::string("VK_SHADER_CREATE_INSTRUMENT_SHADER_BIT_ARM");
            case VK_SHADER_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT_EXT:
                return std::string("VK_SHADER_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT_EXT");
            case VK_SHADER_CREATE_REQUIRE_FULL_SUBGROUPS_BIT_EXT:
                return std::string("VK_SHADER_CREATE_REQUIRE_FULL_SUBGROUPS_BIT_EXT");
            case VK_SHADER_CREATE_NO_TASK_SHADER_BIT_EXT:
                return std::string("VK_SHADER_CREATE_NO_TASK_SHADER_BIT_EXT");
            case VK_SHADER_CREATE_DISPATCH_BASE_BIT_EXT:
                return std::string("VK_SHADER_CREATE_DISPATCH_BASE_BIT_EXT");
            case VK_SHADER_CREATE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_EXT:
                return std::string("VK_SHADER_CREATE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_EXT");
            case VK_SHADER_CREATE_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT:
                return std::string("VK_SHADER_CREATE_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT");
            case VK_SHADER_CREATE_INDIRECT_BINDABLE_BIT_EXT:
                return std::string("VK_SHADER_CREATE_INDIRECT_BINDABLE_BIT_EXT");
            case VK_SHADER_CREATE_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_EXT:
                return std::string("VK_SHADER_CREATE_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_EXT");
            case VK_SHADER_CREATE_64_BIT_INDEXING_BIT_EXT:
                return std::string("VK_SHADER_CREATE_64_BIT_INDEXING_BIT_EXT");
            case VK_SHADER_CREATE_INDEPENDENT_SETS_BIT_KHR:
                return std::string("VK_SHADER_CREATE_INDEPENDENT_SETS_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderModuleCreateFlags_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkShaderModuleCreateFlags>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderStageFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkShaderStageFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkShaderStageFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SHADER_STAGE_VERTEX_BIT:
                return std::string("VK_SHADER_STAGE_VERTEX_BIT");
            case VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT:
                return std::string("VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT");
            case VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT:
                return std::string("VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT");
            case VK_SHADER_STAGE_GEOMETRY_BIT:
                return std::string("VK_SHADER_STAGE_GEOMETRY_BIT");
            case VK_SHADER_STAGE_FRAGMENT_BIT:
                return std::string("VK_SHADER_STAGE_FRAGMENT_BIT");
            case VK_SHADER_STAGE_COMPUTE_BIT:
                return std::string("VK_SHADER_STAGE_COMPUTE_BIT");
            case VK_SHADER_STAGE_ALL_GRAPHICS:
                return std::string("VK_SHADER_STAGE_ALL_GRAPHICS");
            case VK_SHADER_STAGE_ALL:
                return std::string("VK_SHADER_STAGE_ALL");
            case VK_SHADER_STAGE_RAYGEN_BIT_KHR:
                return std::string("VK_SHADER_STAGE_RAYGEN_BIT_KHR");
            case VK_SHADER_STAGE_ANY_HIT_BIT_KHR:
                return std::string("VK_SHADER_STAGE_ANY_HIT_BIT_KHR");
            case VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR:
                return std::string("VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR");
            case VK_SHADER_STAGE_MISS_BIT_KHR:
                return std::string("VK_SHADER_STAGE_MISS_BIT_KHR");
            case VK_SHADER_STAGE_INTERSECTION_BIT_KHR:
                return std::string("VK_SHADER_STAGE_INTERSECTION_BIT_KHR");
            case VK_SHADER_STAGE_CALLABLE_BIT_KHR:
                return std::string("VK_SHADER_STAGE_CALLABLE_BIT_KHR");
            case VK_SHADER_STAGE_TASK_BIT_EXT:
                return std::string("VK_SHADER_STAGE_TASK_BIT_EXT");
            case VK_SHADER_STAGE_MESH_BIT_EXT:
                return std::string("VK_SHADER_STAGE_MESH_BIT_EXT");
            case VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI:
                return std::string("VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI");
            case VK_SHADER_STAGE_CLUSTER_CULLING_BIT_HUAWEI:
                return std::string("VK_SHADER_STAGE_CLUSTER_CULLING_BIT_HUAWEI");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSparseImageFormatFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSparseImageFormatFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSparseImageFormatFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SPARSE_IMAGE_FORMAT_SINGLE_MIPTAIL_BIT:
                return std::string("VK_SPARSE_IMAGE_FORMAT_SINGLE_MIPTAIL_BIT");
            case VK_SPARSE_IMAGE_FORMAT_ALIGNED_MIP_SIZE_BIT:
                return std::string("VK_SPARSE_IMAGE_FORMAT_ALIGNED_MIP_SIZE_BIT");
            case VK_SPARSE_IMAGE_FORMAT_NONSTANDARD_BLOCK_SIZE_BIT:
                return std::string("VK_SPARSE_IMAGE_FORMAT_NONSTANDARD_BLOCK_SIZE_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSparseMemoryBindFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSparseMemoryBindFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSparseMemoryBindFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SPARSE_MEMORY_BIND_METADATA_BIT:
                return std::string("VK_SPARSE_MEMORY_BIND_METADATA_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSpirvResourceTypeFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSpirvResourceTypeFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSpirvResourceTypeFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SPIRV_RESOURCE_TYPE_ALL_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_ALL_EXT");
            case VK_SPIRV_RESOURCE_TYPE_SAMPLER_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_SAMPLER_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_SAMPLED_IMAGE_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_SAMPLED_IMAGE_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_READ_ONLY_IMAGE_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_READ_ONLY_IMAGE_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_READ_WRITE_IMAGE_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_READ_WRITE_IMAGE_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_COMBINED_SAMPLED_IMAGE_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_COMBINED_SAMPLED_IMAGE_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_UNIFORM_BUFFER_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_UNIFORM_BUFFER_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_READ_ONLY_STORAGE_BUFFER_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_READ_ONLY_STORAGE_BUFFER_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_READ_WRITE_STORAGE_BUFFER_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_READ_WRITE_STORAGE_BUFFER_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_ACCELERATION_STRUCTURE_BIT_EXT:
                return std::string("VK_SPIRV_RESOURCE_TYPE_ACCELERATION_STRUCTURE_BIT_EXT");
            case VK_SPIRV_RESOURCE_TYPE_TENSOR_BIT_ARM:
                return std::string("VK_SPIRV_RESOURCE_TYPE_TENSOR_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkStencilFaceFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkStencilFaceFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkStencilFaceFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_STENCIL_FACE_FRONT_BIT:
                return std::string("VK_STENCIL_FACE_FRONT_BIT");
            case VK_STENCIL_FACE_BACK_BIT:
                return std::string("VK_STENCIL_FACE_BACK_BIT");
            case VK_STENCIL_FACE_FRONT_AND_BACK:
                return std::string("VK_STENCIL_FACE_FRONT_AND_BACK");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkStreamDescriptorSurfaceCreateFlagsGGP_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkStreamDescriptorSurfaceCreateFlagsGGP>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkSubgroupFeatureFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSubgroupFeatureFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSubgroupFeatureFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SUBGROUP_FEATURE_BASIC_BIT:
                return std::string("VK_SUBGROUP_FEATURE_BASIC_BIT");
            case VK_SUBGROUP_FEATURE_VOTE_BIT:
                return std::string("VK_SUBGROUP_FEATURE_VOTE_BIT");
            case VK_SUBGROUP_FEATURE_ARITHMETIC_BIT:
                return std::string("VK_SUBGROUP_FEATURE_ARITHMETIC_BIT");
            case VK_SUBGROUP_FEATURE_BALLOT_BIT:
                return std::string("VK_SUBGROUP_FEATURE_BALLOT_BIT");
            case VK_SUBGROUP_FEATURE_SHUFFLE_BIT:
                return std::string("VK_SUBGROUP_FEATURE_SHUFFLE_BIT");
            case VK_SUBGROUP_FEATURE_SHUFFLE_RELATIVE_BIT:
                return std::string("VK_SUBGROUP_FEATURE_SHUFFLE_RELATIVE_BIT");
            case VK_SUBGROUP_FEATURE_CLUSTERED_BIT:
                return std::string("VK_SUBGROUP_FEATURE_CLUSTERED_BIT");
            case VK_SUBGROUP_FEATURE_QUAD_BIT:
                return std::string("VK_SUBGROUP_FEATURE_QUAD_BIT");
            case VK_SUBGROUP_FEATURE_ROTATE_BIT:
                return std::string("VK_SUBGROUP_FEATURE_ROTATE_BIT");
            case VK_SUBGROUP_FEATURE_ROTATE_CLUSTERED_BIT:
                return std::string("VK_SUBGROUP_FEATURE_ROTATE_CLUSTERED_BIT");
            case VK_SUBGROUP_FEATURE_PARTITIONED_BIT_EXT:
                return std::string("VK_SUBGROUP_FEATURE_PARTITIONED_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSubmitFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSubmitFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSubmitFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SUBMIT_PROTECTED_BIT:
                return std::string("VK_SUBMIT_PROTECTED_BIT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSubpassDescriptionFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSubpassDescriptionFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSubpassDescriptionFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SUBPASS_DESCRIPTION_PER_VIEW_ATTRIBUTES_BIT_NVX:
                return std::string("VK_SUBPASS_DESCRIPTION_PER_VIEW_ATTRIBUTES_BIT_NVX");
            case VK_SUBPASS_DESCRIPTION_PER_VIEW_POSITION_X_ONLY_BIT_NVX:
                return std::string("VK_SUBPASS_DESCRIPTION_PER_VIEW_POSITION_X_ONLY_BIT_NVX");
            case VK_SUBPASS_DESCRIPTION_TILE_SHADING_APRON_BIT_QCOM:
                return std::string("VK_SUBPASS_DESCRIPTION_TILE_SHADING_APRON_BIT_QCOM");
            case VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_COLOR_ACCESS_BIT_EXT:
                return std::string("VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_COLOR_ACCESS_BIT_EXT");
            case VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT:
                return std::string("VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT");
            case VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT:
                return std::string("VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT");
            case VK_SUBPASS_DESCRIPTION_ENABLE_LEGACY_DITHERING_BIT_EXT:
                return std::string("VK_SUBPASS_DESCRIPTION_ENABLE_LEGACY_DITHERING_BIT_EXT");
            case VK_SUBPASS_DESCRIPTION_FRAGMENT_REGION_BIT_EXT:
                return std::string("VK_SUBPASS_DESCRIPTION_FRAGMENT_REGION_BIT_EXT");
            case VK_SUBPASS_DESCRIPTION_CUSTOM_RESOLVE_BIT_EXT:
                return std::string("VK_SUBPASS_DESCRIPTION_CUSTOM_RESOLVE_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSurfaceCounterFlagsEXT_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSurfaceCounterFlagsEXT>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSurfaceCounterFlagsEXT>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SURFACE_COUNTER_VBLANK_BIT_EXT:
                return std::string("VK_SURFACE_COUNTER_VBLANK_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSurfaceTransformFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSurfaceTransformFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSurfaceTransformFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR");
            case VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR");
            case VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR");
            case VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR");
            case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_BIT_KHR");
            case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_90_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_90_BIT_KHR");
            case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_180_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_180_BIT_KHR");
            case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_270_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_270_BIT_KHR");
            case VK_SURFACE_TRANSFORM_INHERIT_BIT_KHR:
                return std::string("VK_SURFACE_TRANSFORM_INHERIT_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkSwapchainCreateFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkSwapchainCreateFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkSwapchainCreateFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_SWAPCHAIN_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR:
                return std::string("VK_SWAPCHAIN_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR");
            case VK_SWAPCHAIN_CREATE_PROTECTED_BIT_KHR:
                return std::string("VK_SWAPCHAIN_CREATE_PROTECTED_BIT_KHR");
            case VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR:
                return std::string("VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR");
            case VK_SWAPCHAIN_CREATE_PRESENT_TIMING_BIT_EXT:
                return std::string("VK_SWAPCHAIN_CREATE_PRESENT_TIMING_BIT_EXT");
            case VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR:
                return std::string("VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR");
            case VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR:
                return std::string("VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR");
            case VK_SWAPCHAIN_CREATE_DEFERRED_MEMORY_ALLOCATION_BIT_KHR:
                return std::string("VK_SWAPCHAIN_CREATE_DEFERRED_MEMORY_ALLOCATION_BIT_KHR");
            case VK_SWAPCHAIN_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT:
                return std::string("VK_SWAPCHAIN_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkTensorCreateFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkTensorCreateFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkTensorCreateFlagsARM>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_TENSOR_CREATE_MUTABLE_FORMAT_BIT_ARM:
                return std::string("VK_TENSOR_CREATE_MUTABLE_FORMAT_BIT_ARM");
            case VK_TENSOR_CREATE_PROTECTED_BIT_ARM:
                return std::string("VK_TENSOR_CREATE_PROTECTED_BIT_ARM");
            case VK_TENSOR_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_ARM:
                return std::string("VK_TENSOR_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_ARM");
            case VK_TENSOR_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_ARM:
                return std::string("VK_TENSOR_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkTensorUsageFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkTensorUsageFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkTensorUsageFlagsARM>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_TENSOR_USAGE_SHADER_BIT_ARM:
                return std::string("VK_TENSOR_USAGE_SHADER_BIT_ARM");
            case VK_TENSOR_USAGE_TRANSFER_SRC_BIT_ARM:
                return std::string("VK_TENSOR_USAGE_TRANSFER_SRC_BIT_ARM");
            case VK_TENSOR_USAGE_TRANSFER_DST_BIT_ARM:
                return std::string("VK_TENSOR_USAGE_TRANSFER_DST_BIT_ARM");
            case VK_TENSOR_USAGE_IMAGE_ALIASING_BIT_ARM:
                return std::string("VK_TENSOR_USAGE_IMAGE_ALIASING_BIT_ARM");
            case VK_TENSOR_USAGE_DATA_GRAPH_BIT_ARM:
                return std::string("VK_TENSOR_USAGE_DATA_GRAPH_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkTensorViewCreateFlagsARM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkTensorViewCreateFlagsARM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkTensorViewCreateFlagsARM>(flags), [](VkFlags64 flags)
    {
        switch (flags)
        {
            case VK_TENSOR_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_ARM:
                return std::string("VK_TENSOR_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_ARM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkTileShadingRenderPassFlagsQCOM_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkTileShadingRenderPassFlagsQCOM>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkTileShadingRenderPassFlagsQCOM>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_TILE_SHADING_RENDER_PASS_ENABLE_BIT_QCOM:
                return std::string("VK_TILE_SHADING_RENDER_PASS_ENABLE_BIT_QCOM");
            case VK_TILE_SHADING_RENDER_PASS_PER_TILE_EXECUTION_BIT_QCOM:
                return std::string("VK_TILE_SHADING_RENDER_PASS_PER_TILE_EXECUTION_BIT_QCOM");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkToolPurposeFlags_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkToolPurposeFlags>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkToolPurposeFlags>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_TOOL_PURPOSE_VALIDATION_BIT:
                return std::string("VK_TOOL_PURPOSE_VALIDATION_BIT");
            case VK_TOOL_PURPOSE_PROFILING_BIT:
                return std::string("VK_TOOL_PURPOSE_PROFILING_BIT");
            case VK_TOOL_PURPOSE_TRACING_BIT:
                return std::string("VK_TOOL_PURPOSE_TRACING_BIT");
            case VK_TOOL_PURPOSE_ADDITIONAL_FEATURES_BIT:
                return std::string("VK_TOOL_PURPOSE_ADDITIONAL_FEATURES_BIT");
            case VK_TOOL_PURPOSE_MODIFYING_FEATURES_BIT:
                return std::string("VK_TOOL_PURPOSE_MODIFYING_FEATURES_BIT");
            case VK_TOOL_PURPOSE_DEBUG_REPORTING_BIT_EXT:
                return std::string("VK_TOOL_PURPOSE_DEBUG_REPORTING_BIT_EXT");
            case VK_TOOL_PURPOSE_DEBUG_MARKERS_BIT_EXT:
                return std::string("VK_TOOL_PURPOSE_DEBUG_MARKERS_BIT_EXT");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkValidationCacheCreateFlagsEXT_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkValidationCacheCreateFlagsEXT>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkViSurfaceCreateFlagsNN_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkViSurfaceCreateFlagsNN>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoBeginCodingFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkVideoBeginCodingFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoCapabilityFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoCapabilityFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoCapabilityFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_CAPABILITY_PROTECTED_CONTENT_BIT_KHR:
                return std::string("VK_VIDEO_CAPABILITY_PROTECTED_CONTENT_BIT_KHR");
            case VK_VIDEO_CAPABILITY_SEPARATE_REFERENCE_IMAGES_BIT_KHR:
                return std::string("VK_VIDEO_CAPABILITY_SEPARATE_REFERENCE_IMAGES_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoChromaSubsamplingFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoChromaSubsamplingFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoChromaSubsamplingFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_CHROMA_SUBSAMPLING_INVALID_KHR:
                return std::string("VK_VIDEO_CHROMA_SUBSAMPLING_INVALID_KHR");
            case VK_VIDEO_CHROMA_SUBSAMPLING_MONOCHROME_BIT_KHR:
                return std::string("VK_VIDEO_CHROMA_SUBSAMPLING_MONOCHROME_BIT_KHR");
            case VK_VIDEO_CHROMA_SUBSAMPLING_420_BIT_KHR:
                return std::string("VK_VIDEO_CHROMA_SUBSAMPLING_420_BIT_KHR");
            case VK_VIDEO_CHROMA_SUBSAMPLING_422_BIT_KHR:
                return std::string("VK_VIDEO_CHROMA_SUBSAMPLING_422_BIT_KHR");
            case VK_VIDEO_CHROMA_SUBSAMPLING_444_BIT_KHR:
                return std::string("VK_VIDEO_CHROMA_SUBSAMPLING_444_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoCodecOperationFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoCodecOperationFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoCodecOperationFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_CODEC_OPERATION_NONE_KHR:
                return std::string("VK_VIDEO_CODEC_OPERATION_NONE_KHR");
            case VK_VIDEO_CODEC_OPERATION_ENCODE_H264_BIT_KHR:
                return std::string("VK_VIDEO_CODEC_OPERATION_ENCODE_H264_BIT_KHR");
            case VK_VIDEO_CODEC_OPERATION_ENCODE_H265_BIT_KHR:
                return std::string("VK_VIDEO_CODEC_OPERATION_ENCODE_H265_BIT_KHR");
            case VK_VIDEO_CODEC_OPERATION_DECODE_H264_BIT_KHR:
                return std::string("VK_VIDEO_CODEC_OPERATION_DECODE_H264_BIT_KHR");
            case VK_VIDEO_CODEC_OPERATION_DECODE_H265_BIT_KHR:
                return std::string("VK_VIDEO_CODEC_OPERATION_DECODE_H265_BIT_KHR");
            case VK_VIDEO_CODEC_OPERATION_DECODE_AV1_BIT_KHR:
                return std::string("VK_VIDEO_CODEC_OPERATION_DECODE_AV1_BIT_KHR");
            case VK_VIDEO_CODEC_OPERATION_ENCODE_AV1_BIT_KHR:
                return std::string("VK_VIDEO_CODEC_OPERATION_ENCODE_AV1_BIT_KHR");
            case VK_VIDEO_CODEC_OPERATION_DECODE_VP9_BIT_KHR:
                return std::string("VK_VIDEO_CODEC_OPERATION_DECODE_VP9_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoCodingControlFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoCodingControlFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoCodingControlFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_CODING_CONTROL_RESET_BIT_KHR:
                return std::string("VK_VIDEO_CODING_CONTROL_RESET_BIT_KHR");
            case VK_VIDEO_CODING_CONTROL_ENCODE_RATE_CONTROL_BIT_KHR:
                return std::string("VK_VIDEO_CODING_CONTROL_ENCODE_RATE_CONTROL_BIT_KHR");
            case VK_VIDEO_CODING_CONTROL_ENCODE_QUALITY_LEVEL_BIT_KHR:
                return std::string("VK_VIDEO_CODING_CONTROL_ENCODE_QUALITY_LEVEL_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoComponentBitDepthFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoComponentBitDepthFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoComponentBitDepthFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_COMPONENT_BIT_DEPTH_INVALID_KHR:
                return std::string("VK_VIDEO_COMPONENT_BIT_DEPTH_INVALID_KHR");
            case VK_VIDEO_COMPONENT_BIT_DEPTH_8_BIT_KHR:
                return std::string("VK_VIDEO_COMPONENT_BIT_DEPTH_8_BIT_KHR");
            case VK_VIDEO_COMPONENT_BIT_DEPTH_10_BIT_KHR:
                return std::string("VK_VIDEO_COMPONENT_BIT_DEPTH_10_BIT_KHR");
            case VK_VIDEO_COMPONENT_BIT_DEPTH_12_BIT_KHR:
                return std::string("VK_VIDEO_COMPONENT_BIT_DEPTH_12_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoDecodeCapabilityFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoDecodeCapabilityFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoDecodeCapabilityFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_DECODE_CAPABILITY_DPB_AND_OUTPUT_COINCIDE_BIT_KHR:
                return std::string("VK_VIDEO_DECODE_CAPABILITY_DPB_AND_OUTPUT_COINCIDE_BIT_KHR");
            case VK_VIDEO_DECODE_CAPABILITY_DPB_AND_OUTPUT_DISTINCT_BIT_KHR:
                return std::string("VK_VIDEO_DECODE_CAPABILITY_DPB_AND_OUTPUT_DISTINCT_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoDecodeFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkVideoDecodeFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoDecodeH264PictureLayoutFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoDecodeH264PictureLayoutFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoDecodeH264PictureLayoutFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_PROGRESSIVE_KHR:
                return std::string("VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_PROGRESSIVE_KHR");
            case VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_INTERLACED_INTERLEAVED_LINES_BIT_KHR:
                return std::string("VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_INTERLACED_INTERLEAVED_LINES_BIT_KHR");
            case VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_INTERLACED_SEPARATE_PLANES_BIT_KHR:
                return std::string("VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_INTERLACED_SEPARATE_PLANES_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoDecodeUsageFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoDecodeUsageFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoDecodeUsageFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_DECODE_USAGE_DEFAULT_KHR:
                return std::string("VK_VIDEO_DECODE_USAGE_DEFAULT_KHR");
            case VK_VIDEO_DECODE_USAGE_TRANSCODING_BIT_KHR:
                return std::string("VK_VIDEO_DECODE_USAGE_TRANSCODING_BIT_KHR");
            case VK_VIDEO_DECODE_USAGE_OFFLINE_BIT_KHR:
                return std::string("VK_VIDEO_DECODE_USAGE_OFFLINE_BIT_KHR");
            case VK_VIDEO_DECODE_USAGE_STREAMING_BIT_KHR:
                return std::string("VK_VIDEO_DECODE_USAGE_STREAMING_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1CapabilityFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeAV1CapabilityFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeAV1CapabilityFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_AV1_CAPABILITY_PER_RATE_CONTROL_GROUP_MIN_MAX_Q_INDEX_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_CAPABILITY_PER_RATE_CONTROL_GROUP_MIN_MAX_Q_INDEX_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_CAPABILITY_GENERATE_OBU_EXTENSION_HEADER_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_CAPABILITY_GENERATE_OBU_EXTENSION_HEADER_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_CAPABILITY_PRIMARY_REFERENCE_CDF_ONLY_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_CAPABILITY_PRIMARY_REFERENCE_CDF_ONLY_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_CAPABILITY_FRAME_SIZE_OVERRIDE_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_CAPABILITY_FRAME_SIZE_OVERRIDE_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_CAPABILITY_MOTION_VECTOR_SCALING_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_CAPABILITY_MOTION_VECTOR_SCALING_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_CAPABILITY_COMPOUND_PREDICTION_INTRA_REFRESH_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_CAPABILITY_COMPOUND_PREDICTION_INTRA_REFRESH_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1RateControlFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeAV1RateControlFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeAV1RateControlFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REGULAR_GOP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REGULAR_GOP_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_TEMPORAL_LAYER_PATTERN_DYADIC_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_RATE_CONTROL_TEMPORAL_LAYER_PATTERN_DYADIC_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REFERENCE_PATTERN_DYADIC_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REFERENCE_PATTERN_DYADIC_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1StdFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeAV1StdFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeAV1StdFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_AV1_STD_UNIFORM_TILE_SPACING_FLAG_SET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_STD_UNIFORM_TILE_SPACING_FLAG_SET_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_STD_SKIP_MODE_PRESENT_UNSET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_STD_SKIP_MODE_PRESENT_UNSET_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_STD_PRIMARY_REF_FRAME_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_STD_PRIMARY_REF_FRAME_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_STD_DELTA_Q_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_STD_DELTA_Q_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1SuperblockSizeFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeAV1SuperblockSizeFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeAV1SuperblockSizeFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_AV1_SUPERBLOCK_SIZE_64_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_SUPERBLOCK_SIZE_64_BIT_KHR");
            case VK_VIDEO_ENCODE_AV1_SUPERBLOCK_SIZE_128_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_AV1_SUPERBLOCK_SIZE_128_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeCapabilityFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeCapabilityFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeCapabilityFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_CAPABILITY_PRECEDING_EXTERNALLY_ENCODED_BYTES_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_CAPABILITY_PRECEDING_EXTERNALLY_ENCODED_BYTES_BIT_KHR");
            case VK_VIDEO_ENCODE_CAPABILITY_INSUFFICIENT_BITSTREAM_BUFFER_RANGE_DETECTION_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_CAPABILITY_INSUFFICIENT_BITSTREAM_BUFFER_RANGE_DETECTION_BIT_KHR");
            case VK_VIDEO_ENCODE_CAPABILITY_QUANTIZATION_DELTA_MAP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_CAPABILITY_QUANTIZATION_DELTA_MAP_BIT_KHR");
            case VK_VIDEO_ENCODE_CAPABILITY_EMPHASIS_MAP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_CAPABILITY_EMPHASIS_MAP_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeContentFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeContentFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeContentFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_CONTENT_DEFAULT_KHR:
                return std::string("VK_VIDEO_ENCODE_CONTENT_DEFAULT_KHR");
            case VK_VIDEO_ENCODE_CONTENT_CAMERA_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_CONTENT_CAMERA_BIT_KHR");
            case VK_VIDEO_ENCODE_CONTENT_DESKTOP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_CONTENT_DESKTOP_BIT_KHR");
            case VK_VIDEO_ENCODE_CONTENT_RENDERED_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_CONTENT_RENDERED_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeFeedbackFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeFeedbackFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeFeedbackFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_HAS_OVERRIDES_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_HAS_OVERRIDES_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_AVERAGE_QUANTIZATION_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_AVERAGE_QUANTIZATION_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_MIN_QUANTIZATION_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_MIN_QUANTIZATION_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_MAX_QUANTIZATION_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_MAX_QUANTIZATION_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_INTRA_PIXELS_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_INTRA_PIXELS_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_INTER_PIXELS_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_INTER_PIXELS_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_SKIPPED_PIXELS_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_SKIPPED_PIXELS_BIT_KHR");
            case VK_VIDEO_ENCODE_FEEDBACK_PICTURE_PARTITION_COUNT_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_FEEDBACK_PICTURE_PARTITION_COUNT_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_INTRA_REFRESH_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_INTRA_REFRESH_BIT_KHR");
            case VK_VIDEO_ENCODE_WITH_QUANTIZATION_DELTA_MAP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_WITH_QUANTIZATION_DELTA_MAP_BIT_KHR");
            case VK_VIDEO_ENCODE_WITH_EMPHASIS_MAP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_WITH_EMPHASIS_MAP_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeH264CapabilityFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeH264CapabilityFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeH264CapabilityFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_H264_CAPABILITY_HRD_COMPLIANCE_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_HRD_COMPLIANCE_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_PREDICTION_WEIGHT_TABLE_GENERATED_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_PREDICTION_WEIGHT_TABLE_GENERATED_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_ROW_UNALIGNED_SLICE_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_ROW_UNALIGNED_SLICE_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_DIFFERENT_SLICE_TYPE_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_DIFFERENT_SLICE_TYPE_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_B_FRAME_IN_L0_LIST_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_B_FRAME_IN_L0_LIST_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_B_FRAME_IN_L1_LIST_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_B_FRAME_IN_L1_LIST_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_PER_PICTURE_TYPE_MIN_MAX_QP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_PER_PICTURE_TYPE_MIN_MAX_QP_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_PER_SLICE_CONSTANT_QP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_PER_SLICE_CONSTANT_QP_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_GENERATE_PREFIX_NALU_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_GENERATE_PREFIX_NALU_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_B_PICTURE_INTRA_REFRESH_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_B_PICTURE_INTRA_REFRESH_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_CAPABILITY_MB_QP_DIFF_WRAPAROUND_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_CAPABILITY_MB_QP_DIFF_WRAPAROUND_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeH264RateControlFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeH264RateControlFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeH264RateControlFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_H264_RATE_CONTROL_ATTEMPT_HRD_COMPLIANCE_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_RATE_CONTROL_ATTEMPT_HRD_COMPLIANCE_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_RATE_CONTROL_REGULAR_GOP_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_RATE_CONTROL_REGULAR_GOP_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_DYADIC_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_DYADIC_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_RATE_CONTROL_TEMPORAL_LAYER_PATTERN_DYADIC_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_RATE_CONTROL_TEMPORAL_LAYER_PATTERN_DYADIC_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeH264StdFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeH264StdFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeH264StdFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_H264_STD_SEPARATE_COLOR_PLANE_FLAG_SET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_SEPARATE_COLOR_PLANE_FLAG_SET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_QPPRIME_Y_ZERO_TRANSFORM_BYPASS_FLAG_SET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_QPPRIME_Y_ZERO_TRANSFORM_BYPASS_FLAG_SET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_SCALING_MATRIX_PRESENT_FLAG_SET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_SCALING_MATRIX_PRESENT_FLAG_SET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_CHROMA_QP_INDEX_OFFSET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_CHROMA_QP_INDEX_OFFSET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_SECOND_CHROMA_QP_INDEX_OFFSET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_SECOND_CHROMA_QP_INDEX_OFFSET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_PIC_INIT_QP_MINUS26_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_PIC_INIT_QP_MINUS26_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_WEIGHTED_PRED_FLAG_SET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_WEIGHTED_PRED_FLAG_SET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_WEIGHTED_BIPRED_IDC_EXPLICIT_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_WEIGHTED_BIPRED_IDC_EXPLICIT_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_WEIGHTED_BIPRED_IDC_IMPLICIT_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_WEIGHTED_BIPRED_IDC_IMPLICIT_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_TRANSFORM_8X8_MODE_FLAG_SET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_TRANSFORM_8X8_MODE_FLAG_SET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_DIRECT_SPATIAL_MV_PRED_FLAG_UNSET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_DIRECT_SPATIAL_MV_PRED_FLAG_UNSET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_UNSET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_UNSET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_SET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_SET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_DIRECT_8X8_INFERENCE_FLAG_UNSET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_DIRECT_8X8_INFERENCE_FLAG_UNSET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_CONSTRAINED_INTRA_PRED_FLAG_SET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_CONSTRAINED_INTRA_PRED_FLAG_SET_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_DISABLED_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_DISABLED_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_ENABLED_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_ENABLED_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_PARTIAL_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_PARTIAL_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_SLICE_QP_DELTA_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_SLICE_QP_DELTA_BIT_KHR");
            case VK_VIDEO_ENCODE_H264_STD_DIFFERENT_SLICE_QP_DELTA_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H264_STD_DIFFERENT_SLICE_QP_DELTA_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeH265CtbSizeFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeH265CtbSizeFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeH265CtbSizeFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_H265_CTB_SIZE_16_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H265_CTB_SIZE_16_BIT_KHR");
            case VK_VIDEO_ENCODE_H265_CTB_SIZE_32_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H265_CTB_SIZE_32_BIT_KHR");
            case VK_VIDEO_ENCODE_H265_CTB_SIZE_64_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_H265_CTB_SIZE_64_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeIntraRefreshModeFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeIntraRefreshModeFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeIntraRefreshModeFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_NONE_KHR:
                return std::string("VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_NONE_KHR");
            case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_PER_PICTURE_PARTITION_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_PER_PICTURE_PARTITION_BIT_KHR");
            case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_BASED_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_BASED_BIT_KHR");
            case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_ROW_BASED_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_ROW_BASED_BIT_KHR");
            case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_COLUMN_BASED_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_COLUMN_BASED_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodePerPartitionFeedbackFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodePerPartitionFeedbackFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodePerPartitionFeedbackFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_STATUS_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_STATUS_BIT_KHR");
            case VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR");
            case VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRateControlFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkVideoEncodeRateControlFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRateControlModeFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeRateControlModeFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeRateControlModeFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DEFAULT_KHR:
                return std::string("VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DEFAULT_KHR");
            case VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DISABLED_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DISABLED_BIT_KHR");
            case VK_VIDEO_ENCODE_RATE_CONTROL_MODE_CBR_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_RATE_CONTROL_MODE_CBR_BIT_KHR");
            case VK_VIDEO_ENCODE_RATE_CONTROL_MODE_VBR_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_RATE_CONTROL_MODE_VBR_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRgbChromaOffsetFlagsVALVE_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeRgbChromaOffsetFlagsVALVE>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeRgbChromaOffsetFlagsVALVE>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_RGB_CHROMA_OFFSET_COSITED_EVEN_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_CHROMA_OFFSET_COSITED_EVEN_BIT_VALVE");
            case VK_VIDEO_ENCODE_RGB_CHROMA_OFFSET_MIDPOINT_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_CHROMA_OFFSET_MIDPOINT_BIT_VALVE");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRgbModelConversionFlagsVALVE_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeRgbModelConversionFlagsVALVE>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeRgbModelConversionFlagsVALVE>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_RGB_IDENTITY_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_RGB_IDENTITY_BIT_VALVE");
            case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_IDENTITY_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_IDENTITY_BIT_VALVE");
            case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_709_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_709_BIT_VALVE");
            case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_601_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_601_BIT_VALVE");
            case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_2020_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_2020_BIT_VALVE");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRgbRangeCompressionFlagsVALVE_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeRgbRangeCompressionFlagsVALVE>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeRgbRangeCompressionFlagsVALVE>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_RGB_RANGE_COMPRESSION_FULL_RANGE_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_RANGE_COMPRESSION_FULL_RANGE_BIT_VALVE");
            case VK_VIDEO_ENCODE_RGB_RANGE_COMPRESSION_NARROW_RANGE_BIT_VALVE:
                return std::string("VK_VIDEO_ENCODE_RGB_RANGE_COMPRESSION_NARROW_RANGE_BIT_VALVE");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeUsageFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoEncodeUsageFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoEncodeUsageFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_ENCODE_USAGE_DEFAULT_KHR:
                return std::string("VK_VIDEO_ENCODE_USAGE_DEFAULT_KHR");
            case VK_VIDEO_ENCODE_USAGE_TRANSCODING_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_USAGE_TRANSCODING_BIT_KHR");
            case VK_VIDEO_ENCODE_USAGE_STREAMING_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_USAGE_STREAMING_BIT_KHR");
            case VK_VIDEO_ENCODE_USAGE_RECORDING_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_USAGE_RECORDING_BIT_KHR");
            case VK_VIDEO_ENCODE_USAGE_CONFERENCING_BIT_KHR:
                return std::string("VK_VIDEO_ENCODE_USAGE_CONFERENCING_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEndCodingFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkVideoEndCodingFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoSessionCreateFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoSessionCreateFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoSessionCreateFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_SESSION_CREATE_PROTECTED_CONTENT_BIT_KHR:
                return std::string("VK_VIDEO_SESSION_CREATE_PROTECTED_CONTENT_BIT_KHR");
            case VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_PARAMETER_OPTIMIZATIONS_BIT_KHR:
                return std::string("VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_PARAMETER_OPTIMIZATIONS_BIT_KHR");
            case VK_VIDEO_SESSION_CREATE_INLINE_QUERIES_BIT_KHR:
                return std::string("VK_VIDEO_SESSION_CREATE_INLINE_QUERIES_BIT_KHR");
            case VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR:
                return std::string("VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR");
            case VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_EMPHASIS_MAP_BIT_KHR:
                return std::string("VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_EMPHASIS_MAP_BIT_KHR");
            case VK_VIDEO_SESSION_CREATE_INLINE_SESSION_PARAMETERS_BIT_KHR:
                return std::string("VK_VIDEO_SESSION_CREATE_INLINE_SESSION_PARAMETERS_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoSessionParametersCreateFlagsKHR_t& flags)
{
    if (!JsonOptions::expand_flags)
    {
        jdata = to_hex_fixed_width(static_cast<VkVideoSessionParametersCreateFlagsKHR>(flags));
        return;
    }
    jdata = ExpandFlags(static_cast<VkVideoSessionParametersCreateFlagsKHR>(flags), [](VkFlags flags)
    {
        switch (flags)
        {
            case VK_VIDEO_SESSION_PARAMETERS_CREATE_QUANTIZATION_MAP_COMPATIBLE_BIT_KHR:
                return std::string("VK_VIDEO_SESSION_PARAMETERS_CREATE_QUANTIZATION_MAP_COMPATIBLE_BIT_KHR");
        }
        return to_hex_fixed_width(flags);
    });
}

void to_json(nlohmann::ordered_json& jdata, const VkWaylandSurfaceCreateFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkWaylandSurfaceCreateFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkWin32SurfaceCreateFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkWin32SurfaceCreateFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkXcbSurfaceCreateFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkXcbSurfaceCreateFlagsKHR>(flags));
}

void to_json(nlohmann::ordered_json& jdata, const VkXlibSurfaceCreateFlagsKHR_t& flags)
{
    jdata = to_hex_fixed_width(static_cast<VkXlibSurfaceCreateFlagsKHR>(flags));
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1ChromaSamplePosition& value)
{
    switch (value) {
        case STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_UNKNOWN:
            jdata = "STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_UNKNOWN";
            break;
        case STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_VERTICAL:
            jdata = "STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_VERTICAL";
            break;
        case STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_COLOCATED:
            jdata = "STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_COLOCATED";
            break;
        case STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_RESERVED:
            jdata = "STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_RESERVED";
            break;
        case STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_INVALID:
            jdata = "STD_VIDEO_AV1_CHROMA_SAMPLE_POSITION_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1ColorPrimaries& value)
{
    switch (value) {
        case STD_VIDEO_AV1_COLOR_PRIMARIES_BT_709:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_BT_709";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_UNSPECIFIED:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_UNSPECIFIED";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_BT_470_M:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_BT_470_M";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_BT_470_B_G:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_BT_470_B_G";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_BT_601:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_BT_601";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_SMPTE_240:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_SMPTE_240";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_GENERIC_FILM:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_GENERIC_FILM";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_BT_2020:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_BT_2020";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_XYZ:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_XYZ";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_SMPTE_431:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_SMPTE_431";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_SMPTE_432:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_SMPTE_432";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_EBU_3213:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_EBU_3213";
            break;
        case STD_VIDEO_AV1_COLOR_PRIMARIES_INVALID:
            jdata = "STD_VIDEO_AV1_COLOR_PRIMARIES_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1FrameRestorationType& value)
{
    switch (value) {
        case STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_NONE:
            jdata = "STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_NONE";
            break;
        case STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_WIENER:
            jdata = "STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_WIENER";
            break;
        case STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_SGRPROJ:
            jdata = "STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_SGRPROJ";
            break;
        case STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_SWITCHABLE:
            jdata = "STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_SWITCHABLE";
            break;
        case STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_INVALID:
            jdata = "STD_VIDEO_AV1_FRAME_RESTORATION_TYPE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1FrameType& value)
{
    switch (value) {
        case STD_VIDEO_AV1_FRAME_TYPE_KEY:
            jdata = "STD_VIDEO_AV1_FRAME_TYPE_KEY";
            break;
        case STD_VIDEO_AV1_FRAME_TYPE_INTER:
            jdata = "STD_VIDEO_AV1_FRAME_TYPE_INTER";
            break;
        case STD_VIDEO_AV1_FRAME_TYPE_INTRA_ONLY:
            jdata = "STD_VIDEO_AV1_FRAME_TYPE_INTRA_ONLY";
            break;
        case STD_VIDEO_AV1_FRAME_TYPE_SWITCH:
            jdata = "STD_VIDEO_AV1_FRAME_TYPE_SWITCH";
            break;
        case STD_VIDEO_AV1_FRAME_TYPE_INVALID:
            jdata = "STD_VIDEO_AV1_FRAME_TYPE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1InterpolationFilter& value)
{
    switch (value) {
        case STD_VIDEO_AV1_INTERPOLATION_FILTER_EIGHTTAP:
            jdata = "STD_VIDEO_AV1_INTERPOLATION_FILTER_EIGHTTAP";
            break;
        case STD_VIDEO_AV1_INTERPOLATION_FILTER_EIGHTTAP_SMOOTH:
            jdata = "STD_VIDEO_AV1_INTERPOLATION_FILTER_EIGHTTAP_SMOOTH";
            break;
        case STD_VIDEO_AV1_INTERPOLATION_FILTER_EIGHTTAP_SHARP:
            jdata = "STD_VIDEO_AV1_INTERPOLATION_FILTER_EIGHTTAP_SHARP";
            break;
        case STD_VIDEO_AV1_INTERPOLATION_FILTER_BILINEAR:
            jdata = "STD_VIDEO_AV1_INTERPOLATION_FILTER_BILINEAR";
            break;
        case STD_VIDEO_AV1_INTERPOLATION_FILTER_SWITCHABLE:
            jdata = "STD_VIDEO_AV1_INTERPOLATION_FILTER_SWITCHABLE";
            break;
        case STD_VIDEO_AV1_INTERPOLATION_FILTER_INVALID:
            jdata = "STD_VIDEO_AV1_INTERPOLATION_FILTER_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1Level& value)
{
    switch (value) {
        case STD_VIDEO_AV1_LEVEL_2_0:
            jdata = "STD_VIDEO_AV1_LEVEL_2_0";
            break;
        case STD_VIDEO_AV1_LEVEL_2_1:
            jdata = "STD_VIDEO_AV1_LEVEL_2_1";
            break;
        case STD_VIDEO_AV1_LEVEL_2_2:
            jdata = "STD_VIDEO_AV1_LEVEL_2_2";
            break;
        case STD_VIDEO_AV1_LEVEL_2_3:
            jdata = "STD_VIDEO_AV1_LEVEL_2_3";
            break;
        case STD_VIDEO_AV1_LEVEL_3_0:
            jdata = "STD_VIDEO_AV1_LEVEL_3_0";
            break;
        case STD_VIDEO_AV1_LEVEL_3_1:
            jdata = "STD_VIDEO_AV1_LEVEL_3_1";
            break;
        case STD_VIDEO_AV1_LEVEL_3_2:
            jdata = "STD_VIDEO_AV1_LEVEL_3_2";
            break;
        case STD_VIDEO_AV1_LEVEL_3_3:
            jdata = "STD_VIDEO_AV1_LEVEL_3_3";
            break;
        case STD_VIDEO_AV1_LEVEL_4_0:
            jdata = "STD_VIDEO_AV1_LEVEL_4_0";
            break;
        case STD_VIDEO_AV1_LEVEL_4_1:
            jdata = "STD_VIDEO_AV1_LEVEL_4_1";
            break;
        case STD_VIDEO_AV1_LEVEL_4_2:
            jdata = "STD_VIDEO_AV1_LEVEL_4_2";
            break;
        case STD_VIDEO_AV1_LEVEL_4_3:
            jdata = "STD_VIDEO_AV1_LEVEL_4_3";
            break;
        case STD_VIDEO_AV1_LEVEL_5_0:
            jdata = "STD_VIDEO_AV1_LEVEL_5_0";
            break;
        case STD_VIDEO_AV1_LEVEL_5_1:
            jdata = "STD_VIDEO_AV1_LEVEL_5_1";
            break;
        case STD_VIDEO_AV1_LEVEL_5_2:
            jdata = "STD_VIDEO_AV1_LEVEL_5_2";
            break;
        case STD_VIDEO_AV1_LEVEL_5_3:
            jdata = "STD_VIDEO_AV1_LEVEL_5_3";
            break;
        case STD_VIDEO_AV1_LEVEL_6_0:
            jdata = "STD_VIDEO_AV1_LEVEL_6_0";
            break;
        case STD_VIDEO_AV1_LEVEL_6_1:
            jdata = "STD_VIDEO_AV1_LEVEL_6_1";
            break;
        case STD_VIDEO_AV1_LEVEL_6_2:
            jdata = "STD_VIDEO_AV1_LEVEL_6_2";
            break;
        case STD_VIDEO_AV1_LEVEL_6_3:
            jdata = "STD_VIDEO_AV1_LEVEL_6_3";
            break;
        case STD_VIDEO_AV1_LEVEL_7_0:
            jdata = "STD_VIDEO_AV1_LEVEL_7_0";
            break;
        case STD_VIDEO_AV1_LEVEL_7_1:
            jdata = "STD_VIDEO_AV1_LEVEL_7_1";
            break;
        case STD_VIDEO_AV1_LEVEL_7_2:
            jdata = "STD_VIDEO_AV1_LEVEL_7_2";
            break;
        case STD_VIDEO_AV1_LEVEL_7_3:
            jdata = "STD_VIDEO_AV1_LEVEL_7_3";
            break;
        case STD_VIDEO_AV1_LEVEL_INVALID:
            jdata = "STD_VIDEO_AV1_LEVEL_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1MatrixCoefficients& value)
{
    switch (value) {
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_IDENTITY:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_IDENTITY";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_709:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_709";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_UNSPECIFIED:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_UNSPECIFIED";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_RESERVED_3:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_RESERVED_3";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_FCC:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_FCC";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_470_B_G:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_470_B_G";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_601:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_601";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_SMPTE_240:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_SMPTE_240";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_SMPTE_YCGCO:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_SMPTE_YCGCO";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_2020_NCL:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_2020_NCL";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_2020_CL:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_BT_2020_CL";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_SMPTE_2085:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_SMPTE_2085";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_CHROMAT_NCL:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_CHROMAT_NCL";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_CHROMAT_CL:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_CHROMAT_CL";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_ICTCP:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_ICTCP";
            break;
        case STD_VIDEO_AV1_MATRIX_COEFFICIENTS_INVALID:
            jdata = "STD_VIDEO_AV1_MATRIX_COEFFICIENTS_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1Profile& value)
{
    switch (value) {
        case STD_VIDEO_AV1_PROFILE_MAIN:
            jdata = "STD_VIDEO_AV1_PROFILE_MAIN";
            break;
        case STD_VIDEO_AV1_PROFILE_HIGH:
            jdata = "STD_VIDEO_AV1_PROFILE_HIGH";
            break;
        case STD_VIDEO_AV1_PROFILE_PROFESSIONAL:
            jdata = "STD_VIDEO_AV1_PROFILE_PROFESSIONAL";
            break;
        case STD_VIDEO_AV1_PROFILE_INVALID:
            jdata = "STD_VIDEO_AV1_PROFILE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1ReferenceName& value)
{
    switch (value) {
        case STD_VIDEO_AV1_REFERENCE_NAME_INTRA_FRAME:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_INTRA_FRAME";
            break;
        case STD_VIDEO_AV1_REFERENCE_NAME_LAST_FRAME:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_LAST_FRAME";
            break;
        case STD_VIDEO_AV1_REFERENCE_NAME_LAST2_FRAME:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_LAST2_FRAME";
            break;
        case STD_VIDEO_AV1_REFERENCE_NAME_LAST3_FRAME:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_LAST3_FRAME";
            break;
        case STD_VIDEO_AV1_REFERENCE_NAME_GOLDEN_FRAME:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_GOLDEN_FRAME";
            break;
        case STD_VIDEO_AV1_REFERENCE_NAME_BWDREF_FRAME:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_BWDREF_FRAME";
            break;
        case STD_VIDEO_AV1_REFERENCE_NAME_ALTREF2_FRAME:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_ALTREF2_FRAME";
            break;
        case STD_VIDEO_AV1_REFERENCE_NAME_ALTREF_FRAME:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_ALTREF_FRAME";
            break;
        case STD_VIDEO_AV1_REFERENCE_NAME_INVALID:
            jdata = "STD_VIDEO_AV1_REFERENCE_NAME_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1TransferCharacteristics& value)
{
    switch (value) {
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_RESERVED_0:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_RESERVED_0";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_709:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_709";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_UNSPECIFIED:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_UNSPECIFIED";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_RESERVED_3:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_RESERVED_3";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_470_M:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_470_M";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_470_B_G:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_470_B_G";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_601:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_601";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_SMPTE_240:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_SMPTE_240";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_LINEAR:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_LINEAR";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_LOG_100:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_LOG_100";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_LOG_100_SQRT10:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_LOG_100_SQRT10";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_IEC_61966:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_IEC_61966";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_1361:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_1361";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_SRGB:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_SRGB";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_2020_10_BIT:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_2020_10_BIT";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_2020_12_BIT:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_BT_2020_12_BIT";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_SMPTE_2084:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_SMPTE_2084";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_SMPTE_428:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_SMPTE_428";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_HLG:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_HLG";
            break;
        case STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_INVALID:
            jdata = "STD_VIDEO_AV1_TRANSFER_CHARACTERISTICS_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoAV1TxMode& value)
{
    switch (value) {
        case STD_VIDEO_AV1_TX_MODE_ONLY_4X4:
            jdata = "STD_VIDEO_AV1_TX_MODE_ONLY_4X4";
            break;
        case STD_VIDEO_AV1_TX_MODE_LARGEST:
            jdata = "STD_VIDEO_AV1_TX_MODE_LARGEST";
            break;
        case STD_VIDEO_AV1_TX_MODE_SELECT:
            jdata = "STD_VIDEO_AV1_TX_MODE_SELECT";
            break;
        case STD_VIDEO_AV1_TX_MODE_INVALID:
            jdata = "STD_VIDEO_AV1_TX_MODE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoDecodeH264FieldOrderCount& value)
{
    switch (value) {
        case STD_VIDEO_DECODE_H264_FIELD_ORDER_COUNT_TOP:
            jdata = "STD_VIDEO_DECODE_H264_FIELD_ORDER_COUNT_TOP";
            break;
        case STD_VIDEO_DECODE_H264_FIELD_ORDER_COUNT_BOTTOM:
            jdata = "STD_VIDEO_DECODE_H264_FIELD_ORDER_COUNT_BOTTOM";
            break;
        case STD_VIDEO_DECODE_H264_FIELD_ORDER_COUNT_INVALID:
            jdata = "STD_VIDEO_DECODE_H264_FIELD_ORDER_COUNT_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264AspectRatioIdc& value)
{
    switch (value) {
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_UNSPECIFIED:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_UNSPECIFIED";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_SQUARE:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_SQUARE";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_12_11:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_12_11";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_10_11:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_10_11";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_16_11:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_16_11";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_40_33:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_40_33";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_24_11:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_24_11";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_20_11:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_20_11";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_32_11:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_32_11";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_80_33:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_80_33";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_18_11:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_18_11";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_15_11:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_15_11";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_64_33:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_64_33";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_160_99:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_160_99";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_4_3:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_4_3";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_3_2:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_3_2";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_2_1:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_2_1";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_EXTENDED_SAR:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_EXTENDED_SAR";
            break;
        case STD_VIDEO_H264_ASPECT_RATIO_IDC_INVALID:
            jdata = "STD_VIDEO_H264_ASPECT_RATIO_IDC_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264CabacInitIdc& value)
{
    switch (value) {
        case STD_VIDEO_H264_CABAC_INIT_IDC_0:
            jdata = "STD_VIDEO_H264_CABAC_INIT_IDC_0";
            break;
        case STD_VIDEO_H264_CABAC_INIT_IDC_1:
            jdata = "STD_VIDEO_H264_CABAC_INIT_IDC_1";
            break;
        case STD_VIDEO_H264_CABAC_INIT_IDC_2:
            jdata = "STD_VIDEO_H264_CABAC_INIT_IDC_2";
            break;
        case STD_VIDEO_H264_CABAC_INIT_IDC_INVALID:
            jdata = "STD_VIDEO_H264_CABAC_INIT_IDC_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264ChromaFormatIdc& value)
{
    switch (value) {
        case STD_VIDEO_H264_CHROMA_FORMAT_IDC_MONOCHROME:
            jdata = "STD_VIDEO_H264_CHROMA_FORMAT_IDC_MONOCHROME";
            break;
        case STD_VIDEO_H264_CHROMA_FORMAT_IDC_420:
            jdata = "STD_VIDEO_H264_CHROMA_FORMAT_IDC_420";
            break;
        case STD_VIDEO_H264_CHROMA_FORMAT_IDC_422:
            jdata = "STD_VIDEO_H264_CHROMA_FORMAT_IDC_422";
            break;
        case STD_VIDEO_H264_CHROMA_FORMAT_IDC_444:
            jdata = "STD_VIDEO_H264_CHROMA_FORMAT_IDC_444";
            break;
        case STD_VIDEO_H264_CHROMA_FORMAT_IDC_INVALID:
            jdata = "STD_VIDEO_H264_CHROMA_FORMAT_IDC_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264DisableDeblockingFilterIdc& value)
{
    switch (value) {
        case STD_VIDEO_H264_DISABLE_DEBLOCKING_FILTER_IDC_DISABLED:
            jdata = "STD_VIDEO_H264_DISABLE_DEBLOCKING_FILTER_IDC_DISABLED";
            break;
        case STD_VIDEO_H264_DISABLE_DEBLOCKING_FILTER_IDC_ENABLED:
            jdata = "STD_VIDEO_H264_DISABLE_DEBLOCKING_FILTER_IDC_ENABLED";
            break;
        case STD_VIDEO_H264_DISABLE_DEBLOCKING_FILTER_IDC_PARTIAL:
            jdata = "STD_VIDEO_H264_DISABLE_DEBLOCKING_FILTER_IDC_PARTIAL";
            break;
        case STD_VIDEO_H264_DISABLE_DEBLOCKING_FILTER_IDC_INVALID:
            jdata = "STD_VIDEO_H264_DISABLE_DEBLOCKING_FILTER_IDC_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264LevelIdc& value)
{
    switch (value) {
        case STD_VIDEO_H264_LEVEL_IDC_1_0:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_1_0";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_1_1:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_1_1";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_1_2:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_1_2";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_1_3:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_1_3";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_2_0:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_2_0";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_2_1:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_2_1";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_2_2:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_2_2";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_3_0:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_3_0";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_3_1:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_3_1";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_3_2:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_3_2";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_4_0:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_4_0";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_4_1:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_4_1";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_4_2:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_4_2";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_5_0:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_5_0";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_5_1:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_5_1";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_5_2:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_5_2";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_6_0:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_6_0";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_6_1:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_6_1";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_6_2:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_6_2";
            break;
        case STD_VIDEO_H264_LEVEL_IDC_INVALID:
            jdata = "STD_VIDEO_H264_LEVEL_IDC_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264MemMgmtControlOp& value)
{
    switch (value) {
        case STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_END:
            jdata = "STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_END";
            break;
        case STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_UNMARK_SHORT_TERM:
            jdata = "STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_UNMARK_SHORT_TERM";
            break;
        case STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_UNMARK_LONG_TERM:
            jdata = "STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_UNMARK_LONG_TERM";
            break;
        case STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_MARK_LONG_TERM:
            jdata = "STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_MARK_LONG_TERM";
            break;
        case STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_SET_MAX_LONG_TERM_INDEX:
            jdata = "STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_SET_MAX_LONG_TERM_INDEX";
            break;
        case STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_UNMARK_ALL:
            jdata = "STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_UNMARK_ALL";
            break;
        case STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_MARK_CURRENT_AS_LONG_TERM:
            jdata = "STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_MARK_CURRENT_AS_LONG_TERM";
            break;
        case STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_INVALID:
            jdata = "STD_VIDEO_H264_MEM_MGMT_CONTROL_OP_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264ModificationOfPicNumsIdc& value)
{
    switch (value) {
        case STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_SHORT_TERM_SUBTRACT:
            jdata = "STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_SHORT_TERM_SUBTRACT";
            break;
        case STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_SHORT_TERM_ADD:
            jdata = "STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_SHORT_TERM_ADD";
            break;
        case STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_LONG_TERM:
            jdata = "STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_LONG_TERM";
            break;
        case STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_END:
            jdata = "STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_END";
            break;
        case STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_INVALID:
            jdata = "STD_VIDEO_H264_MODIFICATION_OF_PIC_NUMS_IDC_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264NonVclNaluType& value)
{
    switch (value) {
        case STD_VIDEO_H264_NON_VCL_NALU_TYPE_SPS:
            jdata = "STD_VIDEO_H264_NON_VCL_NALU_TYPE_SPS";
            break;
        case STD_VIDEO_H264_NON_VCL_NALU_TYPE_PPS:
            jdata = "STD_VIDEO_H264_NON_VCL_NALU_TYPE_PPS";
            break;
        case STD_VIDEO_H264_NON_VCL_NALU_TYPE_AUD:
            jdata = "STD_VIDEO_H264_NON_VCL_NALU_TYPE_AUD";
            break;
        case STD_VIDEO_H264_NON_VCL_NALU_TYPE_PREFIX:
            jdata = "STD_VIDEO_H264_NON_VCL_NALU_TYPE_PREFIX";
            break;
        case STD_VIDEO_H264_NON_VCL_NALU_TYPE_END_OF_SEQUENCE:
            jdata = "STD_VIDEO_H264_NON_VCL_NALU_TYPE_END_OF_SEQUENCE";
            break;
        case STD_VIDEO_H264_NON_VCL_NALU_TYPE_END_OF_STREAM:
            jdata = "STD_VIDEO_H264_NON_VCL_NALU_TYPE_END_OF_STREAM";
            break;
        case STD_VIDEO_H264_NON_VCL_NALU_TYPE_PRECODED:
            jdata = "STD_VIDEO_H264_NON_VCL_NALU_TYPE_PRECODED";
            break;
        case STD_VIDEO_H264_NON_VCL_NALU_TYPE_INVALID:
            jdata = "STD_VIDEO_H264_NON_VCL_NALU_TYPE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264PictureType& value)
{
    switch (value) {
        case STD_VIDEO_H264_PICTURE_TYPE_P:
            jdata = "STD_VIDEO_H264_PICTURE_TYPE_P";
            break;
        case STD_VIDEO_H264_PICTURE_TYPE_B:
            jdata = "STD_VIDEO_H264_PICTURE_TYPE_B";
            break;
        case STD_VIDEO_H264_PICTURE_TYPE_I:
            jdata = "STD_VIDEO_H264_PICTURE_TYPE_I";
            break;
        case STD_VIDEO_H264_PICTURE_TYPE_IDR:
            jdata = "STD_VIDEO_H264_PICTURE_TYPE_IDR";
            break;
        case STD_VIDEO_H264_PICTURE_TYPE_INVALID:
            jdata = "STD_VIDEO_H264_PICTURE_TYPE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264PocType& value)
{
    switch (value) {
        case STD_VIDEO_H264_POC_TYPE_0:
            jdata = "STD_VIDEO_H264_POC_TYPE_0";
            break;
        case STD_VIDEO_H264_POC_TYPE_1:
            jdata = "STD_VIDEO_H264_POC_TYPE_1";
            break;
        case STD_VIDEO_H264_POC_TYPE_2:
            jdata = "STD_VIDEO_H264_POC_TYPE_2";
            break;
        case STD_VIDEO_H264_POC_TYPE_INVALID:
            jdata = "STD_VIDEO_H264_POC_TYPE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264ProfileIdc& value)
{
    switch (value) {
        case STD_VIDEO_H264_PROFILE_IDC_BASELINE:
            jdata = "STD_VIDEO_H264_PROFILE_IDC_BASELINE";
            break;
        case STD_VIDEO_H264_PROFILE_IDC_MAIN:
            jdata = "STD_VIDEO_H264_PROFILE_IDC_MAIN";
            break;
        case STD_VIDEO_H264_PROFILE_IDC_HIGH:
            jdata = "STD_VIDEO_H264_PROFILE_IDC_HIGH";
            break;
        case STD_VIDEO_H264_PROFILE_IDC_HIGH_10:
            jdata = "STD_VIDEO_H264_PROFILE_IDC_HIGH_10";
            break;
        case STD_VIDEO_H264_PROFILE_IDC_HIGH_422:
            jdata = "STD_VIDEO_H264_PROFILE_IDC_HIGH_422";
            break;
        case STD_VIDEO_H264_PROFILE_IDC_HIGH_444_PREDICTIVE:
            jdata = "STD_VIDEO_H264_PROFILE_IDC_HIGH_444_PREDICTIVE";
            break;
        case STD_VIDEO_H264_PROFILE_IDC_INVALID:
            jdata = "STD_VIDEO_H264_PROFILE_IDC_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264SliceType& value)
{
    switch (value) {
        case STD_VIDEO_H264_SLICE_TYPE_P:
            jdata = "STD_VIDEO_H264_SLICE_TYPE_P";
            break;
        case STD_VIDEO_H264_SLICE_TYPE_B:
            jdata = "STD_VIDEO_H264_SLICE_TYPE_B";
            break;
        case STD_VIDEO_H264_SLICE_TYPE_I:
            jdata = "STD_VIDEO_H264_SLICE_TYPE_I";
            break;
        case STD_VIDEO_H264_SLICE_TYPE_INVALID:
            jdata = "STD_VIDEO_H264_SLICE_TYPE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoH264WeightedBipredIdc& value)
{
    switch (value) {
        case STD_VIDEO_H264_WEIGHTED_BIPRED_IDC_DEFAULT:
            jdata = "STD_VIDEO_H264_WEIGHTED_BIPRED_IDC_DEFAULT";
            break;
        case STD_VIDEO_H264_WEIGHTED_BIPRED_IDC_EXPLICIT:
            jdata = "STD_VIDEO_H264_WEIGHTED_BIPRED_IDC_EXPLICIT";
            break;
        case STD_VIDEO_H264_WEIGHTED_BIPRED_IDC_IMPLICIT:
            jdata = "STD_VIDEO_H264_WEIGHTED_BIPRED_IDC_IMPLICIT";
            break;
        case STD_VIDEO_H264_WEIGHTED_BIPRED_IDC_INVALID:
            jdata = "STD_VIDEO_H264_WEIGHTED_BIPRED_IDC_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoVP9ColorSpace& value)
{
    switch (value) {
        case STD_VIDEO_VP9_COLOR_SPACE_UNKNOWN:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_UNKNOWN";
            break;
        case STD_VIDEO_VP9_COLOR_SPACE_BT_601:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_BT_601";
            break;
        case STD_VIDEO_VP9_COLOR_SPACE_BT_709:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_BT_709";
            break;
        case STD_VIDEO_VP9_COLOR_SPACE_SMPTE_170:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_SMPTE_170";
            break;
        case STD_VIDEO_VP9_COLOR_SPACE_SMPTE_240:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_SMPTE_240";
            break;
        case STD_VIDEO_VP9_COLOR_SPACE_BT_2020:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_BT_2020";
            break;
        case STD_VIDEO_VP9_COLOR_SPACE_RESERVED:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_RESERVED";
            break;
        case STD_VIDEO_VP9_COLOR_SPACE_RGB:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_RGB";
            break;
        case STD_VIDEO_VP9_COLOR_SPACE_INVALID:
            jdata = "STD_VIDEO_VP9_COLOR_SPACE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoVP9FrameType& value)
{
    switch (value) {
        case STD_VIDEO_VP9_FRAME_TYPE_KEY:
            jdata = "STD_VIDEO_VP9_FRAME_TYPE_KEY";
            break;
        case STD_VIDEO_VP9_FRAME_TYPE_NON_KEY:
            jdata = "STD_VIDEO_VP9_FRAME_TYPE_NON_KEY";
            break;
        case STD_VIDEO_VP9_FRAME_TYPE_INVALID:
            jdata = "STD_VIDEO_VP9_FRAME_TYPE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoVP9InterpolationFilter& value)
{
    switch (value) {
        case STD_VIDEO_VP9_INTERPOLATION_FILTER_EIGHTTAP:
            jdata = "STD_VIDEO_VP9_INTERPOLATION_FILTER_EIGHTTAP";
            break;
        case STD_VIDEO_VP9_INTERPOLATION_FILTER_EIGHTTAP_SMOOTH:
            jdata = "STD_VIDEO_VP9_INTERPOLATION_FILTER_EIGHTTAP_SMOOTH";
            break;
        case STD_VIDEO_VP9_INTERPOLATION_FILTER_EIGHTTAP_SHARP:
            jdata = "STD_VIDEO_VP9_INTERPOLATION_FILTER_EIGHTTAP_SHARP";
            break;
        case STD_VIDEO_VP9_INTERPOLATION_FILTER_BILINEAR:
            jdata = "STD_VIDEO_VP9_INTERPOLATION_FILTER_BILINEAR";
            break;
        case STD_VIDEO_VP9_INTERPOLATION_FILTER_SWITCHABLE:
            jdata = "STD_VIDEO_VP9_INTERPOLATION_FILTER_SWITCHABLE";
            break;
        case STD_VIDEO_VP9_INTERPOLATION_FILTER_INVALID:
            jdata = "STD_VIDEO_VP9_INTERPOLATION_FILTER_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoVP9Level& value)
{
    switch (value) {
        case STD_VIDEO_VP9_LEVEL_1_0:
            jdata = "STD_VIDEO_VP9_LEVEL_1_0";
            break;
        case STD_VIDEO_VP9_LEVEL_1_1:
            jdata = "STD_VIDEO_VP9_LEVEL_1_1";
            break;
        case STD_VIDEO_VP9_LEVEL_2_0:
            jdata = "STD_VIDEO_VP9_LEVEL_2_0";
            break;
        case STD_VIDEO_VP9_LEVEL_2_1:
            jdata = "STD_VIDEO_VP9_LEVEL_2_1";
            break;
        case STD_VIDEO_VP9_LEVEL_3_0:
            jdata = "STD_VIDEO_VP9_LEVEL_3_0";
            break;
        case STD_VIDEO_VP9_LEVEL_3_1:
            jdata = "STD_VIDEO_VP9_LEVEL_3_1";
            break;
        case STD_VIDEO_VP9_LEVEL_4_0:
            jdata = "STD_VIDEO_VP9_LEVEL_4_0";
            break;
        case STD_VIDEO_VP9_LEVEL_4_1:
            jdata = "STD_VIDEO_VP9_LEVEL_4_1";
            break;
        case STD_VIDEO_VP9_LEVEL_5_0:
            jdata = "STD_VIDEO_VP9_LEVEL_5_0";
            break;
        case STD_VIDEO_VP9_LEVEL_5_1:
            jdata = "STD_VIDEO_VP9_LEVEL_5_1";
            break;
        case STD_VIDEO_VP9_LEVEL_5_2:
            jdata = "STD_VIDEO_VP9_LEVEL_5_2";
            break;
        case STD_VIDEO_VP9_LEVEL_6_0:
            jdata = "STD_VIDEO_VP9_LEVEL_6_0";
            break;
        case STD_VIDEO_VP9_LEVEL_6_1:
            jdata = "STD_VIDEO_VP9_LEVEL_6_1";
            break;
        case STD_VIDEO_VP9_LEVEL_6_2:
            jdata = "STD_VIDEO_VP9_LEVEL_6_2";
            break;
        case STD_VIDEO_VP9_LEVEL_INVALID:
            jdata = "STD_VIDEO_VP9_LEVEL_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoVP9Profile& value)
{
    switch (value) {
        case STD_VIDEO_VP9_PROFILE_0:
            jdata = "STD_VIDEO_VP9_PROFILE_0";
            break;
        case STD_VIDEO_VP9_PROFILE_1:
            jdata = "STD_VIDEO_VP9_PROFILE_1";
            break;
        case STD_VIDEO_VP9_PROFILE_2:
            jdata = "STD_VIDEO_VP9_PROFILE_2";
            break;
        case STD_VIDEO_VP9_PROFILE_3:
            jdata = "STD_VIDEO_VP9_PROFILE_3";
            break;
        case STD_VIDEO_VP9_PROFILE_INVALID:
            jdata = "STD_VIDEO_VP9_PROFILE_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const StdVideoVP9ReferenceName& value)
{
    switch (value) {
        case STD_VIDEO_VP9_REFERENCE_NAME_INTRA_FRAME:
            jdata = "STD_VIDEO_VP9_REFERENCE_NAME_INTRA_FRAME";
            break;
        case STD_VIDEO_VP9_REFERENCE_NAME_LAST_FRAME:
            jdata = "STD_VIDEO_VP9_REFERENCE_NAME_LAST_FRAME";
            break;
        case STD_VIDEO_VP9_REFERENCE_NAME_GOLDEN_FRAME:
            jdata = "STD_VIDEO_VP9_REFERENCE_NAME_GOLDEN_FRAME";
            break;
        case STD_VIDEO_VP9_REFERENCE_NAME_ALTREF_FRAME:
            jdata = "STD_VIDEO_VP9_REFERENCE_NAME_ALTREF_FRAME";
            break;
        case STD_VIDEO_VP9_REFERENCE_NAME_INVALID:
            jdata = "STD_VIDEO_VP9_REFERENCE_NAME_INVALID";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureBuildTypeKHR& value)
{
    switch (value) {
        case VK_ACCELERATION_STRUCTURE_BUILD_TYPE_HOST_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_BUILD_TYPE_HOST_KHR";
            break;
        case VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR";
            break;
        case VK_ACCELERATION_STRUCTURE_BUILD_TYPE_HOST_OR_DEVICE_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_BUILD_TYPE_HOST_OR_DEVICE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureCompatibilityKHR& value)
{
    switch (value) {
        case VK_ACCELERATION_STRUCTURE_COMPATIBILITY_COMPATIBLE_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_COMPATIBILITY_COMPATIBLE_KHR";
            break;
        case VK_ACCELERATION_STRUCTURE_COMPATIBILITY_INCOMPATIBLE_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_COMPATIBILITY_INCOMPATIBLE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureCreateFlagBitsKHR& value)
{
    switch (value) {
        case VK_ACCELERATION_STRUCTURE_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_KHR";
            break;
        case VK_ACCELERATION_STRUCTURE_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
            jdata = "VK_ACCELERATION_STRUCTURE_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT";
            break;
        case VK_ACCELERATION_STRUCTURE_CREATE_MOTION_BIT_NV:
            jdata = "VK_ACCELERATION_STRUCTURE_CREATE_MOTION_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureMemoryRequirementsTypeNV& value)
{
    switch (value) {
        case VK_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_TYPE_OBJECT_NV:
            jdata = "VK_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_TYPE_OBJECT_NV";
            break;
        case VK_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_TYPE_BUILD_SCRATCH_NV:
            jdata = "VK_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_TYPE_BUILD_SCRATCH_NV";
            break;
        case VK_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_TYPE_UPDATE_SCRATCH_NV:
            jdata = "VK_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_TYPE_UPDATE_SCRATCH_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureMotionInstanceTypeNV& value)
{
    switch (value) {
        case VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_STATIC_NV:
            jdata = "VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_STATIC_NV";
            break;
        case VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_MATRIX_MOTION_NV:
            jdata = "VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_MATRIX_MOTION_NV";
            break;
        case VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_SRT_MOTION_NV:
            jdata = "VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_SRT_MOTION_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureSerializedBlockTypeKHR& value)
{
    switch (value) {
        case VK_ACCELERATION_STRUCTURE_SERIALIZED_BLOCK_TYPE_OPACITY_MICROMAP_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_SERIALIZED_BLOCK_TYPE_OPACITY_MICROMAP_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccelerationStructureTypeKHR& value)
{
    switch (value) {
        case VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR";
            break;
        case VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR";
            break;
        case VK_ACCELERATION_STRUCTURE_TYPE_GENERIC_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_TYPE_GENERIC_KHR";
            break;
        case VK_ACCELERATION_STRUCTURE_TYPE_OPACITY_MICROMAP_KHR:
            jdata = "VK_ACCELERATION_STRUCTURE_TYPE_OPACITY_MICROMAP_KHR";
            break;
        case VK_ACCELERATION_STRUCTURE_TYPE_MID_LEVEL_AMDX:
            jdata = "VK_ACCELERATION_STRUCTURE_TYPE_MID_LEVEL_AMDX";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAccessFlagBits& value)
{
    switch (value) {
        case VK_ACCESS_INDIRECT_COMMAND_READ_BIT:
            jdata = "VK_ACCESS_INDIRECT_COMMAND_READ_BIT";
            break;
        case VK_ACCESS_INDEX_READ_BIT:
            jdata = "VK_ACCESS_INDEX_READ_BIT";
            break;
        case VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT:
            jdata = "VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT";
            break;
        case VK_ACCESS_UNIFORM_READ_BIT:
            jdata = "VK_ACCESS_UNIFORM_READ_BIT";
            break;
        case VK_ACCESS_INPUT_ATTACHMENT_READ_BIT:
            jdata = "VK_ACCESS_INPUT_ATTACHMENT_READ_BIT";
            break;
        case VK_ACCESS_SHADER_READ_BIT:
            jdata = "VK_ACCESS_SHADER_READ_BIT";
            break;
        case VK_ACCESS_SHADER_WRITE_BIT:
            jdata = "VK_ACCESS_SHADER_WRITE_BIT";
            break;
        case VK_ACCESS_COLOR_ATTACHMENT_READ_BIT:
            jdata = "VK_ACCESS_COLOR_ATTACHMENT_READ_BIT";
            break;
        case VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT:
            jdata = "VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT";
            break;
        case VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT:
            jdata = "VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT";
            break;
        case VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT:
            jdata = "VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT";
            break;
        case VK_ACCESS_TRANSFER_READ_BIT:
            jdata = "VK_ACCESS_TRANSFER_READ_BIT";
            break;
        case VK_ACCESS_TRANSFER_WRITE_BIT:
            jdata = "VK_ACCESS_TRANSFER_WRITE_BIT";
            break;
        case VK_ACCESS_HOST_READ_BIT:
            jdata = "VK_ACCESS_HOST_READ_BIT";
            break;
        case VK_ACCESS_HOST_WRITE_BIT:
            jdata = "VK_ACCESS_HOST_WRITE_BIT";
            break;
        case VK_ACCESS_MEMORY_READ_BIT:
            jdata = "VK_ACCESS_MEMORY_READ_BIT";
            break;
        case VK_ACCESS_MEMORY_WRITE_BIT:
            jdata = "VK_ACCESS_MEMORY_WRITE_BIT";
            break;
        case VK_ACCESS_NONE:
            jdata = "VK_ACCESS_NONE";
            break;
        case VK_ACCESS_TRANSFORM_FEEDBACK_WRITE_BIT_EXT:
            jdata = "VK_ACCESS_TRANSFORM_FEEDBACK_WRITE_BIT_EXT";
            break;
        case VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT:
            jdata = "VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT";
            break;
        case VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT:
            jdata = "VK_ACCESS_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT";
            break;
        case VK_ACCESS_CONDITIONAL_RENDERING_READ_BIT_EXT:
            jdata = "VK_ACCESS_CONDITIONAL_RENDERING_READ_BIT_EXT";
            break;
        case VK_ACCESS_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT:
            jdata = "VK_ACCESS_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT";
            break;
        case VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR:
            jdata = "VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR";
            break;
        case VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR:
            jdata = "VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR";
            break;
        case VK_ACCESS_FRAGMENT_DENSITY_MAP_READ_BIT_EXT:
            jdata = "VK_ACCESS_FRAGMENT_DENSITY_MAP_READ_BIT_EXT";
            break;
        case VK_ACCESS_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR:
            jdata = "VK_ACCESS_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR";
            break;
        case VK_ACCESS_COMMAND_PREPROCESS_READ_BIT_EXT:
            jdata = "VK_ACCESS_COMMAND_PREPROCESS_READ_BIT_EXT";
            break;
        case VK_ACCESS_COMMAND_PREPROCESS_WRITE_BIT_EXT:
            jdata = "VK_ACCESS_COMMAND_PREPROCESS_WRITE_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAcquireProfilingLockFlagBitsKHR& value)
{
    jdata = gfxrecon::decode::to_hex_fixed_width(value);
}

void to_json(nlohmann::ordered_json& jdata, const VkAddressCommandFlagBitsKHR& value)
{
    switch (value) {
        case VK_ADDRESS_COMMAND_PROTECTED_BIT_KHR:
            jdata = "VK_ADDRESS_COMMAND_PROTECTED_BIT_KHR";
            break;
        case VK_ADDRESS_COMMAND_FULLY_BOUND_BIT_KHR:
            jdata = "VK_ADDRESS_COMMAND_FULLY_BOUND_BIT_KHR";
            break;
        case VK_ADDRESS_COMMAND_STORAGE_BUFFER_USAGE_BIT_KHR:
            jdata = "VK_ADDRESS_COMMAND_STORAGE_BUFFER_USAGE_BIT_KHR";
            break;
        case VK_ADDRESS_COMMAND_UNKNOWN_STORAGE_BUFFER_USAGE_BIT_KHR:
            jdata = "VK_ADDRESS_COMMAND_UNKNOWN_STORAGE_BUFFER_USAGE_BIT_KHR";
            break;
        case VK_ADDRESS_COMMAND_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR:
            jdata = "VK_ADDRESS_COMMAND_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR";
            break;
        case VK_ADDRESS_COMMAND_UNKNOWN_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR:
            jdata = "VK_ADDRESS_COMMAND_UNKNOWN_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAddressCopyFlagBitsKHR& value)
{
    switch (value) {
        case VK_ADDRESS_COPY_DEVICE_LOCAL_BIT_KHR:
            jdata = "VK_ADDRESS_COPY_DEVICE_LOCAL_BIT_KHR";
            break;
        case VK_ADDRESS_COPY_SPARSE_BIT_KHR:
            jdata = "VK_ADDRESS_COPY_SPARSE_BIT_KHR";
            break;
        case VK_ADDRESS_COPY_PROTECTED_BIT_KHR:
            jdata = "VK_ADDRESS_COPY_PROTECTED_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAntiLagModeAMD& value)
{
    switch (value) {
        case VK_ANTI_LAG_MODE_DRIVER_CONTROL_AMD:
            jdata = "VK_ANTI_LAG_MODE_DRIVER_CONTROL_AMD";
            break;
        case VK_ANTI_LAG_MODE_ON_AMD:
            jdata = "VK_ANTI_LAG_MODE_ON_AMD";
            break;
        case VK_ANTI_LAG_MODE_OFF_AMD:
            jdata = "VK_ANTI_LAG_MODE_OFF_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAntiLagStageAMD& value)
{
    switch (value) {
        case VK_ANTI_LAG_STAGE_INPUT_AMD:
            jdata = "VK_ANTI_LAG_STAGE_INPUT_AMD";
            break;
        case VK_ANTI_LAG_STAGE_PRESENT_AMD:
            jdata = "VK_ANTI_LAG_STAGE_PRESENT_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAttachmentDescriptionFlagBits& value)
{
    switch (value) {
        case VK_ATTACHMENT_DESCRIPTION_MAY_ALIAS_BIT:
            jdata = "VK_ATTACHMENT_DESCRIPTION_MAY_ALIAS_BIT";
            break;
        case VK_ATTACHMENT_DESCRIPTION_RESOLVE_SKIP_TRANSFER_FUNCTION_BIT_KHR:
            jdata = "VK_ATTACHMENT_DESCRIPTION_RESOLVE_SKIP_TRANSFER_FUNCTION_BIT_KHR";
            break;
        case VK_ATTACHMENT_DESCRIPTION_RESOLVE_ENABLE_TRANSFER_FUNCTION_BIT_KHR:
            jdata = "VK_ATTACHMENT_DESCRIPTION_RESOLVE_ENABLE_TRANSFER_FUNCTION_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAttachmentLoadOp& value)
{
    switch (value) {
        case VK_ATTACHMENT_LOAD_OP_LOAD:
            jdata = "VK_ATTACHMENT_LOAD_OP_LOAD";
            break;
        case VK_ATTACHMENT_LOAD_OP_CLEAR:
            jdata = "VK_ATTACHMENT_LOAD_OP_CLEAR";
            break;
        case VK_ATTACHMENT_LOAD_OP_DONT_CARE:
            jdata = "VK_ATTACHMENT_LOAD_OP_DONT_CARE";
            break;
        case VK_ATTACHMENT_LOAD_OP_NONE:
            jdata = "VK_ATTACHMENT_LOAD_OP_NONE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkAttachmentStoreOp& value)
{
    switch (value) {
        case VK_ATTACHMENT_STORE_OP_STORE:
            jdata = "VK_ATTACHMENT_STORE_OP_STORE";
            break;
        case VK_ATTACHMENT_STORE_OP_DONT_CARE:
            jdata = "VK_ATTACHMENT_STORE_OP_DONT_CARE";
            break;
        case VK_ATTACHMENT_STORE_OP_NONE:
            jdata = "VK_ATTACHMENT_STORE_OP_NONE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBlendFactor& value)
{
    switch (value) {
        case VK_BLEND_FACTOR_ZERO:
            jdata = "VK_BLEND_FACTOR_ZERO";
            break;
        case VK_BLEND_FACTOR_ONE:
            jdata = "VK_BLEND_FACTOR_ONE";
            break;
        case VK_BLEND_FACTOR_SRC_COLOR:
            jdata = "VK_BLEND_FACTOR_SRC_COLOR";
            break;
        case VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR:
            jdata = "VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR";
            break;
        case VK_BLEND_FACTOR_DST_COLOR:
            jdata = "VK_BLEND_FACTOR_DST_COLOR";
            break;
        case VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR:
            jdata = "VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR";
            break;
        case VK_BLEND_FACTOR_SRC_ALPHA:
            jdata = "VK_BLEND_FACTOR_SRC_ALPHA";
            break;
        case VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA:
            jdata = "VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA";
            break;
        case VK_BLEND_FACTOR_DST_ALPHA:
            jdata = "VK_BLEND_FACTOR_DST_ALPHA";
            break;
        case VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA:
            jdata = "VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA";
            break;
        case VK_BLEND_FACTOR_CONSTANT_COLOR:
            jdata = "VK_BLEND_FACTOR_CONSTANT_COLOR";
            break;
        case VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR:
            jdata = "VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR";
            break;
        case VK_BLEND_FACTOR_CONSTANT_ALPHA:
            jdata = "VK_BLEND_FACTOR_CONSTANT_ALPHA";
            break;
        case VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA:
            jdata = "VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA";
            break;
        case VK_BLEND_FACTOR_SRC_ALPHA_SATURATE:
            jdata = "VK_BLEND_FACTOR_SRC_ALPHA_SATURATE";
            break;
        case VK_BLEND_FACTOR_SRC1_COLOR:
            jdata = "VK_BLEND_FACTOR_SRC1_COLOR";
            break;
        case VK_BLEND_FACTOR_ONE_MINUS_SRC1_COLOR:
            jdata = "VK_BLEND_FACTOR_ONE_MINUS_SRC1_COLOR";
            break;
        case VK_BLEND_FACTOR_SRC1_ALPHA:
            jdata = "VK_BLEND_FACTOR_SRC1_ALPHA";
            break;
        case VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA:
            jdata = "VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBlendOp& value)
{
    switch (value) {
        case VK_BLEND_OP_ADD:
            jdata = "VK_BLEND_OP_ADD";
            break;
        case VK_BLEND_OP_SUBTRACT:
            jdata = "VK_BLEND_OP_SUBTRACT";
            break;
        case VK_BLEND_OP_REVERSE_SUBTRACT:
            jdata = "VK_BLEND_OP_REVERSE_SUBTRACT";
            break;
        case VK_BLEND_OP_MIN:
            jdata = "VK_BLEND_OP_MIN";
            break;
        case VK_BLEND_OP_MAX:
            jdata = "VK_BLEND_OP_MAX";
            break;
        case VK_BLEND_OP_ZERO_EXT:
            jdata = "VK_BLEND_OP_ZERO_EXT";
            break;
        case VK_BLEND_OP_SRC_EXT:
            jdata = "VK_BLEND_OP_SRC_EXT";
            break;
        case VK_BLEND_OP_DST_EXT:
            jdata = "VK_BLEND_OP_DST_EXT";
            break;
        case VK_BLEND_OP_SRC_OVER_EXT:
            jdata = "VK_BLEND_OP_SRC_OVER_EXT";
            break;
        case VK_BLEND_OP_DST_OVER_EXT:
            jdata = "VK_BLEND_OP_DST_OVER_EXT";
            break;
        case VK_BLEND_OP_SRC_IN_EXT:
            jdata = "VK_BLEND_OP_SRC_IN_EXT";
            break;
        case VK_BLEND_OP_DST_IN_EXT:
            jdata = "VK_BLEND_OP_DST_IN_EXT";
            break;
        case VK_BLEND_OP_SRC_OUT_EXT:
            jdata = "VK_BLEND_OP_SRC_OUT_EXT";
            break;
        case VK_BLEND_OP_DST_OUT_EXT:
            jdata = "VK_BLEND_OP_DST_OUT_EXT";
            break;
        case VK_BLEND_OP_SRC_ATOP_EXT:
            jdata = "VK_BLEND_OP_SRC_ATOP_EXT";
            break;
        case VK_BLEND_OP_DST_ATOP_EXT:
            jdata = "VK_BLEND_OP_DST_ATOP_EXT";
            break;
        case VK_BLEND_OP_XOR_EXT:
            jdata = "VK_BLEND_OP_XOR_EXT";
            break;
        case VK_BLEND_OP_MULTIPLY_EXT:
            jdata = "VK_BLEND_OP_MULTIPLY_EXT";
            break;
        case VK_BLEND_OP_SCREEN_EXT:
            jdata = "VK_BLEND_OP_SCREEN_EXT";
            break;
        case VK_BLEND_OP_OVERLAY_EXT:
            jdata = "VK_BLEND_OP_OVERLAY_EXT";
            break;
        case VK_BLEND_OP_DARKEN_EXT:
            jdata = "VK_BLEND_OP_DARKEN_EXT";
            break;
        case VK_BLEND_OP_LIGHTEN_EXT:
            jdata = "VK_BLEND_OP_LIGHTEN_EXT";
            break;
        case VK_BLEND_OP_COLORDODGE_EXT:
            jdata = "VK_BLEND_OP_COLORDODGE_EXT";
            break;
        case VK_BLEND_OP_COLORBURN_EXT:
            jdata = "VK_BLEND_OP_COLORBURN_EXT";
            break;
        case VK_BLEND_OP_HARDLIGHT_EXT:
            jdata = "VK_BLEND_OP_HARDLIGHT_EXT";
            break;
        case VK_BLEND_OP_SOFTLIGHT_EXT:
            jdata = "VK_BLEND_OP_SOFTLIGHT_EXT";
            break;
        case VK_BLEND_OP_DIFFERENCE_EXT:
            jdata = "VK_BLEND_OP_DIFFERENCE_EXT";
            break;
        case VK_BLEND_OP_EXCLUSION_EXT:
            jdata = "VK_BLEND_OP_EXCLUSION_EXT";
            break;
        case VK_BLEND_OP_INVERT_EXT:
            jdata = "VK_BLEND_OP_INVERT_EXT";
            break;
        case VK_BLEND_OP_INVERT_RGB_EXT:
            jdata = "VK_BLEND_OP_INVERT_RGB_EXT";
            break;
        case VK_BLEND_OP_LINEARDODGE_EXT:
            jdata = "VK_BLEND_OP_LINEARDODGE_EXT";
            break;
        case VK_BLEND_OP_LINEARBURN_EXT:
            jdata = "VK_BLEND_OP_LINEARBURN_EXT";
            break;
        case VK_BLEND_OP_VIVIDLIGHT_EXT:
            jdata = "VK_BLEND_OP_VIVIDLIGHT_EXT";
            break;
        case VK_BLEND_OP_LINEARLIGHT_EXT:
            jdata = "VK_BLEND_OP_LINEARLIGHT_EXT";
            break;
        case VK_BLEND_OP_PINLIGHT_EXT:
            jdata = "VK_BLEND_OP_PINLIGHT_EXT";
            break;
        case VK_BLEND_OP_HARDMIX_EXT:
            jdata = "VK_BLEND_OP_HARDMIX_EXT";
            break;
        case VK_BLEND_OP_HSL_HUE_EXT:
            jdata = "VK_BLEND_OP_HSL_HUE_EXT";
            break;
        case VK_BLEND_OP_HSL_SATURATION_EXT:
            jdata = "VK_BLEND_OP_HSL_SATURATION_EXT";
            break;
        case VK_BLEND_OP_HSL_COLOR_EXT:
            jdata = "VK_BLEND_OP_HSL_COLOR_EXT";
            break;
        case VK_BLEND_OP_HSL_LUMINOSITY_EXT:
            jdata = "VK_BLEND_OP_HSL_LUMINOSITY_EXT";
            break;
        case VK_BLEND_OP_PLUS_EXT:
            jdata = "VK_BLEND_OP_PLUS_EXT";
            break;
        case VK_BLEND_OP_PLUS_CLAMPED_EXT:
            jdata = "VK_BLEND_OP_PLUS_CLAMPED_EXT";
            break;
        case VK_BLEND_OP_PLUS_CLAMPED_ALPHA_EXT:
            jdata = "VK_BLEND_OP_PLUS_CLAMPED_ALPHA_EXT";
            break;
        case VK_BLEND_OP_PLUS_DARKER_EXT:
            jdata = "VK_BLEND_OP_PLUS_DARKER_EXT";
            break;
        case VK_BLEND_OP_MINUS_EXT:
            jdata = "VK_BLEND_OP_MINUS_EXT";
            break;
        case VK_BLEND_OP_MINUS_CLAMPED_EXT:
            jdata = "VK_BLEND_OP_MINUS_CLAMPED_EXT";
            break;
        case VK_BLEND_OP_CONTRAST_EXT:
            jdata = "VK_BLEND_OP_CONTRAST_EXT";
            break;
        case VK_BLEND_OP_INVERT_OVG_EXT:
            jdata = "VK_BLEND_OP_INVERT_OVG_EXT";
            break;
        case VK_BLEND_OP_RED_EXT:
            jdata = "VK_BLEND_OP_RED_EXT";
            break;
        case VK_BLEND_OP_GREEN_EXT:
            jdata = "VK_BLEND_OP_GREEN_EXT";
            break;
        case VK_BLEND_OP_BLUE_EXT:
            jdata = "VK_BLEND_OP_BLUE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBlendOverlapEXT& value)
{
    switch (value) {
        case VK_BLEND_OVERLAP_UNCORRELATED_EXT:
            jdata = "VK_BLEND_OVERLAP_UNCORRELATED_EXT";
            break;
        case VK_BLEND_OVERLAP_DISJOINT_EXT:
            jdata = "VK_BLEND_OVERLAP_DISJOINT_EXT";
            break;
        case VK_BLEND_OVERLAP_CONJOINT_EXT:
            jdata = "VK_BLEND_OVERLAP_CONJOINT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBlockMatchWindowCompareModeQCOM& value)
{
    switch (value) {
        case VK_BLOCK_MATCH_WINDOW_COMPARE_MODE_MIN_QCOM:
            jdata = "VK_BLOCK_MATCH_WINDOW_COMPARE_MODE_MIN_QCOM";
            break;
        case VK_BLOCK_MATCH_WINDOW_COMPARE_MODE_MAX_QCOM:
            jdata = "VK_BLOCK_MATCH_WINDOW_COMPARE_MODE_MAX_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBorderColor& value)
{
    switch (value) {
        case VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK:
            jdata = "VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK";
            break;
        case VK_BORDER_COLOR_INT_TRANSPARENT_BLACK:
            jdata = "VK_BORDER_COLOR_INT_TRANSPARENT_BLACK";
            break;
        case VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK:
            jdata = "VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK";
            break;
        case VK_BORDER_COLOR_INT_OPAQUE_BLACK:
            jdata = "VK_BORDER_COLOR_INT_OPAQUE_BLACK";
            break;
        case VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE:
            jdata = "VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE";
            break;
        case VK_BORDER_COLOR_INT_OPAQUE_WHITE:
            jdata = "VK_BORDER_COLOR_INT_OPAQUE_WHITE";
            break;
        case VK_BORDER_COLOR_FLOAT_CUSTOM_EXT:
            jdata = "VK_BORDER_COLOR_FLOAT_CUSTOM_EXT";
            break;
        case VK_BORDER_COLOR_INT_CUSTOM_EXT:
            jdata = "VK_BORDER_COLOR_INT_CUSTOM_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBufferCreateFlagBits& value)
{
    switch (value) {
        case VK_BUFFER_CREATE_SPARSE_BINDING_BIT:
            jdata = "VK_BUFFER_CREATE_SPARSE_BINDING_BIT";
            break;
        case VK_BUFFER_CREATE_SPARSE_RESIDENCY_BIT:
            jdata = "VK_BUFFER_CREATE_SPARSE_RESIDENCY_BIT";
            break;
        case VK_BUFFER_CREATE_SPARSE_ALIASED_BIT:
            jdata = "VK_BUFFER_CREATE_SPARSE_ALIASED_BIT";
            break;
        case VK_BUFFER_CREATE_PROTECTED_BIT:
            jdata = "VK_BUFFER_CREATE_PROTECTED_BIT";
            break;
        case VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT:
            jdata = "VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT";
            break;
        case VK_BUFFER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
            jdata = "VK_BUFFER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT";
            break;
        case VK_BUFFER_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR:
            jdata = "VK_BUFFER_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBufferUsageFlagBits& value)
{
    switch (value) {
        case VK_BUFFER_USAGE_TRANSFER_SRC_BIT:
            jdata = "VK_BUFFER_USAGE_TRANSFER_SRC_BIT";
            break;
        case VK_BUFFER_USAGE_TRANSFER_DST_BIT:
            jdata = "VK_BUFFER_USAGE_TRANSFER_DST_BIT";
            break;
        case VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_STORAGE_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_STORAGE_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_INDEX_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_INDEX_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_VERTEX_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_VERTEX_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT:
            jdata = "VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT";
            break;
        case VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT:
            jdata = "VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT";
            break;
        case VK_BUFFER_USAGE_VIDEO_DECODE_SRC_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_VIDEO_DECODE_SRC_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_VIDEO_DECODE_DST_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_VIDEO_DECODE_DST_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_EXECUTION_GRAPH_SCRATCH_BIT_AMDX:
            jdata = "VK_BUFFER_USAGE_EXECUTION_GRAPH_SCRATCH_BIT_AMDX";
            break;
        case VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_VIDEO_ENCODE_DST_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_VIDEO_ENCODE_DST_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_VIDEO_ENCODE_SRC_BIT_KHR:
            jdata = "VK_BUFFER_USAGE_VIDEO_ENCODE_SRC_BIT_KHR";
            break;
        case VK_BUFFER_USAGE_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_MICROMAP_STORAGE_BIT_EXT:
            jdata = "VK_BUFFER_USAGE_MICROMAP_STORAGE_BIT_EXT";
            break;
        case VK_BUFFER_USAGE_TILE_MEMORY_BIT_QCOM:
            jdata = "VK_BUFFER_USAGE_TILE_MEMORY_BIT_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBuildAccelerationStructureFlagBitsKHR& value)
{
    switch (value) {
        case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_COMPACTION_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_COMPACTION_BIT_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_LOW_MEMORY_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_LOW_MEMORY_BIT_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_MOTION_BIT_NV:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_MOTION_BIT_NV";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_DATA_UPDATE_BIT_EXT:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_DATA_UPDATE_BIT_EXT";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISPLACEMENT_MICROMAP_UPDATE_BIT_NV:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISPLACEMENT_MICROMAP_UPDATE_BIT_NV";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_BIT_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_CLUSTER_OPACITY_MICROMAPS_BIT_NV:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_CLUSTER_OPACITY_MICROMAPS_BIT_NV";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_UPDATE_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_UPDATE_BIT_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISABLE_OPACITY_MICROMAPS_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISABLE_OPACITY_MICROMAPS_BIT_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_MICROMAP_LOSSY_BIT_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_MICROMAP_LOSSY_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBuildAccelerationStructureModeKHR& value)
{
    switch (value) {
        case VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR";
            break;
        case VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR:
            jdata = "VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBuildMicromapFlagBitsEXT& value)
{
    switch (value) {
        case VK_BUILD_MICROMAP_PREFER_FAST_TRACE_BIT_EXT:
            jdata = "VK_BUILD_MICROMAP_PREFER_FAST_TRACE_BIT_EXT";
            break;
        case VK_BUILD_MICROMAP_PREFER_FAST_BUILD_BIT_EXT:
            jdata = "VK_BUILD_MICROMAP_PREFER_FAST_BUILD_BIT_EXT";
            break;
        case VK_BUILD_MICROMAP_ALLOW_COMPACTION_BIT_EXT:
            jdata = "VK_BUILD_MICROMAP_ALLOW_COMPACTION_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkBuildMicromapModeEXT& value)
{
    switch (value) {
        case VK_BUILD_MICROMAP_MODE_BUILD_EXT:
            jdata = "VK_BUILD_MICROMAP_MODE_BUILD_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkChromaLocation& value)
{
    switch (value) {
        case VK_CHROMA_LOCATION_COSITED_EVEN:
            jdata = "VK_CHROMA_LOCATION_COSITED_EVEN";
            break;
        case VK_CHROMA_LOCATION_MIDPOINT:
            jdata = "VK_CHROMA_LOCATION_MIDPOINT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCoarseSampleOrderTypeNV& value)
{
    switch (value) {
        case VK_COARSE_SAMPLE_ORDER_TYPE_DEFAULT_NV:
            jdata = "VK_COARSE_SAMPLE_ORDER_TYPE_DEFAULT_NV";
            break;
        case VK_COARSE_SAMPLE_ORDER_TYPE_CUSTOM_NV:
            jdata = "VK_COARSE_SAMPLE_ORDER_TYPE_CUSTOM_NV";
            break;
        case VK_COARSE_SAMPLE_ORDER_TYPE_PIXEL_MAJOR_NV:
            jdata = "VK_COARSE_SAMPLE_ORDER_TYPE_PIXEL_MAJOR_NV";
            break;
        case VK_COARSE_SAMPLE_ORDER_TYPE_SAMPLE_MAJOR_NV:
            jdata = "VK_COARSE_SAMPLE_ORDER_TYPE_SAMPLE_MAJOR_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkColorComponentFlagBits& value)
{
    switch (value) {
        case VK_COLOR_COMPONENT_R_BIT:
            jdata = "VK_COLOR_COMPONENT_R_BIT";
            break;
        case VK_COLOR_COMPONENT_G_BIT:
            jdata = "VK_COLOR_COMPONENT_G_BIT";
            break;
        case VK_COLOR_COMPONENT_B_BIT:
            jdata = "VK_COLOR_COMPONENT_B_BIT";
            break;
        case VK_COLOR_COMPONENT_A_BIT:
            jdata = "VK_COLOR_COMPONENT_A_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkColorSpaceKHR& value)
{
    switch (value) {
        case VK_COLOR_SPACE_SRGB_NONLINEAR_KHR:
            jdata = "VK_COLOR_SPACE_SRGB_NONLINEAR_KHR";
            break;
        case VK_COLOR_SPACE_DISPLAY_P3_NONLINEAR_EXT:
            jdata = "VK_COLOR_SPACE_DISPLAY_P3_NONLINEAR_EXT";
            break;
        case VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT:
            jdata = "VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT";
            break;
        case VK_COLOR_SPACE_DISPLAY_P3_LINEAR_EXT:
            jdata = "VK_COLOR_SPACE_DISPLAY_P3_LINEAR_EXT";
            break;
        case VK_COLOR_SPACE_DCI_P3_NONLINEAR_EXT:
            jdata = "VK_COLOR_SPACE_DCI_P3_NONLINEAR_EXT";
            break;
        case VK_COLOR_SPACE_BT709_LINEAR_EXT:
            jdata = "VK_COLOR_SPACE_BT709_LINEAR_EXT";
            break;
        case VK_COLOR_SPACE_BT709_NONLINEAR_EXT:
            jdata = "VK_COLOR_SPACE_BT709_NONLINEAR_EXT";
            break;
        case VK_COLOR_SPACE_BT2020_LINEAR_EXT:
            jdata = "VK_COLOR_SPACE_BT2020_LINEAR_EXT";
            break;
        case VK_COLOR_SPACE_HDR10_ST2084_EXT:
            jdata = "VK_COLOR_SPACE_HDR10_ST2084_EXT";
            break;
        case VK_COLOR_SPACE_DOLBYVISION_EXT:
            jdata = "VK_COLOR_SPACE_DOLBYVISION_EXT";
            break;
        case VK_COLOR_SPACE_HDR10_HLG_EXT:
            jdata = "VK_COLOR_SPACE_HDR10_HLG_EXT";
            break;
        case VK_COLOR_SPACE_ADOBERGB_LINEAR_EXT:
            jdata = "VK_COLOR_SPACE_ADOBERGB_LINEAR_EXT";
            break;
        case VK_COLOR_SPACE_ADOBERGB_NONLINEAR_EXT:
            jdata = "VK_COLOR_SPACE_ADOBERGB_NONLINEAR_EXT";
            break;
        case VK_COLOR_SPACE_PASS_THROUGH_EXT:
            jdata = "VK_COLOR_SPACE_PASS_THROUGH_EXT";
            break;
        case VK_COLOR_SPACE_EXTENDED_SRGB_NONLINEAR_EXT:
            jdata = "VK_COLOR_SPACE_EXTENDED_SRGB_NONLINEAR_EXT";
            break;
        case VK_COLOR_SPACE_DISPLAY_NATIVE_AMD:
            jdata = "VK_COLOR_SPACE_DISPLAY_NATIVE_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandBufferLevel& value)
{
    switch (value) {
        case VK_COMMAND_BUFFER_LEVEL_PRIMARY:
            jdata = "VK_COMMAND_BUFFER_LEVEL_PRIMARY";
            break;
        case VK_COMMAND_BUFFER_LEVEL_SECONDARY:
            jdata = "VK_COMMAND_BUFFER_LEVEL_SECONDARY";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandBufferResetFlagBits& value)
{
    switch (value) {
        case VK_COMMAND_BUFFER_RESET_RELEASE_RESOURCES_BIT:
            jdata = "VK_COMMAND_BUFFER_RESET_RELEASE_RESOURCES_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandBufferUsageFlagBits& value)
{
    switch (value) {
        case VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT:
            jdata = "VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT";
            break;
        case VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT:
            jdata = "VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT";
            break;
        case VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT:
            jdata = "VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandPoolCreateFlagBits& value)
{
    switch (value) {
        case VK_COMMAND_POOL_CREATE_TRANSIENT_BIT:
            jdata = "VK_COMMAND_POOL_CREATE_TRANSIENT_BIT";
            break;
        case VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT:
            jdata = "VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT";
            break;
        case VK_COMMAND_POOL_CREATE_PROTECTED_BIT:
            jdata = "VK_COMMAND_POOL_CREATE_PROTECTED_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCommandPoolResetFlagBits& value)
{
    switch (value) {
        case VK_COMMAND_POOL_RESET_RELEASE_RESOURCES_BIT:
            jdata = "VK_COMMAND_POOL_RESET_RELEASE_RESOURCES_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCompareOp& value)
{
    switch (value) {
        case VK_COMPARE_OP_NEVER:
            jdata = "VK_COMPARE_OP_NEVER";
            break;
        case VK_COMPARE_OP_LESS:
            jdata = "VK_COMPARE_OP_LESS";
            break;
        case VK_COMPARE_OP_EQUAL:
            jdata = "VK_COMPARE_OP_EQUAL";
            break;
        case VK_COMPARE_OP_LESS_OR_EQUAL:
            jdata = "VK_COMPARE_OP_LESS_OR_EQUAL";
            break;
        case VK_COMPARE_OP_GREATER:
            jdata = "VK_COMPARE_OP_GREATER";
            break;
        case VK_COMPARE_OP_NOT_EQUAL:
            jdata = "VK_COMPARE_OP_NOT_EQUAL";
            break;
        case VK_COMPARE_OP_GREATER_OR_EQUAL:
            jdata = "VK_COMPARE_OP_GREATER_OR_EQUAL";
            break;
        case VK_COMPARE_OP_ALWAYS:
            jdata = "VK_COMPARE_OP_ALWAYS";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkComponentSwizzle& value)
{
    switch (value) {
        case VK_COMPONENT_SWIZZLE_IDENTITY:
            jdata = "VK_COMPONENT_SWIZZLE_IDENTITY";
            break;
        case VK_COMPONENT_SWIZZLE_ZERO:
            jdata = "VK_COMPONENT_SWIZZLE_ZERO";
            break;
        case VK_COMPONENT_SWIZZLE_ONE:
            jdata = "VK_COMPONENT_SWIZZLE_ONE";
            break;
        case VK_COMPONENT_SWIZZLE_R:
            jdata = "VK_COMPONENT_SWIZZLE_R";
            break;
        case VK_COMPONENT_SWIZZLE_G:
            jdata = "VK_COMPONENT_SWIZZLE_G";
            break;
        case VK_COMPONENT_SWIZZLE_B:
            jdata = "VK_COMPONENT_SWIZZLE_B";
            break;
        case VK_COMPONENT_SWIZZLE_A:
            jdata = "VK_COMPONENT_SWIZZLE_A";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkComponentTypeKHR& value)
{
    switch (value) {
        case VK_COMPONENT_TYPE_FLOAT16_KHR:
            jdata = "VK_COMPONENT_TYPE_FLOAT16_KHR";
            break;
        case VK_COMPONENT_TYPE_FLOAT32_KHR:
            jdata = "VK_COMPONENT_TYPE_FLOAT32_KHR";
            break;
        case VK_COMPONENT_TYPE_FLOAT64_KHR:
            jdata = "VK_COMPONENT_TYPE_FLOAT64_KHR";
            break;
        case VK_COMPONENT_TYPE_SINT8_KHR:
            jdata = "VK_COMPONENT_TYPE_SINT8_KHR";
            break;
        case VK_COMPONENT_TYPE_SINT16_KHR:
            jdata = "VK_COMPONENT_TYPE_SINT16_KHR";
            break;
        case VK_COMPONENT_TYPE_SINT32_KHR:
            jdata = "VK_COMPONENT_TYPE_SINT32_KHR";
            break;
        case VK_COMPONENT_TYPE_SINT64_KHR:
            jdata = "VK_COMPONENT_TYPE_SINT64_KHR";
            break;
        case VK_COMPONENT_TYPE_UINT8_KHR:
            jdata = "VK_COMPONENT_TYPE_UINT8_KHR";
            break;
        case VK_COMPONENT_TYPE_UINT16_KHR:
            jdata = "VK_COMPONENT_TYPE_UINT16_KHR";
            break;
        case VK_COMPONENT_TYPE_UINT32_KHR:
            jdata = "VK_COMPONENT_TYPE_UINT32_KHR";
            break;
        case VK_COMPONENT_TYPE_UINT64_KHR:
            jdata = "VK_COMPONENT_TYPE_UINT64_KHR";
            break;
        case VK_COMPONENT_TYPE_BFLOAT16_KHR:
            jdata = "VK_COMPONENT_TYPE_BFLOAT16_KHR";
            break;
        case VK_COMPONENT_TYPE_FLOAT8_E4M3_EXT:
            jdata = "VK_COMPONENT_TYPE_FLOAT8_E4M3_EXT";
            break;
        case VK_COMPONENT_TYPE_FLOAT8_E5M2_EXT:
            jdata = "VK_COMPONENT_TYPE_FLOAT8_E5M2_EXT";
            break;
        case VK_COMPONENT_TYPE_FLOAT6_E2M3_EXT:
            jdata = "VK_COMPONENT_TYPE_FLOAT6_E2M3_EXT";
            break;
        case VK_COMPONENT_TYPE_FLOAT6_E3M2_EXT:
            jdata = "VK_COMPONENT_TYPE_FLOAT6_E3M2_EXT";
            break;
        case VK_COMPONENT_TYPE_FLOAT4_E2M1_EXT:
            jdata = "VK_COMPONENT_TYPE_FLOAT4_E2M1_EXT";
            break;
        case VK_COMPONENT_TYPE_FLOAT8_UNSIGNED_E8M0_EXT:
            jdata = "VK_COMPONENT_TYPE_FLOAT8_UNSIGNED_E8M0_EXT";
            break;
        case VK_COMPONENT_TYPE_MXINT8_EXT:
            jdata = "VK_COMPONENT_TYPE_MXINT8_EXT";
            break;
        case VK_COMPONENT_TYPE_SINT8_PACKED_EXT:
            jdata = "VK_COMPONENT_TYPE_SINT8_PACKED_EXT";
            break;
        case VK_COMPONENT_TYPE_UINT8_PACKED_EXT:
            jdata = "VK_COMPONENT_TYPE_UINT8_PACKED_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCompositeAlphaFlagBitsKHR& value)
{
    switch (value) {
        case VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR:
            jdata = "VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR";
            break;
        case VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR:
            jdata = "VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR";
            break;
        case VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR:
            jdata = "VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR";
            break;
        case VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR:
            jdata = "VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkConditionalRenderingFlagBitsEXT& value)
{
    switch (value) {
        case VK_CONDITIONAL_RENDERING_INVERTED_BIT_EXT:
            jdata = "VK_CONDITIONAL_RENDERING_INVERTED_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkConservativeRasterizationModeEXT& value)
{
    switch (value) {
        case VK_CONSERVATIVE_RASTERIZATION_MODE_DISABLED_EXT:
            jdata = "VK_CONSERVATIVE_RASTERIZATION_MODE_DISABLED_EXT";
            break;
        case VK_CONSERVATIVE_RASTERIZATION_MODE_OVERESTIMATE_EXT:
            jdata = "VK_CONSERVATIVE_RASTERIZATION_MODE_OVERESTIMATE_EXT";
            break;
        case VK_CONSERVATIVE_RASTERIZATION_MODE_UNDERESTIMATE_EXT:
            jdata = "VK_CONSERVATIVE_RASTERIZATION_MODE_UNDERESTIMATE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCooperativeMatrixFlagBitsEXT& value)
{
    switch (value) {
        case VK_COOPERATIVE_MATRIX_SATURATING_ACCUMULATION_BIT_EXT:
            jdata = "VK_COOPERATIVE_MATRIX_SATURATING_ACCUMULATION_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCooperativeVectorMatrixLayoutEXT& value)
{
    switch (value) {
        case VK_COOPERATIVE_VECTOR_MATRIX_LAYOUT_ROW_MAJOR_EXT:
            jdata = "VK_COOPERATIVE_VECTOR_MATRIX_LAYOUT_ROW_MAJOR_EXT";
            break;
        case VK_COOPERATIVE_VECTOR_MATRIX_LAYOUT_COLUMN_MAJOR_EXT:
            jdata = "VK_COOPERATIVE_VECTOR_MATRIX_LAYOUT_COLUMN_MAJOR_EXT";
            break;
        case VK_COOPERATIVE_VECTOR_MATRIX_LAYOUT_INFERENCING_OPTIMAL_EXT:
            jdata = "VK_COOPERATIVE_VECTOR_MATRIX_LAYOUT_INFERENCING_OPTIMAL_EXT";
            break;
        case VK_COOPERATIVE_VECTOR_MATRIX_LAYOUT_TRAINING_OPTIMAL_EXT:
            jdata = "VK_COOPERATIVE_VECTOR_MATRIX_LAYOUT_TRAINING_OPTIMAL_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCopyAccelerationStructureModeKHR& value)
{
    switch (value) {
        case VK_COPY_ACCELERATION_STRUCTURE_MODE_CLONE_KHR:
            jdata = "VK_COPY_ACCELERATION_STRUCTURE_MODE_CLONE_KHR";
            break;
        case VK_COPY_ACCELERATION_STRUCTURE_MODE_COMPACT_KHR:
            jdata = "VK_COPY_ACCELERATION_STRUCTURE_MODE_COMPACT_KHR";
            break;
        case VK_COPY_ACCELERATION_STRUCTURE_MODE_SERIALIZE_KHR:
            jdata = "VK_COPY_ACCELERATION_STRUCTURE_MODE_SERIALIZE_KHR";
            break;
        case VK_COPY_ACCELERATION_STRUCTURE_MODE_DESERIALIZE_KHR:
            jdata = "VK_COPY_ACCELERATION_STRUCTURE_MODE_DESERIALIZE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCopyMicromapModeEXT& value)
{
    switch (value) {
        case VK_COPY_MICROMAP_MODE_CLONE_EXT:
            jdata = "VK_COPY_MICROMAP_MODE_CLONE_EXT";
            break;
        case VK_COPY_MICROMAP_MODE_SERIALIZE_EXT:
            jdata = "VK_COPY_MICROMAP_MODE_SERIALIZE_EXT";
            break;
        case VK_COPY_MICROMAP_MODE_DESERIALIZE_EXT:
            jdata = "VK_COPY_MICROMAP_MODE_DESERIALIZE_EXT";
            break;
        case VK_COPY_MICROMAP_MODE_COMPACT_EXT:
            jdata = "VK_COPY_MICROMAP_MODE_COMPACT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCoverageModulationModeNV& value)
{
    switch (value) {
        case VK_COVERAGE_MODULATION_MODE_NONE_NV:
            jdata = "VK_COVERAGE_MODULATION_MODE_NONE_NV";
            break;
        case VK_COVERAGE_MODULATION_MODE_RGB_NV:
            jdata = "VK_COVERAGE_MODULATION_MODE_RGB_NV";
            break;
        case VK_COVERAGE_MODULATION_MODE_ALPHA_NV:
            jdata = "VK_COVERAGE_MODULATION_MODE_ALPHA_NV";
            break;
        case VK_COVERAGE_MODULATION_MODE_RGBA_NV:
            jdata = "VK_COVERAGE_MODULATION_MODE_RGBA_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCoverageReductionModeNV& value)
{
    switch (value) {
        case VK_COVERAGE_REDUCTION_MODE_MERGE_NV:
            jdata = "VK_COVERAGE_REDUCTION_MODE_MERGE_NV";
            break;
        case VK_COVERAGE_REDUCTION_MODE_TRUNCATE_NV:
            jdata = "VK_COVERAGE_REDUCTION_MODE_TRUNCATE_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCubicFilterWeightsQCOM& value)
{
    switch (value) {
        case VK_CUBIC_FILTER_WEIGHTS_CATMULL_ROM_QCOM:
            jdata = "VK_CUBIC_FILTER_WEIGHTS_CATMULL_ROM_QCOM";
            break;
        case VK_CUBIC_FILTER_WEIGHTS_ZERO_TANGENT_CARDINAL_QCOM:
            jdata = "VK_CUBIC_FILTER_WEIGHTS_ZERO_TANGENT_CARDINAL_QCOM";
            break;
        case VK_CUBIC_FILTER_WEIGHTS_B_SPLINE_QCOM:
            jdata = "VK_CUBIC_FILTER_WEIGHTS_B_SPLINE_QCOM";
            break;
        case VK_CUBIC_FILTER_WEIGHTS_MITCHELL_NETRAVALI_QCOM:
            jdata = "VK_CUBIC_FILTER_WEIGHTS_MITCHELL_NETRAVALI_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkCullModeFlagBits& value)
{
    switch (value) {
        case VK_CULL_MODE_NONE:
            jdata = "VK_CULL_MODE_NONE";
            break;
        case VK_CULL_MODE_FRONT_BIT:
            jdata = "VK_CULL_MODE_FRONT_BIT";
            break;
        case VK_CULL_MODE_BACK_BIT:
            jdata = "VK_CULL_MODE_BACK_BIT";
            break;
        case VK_CULL_MODE_FRONT_AND_BACK:
            jdata = "VK_CULL_MODE_FRONT_AND_BACK";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphModelCacheTypeQCOM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_MODEL_CACHE_TYPE_GENERIC_BINARY_QCOM:
            jdata = "VK_DATA_GRAPH_MODEL_CACHE_TYPE_GENERIC_BINARY_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowCreateFlagBitsARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_HINT_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_HINT_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_COST_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_ENABLE_COST_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_RESERVED_30_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_CREATE_RESERVED_30_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowExecuteFlagBitsARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_DISABLE_TEMPORAL_HINTS_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_DISABLE_TEMPORAL_HINTS_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_INPUT_UNCHANGED_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_INPUT_UNCHANGED_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_REFERENCE_UNCHANGED_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_REFERENCE_UNCHANGED_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_INPUT_IS_PREVIOUS_REFERENCE_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_INPUT_IS_PREVIOUS_REFERENCE_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_REFERENCE_IS_PREVIOUS_INPUT_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_EXECUTE_REFERENCE_IS_PREVIOUS_INPUT_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowGridSizeFlagBitsARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowImageUsageFlagBitsARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_UNKNOWN_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_UNKNOWN_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_INPUT_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_INPUT_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_OUTPUT_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_OUTPUT_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_HINT_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_HINT_BIT_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_COST_BIT_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_IMAGE_USAGE_COST_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphOpticalFlowPerformanceLevelARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_OPTICAL_FLOW_PERFORMANCE_LEVEL_UNKNOWN_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_PERFORMANCE_LEVEL_UNKNOWN_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_PERFORMANCE_LEVEL_SLOW_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_PERFORMANCE_LEVEL_SLOW_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_PERFORMANCE_LEVEL_MEDIUM_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_PERFORMANCE_LEVEL_MEDIUM_ARM";
            break;
        case VK_DATA_GRAPH_OPTICAL_FLOW_PERFORMANCE_LEVEL_FAST_ARM:
            jdata = "VK_DATA_GRAPH_OPTICAL_FLOW_PERFORMANCE_LEVEL_FAST_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelineNodeConnectionTypeARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_INPUT_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_INPUT_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_REFERENCE_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_REFERENCE_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_HINT_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_HINT_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_FLOW_VECTOR_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_FLOW_VECTOR_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_COST_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_NODE_CONNECTION_TYPE_OPTICAL_FLOW_COST_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelineNodeTypeARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_PIPELINE_NODE_TYPE_OPTICAL_FLOW_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_NODE_TYPE_OPTICAL_FLOW_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelinePropertyARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_PIPELINE_PROPERTY_CREATION_LOG_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_PROPERTY_CREATION_LOG_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_PROPERTY_IDENTIFIER_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_PROPERTY_IDENTIFIER_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_PROPERTY_NEURAL_ACCELERATOR_DEBUG_DATABASE_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_PROPERTY_NEURAL_ACCELERATOR_DEBUG_DATABASE_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_PROPERTY_NEURAL_ACCELERATOR_STATISTICS_INFO_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_PROPERTY_NEURAL_ACCELERATOR_STATISTICS_INFO_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelineSessionBindPointARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_TRANSIENT_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_TRANSIENT_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_OPTICAL_FLOW_CACHE_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_OPTICAL_FLOW_CACHE_ARM";
            break;
        case VK_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_NEURAL_ACCELERATOR_STATISTICS_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_NEURAL_ACCELERATOR_STATISTICS_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDataGraphPipelineSessionBindPointTypeARM& value)
{
    switch (value) {
        case VK_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_TYPE_MEMORY_ARM:
            jdata = "VK_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_TYPE_MEMORY_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugReportFlagBitsEXT& value)
{
    switch (value) {
        case VK_DEBUG_REPORT_INFORMATION_BIT_EXT:
            jdata = "VK_DEBUG_REPORT_INFORMATION_BIT_EXT";
            break;
        case VK_DEBUG_REPORT_WARNING_BIT_EXT:
            jdata = "VK_DEBUG_REPORT_WARNING_BIT_EXT";
            break;
        case VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT:
            jdata = "VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT";
            break;
        case VK_DEBUG_REPORT_ERROR_BIT_EXT:
            jdata = "VK_DEBUG_REPORT_ERROR_BIT_EXT";
            break;
        case VK_DEBUG_REPORT_DEBUG_BIT_EXT:
            jdata = "VK_DEBUG_REPORT_DEBUG_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugReportObjectTypeEXT& value)
{
    switch (value) {
        case VK_DEBUG_REPORT_OBJECT_TYPE_UNKNOWN_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_UNKNOWN_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_INSTANCE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_INSTANCE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_PHYSICAL_DEVICE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_PHYSICAL_DEVICE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DEVICE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DEVICE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_QUEUE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_QUEUE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_SEMAPHORE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_SEMAPHORE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_COMMAND_BUFFER_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_COMMAND_BUFFER_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_FENCE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_FENCE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DEVICE_MEMORY_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DEVICE_MEMORY_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_BUFFER_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_BUFFER_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_IMAGE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_IMAGE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_EVENT_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_EVENT_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_QUERY_POOL_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_QUERY_POOL_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_BUFFER_VIEW_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_BUFFER_VIEW_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_IMAGE_VIEW_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_IMAGE_VIEW_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_SHADER_MODULE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_SHADER_MODULE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_PIPELINE_CACHE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_PIPELINE_CACHE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_PIPELINE_LAYOUT_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_PIPELINE_LAYOUT_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_RENDER_PASS_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_RENDER_PASS_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_PIPELINE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_PIPELINE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_SAMPLER_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_SAMPLER_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_POOL_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_POOL_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_SET_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_SET_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_FRAMEBUFFER_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_FRAMEBUFFER_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_COMMAND_POOL_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_COMMAND_POOL_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_SURFACE_KHR_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_SURFACE_KHR_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_SWAPCHAIN_KHR_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_SWAPCHAIN_KHR_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DEBUG_REPORT_CALLBACK_EXT_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DEBUG_REPORT_CALLBACK_EXT_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DISPLAY_KHR_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DISPLAY_KHR_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DISPLAY_MODE_KHR_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DISPLAY_MODE_KHR_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_VALIDATION_CACHE_EXT_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_VALIDATION_CACHE_EXT_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_SAMPLER_YCBCR_CONVERSION_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_SAMPLER_YCBCR_CONVERSION_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_CU_MODULE_NVX_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_CU_MODULE_NVX_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_CU_FUNCTION_NVX_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_CU_FUNCTION_NVX_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_ACCELERATION_STRUCTURE_KHR_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_ACCELERATION_STRUCTURE_KHR_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_ACCELERATION_STRUCTURE_NV_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_ACCELERATION_STRUCTURE_NV_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_CUDA_MODULE_NV_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_CUDA_MODULE_NV_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_CUDA_FUNCTION_NV_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_CUDA_FUNCTION_NV_EXT";
            break;
        case VK_DEBUG_REPORT_OBJECT_TYPE_BUFFER_COLLECTION_FUCHSIA_EXT:
            jdata = "VK_DEBUG_REPORT_OBJECT_TYPE_BUFFER_COLLECTION_FUCHSIA_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugUtilsMessageSeverityFlagBitsEXT& value)
{
    switch (value) {
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
            jdata = "VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT";
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
            jdata = "VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT";
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
            jdata = "VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT";
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
            jdata = "VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDebugUtilsMessageTypeFlagBitsEXT& value)
{
    switch (value) {
        case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
            jdata = "VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT";
            break;
        case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
            jdata = "VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT";
            break;
        case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
            jdata = "VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT";
            break;
        case VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT:
            jdata = "VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDefaultVertexAttributeValueKHR& value)
{
    switch (value) {
        case VK_DEFAULT_VERTEX_ATTRIBUTE_VALUE_ZERO_ZERO_ZERO_ZERO_KHR:
            jdata = "VK_DEFAULT_VERTEX_ATTRIBUTE_VALUE_ZERO_ZERO_ZERO_ZERO_KHR";
            break;
        case VK_DEFAULT_VERTEX_ATTRIBUTE_VALUE_ZERO_ZERO_ZERO_ONE_KHR:
            jdata = "VK_DEFAULT_VERTEX_ATTRIBUTE_VALUE_ZERO_ZERO_ZERO_ONE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDependencyFlagBits& value)
{
    switch (value) {
        case VK_DEPENDENCY_BY_REGION_BIT:
            jdata = "VK_DEPENDENCY_BY_REGION_BIT";
            break;
        case VK_DEPENDENCY_DEVICE_GROUP_BIT:
            jdata = "VK_DEPENDENCY_DEVICE_GROUP_BIT";
            break;
        case VK_DEPENDENCY_VIEW_LOCAL_BIT:
            jdata = "VK_DEPENDENCY_VIEW_LOCAL_BIT";
            break;
        case VK_DEPENDENCY_FEEDBACK_LOOP_BIT_EXT:
            jdata = "VK_DEPENDENCY_FEEDBACK_LOOP_BIT_EXT";
            break;
        case VK_DEPENDENCY_QUEUE_FAMILY_OWNERSHIP_TRANSFER_USE_ALL_STAGES_BIT_KHR:
            jdata = "VK_DEPENDENCY_QUEUE_FAMILY_OWNERSHIP_TRANSFER_USE_ALL_STAGES_BIT_KHR";
            break;
        case VK_DEPENDENCY_ASYMMETRIC_EVENT_BIT_KHR:
            jdata = "VK_DEPENDENCY_ASYMMETRIC_EVENT_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDepthBiasRepresentationEXT& value)
{
    switch (value) {
        case VK_DEPTH_BIAS_REPRESENTATION_LEAST_REPRESENTABLE_VALUE_FORMAT_EXT:
            jdata = "VK_DEPTH_BIAS_REPRESENTATION_LEAST_REPRESENTABLE_VALUE_FORMAT_EXT";
            break;
        case VK_DEPTH_BIAS_REPRESENTATION_LEAST_REPRESENTABLE_VALUE_FORCE_UNORM_EXT:
            jdata = "VK_DEPTH_BIAS_REPRESENTATION_LEAST_REPRESENTABLE_VALUE_FORCE_UNORM_EXT";
            break;
        case VK_DEPTH_BIAS_REPRESENTATION_FLOAT_EXT:
            jdata = "VK_DEPTH_BIAS_REPRESENTATION_FLOAT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDepthClampModeEXT& value)
{
    switch (value) {
        case VK_DEPTH_CLAMP_MODE_VIEWPORT_RANGE_EXT:
            jdata = "VK_DEPTH_CLAMP_MODE_VIEWPORT_RANGE_EXT";
            break;
        case VK_DEPTH_CLAMP_MODE_USER_DEFINED_RANGE_EXT:
            jdata = "VK_DEPTH_CLAMP_MODE_USER_DEFINED_RANGE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorBindingFlagBits& value)
{
    switch (value) {
        case VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT:
            jdata = "VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT";
            break;
        case VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT:
            jdata = "VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT";
            break;
        case VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT:
            jdata = "VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT";
            break;
        case VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT:
            jdata = "VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorMappingSourceEXT& value)
{
    switch (value) {
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_CONSTANT_OFFSET_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_CONSTANT_OFFSET_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_PUSH_INDEX_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_PUSH_INDEX_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_INDIRECT_INDEX_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_INDIRECT_INDEX_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_INDIRECT_INDEX_ARRAY_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_INDIRECT_INDEX_ARRAY_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_RESOURCE_HEAP_DATA_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_RESOURCE_HEAP_DATA_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_DATA_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_DATA_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_ADDRESS_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_ADDRESS_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_INDIRECT_ADDRESS_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_INDIRECT_ADDRESS_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_SHADER_RECORD_INDEX_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_SHADER_RECORD_INDEX_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_SHADER_RECORD_DATA_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_SHADER_RECORD_DATA_EXT";
            break;
        case VK_DESCRIPTOR_MAPPING_SOURCE_SHADER_RECORD_ADDRESS_EXT:
            jdata = "VK_DESCRIPTOR_MAPPING_SOURCE_SHADER_RECORD_ADDRESS_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorPoolCreateFlagBits& value)
{
    switch (value) {
        case VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT:
            jdata = "VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT";
            break;
        case VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT:
            jdata = "VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT";
            break;
        case VK_DESCRIPTOR_POOL_CREATE_HOST_ONLY_BIT_EXT:
            jdata = "VK_DESCRIPTOR_POOL_CREATE_HOST_ONLY_BIT_EXT";
            break;
        case VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_SETS_BIT_NV:
            jdata = "VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_SETS_BIT_NV";
            break;
        case VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_POOLS_BIT_NV:
            jdata = "VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_POOLS_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorSetLayoutCreateFlagBits& value)
{
    switch (value) {
        case VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT:
            jdata = "VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT";
            break;
        case VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT:
            jdata = "VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT";
            break;
        case VK_DESCRIPTOR_SET_LAYOUT_CREATE_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_DESCRIPTOR_SET_LAYOUT_CREATE_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_DESCRIPTOR_SET_LAYOUT_CREATE_EMBEDDED_IMMUTABLE_SAMPLERS_BIT_EXT:
            jdata = "VK_DESCRIPTOR_SET_LAYOUT_CREATE_EMBEDDED_IMMUTABLE_SAMPLERS_BIT_EXT";
            break;
        case VK_DESCRIPTOR_SET_LAYOUT_CREATE_INDIRECT_BINDABLE_BIT_NV:
            jdata = "VK_DESCRIPTOR_SET_LAYOUT_CREATE_INDIRECT_BINDABLE_BIT_NV";
            break;
        case VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_EXT:
            jdata = "VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_EXT";
            break;
        case VK_DESCRIPTOR_SET_LAYOUT_CREATE_PER_STAGE_BIT_NV:
            jdata = "VK_DESCRIPTOR_SET_LAYOUT_CREATE_PER_STAGE_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorType& value)
{
    switch (value) {
        case VK_DESCRIPTOR_TYPE_SAMPLER:
            jdata = "VK_DESCRIPTOR_TYPE_SAMPLER";
            break;
        case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
            jdata = "VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER";
            break;
        case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
            jdata = "VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE";
            break;
        case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
            jdata = "VK_DESCRIPTOR_TYPE_STORAGE_IMAGE";
            break;
        case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
            jdata = "VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER";
            break;
        case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
            jdata = "VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER";
            break;
        case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
            jdata = "VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER";
            break;
        case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
            jdata = "VK_DESCRIPTOR_TYPE_STORAGE_BUFFER";
            break;
        case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
            jdata = "VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC";
            break;
        case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
            jdata = "VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC";
            break;
        case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
            jdata = "VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT";
            break;
        case VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK:
            jdata = "VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK";
            break;
        case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
            jdata = "VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR";
            break;
        case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_NV:
            jdata = "VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_NV";
            break;
        case VK_DESCRIPTOR_TYPE_SAMPLE_WEIGHT_IMAGE_QCOM:
            jdata = "VK_DESCRIPTOR_TYPE_SAMPLE_WEIGHT_IMAGE_QCOM";
            break;
        case VK_DESCRIPTOR_TYPE_BLOCK_MATCH_IMAGE_QCOM:
            jdata = "VK_DESCRIPTOR_TYPE_BLOCK_MATCH_IMAGE_QCOM";
            break;
        case VK_DESCRIPTOR_TYPE_TENSOR_ARM:
            jdata = "VK_DESCRIPTOR_TYPE_TENSOR_ARM";
            break;
        case VK_DESCRIPTOR_TYPE_MUTABLE_EXT:
            jdata = "VK_DESCRIPTOR_TYPE_MUTABLE_EXT";
            break;
        case VK_DESCRIPTOR_TYPE_PARTITIONED_ACCELERATION_STRUCTURE_NV:
            jdata = "VK_DESCRIPTOR_TYPE_PARTITIONED_ACCELERATION_STRUCTURE_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDescriptorUpdateTemplateType& value)
{
    switch (value) {
        case VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_DESCRIPTOR_SET:
            jdata = "VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_DESCRIPTOR_SET";
            break;
        case VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_PUSH_DESCRIPTORS:
            jdata = "VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_PUSH_DESCRIPTORS";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceAddressBindingFlagBitsEXT& value)
{
    switch (value) {
        case VK_DEVICE_ADDRESS_BINDING_INTERNAL_OBJECT_BIT_EXT:
            jdata = "VK_DEVICE_ADDRESS_BINDING_INTERNAL_OBJECT_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceAddressBindingTypeEXT& value)
{
    switch (value) {
        case VK_DEVICE_ADDRESS_BINDING_TYPE_BIND_EXT:
            jdata = "VK_DEVICE_ADDRESS_BINDING_TYPE_BIND_EXT";
            break;
        case VK_DEVICE_ADDRESS_BINDING_TYPE_UNBIND_EXT:
            jdata = "VK_DEVICE_ADDRESS_BINDING_TYPE_UNBIND_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceDiagnosticsConfigFlagBitsNV& value)
{
    switch (value) {
        case VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_SHADER_DEBUG_INFO_BIT_NV:
            jdata = "VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_SHADER_DEBUG_INFO_BIT_NV";
            break;
        case VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_RESOURCE_TRACKING_BIT_NV:
            jdata = "VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_RESOURCE_TRACKING_BIT_NV";
            break;
        case VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_AUTOMATIC_CHECKPOINTS_BIT_NV:
            jdata = "VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_AUTOMATIC_CHECKPOINTS_BIT_NV";
            break;
        case VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_SHADER_ERROR_REPORTING_BIT_NV:
            jdata = "VK_DEVICE_DIAGNOSTICS_CONFIG_ENABLE_SHADER_ERROR_REPORTING_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceEventTypeEXT& value)
{
    switch (value) {
        case VK_DEVICE_EVENT_TYPE_DISPLAY_HOTPLUG_EXT:
            jdata = "VK_DEVICE_EVENT_TYPE_DISPLAY_HOTPLUG_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceFaultAddressTypeKHR& value)
{
    switch (value) {
        case VK_DEVICE_FAULT_ADDRESS_TYPE_NONE_KHR:
            jdata = "VK_DEVICE_FAULT_ADDRESS_TYPE_NONE_KHR";
            break;
        case VK_DEVICE_FAULT_ADDRESS_TYPE_READ_INVALID_KHR:
            jdata = "VK_DEVICE_FAULT_ADDRESS_TYPE_READ_INVALID_KHR";
            break;
        case VK_DEVICE_FAULT_ADDRESS_TYPE_WRITE_INVALID_KHR:
            jdata = "VK_DEVICE_FAULT_ADDRESS_TYPE_WRITE_INVALID_KHR";
            break;
        case VK_DEVICE_FAULT_ADDRESS_TYPE_EXECUTE_INVALID_KHR:
            jdata = "VK_DEVICE_FAULT_ADDRESS_TYPE_EXECUTE_INVALID_KHR";
            break;
        case VK_DEVICE_FAULT_ADDRESS_TYPE_INSTRUCTION_POINTER_UNKNOWN_KHR:
            jdata = "VK_DEVICE_FAULT_ADDRESS_TYPE_INSTRUCTION_POINTER_UNKNOWN_KHR";
            break;
        case VK_DEVICE_FAULT_ADDRESS_TYPE_INSTRUCTION_POINTER_INVALID_KHR:
            jdata = "VK_DEVICE_FAULT_ADDRESS_TYPE_INSTRUCTION_POINTER_INVALID_KHR";
            break;
        case VK_DEVICE_FAULT_ADDRESS_TYPE_INSTRUCTION_POINTER_FAULT_KHR:
            jdata = "VK_DEVICE_FAULT_ADDRESS_TYPE_INSTRUCTION_POINTER_FAULT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceFaultFlagBitsKHR& value)
{
    switch (value) {
        case VK_DEVICE_FAULT_FLAG_DEVICE_LOST_KHR:
            jdata = "VK_DEVICE_FAULT_FLAG_DEVICE_LOST_KHR";
            break;
        case VK_DEVICE_FAULT_FLAG_MEMORY_ADDRESS_KHR:
            jdata = "VK_DEVICE_FAULT_FLAG_MEMORY_ADDRESS_KHR";
            break;
        case VK_DEVICE_FAULT_FLAG_INSTRUCTION_ADDRESS_KHR:
            jdata = "VK_DEVICE_FAULT_FLAG_INSTRUCTION_ADDRESS_KHR";
            break;
        case VK_DEVICE_FAULT_FLAG_VENDOR_KHR:
            jdata = "VK_DEVICE_FAULT_FLAG_VENDOR_KHR";
            break;
        case VK_DEVICE_FAULT_FLAG_WATCHDOG_TIMEOUT_KHR:
            jdata = "VK_DEVICE_FAULT_FLAG_WATCHDOG_TIMEOUT_KHR";
            break;
        case VK_DEVICE_FAULT_FLAG_OVERFLOW_KHR:
            jdata = "VK_DEVICE_FAULT_FLAG_OVERFLOW_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceFaultVendorBinaryHeaderVersionKHR& value)
{
    switch (value) {
        case VK_DEVICE_FAULT_VENDOR_BINARY_HEADER_VERSION_ONE_KHR:
            jdata = "VK_DEVICE_FAULT_VENDOR_BINARY_HEADER_VERSION_ONE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceGroupPresentModeFlagBitsKHR& value)
{
    switch (value) {
        case VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_BIT_KHR:
            jdata = "VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_BIT_KHR";
            break;
        case VK_DEVICE_GROUP_PRESENT_MODE_REMOTE_BIT_KHR:
            jdata = "VK_DEVICE_GROUP_PRESENT_MODE_REMOTE_BIT_KHR";
            break;
        case VK_DEVICE_GROUP_PRESENT_MODE_SUM_BIT_KHR:
            jdata = "VK_DEVICE_GROUP_PRESENT_MODE_SUM_BIT_KHR";
            break;
        case VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_MULTI_DEVICE_BIT_KHR:
            jdata = "VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_MULTI_DEVICE_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceMemoryReportEventTypeEXT& value)
{
    switch (value) {
        case VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT:
            jdata = "VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT";
            break;
        case VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT:
            jdata = "VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT";
            break;
        case VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_IMPORT_EXT:
            jdata = "VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_IMPORT_EXT";
            break;
        case VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_UNIMPORT_EXT:
            jdata = "VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_UNIMPORT_EXT";
            break;
        case VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATION_FAILED_EXT:
            jdata = "VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATION_FAILED_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDeviceQueueCreateFlagBits& value)
{
    switch (value) {
        case VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT:
            jdata = "VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT";
            break;
        case VK_DEVICE_QUEUE_CREATE_INTERNALLY_SYNCHRONIZED_BIT_KHR:
            jdata = "VK_DEVICE_QUEUE_CREATE_INTERNALLY_SYNCHRONIZED_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDirectDriverLoadingModeLUNARG& value)
{
    switch (value) {
        case VK_DIRECT_DRIVER_LOADING_MODE_EXCLUSIVE_LUNARG:
            jdata = "VK_DIRECT_DRIVER_LOADING_MODE_EXCLUSIVE_LUNARG";
            break;
        case VK_DIRECT_DRIVER_LOADING_MODE_INCLUSIVE_LUNARG:
            jdata = "VK_DIRECT_DRIVER_LOADING_MODE_INCLUSIVE_LUNARG";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDiscardRectangleModeEXT& value)
{
    switch (value) {
        case VK_DISCARD_RECTANGLE_MODE_INCLUSIVE_EXT:
            jdata = "VK_DISCARD_RECTANGLE_MODE_INCLUSIVE_EXT";
            break;
        case VK_DISCARD_RECTANGLE_MODE_EXCLUSIVE_EXT:
            jdata = "VK_DISCARD_RECTANGLE_MODE_EXCLUSIVE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDisplacementMicromapFormatNV& value)
{
    switch (value) {
        case VK_DISPLACEMENT_MICROMAP_FORMAT_64_TRIANGLES_64_BYTES_NV:
            jdata = "VK_DISPLACEMENT_MICROMAP_FORMAT_64_TRIANGLES_64_BYTES_NV";
            break;
        case VK_DISPLACEMENT_MICROMAP_FORMAT_256_TRIANGLES_128_BYTES_NV:
            jdata = "VK_DISPLACEMENT_MICROMAP_FORMAT_256_TRIANGLES_128_BYTES_NV";
            break;
        case VK_DISPLACEMENT_MICROMAP_FORMAT_1024_TRIANGLES_128_BYTES_NV:
            jdata = "VK_DISPLACEMENT_MICROMAP_FORMAT_1024_TRIANGLES_128_BYTES_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDisplayEventTypeEXT& value)
{
    switch (value) {
        case VK_DISPLAY_EVENT_TYPE_FIRST_PIXEL_OUT_EXT:
            jdata = "VK_DISPLAY_EVENT_TYPE_FIRST_PIXEL_OUT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDisplayPlaneAlphaFlagBitsKHR& value)
{
    switch (value) {
        case VK_DISPLAY_PLANE_ALPHA_OPAQUE_BIT_KHR:
            jdata = "VK_DISPLAY_PLANE_ALPHA_OPAQUE_BIT_KHR";
            break;
        case VK_DISPLAY_PLANE_ALPHA_GLOBAL_BIT_KHR:
            jdata = "VK_DISPLAY_PLANE_ALPHA_GLOBAL_BIT_KHR";
            break;
        case VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_BIT_KHR:
            jdata = "VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_BIT_KHR";
            break;
        case VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_PREMULTIPLIED_BIT_KHR:
            jdata = "VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_PREMULTIPLIED_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDisplayPowerStateEXT& value)
{
    switch (value) {
        case VK_DISPLAY_POWER_STATE_OFF_EXT:
            jdata = "VK_DISPLAY_POWER_STATE_OFF_EXT";
            break;
        case VK_DISPLAY_POWER_STATE_SUSPEND_EXT:
            jdata = "VK_DISPLAY_POWER_STATE_SUSPEND_EXT";
            break;
        case VK_DISPLAY_POWER_STATE_ON_EXT:
            jdata = "VK_DISPLAY_POWER_STATE_ON_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDisplaySurfaceStereoTypeNV& value)
{
    switch (value) {
        case VK_DISPLAY_SURFACE_STEREO_TYPE_NONE_NV:
            jdata = "VK_DISPLAY_SURFACE_STEREO_TYPE_NONE_NV";
            break;
        case VK_DISPLAY_SURFACE_STEREO_TYPE_ONBOARD_DIN_NV:
            jdata = "VK_DISPLAY_SURFACE_STEREO_TYPE_ONBOARD_DIN_NV";
            break;
        case VK_DISPLAY_SURFACE_STEREO_TYPE_HDMI_3D_NV:
            jdata = "VK_DISPLAY_SURFACE_STEREO_TYPE_HDMI_3D_NV";
            break;
        case VK_DISPLAY_SURFACE_STEREO_TYPE_INBAND_DISPLAYPORT_NV:
            jdata = "VK_DISPLAY_SURFACE_STEREO_TYPE_INBAND_DISPLAYPORT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDriverId& value)
{
    switch (value) {
        case VK_DRIVER_ID_AMD_PROPRIETARY:
            jdata = "VK_DRIVER_ID_AMD_PROPRIETARY";
            break;
        case VK_DRIVER_ID_AMD_OPEN_SOURCE:
            jdata = "VK_DRIVER_ID_AMD_OPEN_SOURCE";
            break;
        case VK_DRIVER_ID_MESA_RADV:
            jdata = "VK_DRIVER_ID_MESA_RADV";
            break;
        case VK_DRIVER_ID_NVIDIA_PROPRIETARY:
            jdata = "VK_DRIVER_ID_NVIDIA_PROPRIETARY";
            break;
        case VK_DRIVER_ID_INTEL_PROPRIETARY_WINDOWS:
            jdata = "VK_DRIVER_ID_INTEL_PROPRIETARY_WINDOWS";
            break;
        case VK_DRIVER_ID_INTEL_OPEN_SOURCE_MESA:
            jdata = "VK_DRIVER_ID_INTEL_OPEN_SOURCE_MESA";
            break;
        case VK_DRIVER_ID_IMAGINATION_PROPRIETARY:
            jdata = "VK_DRIVER_ID_IMAGINATION_PROPRIETARY";
            break;
        case VK_DRIVER_ID_QUALCOMM_PROPRIETARY:
            jdata = "VK_DRIVER_ID_QUALCOMM_PROPRIETARY";
            break;
        case VK_DRIVER_ID_ARM_PROPRIETARY:
            jdata = "VK_DRIVER_ID_ARM_PROPRIETARY";
            break;
        case VK_DRIVER_ID_GOOGLE_SWIFTSHADER:
            jdata = "VK_DRIVER_ID_GOOGLE_SWIFTSHADER";
            break;
        case VK_DRIVER_ID_GGP_PROPRIETARY:
            jdata = "VK_DRIVER_ID_GGP_PROPRIETARY";
            break;
        case VK_DRIVER_ID_BROADCOM_PROPRIETARY:
            jdata = "VK_DRIVER_ID_BROADCOM_PROPRIETARY";
            break;
        case VK_DRIVER_ID_MESA_LLVMPIPE:
            jdata = "VK_DRIVER_ID_MESA_LLVMPIPE";
            break;
        case VK_DRIVER_ID_MOLTENVK:
            jdata = "VK_DRIVER_ID_MOLTENVK";
            break;
        case VK_DRIVER_ID_COREAVI_PROPRIETARY:
            jdata = "VK_DRIVER_ID_COREAVI_PROPRIETARY";
            break;
        case VK_DRIVER_ID_JUICE_PROPRIETARY:
            jdata = "VK_DRIVER_ID_JUICE_PROPRIETARY";
            break;
        case VK_DRIVER_ID_VERISILICON_PROPRIETARY:
            jdata = "VK_DRIVER_ID_VERISILICON_PROPRIETARY";
            break;
        case VK_DRIVER_ID_MESA_TURNIP:
            jdata = "VK_DRIVER_ID_MESA_TURNIP";
            break;
        case VK_DRIVER_ID_MESA_V3DV:
            jdata = "VK_DRIVER_ID_MESA_V3DV";
            break;
        case VK_DRIVER_ID_MESA_PANVK:
            jdata = "VK_DRIVER_ID_MESA_PANVK";
            break;
        case VK_DRIVER_ID_SAMSUNG_PROPRIETARY:
            jdata = "VK_DRIVER_ID_SAMSUNG_PROPRIETARY";
            break;
        case VK_DRIVER_ID_MESA_VENUS:
            jdata = "VK_DRIVER_ID_MESA_VENUS";
            break;
        case VK_DRIVER_ID_MESA_DOZEN:
            jdata = "VK_DRIVER_ID_MESA_DOZEN";
            break;
        case VK_DRIVER_ID_MESA_NVK:
            jdata = "VK_DRIVER_ID_MESA_NVK";
            break;
        case VK_DRIVER_ID_IMAGINATION_OPEN_SOURCE_MESA:
            jdata = "VK_DRIVER_ID_IMAGINATION_OPEN_SOURCE_MESA";
            break;
        case VK_DRIVER_ID_MESA_HONEYKRISP:
            jdata = "VK_DRIVER_ID_MESA_HONEYKRISP";
            break;
        case VK_DRIVER_ID_VULKAN_SC_EMULATION_ON_VULKAN:
            jdata = "VK_DRIVER_ID_VULKAN_SC_EMULATION_ON_VULKAN";
            break;
        case VK_DRIVER_ID_MESA_KOSMICKRISP:
            jdata = "VK_DRIVER_ID_MESA_KOSMICKRISP";
            break;
        case VK_DRIVER_ID_MESA_GFXSTREAM:
            jdata = "VK_DRIVER_ID_MESA_GFXSTREAM";
            break;
        case VK_DRIVER_ID_APE_SOFT:
            jdata = "VK_DRIVER_ID_APE_SOFT";
            break;
        case VK_DRIVER_ID_RESERVED_31:
            jdata = "VK_DRIVER_ID_RESERVED_31";
            break;
        case VK_DRIVER_ID_APEX:
            jdata = "VK_DRIVER_ID_APEX";
            break;
        case VK_DRIVER_ID_NIKKI:
            jdata = "VK_DRIVER_ID_NIKKI";
            break;
        case VK_DRIVER_ID_MOMOTEN:
            jdata = "VK_DRIVER_ID_MOMOTEN";
            break;
        case VK_DRIVER_ID_AURORA_BOREALIS:
            jdata = "VK_DRIVER_ID_AURORA_BOREALIS";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkDynamicState& value)
{
    switch (value) {
        case VK_DYNAMIC_STATE_VIEWPORT:
            jdata = "VK_DYNAMIC_STATE_VIEWPORT";
            break;
        case VK_DYNAMIC_STATE_SCISSOR:
            jdata = "VK_DYNAMIC_STATE_SCISSOR";
            break;
        case VK_DYNAMIC_STATE_LINE_WIDTH:
            jdata = "VK_DYNAMIC_STATE_LINE_WIDTH";
            break;
        case VK_DYNAMIC_STATE_DEPTH_BIAS:
            jdata = "VK_DYNAMIC_STATE_DEPTH_BIAS";
            break;
        case VK_DYNAMIC_STATE_BLEND_CONSTANTS:
            jdata = "VK_DYNAMIC_STATE_BLEND_CONSTANTS";
            break;
        case VK_DYNAMIC_STATE_DEPTH_BOUNDS:
            jdata = "VK_DYNAMIC_STATE_DEPTH_BOUNDS";
            break;
        case VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK:
            jdata = "VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK";
            break;
        case VK_DYNAMIC_STATE_STENCIL_WRITE_MASK:
            jdata = "VK_DYNAMIC_STATE_STENCIL_WRITE_MASK";
            break;
        case VK_DYNAMIC_STATE_STENCIL_REFERENCE:
            jdata = "VK_DYNAMIC_STATE_STENCIL_REFERENCE";
            break;
        case VK_DYNAMIC_STATE_CULL_MODE:
            jdata = "VK_DYNAMIC_STATE_CULL_MODE";
            break;
        case VK_DYNAMIC_STATE_FRONT_FACE:
            jdata = "VK_DYNAMIC_STATE_FRONT_FACE";
            break;
        case VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY:
            jdata = "VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY";
            break;
        case VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT:
            jdata = "VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT";
            break;
        case VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT:
            jdata = "VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT";
            break;
        case VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE:
            jdata = "VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE";
            break;
        case VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE:
            jdata = "VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE";
            break;
        case VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE:
            jdata = "VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE";
            break;
        case VK_DYNAMIC_STATE_DEPTH_COMPARE_OP:
            jdata = "VK_DYNAMIC_STATE_DEPTH_COMPARE_OP";
            break;
        case VK_DYNAMIC_STATE_DEPTH_BOUNDS_TEST_ENABLE:
            jdata = "VK_DYNAMIC_STATE_DEPTH_BOUNDS_TEST_ENABLE";
            break;
        case VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE:
            jdata = "VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE";
            break;
        case VK_DYNAMIC_STATE_STENCIL_OP:
            jdata = "VK_DYNAMIC_STATE_STENCIL_OP";
            break;
        case VK_DYNAMIC_STATE_RASTERIZER_DISCARD_ENABLE:
            jdata = "VK_DYNAMIC_STATE_RASTERIZER_DISCARD_ENABLE";
            break;
        case VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE:
            jdata = "VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE";
            break;
        case VK_DYNAMIC_STATE_PRIMITIVE_RESTART_ENABLE:
            jdata = "VK_DYNAMIC_STATE_PRIMITIVE_RESTART_ENABLE";
            break;
        case VK_DYNAMIC_STATE_LINE_STIPPLE:
            jdata = "VK_DYNAMIC_STATE_LINE_STIPPLE";
            break;
        case VK_DYNAMIC_STATE_VIEWPORT_W_SCALING_NV:
            jdata = "VK_DYNAMIC_STATE_VIEWPORT_W_SCALING_NV";
            break;
        case VK_DYNAMIC_STATE_DISCARD_RECTANGLE_EXT:
            jdata = "VK_DYNAMIC_STATE_DISCARD_RECTANGLE_EXT";
            break;
        case VK_DYNAMIC_STATE_DISCARD_RECTANGLE_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_DISCARD_RECTANGLE_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_DISCARD_RECTANGLE_MODE_EXT:
            jdata = "VK_DYNAMIC_STATE_DISCARD_RECTANGLE_MODE_EXT";
            break;
        case VK_DYNAMIC_STATE_SAMPLE_LOCATIONS_EXT:
            jdata = "VK_DYNAMIC_STATE_SAMPLE_LOCATIONS_EXT";
            break;
        case VK_DYNAMIC_STATE_RAY_TRACING_PIPELINE_STACK_SIZE_KHR:
            jdata = "VK_DYNAMIC_STATE_RAY_TRACING_PIPELINE_STACK_SIZE_KHR";
            break;
        case VK_DYNAMIC_STATE_VIEWPORT_SHADING_RATE_PALETTE_NV:
            jdata = "VK_DYNAMIC_STATE_VIEWPORT_SHADING_RATE_PALETTE_NV";
            break;
        case VK_DYNAMIC_STATE_VIEWPORT_COARSE_SAMPLE_ORDER_NV:
            jdata = "VK_DYNAMIC_STATE_VIEWPORT_COARSE_SAMPLE_ORDER_NV";
            break;
        case VK_DYNAMIC_STATE_EXCLUSIVE_SCISSOR_ENABLE_NV:
            jdata = "VK_DYNAMIC_STATE_EXCLUSIVE_SCISSOR_ENABLE_NV";
            break;
        case VK_DYNAMIC_STATE_EXCLUSIVE_SCISSOR_NV:
            jdata = "VK_DYNAMIC_STATE_EXCLUSIVE_SCISSOR_NV";
            break;
        case VK_DYNAMIC_STATE_FRAGMENT_SHADING_RATE_KHR:
            jdata = "VK_DYNAMIC_STATE_FRAGMENT_SHADING_RATE_KHR";
            break;
        case VK_DYNAMIC_STATE_VERTEX_INPUT_EXT:
            jdata = "VK_DYNAMIC_STATE_VERTEX_INPUT_EXT";
            break;
        case VK_DYNAMIC_STATE_PATCH_CONTROL_POINTS_EXT:
            jdata = "VK_DYNAMIC_STATE_PATCH_CONTROL_POINTS_EXT";
            break;
        case VK_DYNAMIC_STATE_LOGIC_OP_EXT:
            jdata = "VK_DYNAMIC_STATE_LOGIC_OP_EXT";
            break;
        case VK_DYNAMIC_STATE_COLOR_WRITE_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_COLOR_WRITE_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_DEPTH_CLAMP_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_DEPTH_CLAMP_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_POLYGON_MODE_EXT:
            jdata = "VK_DYNAMIC_STATE_POLYGON_MODE_EXT";
            break;
        case VK_DYNAMIC_STATE_RASTERIZATION_SAMPLES_EXT:
            jdata = "VK_DYNAMIC_STATE_RASTERIZATION_SAMPLES_EXT";
            break;
        case VK_DYNAMIC_STATE_SAMPLE_MASK_EXT:
            jdata = "VK_DYNAMIC_STATE_SAMPLE_MASK_EXT";
            break;
        case VK_DYNAMIC_STATE_ALPHA_TO_COVERAGE_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_ALPHA_TO_COVERAGE_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_ALPHA_TO_ONE_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_ALPHA_TO_ONE_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_LOGIC_OP_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_LOGIC_OP_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_COLOR_BLEND_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_COLOR_BLEND_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_COLOR_BLEND_EQUATION_EXT:
            jdata = "VK_DYNAMIC_STATE_COLOR_BLEND_EQUATION_EXT";
            break;
        case VK_DYNAMIC_STATE_COLOR_WRITE_MASK_EXT:
            jdata = "VK_DYNAMIC_STATE_COLOR_WRITE_MASK_EXT";
            break;
        case VK_DYNAMIC_STATE_TESSELLATION_DOMAIN_ORIGIN_EXT:
            jdata = "VK_DYNAMIC_STATE_TESSELLATION_DOMAIN_ORIGIN_EXT";
            break;
        case VK_DYNAMIC_STATE_RASTERIZATION_STREAM_EXT:
            jdata = "VK_DYNAMIC_STATE_RASTERIZATION_STREAM_EXT";
            break;
        case VK_DYNAMIC_STATE_CONSERVATIVE_RASTERIZATION_MODE_EXT:
            jdata = "VK_DYNAMIC_STATE_CONSERVATIVE_RASTERIZATION_MODE_EXT";
            break;
        case VK_DYNAMIC_STATE_EXTRA_PRIMITIVE_OVERESTIMATION_SIZE_EXT:
            jdata = "VK_DYNAMIC_STATE_EXTRA_PRIMITIVE_OVERESTIMATION_SIZE_EXT";
            break;
        case VK_DYNAMIC_STATE_DEPTH_CLIP_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_DEPTH_CLIP_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_SAMPLE_LOCATIONS_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_SAMPLE_LOCATIONS_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_COLOR_BLEND_ADVANCED_EXT:
            jdata = "VK_DYNAMIC_STATE_COLOR_BLEND_ADVANCED_EXT";
            break;
        case VK_DYNAMIC_STATE_PROVOKING_VERTEX_MODE_EXT:
            jdata = "VK_DYNAMIC_STATE_PROVOKING_VERTEX_MODE_EXT";
            break;
        case VK_DYNAMIC_STATE_LINE_RASTERIZATION_MODE_EXT:
            jdata = "VK_DYNAMIC_STATE_LINE_RASTERIZATION_MODE_EXT";
            break;
        case VK_DYNAMIC_STATE_LINE_STIPPLE_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_LINE_STIPPLE_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_DEPTH_CLIP_NEGATIVE_ONE_TO_ONE_EXT:
            jdata = "VK_DYNAMIC_STATE_DEPTH_CLIP_NEGATIVE_ONE_TO_ONE_EXT";
            break;
        case VK_DYNAMIC_STATE_VIEWPORT_W_SCALING_ENABLE_NV:
            jdata = "VK_DYNAMIC_STATE_VIEWPORT_W_SCALING_ENABLE_NV";
            break;
        case VK_DYNAMIC_STATE_VIEWPORT_SWIZZLE_NV:
            jdata = "VK_DYNAMIC_STATE_VIEWPORT_SWIZZLE_NV";
            break;
        case VK_DYNAMIC_STATE_COVERAGE_TO_COLOR_ENABLE_NV:
            jdata = "VK_DYNAMIC_STATE_COVERAGE_TO_COLOR_ENABLE_NV";
            break;
        case VK_DYNAMIC_STATE_COVERAGE_TO_COLOR_LOCATION_NV:
            jdata = "VK_DYNAMIC_STATE_COVERAGE_TO_COLOR_LOCATION_NV";
            break;
        case VK_DYNAMIC_STATE_COVERAGE_MODULATION_MODE_NV:
            jdata = "VK_DYNAMIC_STATE_COVERAGE_MODULATION_MODE_NV";
            break;
        case VK_DYNAMIC_STATE_COVERAGE_MODULATION_TABLE_ENABLE_NV:
            jdata = "VK_DYNAMIC_STATE_COVERAGE_MODULATION_TABLE_ENABLE_NV";
            break;
        case VK_DYNAMIC_STATE_COVERAGE_MODULATION_TABLE_NV:
            jdata = "VK_DYNAMIC_STATE_COVERAGE_MODULATION_TABLE_NV";
            break;
        case VK_DYNAMIC_STATE_SHADING_RATE_IMAGE_ENABLE_NV:
            jdata = "VK_DYNAMIC_STATE_SHADING_RATE_IMAGE_ENABLE_NV";
            break;
        case VK_DYNAMIC_STATE_REPRESENTATIVE_FRAGMENT_TEST_ENABLE_NV:
            jdata = "VK_DYNAMIC_STATE_REPRESENTATIVE_FRAGMENT_TEST_ENABLE_NV";
            break;
        case VK_DYNAMIC_STATE_COVERAGE_REDUCTION_MODE_NV:
            jdata = "VK_DYNAMIC_STATE_COVERAGE_REDUCTION_MODE_NV";
            break;
        case VK_DYNAMIC_STATE_ATTACHMENT_FEEDBACK_LOOP_ENABLE_EXT:
            jdata = "VK_DYNAMIC_STATE_ATTACHMENT_FEEDBACK_LOOP_ENABLE_EXT";
            break;
        case VK_DYNAMIC_STATE_DEPTH_CLAMP_RANGE_EXT:
            jdata = "VK_DYNAMIC_STATE_DEPTH_CLAMP_RANGE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkEventCreateFlagBits& value)
{
    switch (value) {
        case VK_EVENT_CREATE_DEVICE_ONLY_BIT:
            jdata = "VK_EVENT_CREATE_DEVICE_ONLY_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalFenceFeatureFlagBits& value)
{
    switch (value) {
        case VK_EXTERNAL_FENCE_FEATURE_EXPORTABLE_BIT:
            jdata = "VK_EXTERNAL_FENCE_FEATURE_EXPORTABLE_BIT";
            break;
        case VK_EXTERNAL_FENCE_FEATURE_IMPORTABLE_BIT:
            jdata = "VK_EXTERNAL_FENCE_FEATURE_IMPORTABLE_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalFenceHandleTypeFlagBits& value)
{
    switch (value) {
        case VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_FD_BIT:
            jdata = "VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_FD_BIT";
            break;
        case VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_WIN32_BIT:
            jdata = "VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_WIN32_BIT";
            break;
        case VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT:
            jdata = "VK_EXTERNAL_FENCE_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT";
            break;
        case VK_EXTERNAL_FENCE_HANDLE_TYPE_SYNC_FD_BIT:
            jdata = "VK_EXTERNAL_FENCE_HANDLE_TYPE_SYNC_FD_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalMemoryFeatureFlagBits& value)
{
    switch (value) {
        case VK_EXTERNAL_MEMORY_FEATURE_DEDICATED_ONLY_BIT:
            jdata = "VK_EXTERNAL_MEMORY_FEATURE_DEDICATED_ONLY_BIT";
            break;
        case VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT:
            jdata = "VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT";
            break;
        case VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT:
            jdata = "VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalMemoryFeatureFlagBitsNV& value)
{
    switch (value) {
        case VK_EXTERNAL_MEMORY_FEATURE_DEDICATED_ONLY_BIT_NV:
            jdata = "VK_EXTERNAL_MEMORY_FEATURE_DEDICATED_ONLY_BIT_NV";
            break;
        case VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT_NV:
            jdata = "VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT_NV";
            break;
        case VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT_NV:
            jdata = "VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalMemoryHandleTypeFlagBits& value)
{
    switch (value) {
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_TEXTURE_BIT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_TEXTURE_BIT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_TEXTURE_KMT_BIT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_TEXTURE_KMT_BIT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D12_HEAP_BIT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D12_HEAP_BIT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D12_RESOURCE_BIT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D12_RESOURCE_BIT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_MAPPED_FOREIGN_MEMORY_BIT_EXT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_MAPPED_FOREIGN_MEMORY_BIT_EXT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_ZIRCON_VMO_BIT_FUCHSIA:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_ZIRCON_VMO_BIT_FUCHSIA";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_RDMA_ADDRESS_BIT_NV:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_RDMA_ADDRESS_BIT_NV";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OH_NATIVE_BUFFER_BIT_OHOS:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_OH_NATIVE_BUFFER_BIT_OHOS";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_SCREEN_BUFFER_BIT_QNX:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_SCREEN_BUFFER_BIT_QNX";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLBUFFER_BIT_EXT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLBUFFER_BIT_EXT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLTEXTURE_BIT_EXT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLTEXTURE_BIT_EXT";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLHEAP_BIT_EXT:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_MTLHEAP_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalMemoryHandleTypeFlagBitsNV& value)
{
    switch (value) {
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT_NV:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT_NV";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT_NV:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT_NV";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_IMAGE_BIT_NV:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_IMAGE_BIT_NV";
            break;
        case VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_IMAGE_KMT_BIT_NV:
            jdata = "VK_EXTERNAL_MEMORY_HANDLE_TYPE_D3D11_IMAGE_KMT_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalSemaphoreFeatureFlagBits& value)
{
    switch (value) {
        case VK_EXTERNAL_SEMAPHORE_FEATURE_EXPORTABLE_BIT:
            jdata = "VK_EXTERNAL_SEMAPHORE_FEATURE_EXPORTABLE_BIT";
            break;
        case VK_EXTERNAL_SEMAPHORE_FEATURE_IMPORTABLE_BIT:
            jdata = "VK_EXTERNAL_SEMAPHORE_FEATURE_IMPORTABLE_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkExternalSemaphoreHandleTypeFlagBits& value)
{
    switch (value) {
        case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_FD_BIT:
            jdata = "VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_FD_BIT";
            break;
        case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_WIN32_BIT:
            jdata = "VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_WIN32_BIT";
            break;
        case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT:
            jdata = "VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_OPAQUE_WIN32_KMT_BIT";
            break;
        case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_D3D12_FENCE_BIT:
            jdata = "VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_D3D12_FENCE_BIT";
            break;
        case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_SYNC_FD_BIT:
            jdata = "VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_SYNC_FD_BIT";
            break;
        case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_ZIRCON_EVENT_BIT_FUCHSIA:
            jdata = "VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_ZIRCON_EVENT_BIT_FUCHSIA";
            break;
        case VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_DRM_SYNCOBJ_BIT_EXT:
            jdata = "VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_DRM_SYNCOBJ_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFenceCreateFlagBits& value)
{
    switch (value) {
        case VK_FENCE_CREATE_SIGNALED_BIT:
            jdata = "VK_FENCE_CREATE_SIGNALED_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFenceImportFlagBits& value)
{
    switch (value) {
        case VK_FENCE_IMPORT_TEMPORARY_BIT:
            jdata = "VK_FENCE_IMPORT_TEMPORARY_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFilter& value)
{
    switch (value) {
        case VK_FILTER_NEAREST:
            jdata = "VK_FILTER_NEAREST";
            break;
        case VK_FILTER_LINEAR:
            jdata = "VK_FILTER_LINEAR";
            break;
        case VK_FILTER_CUBIC_EXT:
            jdata = "VK_FILTER_CUBIC_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFormat& value)
{
    switch (value) {
        case VK_FORMAT_UNDEFINED:
            jdata = "VK_FORMAT_UNDEFINED";
            break;
        case VK_FORMAT_R4G4_UNORM_PACK8:
            jdata = "VK_FORMAT_R4G4_UNORM_PACK8";
            break;
        case VK_FORMAT_R4G4B4A4_UNORM_PACK16:
            jdata = "VK_FORMAT_R4G4B4A4_UNORM_PACK16";
            break;
        case VK_FORMAT_B4G4R4A4_UNORM_PACK16:
            jdata = "VK_FORMAT_B4G4R4A4_UNORM_PACK16";
            break;
        case VK_FORMAT_R5G6B5_UNORM_PACK16:
            jdata = "VK_FORMAT_R5G6B5_UNORM_PACK16";
            break;
        case VK_FORMAT_B5G6R5_UNORM_PACK16:
            jdata = "VK_FORMAT_B5G6R5_UNORM_PACK16";
            break;
        case VK_FORMAT_R5G5B5A1_UNORM_PACK16:
            jdata = "VK_FORMAT_R5G5B5A1_UNORM_PACK16";
            break;
        case VK_FORMAT_B5G5R5A1_UNORM_PACK16:
            jdata = "VK_FORMAT_B5G5R5A1_UNORM_PACK16";
            break;
        case VK_FORMAT_A1R5G5B5_UNORM_PACK16:
            jdata = "VK_FORMAT_A1R5G5B5_UNORM_PACK16";
            break;
        case VK_FORMAT_R8_UNORM:
            jdata = "VK_FORMAT_R8_UNORM";
            break;
        case VK_FORMAT_R8_SNORM:
            jdata = "VK_FORMAT_R8_SNORM";
            break;
        case VK_FORMAT_R8_USCALED:
            jdata = "VK_FORMAT_R8_USCALED";
            break;
        case VK_FORMAT_R8_SSCALED:
            jdata = "VK_FORMAT_R8_SSCALED";
            break;
        case VK_FORMAT_R8_UINT:
            jdata = "VK_FORMAT_R8_UINT";
            break;
        case VK_FORMAT_R8_SINT:
            jdata = "VK_FORMAT_R8_SINT";
            break;
        case VK_FORMAT_R8_SRGB:
            jdata = "VK_FORMAT_R8_SRGB";
            break;
        case VK_FORMAT_R8G8_UNORM:
            jdata = "VK_FORMAT_R8G8_UNORM";
            break;
        case VK_FORMAT_R8G8_SNORM:
            jdata = "VK_FORMAT_R8G8_SNORM";
            break;
        case VK_FORMAT_R8G8_USCALED:
            jdata = "VK_FORMAT_R8G8_USCALED";
            break;
        case VK_FORMAT_R8G8_SSCALED:
            jdata = "VK_FORMAT_R8G8_SSCALED";
            break;
        case VK_FORMAT_R8G8_UINT:
            jdata = "VK_FORMAT_R8G8_UINT";
            break;
        case VK_FORMAT_R8G8_SINT:
            jdata = "VK_FORMAT_R8G8_SINT";
            break;
        case VK_FORMAT_R8G8_SRGB:
            jdata = "VK_FORMAT_R8G8_SRGB";
            break;
        case VK_FORMAT_R8G8B8_UNORM:
            jdata = "VK_FORMAT_R8G8B8_UNORM";
            break;
        case VK_FORMAT_R8G8B8_SNORM:
            jdata = "VK_FORMAT_R8G8B8_SNORM";
            break;
        case VK_FORMAT_R8G8B8_USCALED:
            jdata = "VK_FORMAT_R8G8B8_USCALED";
            break;
        case VK_FORMAT_R8G8B8_SSCALED:
            jdata = "VK_FORMAT_R8G8B8_SSCALED";
            break;
        case VK_FORMAT_R8G8B8_UINT:
            jdata = "VK_FORMAT_R8G8B8_UINT";
            break;
        case VK_FORMAT_R8G8B8_SINT:
            jdata = "VK_FORMAT_R8G8B8_SINT";
            break;
        case VK_FORMAT_R8G8B8_SRGB:
            jdata = "VK_FORMAT_R8G8B8_SRGB";
            break;
        case VK_FORMAT_B8G8R8_UNORM:
            jdata = "VK_FORMAT_B8G8R8_UNORM";
            break;
        case VK_FORMAT_B8G8R8_SNORM:
            jdata = "VK_FORMAT_B8G8R8_SNORM";
            break;
        case VK_FORMAT_B8G8R8_USCALED:
            jdata = "VK_FORMAT_B8G8R8_USCALED";
            break;
        case VK_FORMAT_B8G8R8_SSCALED:
            jdata = "VK_FORMAT_B8G8R8_SSCALED";
            break;
        case VK_FORMAT_B8G8R8_UINT:
            jdata = "VK_FORMAT_B8G8R8_UINT";
            break;
        case VK_FORMAT_B8G8R8_SINT:
            jdata = "VK_FORMAT_B8G8R8_SINT";
            break;
        case VK_FORMAT_B8G8R8_SRGB:
            jdata = "VK_FORMAT_B8G8R8_SRGB";
            break;
        case VK_FORMAT_R8G8B8A8_UNORM:
            jdata = "VK_FORMAT_R8G8B8A8_UNORM";
            break;
        case VK_FORMAT_R8G8B8A8_SNORM:
            jdata = "VK_FORMAT_R8G8B8A8_SNORM";
            break;
        case VK_FORMAT_R8G8B8A8_USCALED:
            jdata = "VK_FORMAT_R8G8B8A8_USCALED";
            break;
        case VK_FORMAT_R8G8B8A8_SSCALED:
            jdata = "VK_FORMAT_R8G8B8A8_SSCALED";
            break;
        case VK_FORMAT_R8G8B8A8_UINT:
            jdata = "VK_FORMAT_R8G8B8A8_UINT";
            break;
        case VK_FORMAT_R8G8B8A8_SINT:
            jdata = "VK_FORMAT_R8G8B8A8_SINT";
            break;
        case VK_FORMAT_R8G8B8A8_SRGB:
            jdata = "VK_FORMAT_R8G8B8A8_SRGB";
            break;
        case VK_FORMAT_B8G8R8A8_UNORM:
            jdata = "VK_FORMAT_B8G8R8A8_UNORM";
            break;
        case VK_FORMAT_B8G8R8A8_SNORM:
            jdata = "VK_FORMAT_B8G8R8A8_SNORM";
            break;
        case VK_FORMAT_B8G8R8A8_USCALED:
            jdata = "VK_FORMAT_B8G8R8A8_USCALED";
            break;
        case VK_FORMAT_B8G8R8A8_SSCALED:
            jdata = "VK_FORMAT_B8G8R8A8_SSCALED";
            break;
        case VK_FORMAT_B8G8R8A8_UINT:
            jdata = "VK_FORMAT_B8G8R8A8_UINT";
            break;
        case VK_FORMAT_B8G8R8A8_SINT:
            jdata = "VK_FORMAT_B8G8R8A8_SINT";
            break;
        case VK_FORMAT_B8G8R8A8_SRGB:
            jdata = "VK_FORMAT_B8G8R8A8_SRGB";
            break;
        case VK_FORMAT_A8B8G8R8_UNORM_PACK32:
            jdata = "VK_FORMAT_A8B8G8R8_UNORM_PACK32";
            break;
        case VK_FORMAT_A8B8G8R8_SNORM_PACK32:
            jdata = "VK_FORMAT_A8B8G8R8_SNORM_PACK32";
            break;
        case VK_FORMAT_A8B8G8R8_USCALED_PACK32:
            jdata = "VK_FORMAT_A8B8G8R8_USCALED_PACK32";
            break;
        case VK_FORMAT_A8B8G8R8_SSCALED_PACK32:
            jdata = "VK_FORMAT_A8B8G8R8_SSCALED_PACK32";
            break;
        case VK_FORMAT_A8B8G8R8_UINT_PACK32:
            jdata = "VK_FORMAT_A8B8G8R8_UINT_PACK32";
            break;
        case VK_FORMAT_A8B8G8R8_SINT_PACK32:
            jdata = "VK_FORMAT_A8B8G8R8_SINT_PACK32";
            break;
        case VK_FORMAT_A8B8G8R8_SRGB_PACK32:
            jdata = "VK_FORMAT_A8B8G8R8_SRGB_PACK32";
            break;
        case VK_FORMAT_A2R10G10B10_UNORM_PACK32:
            jdata = "VK_FORMAT_A2R10G10B10_UNORM_PACK32";
            break;
        case VK_FORMAT_A2R10G10B10_SNORM_PACK32:
            jdata = "VK_FORMAT_A2R10G10B10_SNORM_PACK32";
            break;
        case VK_FORMAT_A2R10G10B10_USCALED_PACK32:
            jdata = "VK_FORMAT_A2R10G10B10_USCALED_PACK32";
            break;
        case VK_FORMAT_A2R10G10B10_SSCALED_PACK32:
            jdata = "VK_FORMAT_A2R10G10B10_SSCALED_PACK32";
            break;
        case VK_FORMAT_A2R10G10B10_UINT_PACK32:
            jdata = "VK_FORMAT_A2R10G10B10_UINT_PACK32";
            break;
        case VK_FORMAT_A2R10G10B10_SINT_PACK32:
            jdata = "VK_FORMAT_A2R10G10B10_SINT_PACK32";
            break;
        case VK_FORMAT_A2B10G10R10_UNORM_PACK32:
            jdata = "VK_FORMAT_A2B10G10R10_UNORM_PACK32";
            break;
        case VK_FORMAT_A2B10G10R10_SNORM_PACK32:
            jdata = "VK_FORMAT_A2B10G10R10_SNORM_PACK32";
            break;
        case VK_FORMAT_A2B10G10R10_USCALED_PACK32:
            jdata = "VK_FORMAT_A2B10G10R10_USCALED_PACK32";
            break;
        case VK_FORMAT_A2B10G10R10_SSCALED_PACK32:
            jdata = "VK_FORMAT_A2B10G10R10_SSCALED_PACK32";
            break;
        case VK_FORMAT_A2B10G10R10_UINT_PACK32:
            jdata = "VK_FORMAT_A2B10G10R10_UINT_PACK32";
            break;
        case VK_FORMAT_A2B10G10R10_SINT_PACK32:
            jdata = "VK_FORMAT_A2B10G10R10_SINT_PACK32";
            break;
        case VK_FORMAT_R16_UNORM:
            jdata = "VK_FORMAT_R16_UNORM";
            break;
        case VK_FORMAT_R16_SNORM:
            jdata = "VK_FORMAT_R16_SNORM";
            break;
        case VK_FORMAT_R16_USCALED:
            jdata = "VK_FORMAT_R16_USCALED";
            break;
        case VK_FORMAT_R16_SSCALED:
            jdata = "VK_FORMAT_R16_SSCALED";
            break;
        case VK_FORMAT_R16_UINT:
            jdata = "VK_FORMAT_R16_UINT";
            break;
        case VK_FORMAT_R16_SINT:
            jdata = "VK_FORMAT_R16_SINT";
            break;
        case VK_FORMAT_R16_SFLOAT:
            jdata = "VK_FORMAT_R16_SFLOAT";
            break;
        case VK_FORMAT_R16G16_UNORM:
            jdata = "VK_FORMAT_R16G16_UNORM";
            break;
        case VK_FORMAT_R16G16_SNORM:
            jdata = "VK_FORMAT_R16G16_SNORM";
            break;
        case VK_FORMAT_R16G16_USCALED:
            jdata = "VK_FORMAT_R16G16_USCALED";
            break;
        case VK_FORMAT_R16G16_SSCALED:
            jdata = "VK_FORMAT_R16G16_SSCALED";
            break;
        case VK_FORMAT_R16G16_UINT:
            jdata = "VK_FORMAT_R16G16_UINT";
            break;
        case VK_FORMAT_R16G16_SINT:
            jdata = "VK_FORMAT_R16G16_SINT";
            break;
        case VK_FORMAT_R16G16_SFLOAT:
            jdata = "VK_FORMAT_R16G16_SFLOAT";
            break;
        case VK_FORMAT_R16G16B16_UNORM:
            jdata = "VK_FORMAT_R16G16B16_UNORM";
            break;
        case VK_FORMAT_R16G16B16_SNORM:
            jdata = "VK_FORMAT_R16G16B16_SNORM";
            break;
        case VK_FORMAT_R16G16B16_USCALED:
            jdata = "VK_FORMAT_R16G16B16_USCALED";
            break;
        case VK_FORMAT_R16G16B16_SSCALED:
            jdata = "VK_FORMAT_R16G16B16_SSCALED";
            break;
        case VK_FORMAT_R16G16B16_UINT:
            jdata = "VK_FORMAT_R16G16B16_UINT";
            break;
        case VK_FORMAT_R16G16B16_SINT:
            jdata = "VK_FORMAT_R16G16B16_SINT";
            break;
        case VK_FORMAT_R16G16B16_SFLOAT:
            jdata = "VK_FORMAT_R16G16B16_SFLOAT";
            break;
        case VK_FORMAT_R16G16B16A16_UNORM:
            jdata = "VK_FORMAT_R16G16B16A16_UNORM";
            break;
        case VK_FORMAT_R16G16B16A16_SNORM:
            jdata = "VK_FORMAT_R16G16B16A16_SNORM";
            break;
        case VK_FORMAT_R16G16B16A16_USCALED:
            jdata = "VK_FORMAT_R16G16B16A16_USCALED";
            break;
        case VK_FORMAT_R16G16B16A16_SSCALED:
            jdata = "VK_FORMAT_R16G16B16A16_SSCALED";
            break;
        case VK_FORMAT_R16G16B16A16_UINT:
            jdata = "VK_FORMAT_R16G16B16A16_UINT";
            break;
        case VK_FORMAT_R16G16B16A16_SINT:
            jdata = "VK_FORMAT_R16G16B16A16_SINT";
            break;
        case VK_FORMAT_R16G16B16A16_SFLOAT:
            jdata = "VK_FORMAT_R16G16B16A16_SFLOAT";
            break;
        case VK_FORMAT_R32_UINT:
            jdata = "VK_FORMAT_R32_UINT";
            break;
        case VK_FORMAT_R32_SINT:
            jdata = "VK_FORMAT_R32_SINT";
            break;
        case VK_FORMAT_R32_SFLOAT:
            jdata = "VK_FORMAT_R32_SFLOAT";
            break;
        case VK_FORMAT_R32G32_UINT:
            jdata = "VK_FORMAT_R32G32_UINT";
            break;
        case VK_FORMAT_R32G32_SINT:
            jdata = "VK_FORMAT_R32G32_SINT";
            break;
        case VK_FORMAT_R32G32_SFLOAT:
            jdata = "VK_FORMAT_R32G32_SFLOAT";
            break;
        case VK_FORMAT_R32G32B32_UINT:
            jdata = "VK_FORMAT_R32G32B32_UINT";
            break;
        case VK_FORMAT_R32G32B32_SINT:
            jdata = "VK_FORMAT_R32G32B32_SINT";
            break;
        case VK_FORMAT_R32G32B32_SFLOAT:
            jdata = "VK_FORMAT_R32G32B32_SFLOAT";
            break;
        case VK_FORMAT_R32G32B32A32_UINT:
            jdata = "VK_FORMAT_R32G32B32A32_UINT";
            break;
        case VK_FORMAT_R32G32B32A32_SINT:
            jdata = "VK_FORMAT_R32G32B32A32_SINT";
            break;
        case VK_FORMAT_R32G32B32A32_SFLOAT:
            jdata = "VK_FORMAT_R32G32B32A32_SFLOAT";
            break;
        case VK_FORMAT_R64_UINT:
            jdata = "VK_FORMAT_R64_UINT";
            break;
        case VK_FORMAT_R64_SINT:
            jdata = "VK_FORMAT_R64_SINT";
            break;
        case VK_FORMAT_R64_SFLOAT:
            jdata = "VK_FORMAT_R64_SFLOAT";
            break;
        case VK_FORMAT_R64G64_UINT:
            jdata = "VK_FORMAT_R64G64_UINT";
            break;
        case VK_FORMAT_R64G64_SINT:
            jdata = "VK_FORMAT_R64G64_SINT";
            break;
        case VK_FORMAT_R64G64_SFLOAT:
            jdata = "VK_FORMAT_R64G64_SFLOAT";
            break;
        case VK_FORMAT_R64G64B64_UINT:
            jdata = "VK_FORMAT_R64G64B64_UINT";
            break;
        case VK_FORMAT_R64G64B64_SINT:
            jdata = "VK_FORMAT_R64G64B64_SINT";
            break;
        case VK_FORMAT_R64G64B64_SFLOAT:
            jdata = "VK_FORMAT_R64G64B64_SFLOAT";
            break;
        case VK_FORMAT_R64G64B64A64_UINT:
            jdata = "VK_FORMAT_R64G64B64A64_UINT";
            break;
        case VK_FORMAT_R64G64B64A64_SINT:
            jdata = "VK_FORMAT_R64G64B64A64_SINT";
            break;
        case VK_FORMAT_R64G64B64A64_SFLOAT:
            jdata = "VK_FORMAT_R64G64B64A64_SFLOAT";
            break;
        case VK_FORMAT_B10G11R11_UFLOAT_PACK32:
            jdata = "VK_FORMAT_B10G11R11_UFLOAT_PACK32";
            break;
        case VK_FORMAT_E5B9G9R9_UFLOAT_PACK32:
            jdata = "VK_FORMAT_E5B9G9R9_UFLOAT_PACK32";
            break;
        case VK_FORMAT_D16_UNORM:
            jdata = "VK_FORMAT_D16_UNORM";
            break;
        case VK_FORMAT_X8_D24_UNORM_PACK32:
            jdata = "VK_FORMAT_X8_D24_UNORM_PACK32";
            break;
        case VK_FORMAT_D32_SFLOAT:
            jdata = "VK_FORMAT_D32_SFLOAT";
            break;
        case VK_FORMAT_S8_UINT:
            jdata = "VK_FORMAT_S8_UINT";
            break;
        case VK_FORMAT_D16_UNORM_S8_UINT:
            jdata = "VK_FORMAT_D16_UNORM_S8_UINT";
            break;
        case VK_FORMAT_D24_UNORM_S8_UINT:
            jdata = "VK_FORMAT_D24_UNORM_S8_UINT";
            break;
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
            jdata = "VK_FORMAT_D32_SFLOAT_S8_UINT";
            break;
        case VK_FORMAT_BC1_RGB_UNORM_BLOCK:
            jdata = "VK_FORMAT_BC1_RGB_UNORM_BLOCK";
            break;
        case VK_FORMAT_BC1_RGB_SRGB_BLOCK:
            jdata = "VK_FORMAT_BC1_RGB_SRGB_BLOCK";
            break;
        case VK_FORMAT_BC1_RGBA_UNORM_BLOCK:
            jdata = "VK_FORMAT_BC1_RGBA_UNORM_BLOCK";
            break;
        case VK_FORMAT_BC1_RGBA_SRGB_BLOCK:
            jdata = "VK_FORMAT_BC1_RGBA_SRGB_BLOCK";
            break;
        case VK_FORMAT_BC2_UNORM_BLOCK:
            jdata = "VK_FORMAT_BC2_UNORM_BLOCK";
            break;
        case VK_FORMAT_BC2_SRGB_BLOCK:
            jdata = "VK_FORMAT_BC2_SRGB_BLOCK";
            break;
        case VK_FORMAT_BC3_UNORM_BLOCK:
            jdata = "VK_FORMAT_BC3_UNORM_BLOCK";
            break;
        case VK_FORMAT_BC3_SRGB_BLOCK:
            jdata = "VK_FORMAT_BC3_SRGB_BLOCK";
            break;
        case VK_FORMAT_BC4_UNORM_BLOCK:
            jdata = "VK_FORMAT_BC4_UNORM_BLOCK";
            break;
        case VK_FORMAT_BC4_SNORM_BLOCK:
            jdata = "VK_FORMAT_BC4_SNORM_BLOCK";
            break;
        case VK_FORMAT_BC5_UNORM_BLOCK:
            jdata = "VK_FORMAT_BC5_UNORM_BLOCK";
            break;
        case VK_FORMAT_BC5_SNORM_BLOCK:
            jdata = "VK_FORMAT_BC5_SNORM_BLOCK";
            break;
        case VK_FORMAT_BC6H_UFLOAT_BLOCK:
            jdata = "VK_FORMAT_BC6H_UFLOAT_BLOCK";
            break;
        case VK_FORMAT_BC6H_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_BC6H_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_BC7_UNORM_BLOCK:
            jdata = "VK_FORMAT_BC7_UNORM_BLOCK";
            break;
        case VK_FORMAT_BC7_SRGB_BLOCK:
            jdata = "VK_FORMAT_BC7_SRGB_BLOCK";
            break;
        case VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK:
            jdata = "VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK";
            break;
        case VK_FORMAT_ETC2_R8G8B8_SRGB_BLOCK:
            jdata = "VK_FORMAT_ETC2_R8G8B8_SRGB_BLOCK";
            break;
        case VK_FORMAT_ETC2_R8G8B8A1_UNORM_BLOCK:
            jdata = "VK_FORMAT_ETC2_R8G8B8A1_UNORM_BLOCK";
            break;
        case VK_FORMAT_ETC2_R8G8B8A1_SRGB_BLOCK:
            jdata = "VK_FORMAT_ETC2_R8G8B8A1_SRGB_BLOCK";
            break;
        case VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK:
            jdata = "VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK";
            break;
        case VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK:
            jdata = "VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK";
            break;
        case VK_FORMAT_EAC_R11_UNORM_BLOCK:
            jdata = "VK_FORMAT_EAC_R11_UNORM_BLOCK";
            break;
        case VK_FORMAT_EAC_R11_SNORM_BLOCK:
            jdata = "VK_FORMAT_EAC_R11_SNORM_BLOCK";
            break;
        case VK_FORMAT_EAC_R11G11_UNORM_BLOCK:
            jdata = "VK_FORMAT_EAC_R11G11_UNORM_BLOCK";
            break;
        case VK_FORMAT_EAC_R11G11_SNORM_BLOCK:
            jdata = "VK_FORMAT_EAC_R11G11_SNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_4x4_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_4x4_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_4x4_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_4x4_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_5x4_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_5x4_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_5x4_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_5x4_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_5x5_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_5x5_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_5x5_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_5x5_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_6x5_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_6x5_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_6x5_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_6x5_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_6x6_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_6x6_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_6x6_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_6x6_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x5_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x5_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x5_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x5_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x6_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x6_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x6_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x6_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x8_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x8_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x8_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x8_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x5_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x5_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x5_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x5_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x6_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x6_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x6_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x6_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x8_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x8_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x8_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x8_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x10_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x10_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x10_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x10_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_12x10_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_12x10_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_12x10_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_12x10_SRGB_BLOCK";
            break;
        case VK_FORMAT_ASTC_12x12_UNORM_BLOCK:
            jdata = "VK_FORMAT_ASTC_12x12_UNORM_BLOCK";
            break;
        case VK_FORMAT_ASTC_12x12_SRGB_BLOCK:
            jdata = "VK_FORMAT_ASTC_12x12_SRGB_BLOCK";
            break;
        case VK_FORMAT_G8B8G8R8_422_UNORM:
            jdata = "VK_FORMAT_G8B8G8R8_422_UNORM";
            break;
        case VK_FORMAT_B8G8R8G8_422_UNORM:
            jdata = "VK_FORMAT_B8G8R8G8_422_UNORM";
            break;
        case VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM:
            jdata = "VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM";
            break;
        case VK_FORMAT_G8_B8R8_2PLANE_420_UNORM:
            jdata = "VK_FORMAT_G8_B8R8_2PLANE_420_UNORM";
            break;
        case VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM:
            jdata = "VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM";
            break;
        case VK_FORMAT_G8_B8R8_2PLANE_422_UNORM:
            jdata = "VK_FORMAT_G8_B8R8_2PLANE_422_UNORM";
            break;
        case VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM:
            jdata = "VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM";
            break;
        case VK_FORMAT_R10X6_UNORM_PACK16:
            jdata = "VK_FORMAT_R10X6_UNORM_PACK16";
            break;
        case VK_FORMAT_R10X6G10X6_UNORM_2PACK16:
            jdata = "VK_FORMAT_R10X6G10X6_UNORM_2PACK16";
            break;
        case VK_FORMAT_R10X6G10X6B10X6A10X6_UNORM_4PACK16:
            jdata = "VK_FORMAT_R10X6G10X6B10X6A10X6_UNORM_4PACK16";
            break;
        case VK_FORMAT_G10X6B10X6G10X6R10X6_422_UNORM_4PACK16:
            jdata = "VK_FORMAT_G10X6B10X6G10X6R10X6_422_UNORM_4PACK16";
            break;
        case VK_FORMAT_B10X6G10X6R10X6G10X6_422_UNORM_4PACK16:
            jdata = "VK_FORMAT_B10X6G10X6R10X6G10X6_422_UNORM_4PACK16";
            break;
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16:
            jdata = "VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16";
            break;
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16:
            jdata = "VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16";
            break;
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16:
            jdata = "VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16";
            break;
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16:
            jdata = "VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16";
            break;
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16:
            jdata = "VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16";
            break;
        case VK_FORMAT_R12X4_UNORM_PACK16:
            jdata = "VK_FORMAT_R12X4_UNORM_PACK16";
            break;
        case VK_FORMAT_R12X4G12X4_UNORM_2PACK16:
            jdata = "VK_FORMAT_R12X4G12X4_UNORM_2PACK16";
            break;
        case VK_FORMAT_R12X4G12X4B12X4A12X4_UNORM_4PACK16:
            jdata = "VK_FORMAT_R12X4G12X4B12X4A12X4_UNORM_4PACK16";
            break;
        case VK_FORMAT_G12X4B12X4G12X4R12X4_422_UNORM_4PACK16:
            jdata = "VK_FORMAT_G12X4B12X4G12X4R12X4_422_UNORM_4PACK16";
            break;
        case VK_FORMAT_B12X4G12X4R12X4G12X4_422_UNORM_4PACK16:
            jdata = "VK_FORMAT_B12X4G12X4R12X4G12X4_422_UNORM_4PACK16";
            break;
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16:
            jdata = "VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16";
            break;
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16:
            jdata = "VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16";
            break;
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16:
            jdata = "VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16";
            break;
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16:
            jdata = "VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16";
            break;
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16:
            jdata = "VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16";
            break;
        case VK_FORMAT_G16B16G16R16_422_UNORM:
            jdata = "VK_FORMAT_G16B16G16R16_422_UNORM";
            break;
        case VK_FORMAT_B16G16R16G16_422_UNORM:
            jdata = "VK_FORMAT_B16G16R16G16_422_UNORM";
            break;
        case VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM:
            jdata = "VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM";
            break;
        case VK_FORMAT_G16_B16R16_2PLANE_420_UNORM:
            jdata = "VK_FORMAT_G16_B16R16_2PLANE_420_UNORM";
            break;
        case VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM:
            jdata = "VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM";
            break;
        case VK_FORMAT_G16_B16R16_2PLANE_422_UNORM:
            jdata = "VK_FORMAT_G16_B16R16_2PLANE_422_UNORM";
            break;
        case VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM:
            jdata = "VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM";
            break;
        case VK_FORMAT_G8_B8R8_2PLANE_444_UNORM:
            jdata = "VK_FORMAT_G8_B8R8_2PLANE_444_UNORM";
            break;
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16:
            jdata = "VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16";
            break;
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16:
            jdata = "VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16";
            break;
        case VK_FORMAT_G16_B16R16_2PLANE_444_UNORM:
            jdata = "VK_FORMAT_G16_B16R16_2PLANE_444_UNORM";
            break;
        case VK_FORMAT_A4R4G4B4_UNORM_PACK16:
            jdata = "VK_FORMAT_A4R4G4B4_UNORM_PACK16";
            break;
        case VK_FORMAT_A4B4G4R4_UNORM_PACK16:
            jdata = "VK_FORMAT_A4B4G4R4_UNORM_PACK16";
            break;
        case VK_FORMAT_ASTC_4x4_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_4x4_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_5x4_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_5x4_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_5x5_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_5x5_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_6x5_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_6x5_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_6x6_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_6x6_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x5_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x5_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x6_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x6_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_8x8_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_8x8_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x5_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x5_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x6_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x6_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x8_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x8_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_10x10_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_10x10_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_12x10_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_12x10_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_ASTC_12x12_SFLOAT_BLOCK:
            jdata = "VK_FORMAT_ASTC_12x12_SFLOAT_BLOCK";
            break;
        case VK_FORMAT_A1B5G5R5_UNORM_PACK16:
            jdata = "VK_FORMAT_A1B5G5R5_UNORM_PACK16";
            break;
        case VK_FORMAT_A8_UNORM:
            jdata = "VK_FORMAT_A8_UNORM";
            break;
        case VK_FORMAT_PVRTC1_2BPP_UNORM_BLOCK_IMG:
            jdata = "VK_FORMAT_PVRTC1_2BPP_UNORM_BLOCK_IMG";
            break;
        case VK_FORMAT_PVRTC1_4BPP_UNORM_BLOCK_IMG:
            jdata = "VK_FORMAT_PVRTC1_4BPP_UNORM_BLOCK_IMG";
            break;
        case VK_FORMAT_PVRTC2_2BPP_UNORM_BLOCK_IMG:
            jdata = "VK_FORMAT_PVRTC2_2BPP_UNORM_BLOCK_IMG";
            break;
        case VK_FORMAT_PVRTC2_4BPP_UNORM_BLOCK_IMG:
            jdata = "VK_FORMAT_PVRTC2_4BPP_UNORM_BLOCK_IMG";
            break;
        case VK_FORMAT_PVRTC1_2BPP_SRGB_BLOCK_IMG:
            jdata = "VK_FORMAT_PVRTC1_2BPP_SRGB_BLOCK_IMG";
            break;
        case VK_FORMAT_PVRTC1_4BPP_SRGB_BLOCK_IMG:
            jdata = "VK_FORMAT_PVRTC1_4BPP_SRGB_BLOCK_IMG";
            break;
        case VK_FORMAT_PVRTC2_2BPP_SRGB_BLOCK_IMG:
            jdata = "VK_FORMAT_PVRTC2_2BPP_SRGB_BLOCK_IMG";
            break;
        case VK_FORMAT_PVRTC2_4BPP_SRGB_BLOCK_IMG:
            jdata = "VK_FORMAT_PVRTC2_4BPP_SRGB_BLOCK_IMG";
            break;
        case VK_FORMAT_ASTC_3x3x3_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_3x3x3_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_3x3x3_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_3x3x3_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_3x3x3_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_3x3x3_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x3x3_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x3x3_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x3x3_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x3x3_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x3x3_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x3x3_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x4x3_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x4x3_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x4x3_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x4x3_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x4x3_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x4x3_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x4x4_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x4x4_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x4x4_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x4x4_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_4x4x4_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_4x4x4_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x4x4_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x4x4_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x4x4_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x4x4_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x4x4_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x4x4_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x5x4_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x5x4_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x5x4_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x5x4_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x5x4_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x5x4_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x5x5_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x5x5_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x5x5_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x5x5_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_5x5x5_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_5x5x5_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x5x5_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x5x5_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x5x5_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x5x5_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x5x5_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x5x5_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x6x5_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x6x5_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x6x5_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x6x5_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x6x5_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x6x5_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x6x6_UNORM_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x6x6_UNORM_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x6x6_SRGB_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x6x6_SRGB_BLOCK_EXT";
            break;
        case VK_FORMAT_ASTC_6x6x6_SFLOAT_BLOCK_EXT:
            jdata = "VK_FORMAT_ASTC_6x6x6_SFLOAT_BLOCK_EXT";
            break;
        case VK_FORMAT_R8_BOOL_ARM:
            jdata = "VK_FORMAT_R8_BOOL_ARM";
            break;
        case VK_FORMAT_R16_SFLOAT_FPENCODING_BFLOAT16_ARM:
            jdata = "VK_FORMAT_R16_SFLOAT_FPENCODING_BFLOAT16_ARM";
            break;
        case VK_FORMAT_R8_SFLOAT_FPENCODING_FLOAT8E4M3_ARM:
            jdata = "VK_FORMAT_R8_SFLOAT_FPENCODING_FLOAT8E4M3_ARM";
            break;
        case VK_FORMAT_R8_SFLOAT_FPENCODING_FLOAT8E5M2_ARM:
            jdata = "VK_FORMAT_R8_SFLOAT_FPENCODING_FLOAT8E5M2_ARM";
            break;
        case VK_FORMAT_R16G16_SFIXED5_NV:
            jdata = "VK_FORMAT_R16G16_SFIXED5_NV";
            break;
        case VK_FORMAT_R10X6_UINT_PACK16_ARM:
            jdata = "VK_FORMAT_R10X6_UINT_PACK16_ARM";
            break;
        case VK_FORMAT_R10X6G10X6_UINT_2PACK16_ARM:
            jdata = "VK_FORMAT_R10X6G10X6_UINT_2PACK16_ARM";
            break;
        case VK_FORMAT_R10X6G10X6B10X6A10X6_UINT_4PACK16_ARM:
            jdata = "VK_FORMAT_R10X6G10X6B10X6A10X6_UINT_4PACK16_ARM";
            break;
        case VK_FORMAT_R12X4_UINT_PACK16_ARM:
            jdata = "VK_FORMAT_R12X4_UINT_PACK16_ARM";
            break;
        case VK_FORMAT_R12X4G12X4_UINT_2PACK16_ARM:
            jdata = "VK_FORMAT_R12X4G12X4_UINT_2PACK16_ARM";
            break;
        case VK_FORMAT_R12X4G12X4B12X4A12X4_UINT_4PACK16_ARM:
            jdata = "VK_FORMAT_R12X4G12X4B12X4A12X4_UINT_4PACK16_ARM";
            break;
        case VK_FORMAT_R14X2_UINT_PACK16_ARM:
            jdata = "VK_FORMAT_R14X2_UINT_PACK16_ARM";
            break;
        case VK_FORMAT_R14X2G14X2_UINT_2PACK16_ARM:
            jdata = "VK_FORMAT_R14X2G14X2_UINT_2PACK16_ARM";
            break;
        case VK_FORMAT_R14X2G14X2B14X2A14X2_UINT_4PACK16_ARM:
            jdata = "VK_FORMAT_R14X2G14X2B14X2A14X2_UINT_4PACK16_ARM";
            break;
        case VK_FORMAT_R14X2_UNORM_PACK16_ARM:
            jdata = "VK_FORMAT_R14X2_UNORM_PACK16_ARM";
            break;
        case VK_FORMAT_R14X2G14X2_UNORM_2PACK16_ARM:
            jdata = "VK_FORMAT_R14X2G14X2_UNORM_2PACK16_ARM";
            break;
        case VK_FORMAT_R14X2G14X2B14X2A14X2_UNORM_4PACK16_ARM:
            jdata = "VK_FORMAT_R14X2G14X2B14X2A14X2_UNORM_4PACK16_ARM";
            break;
        case VK_FORMAT_G14X2_B14X2R14X2_2PLANE_420_UNORM_3PACK16_ARM:
            jdata = "VK_FORMAT_G14X2_B14X2R14X2_2PLANE_420_UNORM_3PACK16_ARM";
            break;
        case VK_FORMAT_G14X2_B14X2R14X2_2PLANE_422_UNORM_3PACK16_ARM:
            jdata = "VK_FORMAT_G14X2_B14X2R14X2_2PLANE_422_UNORM_3PACK16_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFormatFeatureFlagBits& value)
{
    switch (value) {
        case VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT:
            jdata = "VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT";
            break;
        case VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT:
            jdata = "VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT";
            break;
        case VK_FORMAT_FEATURE_STORAGE_IMAGE_ATOMIC_BIT:
            jdata = "VK_FORMAT_FEATURE_STORAGE_IMAGE_ATOMIC_BIT";
            break;
        case VK_FORMAT_FEATURE_UNIFORM_TEXEL_BUFFER_BIT:
            jdata = "VK_FORMAT_FEATURE_UNIFORM_TEXEL_BUFFER_BIT";
            break;
        case VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_BIT:
            jdata = "VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_BIT";
            break;
        case VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_ATOMIC_BIT:
            jdata = "VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_ATOMIC_BIT";
            break;
        case VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT:
            jdata = "VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT";
            break;
        case VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT:
            jdata = "VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT";
            break;
        case VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT:
            jdata = "VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT";
            break;
        case VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT:
            jdata = "VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT";
            break;
        case VK_FORMAT_FEATURE_BLIT_SRC_BIT:
            jdata = "VK_FORMAT_FEATURE_BLIT_SRC_BIT";
            break;
        case VK_FORMAT_FEATURE_BLIT_DST_BIT:
            jdata = "VK_FORMAT_FEATURE_BLIT_DST_BIT";
            break;
        case VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT:
            jdata = "VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT";
            break;
        case VK_FORMAT_FEATURE_TRANSFER_SRC_BIT:
            jdata = "VK_FORMAT_FEATURE_TRANSFER_SRC_BIT";
            break;
        case VK_FORMAT_FEATURE_TRANSFER_DST_BIT:
            jdata = "VK_FORMAT_FEATURE_TRANSFER_DST_BIT";
            break;
        case VK_FORMAT_FEATURE_MIDPOINT_CHROMA_SAMPLES_BIT:
            jdata = "VK_FORMAT_FEATURE_MIDPOINT_CHROMA_SAMPLES_BIT";
            break;
        case VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_LINEAR_FILTER_BIT:
            jdata = "VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_LINEAR_FILTER_BIT";
            break;
        case VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_SEPARATE_RECONSTRUCTION_FILTER_BIT:
            jdata = "VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_SEPARATE_RECONSTRUCTION_FILTER_BIT";
            break;
        case VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_BIT:
            jdata = "VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_BIT";
            break;
        case VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_FORCEABLE_BIT:
            jdata = "VK_FORMAT_FEATURE_SAMPLED_IMAGE_YCBCR_CONVERSION_CHROMA_RECONSTRUCTION_EXPLICIT_FORCEABLE_BIT";
            break;
        case VK_FORMAT_FEATURE_DISJOINT_BIT:
            jdata = "VK_FORMAT_FEATURE_DISJOINT_BIT";
            break;
        case VK_FORMAT_FEATURE_COSITED_CHROMA_SAMPLES_BIT:
            jdata = "VK_FORMAT_FEATURE_COSITED_CHROMA_SAMPLES_BIT";
            break;
        case VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_MINMAX_BIT:
            jdata = "VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_MINMAX_BIT";
            break;
        case VK_FORMAT_FEATURE_VIDEO_DECODE_OUTPUT_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_VIDEO_DECODE_OUTPUT_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_VIDEO_DECODE_DPB_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_VIDEO_DECODE_DPB_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_CUBIC_BIT_EXT:
            jdata = "VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_CUBIC_BIT_EXT";
            break;
        case VK_FORMAT_FEATURE_FRAGMENT_DENSITY_MAP_BIT_EXT:
            jdata = "VK_FORMAT_FEATURE_FRAGMENT_DENSITY_MAP_BIT_EXT";
            break;
        case VK_FORMAT_FEATURE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_VIDEO_ENCODE_INPUT_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_VIDEO_ENCODE_INPUT_BIT_KHR";
            break;
        case VK_FORMAT_FEATURE_VIDEO_ENCODE_DPB_BIT_KHR:
            jdata = "VK_FORMAT_FEATURE_VIDEO_ENCODE_DPB_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFragmentShadingRateCombinerOpKHR& value)
{
    switch (value) {
        case VK_FRAGMENT_SHADING_RATE_COMBINER_OP_KEEP_KHR:
            jdata = "VK_FRAGMENT_SHADING_RATE_COMBINER_OP_KEEP_KHR";
            break;
        case VK_FRAGMENT_SHADING_RATE_COMBINER_OP_REPLACE_KHR:
            jdata = "VK_FRAGMENT_SHADING_RATE_COMBINER_OP_REPLACE_KHR";
            break;
        case VK_FRAGMENT_SHADING_RATE_COMBINER_OP_MIN_KHR:
            jdata = "VK_FRAGMENT_SHADING_RATE_COMBINER_OP_MIN_KHR";
            break;
        case VK_FRAGMENT_SHADING_RATE_COMBINER_OP_MAX_KHR:
            jdata = "VK_FRAGMENT_SHADING_RATE_COMBINER_OP_MAX_KHR";
            break;
        case VK_FRAGMENT_SHADING_RATE_COMBINER_OP_MUL_KHR:
            jdata = "VK_FRAGMENT_SHADING_RATE_COMBINER_OP_MUL_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFragmentShadingRateNV& value)
{
    switch (value) {
        case VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_PIXEL_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_PIXEL_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_1X2_PIXELS_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_1X2_PIXELS_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_2X1_PIXELS_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_2X1_PIXELS_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_2X2_PIXELS_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_2X2_PIXELS_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_2X4_PIXELS_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_2X4_PIXELS_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_4X2_PIXELS_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_4X2_PIXELS_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_4X4_PIXELS_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_1_INVOCATION_PER_4X4_PIXELS_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_2_INVOCATIONS_PER_PIXEL_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_2_INVOCATIONS_PER_PIXEL_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_4_INVOCATIONS_PER_PIXEL_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_4_INVOCATIONS_PER_PIXEL_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_8_INVOCATIONS_PER_PIXEL_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_8_INVOCATIONS_PER_PIXEL_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_16_INVOCATIONS_PER_PIXEL_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_16_INVOCATIONS_PER_PIXEL_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_NO_INVOCATIONS_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_NO_INVOCATIONS_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFragmentShadingRateTypeNV& value)
{
    switch (value) {
        case VK_FRAGMENT_SHADING_RATE_TYPE_FRAGMENT_SIZE_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_TYPE_FRAGMENT_SIZE_NV";
            break;
        case VK_FRAGMENT_SHADING_RATE_TYPE_ENUMS_NV:
            jdata = "VK_FRAGMENT_SHADING_RATE_TYPE_ENUMS_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFrameBoundaryFlagBitsEXT& value)
{
    switch (value) {
        case VK_FRAME_BOUNDARY_FRAME_END_BIT_EXT:
            jdata = "VK_FRAME_BOUNDARY_FRAME_END_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFramebufferCreateFlagBits& value)
{
    switch (value) {
        case VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT:
            jdata = "VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFrontFace& value)
{
    switch (value) {
        case VK_FRONT_FACE_COUNTER_CLOCKWISE:
            jdata = "VK_FRONT_FACE_COUNTER_CLOCKWISE";
            break;
        case VK_FRONT_FACE_CLOCKWISE:
            jdata = "VK_FRONT_FACE_CLOCKWISE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkFullScreenExclusiveEXT& value)
{
    switch (value) {
        case VK_FULL_SCREEN_EXCLUSIVE_DEFAULT_EXT:
            jdata = "VK_FULL_SCREEN_EXCLUSIVE_DEFAULT_EXT";
            break;
        case VK_FULL_SCREEN_EXCLUSIVE_ALLOWED_EXT:
            jdata = "VK_FULL_SCREEN_EXCLUSIVE_ALLOWED_EXT";
            break;
        case VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT:
            jdata = "VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT";
            break;
        case VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT:
            jdata = "VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkGeometryFlagBitsKHR& value)
{
    switch (value) {
        case VK_GEOMETRY_OPAQUE_BIT_KHR:
            jdata = "VK_GEOMETRY_OPAQUE_BIT_KHR";
            break;
        case VK_GEOMETRY_NO_DUPLICATE_ANY_HIT_INVOCATION_BIT_KHR:
            jdata = "VK_GEOMETRY_NO_DUPLICATE_ANY_HIT_INVOCATION_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkGeometryInstanceFlagBitsKHR& value)
{
    switch (value) {
        case VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR:
            jdata = "VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR";
            break;
        case VK_GEOMETRY_INSTANCE_TRIANGLE_FLIP_FACING_BIT_KHR:
            jdata = "VK_GEOMETRY_INSTANCE_TRIANGLE_FLIP_FACING_BIT_KHR";
            break;
        case VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR:
            jdata = "VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR";
            break;
        case VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR:
            jdata = "VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR";
            break;
        case VK_GEOMETRY_INSTANCE_FORCE_OPACITY_MICROMAP_2_STATE_BIT_KHR:
            jdata = "VK_GEOMETRY_INSTANCE_FORCE_OPACITY_MICROMAP_2_STATE_BIT_KHR";
            break;
        case VK_GEOMETRY_INSTANCE_DISABLE_OPACITY_MICROMAPS_BIT_KHR:
            jdata = "VK_GEOMETRY_INSTANCE_DISABLE_OPACITY_MICROMAPS_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkGeometryTypeKHR& value)
{
    switch (value) {
        case VK_GEOMETRY_TYPE_TRIANGLES_KHR:
            jdata = "VK_GEOMETRY_TYPE_TRIANGLES_KHR";
            break;
        case VK_GEOMETRY_TYPE_AABBS_KHR:
            jdata = "VK_GEOMETRY_TYPE_AABBS_KHR";
            break;
        case VK_GEOMETRY_TYPE_INSTANCES_KHR:
            jdata = "VK_GEOMETRY_TYPE_INSTANCES_KHR";
            break;
        case VK_GEOMETRY_TYPE_SPHERES_NV:
            jdata = "VK_GEOMETRY_TYPE_SPHERES_NV";
            break;
        case VK_GEOMETRY_TYPE_LINEAR_SWEPT_SPHERES_NV:
            jdata = "VK_GEOMETRY_TYPE_LINEAR_SWEPT_SPHERES_NV";
            break;
        case VK_GEOMETRY_TYPE_DENSE_GEOMETRY_FORMAT_TRIANGLES_AMDX:
            jdata = "VK_GEOMETRY_TYPE_DENSE_GEOMETRY_FORMAT_TRIANGLES_AMDX";
            break;
        case VK_GEOMETRY_TYPE_MICROMAP_KHR:
            jdata = "VK_GEOMETRY_TYPE_MICROMAP_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkGpaDeviceClockModeAMD& value)
{
    switch (value) {
        case VK_GPA_DEVICE_CLOCK_MODE_DEFAULT_AMD:
            jdata = "VK_GPA_DEVICE_CLOCK_MODE_DEFAULT_AMD";
            break;
        case VK_GPA_DEVICE_CLOCK_MODE_QUERY_AMD:
            jdata = "VK_GPA_DEVICE_CLOCK_MODE_QUERY_AMD";
            break;
        case VK_GPA_DEVICE_CLOCK_MODE_PROFILING_AMD:
            jdata = "VK_GPA_DEVICE_CLOCK_MODE_PROFILING_AMD";
            break;
        case VK_GPA_DEVICE_CLOCK_MODE_MIN_MEMORY_AMD:
            jdata = "VK_GPA_DEVICE_CLOCK_MODE_MIN_MEMORY_AMD";
            break;
        case VK_GPA_DEVICE_CLOCK_MODE_MIN_ENGINE_AMD:
            jdata = "VK_GPA_DEVICE_CLOCK_MODE_MIN_ENGINE_AMD";
            break;
        case VK_GPA_DEVICE_CLOCK_MODE_PEAK_AMD:
            jdata = "VK_GPA_DEVICE_CLOCK_MODE_PEAK_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkGpaPerfBlockAMD& value)
{
    switch (value) {
        case VK_GPA_PERF_BLOCK_CPF_AMD:
            jdata = "VK_GPA_PERF_BLOCK_CPF_AMD";
            break;
        case VK_GPA_PERF_BLOCK_IA_AMD:
            jdata = "VK_GPA_PERF_BLOCK_IA_AMD";
            break;
        case VK_GPA_PERF_BLOCK_VGT_AMD:
            jdata = "VK_GPA_PERF_BLOCK_VGT_AMD";
            break;
        case VK_GPA_PERF_BLOCK_PA_AMD:
            jdata = "VK_GPA_PERF_BLOCK_PA_AMD";
            break;
        case VK_GPA_PERF_BLOCK_SC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_SC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_SPI_AMD:
            jdata = "VK_GPA_PERF_BLOCK_SPI_AMD";
            break;
        case VK_GPA_PERF_BLOCK_SQ_AMD:
            jdata = "VK_GPA_PERF_BLOCK_SQ_AMD";
            break;
        case VK_GPA_PERF_BLOCK_SX_AMD:
            jdata = "VK_GPA_PERF_BLOCK_SX_AMD";
            break;
        case VK_GPA_PERF_BLOCK_TA_AMD:
            jdata = "VK_GPA_PERF_BLOCK_TA_AMD";
            break;
        case VK_GPA_PERF_BLOCK_TD_AMD:
            jdata = "VK_GPA_PERF_BLOCK_TD_AMD";
            break;
        case VK_GPA_PERF_BLOCK_TCP_AMD:
            jdata = "VK_GPA_PERF_BLOCK_TCP_AMD";
            break;
        case VK_GPA_PERF_BLOCK_TCC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_TCC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_TCA_AMD:
            jdata = "VK_GPA_PERF_BLOCK_TCA_AMD";
            break;
        case VK_GPA_PERF_BLOCK_DB_AMD:
            jdata = "VK_GPA_PERF_BLOCK_DB_AMD";
            break;
        case VK_GPA_PERF_BLOCK_CB_AMD:
            jdata = "VK_GPA_PERF_BLOCK_CB_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GDS_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GDS_AMD";
            break;
        case VK_GPA_PERF_BLOCK_SRBM_AMD:
            jdata = "VK_GPA_PERF_BLOCK_SRBM_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GRBM_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GRBM_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GRBM_SE_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GRBM_SE_AMD";
            break;
        case VK_GPA_PERF_BLOCK_RLC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_RLC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_DMA_AMD:
            jdata = "VK_GPA_PERF_BLOCK_DMA_AMD";
            break;
        case VK_GPA_PERF_BLOCK_MC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_MC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_CPG_AMD:
            jdata = "VK_GPA_PERF_BLOCK_CPG_AMD";
            break;
        case VK_GPA_PERF_BLOCK_CPC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_CPC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_WD_AMD:
            jdata = "VK_GPA_PERF_BLOCK_WD_AMD";
            break;
        case VK_GPA_PERF_BLOCK_TCS_AMD:
            jdata = "VK_GPA_PERF_BLOCK_TCS_AMD";
            break;
        case VK_GPA_PERF_BLOCK_ATC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_ATC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_ATC_L2_AMD:
            jdata = "VK_GPA_PERF_BLOCK_ATC_L2_AMD";
            break;
        case VK_GPA_PERF_BLOCK_MC_VM_L2_AMD:
            jdata = "VK_GPA_PERF_BLOCK_MC_VM_L2_AMD";
            break;
        case VK_GPA_PERF_BLOCK_EA_AMD:
            jdata = "VK_GPA_PERF_BLOCK_EA_AMD";
            break;
        case VK_GPA_PERF_BLOCK_RPB_AMD:
            jdata = "VK_GPA_PERF_BLOCK_RPB_AMD";
            break;
        case VK_GPA_PERF_BLOCK_RMI_AMD:
            jdata = "VK_GPA_PERF_BLOCK_RMI_AMD";
            break;
        case VK_GPA_PERF_BLOCK_UMCCH_AMD:
            jdata = "VK_GPA_PERF_BLOCK_UMCCH_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GE_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GE_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GL1A_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GL1A_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GL1C_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GL1C_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GL1CG_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GL1CG_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GL2A_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GL2A_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GL2C_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GL2C_AMD";
            break;
        case VK_GPA_PERF_BLOCK_CHA_AMD:
            jdata = "VK_GPA_PERF_BLOCK_CHA_AMD";
            break;
        case VK_GPA_PERF_BLOCK_CHC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_CHC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_CHCG_AMD:
            jdata = "VK_GPA_PERF_BLOCK_CHCG_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GUS_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GUS_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GCR_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GCR_AMD";
            break;
        case VK_GPA_PERF_BLOCK_PH_AMD:
            jdata = "VK_GPA_PERF_BLOCK_PH_AMD";
            break;
        case VK_GPA_PERF_BLOCK_UTCL1_AMD:
            jdata = "VK_GPA_PERF_BLOCK_UTCL1_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GE_DIST_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GE_DIST_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GE_SE_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GE_SE_AMD";
            break;
        case VK_GPA_PERF_BLOCK_DF_MALL_AMD:
            jdata = "VK_GPA_PERF_BLOCK_DF_MALL_AMD";
            break;
        case VK_GPA_PERF_BLOCK_SQ_WGP_AMD:
            jdata = "VK_GPA_PERF_BLOCK_SQ_WGP_AMD";
            break;
        case VK_GPA_PERF_BLOCK_PC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_PC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GL1XA_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GL1XA_AMD";
            break;
        case VK_GPA_PERF_BLOCK_GL1XC_AMD:
            jdata = "VK_GPA_PERF_BLOCK_GL1XC_AMD";
            break;
        case VK_GPA_PERF_BLOCK_WGS_AMD:
            jdata = "VK_GPA_PERF_BLOCK_WGS_AMD";
            break;
        case VK_GPA_PERF_BLOCK_EACPWD_AMD:
            jdata = "VK_GPA_PERF_BLOCK_EACPWD_AMD";
            break;
        case VK_GPA_PERF_BLOCK_EASE_AMD:
            jdata = "VK_GPA_PERF_BLOCK_EASE_AMD";
            break;
        case VK_GPA_PERF_BLOCK_RLCUSER_AMD:
            jdata = "VK_GPA_PERF_BLOCK_RLCUSER_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkGpaSampleTypeAMD& value)
{
    switch (value) {
        case VK_GPA_SAMPLE_TYPE_CUMULATIVE_AMD:
            jdata = "VK_GPA_SAMPLE_TYPE_CUMULATIVE_AMD";
            break;
        case VK_GPA_SAMPLE_TYPE_TRACE_AMD:
            jdata = "VK_GPA_SAMPLE_TYPE_TRACE_AMD";
            break;
        case VK_GPA_SAMPLE_TYPE_TIMING_AMD:
            jdata = "VK_GPA_SAMPLE_TYPE_TIMING_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkGpaSqShaderStageFlagBitsAMD& value)
{
    switch (value) {
        case VK_GPA_SQ_SHADER_STAGE_PS_BIT_AMD:
            jdata = "VK_GPA_SQ_SHADER_STAGE_PS_BIT_AMD";
            break;
        case VK_GPA_SQ_SHADER_STAGE_VS_BIT_AMD:
            jdata = "VK_GPA_SQ_SHADER_STAGE_VS_BIT_AMD";
            break;
        case VK_GPA_SQ_SHADER_STAGE_GS_BIT_AMD:
            jdata = "VK_GPA_SQ_SHADER_STAGE_GS_BIT_AMD";
            break;
        case VK_GPA_SQ_SHADER_STAGE_ES_BIT_AMD:
            jdata = "VK_GPA_SQ_SHADER_STAGE_ES_BIT_AMD";
            break;
        case VK_GPA_SQ_SHADER_STAGE_HS_BIT_AMD:
            jdata = "VK_GPA_SQ_SHADER_STAGE_HS_BIT_AMD";
            break;
        case VK_GPA_SQ_SHADER_STAGE_LS_BIT_AMD:
            jdata = "VK_GPA_SQ_SHADER_STAGE_LS_BIT_AMD";
            break;
        case VK_GPA_SQ_SHADER_STAGE_CS_BIT_AMD:
            jdata = "VK_GPA_SQ_SHADER_STAGE_CS_BIT_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkGraphicsPipelineLibraryFlagBitsEXT& value)
{
    switch (value) {
        case VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT:
            jdata = "VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT";
            break;
        case VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT:
            jdata = "VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT";
            break;
        case VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT:
            jdata = "VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT";
            break;
        case VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT:
            jdata = "VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkHdrSmpteSt209450PowerPreferenceGOOGLE& value)
{
    switch (value) {
        case VK_HDR_SMPTE_ST_209450_POWER_PREFERENCE_COLOR_ACCURACY_GOOGLE:
            jdata = "VK_HDR_SMPTE_ST_209450_POWER_PREFERENCE_COLOR_ACCURACY_GOOGLE";
            break;
        case VK_HDR_SMPTE_ST_209450_POWER_PREFERENCE_LOW_POWER_GOOGLE:
            jdata = "VK_HDR_SMPTE_ST_209450_POWER_PREFERENCE_LOW_POWER_GOOGLE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkHostImageCopyFlagBits& value)
{
    switch (value) {
        case VK_HOST_IMAGE_COPY_MEMCPY_BIT:
            jdata = "VK_HOST_IMAGE_COPY_MEMCPY_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageAspectFlagBits& value)
{
    switch (value) {
        case VK_IMAGE_ASPECT_COLOR_BIT:
            jdata = "VK_IMAGE_ASPECT_COLOR_BIT";
            break;
        case VK_IMAGE_ASPECT_DEPTH_BIT:
            jdata = "VK_IMAGE_ASPECT_DEPTH_BIT";
            break;
        case VK_IMAGE_ASPECT_STENCIL_BIT:
            jdata = "VK_IMAGE_ASPECT_STENCIL_BIT";
            break;
        case VK_IMAGE_ASPECT_METADATA_BIT:
            jdata = "VK_IMAGE_ASPECT_METADATA_BIT";
            break;
        case VK_IMAGE_ASPECT_PLANE_0_BIT:
            jdata = "VK_IMAGE_ASPECT_PLANE_0_BIT";
            break;
        case VK_IMAGE_ASPECT_PLANE_1_BIT:
            jdata = "VK_IMAGE_ASPECT_PLANE_1_BIT";
            break;
        case VK_IMAGE_ASPECT_PLANE_2_BIT:
            jdata = "VK_IMAGE_ASPECT_PLANE_2_BIT";
            break;
        case VK_IMAGE_ASPECT_NONE:
            jdata = "VK_IMAGE_ASPECT_NONE";
            break;
        case VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT:
            jdata = "VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT";
            break;
        case VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT:
            jdata = "VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT";
            break;
        case VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT:
            jdata = "VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT";
            break;
        case VK_IMAGE_ASPECT_MEMORY_PLANE_3_BIT_EXT:
            jdata = "VK_IMAGE_ASPECT_MEMORY_PLANE_3_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageCompressionFixedRateFlagBitsEXT& value)
{
    switch (value) {
        case VK_IMAGE_COMPRESSION_FIXED_RATE_NONE_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_NONE_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_1BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_1BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_2BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_2BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_3BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_3BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_4BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_4BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_5BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_5BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_6BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_6BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_7BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_7BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_8BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_8BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_9BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_9BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_10BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_10BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_11BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_11BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_12BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_12BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_13BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_13BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_14BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_14BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_15BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_15BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_16BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_16BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_17BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_17BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_18BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_18BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_19BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_19BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_20BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_20BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_21BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_21BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_22BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_22BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_23BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_23BPC_BIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_24BPC_BIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_24BPC_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageCompressionFlagBitsEXT& value)
{
    switch (value) {
        case VK_IMAGE_COMPRESSION_DEFAULT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_DEFAULT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_DEFAULT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_DEFAULT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_FIXED_RATE_EXPLICIT_EXT:
            jdata = "VK_IMAGE_COMPRESSION_FIXED_RATE_EXPLICIT_EXT";
            break;
        case VK_IMAGE_COMPRESSION_DISABLED_EXT:
            jdata = "VK_IMAGE_COMPRESSION_DISABLED_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageCreateFlagBits& value)
{
    switch (value) {
        case VK_IMAGE_CREATE_SPARSE_BINDING_BIT:
            jdata = "VK_IMAGE_CREATE_SPARSE_BINDING_BIT";
            break;
        case VK_IMAGE_CREATE_SPARSE_RESIDENCY_BIT:
            jdata = "VK_IMAGE_CREATE_SPARSE_RESIDENCY_BIT";
            break;
        case VK_IMAGE_CREATE_SPARSE_ALIASED_BIT:
            jdata = "VK_IMAGE_CREATE_SPARSE_ALIASED_BIT";
            break;
        case VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT:
            jdata = "VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT";
            break;
        case VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT:
            jdata = "VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT";
            break;
        case VK_IMAGE_CREATE_ALIAS_BIT:
            jdata = "VK_IMAGE_CREATE_ALIAS_BIT";
            break;
        case VK_IMAGE_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT:
            jdata = "VK_IMAGE_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT";
            break;
        case VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT:
            jdata = "VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT";
            break;
        case VK_IMAGE_CREATE_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT:
            jdata = "VK_IMAGE_CREATE_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT";
            break;
        case VK_IMAGE_CREATE_EXTENDED_USAGE_BIT:
            jdata = "VK_IMAGE_CREATE_EXTENDED_USAGE_BIT";
            break;
        case VK_IMAGE_CREATE_PROTECTED_BIT:
            jdata = "VK_IMAGE_CREATE_PROTECTED_BIT";
            break;
        case VK_IMAGE_CREATE_DISJOINT_BIT:
            jdata = "VK_IMAGE_CREATE_DISJOINT_BIT";
            break;
        case VK_IMAGE_CREATE_CORNER_SAMPLED_BIT_NV:
            jdata = "VK_IMAGE_CREATE_CORNER_SAMPLED_BIT_NV";
            break;
        case VK_IMAGE_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_2D_VIEW_COMPATIBLE_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_2D_VIEW_COMPATIBLE_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR";
            break;
        case VK_IMAGE_CREATE_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT:
            jdata = "VK_IMAGE_CREATE_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT";
            break;
        case VK_IMAGE_CREATE_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR:
            jdata = "VK_IMAGE_CREATE_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageLayout& value)
{
    switch (value) {
        case VK_IMAGE_LAYOUT_UNDEFINED:
            jdata = "VK_IMAGE_LAYOUT_UNDEFINED";
            break;
        case VK_IMAGE_LAYOUT_GENERAL:
            jdata = "VK_IMAGE_LAYOUT_GENERAL";
            break;
        case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_PREINITIALIZED:
            jdata = "VK_IMAGE_LAYOUT_PREINITIALIZED";
            break;
        case VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL:
            jdata = "VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL";
            break;
        case VK_IMAGE_LAYOUT_RENDERING_LOCAL_READ:
            jdata = "VK_IMAGE_LAYOUT_RENDERING_LOCAL_READ";
            break;
        case VK_IMAGE_LAYOUT_PRESENT_SRC_KHR:
            jdata = "VK_IMAGE_LAYOUT_PRESENT_SRC_KHR";
            break;
        case VK_IMAGE_LAYOUT_VIDEO_DECODE_DST_KHR:
            jdata = "VK_IMAGE_LAYOUT_VIDEO_DECODE_DST_KHR";
            break;
        case VK_IMAGE_LAYOUT_VIDEO_DECODE_SRC_KHR:
            jdata = "VK_IMAGE_LAYOUT_VIDEO_DECODE_SRC_KHR";
            break;
        case VK_IMAGE_LAYOUT_VIDEO_DECODE_DPB_KHR:
            jdata = "VK_IMAGE_LAYOUT_VIDEO_DECODE_DPB_KHR";
            break;
        case VK_IMAGE_LAYOUT_SHARED_PRESENT_KHR:
            jdata = "VK_IMAGE_LAYOUT_SHARED_PRESENT_KHR";
            break;
        case VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT:
            jdata = "VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT";
            break;
        case VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR:
            jdata = "VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR";
            break;
        case VK_IMAGE_LAYOUT_VIDEO_ENCODE_DST_KHR:
            jdata = "VK_IMAGE_LAYOUT_VIDEO_ENCODE_DST_KHR";
            break;
        case VK_IMAGE_LAYOUT_VIDEO_ENCODE_SRC_KHR:
            jdata = "VK_IMAGE_LAYOUT_VIDEO_ENCODE_SRC_KHR";
            break;
        case VK_IMAGE_LAYOUT_VIDEO_ENCODE_DPB_KHR:
            jdata = "VK_IMAGE_LAYOUT_VIDEO_ENCODE_DPB_KHR";
            break;
        case VK_IMAGE_LAYOUT_ATTACHMENT_FEEDBACK_LOOP_OPTIMAL_EXT:
            jdata = "VK_IMAGE_LAYOUT_ATTACHMENT_FEEDBACK_LOOP_OPTIMAL_EXT";
            break;
        case VK_IMAGE_LAYOUT_TENSOR_ALIASING_ARM:
            jdata = "VK_IMAGE_LAYOUT_TENSOR_ALIASING_ARM";
            break;
        case VK_IMAGE_LAYOUT_VIDEO_ENCODE_QUANTIZATION_MAP_KHR:
            jdata = "VK_IMAGE_LAYOUT_VIDEO_ENCODE_QUANTIZATION_MAP_KHR";
            break;
        case VK_IMAGE_LAYOUT_ZERO_INITIALIZED_EXT:
            jdata = "VK_IMAGE_LAYOUT_ZERO_INITIALIZED_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageTiling& value)
{
    switch (value) {
        case VK_IMAGE_TILING_OPTIMAL:
            jdata = "VK_IMAGE_TILING_OPTIMAL";
            break;
        case VK_IMAGE_TILING_LINEAR:
            jdata = "VK_IMAGE_TILING_LINEAR";
            break;
        case VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT:
            jdata = "VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageTilingControlEXT& value)
{
    switch (value) {
        case VK_IMAGE_TILING_CONTROL_DEFAULT_EXT:
            jdata = "VK_IMAGE_TILING_CONTROL_DEFAULT_EXT";
            break;
        case VK_IMAGE_TILING_CONTROL_MIN_SIZE_EXT:
            jdata = "VK_IMAGE_TILING_CONTROL_MIN_SIZE_EXT";
            break;
        case VK_IMAGE_TILING_CONTROL_MAX_PERFORMANCE_EXT:
            jdata = "VK_IMAGE_TILING_CONTROL_MAX_PERFORMANCE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageType& value)
{
    switch (value) {
        case VK_IMAGE_TYPE_1D:
            jdata = "VK_IMAGE_TYPE_1D";
            break;
        case VK_IMAGE_TYPE_2D:
            jdata = "VK_IMAGE_TYPE_2D";
            break;
        case VK_IMAGE_TYPE_3D:
            jdata = "VK_IMAGE_TYPE_3D";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageUsageFlagBits& value)
{
    switch (value) {
        case VK_IMAGE_USAGE_TRANSFER_SRC_BIT:
            jdata = "VK_IMAGE_USAGE_TRANSFER_SRC_BIT";
            break;
        case VK_IMAGE_USAGE_TRANSFER_DST_BIT:
            jdata = "VK_IMAGE_USAGE_TRANSFER_DST_BIT";
            break;
        case VK_IMAGE_USAGE_SAMPLED_BIT:
            jdata = "VK_IMAGE_USAGE_SAMPLED_BIT";
            break;
        case VK_IMAGE_USAGE_STORAGE_BIT:
            jdata = "VK_IMAGE_USAGE_STORAGE_BIT";
            break;
        case VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT:
            jdata = "VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT";
            break;
        case VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT:
            jdata = "VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT";
            break;
        case VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT:
            jdata = "VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT";
            break;
        case VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT:
            jdata = "VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT";
            break;
        case VK_IMAGE_USAGE_HOST_TRANSFER_BIT:
            jdata = "VK_IMAGE_USAGE_HOST_TRANSFER_BIT";
            break;
        case VK_IMAGE_USAGE_VIDEO_DECODE_DST_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_VIDEO_DECODE_DST_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_VIDEO_DECODE_SRC_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_VIDEO_DECODE_SRC_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_VIDEO_DECODE_DPB_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_VIDEO_DECODE_DPB_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT:
            jdata = "VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT";
            break;
        case VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_VIDEO_ENCODE_DST_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_VIDEO_ENCODE_DST_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_VIDEO_ENCODE_SRC_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_VIDEO_ENCODE_SRC_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_VIDEO_ENCODE_DPB_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_VIDEO_ENCODE_DPB_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
            jdata = "VK_IMAGE_USAGE_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT";
            break;
        case VK_IMAGE_USAGE_INVOCATION_MASK_BIT_HUAWEI:
            jdata = "VK_IMAGE_USAGE_INVOCATION_MASK_BIT_HUAWEI";
            break;
        case VK_IMAGE_USAGE_SAMPLE_WEIGHT_BIT_QCOM:
            jdata = "VK_IMAGE_USAGE_SAMPLE_WEIGHT_BIT_QCOM";
            break;
        case VK_IMAGE_USAGE_SAMPLE_BLOCK_MATCH_BIT_QCOM:
            jdata = "VK_IMAGE_USAGE_SAMPLE_BLOCK_MATCH_BIT_QCOM";
            break;
        case VK_IMAGE_USAGE_TENSOR_ALIASING_BIT_ARM:
            jdata = "VK_IMAGE_USAGE_TENSOR_ALIASING_BIT_ARM";
            break;
        case VK_IMAGE_USAGE_TILE_MEMORY_BIT_QCOM:
            jdata = "VK_IMAGE_USAGE_TILE_MEMORY_BIT_QCOM";
            break;
        case VK_IMAGE_USAGE_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR";
            break;
        case VK_IMAGE_USAGE_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR:
            jdata = "VK_IMAGE_USAGE_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageViewCreateFlagBits& value)
{
    switch (value) {
        case VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DYNAMIC_BIT_EXT:
            jdata = "VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DYNAMIC_BIT_EXT";
            break;
        case VK_IMAGE_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
            jdata = "VK_IMAGE_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT";
            break;
        case VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DEFERRED_BIT_EXT:
            jdata = "VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DEFERRED_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkImageViewType& value)
{
    switch (value) {
        case VK_IMAGE_VIEW_TYPE_1D:
            jdata = "VK_IMAGE_VIEW_TYPE_1D";
            break;
        case VK_IMAGE_VIEW_TYPE_2D:
            jdata = "VK_IMAGE_VIEW_TYPE_2D";
            break;
        case VK_IMAGE_VIEW_TYPE_3D:
            jdata = "VK_IMAGE_VIEW_TYPE_3D";
            break;
        case VK_IMAGE_VIEW_TYPE_CUBE:
            jdata = "VK_IMAGE_VIEW_TYPE_CUBE";
            break;
        case VK_IMAGE_VIEW_TYPE_1D_ARRAY:
            jdata = "VK_IMAGE_VIEW_TYPE_1D_ARRAY";
            break;
        case VK_IMAGE_VIEW_TYPE_2D_ARRAY:
            jdata = "VK_IMAGE_VIEW_TYPE_2D_ARRAY";
            break;
        case VK_IMAGE_VIEW_TYPE_CUBE_ARRAY:
            jdata = "VK_IMAGE_VIEW_TYPE_CUBE_ARRAY";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkIndexType& value)
{
    switch (value) {
        case VK_INDEX_TYPE_UINT16:
            jdata = "VK_INDEX_TYPE_UINT16";
            break;
        case VK_INDEX_TYPE_UINT32:
            jdata = "VK_INDEX_TYPE_UINT32";
            break;
        case VK_INDEX_TYPE_UINT8:
            jdata = "VK_INDEX_TYPE_UINT8";
            break;
        case VK_INDEX_TYPE_NONE_KHR:
            jdata = "VK_INDEX_TYPE_NONE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectCommandsInputModeFlagBitsEXT& value)
{
    switch (value) {
        case VK_INDIRECT_COMMANDS_INPUT_MODE_VULKAN_INDEX_BUFFER_EXT:
            jdata = "VK_INDIRECT_COMMANDS_INPUT_MODE_VULKAN_INDEX_BUFFER_EXT";
            break;
        case VK_INDIRECT_COMMANDS_INPUT_MODE_DXGI_INDEX_BUFFER_EXT:
            jdata = "VK_INDIRECT_COMMANDS_INPUT_MODE_DXGI_INDEX_BUFFER_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectCommandsLayoutUsageFlagBitsEXT& value)
{
    switch (value) {
        case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_EXPLICIT_PREPROCESS_BIT_EXT:
            jdata = "VK_INDIRECT_COMMANDS_LAYOUT_USAGE_EXPLICIT_PREPROCESS_BIT_EXT";
            break;
        case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_EXT:
            jdata = "VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectCommandsLayoutUsageFlagBitsNV& value)
{
    switch (value) {
        case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_EXPLICIT_PREPROCESS_BIT_NV:
            jdata = "VK_INDIRECT_COMMANDS_LAYOUT_USAGE_EXPLICIT_PREPROCESS_BIT_NV";
            break;
        case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_INDEXED_SEQUENCES_BIT_NV:
            jdata = "VK_INDIRECT_COMMANDS_LAYOUT_USAGE_INDEXED_SEQUENCES_BIT_NV";
            break;
        case VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_NV:
            jdata = "VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectCommandsTokenTypeEXT& value)
{
    switch (value) {
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_EXECUTION_SET_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_EXECUTION_SET_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_CONSTANT_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_CONSTANT_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_SEQUENCE_INDEX_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_SEQUENCE_INDEX_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_INDEX_BUFFER_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_INDEX_BUFFER_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_VERTEX_BUFFER_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_VERTEX_BUFFER_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_INDEXED_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_INDEXED_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_INDEXED_COUNT_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_INDEXED_COUNT_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_COUNT_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_COUNT_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DISPATCH_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DISPATCH_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_DATA_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_DATA_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_DATA_SEQUENCE_INDEX_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_DATA_SEQUENCE_INDEX_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_NV_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_NV_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_COUNT_NV_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_COUNT_NV_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_COUNT_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_COUNT_EXT";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_TRACE_RAYS2_EXT:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_TRACE_RAYS2_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectCommandsTokenTypeNV& value)
{
    switch (value) {
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_SHADER_GROUP_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_SHADER_GROUP_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_STATE_FLAGS_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_STATE_FLAGS_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_INDEX_BUFFER_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_INDEX_BUFFER_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_VERTEX_BUFFER_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_VERTEX_BUFFER_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_CONSTANT_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_CONSTANT_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_INDEXED_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_INDEXED_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_TASKS_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_TASKS_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_DATA_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_DATA_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DRAW_MESH_TASKS_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PIPELINE_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_PIPELINE_NV";
            break;
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_DISPATCH_NV:
            jdata = "VK_INDIRECT_COMMANDS_TOKEN_TYPE_DISPATCH_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectExecutionSetInfoTypeEXT& value)
{
    switch (value) {
        case VK_INDIRECT_EXECUTION_SET_INFO_TYPE_PIPELINES_EXT:
            jdata = "VK_INDIRECT_EXECUTION_SET_INFO_TYPE_PIPELINES_EXT";
            break;
        case VK_INDIRECT_EXECUTION_SET_INFO_TYPE_SHADER_OBJECTS_EXT:
            jdata = "VK_INDIRECT_EXECUTION_SET_INFO_TYPE_SHADER_OBJECTS_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkIndirectStateFlagBitsNV& value)
{
    switch (value) {
        case VK_INDIRECT_STATE_FLAG_FRONTFACE_BIT_NV:
            jdata = "VK_INDIRECT_STATE_FLAG_FRONTFACE_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkInstanceCreateFlagBits& value)
{
    switch (value) {
        case VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR:
            jdata = "VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkInternalAllocationType& value)
{
    switch (value) {
        case VK_INTERNAL_ALLOCATION_TYPE_EXECUTABLE:
            jdata = "VK_INTERNAL_ALLOCATION_TYPE_EXECUTABLE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkLatencyMarkerNV& value)
{
    switch (value) {
        case VK_LATENCY_MARKER_SIMULATION_START_NV:
            jdata = "VK_LATENCY_MARKER_SIMULATION_START_NV";
            break;
        case VK_LATENCY_MARKER_SIMULATION_END_NV:
            jdata = "VK_LATENCY_MARKER_SIMULATION_END_NV";
            break;
        case VK_LATENCY_MARKER_RENDERSUBMIT_START_NV:
            jdata = "VK_LATENCY_MARKER_RENDERSUBMIT_START_NV";
            break;
        case VK_LATENCY_MARKER_RENDERSUBMIT_END_NV:
            jdata = "VK_LATENCY_MARKER_RENDERSUBMIT_END_NV";
            break;
        case VK_LATENCY_MARKER_PRESENT_START_NV:
            jdata = "VK_LATENCY_MARKER_PRESENT_START_NV";
            break;
        case VK_LATENCY_MARKER_PRESENT_END_NV:
            jdata = "VK_LATENCY_MARKER_PRESENT_END_NV";
            break;
        case VK_LATENCY_MARKER_INPUT_SAMPLE_NV:
            jdata = "VK_LATENCY_MARKER_INPUT_SAMPLE_NV";
            break;
        case VK_LATENCY_MARKER_TRIGGER_FLASH_NV:
            jdata = "VK_LATENCY_MARKER_TRIGGER_FLASH_NV";
            break;
        case VK_LATENCY_MARKER_OUT_OF_BAND_RENDERSUBMIT_START_NV:
            jdata = "VK_LATENCY_MARKER_OUT_OF_BAND_RENDERSUBMIT_START_NV";
            break;
        case VK_LATENCY_MARKER_OUT_OF_BAND_RENDERSUBMIT_END_NV:
            jdata = "VK_LATENCY_MARKER_OUT_OF_BAND_RENDERSUBMIT_END_NV";
            break;
        case VK_LATENCY_MARKER_OUT_OF_BAND_PRESENT_START_NV:
            jdata = "VK_LATENCY_MARKER_OUT_OF_BAND_PRESENT_START_NV";
            break;
        case VK_LATENCY_MARKER_OUT_OF_BAND_PRESENT_END_NV:
            jdata = "VK_LATENCY_MARKER_OUT_OF_BAND_PRESENT_END_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkLayerSettingTypeEXT& value)
{
    switch (value) {
        case VK_LAYER_SETTING_TYPE_BOOL32_EXT:
            jdata = "VK_LAYER_SETTING_TYPE_BOOL32_EXT";
            break;
        case VK_LAYER_SETTING_TYPE_INT32_EXT:
            jdata = "VK_LAYER_SETTING_TYPE_INT32_EXT";
            break;
        case VK_LAYER_SETTING_TYPE_INT64_EXT:
            jdata = "VK_LAYER_SETTING_TYPE_INT64_EXT";
            break;
        case VK_LAYER_SETTING_TYPE_UINT32_EXT:
            jdata = "VK_LAYER_SETTING_TYPE_UINT32_EXT";
            break;
        case VK_LAYER_SETTING_TYPE_UINT64_EXT:
            jdata = "VK_LAYER_SETTING_TYPE_UINT64_EXT";
            break;
        case VK_LAYER_SETTING_TYPE_FLOAT32_EXT:
            jdata = "VK_LAYER_SETTING_TYPE_FLOAT32_EXT";
            break;
        case VK_LAYER_SETTING_TYPE_FLOAT64_EXT:
            jdata = "VK_LAYER_SETTING_TYPE_FLOAT64_EXT";
            break;
        case VK_LAYER_SETTING_TYPE_STRING_EXT:
            jdata = "VK_LAYER_SETTING_TYPE_STRING_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkLayeredDriverUnderlyingApiMSFT& value)
{
    switch (value) {
        case VK_LAYERED_DRIVER_UNDERLYING_API_NONE_MSFT:
            jdata = "VK_LAYERED_DRIVER_UNDERLYING_API_NONE_MSFT";
            break;
        case VK_LAYERED_DRIVER_UNDERLYING_API_D3D12_MSFT:
            jdata = "VK_LAYERED_DRIVER_UNDERLYING_API_D3D12_MSFT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkLineRasterizationMode& value)
{
    switch (value) {
        case VK_LINE_RASTERIZATION_MODE_DEFAULT:
            jdata = "VK_LINE_RASTERIZATION_MODE_DEFAULT";
            break;
        case VK_LINE_RASTERIZATION_MODE_RECTANGULAR:
            jdata = "VK_LINE_RASTERIZATION_MODE_RECTANGULAR";
            break;
        case VK_LINE_RASTERIZATION_MODE_BRESENHAM:
            jdata = "VK_LINE_RASTERIZATION_MODE_BRESENHAM";
            break;
        case VK_LINE_RASTERIZATION_MODE_RECTANGULAR_SMOOTH:
            jdata = "VK_LINE_RASTERIZATION_MODE_RECTANGULAR_SMOOTH";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkLogicOp& value)
{
    switch (value) {
        case VK_LOGIC_OP_CLEAR:
            jdata = "VK_LOGIC_OP_CLEAR";
            break;
        case VK_LOGIC_OP_AND:
            jdata = "VK_LOGIC_OP_AND";
            break;
        case VK_LOGIC_OP_AND_REVERSE:
            jdata = "VK_LOGIC_OP_AND_REVERSE";
            break;
        case VK_LOGIC_OP_COPY:
            jdata = "VK_LOGIC_OP_COPY";
            break;
        case VK_LOGIC_OP_AND_INVERTED:
            jdata = "VK_LOGIC_OP_AND_INVERTED";
            break;
        case VK_LOGIC_OP_NO_OP:
            jdata = "VK_LOGIC_OP_NO_OP";
            break;
        case VK_LOGIC_OP_XOR:
            jdata = "VK_LOGIC_OP_XOR";
            break;
        case VK_LOGIC_OP_OR:
            jdata = "VK_LOGIC_OP_OR";
            break;
        case VK_LOGIC_OP_NOR:
            jdata = "VK_LOGIC_OP_NOR";
            break;
        case VK_LOGIC_OP_EQUIVALENT:
            jdata = "VK_LOGIC_OP_EQUIVALENT";
            break;
        case VK_LOGIC_OP_INVERT:
            jdata = "VK_LOGIC_OP_INVERT";
            break;
        case VK_LOGIC_OP_OR_REVERSE:
            jdata = "VK_LOGIC_OP_OR_REVERSE";
            break;
        case VK_LOGIC_OP_COPY_INVERTED:
            jdata = "VK_LOGIC_OP_COPY_INVERTED";
            break;
        case VK_LOGIC_OP_OR_INVERTED:
            jdata = "VK_LOGIC_OP_OR_INVERTED";
            break;
        case VK_LOGIC_OP_NAND:
            jdata = "VK_LOGIC_OP_NAND";
            break;
        case VK_LOGIC_OP_SET:
            jdata = "VK_LOGIC_OP_SET";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryAllocateFlagBits& value)
{
    switch (value) {
        case VK_MEMORY_ALLOCATE_DEVICE_MASK_BIT:
            jdata = "VK_MEMORY_ALLOCATE_DEVICE_MASK_BIT";
            break;
        case VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT:
            jdata = "VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT";
            break;
        case VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT:
            jdata = "VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT";
            break;
        case VK_MEMORY_ALLOCATE_ZERO_INITIALIZE_BIT_EXT:
            jdata = "VK_MEMORY_ALLOCATE_ZERO_INITIALIZE_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryHeapFlagBits& value)
{
    switch (value) {
        case VK_MEMORY_HEAP_DEVICE_LOCAL_BIT:
            jdata = "VK_MEMORY_HEAP_DEVICE_LOCAL_BIT";
            break;
        case VK_MEMORY_HEAP_MULTI_INSTANCE_BIT:
            jdata = "VK_MEMORY_HEAP_MULTI_INSTANCE_BIT";
            break;
        case VK_MEMORY_HEAP_TILE_MEMORY_BIT_QCOM:
            jdata = "VK_MEMORY_HEAP_TILE_MEMORY_BIT_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryMapFlagBits& value)
{
    switch (value) {
        case VK_MEMORY_MAP_PLACED_BIT_EXT:
            jdata = "VK_MEMORY_MAP_PLACED_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryOverallocationBehaviorAMD& value)
{
    switch (value) {
        case VK_MEMORY_OVERALLOCATION_BEHAVIOR_DEFAULT_AMD:
            jdata = "VK_MEMORY_OVERALLOCATION_BEHAVIOR_DEFAULT_AMD";
            break;
        case VK_MEMORY_OVERALLOCATION_BEHAVIOR_ALLOWED_AMD:
            jdata = "VK_MEMORY_OVERALLOCATION_BEHAVIOR_ALLOWED_AMD";
            break;
        case VK_MEMORY_OVERALLOCATION_BEHAVIOR_DISALLOWED_AMD:
            jdata = "VK_MEMORY_OVERALLOCATION_BEHAVIOR_DISALLOWED_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryPropertyFlagBits& value)
{
    switch (value) {
        case VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT:
            jdata = "VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT";
            break;
        case VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT:
            jdata = "VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT";
            break;
        case VK_MEMORY_PROPERTY_HOST_COHERENT_BIT:
            jdata = "VK_MEMORY_PROPERTY_HOST_COHERENT_BIT";
            break;
        case VK_MEMORY_PROPERTY_HOST_CACHED_BIT:
            jdata = "VK_MEMORY_PROPERTY_HOST_CACHED_BIT";
            break;
        case VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT:
            jdata = "VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT";
            break;
        case VK_MEMORY_PROPERTY_PROTECTED_BIT:
            jdata = "VK_MEMORY_PROPERTY_PROTECTED_BIT";
            break;
        case VK_MEMORY_PROPERTY_DEVICE_COHERENT_BIT_AMD:
            jdata = "VK_MEMORY_PROPERTY_DEVICE_COHERENT_BIT_AMD";
            break;
        case VK_MEMORY_PROPERTY_DEVICE_UNCACHED_BIT_AMD:
            jdata = "VK_MEMORY_PROPERTY_DEVICE_UNCACHED_BIT_AMD";
            break;
        case VK_MEMORY_PROPERTY_RDMA_CAPABLE_BIT_NV:
            jdata = "VK_MEMORY_PROPERTY_RDMA_CAPABLE_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMemoryUnmapFlagBits& value)
{
    switch (value) {
        case VK_MEMORY_UNMAP_RESERVE_BIT_EXT:
            jdata = "VK_MEMORY_UNMAP_RESERVE_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMicromapCreateFlagBitsEXT& value)
{
    switch (value) {
        case VK_MICROMAP_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_EXT:
            jdata = "VK_MICROMAP_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkMicromapTypeEXT& value)
{
    switch (value) {
        case VK_MICROMAP_TYPE_OPACITY_MICROMAP_EXT:
            jdata = "VK_MICROMAP_TYPE_OPACITY_MICROMAP_EXT";
            break;
        case VK_MICROMAP_TYPE_DISPLACEMENT_MICROMAP_NV:
            jdata = "VK_MICROMAP_TYPE_DISPLACEMENT_MICROMAP_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkNeuralAcceleratorStatisticsModeARM& value)
{
    switch (value) {
        case VK_NEURAL_ACCELERATOR_STATISTICS_MODE_DISABLED_ARM:
            jdata = "VK_NEURAL_ACCELERATOR_STATISTICS_MODE_DISABLED_ARM";
            break;
        case VK_NEURAL_ACCELERATOR_STATISTICS_MODE_STATISTICS0_ARM:
            jdata = "VK_NEURAL_ACCELERATOR_STATISTICS_MODE_STATISTICS0_ARM";
            break;
        case VK_NEURAL_ACCELERATOR_STATISTICS_MODE_STATISTICS1_ARM:
            jdata = "VK_NEURAL_ACCELERATOR_STATISTICS_MODE_STATISTICS1_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkObjectType& value)
{
    switch (value) {
        case VK_OBJECT_TYPE_UNKNOWN:
            jdata = "VK_OBJECT_TYPE_UNKNOWN";
            break;
        case VK_OBJECT_TYPE_INSTANCE:
            jdata = "VK_OBJECT_TYPE_INSTANCE";
            break;
        case VK_OBJECT_TYPE_PHYSICAL_DEVICE:
            jdata = "VK_OBJECT_TYPE_PHYSICAL_DEVICE";
            break;
        case VK_OBJECT_TYPE_DEVICE:
            jdata = "VK_OBJECT_TYPE_DEVICE";
            break;
        case VK_OBJECT_TYPE_QUEUE:
            jdata = "VK_OBJECT_TYPE_QUEUE";
            break;
        case VK_OBJECT_TYPE_SEMAPHORE:
            jdata = "VK_OBJECT_TYPE_SEMAPHORE";
            break;
        case VK_OBJECT_TYPE_COMMAND_BUFFER:
            jdata = "VK_OBJECT_TYPE_COMMAND_BUFFER";
            break;
        case VK_OBJECT_TYPE_FENCE:
            jdata = "VK_OBJECT_TYPE_FENCE";
            break;
        case VK_OBJECT_TYPE_DEVICE_MEMORY:
            jdata = "VK_OBJECT_TYPE_DEVICE_MEMORY";
            break;
        case VK_OBJECT_TYPE_BUFFER:
            jdata = "VK_OBJECT_TYPE_BUFFER";
            break;
        case VK_OBJECT_TYPE_IMAGE:
            jdata = "VK_OBJECT_TYPE_IMAGE";
            break;
        case VK_OBJECT_TYPE_EVENT:
            jdata = "VK_OBJECT_TYPE_EVENT";
            break;
        case VK_OBJECT_TYPE_QUERY_POOL:
            jdata = "VK_OBJECT_TYPE_QUERY_POOL";
            break;
        case VK_OBJECT_TYPE_BUFFER_VIEW:
            jdata = "VK_OBJECT_TYPE_BUFFER_VIEW";
            break;
        case VK_OBJECT_TYPE_IMAGE_VIEW:
            jdata = "VK_OBJECT_TYPE_IMAGE_VIEW";
            break;
        case VK_OBJECT_TYPE_SHADER_MODULE:
            jdata = "VK_OBJECT_TYPE_SHADER_MODULE";
            break;
        case VK_OBJECT_TYPE_PIPELINE_CACHE:
            jdata = "VK_OBJECT_TYPE_PIPELINE_CACHE";
            break;
        case VK_OBJECT_TYPE_PIPELINE_LAYOUT:
            jdata = "VK_OBJECT_TYPE_PIPELINE_LAYOUT";
            break;
        case VK_OBJECT_TYPE_RENDER_PASS:
            jdata = "VK_OBJECT_TYPE_RENDER_PASS";
            break;
        case VK_OBJECT_TYPE_PIPELINE:
            jdata = "VK_OBJECT_TYPE_PIPELINE";
            break;
        case VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT:
            jdata = "VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT";
            break;
        case VK_OBJECT_TYPE_SAMPLER:
            jdata = "VK_OBJECT_TYPE_SAMPLER";
            break;
        case VK_OBJECT_TYPE_DESCRIPTOR_POOL:
            jdata = "VK_OBJECT_TYPE_DESCRIPTOR_POOL";
            break;
        case VK_OBJECT_TYPE_DESCRIPTOR_SET:
            jdata = "VK_OBJECT_TYPE_DESCRIPTOR_SET";
            break;
        case VK_OBJECT_TYPE_FRAMEBUFFER:
            jdata = "VK_OBJECT_TYPE_FRAMEBUFFER";
            break;
        case VK_OBJECT_TYPE_COMMAND_POOL:
            jdata = "VK_OBJECT_TYPE_COMMAND_POOL";
            break;
        case VK_OBJECT_TYPE_DESCRIPTOR_UPDATE_TEMPLATE:
            jdata = "VK_OBJECT_TYPE_DESCRIPTOR_UPDATE_TEMPLATE";
            break;
        case VK_OBJECT_TYPE_SAMPLER_YCBCR_CONVERSION:
            jdata = "VK_OBJECT_TYPE_SAMPLER_YCBCR_CONVERSION";
            break;
        case VK_OBJECT_TYPE_PRIVATE_DATA_SLOT:
            jdata = "VK_OBJECT_TYPE_PRIVATE_DATA_SLOT";
            break;
        case VK_OBJECT_TYPE_SURFACE_KHR:
            jdata = "VK_OBJECT_TYPE_SURFACE_KHR";
            break;
        case VK_OBJECT_TYPE_SWAPCHAIN_KHR:
            jdata = "VK_OBJECT_TYPE_SWAPCHAIN_KHR";
            break;
        case VK_OBJECT_TYPE_DISPLAY_KHR:
            jdata = "VK_OBJECT_TYPE_DISPLAY_KHR";
            break;
        case VK_OBJECT_TYPE_DISPLAY_MODE_KHR:
            jdata = "VK_OBJECT_TYPE_DISPLAY_MODE_KHR";
            break;
        case VK_OBJECT_TYPE_DEBUG_REPORT_CALLBACK_EXT:
            jdata = "VK_OBJECT_TYPE_DEBUG_REPORT_CALLBACK_EXT";
            break;
        case VK_OBJECT_TYPE_VIDEO_SESSION_KHR:
            jdata = "VK_OBJECT_TYPE_VIDEO_SESSION_KHR";
            break;
        case VK_OBJECT_TYPE_VIDEO_SESSION_PARAMETERS_KHR:
            jdata = "VK_OBJECT_TYPE_VIDEO_SESSION_PARAMETERS_KHR";
            break;
        case VK_OBJECT_TYPE_CU_MODULE_NVX:
            jdata = "VK_OBJECT_TYPE_CU_MODULE_NVX";
            break;
        case VK_OBJECT_TYPE_CU_FUNCTION_NVX:
            jdata = "VK_OBJECT_TYPE_CU_FUNCTION_NVX";
            break;
        case VK_OBJECT_TYPE_DEBUG_UTILS_MESSENGER_EXT:
            jdata = "VK_OBJECT_TYPE_DEBUG_UTILS_MESSENGER_EXT";
            break;
        case VK_OBJECT_TYPE_GPA_SESSION_AMD:
            jdata = "VK_OBJECT_TYPE_GPA_SESSION_AMD";
            break;
        case VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_KHR:
            jdata = "VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_KHR";
            break;
        case VK_OBJECT_TYPE_VALIDATION_CACHE_EXT:
            jdata = "VK_OBJECT_TYPE_VALIDATION_CACHE_EXT";
            break;
        case VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_NV:
            jdata = "VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_NV";
            break;
        case VK_OBJECT_TYPE_PERFORMANCE_CONFIGURATION_INTEL:
            jdata = "VK_OBJECT_TYPE_PERFORMANCE_CONFIGURATION_INTEL";
            break;
        case VK_OBJECT_TYPE_DEFERRED_OPERATION_KHR:
            jdata = "VK_OBJECT_TYPE_DEFERRED_OPERATION_KHR";
            break;
        case VK_OBJECT_TYPE_INDIRECT_COMMANDS_LAYOUT_NV:
            jdata = "VK_OBJECT_TYPE_INDIRECT_COMMANDS_LAYOUT_NV";
            break;
        case VK_OBJECT_TYPE_CUDA_MODULE_NV:
            jdata = "VK_OBJECT_TYPE_CUDA_MODULE_NV";
            break;
        case VK_OBJECT_TYPE_CUDA_FUNCTION_NV:
            jdata = "VK_OBJECT_TYPE_CUDA_FUNCTION_NV";
            break;
        case VK_OBJECT_TYPE_BUFFER_COLLECTION_FUCHSIA:
            jdata = "VK_OBJECT_TYPE_BUFFER_COLLECTION_FUCHSIA";
            break;
        case VK_OBJECT_TYPE_MICROMAP_EXT:
            jdata = "VK_OBJECT_TYPE_MICROMAP_EXT";
            break;
        case VK_OBJECT_TYPE_TENSOR_ARM:
            jdata = "VK_OBJECT_TYPE_TENSOR_ARM";
            break;
        case VK_OBJECT_TYPE_TENSOR_VIEW_ARM:
            jdata = "VK_OBJECT_TYPE_TENSOR_VIEW_ARM";
            break;
        case VK_OBJECT_TYPE_OPTICAL_FLOW_SESSION_NV:
            jdata = "VK_OBJECT_TYPE_OPTICAL_FLOW_SESSION_NV";
            break;
        case VK_OBJECT_TYPE_SHADER_EXT:
            jdata = "VK_OBJECT_TYPE_SHADER_EXT";
            break;
        case VK_OBJECT_TYPE_PIPELINE_BINARY_KHR:
            jdata = "VK_OBJECT_TYPE_PIPELINE_BINARY_KHR";
            break;
        case VK_OBJECT_TYPE_DATA_GRAPH_PIPELINE_SESSION_ARM:
            jdata = "VK_OBJECT_TYPE_DATA_GRAPH_PIPELINE_SESSION_ARM";
            break;
        case VK_OBJECT_TYPE_EXTERNAL_COMPUTE_QUEUE_NV:
            jdata = "VK_OBJECT_TYPE_EXTERNAL_COMPUTE_QUEUE_NV";
            break;
        case VK_OBJECT_TYPE_INDIRECT_COMMANDS_LAYOUT_EXT:
            jdata = "VK_OBJECT_TYPE_INDIRECT_COMMANDS_LAYOUT_EXT";
            break;
        case VK_OBJECT_TYPE_INDIRECT_EXECUTION_SET_EXT:
            jdata = "VK_OBJECT_TYPE_INDIRECT_EXECUTION_SET_EXT";
            break;
        case VK_OBJECT_TYPE_SHADER_INSTRUMENTATION_ARM:
            jdata = "VK_OBJECT_TYPE_SHADER_INSTRUMENTATION_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOpacityMicromapFormatKHR& value)
{
    switch (value) {
        case VK_OPACITY_MICROMAP_FORMAT_2_STATE_KHR:
            jdata = "VK_OPACITY_MICROMAP_FORMAT_2_STATE_KHR";
            break;
        case VK_OPACITY_MICROMAP_FORMAT_4_STATE_KHR:
            jdata = "VK_OPACITY_MICROMAP_FORMAT_4_STATE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOpacityMicromapSpecialIndexKHR& value)
{
    switch (value) {
        case VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_TRANSPARENT_KHR:
            jdata = "VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_TRANSPARENT_KHR";
            break;
        case VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_OPAQUE_KHR:
            jdata = "VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_OPAQUE_KHR";
            break;
        case VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_UNKNOWN_TRANSPARENT_KHR:
            jdata = "VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_UNKNOWN_TRANSPARENT_KHR";
            break;
        case VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_UNKNOWN_OPAQUE_KHR:
            jdata = "VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_UNKNOWN_OPAQUE_KHR";
            break;
        case VK_OPACITY_MICROMAP_SPECIAL_INDEX_CLUSTER_GEOMETRY_DISABLE_OPACITY_MICROMAP_NV:
            jdata = "VK_OPACITY_MICROMAP_SPECIAL_INDEX_CLUSTER_GEOMETRY_DISABLE_OPACITY_MICROMAP_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowExecuteFlagBitsNV& value)
{
    switch (value) {
        case VK_OPTICAL_FLOW_EXECUTE_DISABLE_TEMPORAL_HINTS_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_EXECUTE_DISABLE_TEMPORAL_HINTS_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowGridSizeFlagBitsNV& value)
{
    switch (value) {
        case VK_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_NV:
            jdata = "VK_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_NV";
            break;
        case VK_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowPerformanceLevelNV& value)
{
    switch (value) {
        case VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_UNKNOWN_NV:
            jdata = "VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_UNKNOWN_NV";
            break;
        case VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_SLOW_NV:
            jdata = "VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_SLOW_NV";
            break;
        case VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_MEDIUM_NV:
            jdata = "VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_MEDIUM_NV";
            break;
        case VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_FAST_NV:
            jdata = "VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_FAST_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowSessionBindingPointNV& value)
{
    switch (value) {
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_UNKNOWN_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_UNKNOWN_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_INPUT_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_INPUT_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_REFERENCE_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_REFERENCE_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_HINT_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_HINT_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_FLOW_VECTOR_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_FLOW_VECTOR_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_BACKWARD_FLOW_VECTOR_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_BACKWARD_FLOW_VECTOR_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_COST_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_COST_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_BACKWARD_COST_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_BACKWARD_COST_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_BINDING_POINT_GLOBAL_FLOW_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_BINDING_POINT_GLOBAL_FLOW_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowSessionCreateFlagBitsNV& value)
{
    switch (value) {
        case VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_HINT_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_HINT_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_COST_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_COST_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_GLOBAL_FLOW_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_GLOBAL_FLOW_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_CREATE_ALLOW_REGIONS_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_CREATE_ALLOW_REGIONS_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_SESSION_CREATE_BOTH_DIRECTIONS_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_SESSION_CREATE_BOTH_DIRECTIONS_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOpticalFlowUsageFlagBitsNV& value)
{
    switch (value) {
        case VK_OPTICAL_FLOW_USAGE_UNKNOWN_NV:
            jdata = "VK_OPTICAL_FLOW_USAGE_UNKNOWN_NV";
            break;
        case VK_OPTICAL_FLOW_USAGE_INPUT_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_USAGE_INPUT_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_USAGE_OUTPUT_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_USAGE_OUTPUT_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_USAGE_HINT_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_USAGE_HINT_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_USAGE_COST_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_USAGE_COST_BIT_NV";
            break;
        case VK_OPTICAL_FLOW_USAGE_GLOBAL_FLOW_BIT_NV:
            jdata = "VK_OPTICAL_FLOW_USAGE_GLOBAL_FLOW_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkOutOfBandQueueTypeNV& value)
{
    switch (value) {
        case VK_OUT_OF_BAND_QUEUE_TYPE_RENDER_NV:
            jdata = "VK_OUT_OF_BAND_QUEUE_TYPE_RENDER_NV";
            break;
        case VK_OUT_OF_BAND_QUEUE_TYPE_PRESENT_NV:
            jdata = "VK_OUT_OF_BAND_QUEUE_TYPE_PRESENT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPartitionedAccelerationStructureInstanceFlagBitsNV& value)
{
    switch (value) {
        case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_TRIANGLE_FACING_CULL_DISABLE_BIT_NV:
            jdata = "VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_TRIANGLE_FACING_CULL_DISABLE_BIT_NV";
            break;
        case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_TRIANGLE_FLIP_FACING_BIT_NV:
            jdata = "VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_TRIANGLE_FLIP_FACING_BIT_NV";
            break;
        case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_FORCE_OPAQUE_BIT_NV:
            jdata = "VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_FORCE_OPAQUE_BIT_NV";
            break;
        case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_FORCE_NO_OPAQUE_BIT_NV:
            jdata = "VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_FORCE_NO_OPAQUE_BIT_NV";
            break;
        case VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_ENABLE_EXPLICIT_BOUNDING_BOX_NV:
            jdata = "VK_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCE_FLAG_ENABLE_EXPLICIT_BOUNDING_BOX_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPartitionedAccelerationStructureOpTypeNV& value)
{
    switch (value) {
        case VK_PARTITIONED_ACCELERATION_STRUCTURE_OP_TYPE_WRITE_INSTANCE_NV:
            jdata = "VK_PARTITIONED_ACCELERATION_STRUCTURE_OP_TYPE_WRITE_INSTANCE_NV";
            break;
        case VK_PARTITIONED_ACCELERATION_STRUCTURE_OP_TYPE_UPDATE_INSTANCE_NV:
            jdata = "VK_PARTITIONED_ACCELERATION_STRUCTURE_OP_TYPE_UPDATE_INSTANCE_NV";
            break;
        case VK_PARTITIONED_ACCELERATION_STRUCTURE_OP_TYPE_WRITE_PARTITION_TRANSLATION_NV:
            jdata = "VK_PARTITIONED_ACCELERATION_STRUCTURE_OP_TYPE_WRITE_PARTITION_TRANSLATION_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPastPresentationTimingFlagBitsEXT& value)
{
    switch (value) {
        case VK_PAST_PRESENTATION_TIMING_ALLOW_PARTIAL_RESULTS_BIT_EXT:
            jdata = "VK_PAST_PRESENTATION_TIMING_ALLOW_PARTIAL_RESULTS_BIT_EXT";
            break;
        case VK_PAST_PRESENTATION_TIMING_ALLOW_OUT_OF_ORDER_RESULTS_BIT_EXT:
            jdata = "VK_PAST_PRESENTATION_TIMING_ALLOW_OUT_OF_ORDER_RESULTS_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPeerMemoryFeatureFlagBits& value)
{
    switch (value) {
        case VK_PEER_MEMORY_FEATURE_COPY_SRC_BIT:
            jdata = "VK_PEER_MEMORY_FEATURE_COPY_SRC_BIT";
            break;
        case VK_PEER_MEMORY_FEATURE_COPY_DST_BIT:
            jdata = "VK_PEER_MEMORY_FEATURE_COPY_DST_BIT";
            break;
        case VK_PEER_MEMORY_FEATURE_GENERIC_SRC_BIT:
            jdata = "VK_PEER_MEMORY_FEATURE_GENERIC_SRC_BIT";
            break;
        case VK_PEER_MEMORY_FEATURE_GENERIC_DST_BIT:
            jdata = "VK_PEER_MEMORY_FEATURE_GENERIC_DST_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerfHintTypeQCOM& value)
{
    switch (value) {
        case VK_PERF_HINT_TYPE_DEFAULT_QCOM:
            jdata = "VK_PERF_HINT_TYPE_DEFAULT_QCOM";
            break;
        case VK_PERF_HINT_TYPE_FREQUENCY_MIN_QCOM:
            jdata = "VK_PERF_HINT_TYPE_FREQUENCY_MIN_QCOM";
            break;
        case VK_PERF_HINT_TYPE_FREQUENCY_MAX_QCOM:
            jdata = "VK_PERF_HINT_TYPE_FREQUENCY_MAX_QCOM";
            break;
        case VK_PERF_HINT_TYPE_FREQUENCY_SCALED_QCOM:
            jdata = "VK_PERF_HINT_TYPE_FREQUENCY_SCALED_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceConfigurationTypeINTEL& value)
{
    switch (value) {
        case VK_PERFORMANCE_CONFIGURATION_TYPE_COMMAND_QUEUE_METRICS_DISCOVERY_ACTIVATED_INTEL:
            jdata = "VK_PERFORMANCE_CONFIGURATION_TYPE_COMMAND_QUEUE_METRICS_DISCOVERY_ACTIVATED_INTEL";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceCounterDescriptionFlagBitsKHR& value)
{
    switch (value) {
        case VK_PERFORMANCE_COUNTER_DESCRIPTION_PERFORMANCE_IMPACTING_BIT_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_DESCRIPTION_PERFORMANCE_IMPACTING_BIT_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_DESCRIPTION_CONCURRENTLY_IMPACTED_BIT_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_DESCRIPTION_CONCURRENTLY_IMPACTED_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceCounterScopeKHR& value)
{
    switch (value) {
        case VK_PERFORMANCE_COUNTER_SCOPE_COMMAND_BUFFER_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_SCOPE_COMMAND_BUFFER_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_SCOPE_RENDER_PASS_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_SCOPE_RENDER_PASS_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_SCOPE_COMMAND_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_SCOPE_COMMAND_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceCounterStorageKHR& value)
{
    switch (value) {
        case VK_PERFORMANCE_COUNTER_STORAGE_INT32_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_STORAGE_INT32_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_STORAGE_INT64_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_STORAGE_INT64_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_STORAGE_UINT32_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_STORAGE_UINT32_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_STORAGE_UINT64_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_STORAGE_UINT64_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_STORAGE_FLOAT32_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_STORAGE_FLOAT32_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_STORAGE_FLOAT64_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_STORAGE_FLOAT64_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceCounterUnitKHR& value)
{
    switch (value) {
        case VK_PERFORMANCE_COUNTER_UNIT_GENERIC_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_GENERIC_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_PERCENTAGE_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_PERCENTAGE_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_NANOSECONDS_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_NANOSECONDS_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_BYTES_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_BYTES_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_BYTES_PER_SECOND_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_BYTES_PER_SECOND_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_KELVIN_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_KELVIN_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_WATTS_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_WATTS_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_VOLTS_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_VOLTS_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_AMPS_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_AMPS_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_HERTZ_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_HERTZ_KHR";
            break;
        case VK_PERFORMANCE_COUNTER_UNIT_CYCLES_KHR:
            jdata = "VK_PERFORMANCE_COUNTER_UNIT_CYCLES_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceOverrideTypeINTEL& value)
{
    switch (value) {
        case VK_PERFORMANCE_OVERRIDE_TYPE_NULL_HARDWARE_INTEL:
            jdata = "VK_PERFORMANCE_OVERRIDE_TYPE_NULL_HARDWARE_INTEL";
            break;
        case VK_PERFORMANCE_OVERRIDE_TYPE_FLUSH_GPU_CACHES_INTEL:
            jdata = "VK_PERFORMANCE_OVERRIDE_TYPE_FLUSH_GPU_CACHES_INTEL";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceParameterTypeINTEL& value)
{
    switch (value) {
        case VK_PERFORMANCE_PARAMETER_TYPE_HW_COUNTERS_SUPPORTED_INTEL:
            jdata = "VK_PERFORMANCE_PARAMETER_TYPE_HW_COUNTERS_SUPPORTED_INTEL";
            break;
        case VK_PERFORMANCE_PARAMETER_TYPE_STREAM_MARKER_VALID_BITS_INTEL:
            jdata = "VK_PERFORMANCE_PARAMETER_TYPE_STREAM_MARKER_VALID_BITS_INTEL";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPerformanceValueTypeINTEL& value)
{
    switch (value) {
        case VK_PERFORMANCE_VALUE_TYPE_UINT32_INTEL:
            jdata = "VK_PERFORMANCE_VALUE_TYPE_UINT32_INTEL";
            break;
        case VK_PERFORMANCE_VALUE_TYPE_UINT64_INTEL:
            jdata = "VK_PERFORMANCE_VALUE_TYPE_UINT64_INTEL";
            break;
        case VK_PERFORMANCE_VALUE_TYPE_FLOAT_INTEL:
            jdata = "VK_PERFORMANCE_VALUE_TYPE_FLOAT_INTEL";
            break;
        case VK_PERFORMANCE_VALUE_TYPE_BOOL_INTEL:
            jdata = "VK_PERFORMANCE_VALUE_TYPE_BOOL_INTEL";
            break;
        case VK_PERFORMANCE_VALUE_TYPE_STRING_INTEL:
            jdata = "VK_PERFORMANCE_VALUE_TYPE_STRING_INTEL";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPhysicalDeviceDataGraphOperationTypeARM& value)
{
    switch (value) {
        case VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_SPIRV_EXTENDED_INSTRUCTION_SET_ARM:
            jdata = "VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_SPIRV_EXTENDED_INSTRUCTION_SET_ARM";
            break;
        case VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_NEURAL_MODEL_QCOM:
            jdata = "VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_NEURAL_MODEL_QCOM";
            break;
        case VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_BUILTIN_MODEL_QCOM:
            jdata = "VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_BUILTIN_MODEL_QCOM";
            break;
        case VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_OPTICAL_FLOW_ARM:
            jdata = "VK_PHYSICAL_DEVICE_DATA_GRAPH_OPERATION_TYPE_OPTICAL_FLOW_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPhysicalDeviceDataGraphProcessingEngineTypeARM& value)
{
    switch (value) {
        case VK_PHYSICAL_DEVICE_DATA_GRAPH_PROCESSING_ENGINE_TYPE_DEFAULT_ARM:
            jdata = "VK_PHYSICAL_DEVICE_DATA_GRAPH_PROCESSING_ENGINE_TYPE_DEFAULT_ARM";
            break;
        case VK_PHYSICAL_DEVICE_DATA_GRAPH_PROCESSING_ENGINE_TYPE_NEURAL_QCOM:
            jdata = "VK_PHYSICAL_DEVICE_DATA_GRAPH_PROCESSING_ENGINE_TYPE_NEURAL_QCOM";
            break;
        case VK_PHYSICAL_DEVICE_DATA_GRAPH_PROCESSING_ENGINE_TYPE_COMPUTE_QCOM:
            jdata = "VK_PHYSICAL_DEVICE_DATA_GRAPH_PROCESSING_ENGINE_TYPE_COMPUTE_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPhysicalDeviceLayeredApiKHR& value)
{
    switch (value) {
        case VK_PHYSICAL_DEVICE_LAYERED_API_VULKAN_KHR:
            jdata = "VK_PHYSICAL_DEVICE_LAYERED_API_VULKAN_KHR";
            break;
        case VK_PHYSICAL_DEVICE_LAYERED_API_D3D12_KHR:
            jdata = "VK_PHYSICAL_DEVICE_LAYERED_API_D3D12_KHR";
            break;
        case VK_PHYSICAL_DEVICE_LAYERED_API_METAL_KHR:
            jdata = "VK_PHYSICAL_DEVICE_LAYERED_API_METAL_KHR";
            break;
        case VK_PHYSICAL_DEVICE_LAYERED_API_OPENGL_KHR:
            jdata = "VK_PHYSICAL_DEVICE_LAYERED_API_OPENGL_KHR";
            break;
        case VK_PHYSICAL_DEVICE_LAYERED_API_OPENGLES_KHR:
            jdata = "VK_PHYSICAL_DEVICE_LAYERED_API_OPENGLES_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPhysicalDeviceType& value)
{
    switch (value) {
        case VK_PHYSICAL_DEVICE_TYPE_OTHER:
            jdata = "VK_PHYSICAL_DEVICE_TYPE_OTHER";
            break;
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            jdata = "VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU";
            break;
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
            jdata = "VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU";
            break;
        case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
            jdata = "VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU";
            break;
        case VK_PHYSICAL_DEVICE_TYPE_CPU:
            jdata = "VK_PHYSICAL_DEVICE_TYPE_CPU";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineBindPoint& value)
{
    switch (value) {
        case VK_PIPELINE_BIND_POINT_GRAPHICS:
            jdata = "VK_PIPELINE_BIND_POINT_GRAPHICS";
            break;
        case VK_PIPELINE_BIND_POINT_COMPUTE:
            jdata = "VK_PIPELINE_BIND_POINT_COMPUTE";
            break;
        case VK_PIPELINE_BIND_POINT_EXECUTION_GRAPH_AMDX:
            jdata = "VK_PIPELINE_BIND_POINT_EXECUTION_GRAPH_AMDX";
            break;
        case VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR:
            jdata = "VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR";
            break;
        case VK_PIPELINE_BIND_POINT_SUBPASS_SHADING_HUAWEI:
            jdata = "VK_PIPELINE_BIND_POINT_SUBPASS_SHADING_HUAWEI";
            break;
        case VK_PIPELINE_BIND_POINT_DATA_GRAPH_ARM:
            jdata = "VK_PIPELINE_BIND_POINT_DATA_GRAPH_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCacheCreateFlagBits& value)
{
    switch (value) {
        case VK_PIPELINE_CACHE_CREATE_EXTERNALLY_SYNCHRONIZED_BIT:
            jdata = "VK_PIPELINE_CACHE_CREATE_EXTERNALLY_SYNCHRONIZED_BIT";
            break;
        case VK_PIPELINE_CACHE_CREATE_INTERNALLY_SYNCHRONIZED_MERGE_BIT_KHR:
            jdata = "VK_PIPELINE_CACHE_CREATE_INTERNALLY_SYNCHRONIZED_MERGE_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCacheHeaderVersion& value)
{
    switch (value) {
        case VK_PIPELINE_CACHE_HEADER_VERSION_ONE:
            jdata = "VK_PIPELINE_CACHE_HEADER_VERSION_ONE";
            break;
        case VK_PIPELINE_CACHE_HEADER_VERSION_DATA_GRAPH_QCOM:
            jdata = "VK_PIPELINE_CACHE_HEADER_VERSION_DATA_GRAPH_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineColorBlendStateCreateFlagBits& value)
{
    switch (value) {
        case VK_PIPELINE_COLOR_BLEND_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_BIT_EXT:
            jdata = "VK_PIPELINE_COLOR_BLEND_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCompilerControlFlagBitsAMD& value)
{
    jdata = gfxrecon::decode::to_hex_fixed_width(value);
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCreateFlagBits& value)
{
    switch (value) {
        case VK_PIPELINE_CREATE_DISABLE_OPTIMIZATION_BIT:
            jdata = "VK_PIPELINE_CREATE_DISABLE_OPTIMIZATION_BIT";
            break;
        case VK_PIPELINE_CREATE_ALLOW_DERIVATIVES_BIT:
            jdata = "VK_PIPELINE_CREATE_ALLOW_DERIVATIVES_BIT";
            break;
        case VK_PIPELINE_CREATE_DERIVATIVE_BIT:
            jdata = "VK_PIPELINE_CREATE_DERIVATIVE_BIT";
            break;
        case VK_PIPELINE_CREATE_DISPATCH_BASE_BIT:
            jdata = "VK_PIPELINE_CREATE_DISPATCH_BASE_BIT";
            break;
        case VK_PIPELINE_CREATE_VIEW_INDEX_FROM_DEVICE_INDEX_BIT:
            jdata = "VK_PIPELINE_CREATE_VIEW_INDEX_FROM_DEVICE_INDEX_BIT";
            break;
        case VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT:
            jdata = "VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT";
            break;
        case VK_PIPELINE_CREATE_EARLY_RETURN_ON_FAILURE_BIT:
            jdata = "VK_PIPELINE_CREATE_EARLY_RETURN_ON_FAILURE_BIT";
            break;
        case VK_PIPELINE_CREATE_NO_PROTECTED_ACCESS_BIT:
            jdata = "VK_PIPELINE_CREATE_NO_PROTECTED_ACCESS_BIT";
            break;
        case VK_PIPELINE_CREATE_PROTECTED_ACCESS_ONLY_BIT:
            jdata = "VK_PIPELINE_CREATE_PROTECTED_ACCESS_ONLY_BIT";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_SKIP_AABBS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_SKIP_AABBS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_DEFER_COMPILE_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_DEFER_COMPILE_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_INDIRECT_BINDABLE_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_INDIRECT_BINDABLE_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_LIBRARY_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_LIBRARY_BIT_KHR";
            break;
        case VK_PIPELINE_CREATE_DESCRIPTOR_BUFFER_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_DESCRIPTOR_BUFFER_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_LINK_TIME_OPTIMIZATION_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_LINK_TIME_OPTIMIZATION_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_ALLOW_MOTION_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_ALLOW_MOTION_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT:
            jdata = "VK_PIPELINE_CREATE_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV";
            break;
        case VK_PIPELINE_CREATE_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR:
            jdata = "VK_PIPELINE_CREATE_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineCreationFeedbackFlagBits& value)
{
    switch (value) {
        case VK_PIPELINE_CREATION_FEEDBACK_VALID_BIT:
            jdata = "VK_PIPELINE_CREATION_FEEDBACK_VALID_BIT";
            break;
        case VK_PIPELINE_CREATION_FEEDBACK_APPLICATION_PIPELINE_CACHE_HIT_BIT:
            jdata = "VK_PIPELINE_CREATION_FEEDBACK_APPLICATION_PIPELINE_CACHE_HIT_BIT";
            break;
        case VK_PIPELINE_CREATION_FEEDBACK_BASE_PIPELINE_ACCELERATION_BIT:
            jdata = "VK_PIPELINE_CREATION_FEEDBACK_BASE_PIPELINE_ACCELERATION_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineDepthStencilStateCreateFlagBits& value)
{
    switch (value) {
        case VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT:
            jdata = "VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT";
            break;
        case VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT:
            jdata = "VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineExecutableStatisticFormatKHR& value)
{
    switch (value) {
        case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_BOOL32_KHR:
            jdata = "VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_BOOL32_KHR";
            break;
        case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_INT64_KHR:
            jdata = "VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_INT64_KHR";
            break;
        case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_UINT64_KHR:
            jdata = "VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_UINT64_KHR";
            break;
        case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_FLOAT64_KHR:
            jdata = "VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_FLOAT64_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineLayoutCreateFlagBits& value)
{
    switch (value) {
        case VK_PIPELINE_LAYOUT_CREATE_INDEPENDENT_SETS_BIT_EXT:
            jdata = "VK_PIPELINE_LAYOUT_CREATE_INDEPENDENT_SETS_BIT_EXT";
            break;
        case VK_PIPELINE_LAYOUT_CREATE_NO_TASK_SHADER_BIT_KHR:
            jdata = "VK_PIPELINE_LAYOUT_CREATE_NO_TASK_SHADER_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineRobustnessBufferBehavior& value)
{
    switch (value) {
        case VK_PIPELINE_ROBUSTNESS_BUFFER_BEHAVIOR_DEVICE_DEFAULT:
            jdata = "VK_PIPELINE_ROBUSTNESS_BUFFER_BEHAVIOR_DEVICE_DEFAULT";
            break;
        case VK_PIPELINE_ROBUSTNESS_BUFFER_BEHAVIOR_DISABLED:
            jdata = "VK_PIPELINE_ROBUSTNESS_BUFFER_BEHAVIOR_DISABLED";
            break;
        case VK_PIPELINE_ROBUSTNESS_BUFFER_BEHAVIOR_ROBUST_BUFFER_ACCESS:
            jdata = "VK_PIPELINE_ROBUSTNESS_BUFFER_BEHAVIOR_ROBUST_BUFFER_ACCESS";
            break;
        case VK_PIPELINE_ROBUSTNESS_BUFFER_BEHAVIOR_ROBUST_BUFFER_ACCESS_2:
            jdata = "VK_PIPELINE_ROBUSTNESS_BUFFER_BEHAVIOR_ROBUST_BUFFER_ACCESS_2";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineRobustnessImageBehavior& value)
{
    switch (value) {
        case VK_PIPELINE_ROBUSTNESS_IMAGE_BEHAVIOR_DEVICE_DEFAULT:
            jdata = "VK_PIPELINE_ROBUSTNESS_IMAGE_BEHAVIOR_DEVICE_DEFAULT";
            break;
        case VK_PIPELINE_ROBUSTNESS_IMAGE_BEHAVIOR_DISABLED:
            jdata = "VK_PIPELINE_ROBUSTNESS_IMAGE_BEHAVIOR_DISABLED";
            break;
        case VK_PIPELINE_ROBUSTNESS_IMAGE_BEHAVIOR_ROBUST_IMAGE_ACCESS:
            jdata = "VK_PIPELINE_ROBUSTNESS_IMAGE_BEHAVIOR_ROBUST_IMAGE_ACCESS";
            break;
        case VK_PIPELINE_ROBUSTNESS_IMAGE_BEHAVIOR_ROBUST_IMAGE_ACCESS_2:
            jdata = "VK_PIPELINE_ROBUSTNESS_IMAGE_BEHAVIOR_ROBUST_IMAGE_ACCESS_2";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineShaderStageCreateFlagBits& value)
{
    switch (value) {
        case VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT:
            jdata = "VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT";
            break;
        case VK_PIPELINE_SHADER_STAGE_CREATE_REQUIRE_FULL_SUBGROUPS_BIT:
            jdata = "VK_PIPELINE_SHADER_STAGE_CREATE_REQUIRE_FULL_SUBGROUPS_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPipelineStageFlagBits& value)
{
    switch (value) {
        case VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT:
            jdata = "VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT";
            break;
        case VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT:
            jdata = "VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT";
            break;
        case VK_PIPELINE_STAGE_VERTEX_INPUT_BIT:
            jdata = "VK_PIPELINE_STAGE_VERTEX_INPUT_BIT";
            break;
        case VK_PIPELINE_STAGE_VERTEX_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_VERTEX_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_TESSELLATION_CONTROL_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_TESSELLATION_CONTROL_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_TESSELLATION_EVALUATION_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_TESSELLATION_EVALUATION_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_GEOMETRY_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_GEOMETRY_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT:
            jdata = "VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT";
            break;
        case VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT:
            jdata = "VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT";
            break;
        case VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT:
            jdata = "VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT";
            break;
        case VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT:
            jdata = "VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT";
            break;
        case VK_PIPELINE_STAGE_TRANSFER_BIT:
            jdata = "VK_PIPELINE_STAGE_TRANSFER_BIT";
            break;
        case VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT:
            jdata = "VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT";
            break;
        case VK_PIPELINE_STAGE_HOST_BIT:
            jdata = "VK_PIPELINE_STAGE_HOST_BIT";
            break;
        case VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT:
            jdata = "VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT";
            break;
        case VK_PIPELINE_STAGE_ALL_COMMANDS_BIT:
            jdata = "VK_PIPELINE_STAGE_ALL_COMMANDS_BIT";
            break;
        case VK_PIPELINE_STAGE_NONE:
            jdata = "VK_PIPELINE_STAGE_NONE";
            break;
        case VK_PIPELINE_STAGE_TRANSFORM_FEEDBACK_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_TRANSFORM_FEEDBACK_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_CONDITIONAL_RENDERING_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_CONDITIONAL_RENDERING_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_FRAGMENT_DENSITY_PROCESS_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_FRAGMENT_DENSITY_PROCESS_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR:
            jdata = "VK_PIPELINE_STAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR";
            break;
        case VK_PIPELINE_STAGE_TASK_SHADER_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_TASK_SHADER_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_MESH_SHADER_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_MESH_SHADER_BIT_EXT";
            break;
        case VK_PIPELINE_STAGE_COMMAND_PREPROCESS_BIT_EXT:
            jdata = "VK_PIPELINE_STAGE_COMMAND_PREPROCESS_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPointClippingBehavior& value)
{
    switch (value) {
        case VK_POINT_CLIPPING_BEHAVIOR_ALL_CLIP_PLANES:
            jdata = "VK_POINT_CLIPPING_BEHAVIOR_ALL_CLIP_PLANES";
            break;
        case VK_POINT_CLIPPING_BEHAVIOR_USER_CLIP_PLANES_ONLY:
            jdata = "VK_POINT_CLIPPING_BEHAVIOR_USER_CLIP_PLANES_ONLY";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPolygonMode& value)
{
    switch (value) {
        case VK_POLYGON_MODE_FILL:
            jdata = "VK_POLYGON_MODE_FILL";
            break;
        case VK_POLYGON_MODE_LINE:
            jdata = "VK_POLYGON_MODE_LINE";
            break;
        case VK_POLYGON_MODE_POINT:
            jdata = "VK_POLYGON_MODE_POINT";
            break;
        case VK_POLYGON_MODE_FILL_RECTANGLE_NV:
            jdata = "VK_POLYGON_MODE_FILL_RECTANGLE_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentGravityFlagBitsKHR& value)
{
    switch (value) {
        case VK_PRESENT_GRAVITY_MIN_BIT_KHR:
            jdata = "VK_PRESENT_GRAVITY_MIN_BIT_KHR";
            break;
        case VK_PRESENT_GRAVITY_MAX_BIT_KHR:
            jdata = "VK_PRESENT_GRAVITY_MAX_BIT_KHR";
            break;
        case VK_PRESENT_GRAVITY_CENTERED_BIT_KHR:
            jdata = "VK_PRESENT_GRAVITY_CENTERED_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentModeKHR& value)
{
    switch (value) {
        case VK_PRESENT_MODE_IMMEDIATE_KHR:
            jdata = "VK_PRESENT_MODE_IMMEDIATE_KHR";
            break;
        case VK_PRESENT_MODE_MAILBOX_KHR:
            jdata = "VK_PRESENT_MODE_MAILBOX_KHR";
            break;
        case VK_PRESENT_MODE_FIFO_KHR:
            jdata = "VK_PRESENT_MODE_FIFO_KHR";
            break;
        case VK_PRESENT_MODE_FIFO_RELAXED_KHR:
            jdata = "VK_PRESENT_MODE_FIFO_RELAXED_KHR";
            break;
        case VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR:
            jdata = "VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR";
            break;
        case VK_PRESENT_MODE_SHARED_CONTINUOUS_REFRESH_KHR:
            jdata = "VK_PRESENT_MODE_SHARED_CONTINUOUS_REFRESH_KHR";
            break;
        case VK_PRESENT_MODE_FIFO_LATEST_READY_KHR:
            jdata = "VK_PRESENT_MODE_FIFO_LATEST_READY_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentScalingFlagBitsKHR& value)
{
    switch (value) {
        case VK_PRESENT_SCALING_ONE_TO_ONE_BIT_KHR:
            jdata = "VK_PRESENT_SCALING_ONE_TO_ONE_BIT_KHR";
            break;
        case VK_PRESENT_SCALING_ASPECT_RATIO_STRETCH_BIT_KHR:
            jdata = "VK_PRESENT_SCALING_ASPECT_RATIO_STRETCH_BIT_KHR";
            break;
        case VK_PRESENT_SCALING_STRETCH_BIT_KHR:
            jdata = "VK_PRESENT_SCALING_STRETCH_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentStageFlagBitsEXT& value)
{
    switch (value) {
        case VK_PRESENT_STAGE_QUEUE_OPERATIONS_END_BIT_EXT:
            jdata = "VK_PRESENT_STAGE_QUEUE_OPERATIONS_END_BIT_EXT";
            break;
        case VK_PRESENT_STAGE_REQUEST_DEQUEUED_BIT_EXT:
            jdata = "VK_PRESENT_STAGE_REQUEST_DEQUEUED_BIT_EXT";
            break;
        case VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_OUT_BIT_EXT:
            jdata = "VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_OUT_BIT_EXT";
            break;
        case VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_VISIBLE_BIT_EXT:
            jdata = "VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_VISIBLE_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPresentTimingInfoFlagBitsEXT& value)
{
    switch (value) {
        case VK_PRESENT_TIMING_INFO_PRESENT_AT_RELATIVE_TIME_BIT_EXT:
            jdata = "VK_PRESENT_TIMING_INFO_PRESENT_AT_RELATIVE_TIME_BIT_EXT";
            break;
        case VK_PRESENT_TIMING_INFO_PRESENT_AT_NEAREST_REFRESH_CYCLE_BIT_EXT:
            jdata = "VK_PRESENT_TIMING_INFO_PRESENT_AT_NEAREST_REFRESH_CYCLE_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPrimitiveTopology& value)
{
    switch (value) {
        case VK_PRIMITIVE_TOPOLOGY_POINT_LIST:
            jdata = "VK_PRIMITIVE_TOPOLOGY_POINT_LIST";
            break;
        case VK_PRIMITIVE_TOPOLOGY_LINE_LIST:
            jdata = "VK_PRIMITIVE_TOPOLOGY_LINE_LIST";
            break;
        case VK_PRIMITIVE_TOPOLOGY_LINE_STRIP:
            jdata = "VK_PRIMITIVE_TOPOLOGY_LINE_STRIP";
            break;
        case VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST:
            jdata = "VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST";
            break;
        case VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP:
            jdata = "VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP";
            break;
        case VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN:
            jdata = "VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN";
            break;
        case VK_PRIMITIVE_TOPOLOGY_LINE_LIST_WITH_ADJACENCY:
            jdata = "VK_PRIMITIVE_TOPOLOGY_LINE_LIST_WITH_ADJACENCY";
            break;
        case VK_PRIMITIVE_TOPOLOGY_LINE_STRIP_WITH_ADJACENCY:
            jdata = "VK_PRIMITIVE_TOPOLOGY_LINE_STRIP_WITH_ADJACENCY";
            break;
        case VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST_WITH_ADJACENCY:
            jdata = "VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST_WITH_ADJACENCY";
            break;
        case VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP_WITH_ADJACENCY:
            jdata = "VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP_WITH_ADJACENCY";
            break;
        case VK_PRIMITIVE_TOPOLOGY_PATCH_LIST:
            jdata = "VK_PRIMITIVE_TOPOLOGY_PATCH_LIST";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkPrivateDataSlotCreateFlagBits& value)
{
    switch (value) {
        case VK_PRIVATE_DATA_SLOT_CREATE_BASE_OBJECT_HANDLE_BIT_NV:
            jdata = "VK_PRIVATE_DATA_SLOT_CREATE_BASE_OBJECT_HANDLE_BIT_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkProvokingVertexModeEXT& value)
{
    switch (value) {
        case VK_PROVOKING_VERTEX_MODE_FIRST_VERTEX_EXT:
            jdata = "VK_PROVOKING_VERTEX_MODE_FIRST_VERTEX_EXT";
            break;
        case VK_PROVOKING_VERTEX_MODE_LAST_VERTEX_EXT:
            jdata = "VK_PROVOKING_VERTEX_MODE_LAST_VERTEX_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryControlFlagBits& value)
{
    switch (value) {
        case VK_QUERY_CONTROL_PRECISE_BIT:
            jdata = "VK_QUERY_CONTROL_PRECISE_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryPipelineStatisticFlagBits& value)
{
    switch (value) {
        case VK_QUERY_PIPELINE_STATISTIC_INPUT_ASSEMBLY_VERTICES_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_INPUT_ASSEMBLY_VERTICES_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_INPUT_ASSEMBLY_PRIMITIVES_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_INPUT_ASSEMBLY_PRIMITIVES_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_VERTEX_SHADER_INVOCATIONS_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_VERTEX_SHADER_INVOCATIONS_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_GEOMETRY_SHADER_INVOCATIONS_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_GEOMETRY_SHADER_INVOCATIONS_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_GEOMETRY_SHADER_PRIMITIVES_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_GEOMETRY_SHADER_PRIMITIVES_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_CLIPPING_INVOCATIONS_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_CLIPPING_INVOCATIONS_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_CLIPPING_PRIMITIVES_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_CLIPPING_PRIMITIVES_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_FRAGMENT_SHADER_INVOCATIONS_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_FRAGMENT_SHADER_INVOCATIONS_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_TESSELLATION_CONTROL_SHADER_PATCHES_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_TESSELLATION_CONTROL_SHADER_PATCHES_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_TESSELLATION_EVALUATION_SHADER_INVOCATIONS_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_TESSELLATION_EVALUATION_SHADER_INVOCATIONS_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_COMPUTE_SHADER_INVOCATIONS_BIT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_COMPUTE_SHADER_INVOCATIONS_BIT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_TASK_SHADER_INVOCATIONS_BIT_EXT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_TASK_SHADER_INVOCATIONS_BIT_EXT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_MESH_SHADER_INVOCATIONS_BIT_EXT:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_MESH_SHADER_INVOCATIONS_BIT_EXT";
            break;
        case VK_QUERY_PIPELINE_STATISTIC_CLUSTER_CULLING_SHADER_INVOCATIONS_BIT_HUAWEI:
            jdata = "VK_QUERY_PIPELINE_STATISTIC_CLUSTER_CULLING_SHADER_INVOCATIONS_BIT_HUAWEI";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryPoolCreateFlagBits& value)
{
    switch (value) {
        case VK_QUERY_POOL_CREATE_RESET_BIT_KHR:
            jdata = "VK_QUERY_POOL_CREATE_RESET_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryPoolSamplingModeINTEL& value)
{
    switch (value) {
        case VK_QUERY_POOL_SAMPLING_MODE_MANUAL_INTEL:
            jdata = "VK_QUERY_POOL_SAMPLING_MODE_MANUAL_INTEL";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryResultFlagBits& value)
{
    switch (value) {
        case VK_QUERY_RESULT_64_BIT:
            jdata = "VK_QUERY_RESULT_64_BIT";
            break;
        case VK_QUERY_RESULT_WAIT_BIT:
            jdata = "VK_QUERY_RESULT_WAIT_BIT";
            break;
        case VK_QUERY_RESULT_WITH_AVAILABILITY_BIT:
            jdata = "VK_QUERY_RESULT_WITH_AVAILABILITY_BIT";
            break;
        case VK_QUERY_RESULT_PARTIAL_BIT:
            jdata = "VK_QUERY_RESULT_PARTIAL_BIT";
            break;
        case VK_QUERY_RESULT_WITH_STATUS_BIT_KHR:
            jdata = "VK_QUERY_RESULT_WITH_STATUS_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryResultStatusKHR& value)
{
    switch (value) {
        case VK_QUERY_RESULT_STATUS_ERROR_KHR:
            jdata = "VK_QUERY_RESULT_STATUS_ERROR_KHR";
            break;
        case VK_QUERY_RESULT_STATUS_NOT_READY_KHR:
            jdata = "VK_QUERY_RESULT_STATUS_NOT_READY_KHR";
            break;
        case VK_QUERY_RESULT_STATUS_COMPLETE_KHR:
            jdata = "VK_QUERY_RESULT_STATUS_COMPLETE_KHR";
            break;
        case VK_QUERY_RESULT_STATUS_INSUFFICIENT_BITSTREAM_BUFFER_RANGE_KHR:
            jdata = "VK_QUERY_RESULT_STATUS_INSUFFICIENT_BITSTREAM_BUFFER_RANGE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueryType& value)
{
    switch (value) {
        case VK_QUERY_TYPE_OCCLUSION:
            jdata = "VK_QUERY_TYPE_OCCLUSION";
            break;
        case VK_QUERY_TYPE_PIPELINE_STATISTICS:
            jdata = "VK_QUERY_TYPE_PIPELINE_STATISTICS";
            break;
        case VK_QUERY_TYPE_TIMESTAMP:
            jdata = "VK_QUERY_TYPE_TIMESTAMP";
            break;
        case VK_QUERY_TYPE_RESULT_STATUS_ONLY_KHR:
            jdata = "VK_QUERY_TYPE_RESULT_STATUS_ONLY_KHR";
            break;
        case VK_QUERY_TYPE_TRANSFORM_FEEDBACK_STREAM_EXT:
            jdata = "VK_QUERY_TYPE_TRANSFORM_FEEDBACK_STREAM_EXT";
            break;
        case VK_QUERY_TYPE_PERFORMANCE_QUERY_KHR:
            jdata = "VK_QUERY_TYPE_PERFORMANCE_QUERY_KHR";
            break;
        case VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_KHR:
            jdata = "VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_KHR";
            break;
        case VK_QUERY_TYPE_ACCELERATION_STRUCTURE_SERIALIZATION_SIZE_KHR:
            jdata = "VK_QUERY_TYPE_ACCELERATION_STRUCTURE_SERIALIZATION_SIZE_KHR";
            break;
        case VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_NV:
            jdata = "VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_NV";
            break;
        case VK_QUERY_TYPE_TIME_ELAPSED_QCOM:
            jdata = "VK_QUERY_TYPE_TIME_ELAPSED_QCOM";
            break;
        case VK_QUERY_TYPE_PERFORMANCE_QUERY_INTEL:
            jdata = "VK_QUERY_TYPE_PERFORMANCE_QUERY_INTEL";
            break;
        case VK_QUERY_TYPE_VIDEO_ENCODE_FEEDBACK_KHR:
            jdata = "VK_QUERY_TYPE_VIDEO_ENCODE_FEEDBACK_KHR";
            break;
        case VK_QUERY_TYPE_MESH_PRIMITIVES_GENERATED_EXT:
            jdata = "VK_QUERY_TYPE_MESH_PRIMITIVES_GENERATED_EXT";
            break;
        case VK_QUERY_TYPE_PRIMITIVES_GENERATED_EXT:
            jdata = "VK_QUERY_TYPE_PRIMITIVES_GENERATED_EXT";
            break;
        case VK_QUERY_TYPE_ACCELERATION_STRUCTURE_SERIALIZATION_BOTTOM_LEVEL_POINTERS_KHR:
            jdata = "VK_QUERY_TYPE_ACCELERATION_STRUCTURE_SERIALIZATION_BOTTOM_LEVEL_POINTERS_KHR";
            break;
        case VK_QUERY_TYPE_ACCELERATION_STRUCTURE_SIZE_KHR:
            jdata = "VK_QUERY_TYPE_ACCELERATION_STRUCTURE_SIZE_KHR";
            break;
        case VK_QUERY_TYPE_MICROMAP_SERIALIZATION_SIZE_EXT:
            jdata = "VK_QUERY_TYPE_MICROMAP_SERIALIZATION_SIZE_EXT";
            break;
        case VK_QUERY_TYPE_MICROMAP_COMPACTED_SIZE_EXT:
            jdata = "VK_QUERY_TYPE_MICROMAP_COMPACTED_SIZE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueueFlagBits& value)
{
    switch (value) {
        case VK_QUEUE_GRAPHICS_BIT:
            jdata = "VK_QUEUE_GRAPHICS_BIT";
            break;
        case VK_QUEUE_COMPUTE_BIT:
            jdata = "VK_QUEUE_COMPUTE_BIT";
            break;
        case VK_QUEUE_TRANSFER_BIT:
            jdata = "VK_QUEUE_TRANSFER_BIT";
            break;
        case VK_QUEUE_SPARSE_BINDING_BIT:
            jdata = "VK_QUEUE_SPARSE_BINDING_BIT";
            break;
        case VK_QUEUE_PROTECTED_BIT:
            jdata = "VK_QUEUE_PROTECTED_BIT";
            break;
        case VK_QUEUE_VIDEO_DECODE_BIT_KHR:
            jdata = "VK_QUEUE_VIDEO_DECODE_BIT_KHR";
            break;
        case VK_QUEUE_VIDEO_ENCODE_BIT_KHR:
            jdata = "VK_QUEUE_VIDEO_ENCODE_BIT_KHR";
            break;
        case VK_QUEUE_OPTICAL_FLOW_BIT_NV:
            jdata = "VK_QUEUE_OPTICAL_FLOW_BIT_NV";
            break;
        case VK_QUEUE_DATA_GRAPH_BIT_ARM:
            jdata = "VK_QUEUE_DATA_GRAPH_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkQueueGlobalPriority& value)
{
    switch (value) {
        case VK_QUEUE_GLOBAL_PRIORITY_LOW:
            jdata = "VK_QUEUE_GLOBAL_PRIORITY_LOW";
            break;
        case VK_QUEUE_GLOBAL_PRIORITY_MEDIUM:
            jdata = "VK_QUEUE_GLOBAL_PRIORITY_MEDIUM";
            break;
        case VK_QUEUE_GLOBAL_PRIORITY_HIGH:
            jdata = "VK_QUEUE_GLOBAL_PRIORITY_HIGH";
            break;
        case VK_QUEUE_GLOBAL_PRIORITY_REALTIME:
            jdata = "VK_QUEUE_GLOBAL_PRIORITY_REALTIME";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkRasterizationOrderAMD& value)
{
    switch (value) {
        case VK_RASTERIZATION_ORDER_STRICT_AMD:
            jdata = "VK_RASTERIZATION_ORDER_STRICT_AMD";
            break;
        case VK_RASTERIZATION_ORDER_RELAXED_AMD:
            jdata = "VK_RASTERIZATION_ORDER_RELAXED_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkRayTracingInvocationReorderModeEXT& value)
{
    switch (value) {
        case VK_RAY_TRACING_INVOCATION_REORDER_MODE_NONE_EXT:
            jdata = "VK_RAY_TRACING_INVOCATION_REORDER_MODE_NONE_EXT";
            break;
        case VK_RAY_TRACING_INVOCATION_REORDER_MODE_REORDER_EXT:
            jdata = "VK_RAY_TRACING_INVOCATION_REORDER_MODE_REORDER_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkRayTracingLssIndexingModeNV& value)
{
    switch (value) {
        case VK_RAY_TRACING_LSS_INDEXING_MODE_LIST_NV:
            jdata = "VK_RAY_TRACING_LSS_INDEXING_MODE_LIST_NV";
            break;
        case VK_RAY_TRACING_LSS_INDEXING_MODE_SUCCESSIVE_NV:
            jdata = "VK_RAY_TRACING_LSS_INDEXING_MODE_SUCCESSIVE_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkRayTracingLssPrimitiveEndCapsModeNV& value)
{
    switch (value) {
        case VK_RAY_TRACING_LSS_PRIMITIVE_END_CAPS_MODE_NONE_NV:
            jdata = "VK_RAY_TRACING_LSS_PRIMITIVE_END_CAPS_MODE_NONE_NV";
            break;
        case VK_RAY_TRACING_LSS_PRIMITIVE_END_CAPS_MODE_CHAINED_NV:
            jdata = "VK_RAY_TRACING_LSS_PRIMITIVE_END_CAPS_MODE_CHAINED_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkRayTracingShaderGroupTypeKHR& value)
{
    switch (value) {
        case VK_RAY_TRACING_SHADER_GROUP_TYPE_GENERAL_KHR:
            jdata = "VK_RAY_TRACING_SHADER_GROUP_TYPE_GENERAL_KHR";
            break;
        case VK_RAY_TRACING_SHADER_GROUP_TYPE_TRIANGLES_HIT_GROUP_KHR:
            jdata = "VK_RAY_TRACING_SHADER_GROUP_TYPE_TRIANGLES_HIT_GROUP_KHR";
            break;
        case VK_RAY_TRACING_SHADER_GROUP_TYPE_PROCEDURAL_HIT_GROUP_KHR:
            jdata = "VK_RAY_TRACING_SHADER_GROUP_TYPE_PROCEDURAL_HIT_GROUP_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkRenderPassCreateFlagBits& value)
{
    switch (value) {
        case VK_RENDER_PASS_CREATE_TRANSFORM_BIT_QCOM:
            jdata = "VK_RENDER_PASS_CREATE_TRANSFORM_BIT_QCOM";
            break;
        case VK_RENDER_PASS_CREATE_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE:
            jdata = "VK_RENDER_PASS_CREATE_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkRenderingAttachmentFlagBitsKHR& value)
{
    switch (value) {
        case VK_RENDERING_ATTACHMENT_INPUT_ATTACHMENT_FEEDBACK_BIT_KHR:
            jdata = "VK_RENDERING_ATTACHMENT_INPUT_ATTACHMENT_FEEDBACK_BIT_KHR";
            break;
        case VK_RENDERING_ATTACHMENT_RESOLVE_SKIP_TRANSFER_FUNCTION_BIT_KHR:
            jdata = "VK_RENDERING_ATTACHMENT_RESOLVE_SKIP_TRANSFER_FUNCTION_BIT_KHR";
            break;
        case VK_RENDERING_ATTACHMENT_RESOLVE_ENABLE_TRANSFER_FUNCTION_BIT_KHR:
            jdata = "VK_RENDERING_ATTACHMENT_RESOLVE_ENABLE_TRANSFER_FUNCTION_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkRenderingFlagBits& value)
{
    switch (value) {
        case VK_RENDERING_CONTENTS_SECONDARY_COMMAND_BUFFERS_BIT:
            jdata = "VK_RENDERING_CONTENTS_SECONDARY_COMMAND_BUFFERS_BIT";
            break;
        case VK_RENDERING_SUSPENDING_BIT:
            jdata = "VK_RENDERING_SUSPENDING_BIT";
            break;
        case VK_RENDERING_RESUMING_BIT:
            jdata = "VK_RENDERING_RESUMING_BIT";
            break;
        case VK_RENDERING_ENABLE_LEGACY_DITHERING_BIT_EXT:
            jdata = "VK_RENDERING_ENABLE_LEGACY_DITHERING_BIT_EXT";
            break;
        case VK_RENDERING_CONTENTS_INLINE_BIT_KHR:
            jdata = "VK_RENDERING_CONTENTS_INLINE_BIT_KHR";
            break;
        case VK_RENDERING_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE:
            jdata = "VK_RENDERING_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE";
            break;
        case VK_RENDERING_FRAGMENT_REGION_BIT_EXT:
            jdata = "VK_RENDERING_FRAGMENT_REGION_BIT_EXT";
            break;
        case VK_RENDERING_CUSTOM_RESOLVE_BIT_EXT:
            jdata = "VK_RENDERING_CUSTOM_RESOLVE_BIT_EXT";
            break;
        case VK_RENDERING_LOCAL_READ_CONCURRENT_ACCESS_CONTROL_BIT_KHR:
            jdata = "VK_RENDERING_LOCAL_READ_CONCURRENT_ACCESS_CONTROL_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkResolveImageFlagBitsKHR& value)
{
    switch (value) {
        case VK_RESOLVE_IMAGE_SKIP_TRANSFER_FUNCTION_BIT_KHR:
            jdata = "VK_RESOLVE_IMAGE_SKIP_TRANSFER_FUNCTION_BIT_KHR";
            break;
        case VK_RESOLVE_IMAGE_ENABLE_TRANSFER_FUNCTION_BIT_KHR:
            jdata = "VK_RESOLVE_IMAGE_ENABLE_TRANSFER_FUNCTION_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkResolveModeFlagBits& value)
{
    switch (value) {
        case VK_RESOLVE_MODE_NONE:
            jdata = "VK_RESOLVE_MODE_NONE";
            break;
        case VK_RESOLVE_MODE_SAMPLE_ZERO_BIT:
            jdata = "VK_RESOLVE_MODE_SAMPLE_ZERO_BIT";
            break;
        case VK_RESOLVE_MODE_AVERAGE_BIT:
            jdata = "VK_RESOLVE_MODE_AVERAGE_BIT";
            break;
        case VK_RESOLVE_MODE_MIN_BIT:
            jdata = "VK_RESOLVE_MODE_MIN_BIT";
            break;
        case VK_RESOLVE_MODE_MAX_BIT:
            jdata = "VK_RESOLVE_MODE_MAX_BIT";
            break;
        case VK_RESOLVE_MODE_EXTERNAL_FORMAT_DOWNSAMPLE_BIT_ANDROID:
            jdata = "VK_RESOLVE_MODE_EXTERNAL_FORMAT_DOWNSAMPLE_BIT_ANDROID";
            break;
        case VK_RESOLVE_MODE_CUSTOM_BIT_EXT:
            jdata = "VK_RESOLVE_MODE_CUSTOM_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkResult& value)
{
    switch (value) {
        case VK_SUCCESS:
            jdata = "VK_SUCCESS";
            break;
        case VK_NOT_READY:
            jdata = "VK_NOT_READY";
            break;
        case VK_TIMEOUT:
            jdata = "VK_TIMEOUT";
            break;
        case VK_EVENT_SET:
            jdata = "VK_EVENT_SET";
            break;
        case VK_EVENT_RESET:
            jdata = "VK_EVENT_RESET";
            break;
        case VK_INCOMPLETE:
            jdata = "VK_INCOMPLETE";
            break;
        case VK_ERROR_OUT_OF_HOST_MEMORY:
            jdata = "VK_ERROR_OUT_OF_HOST_MEMORY";
            break;
        case VK_ERROR_OUT_OF_DEVICE_MEMORY:
            jdata = "VK_ERROR_OUT_OF_DEVICE_MEMORY";
            break;
        case VK_ERROR_INITIALIZATION_FAILED:
            jdata = "VK_ERROR_INITIALIZATION_FAILED";
            break;
        case VK_ERROR_DEVICE_LOST:
            jdata = "VK_ERROR_DEVICE_LOST";
            break;
        case VK_ERROR_MEMORY_MAP_FAILED:
            jdata = "VK_ERROR_MEMORY_MAP_FAILED";
            break;
        case VK_ERROR_LAYER_NOT_PRESENT:
            jdata = "VK_ERROR_LAYER_NOT_PRESENT";
            break;
        case VK_ERROR_EXTENSION_NOT_PRESENT:
            jdata = "VK_ERROR_EXTENSION_NOT_PRESENT";
            break;
        case VK_ERROR_FEATURE_NOT_PRESENT:
            jdata = "VK_ERROR_FEATURE_NOT_PRESENT";
            break;
        case VK_ERROR_INCOMPATIBLE_DRIVER:
            jdata = "VK_ERROR_INCOMPATIBLE_DRIVER";
            break;
        case VK_ERROR_TOO_MANY_OBJECTS:
            jdata = "VK_ERROR_TOO_MANY_OBJECTS";
            break;
        case VK_ERROR_FORMAT_NOT_SUPPORTED:
            jdata = "VK_ERROR_FORMAT_NOT_SUPPORTED";
            break;
        case VK_ERROR_FRAGMENTED_POOL:
            jdata = "VK_ERROR_FRAGMENTED_POOL";
            break;
        case VK_ERROR_UNKNOWN:
            jdata = "VK_ERROR_UNKNOWN";
            break;
        case VK_ERROR_VALIDATION_FAILED:
            jdata = "VK_ERROR_VALIDATION_FAILED";
            break;
        case VK_ERROR_OUT_OF_POOL_MEMORY:
            jdata = "VK_ERROR_OUT_OF_POOL_MEMORY";
            break;
        case VK_ERROR_INVALID_EXTERNAL_HANDLE:
            jdata = "VK_ERROR_INVALID_EXTERNAL_HANDLE";
            break;
        case VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS:
            jdata = "VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS";
            break;
        case VK_ERROR_FRAGMENTATION:
            jdata = "VK_ERROR_FRAGMENTATION";
            break;
        case VK_PIPELINE_COMPILE_REQUIRED:
            jdata = "VK_PIPELINE_COMPILE_REQUIRED";
            break;
        case VK_ERROR_NOT_PERMITTED:
            jdata = "VK_ERROR_NOT_PERMITTED";
            break;
        case VK_ERROR_SURFACE_LOST_KHR:
            jdata = "VK_ERROR_SURFACE_LOST_KHR";
            break;
        case VK_ERROR_NATIVE_WINDOW_IN_USE_KHR:
            jdata = "VK_ERROR_NATIVE_WINDOW_IN_USE_KHR";
            break;
        case VK_SUBOPTIMAL_KHR:
            jdata = "VK_SUBOPTIMAL_KHR";
            break;
        case VK_ERROR_OUT_OF_DATE_KHR:
            jdata = "VK_ERROR_OUT_OF_DATE_KHR";
            break;
        case VK_ERROR_INCOMPATIBLE_DISPLAY_KHR:
            jdata = "VK_ERROR_INCOMPATIBLE_DISPLAY_KHR";
            break;
        case VK_ERROR_INVALID_SHADER_NV:
            jdata = "VK_ERROR_INVALID_SHADER_NV";
            break;
        case VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR:
            jdata = "VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR";
            break;
        case VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR:
            jdata = "VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR";
            break;
        case VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR:
            jdata = "VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR";
            break;
        case VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR:
            jdata = "VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR";
            break;
        case VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR:
            jdata = "VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR";
            break;
        case VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR:
            jdata = "VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR";
            break;
        case VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT:
            jdata = "VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT";
            break;
        case VK_ERROR_PRESENT_TIMING_QUEUE_FULL_EXT:
            jdata = "VK_ERROR_PRESENT_TIMING_QUEUE_FULL_EXT";
            break;
        case VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT:
            jdata = "VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT";
            break;
        case VK_THREAD_IDLE_KHR:
            jdata = "VK_THREAD_IDLE_KHR";
            break;
        case VK_THREAD_DONE_KHR:
            jdata = "VK_THREAD_DONE_KHR";
            break;
        case VK_OPERATION_DEFERRED_KHR:
            jdata = "VK_OPERATION_DEFERRED_KHR";
            break;
        case VK_OPERATION_NOT_DEFERRED_KHR:
            jdata = "VK_OPERATION_NOT_DEFERRED_KHR";
            break;
        case VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR:
            jdata = "VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR";
            break;
        case VK_ERROR_COMPRESSION_EXHAUSTED_EXT:
            jdata = "VK_ERROR_COMPRESSION_EXHAUSTED_EXT";
            break;
        case VK_INCOMPATIBLE_SHADER_BINARY_EXT:
            jdata = "VK_INCOMPATIBLE_SHADER_BINARY_EXT";
            break;
        case VK_PIPELINE_BINARY_MISSING_KHR:
            jdata = "VK_PIPELINE_BINARY_MISSING_KHR";
            break;
        case VK_ERROR_NOT_ENOUGH_SPACE_KHR:
            jdata = "VK_ERROR_NOT_ENOUGH_SPACE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSampleCountFlagBits& value)
{
    switch (value) {
        case VK_SAMPLE_COUNT_1_BIT:
            jdata = "VK_SAMPLE_COUNT_1_BIT";
            break;
        case VK_SAMPLE_COUNT_2_BIT:
            jdata = "VK_SAMPLE_COUNT_2_BIT";
            break;
        case VK_SAMPLE_COUNT_4_BIT:
            jdata = "VK_SAMPLE_COUNT_4_BIT";
            break;
        case VK_SAMPLE_COUNT_8_BIT:
            jdata = "VK_SAMPLE_COUNT_8_BIT";
            break;
        case VK_SAMPLE_COUNT_16_BIT:
            jdata = "VK_SAMPLE_COUNT_16_BIT";
            break;
        case VK_SAMPLE_COUNT_32_BIT:
            jdata = "VK_SAMPLE_COUNT_32_BIT";
            break;
        case VK_SAMPLE_COUNT_64_BIT:
            jdata = "VK_SAMPLE_COUNT_64_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSamplerAddressMode& value)
{
    switch (value) {
        case VK_SAMPLER_ADDRESS_MODE_REPEAT:
            jdata = "VK_SAMPLER_ADDRESS_MODE_REPEAT";
            break;
        case VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT:
            jdata = "VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT";
            break;
        case VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE:
            jdata = "VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE";
            break;
        case VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER:
            jdata = "VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER";
            break;
        case VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE:
            jdata = "VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSamplerCreateFlagBits& value)
{
    switch (value) {
        case VK_SAMPLER_CREATE_SUBSAMPLED_BIT_EXT:
            jdata = "VK_SAMPLER_CREATE_SUBSAMPLED_BIT_EXT";
            break;
        case VK_SAMPLER_CREATE_SUBSAMPLED_COARSE_RECONSTRUCTION_BIT_EXT:
            jdata = "VK_SAMPLER_CREATE_SUBSAMPLED_COARSE_RECONSTRUCTION_BIT_EXT";
            break;
        case VK_SAMPLER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT:
            jdata = "VK_SAMPLER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT";
            break;
        case VK_SAMPLER_CREATE_NON_SEAMLESS_CUBE_MAP_BIT_EXT:
            jdata = "VK_SAMPLER_CREATE_NON_SEAMLESS_CUBE_MAP_BIT_EXT";
            break;
        case VK_SAMPLER_CREATE_IMAGE_PROCESSING_BIT_QCOM:
            jdata = "VK_SAMPLER_CREATE_IMAGE_PROCESSING_BIT_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSamplerMipmapMode& value)
{
    switch (value) {
        case VK_SAMPLER_MIPMAP_MODE_NEAREST:
            jdata = "VK_SAMPLER_MIPMAP_MODE_NEAREST";
            break;
        case VK_SAMPLER_MIPMAP_MODE_LINEAR:
            jdata = "VK_SAMPLER_MIPMAP_MODE_LINEAR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSamplerReductionMode& value)
{
    switch (value) {
        case VK_SAMPLER_REDUCTION_MODE_WEIGHTED_AVERAGE:
            jdata = "VK_SAMPLER_REDUCTION_MODE_WEIGHTED_AVERAGE";
            break;
        case VK_SAMPLER_REDUCTION_MODE_MIN:
            jdata = "VK_SAMPLER_REDUCTION_MODE_MIN";
            break;
        case VK_SAMPLER_REDUCTION_MODE_MAX:
            jdata = "VK_SAMPLER_REDUCTION_MODE_MAX";
            break;
        case VK_SAMPLER_REDUCTION_MODE_WEIGHTED_AVERAGE_RANGECLAMP_QCOM:
            jdata = "VK_SAMPLER_REDUCTION_MODE_WEIGHTED_AVERAGE_RANGECLAMP_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSamplerYcbcrModelConversion& value)
{
    switch (value) {
        case VK_SAMPLER_YCBCR_MODEL_CONVERSION_RGB_IDENTITY:
            jdata = "VK_SAMPLER_YCBCR_MODEL_CONVERSION_RGB_IDENTITY";
            break;
        case VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_IDENTITY:
            jdata = "VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_IDENTITY";
            break;
        case VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_709:
            jdata = "VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_709";
            break;
        case VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_601:
            jdata = "VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_601";
            break;
        case VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_2020:
            jdata = "VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_2020";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSamplerYcbcrRange& value)
{
    switch (value) {
        case VK_SAMPLER_YCBCR_RANGE_ITU_FULL:
            jdata = "VK_SAMPLER_YCBCR_RANGE_ITU_FULL";
            break;
        case VK_SAMPLER_YCBCR_RANGE_ITU_NARROW:
            jdata = "VK_SAMPLER_YCBCR_RANGE_ITU_NARROW";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkScopeKHR& value)
{
    switch (value) {
        case VK_SCOPE_DEVICE_KHR:
            jdata = "VK_SCOPE_DEVICE_KHR";
            break;
        case VK_SCOPE_WORKGROUP_KHR:
            jdata = "VK_SCOPE_WORKGROUP_KHR";
            break;
        case VK_SCOPE_SUBGROUP_KHR:
            jdata = "VK_SCOPE_SUBGROUP_KHR";
            break;
        case VK_SCOPE_QUEUE_FAMILY_KHR:
            jdata = "VK_SCOPE_QUEUE_FAMILY_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSemaphoreImportFlagBits& value)
{
    switch (value) {
        case VK_SEMAPHORE_IMPORT_TEMPORARY_BIT:
            jdata = "VK_SEMAPHORE_IMPORT_TEMPORARY_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSemaphoreType& value)
{
    switch (value) {
        case VK_SEMAPHORE_TYPE_BINARY:
            jdata = "VK_SEMAPHORE_TYPE_BINARY";
            break;
        case VK_SEMAPHORE_TYPE_TIMELINE:
            jdata = "VK_SEMAPHORE_TYPE_TIMELINE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSemaphoreWaitFlagBits& value)
{
    switch (value) {
        case VK_SEMAPHORE_WAIT_ANY_BIT:
            jdata = "VK_SEMAPHORE_WAIT_ANY_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderCodeTypeEXT& value)
{
    switch (value) {
        case VK_SHADER_CODE_TYPE_BINARY_EXT:
            jdata = "VK_SHADER_CODE_TYPE_BINARY_EXT";
            break;
        case VK_SHADER_CODE_TYPE_SPIRV_EXT:
            jdata = "VK_SHADER_CODE_TYPE_SPIRV_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderCorePropertiesFlagBitsAMD& value)
{
    jdata = gfxrecon::decode::to_hex_fixed_width(value);
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderCreateFlagBitsEXT& value)
{
    switch (value) {
        case VK_SHADER_CREATE_LINK_STAGE_BIT_EXT:
            jdata = "VK_SHADER_CREATE_LINK_STAGE_BIT_EXT";
            break;
        case VK_SHADER_CREATE_DESCRIPTOR_HEAP_BIT_EXT:
            jdata = "VK_SHADER_CREATE_DESCRIPTOR_HEAP_BIT_EXT";
            break;
        case VK_SHADER_CREATE_INSTRUMENT_SHADER_BIT_ARM:
            jdata = "VK_SHADER_CREATE_INSTRUMENT_SHADER_BIT_ARM";
            break;
        case VK_SHADER_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT_EXT:
            jdata = "VK_SHADER_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT_EXT";
            break;
        case VK_SHADER_CREATE_REQUIRE_FULL_SUBGROUPS_BIT_EXT:
            jdata = "VK_SHADER_CREATE_REQUIRE_FULL_SUBGROUPS_BIT_EXT";
            break;
        case VK_SHADER_CREATE_NO_TASK_SHADER_BIT_EXT:
            jdata = "VK_SHADER_CREATE_NO_TASK_SHADER_BIT_EXT";
            break;
        case VK_SHADER_CREATE_DISPATCH_BASE_BIT_EXT:
            jdata = "VK_SHADER_CREATE_DISPATCH_BASE_BIT_EXT";
            break;
        case VK_SHADER_CREATE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_EXT:
            jdata = "VK_SHADER_CREATE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_EXT";
            break;
        case VK_SHADER_CREATE_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT:
            jdata = "VK_SHADER_CREATE_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT";
            break;
        case VK_SHADER_CREATE_INDIRECT_BINDABLE_BIT_EXT:
            jdata = "VK_SHADER_CREATE_INDIRECT_BINDABLE_BIT_EXT";
            break;
        case VK_SHADER_CREATE_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_EXT:
            jdata = "VK_SHADER_CREATE_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_EXT";
            break;
        case VK_SHADER_CREATE_64_BIT_INDEXING_BIT_EXT:
            jdata = "VK_SHADER_CREATE_64_BIT_INDEXING_BIT_EXT";
            break;
        case VK_SHADER_CREATE_INDEPENDENT_SETS_BIT_KHR:
            jdata = "VK_SHADER_CREATE_INDEPENDENT_SETS_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderFloatControlsIndependence& value)
{
    switch (value) {
        case VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_32_BIT_ONLY:
            jdata = "VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_32_BIT_ONLY";
            break;
        case VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_ALL:
            jdata = "VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_ALL";
            break;
        case VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_NONE:
            jdata = "VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_NONE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderGroupShaderKHR& value)
{
    switch (value) {
        case VK_SHADER_GROUP_SHADER_GENERAL_KHR:
            jdata = "VK_SHADER_GROUP_SHADER_GENERAL_KHR";
            break;
        case VK_SHADER_GROUP_SHADER_CLOSEST_HIT_KHR:
            jdata = "VK_SHADER_GROUP_SHADER_CLOSEST_HIT_KHR";
            break;
        case VK_SHADER_GROUP_SHADER_ANY_HIT_KHR:
            jdata = "VK_SHADER_GROUP_SHADER_ANY_HIT_KHR";
            break;
        case VK_SHADER_GROUP_SHADER_INTERSECTION_KHR:
            jdata = "VK_SHADER_GROUP_SHADER_INTERSECTION_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderInfoTypeAMD& value)
{
    switch (value) {
        case VK_SHADER_INFO_TYPE_STATISTICS_AMD:
            jdata = "VK_SHADER_INFO_TYPE_STATISTICS_AMD";
            break;
        case VK_SHADER_INFO_TYPE_BINARY_AMD:
            jdata = "VK_SHADER_INFO_TYPE_BINARY_AMD";
            break;
        case VK_SHADER_INFO_TYPE_DISASSEMBLY_AMD:
            jdata = "VK_SHADER_INFO_TYPE_DISASSEMBLY_AMD";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkShaderStageFlagBits& value)
{
    switch (value) {
        case VK_SHADER_STAGE_VERTEX_BIT:
            jdata = "VK_SHADER_STAGE_VERTEX_BIT";
            break;
        case VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT:
            jdata = "VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT";
            break;
        case VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT:
            jdata = "VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT";
            break;
        case VK_SHADER_STAGE_GEOMETRY_BIT:
            jdata = "VK_SHADER_STAGE_GEOMETRY_BIT";
            break;
        case VK_SHADER_STAGE_FRAGMENT_BIT:
            jdata = "VK_SHADER_STAGE_FRAGMENT_BIT";
            break;
        case VK_SHADER_STAGE_COMPUTE_BIT:
            jdata = "VK_SHADER_STAGE_COMPUTE_BIT";
            break;
        case VK_SHADER_STAGE_ALL_GRAPHICS:
            jdata = "VK_SHADER_STAGE_ALL_GRAPHICS";
            break;
        case VK_SHADER_STAGE_ALL:
            jdata = "VK_SHADER_STAGE_ALL";
            break;
        case VK_SHADER_STAGE_RAYGEN_BIT_KHR:
            jdata = "VK_SHADER_STAGE_RAYGEN_BIT_KHR";
            break;
        case VK_SHADER_STAGE_ANY_HIT_BIT_KHR:
            jdata = "VK_SHADER_STAGE_ANY_HIT_BIT_KHR";
            break;
        case VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR:
            jdata = "VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR";
            break;
        case VK_SHADER_STAGE_MISS_BIT_KHR:
            jdata = "VK_SHADER_STAGE_MISS_BIT_KHR";
            break;
        case VK_SHADER_STAGE_INTERSECTION_BIT_KHR:
            jdata = "VK_SHADER_STAGE_INTERSECTION_BIT_KHR";
            break;
        case VK_SHADER_STAGE_CALLABLE_BIT_KHR:
            jdata = "VK_SHADER_STAGE_CALLABLE_BIT_KHR";
            break;
        case VK_SHADER_STAGE_TASK_BIT_EXT:
            jdata = "VK_SHADER_STAGE_TASK_BIT_EXT";
            break;
        case VK_SHADER_STAGE_MESH_BIT_EXT:
            jdata = "VK_SHADER_STAGE_MESH_BIT_EXT";
            break;
        case VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI:
            jdata = "VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI";
            break;
        case VK_SHADER_STAGE_CLUSTER_CULLING_BIT_HUAWEI:
            jdata = "VK_SHADER_STAGE_CLUSTER_CULLING_BIT_HUAWEI";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkShadingRatePaletteEntryNV& value)
{
    switch (value) {
        case VK_SHADING_RATE_PALETTE_ENTRY_NO_INVOCATIONS_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_NO_INVOCATIONS_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_16_INVOCATIONS_PER_PIXEL_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_16_INVOCATIONS_PER_PIXEL_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_8_INVOCATIONS_PER_PIXEL_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_8_INVOCATIONS_PER_PIXEL_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_4_INVOCATIONS_PER_PIXEL_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_4_INVOCATIONS_PER_PIXEL_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_2_INVOCATIONS_PER_PIXEL_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_2_INVOCATIONS_PER_PIXEL_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_PIXEL_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_PIXEL_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_2X1_PIXELS_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_2X1_PIXELS_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_1X2_PIXELS_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_1X2_PIXELS_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_2X2_PIXELS_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_2X2_PIXELS_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_4X2_PIXELS_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_4X2_PIXELS_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_2X4_PIXELS_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_2X4_PIXELS_NV";
            break;
        case VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_4X4_PIXELS_NV:
            jdata = "VK_SHADING_RATE_PALETTE_ENTRY_1_INVOCATION_PER_4X4_PIXELS_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSharingMode& value)
{
    switch (value) {
        case VK_SHARING_MODE_EXCLUSIVE:
            jdata = "VK_SHARING_MODE_EXCLUSIVE";
            break;
        case VK_SHARING_MODE_CONCURRENT:
            jdata = "VK_SHARING_MODE_CONCURRENT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSparseImageFormatFlagBits& value)
{
    switch (value) {
        case VK_SPARSE_IMAGE_FORMAT_SINGLE_MIPTAIL_BIT:
            jdata = "VK_SPARSE_IMAGE_FORMAT_SINGLE_MIPTAIL_BIT";
            break;
        case VK_SPARSE_IMAGE_FORMAT_ALIGNED_MIP_SIZE_BIT:
            jdata = "VK_SPARSE_IMAGE_FORMAT_ALIGNED_MIP_SIZE_BIT";
            break;
        case VK_SPARSE_IMAGE_FORMAT_NONSTANDARD_BLOCK_SIZE_BIT:
            jdata = "VK_SPARSE_IMAGE_FORMAT_NONSTANDARD_BLOCK_SIZE_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSparseMemoryBindFlagBits& value)
{
    switch (value) {
        case VK_SPARSE_MEMORY_BIND_METADATA_BIT:
            jdata = "VK_SPARSE_MEMORY_BIND_METADATA_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSpirvResourceTypeFlagBitsEXT& value)
{
    switch (value) {
        case VK_SPIRV_RESOURCE_TYPE_ALL_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_ALL_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_SAMPLER_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_SAMPLER_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_SAMPLED_IMAGE_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_SAMPLED_IMAGE_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_READ_ONLY_IMAGE_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_READ_ONLY_IMAGE_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_READ_WRITE_IMAGE_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_READ_WRITE_IMAGE_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_COMBINED_SAMPLED_IMAGE_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_COMBINED_SAMPLED_IMAGE_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_UNIFORM_BUFFER_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_UNIFORM_BUFFER_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_READ_ONLY_STORAGE_BUFFER_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_READ_ONLY_STORAGE_BUFFER_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_READ_WRITE_STORAGE_BUFFER_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_READ_WRITE_STORAGE_BUFFER_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_ACCELERATION_STRUCTURE_BIT_EXT:
            jdata = "VK_SPIRV_RESOURCE_TYPE_ACCELERATION_STRUCTURE_BIT_EXT";
            break;
        case VK_SPIRV_RESOURCE_TYPE_TENSOR_BIT_ARM:
            jdata = "VK_SPIRV_RESOURCE_TYPE_TENSOR_BIT_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkStencilFaceFlagBits& value)
{
    switch (value) {
        case VK_STENCIL_FACE_FRONT_BIT:
            jdata = "VK_STENCIL_FACE_FRONT_BIT";
            break;
        case VK_STENCIL_FACE_BACK_BIT:
            jdata = "VK_STENCIL_FACE_BACK_BIT";
            break;
        case VK_STENCIL_FACE_FRONT_AND_BACK:
            jdata = "VK_STENCIL_FACE_FRONT_AND_BACK";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkStencilOp& value)
{
    switch (value) {
        case VK_STENCIL_OP_KEEP:
            jdata = "VK_STENCIL_OP_KEEP";
            break;
        case VK_STENCIL_OP_ZERO:
            jdata = "VK_STENCIL_OP_ZERO";
            break;
        case VK_STENCIL_OP_REPLACE:
            jdata = "VK_STENCIL_OP_REPLACE";
            break;
        case VK_STENCIL_OP_INCREMENT_AND_CLAMP:
            jdata = "VK_STENCIL_OP_INCREMENT_AND_CLAMP";
            break;
        case VK_STENCIL_OP_DECREMENT_AND_CLAMP:
            jdata = "VK_STENCIL_OP_DECREMENT_AND_CLAMP";
            break;
        case VK_STENCIL_OP_INVERT:
            jdata = "VK_STENCIL_OP_INVERT";
            break;
        case VK_STENCIL_OP_INCREMENT_AND_WRAP:
            jdata = "VK_STENCIL_OP_INCREMENT_AND_WRAP";
            break;
        case VK_STENCIL_OP_DECREMENT_AND_WRAP:
            jdata = "VK_STENCIL_OP_DECREMENT_AND_WRAP";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkStructureType& value)
{
    switch (value) {
        case VK_STRUCTURE_TYPE_APPLICATION_INFO:
            jdata = "VK_STRUCTURE_TYPE_APPLICATION_INFO";
            break;
        case VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_SUBMIT_INFO:
            jdata = "VK_STRUCTURE_TYPE_SUBMIT_INFO";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE:
            jdata = "VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE";
            break;
        case VK_STRUCTURE_TYPE_BIND_SPARSE_INFO:
            jdata = "VK_STRUCTURE_TYPE_BIND_SPARSE_INFO";
            break;
        case VK_STRUCTURE_TYPE_FENCE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_FENCE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_EVENT_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_EVENT_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET:
            jdata = "VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET";
            break;
        case VK_STRUCTURE_TYPE_COPY_DESCRIPTOR_SET:
            jdata = "VK_STRUCTURE_TYPE_COPY_DESCRIPTOR_SET";
            break;
        case VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_BARRIER:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_BARRIER";
            break;
        case VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_INFO:
            jdata = "VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_INFO";
            break;
        case VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO:
            jdata = "VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_GROUP_COMMAND_BUFFER_BEGIN_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_GROUP_COMMAND_BUFFER_BEGIN_INFO";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_GROUP_SUBMIT_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_GROUP_SUBMIT_INFO";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_GROUP_BIND_SPARSE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_GROUP_BIND_SPARSE_INFO";
            break;
        case VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_DEVICE_GROUP_INFO:
            jdata = "VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_DEVICE_GROUP_INFO";
            break;
        case VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_DEVICE_GROUP_INFO:
            jdata = "VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_DEVICE_GROUP_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GROUP_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GROUP_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_MEMORY_REQUIREMENTS_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_MEMORY_REQUIREMENTS_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_SPARSE_MEMORY_REQUIREMENTS_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_SPARSE_MEMORY_REQUIREMENTS_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2";
            break;
        case VK_STRUCTURE_TYPE_SPARSE_IMAGE_MEMORY_REQUIREMENTS_2:
            jdata = "VK_STRUCTURE_TYPE_SPARSE_IMAGE_MEMORY_REQUIREMENTS_2";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2";
            break;
        case VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2:
            jdata = "VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_FORMAT_PROPERTIES_2:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_FORMAT_PROPERTIES_2";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_FORMAT_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_FORMAT_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2";
            break;
        case VK_STRUCTURE_TYPE_SPARSE_IMAGE_FORMAT_PROPERTIES_2:
            jdata = "VK_STRUCTURE_TYPE_SPARSE_IMAGE_FORMAT_PROPERTIES_2";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SPARSE_IMAGE_FORMAT_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SPARSE_IMAGE_FORMAT_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PROTECTED_SUBMIT_INFO:
            jdata = "VK_STRUCTURE_TYPE_PROTECTED_SUBMIT_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROTECTED_MEMORY_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROTECTED_MEMORY_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROTECTED_MEMORY_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROTECTED_MEMORY_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_IMAGE_FORMAT_INFO:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_IMAGE_FORMAT_INFO";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_IMAGE_FORMAT_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_IMAGE_FORMAT_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_BUFFER_INFO:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_BUFFER_INFO";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_BUFFER_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_BUFFER_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_MEMORY_ALLOCATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_MEMORY_ALLOCATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_FENCE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_FENCE_INFO";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_FENCE_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_FENCE_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_FENCE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_FENCE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_SEMAPHORE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_SEMAPHORE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_SEMAPHORE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_SEMAPHORE_INFO";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_SEMAPHORE_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_SEMAPHORE_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_16BIT_STORAGE_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_16BIT_STORAGE_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VARIABLE_POINTERS_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VARIABLE_POINTERS_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_3_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_3_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_SUPPORT:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_SUPPORT";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_INFO:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_INFO";
            break;
        case VK_STRUCTURE_TYPE_BIND_IMAGE_PLANE_MEMORY_INFO:
            jdata = "VK_STRUCTURE_TYPE_BIND_IMAGE_PLANE_MEMORY_INFO";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_PLANE_MEMORY_REQUIREMENTS_INFO:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_PLANE_MEMORY_REQUIREMENTS_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_YCBCR_CONVERSION_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_YCBCR_CONVERSION_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_IMAGE_FORMAT_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_IMAGE_FORMAT_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_GROUP_RENDER_PASS_BEGIN_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_GROUP_RENDER_PASS_BEGIN_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_POINT_CLIPPING_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_POINT_CLIPPING_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_INPUT_ATTACHMENT_ASPECT_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_INPUT_ATTACHMENT_ASPECT_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_DOMAIN_ORIGIN_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_DOMAIN_ORIGIN_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_MULTIVIEW_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_MULTIVIEW_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DRAW_PARAMETERS_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DRAW_PARAMETERS_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_MEMORY_MODEL_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_MEMORY_MODEL_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_QUERY_RESET_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_QUERY_RESET_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO:
            jdata = "VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO";
            break;
        case VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO:
            jdata = "VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO";
            break;
        case VK_STRUCTURE_TYPE_SEMAPHORE_SIGNAL_INFO:
            jdata = "VK_STRUCTURE_TYPE_SEMAPHORE_SIGNAL_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_OPAQUE_CAPTURE_ADDRESS_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_OPAQUE_CAPTURE_ADDRESS_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_OPAQUE_CAPTURE_ADDRESS_ALLOCATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_OPAQUE_CAPTURE_ADDRESS_ALLOCATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_MEMORY_OPAQUE_CAPTURE_ADDRESS_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_MEMORY_OPAQUE_CAPTURE_ADDRESS_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_8BIT_STORAGE_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_8BIT_STORAGE_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_INT64_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_INT64_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT16_INT8_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT16_INT8_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FLOAT_CONTROLS_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FLOAT_CONTROLS_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_LAYOUT_SUPPORT:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_LAYOUT_SUPPORT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_FILTER_MINMAX_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_FILTER_MINMAX_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_REDUCTION_MODE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_REDUCTION_MODE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_UNIFORM_BUFFER_STANDARD_LAYOUT_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_UNIFORM_BUFFER_STANDARD_LAYOUT_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_EXTENDED_TYPES_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_EXTENDED_TYPES_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2:
            jdata = "VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2";
            break;
        case VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2:
            jdata = "VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2";
            break;
        case VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2:
            jdata = "VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2";
            break;
        case VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2:
            jdata = "VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO:
            jdata = "VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO";
            break;
        case VK_STRUCTURE_TYPE_SUBPASS_END_INFO:
            jdata = "VK_STRUCTURE_TYPE_SUBPASS_END_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_STENCIL_RESOLVE_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_STENCIL_RESOLVE_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_DEPTH_STENCIL_RESOLVE:
            jdata = "VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_DEPTH_STENCIL_RESOLVE";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_STENCIL_USAGE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_STENCIL_USAGE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGELESS_FRAMEBUFFER_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGELESS_FRAMEBUFFER_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_FRAMEBUFFER_ATTACHMENTS_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_FRAMEBUFFER_ATTACHMENTS_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_FRAMEBUFFER_ATTACHMENT_IMAGE_INFO:
            jdata = "VK_STRUCTURE_TYPE_FRAMEBUFFER_ATTACHMENT_IMAGE_INFO";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_ATTACHMENT_BEGIN_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_ATTACHMENT_BEGIN_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SEPARATE_DEPTH_STENCIL_LAYOUTS_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SEPARATE_DEPTH_STENCIL_LAYOUTS_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_STENCIL_LAYOUT:
            jdata = "VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_STENCIL_LAYOUT";
            break;
        case VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_STENCIL_LAYOUT:
            jdata = "VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_STENCIL_LAYOUT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIVATE_DATA_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIVATE_DATA_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_PRIVATE_DATA_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_PRIVATE_DATA_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PRIVATE_DATA_SLOT_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PRIVATE_DATA_SLOT_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_BARRIER_2:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_BARRIER_2";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2";
            break;
        case VK_STRUCTURE_TYPE_DEPENDENCY_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEPENDENCY_INFO";
            break;
        case VK_STRUCTURE_TYPE_SUBMIT_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_SUBMIT_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO:
            jdata = "VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_COPY_IMAGE_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_COPY_IMAGE_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_COPY_2:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_COPY_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_COPY_2:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_COPY_2";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXTURE_COMPRESSION_ASTC_HDR_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXTURE_COMPRESSION_ASTC_HDR_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_3:
            jdata = "VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_3";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_BUFFER_MEMORY_REQUIREMENTS:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_BUFFER_MEMORY_REQUIREMENTS";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_IMAGE_MEMORY_REQUIREMENTS:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_IMAGE_MEMORY_REQUIREMENTS";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_CREATION_FEEDBACK_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_CREATION_FEEDBACK_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_TERMINATE_INVOCATION_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_TERMINATE_INVOCATION_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DEMOTE_TO_HELPER_INVOCATION_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DEMOTE_TO_HELPER_INVOCATION_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_CREATION_CACHE_CONTROL_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_CREATION_CACHE_CONTROL_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ZERO_INITIALIZE_WORKGROUP_MEMORY_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ZERO_INITIALIZE_WORKGROUP_MEMORY_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ROBUSTNESS_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ROBUSTNESS_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_REQUIRED_SUBGROUP_SIZE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_REQUIRED_SUBGROUP_SIZE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INLINE_UNIFORM_BLOCK_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INLINE_UNIFORM_BLOCK_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INLINE_UNIFORM_BLOCK_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INLINE_UNIFORM_BLOCK_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_INLINE_UNIFORM_BLOCK:
            jdata = "VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_INLINE_UNIFORM_BLOCK";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_INLINE_UNIFORM_BLOCK_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_INLINE_UNIFORM_BLOCK_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INTEGER_DOT_PRODUCT_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INTEGER_DOT_PRODUCT_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INTEGER_DOT_PRODUCT_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INTEGER_DOT_PRODUCT_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXEL_BUFFER_ALIGNMENT_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXEL_BUFFER_ALIGNMENT_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_BLIT_IMAGE_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_BLIT_IMAGE_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_RESOLVE_IMAGE_INFO_2:
            jdata = "VK_STRUCTURE_TYPE_RESOLVE_IMAGE_INFO_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_BLIT_2:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_BLIT_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_RESOLVE_2:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_RESOLVE_2";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_INFO";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_RENDERING_INFO:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_RENDERING_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_QUEUE_GLOBAL_PRIORITY_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_QUEUE_GLOBAL_PRIORITY_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GLOBAL_PRIORITY_QUERY_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GLOBAL_PRIORITY_QUERY_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_GLOBAL_PRIORITY_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_GLOBAL_PRIORITY_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INDEX_TYPE_UINT8_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INDEX_TYPE_UINT8_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_MAP_INFO:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_MAP_INFO";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_UNMAP_INFO:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_UNMAP_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_IMAGE_SUBRESOURCE_INFO:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_IMAGE_SUBRESOURCE_INFO";
            break;
        case VK_STRUCTURE_TYPE_SUBRESOURCE_LAYOUT_2:
            jdata = "VK_STRUCTURE_TYPE_SUBRESOURCE_LAYOUT_2";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_SUBRESOURCE_2:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_SUBRESOURCE_2";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_USAGE_FLAGS_2_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_USAGE_FLAGS_2_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_BIND_MEMORY_STATUS:
            jdata = "VK_STRUCTURE_TYPE_BIND_MEMORY_STATUS";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_IMAGE_COPY_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_IMAGE_COPY_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_IMAGE_COPY_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_IMAGE_COPY_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_TO_IMAGE_COPY:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_TO_IMAGE_COPY";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_TO_MEMORY_COPY:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_TO_MEMORY_COPY";
            break;
        case VK_STRUCTURE_TYPE_COPY_IMAGE_TO_MEMORY_INFO:
            jdata = "VK_STRUCTURE_TYPE_COPY_IMAGE_TO_MEMORY_INFO";
            break;
        case VK_STRUCTURE_TYPE_COPY_MEMORY_TO_IMAGE_INFO:
            jdata = "VK_STRUCTURE_TYPE_COPY_MEMORY_TO_IMAGE_INFO";
            break;
        case VK_STRUCTURE_TYPE_HOST_IMAGE_LAYOUT_TRANSITION_INFO:
            jdata = "VK_STRUCTURE_TYPE_HOST_IMAGE_LAYOUT_TRANSITION_INFO";
            break;
        case VK_STRUCTURE_TYPE_COPY_IMAGE_TO_IMAGE_INFO:
            jdata = "VK_STRUCTURE_TYPE_COPY_IMAGE_TO_IMAGE_INFO";
            break;
        case VK_STRUCTURE_TYPE_SUBRESOURCE_HOST_MEMCPY_SIZE:
            jdata = "VK_STRUCTURE_TYPE_SUBRESOURCE_HOST_MEMCPY_SIZE";
            break;
        case VK_STRUCTURE_TYPE_HOST_IMAGE_COPY_DEVICE_PERFORMANCE_QUERY:
            jdata = "VK_STRUCTURE_TYPE_HOST_IMAGE_COPY_DEVICE_PERFORMANCE_QUERY";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_ROTATE_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_ROTATE_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT_CONTROLS_2_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT_CONTROLS_2_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_EXPECT_ASSUME_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_EXPECT_ASSUME_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_DESCRIPTOR_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_DESCRIPTOR_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_BIND_DESCRIPTOR_SETS_INFO:
            jdata = "VK_STRUCTURE_TYPE_BIND_DESCRIPTOR_SETS_INFO";
            break;
        case VK_STRUCTURE_TYPE_PUSH_CONSTANTS_INFO:
            jdata = "VK_STRUCTURE_TYPE_PUSH_CONSTANTS_INFO";
            break;
        case VK_STRUCTURE_TYPE_PUSH_DESCRIPTOR_SET_INFO:
            jdata = "VK_STRUCTURE_TYPE_PUSH_DESCRIPTOR_SET_INFO";
            break;
        case VK_STRUCTURE_TYPE_PUSH_DESCRIPTOR_SET_WITH_TEMPLATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PUSH_DESCRIPTOR_SET_WITH_TEMPLATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_PROTECTED_ACCESS_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_PROTECTED_ACCESS_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_ROBUSTNESS_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_ROBUSTNESS_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_ROBUSTNESS_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_ROBUSTNESS_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_ROBUSTNESS_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_ROBUSTNESS_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LINE_RASTERIZATION_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LINE_RASTERIZATION_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_LINE_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_LINE_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LINE_RASTERIZATION_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LINE_RASTERIZATION_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_PROPERTIES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_PROPERTIES";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_DIVISOR_STATE_CREATE_INFO:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_DIVISOR_STATE_CREATE_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_AREA_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_AREA_INFO";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_LOCAL_READ_FEATURES:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_LOCAL_READ_FEATURES";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_LOCATION_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_LOCATION_INFO";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_INPUT_ATTACHMENT_INDEX_INFO:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_INPUT_ATTACHMENT_INDEX_INFO";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_GROUP_PRESENT_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_GROUP_PRESENT_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_SWAPCHAIN_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_SWAPCHAIN_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_SWAPCHAIN_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_SWAPCHAIN_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACQUIRE_NEXT_IMAGE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACQUIRE_NEXT_IMAGE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_GROUP_PRESENT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_GROUP_PRESENT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_GROUP_SWAPCHAIN_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_GROUP_SWAPCHAIN_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_MODE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_MODE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_SURFACE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_SURFACE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_PRESENT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_PRESENT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_REPORT_CALLBACK_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_REPORT_CALLBACK_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_RASTERIZATION_ORDER_AMD:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_RASTERIZATION_ORDER_AMD";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_MARKER_OBJECT_NAME_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_MARKER_OBJECT_NAME_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_MARKER_OBJECT_TAG_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_MARKER_OBJECT_TAG_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_MARKER_MARKER_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_MARKER_MARKER_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_PROFILE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_PROFILE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_PICTURE_RESOURCE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_PICTURE_RESOURCE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_SESSION_MEMORY_REQUIREMENTS_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_SESSION_MEMORY_REQUIREMENTS_KHR";
            break;
        case VK_STRUCTURE_TYPE_BIND_VIDEO_SESSION_MEMORY_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_BIND_VIDEO_SESSION_MEMORY_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_SESSION_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_SESSION_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_SESSION_PARAMETERS_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_SESSION_PARAMETERS_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_SESSION_PARAMETERS_UPDATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_SESSION_PARAMETERS_UPDATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_BEGIN_CODING_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_BEGIN_CODING_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_END_CODING_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_END_CODING_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_CODING_CONTROL_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_CODING_CONTROL_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_REFERENCE_SLOT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_REFERENCE_SLOT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_VIDEO_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_VIDEO_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_PROFILE_LIST_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_PROFILE_LIST_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_FORMAT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_FORMAT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_FORMAT_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_FORMAT_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_QUERY_RESULT_STATUS_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_QUERY_RESULT_STATUS_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_USAGE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_USAGE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEDICATED_ALLOCATION_IMAGE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_DEDICATED_ALLOCATION_IMAGE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_DEDICATED_ALLOCATION_BUFFER_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_DEDICATED_ALLOCATION_BUFFER_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_DEDICATED_ALLOCATION_MEMORY_ALLOCATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_DEDICATED_ALLOCATION_MEMORY_ALLOCATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_STREAM_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_STREAM_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_CU_MODULE_CREATE_INFO_NVX:
            jdata = "VK_STRUCTURE_TYPE_CU_MODULE_CREATE_INFO_NVX";
            break;
        case VK_STRUCTURE_TYPE_CU_FUNCTION_CREATE_INFO_NVX:
            jdata = "VK_STRUCTURE_TYPE_CU_FUNCTION_CREATE_INFO_NVX";
            break;
        case VK_STRUCTURE_TYPE_CU_LAUNCH_INFO_NVX:
            jdata = "VK_STRUCTURE_TYPE_CU_LAUNCH_INFO_NVX";
            break;
        case VK_STRUCTURE_TYPE_CU_MODULE_TEXTURING_MODE_CREATE_INFO_NVX:
            jdata = "VK_STRUCTURE_TYPE_CU_MODULE_TEXTURING_MODE_CREATE_INFO_NVX";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_HANDLE_INFO_NVX:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_HANDLE_INFO_NVX";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_ADDRESS_PROPERTIES_NVX:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_ADDRESS_PROPERTIES_NVX";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_ADD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_ADD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_PICTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_PICTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_DPB_SLOT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_DPB_SLOT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_NALU_SLICE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_NALU_SLICE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_GOP_REMAINING_FRAME_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_GOP_REMAINING_FRAME_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_PROFILE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_PROFILE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_RATE_CONTROL_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_RATE_CONTROL_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_RATE_CONTROL_LAYER_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_RATE_CONTROL_LAYER_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_QUALITY_LEVEL_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_QUALITY_LEVEL_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_GET_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_GET_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_FEEDBACK_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_FEEDBACK_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_PARAMETERS_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_PARAMETERS_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_PARAMETERS_ADD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_PARAMETERS_ADD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_PICTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_PICTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_DPB_SLOT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_DPB_SLOT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_NALU_SLICE_SEGMENT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_NALU_SLICE_SEGMENT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_GOP_REMAINING_FRAME_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_GOP_REMAINING_FRAME_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_PROFILE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_PROFILE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_RATE_CONTROL_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_RATE_CONTROL_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_RATE_CONTROL_LAYER_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_RATE_CONTROL_LAYER_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_QUALITY_LEVEL_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_QUALITY_LEVEL_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_PARAMETERS_GET_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_PARAMETERS_GET_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_PARAMETERS_FEEDBACK_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_SESSION_PARAMETERS_FEEDBACK_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_PICTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_PICTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_PROFILE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_PROFILE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_SESSION_PARAMETERS_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_SESSION_PARAMETERS_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_SESSION_PARAMETERS_ADD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_SESSION_PARAMETERS_ADD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_DPB_SLOT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_DPB_SLOT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_TEXTURE_LOD_GATHER_FORMAT_PROPERTIES_AMD:
            jdata = "VK_STRUCTURE_TYPE_TEXTURE_LOD_GATHER_FORMAT_PROPERTIES_AMD";
            break;
        case VK_STRUCTURE_TYPE_STREAM_DESCRIPTOR_SURFACE_CREATE_INFO_GGP:
            jdata = "VK_STRUCTURE_TYPE_STREAM_DESCRIPTOR_SURFACE_CREATE_INFO_GGP";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CORNER_SAMPLED_IMAGE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CORNER_SAMPLED_IMAGE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_MEMORY_ALLOCATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_MEMORY_ALLOCATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_MEMORY_WIN32_HANDLE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_MEMORY_WIN32_HANDLE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_MEMORY_WIN32_HANDLE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_MEMORY_WIN32_HANDLE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_WIN32_KEYED_MUTEX_ACQUIRE_RELEASE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_WIN32_KEYED_MUTEX_ACQUIRE_RELEASE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_VALIDATION_FLAGS_EXT:
            jdata = "VK_STRUCTURE_TYPE_VALIDATION_FLAGS_EXT";
            break;
        case VK_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN:
            jdata = "VK_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_ASTC_DECODE_MODE_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_ASTC_DECODE_MODE_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ASTC_DECODE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ASTC_DECODE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_MEMORY_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_MEMORY_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_MEMORY_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_MEMORY_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_WIN32_HANDLE_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_WIN32_HANDLE_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_GET_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_GET_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_MEMORY_FD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_MEMORY_FD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_FD_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_FD_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_GET_FD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_GET_FD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_WIN32_KEYED_MUTEX_ACQUIRE_RELEASE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_WIN32_KEYED_MUTEX_ACQUIRE_RELEASE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_SEMAPHORE_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_SEMAPHORE_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_SEMAPHORE_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_SEMAPHORE_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_D3D12_FENCE_SUBMIT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_D3D12_FENCE_SUBMIT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_SEMAPHORE_GET_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_SEMAPHORE_GET_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_SEMAPHORE_FD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_SEMAPHORE_FD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_SEMAPHORE_GET_FD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_SEMAPHORE_GET_FD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_CONDITIONAL_RENDERING_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_CONDITIONAL_RENDERING_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CONDITIONAL_RENDERING_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CONDITIONAL_RENDERING_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_REGIONS_KHR:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_REGIONS_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_W_SCALING_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_W_SCALING_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_EXT:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_EXT";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_POWER_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_POWER_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_EVENT_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_EVENT_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_EVENT_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_EVENT_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_COUNTER_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_COUNTER_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_TIMES_INFO_GOOGLE:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_TIMES_INFO_GOOGLE";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PER_VIEW_ATTRIBUTES_PROPERTIES_NVX:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PER_VIEW_ATTRIBUTES_PROPERTIES_NVX";
            break;
        case VK_STRUCTURE_TYPE_MULTIVIEW_PER_VIEW_ATTRIBUTES_INFO_NVX:
            jdata = "VK_STRUCTURE_TYPE_MULTIVIEW_PER_VIEW_ATTRIBUTES_INFO_NVX";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_SWIZZLE_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_SWIZZLE_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DISCARD_RECTANGLE_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DISCARD_RECTANGLE_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_DISCARD_RECTANGLE_STATE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_DISCARD_RECTANGLE_STATE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CONSERVATIVE_RASTERIZATION_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CONSERVATIVE_RASTERIZATION_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_CONSERVATIVE_STATE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_CONSERVATIVE_STATE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_ENABLE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_ENABLE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_DEPTH_CLIP_STATE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_DEPTH_CLIP_STATE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_HDR_METADATA_EXT:
            jdata = "VK_STRUCTURE_TYPE_HDR_METADATA_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RELAXED_LINE_RASTERIZATION_FEATURES_IMG:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RELAXED_LINE_RASTERIZATION_FEATURES_IMG";
            break;
        case VK_STRUCTURE_TYPE_SHARED_PRESENT_SURFACE_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_SHARED_PRESENT_SURFACE_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_FENCE_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_FENCE_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_FENCE_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_FENCE_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_FENCE_GET_WIN32_HANDLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_FENCE_GET_WIN32_HANDLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_FENCE_FD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_FENCE_FD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_FENCE_GET_FD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_FENCE_GET_FD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_QUERY_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_QUERY_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_QUERY_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_QUERY_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_QUERY_POOL_PERFORMANCE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_QUERY_POOL_PERFORMANCE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_QUERY_SUBMIT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_QUERY_SUBMIT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACQUIRE_PROFILING_LOCK_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACQUIRE_PROFILING_LOCK_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_COUNTER_KHR:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_COUNTER_KHR";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_COUNTER_DESCRIPTION_KHR:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_COUNTER_DESCRIPTION_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_FORMAT_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_FORMAT_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_PROPERTIES_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_PROPERTIES_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_PLANE_PROPERTIES_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_PLANE_PROPERTIES_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_MODE_PROPERTIES_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_MODE_PROPERTIES_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_PLANE_INFO_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_PLANE_INFO_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_PLANE_CAPABILITIES_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_PLANE_CAPABILITIES_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_IOS_SURFACE_CREATE_INFO_MVK:
            jdata = "VK_STRUCTURE_TYPE_IOS_SURFACE_CREATE_INFO_MVK";
            break;
        case VK_STRUCTURE_TYPE_MACOS_SURFACE_CREATE_INFO_MVK:
            jdata = "VK_STRUCTURE_TYPE_MACOS_SURFACE_CREATE_INFO_MVK";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_TAG_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_TAG_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CALLBACK_DATA_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CALLBACK_DATA_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_USAGE_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_USAGE_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_PROPERTIES_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_PROPERTIES_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_PROPERTIES_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_PROPERTIES_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_ANDROID_HARDWARE_BUFFER_INFO_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_ANDROID_HARDWARE_BUFFER_INFO_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_GET_ANDROID_HARDWARE_BUFFER_INFO_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_GET_ANDROID_HARDWARE_BUFFER_INFO_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_FORMAT_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_FORMAT_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_PROPERTIES_2_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_PROPERTIES_2_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GPA_FEATURES_AMD:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GPA_FEATURES_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GPA_PROPERTIES_AMD:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GPA_PROPERTIES_AMD";
            break;
        case VK_STRUCTURE_TYPE_GPA_SAMPLE_BEGIN_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_GPA_SAMPLE_BEGIN_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_GPA_SESSION_CREATE_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_GPA_SESSION_CREATE_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_GPA_DEVICE_CLOCK_MODE_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_GPA_DEVICE_CLOCK_MODE_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GPA_PROPERTIES_2_AMD:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GPA_PROPERTIES_2_AMD";
            break;
        case VK_STRUCTURE_TYPE_GPA_DEVICE_GET_CLOCK_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_GPA_DEVICE_GET_CLOCK_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ENQUEUE_FEATURES_AMDX:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ENQUEUE_FEATURES_AMDX";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ENQUEUE_PROPERTIES_AMDX:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ENQUEUE_PROPERTIES_AMDX";
            break;
        case VK_STRUCTURE_TYPE_EXECUTION_GRAPH_PIPELINE_SCRATCH_SIZE_AMDX:
            jdata = "VK_STRUCTURE_TYPE_EXECUTION_GRAPH_PIPELINE_SCRATCH_SIZE_AMDX";
            break;
        case VK_STRUCTURE_TYPE_EXECUTION_GRAPH_PIPELINE_CREATE_INFO_AMDX:
            jdata = "VK_STRUCTURE_TYPE_EXECUTION_GRAPH_PIPELINE_CREATE_INFO_AMDX";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_NODE_CREATE_INFO_AMDX:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_NODE_CREATE_INFO_AMDX";
            break;
        case VK_STRUCTURE_TYPE_TEXEL_BUFFER_DESCRIPTOR_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_TEXEL_BUFFER_DESCRIPTOR_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_DESCRIPTOR_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_DESCRIPTOR_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_BIND_HEAP_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_BIND_HEAP_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PUSH_DATA_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PUSH_DATA_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_AND_BINDING_MAPPING_EXT:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_AND_BINDING_MAPPING_EXT";
            break;
        case VK_STRUCTURE_TYPE_SHADER_DESCRIPTOR_SET_AND_BINDING_MAPPING_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SHADER_DESCRIPTOR_SET_AND_BINDING_MAPPING_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DATA_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DATA_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_DESCRIPTOR_HEAP_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_DESCRIPTOR_HEAP_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_INDEX_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_INDEX_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_PUSH_DATA_TOKEN_NV:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_PUSH_DATA_TOKEN_NV";
            break;
        case VK_STRUCTURE_TYPE_SUBSAMPLED_IMAGE_FORMAT_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_SUBSAMPLED_IMAGE_FORMAT_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_TENSOR_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_TENSOR_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_ATTACHMENT_SAMPLE_COUNT_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_ATTACHMENT_SAMPLE_COUNT_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_BFLOAT16_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_BFLOAT16_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_SAMPLE_LOCATIONS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SAMPLE_LOCATIONS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_SAMPLE_LOCATIONS_BEGIN_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_SAMPLE_LOCATIONS_BEGIN_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_SAMPLE_LOCATIONS_STATE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_SAMPLE_LOCATIONS_STATE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLE_LOCATIONS_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLE_LOCATIONS_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_MULTISAMPLE_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_MULTISAMPLE_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BLEND_OPERATION_ADVANCED_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BLEND_OPERATION_ADVANCED_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BLEND_OPERATION_ADVANCED_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BLEND_OPERATION_ADVANCED_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_ADVANCED_STATE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_ADVANCED_STATE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_COVERAGE_TO_COLOR_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_COVERAGE_TO_COLOR_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR:
            jdata = "VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_AABBS_DATA_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_AABBS_DATA_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_VERSION_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_VERSION_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_COPY_ACCELERATION_STRUCTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_COPY_ACCELERATION_STRUCTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_COPY_ACCELERATION_STRUCTURE_TO_MEMORY_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_COPY_ACCELERATION_STRUCTURE_TO_MEMORY_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_COPY_MEMORY_TO_ACCELERATION_STRUCTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_COPY_MEMORY_TO_ACCELERATION_STRUCTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_RAY_TRACING_SHADER_GROUP_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RAY_TRACING_SHADER_GROUP_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_INTERFACE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_INTERFACE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_COVERAGE_MODULATION_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_COVERAGE_MODULATION_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_DRM_FORMAT_MODIFIER_PROPERTIES_LIST_EXT:
            jdata = "VK_STRUCTURE_TYPE_DRM_FORMAT_MODIFIER_PROPERTIES_LIST_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_DRM_FORMAT_MODIFIER_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_DRM_FORMAT_MODIFIER_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_LIST_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_LIST_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_EXPLICIT_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_EXPLICIT_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DRM_FORMAT_MODIFIER_PROPERTIES_LIST_2_EXT:
            jdata = "VK_STRUCTURE_TYPE_DRM_FORMAT_MODIFIER_PROPERTIES_LIST_2_EXT";
            break;
        case VK_STRUCTURE_TYPE_VALIDATION_CACHE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_VALIDATION_CACHE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_SHADER_MODULE_VALIDATION_CACHE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SHADER_MODULE_VALIDATION_CACHE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PORTABILITY_SUBSET_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PORTABILITY_SUBSET_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PORTABILITY_SUBSET_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PORTABILITY_SUBSET_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_SHADING_RATE_IMAGE_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_SHADING_RATE_IMAGE_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADING_RATE_IMAGE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADING_RATE_IMAGE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADING_RATE_IMAGE_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADING_RATE_IMAGE_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_COARSE_SAMPLE_ORDER_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_COARSE_SAMPLE_ORDER_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_GEOMETRY_NV:
            jdata = "VK_STRUCTURE_TYPE_GEOMETRY_NV";
            break;
        case VK_STRUCTURE_TYPE_GEOMETRY_TRIANGLES_NV:
            jdata = "VK_STRUCTURE_TYPE_GEOMETRY_TRIANGLES_NV";
            break;
        case VK_STRUCTURE_TYPE_GEOMETRY_AABB_NV:
            jdata = "VK_STRUCTURE_TYPE_GEOMETRY_AABB_NV";
            break;
        case VK_STRUCTURE_TYPE_BIND_ACCELERATION_STRUCTURE_MEMORY_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_BIND_ACCELERATION_STRUCTURE_MEMORY_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_NV:
            jdata = "VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_NV";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_MEMORY_REQUIREMENTS_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_RAY_TRACING_SHADER_GROUP_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_RAY_TRACING_SHADER_GROUP_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_REPRESENTATIVE_FRAGMENT_TEST_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_REPRESENTATIVE_FRAGMENT_TEST_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_REPRESENTATIVE_FRAGMENT_TEST_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_REPRESENTATIVE_FRAGMENT_TEST_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_VIEW_IMAGE_FORMAT_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_VIEW_IMAGE_FORMAT_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_FILTER_CUBIC_IMAGE_VIEW_IMAGE_FORMAT_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_FILTER_CUBIC_IMAGE_VIEW_IMAGE_FORMAT_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_CONVERSION_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_CONVERSION_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ELAPSED_TIMER_QUERY_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ELAPSED_TIMER_QUERY_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_MEMORY_HOST_POINTER_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_MEMORY_HOST_POINTER_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_HOST_POINTER_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_HOST_POINTER_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_MEMORY_HOST_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_MEMORY_HOST_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CLOCK_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CLOCK_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_COMPILER_CONTROL_CREATE_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_COMPILER_CONTROL_CREATE_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_PROPERTIES_AMD:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_PROPERTIES_AMD";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_SESSION_PARAMETERS_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_SESSION_PARAMETERS_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_SESSION_PARAMETERS_ADD_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_SESSION_PARAMETERS_ADD_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_PROFILE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_PROFILE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_PICTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_PICTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_DPB_SLOT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_DPB_SLOT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_MEMORY_OVERALLOCATION_CREATE_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_MEMORY_OVERALLOCATION_CREATE_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_FRAME_TOKEN_GGP:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_FRAME_TOKEN_GGP";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_IMAGE_FOOTPRINT_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_IMAGE_FOOTPRINT_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_EXCLUSIVE_SCISSOR_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_EXCLUSIVE_SCISSOR_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXCLUSIVE_SCISSOR_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXCLUSIVE_SCISSOR_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_CHECKPOINT_DATA_NV:
            jdata = "VK_STRUCTURE_TYPE_CHECKPOINT_DATA_NV";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_CHECKPOINT_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_CHECKPOINT_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_CHECKPOINT_PROPERTIES_2_NV:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_CHECKPOINT_PROPERTIES_2_NV";
            break;
        case VK_STRUCTURE_TYPE_CHECKPOINT_DATA_2_NV:
            jdata = "VK_STRUCTURE_TYPE_CHECKPOINT_DATA_2_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_TIMING_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_TIMING_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_TIMING_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_TIMING_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_TIME_DOMAIN_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_TIME_DOMAIN_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_TIMINGS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_TIMINGS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_TIMING_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_TIMING_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_EXT:
            jdata = "VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_EXT";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_TIMING_SURFACE_CAPABILITIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_TIMING_SURFACE_CAPABILITIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_CALIBRATED_TIMESTAMP_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_CALIBRATED_TIMESTAMP_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INTEGER_FUNCTIONS_2_FEATURES_INTEL:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INTEGER_FUNCTIONS_2_FEATURES_INTEL";
            break;
        case VK_STRUCTURE_TYPE_QUERY_POOL_PERFORMANCE_QUERY_CREATE_INFO_INTEL:
            jdata = "VK_STRUCTURE_TYPE_QUERY_POOL_PERFORMANCE_QUERY_CREATE_INFO_INTEL";
            break;
        case VK_STRUCTURE_TYPE_INITIALIZE_PERFORMANCE_API_INFO_INTEL:
            jdata = "VK_STRUCTURE_TYPE_INITIALIZE_PERFORMANCE_API_INFO_INTEL";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_MARKER_INFO_INTEL:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_MARKER_INFO_INTEL";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_STREAM_MARKER_INFO_INTEL:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_STREAM_MARKER_INFO_INTEL";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_OVERRIDE_INFO_INTEL:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_OVERRIDE_INFO_INTEL";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_CONFIGURATION_ACQUIRE_INFO_INTEL:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_CONFIGURATION_ACQUIRE_INFO_INTEL";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PCI_BUS_INFO_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PCI_BUS_INFO_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_NATIVE_HDR_SURFACE_CAPABILITIES_AMD:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_NATIVE_HDR_SURFACE_CAPABILITIES_AMD";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_DISPLAY_NATIVE_HDR_CREATE_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_DISPLAY_NATIVE_HDR_CREATE_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_IMAGEPIPE_SURFACE_CREATE_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_IMAGEPIPE_SURFACE_CREATE_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_METAL_SURFACE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_METAL_SURFACE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_FRAGMENT_DENSITY_MAP_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_FRAGMENT_DENSITY_MAP_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_FRAGMENT_SHADING_RATE_STATE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_FRAGMENT_SHADING_RATE_STATE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_KHR";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_PROPERTIES_2_AMD:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_PROPERTIES_2_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COHERENT_MEMORY_FEATURES_AMD:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COHERENT_MEMORY_FEATURES_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CONSTANT_DATA_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CONSTANT_DATA_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ABORT_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ABORT_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_FAULT_SHADER_ABORT_MESSAGE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_FAULT_SHADER_ABORT_MESSAGE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ABORT_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ABORT_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_IMAGE_ATOMIC_INT64_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_IMAGE_ATOMIC_INT64_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_QUAD_CONTROL_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_QUAD_CONTROL_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_BUDGET_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_BUDGET_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PRIORITY_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PRIORITY_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_PRIORITY_ALLOCATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_PRIORITY_ALLOCATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_PROTECTED_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_PROTECTED_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEDICATED_ALLOCATION_IMAGE_ALIASING_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEDICATED_ALLOCATION_IMAGE_ALIASING_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_VALIDATION_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_VALIDATION_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_WAIT_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_WAIT_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COVERAGE_REDUCTION_MODE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COVERAGE_REDUCTION_MODE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_COVERAGE_REDUCTION_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_COVERAGE_REDUCTION_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_FRAMEBUFFER_MIXED_SAMPLES_COMBINATION_NV:
            jdata = "VK_STRUCTURE_TYPE_FRAMEBUFFER_MIXED_SAMPLES_COMBINATION_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_INTERLOCK_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_INTERLOCK_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_IMAGE_ARRAYS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_IMAGE_ARRAYS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_PROVOKING_VERTEX_STATE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_PROVOKING_VERTEX_STATE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_FULL_SCREEN_EXCLUSIVE_EXT:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_FULL_SCREEN_EXCLUSIVE_EXT";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_WIN32_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_WIN32_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_FLOAT_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_FLOAT_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_EXECUTABLE_PROPERTIES_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_EXECUTABLE_PROPERTIES_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_STATISTIC_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_STATISTIC_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_INTERNAL_REPRESENTATION_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_INTERNAL_REPRESENTATION_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAP_MEMORY_PLACED_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAP_MEMORY_PLACED_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAP_MEMORY_PLACED_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAP_MEMORY_PLACED_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_MAP_PLACED_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_MAP_PLACED_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_FLOAT_2_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_FLOAT_2_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_GRAPHICS_SHADER_GROUP_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_GRAPHICS_SHADER_GROUP_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_SHADER_GROUPS_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_SHADER_GROUPS_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_NV:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_NV";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_GENERATED_COMMANDS_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_GENERATED_COMMANDS_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_GENERATED_COMMANDS_MEMORY_REQUIREMENTS_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_GENERATED_COMMANDS_MEMORY_REQUIREMENTS_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INHERITED_VIEWPORT_SCISSOR_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INHERITED_VIEWPORT_SCISSOR_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_VIEWPORT_SCISSOR_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_VIEWPORT_SCISSOR_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXEL_BUFFER_ALIGNMENT_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXEL_BUFFER_ALIGNMENT_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_RENDER_PASS_TRANSFORM_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_RENDER_PASS_TRANSFORM_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_TRANSFORM_BEGIN_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_TRANSFORM_BEGIN_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_BIAS_CONTROL_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_BIAS_CONTROL_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEPTH_BIAS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEPTH_BIAS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEPTH_BIAS_REPRESENTATION_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEPTH_BIAS_REPRESENTATION_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_MEMORY_REPORT_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_MEMORY_REPORT_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_DEVICE_MEMORY_REPORT_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_DEVICE_MEMORY_REPORT_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXTURE_COMPRESSION_ASTC_3D_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXTURE_COMPRESSION_ASTC_3D_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_LIBRARY_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_LIBRARY_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_BARRIER_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_BARRIER_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_BARRIER_NV:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_BARRIER_NV";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_BARRIER_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_BARRIER_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_ID_KHR:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_ID_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_ID_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_ID_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_RATE_CONTROL_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_RATE_CONTROL_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_RATE_CONTROL_LAYER_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_RATE_CONTROL_LAYER_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_USAGE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_USAGE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_QUERY_POOL_VIDEO_ENCODE_FEEDBACK_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_QUERY_POOL_VIDEO_ENCODE_FEEDBACK_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_QUALITY_LEVEL_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_QUALITY_LEVEL_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUALITY_LEVEL_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUALITY_LEVEL_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUALITY_LEVEL_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUALITY_LEVEL_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_PARAMETERS_GET_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_PARAMETERS_GET_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_PARAMETERS_FEEDBACK_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_PARAMETERS_FEEDBACK_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DIAGNOSTICS_CONFIG_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DIAGNOSTICS_CONFIG_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_DIAGNOSTICS_CONFIG_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_DIAGNOSTICS_CONFIG_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PERF_HINT_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PERF_HINT_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_QUEUE_PERF_HINT_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_QUEUE_PERF_HINT_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_QUEUE_PERF_HINT_PROPERTIES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_QUEUE_PERF_HINT_PROPERTIES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_3_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_3_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MULTIPLE_WAIT_QUEUES_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MULTIPLE_WAIT_QUEUES_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MULTIPLE_WAIT_QUEUES_PROPERTIES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MULTIPLE_WAIT_QUEUES_PROPERTIES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SPLIT_BARRIER_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SPLIT_BARRIER_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SPLIT_BARRIER_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SPLIT_BARRIER_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_CUDA_MODULE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_CUDA_MODULE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_CUDA_FUNCTION_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_CUDA_FUNCTION_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_CUDA_LAUNCH_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_CUDA_LAUNCH_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUDA_KERNEL_LAUNCH_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUDA_KERNEL_LAUNCH_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUDA_KERNEL_LAUNCH_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUDA_KERNEL_LAUNCH_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_SHADING_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_SHADING_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_SHADING_PROPERTIES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_SHADING_PROPERTIES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_TILE_SHADING_CREATE_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_TILE_SHADING_CREATE_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PER_TILE_BEGIN_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PER_TILE_BEGIN_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PER_TILE_END_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PER_TILE_END_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_DISPATCH_TILE_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_DISPATCH_TILE_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_QUERY_LOW_LATENCY_SUPPORT_NV:
            jdata = "VK_STRUCTURE_TYPE_QUERY_LOW_LATENCY_SUPPORT_NV";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_METAL_OBJECT_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_METAL_OBJECT_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_METAL_OBJECTS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_METAL_OBJECTS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_METAL_DEVICE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_METAL_DEVICE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_METAL_COMMAND_QUEUE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_METAL_COMMAND_QUEUE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_METAL_BUFFER_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_METAL_BUFFER_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_METAL_BUFFER_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_METAL_BUFFER_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_METAL_TEXTURE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_METAL_TEXTURE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_METAL_TEXTURE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_METAL_TEXTURE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_METAL_IO_SURFACE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_METAL_IO_SURFACE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_METAL_IO_SURFACE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_METAL_IO_SURFACE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_EXPORT_METAL_SHARED_EVENT_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXPORT_METAL_SHARED_EVENT_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_METAL_SHARED_EVENT_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_METAL_SHARED_EVENT_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_DENSITY_MAP_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_DENSITY_MAP_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_ADDRESS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_ADDRESS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_GET_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_GET_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_CAPTURE_DESCRIPTOR_DATA_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_CAPTURE_DESCRIPTOR_DATA_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_CAPTURE_DESCRIPTOR_DATA_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_CAPTURE_DESCRIPTOR_DATA_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_CAPTURE_DESCRIPTOR_DATA_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_CAPTURE_DESCRIPTOR_DATA_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_CAPTURE_DESCRIPTOR_DATA_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_CAPTURE_DESCRIPTOR_DATA_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DESCRIPTOR_DATA_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_OPAQUE_CAPTURE_DESCRIPTOR_DATA_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_BUFFER_BINDING_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_BUFFER_BINDING_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_BUFFER_BINDING_PUSH_DESCRIPTOR_BUFFER_HANDLE_EXT:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_BUFFER_BINDING_PUSH_DESCRIPTOR_BUFFER_HANDLE_EXT";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CAPTURE_DESCRIPTOR_DATA_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CAPTURE_DESCRIPTOR_DATA_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_MEMORY_COPY_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_MEMORY_COPY_KHR";
            break;
        case VK_STRUCTURE_TYPE_COPY_DEVICE_MEMORY_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_COPY_DEVICE_MEMORY_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_MEMORY_IMAGE_COPY_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_MEMORY_IMAGE_COPY_KHR";
            break;
        case VK_STRUCTURE_TYPE_COPY_DEVICE_MEMORY_IMAGE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_COPY_DEVICE_MEMORY_IMAGE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_RANGE_BARRIERS_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_RANGE_BARRIERS_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_RANGE_BARRIER_KHR:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_RANGE_BARRIER_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_ADDRESS_COMMANDS_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_ADDRESS_COMMANDS_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_BIND_INDEX_BUFFER_3_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_BIND_INDEX_BUFFER_3_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_BIND_VERTEX_BUFFER_3_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_BIND_VERTEX_BUFFER_3_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DRAW_INDIRECT_2_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DRAW_INDIRECT_2_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DRAW_INDIRECT_COUNT_2_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DRAW_INDIRECT_COUNT_2_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DISPATCH_INDIRECT_2_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DISPATCH_INDIRECT_2_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_2_EXT:
            jdata = "VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_2_EXT";
            break;
        case VK_STRUCTURE_TYPE_BIND_TRANSFORM_FEEDBACK_BUFFER_2_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_BIND_TRANSFORM_FEEDBACK_BUFFER_2_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_MARKER_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_MARKER_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_LIBRARY_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_LIBRARY_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_EARLY_AND_LATE_FRAGMENT_TESTS_FEATURES_AMD:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_EARLY_AND_LATE_FRAGMENT_TESTS_FEATURES_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_BARYCENTRIC_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_BARYCENTRIC_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_BARYCENTRIC_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_BARYCENTRIC_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_UNIFORM_CONTROL_FLOW_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_UNIFORM_CONTROL_FLOW_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_ENUMS_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_ENUMS_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_ENUMS_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_ENUMS_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_FRAGMENT_SHADING_RATE_ENUM_STATE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_FRAGMENT_SHADING_RATE_ENUM_STATE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_MOTION_TRIANGLES_DATA_NV:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_MOTION_TRIANGLES_DATA_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_MOTION_BLUR_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_MOTION_BLUR_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_MOTION_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_MOTION_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_2_PLANE_444_FORMATS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_2_PLANE_444_FORMATS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_2_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_2_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_2_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_2_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_COPY_COMMAND_TRANSFORM_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_COPY_COMMAND_TRANSFORM_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_WORKGROUP_MEMORY_EXPLICIT_LAYOUT_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_WORKGROUP_MEMORY_EXPLICIT_LAYOUT_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_COMPRESSION_CONTROL_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_COMPRESSION_CONTROL_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_COMPRESSION_CONTROL_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_COMPRESSION_CONTROL_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_COMPRESSION_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_COMPRESSION_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ATTACHMENT_FEEDBACK_LOOP_LAYOUT_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ATTACHMENT_FEEDBACK_LOOP_LAYOUT_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_4444_FORMATS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_4444_FORMATS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_FAULT_COUNTS_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_FAULT_COUNTS_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_FAULT_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_FAULT_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RGBA10X6_FORMATS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RGBA10X6_FORMATS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DIRECTFB_SURFACE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DIRECTFB_SURFACE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_INPUT_DYNAMIC_STATE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_INPUT_DYNAMIC_STATE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_VERTEX_INPUT_BINDING_DESCRIPTION_2_EXT:
            jdata = "VK_STRUCTURE_TYPE_VERTEX_INPUT_BINDING_DESCRIPTION_2_EXT";
            break;
        case VK_STRUCTURE_TYPE_VERTEX_INPUT_ATTRIBUTE_DESCRIPTION_2_EXT:
            jdata = "VK_STRUCTURE_TYPE_VERTEX_INPUT_ATTRIBUTE_DESCRIPTION_2_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRM_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRM_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ADDRESS_BINDING_REPORT_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ADDRESS_BINDING_REPORT_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_ADDRESS_BINDING_CALLBACK_DATA_EXT:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_ADDRESS_BINDING_CALLBACK_DATA_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_CONTROL_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_CONTROL_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_DEPTH_CLIP_CONTROL_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_DEPTH_CLIP_CONTROL_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIMITIVE_TOPOLOGY_LIST_RESTART_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIMITIVE_TOPOLOGY_LIST_RESTART_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_MEMORY_ZIRCON_HANDLE_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_MEMORY_ZIRCON_HANDLE_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_ZIRCON_HANDLE_PROPERTIES_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_ZIRCON_HANDLE_PROPERTIES_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_GET_ZIRCON_HANDLE_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_GET_ZIRCON_HANDLE_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_SEMAPHORE_ZIRCON_HANDLE_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_SEMAPHORE_ZIRCON_HANDLE_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_SEMAPHORE_GET_ZIRCON_HANDLE_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_SEMAPHORE_GET_ZIRCON_HANDLE_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_COLLECTION_CREATE_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_COLLECTION_CREATE_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_MEMORY_BUFFER_COLLECTION_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_MEMORY_BUFFER_COLLECTION_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_COLLECTION_IMAGE_CREATE_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_COLLECTION_IMAGE_CREATE_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_COLLECTION_PROPERTIES_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_COLLECTION_PROPERTIES_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_CONSTRAINTS_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_CONSTRAINTS_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_COLLECTION_BUFFER_CREATE_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_COLLECTION_BUFFER_CREATE_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_CONSTRAINTS_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_CONSTRAINTS_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_FORMAT_CONSTRAINTS_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_FORMAT_CONSTRAINTS_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_SYSMEM_COLOR_SPACE_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_SYSMEM_COLOR_SPACE_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_COLLECTION_CONSTRAINTS_INFO_FUCHSIA:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_COLLECTION_CONSTRAINTS_INFO_FUCHSIA";
            break;
        case VK_STRUCTURE_TYPE_SUBPASS_SHADING_PIPELINE_CREATE_INFO_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_SUBPASS_SHADING_PIPELINE_CREATE_INFO_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBPASS_SHADING_FEATURES_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBPASS_SHADING_FEATURES_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBPASS_SHADING_PROPERTIES_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBPASS_SHADING_PROPERTIES_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INVOCATION_MASK_FEATURES_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INVOCATION_MASK_FEATURES_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_GET_REMOTE_ADDRESS_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_GET_REMOTE_ADDRESS_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_MEMORY_RDMA_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_MEMORY_RDMA_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_PROPERTIES_IDENTIFIER_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_PROPERTIES_IDENTIFIER_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_PROPERTIES_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_PROPERTIES_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAME_BOUNDARY_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAME_BOUNDARY_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_FRAME_BOUNDARY_EXT:
            jdata = "VK_STRUCTURE_TYPE_FRAME_BOUNDARY_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SUBPASS_RESOLVE_PERFORMANCE_QUERY_EXT:
            jdata = "VK_STRUCTURE_TYPE_SUBPASS_RESOLVE_PERFORMANCE_QUERY_EXT";
            break;
        case VK_STRUCTURE_TYPE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SCREEN_SURFACE_CREATE_INFO_QNX:
            jdata = "VK_STRUCTURE_TYPE_SCREEN_SURFACE_CREATE_INFO_QNX";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COLOR_WRITE_ENABLE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COLOR_WRITE_ENABLE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_COLOR_WRITE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_COLOR_WRITE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIMITIVES_GENERATED_QUERY_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIMITIVES_GENERATED_QUERY_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_MAINTENANCE_1_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_MAINTENANCE_1_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_UNTYPED_POINTERS_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_UNTYPED_POINTERS_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_RGB_CONVERSION_FEATURES_VALVE:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_RGB_CONVERSION_FEATURES_VALVE";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_RGB_CONVERSION_CAPABILITIES_VALVE:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_RGB_CONVERSION_CAPABILITIES_VALVE";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_PROFILE_RGB_CONVERSION_INFO_VALVE:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_PROFILE_RGB_CONVERSION_INFO_VALVE";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_RGB_CONVERSION_CREATE_INFO_VALVE:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_RGB_CONVERSION_CREATE_INFO_VALVE";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_VIEW_MIN_LOD_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_VIEW_MIN_LOD_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_MIN_LOD_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_MIN_LOD_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTI_DRAW_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTI_DRAW_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTI_DRAW_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTI_DRAW_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_2D_VIEW_OF_3D_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_2D_VIEW_OF_3D_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_TILE_IMAGE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_TILE_IMAGE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_TILE_IMAGE_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_TILE_IMAGE_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_MICROMAP_BUILD_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MICROMAP_BUILD_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_MICROMAP_VERSION_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MICROMAP_VERSION_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_COPY_MICROMAP_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_COPY_MICROMAP_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_COPY_MICROMAP_TO_MEMORY_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_COPY_MICROMAP_TO_MEMORY_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_COPY_MEMORY_TO_MICROMAP_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_COPY_MEMORY_TO_MICROMAP_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPACITY_MICROMAP_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPACITY_MICROMAP_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPACITY_MICROMAP_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPACITY_MICROMAP_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_MICROMAP_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MICROMAP_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_MICROMAP_BUILD_SIZES_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MICROMAP_BUILD_SIZES_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_TRIANGLES_OPACITY_MICROMAP_EXT:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_TRIANGLES_OPACITY_MICROMAP_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DISPLACEMENT_MICROMAP_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DISPLACEMENT_MICROMAP_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DISPLACEMENT_MICROMAP_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DISPLACEMENT_MICROMAP_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_TRIANGLES_DISPLACEMENT_MICROMAP_NV:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_TRIANGLES_DISPLACEMENT_MICROMAP_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_CULLING_SHADER_FEATURES_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_CULLING_SHADER_FEATURES_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_CULLING_SHADER_PROPERTIES_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_CULLING_SHADER_PROPERTIES_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_CULLING_SHADER_VRS_FEATURES_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_CULLING_SHADER_VRS_FEATURES_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BORDER_COLOR_SWIZZLE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BORDER_COLOR_SWIZZLE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_BORDER_COLOR_COMPONENT_MAPPING_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_BORDER_COLOR_COMPONENT_MAPPING_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PAGEABLE_DEVICE_LOCAL_MEMORY_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PAGEABLE_DEVICE_LOCAL_MEMORY_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_QUEUE_SHADER_CORE_CONTROL_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_QUEUE_SHADER_CORE_CONTROL_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_DISPATCH_PARAMETERS_ARM:
            jdata = "VK_STRUCTURE_TYPE_DISPATCH_PARAMETERS_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_DISPATCH_PARAMETERS_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCHEDULING_CONTROLS_DISPATCH_PARAMETERS_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_SLICED_VIEW_OF_3D_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_SLICED_VIEW_OF_3D_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_SLICED_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_SLICED_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_SET_HOST_MAPPING_FEATURES_VALVE:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_SET_HOST_MAPPING_FEATURES_VALVE";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_BINDING_REFERENCE_VALVE:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_BINDING_REFERENCE_VALVE";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_HOST_MAPPING_INFO_VALVE:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_HOST_MAPPING_INFO_VALVE";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NON_SEAMLESS_CUBE_MAP_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NON_SEAMLESS_CUBE_MAP_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RENDER_PASS_STRIPED_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RENDER_PASS_STRIPED_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RENDER_PASS_STRIPED_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RENDER_PASS_STRIPED_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_STRIPE_BEGIN_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_STRIPE_BEGIN_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_STRIPE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_STRIPE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_STRIPE_SUBMIT_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_STRIPE_SUBMIT_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COPY_MEMORY_INDIRECT_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COPY_MEMORY_INDIRECT_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_COMPUTE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_COMPUTE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_INDIRECT_BUFFER_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_INDIRECT_BUFFER_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_INDIRECT_DEVICE_ADDRESS_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_INDIRECT_DEVICE_ADDRESS_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_LINEAR_SWEPT_SPHERES_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_LINEAR_SWEPT_SPHERES_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_LINEAR_SWEPT_SPHERES_DATA_NV:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_LINEAR_SWEPT_SPHERES_DATA_NV";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_SPHERES_DATA_NV:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_SPHERES_DATA_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LINEAR_COLOR_ATTACHMENT_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LINEAR_COLOR_ATTACHMENT_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MAXIMAL_RECONVERGENCE_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MAXIMAL_RECONVERGENCE_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_COMPRESSION_CONTROL_SWAPCHAIN_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_COMPRESSION_CONTROL_SWAPCHAIN_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_PROPERTIES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_PROPERTIES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_SAMPLE_WEIGHT_CREATE_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_SAMPLE_WEIGHT_CREATE_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NESTED_COMMAND_BUFFER_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NESTED_COMMAND_BUFFER_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NESTED_COMMAND_BUFFER_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NESTED_COMMAND_BUFFER_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_NATIVE_BUFFER_USAGE_OHOS:
            jdata = "VK_STRUCTURE_TYPE_NATIVE_BUFFER_USAGE_OHOS";
            break;
        case VK_STRUCTURE_TYPE_NATIVE_BUFFER_PROPERTIES_OHOS:
            jdata = "VK_STRUCTURE_TYPE_NATIVE_BUFFER_PROPERTIES_OHOS";
            break;
        case VK_STRUCTURE_TYPE_NATIVE_BUFFER_FORMAT_PROPERTIES_OHOS:
            jdata = "VK_STRUCTURE_TYPE_NATIVE_BUFFER_FORMAT_PROPERTIES_OHOS";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_NATIVE_BUFFER_INFO_OHOS:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_NATIVE_BUFFER_INFO_OHOS";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_GET_NATIVE_BUFFER_INFO_OHOS:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_GET_NATIVE_BUFFER_INFO_OHOS";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_FORMAT_OHOS:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_FORMAT_OHOS";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_ACQUIRE_UNMODIFIED_EXT:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_ACQUIRE_UNMODIFIED_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBPASS_MERGE_FEEDBACK_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBPASS_MERGE_FEEDBACK_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_CREATION_CONTROL_EXT:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_CREATION_CONTROL_EXT";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_CREATION_FEEDBACK_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_CREATION_FEEDBACK_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_SUBPASS_FEEDBACK_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_SUBPASS_FEEDBACK_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DIRECT_DRIVER_LOADING_INFO_LUNARG:
            jdata = "VK_STRUCTURE_TYPE_DIRECT_DRIVER_LOADING_INFO_LUNARG";
            break;
        case VK_STRUCTURE_TYPE_DIRECT_DRIVER_LOADING_LIST_LUNARG:
            jdata = "VK_STRUCTURE_TYPE_DIRECT_DRIVER_LOADING_LIST_LUNARG";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_VIEW_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_VIEW_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_BIND_TENSOR_MEMORY_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_BIND_TENSOR_MEMORY_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_TENSOR_ARM:
            jdata = "VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_TENSOR_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TENSOR_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TENSOR_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_FORMAT_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_FORMAT_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_DESCRIPTION_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_DESCRIPTION_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_MEMORY_REQUIREMENTS_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_MEMORY_REQUIREMENTS_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_MEMORY_BARRIER_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_MEMORY_BARRIER_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TENSOR_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TENSOR_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_TENSOR_MEMORY_REQUIREMENTS_ARM:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_TENSOR_MEMORY_REQUIREMENTS_ARM";
            break;
        case VK_STRUCTURE_TYPE_COPY_TENSOR_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_COPY_TENSOR_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_COPY_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_COPY_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_DEPENDENCY_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_DEPENDENCY_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO_TENSOR_ARM:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO_TENSOR_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_TENSOR_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_TENSOR_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_TENSOR_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_TENSOR_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_TENSOR_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_TENSOR_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_TENSOR_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_TENSOR_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_TENSOR_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_TENSOR_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_DESCRIPTOR_GET_TENSOR_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DESCRIPTOR_GET_TENSOR_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_CAPTURE_DESCRIPTOR_DATA_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_CAPTURE_DESCRIPTOR_DATA_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_VIEW_CAPTURE_DESCRIPTOR_DATA_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_VIEW_CAPTURE_DESCRIPTOR_DATA_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_FRAME_BOUNDARY_TENSORS_ARM:
            jdata = "VK_STRUCTURE_TYPE_FRAME_BOUNDARY_TENSORS_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MODULE_IDENTIFIER_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MODULE_IDENTIFIER_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MODULE_IDENTIFIER_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MODULE_IDENTIFIER_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_MODULE_IDENTIFIER_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_MODULE_IDENTIFIER_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_SHADER_MODULE_IDENTIFIER_EXT:
            jdata = "VK_STRUCTURE_TYPE_SHADER_MODULE_IDENTIFIER_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPTICAL_FLOW_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPTICAL_FLOW_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPTICAL_FLOW_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPTICAL_FLOW_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_OPTICAL_FLOW_IMAGE_FORMAT_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_OPTICAL_FLOW_IMAGE_FORMAT_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_OPTICAL_FLOW_IMAGE_FORMAT_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_OPTICAL_FLOW_IMAGE_FORMAT_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_OPTICAL_FLOW_SESSION_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_OPTICAL_FLOW_SESSION_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_OPTICAL_FLOW_EXECUTE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_OPTICAL_FLOW_EXECUTE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_OPTICAL_FLOW_SESSION_CREATE_PRIVATE_DATA_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_OPTICAL_FLOW_SESSION_CREATE_PRIVATE_DATA_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_DITHERING_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_DITHERING_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_FORMAT_RESOLVE_FEATURES_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_FORMAT_RESOLVE_FEATURES_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_FORMAT_RESOLVE_PROPERTIES_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_FORMAT_RESOLVE_PROPERTIES_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_RESOLVE_PROPERTIES_ANDROID:
            jdata = "VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_RESOLVE_PROPERTIES_ANDROID";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ANTI_LAG_FEATURES_AMD:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ANTI_LAG_FEATURES_AMD";
            break;
        case VK_STRUCTURE_TYPE_ANTI_LAG_DATA_AMD:
            jdata = "VK_STRUCTURE_TYPE_ANTI_LAG_DATA_AMD";
            break;
        case VK_STRUCTURE_TYPE_ANTI_LAG_PRESENTATION_INFO_AMD:
            jdata = "VK_STRUCTURE_TYPE_ANTI_LAG_PRESENTATION_INFO_AMD";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DENSE_GEOMETRY_FORMAT_FEATURES_AMDX:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DENSE_GEOMETRY_FORMAT_FEATURES_AMDX";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DENSE_GEOMETRY_FORMAT_TRIANGLES_DATA_AMDX:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DENSE_GEOMETRY_FORMAT_TRIANGLES_DATA_AMDX";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_ID_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_ID_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_ID_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_ID_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_ID_2_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_ID_2_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_WAIT_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_WAIT_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_WAIT_2_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_WAIT_2_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PRESENT_WAIT_2_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PRESENT_WAIT_2_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_POSITION_FETCH_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_POSITION_FETCH_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_BINARY_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_BINARY_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_BINARY_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_BINARY_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_BINARY_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_BINARY_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_BINARY_KEY_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_BINARY_KEY_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_BINARY_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_BINARY_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_RELEASE_CAPTURED_PIPELINE_DATA_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RELEASE_CAPTURED_PIPELINE_DATA_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_BINARY_DATA_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_BINARY_DATA_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_PIPELINE_BINARY_INTERNAL_CACHE_CONTROL_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_PIPELINE_BINARY_INTERNAL_CACHE_CONTROL_KHR";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_BINARY_HANDLES_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_BINARY_HANDLES_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_PROPERTIES_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_PROPERTIES_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_TILE_PROPERTIES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_TILE_PROPERTIES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_AMIGO_PROFILING_FEATURES_SEC:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_AMIGO_PROFILING_FEATURES_SEC";
            break;
        case VK_STRUCTURE_TYPE_AMIGO_PROFILING_SUBMIT_INFO_SEC:
            jdata = "VK_STRUCTURE_TYPE_AMIGO_PROFILING_SUBMIT_INFO_SEC";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_PRESENT_MODE_KHR:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_PRESENT_MODE_KHR";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_PRESENT_SCALING_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_PRESENT_SCALING_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_PRESENT_MODE_COMPATIBILITY_KHR:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_PRESENT_MODE_COMPATIBILITY_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SWAPCHAIN_MAINTENANCE_1_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SWAPCHAIN_MAINTENANCE_1_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_FENCE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_FENCE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_MODES_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_MODES_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_MODE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_MODE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_SCALING_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_SCALING_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_RELEASE_SWAPCHAIN_IMAGES_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RELEASE_SWAPCHAIN_IMAGES_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PER_VIEW_VIEWPORTS_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PER_VIEW_VIEWPORTS_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_VECTOR_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_VECTOR_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_SPARSE_ADDRESS_SPACE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_SPARSE_ADDRESS_SPACE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_SPARSE_ADDRESS_SPACE_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_SPARSE_ADDRESS_SPACE_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MUTABLE_DESCRIPTOR_TYPE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MUTABLE_DESCRIPTOR_TYPE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_MUTABLE_DESCRIPTOR_TYPE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MUTABLE_DESCRIPTOR_TYPE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_VERTEX_ATTRIBUTES_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_VERTEX_ATTRIBUTES_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_VERTEX_ATTRIBUTES_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_VERTEX_ATTRIBUTES_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_BUILTINS_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_BUILTINS_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_BUILTINS_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CORE_BUILTINS_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_UNUSED_ATTACHMENTS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_UNUSED_ATTACHMENTS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INTERNALLY_SYNCHRONIZED_QUEUES_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INTERNALLY_SYNCHRONIZED_QUEUES_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_LATENCY_SLEEP_MODE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_LATENCY_SLEEP_MODE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_LATENCY_SLEEP_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_LATENCY_SLEEP_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_SET_LATENCY_MARKER_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_SET_LATENCY_MARKER_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_GET_LATENCY_MARKER_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_GET_LATENCY_MARKER_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_LATENCY_TIMINGS_FRAME_REPORT_NV:
            jdata = "VK_STRUCTURE_TYPE_LATENCY_TIMINGS_FRAME_REPORT_NV";
            break;
        case VK_STRUCTURE_TYPE_LATENCY_SUBMISSION_PRESENT_ID_NV:
            jdata = "VK_STRUCTURE_TYPE_LATENCY_SUBMISSION_PRESENT_ID_NV";
            break;
        case VK_STRUCTURE_TYPE_OUT_OF_BAND_QUEUE_TYPE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_OUT_OF_BAND_QUEUE_TYPE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_LATENCY_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_LATENCY_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_LATENCY_SURFACE_CAPABILITIES_NV:
            jdata = "VK_STRUCTURE_TYPE_LATENCY_SURFACE_CAPABILITIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_RESOURCE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_RESOURCE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_CONSTANT_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_CONSTANT_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_MEMORY_REQUIREMENTS_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_MEMORY_REQUIREMENTS_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_BIND_DATA_GRAPH_PIPELINE_SESSION_MEMORY_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_BIND_DATA_GRAPH_PIPELINE_SESSION_MEMORY_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DATA_GRAPH_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DATA_GRAPH_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SHADER_MODULE_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SHADER_MODULE_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_PROPERTY_QUERY_RESULT_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_PROPERTY_QUERY_RESULT_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_COMPILER_CONTROL_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_COMPILER_CONTROL_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_REQUIREMENTS_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_REQUIREMENTS_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_REQUIREMENT_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_BIND_POINT_REQUIREMENT_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_IDENTIFIER_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_IDENTIFIER_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_DISPATCH_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_DISPATCH_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PROCESSING_ENGINE_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PROCESSING_ENGINE_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROCESSING_ENGINE_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROCESSING_ENGINE_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_QUEUE_FAMILY_DATA_GRAPH_PROCESSING_ENGINE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_QUEUE_FAMILY_DATA_GRAPH_PROCESSING_ENGINE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_CONSTANT_TENSOR_SEMI_STRUCTURED_SPARSITY_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_CONSTANT_TENSOR_SEMI_STRUCTURED_SPARSITY_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_TOSA_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_TOSA_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PER_VIEW_RENDER_AREAS_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PER_VIEW_RENDER_AREAS_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_MULTIVIEW_PER_VIEW_RENDER_AREAS_RENDER_PASS_BEGIN_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_MULTIVIEW_PER_VIEW_RENDER_AREAS_RENDER_PASS_BEGIN_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_PICTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_PICTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_PROFILE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_PROFILE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_SESSION_PARAMETERS_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_SESSION_PARAMETERS_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_DPB_SLOT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_DPB_SLOT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_SESSION_PARAMETERS_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_SESSION_PARAMETERS_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_PICTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_PICTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_DPB_SLOT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_DPB_SLOT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_AV1_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_AV1_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_PROFILE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_PROFILE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_RATE_CONTROL_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_RATE_CONTROL_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_RATE_CONTROL_LAYER_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_RATE_CONTROL_LAYER_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_QUALITY_LEVEL_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_QUALITY_LEVEL_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_SESSION_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_SESSION_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_GOP_REMAINING_FRAME_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_GOP_REMAINING_FRAME_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_DECODE_VP9_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_DECODE_VP9_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_VP9_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_VP9_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_VP9_PICTURE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_VP9_PICTURE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_VP9_PROFILE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_VP9_PROFILE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_MAINTENANCE_1_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_MAINTENANCE_1_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_INLINE_QUERY_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_INLINE_QUERY_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PER_STAGE_DESCRIPTOR_SET_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PER_STAGE_DESCRIPTOR_SET_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_2_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_2_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_2_PROPERTIES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_PROCESSING_2_PROPERTIES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_BLOCK_MATCH_WINDOW_CREATE_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_BLOCK_MATCH_WINDOW_CREATE_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_CUBIC_WEIGHTS_CREATE_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_CUBIC_WEIGHTS_CREATE_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUBIC_WEIGHTS_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUBIC_WEIGHTS_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_BLIT_IMAGE_CUBIC_WEIGHTS_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_BLIT_IMAGE_CUBIC_WEIGHTS_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_DEGAMMA_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_DEGAMMA_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_YCBCR_DEGAMMA_CREATE_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_YCBCR_DEGAMMA_CREATE_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUBIC_CLAMP_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUBIC_CLAMP_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ATTACHMENT_FEEDBACK_LOOP_DYNAMIC_STATE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ATTACHMENT_FEEDBACK_LOOP_DYNAMIC_STATE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_UNIFIED_IMAGE_LAYOUTS_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_UNIFIED_IMAGE_LAYOUTS_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_ATTACHMENT_FEEDBACK_LOOP_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_ATTACHMENT_FEEDBACK_LOOP_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_SCREEN_BUFFER_PROPERTIES_QNX:
            jdata = "VK_STRUCTURE_TYPE_SCREEN_BUFFER_PROPERTIES_QNX";
            break;
        case VK_STRUCTURE_TYPE_SCREEN_BUFFER_FORMAT_PROPERTIES_QNX:
            jdata = "VK_STRUCTURE_TYPE_SCREEN_BUFFER_FORMAT_PROPERTIES_QNX";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_SCREEN_BUFFER_INFO_QNX:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_SCREEN_BUFFER_INFO_QNX";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_FORMAT_QNX:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_FORMAT_QNX";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_MEMORY_SCREEN_BUFFER_FEATURES_QNX:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_MEMORY_SCREEN_BUFFER_FEATURES_QNX";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LAYERED_DRIVER_PROPERTIES_MSFT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LAYERED_DRIVER_PROPERTIES_MSFT";
            break;
        case VK_STRUCTURE_TYPE_CALIBRATED_TIMESTAMP_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_CALIBRATED_TIMESTAMP_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_SET_DESCRIPTOR_BUFFER_OFFSETS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_SET_DESCRIPTOR_BUFFER_OFFSETS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_BIND_DESCRIPTOR_BUFFER_EMBEDDED_SAMPLERS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_BIND_DESCRIPTOR_BUFFER_EMBEDDED_SAMPLERS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_POOL_OVERALLOCATION_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_POOL_OVERALLOCATION_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_MEMORY_HEAP_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_MEMORY_HEAP_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_MEMORY_HEAP_PROPERTIES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_MEMORY_HEAP_PROPERTIES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_TILE_MEMORY_REQUIREMENTS_QCOM:
            jdata = "VK_STRUCTURE_TYPE_TILE_MEMORY_REQUIREMENTS_QCOM";
            break;
        case VK_STRUCTURE_TYPE_TILE_MEMORY_BIND_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_TILE_MEMORY_BIND_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_TILE_MEMORY_SIZE_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_TILE_MEMORY_SIZE_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COPY_MEMORY_INDIRECT_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COPY_MEMORY_INDIRECT_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COPY_MEMORY_INDIRECT_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COPY_MEMORY_INDIRECT_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_COPY_MEMORY_INDIRECT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_COPY_MEMORY_INDIRECT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_COPY_MEMORY_TO_IMAGE_INDIRECT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_COPY_MEMORY_TO_IMAGE_INDIRECT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_DECOMPRESSION_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_DECOMPRESSION_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_DECOMPRESSION_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_DECOMPRESSION_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_DECOMPRESS_MEMORY_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_DECOMPRESS_MEMORY_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_SURFACE_STEREO_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_SURFACE_STEREO_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_DISPLAY_MODE_STEREO_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_DISPLAY_MODE_STEREO_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_INTRA_REFRESH_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_INTRA_REFRESH_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_INTRA_REFRESH_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_INTRA_REFRESH_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_INTRA_REFRESH_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_INTRA_REFRESH_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_REFERENCE_INTRA_REFRESH_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_REFERENCE_INTRA_REFRESH_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_INTRA_REFRESH_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_INTRA_REFRESH_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUANTIZATION_MAP_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUANTIZATION_MAP_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_FORMAT_QUANTIZATION_MAP_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_FORMAT_QUANTIZATION_MAP_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUANTIZATION_MAP_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUANTIZATION_MAP_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUANTIZATION_MAP_SESSION_PARAMETERS_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUANTIZATION_MAP_SESSION_PARAMETERS_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_QUANTIZATION_MAP_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_QUANTIZATION_MAP_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_QUANTIZATION_MAP_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_QUANTIZATION_MAP_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_QUANTIZATION_MAP_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_H265_QUANTIZATION_MAP_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_FORMAT_H265_QUANTIZATION_MAP_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_FORMAT_H265_QUANTIZATION_MAP_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_QUANTIZATION_MAP_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_AV1_QUANTIZATION_MAP_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_FORMAT_AV1_QUANTIZATION_MAP_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_FORMAT_AV1_QUANTIZATION_MAP_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAW_ACCESS_CHAINS_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAW_ACCESS_CHAINS_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_COMPUTE_QUEUE_DEVICE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_COMPUTE_QUEUE_DEVICE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_COMPUTE_QUEUE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_COMPUTE_QUEUE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_EXTERNAL_COMPUTE_QUEUE_DATA_PARAMS_NV:
            jdata = "VK_STRUCTURE_TYPE_EXTERNAL_COMPUTE_QUEUE_DATA_PARAMS_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_COMPUTE_QUEUE_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_COMPUTE_QUEUE_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_RELAXED_EXTENDED_INSTRUCTION_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_RELAXED_EXTENDED_INSTRUCTION_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMMAND_BUFFER_INHERITANCE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMMAND_BUFFER_INHERITANCE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_7_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_7_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_7_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_7_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LAYERED_API_PROPERTIES_LIST_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LAYERED_API_PROPERTIES_LIST_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LAYERED_API_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LAYERED_API_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LAYERED_API_VULKAN_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LAYERED_API_VULKAN_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_FLOAT16_VECTOR_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_FLOAT16_VECTOR_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_REPLICATED_COMPOSITES_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_REPLICATED_COMPOSITES_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_EXPLICIT_TILING_FORMAT_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_EXPLICIT_TILING_FORMAT_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_TENSOR_ROLLING_BACKING_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_TENSOR_ROLLING_BACKING_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT8_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT8_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_VALIDATION_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_VALIDATION_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_ACCELERATION_STRUCTURE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_ACCELERATION_STRUCTURE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_ACCELERATION_STRUCTURE_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CLUSTER_ACCELERATION_STRUCTURE_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_CLUSTERS_BOTTOM_LEVEL_INPUT_NV:
            jdata = "VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_CLUSTERS_BOTTOM_LEVEL_INPUT_NV";
            break;
        case VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_TRIANGLE_CLUSTER_INPUT_NV:
            jdata = "VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_TRIANGLE_CLUSTER_INPUT_NV";
            break;
        case VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_MOVE_OBJECTS_INPUT_NV:
            jdata = "VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_MOVE_OBJECTS_INPUT_NV";
            break;
        case VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_INPUT_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_INPUT_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_COMMANDS_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_CLUSTER_ACCELERATION_STRUCTURE_COMMANDS_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CLUSTER_ACCELERATION_STRUCTURE_CREATE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CLUSTER_ACCELERATION_STRUCTURE_CREATE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PARTITIONED_ACCELERATION_STRUCTURE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PARTITIONED_ACCELERATION_STRUCTURE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PARTITIONED_ACCELERATION_STRUCTURE_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PARTITIONED_ACCELERATION_STRUCTURE_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_PARTITIONED_ACCELERATION_STRUCTURE_NV:
            jdata = "VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_PARTITIONED_ACCELERATION_STRUCTURE_NV";
            break;
        case VK_STRUCTURE_TYPE_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCES_INPUT_NV:
            jdata = "VK_STRUCTURE_TYPE_PARTITIONED_ACCELERATION_STRUCTURE_INSTANCES_INPUT_NV";
            break;
        case VK_STRUCTURE_TYPE_BUILD_PARTITIONED_ACCELERATION_STRUCTURE_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_BUILD_PARTITIONED_ACCELERATION_STRUCTURE_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PARTITIONED_ACCELERATION_STRUCTURE_FLAGS_NV:
            jdata = "VK_STRUCTURE_TYPE_PARTITIONED_ACCELERATION_STRUCTURE_FLAGS_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_GENERATED_COMMANDS_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_GENERATED_COMMANDS_MEMORY_REQUIREMENTS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_GENERATED_COMMANDS_MEMORY_REQUIREMENTS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_GENERATED_COMMANDS_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_GENERATED_COMMANDS_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_EXT:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_EXT";
            break;
        case VK_STRUCTURE_TYPE_WRITE_INDIRECT_EXECUTION_SET_PIPELINE_EXT:
            jdata = "VK_STRUCTURE_TYPE_WRITE_INDIRECT_EXECUTION_SET_PIPELINE_EXT";
            break;
        case VK_STRUCTURE_TYPE_WRITE_INDIRECT_EXECUTION_SET_SHADER_EXT:
            jdata = "VK_STRUCTURE_TYPE_WRITE_INDIRECT_EXECUTION_SET_SHADER_EXT";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_PIPELINE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_PIPELINE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_SHADER_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_SHADER_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_SHADER_LAYOUT_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_SHADER_LAYOUT_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_GENERATED_COMMANDS_PIPELINE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_GENERATED_COMMANDS_PIPELINE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_GENERATED_COMMANDS_SHADER_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_GENERATED_COMMANDS_SHADER_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_FAULT_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_FAULT_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_DEVICE_FAULT_DEBUG_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_DEVICE_FAULT_DEBUG_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_8_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_8_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_BARRIER_ACCESS_FLAGS_3_KHR:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_BARRIER_ACCESS_FLAGS_3_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ALIGNMENT_CONTROL_FEATURES_MESA:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ALIGNMENT_CONTROL_FEATURES_MESA";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ALIGNMENT_CONTROL_PROPERTIES_MESA:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ALIGNMENT_CONTROL_PROPERTIES_MESA";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_ALIGNMENT_CONTROL_CREATE_INFO_MESA:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_ALIGNMENT_CONTROL_CREATE_INFO_MESA";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FMA_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FMA_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PUSH_CONSTANT_BANK_INFO_NV:
            jdata = "VK_STRUCTURE_TYPE_PUSH_CONSTANT_BANK_INFO_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLAMP_CONTROL_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLAMP_CONTROL_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_DEPTH_CLAMP_CONTROL_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_DEPTH_CLAMP_CONTROL_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_9_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_9_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_9_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_9_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_OWNERSHIP_TRANSFER_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_OWNERSHIP_TRANSFER_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_MAINTENANCE_2_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_MAINTENANCE_2_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_INLINE_SESSION_PARAMETERS_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H264_INLINE_SESSION_PARAMETERS_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_INLINE_SESSION_PARAMETERS_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_H265_INLINE_SESSION_PARAMETERS_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_INLINE_SESSION_PARAMETERS_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_DECODE_AV1_INLINE_SESSION_PARAMETERS_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_CREATE_INFO_OHOS:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_CREATE_INFO_OHOS";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HDR_VIVID_FEATURES_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HDR_VIVID_FEATURES_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_HDR_VIVID_DYNAMIC_METADATA_HUAWEI:
            jdata = "VK_STRUCTURE_TYPE_HDR_VIVID_DYNAMIC_METADATA_HUAWEI";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_2_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_2_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_FLEXIBLE_DIMENSIONS_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_FLEXIBLE_DIMENSIONS_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_2_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_2_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_OPACITY_MICROMAP_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_OPACITY_MICROMAP_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_FEEDBACK_2_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VIDEO_ENCODE_FEEDBACK_2_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_VIDEO_ENCODE_FEEDBACK_2_CAPABILITIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_VIDEO_ENCODE_FEEDBACK_2_CAPABILITIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_QUERY_POOL_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_QUERY_POOL_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMPORT_MEMORY_METAL_HANDLE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMPORT_MEMORY_METAL_HANDLE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_METAL_HANDLE_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_METAL_HANDLE_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_MEMORY_GET_METAL_HANDLE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_MEMORY_GET_METAL_HANDLE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLAMP_ZERO_ONE_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLAMP_ZERO_ONE_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_COUNTERS_BY_REGION_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_COUNTERS_BY_REGION_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_COUNTERS_BY_REGION_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_COUNTERS_BY_REGION_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_COUNTER_ARM:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_COUNTER_ARM";
            break;
        case VK_STRUCTURE_TYPE_PERFORMANCE_COUNTER_DESCRIPTION_ARM:
            jdata = "VK_STRUCTURE_TYPE_PERFORMANCE_COUNTER_DESCRIPTION_ARM";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_PERFORMANCE_COUNTERS_BY_REGION_BEGIN_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_PERFORMANCE_COUNTERS_BY_REGION_BEGIN_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INSTRUMENTATION_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INSTRUMENTATION_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INSTRUMENTATION_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INSTRUMENTATION_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_SHADER_INSTRUMENTATION_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_SHADER_INSTRUMENTATION_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_SHADER_INSTRUMENTATION_METRIC_DESCRIPTION_ARM:
            jdata = "VK_STRUCTURE_TYPE_SHADER_INSTRUMENTATION_METRIC_DESCRIPTION_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_ROBUSTNESS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_ROBUSTNESS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FORMAT_PACK_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FORMAT_PACK_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_LAYERED_FEATURES_VALVE:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_LAYERED_FEATURES_VALVE";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_LAYERED_PROPERTIES_VALVE:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_LAYERED_PROPERTIES_VALVE";
            break;
        case VK_STRUCTURE_TYPE_PIPELINE_FRAGMENT_DENSITY_MAP_LAYERED_CREATE_INFO_VALVE:
            jdata = "VK_STRUCTURE_TYPE_PIPELINE_FRAGMENT_DENSITY_MAP_LAYERED_CREATE_INFO_VALVE";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_SET_PRESENT_CONFIG_NV:
            jdata = "VK_STRUCTURE_TYPE_SET_PRESENT_CONFIG_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_METERING_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_METERING_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTISAMPLED_RENDER_TO_SWAPCHAIN_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTISAMPLED_RENDER_TO_SWAPCHAIN_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_SWAPCHAIN_FLAGS_SURFACE_CAPABILITIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_SWAPCHAIN_FLAGS_SURFACE_CAPABILITIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_OFFSET_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_OFFSET_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_OFFSET_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_OFFSET_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_RENDER_PASS_FRAGMENT_DENSITY_MAP_OFFSET_END_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_RENDER_PASS_FRAGMENT_DENSITY_MAP_OFFSET_END_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ZERO_INITIALIZE_DEVICE_MEMORY_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ZERO_INITIALIZE_DEVICE_MEMORY_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_MODE_FIFO_LATEST_READY_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_MODE_FIFO_LATEST_READY_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPACITY_MICROMAP_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPACITY_MICROMAP_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPACITY_MICROMAP_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPACITY_MICROMAP_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_MICROMAP_DATA_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_MICROMAP_DATA_KHR";
            break;
        case VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_TRIANGLES_OPACITY_MICROMAP_KHR:
            jdata = "VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_TRIANGLES_OPACITY_MICROMAP_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_64_BIT_INDEXING_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_64_BIT_INDEXING_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_RESOLVE_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_RESOLVE_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_BEGIN_CUSTOM_RESOLVE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_BEGIN_CUSTOM_RESOLVE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_CUSTOM_RESOLVE_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_CUSTOM_RESOLVE_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DATA_GRAPH_MODEL_FEATURES_QCOM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DATA_GRAPH_MODEL_FEATURES_QCOM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_BUILTIN_MODEL_CREATE_INFO_QCOM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_BUILTIN_MODEL_CREATE_INFO_QCOM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_10_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_10_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_10_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_10_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_FLAGS_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_FLAGS_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_RENDERING_END_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RENDERING_END_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_RESOLVE_IMAGE_MODE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_RESOLVE_IMAGE_MODE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DATA_GRAPH_OPTICAL_FLOW_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DATA_GRAPH_OPTICAL_FLOW_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_OPTICAL_FLOW_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_OPTICAL_FLOW_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_OPTICAL_FLOW_IMAGE_FORMAT_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_OPTICAL_FLOW_IMAGE_FORMAT_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_OPTICAL_FLOW_IMAGE_FORMAT_PROPERTIES_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_OPTICAL_FLOW_IMAGE_FORMAT_PROPERTIES_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_OPTICAL_FLOW_DISPATCH_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_OPTICAL_FLOW_DISPATCH_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_OPTICAL_FLOW_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_OPTICAL_FLOW_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_RESOURCE_INFO_IMAGE_LAYOUT_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_RESOURCE_INFO_IMAGE_LAYOUT_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SINGLE_NODE_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SINGLE_NODE_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SINGLE_NODE_CONNECTION_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SINGLE_NODE_CONNECTION_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_LONG_VECTOR_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_LONG_VECTOR_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_LONG_VECTOR_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_LONG_VECTOR_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_CACHE_INCREMENTAL_MODE_FEATURES_SEC:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_CACHE_INCREMENTAL_MODE_FEATURES_SEC";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_UNIFORM_BUFFER_UNSIZED_ARRAY_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_UNIFORM_BUFFER_UNSIZED_ARRAY_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_COMPUTE_OCCUPANCY_PRIORITY_PARAMETERS_NV:
            jdata = "VK_STRUCTURE_TYPE_COMPUTE_OCCUPANCY_PRIORITY_PARAMETERS_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_OCCUPANCY_PRIORITY_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_OCCUPANCY_PRIORITY_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTI_LEVEL_ACCELERATION_STRUCTURE_FEATURES_AMDX:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTI_LEVEL_ACCELERATION_STRUCTURE_FEATURES_AMDX";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_LIBRARY_GROUP_HANDLES_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_LIBRARY_GROUP_HANDLES_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_11_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_11_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_QUEUE_FAMILY_OPTIMAL_IMAGE_TRANSFER_GRANULARITY_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_QUEUE_FAMILY_OPTIMAL_IMAGE_TRANSFER_GRANULARITY_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_MAINTENANCE_1_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_MAINTENANCE_1_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_INFO_2_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_INFO_2_EXT";
            break;
        case VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_PROPERTIES_2_EXT:
            jdata = "VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_PROPERTIES_2_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_PARTITIONED_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_PARTITIONED_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_UBM_SURFACE_CREATE_INFO_SEC:
            jdata = "VK_STRUCTURE_TYPE_UBM_SURFACE_CREATE_INFO_SEC";
            break;
        case VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_4_KHR:
            jdata = "VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_4_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_CREATE_FLAGS_2_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_CREATE_FLAGS_2_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_USAGE_FLAGS_2_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_USAGE_FLAGS_2_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_2_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_2_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_FLAGS_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_FLAGS_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_STENCIL_USAGE_2_CREATE_INFO_KHR:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_STENCIL_USAGE_2_CREATE_INFO_KHR";
            break;
        case VK_STRUCTURE_TYPE_SHARED_PRESENT_SURFACE_CAPABILITIES_2_KHR:
            jdata = "VK_STRUCTURE_TYPE_SHARED_PRESENT_SURFACE_CAPABILITIES_2_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_LAYOUTS_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_LAYOUTS_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OCP_MICROSCALING_TYPES_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OCP_MICROSCALING_TYPES_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MIXED_FLOAT_DOT_PRODUCT_FEATURES_VALVE:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MIXED_FLOAT_DOT_PRODUCT_FEATURES_VALVE";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_THROTTLE_HINT_FEATURES_SEC:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_THROTTLE_HINT_FEATURES_SEC";
            break;
        case VK_STRUCTURE_TYPE_THROTTLE_HINT_SUBMIT_INFO_SEC:
            jdata = "VK_STRUCTURE_TYPE_THROTTLE_HINT_SUBMIT_INFO_SEC";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_NEURAL_STATISTICS_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_NEURAL_STATISTICS_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_NEURAL_STATISTICS_CREATE_INFO_ARM:
            jdata = "VK_STRUCTURE_TYPE_DATA_GRAPH_PIPELINE_SESSION_NEURAL_STATISTICS_CREATE_INFO_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DATA_GRAPH_NEURAL_ACCELERATOR_STATISTICS_FEATURES_ARM:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DATA_GRAPH_NEURAL_ACCELERATOR_STATISTICS_FEATURES_ARM";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_SEMAPHORE_DRM_SYNCOBJ_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_SEMAPHORE_DRM_SYNCOBJ_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIMITIVE_RESTART_INDEX_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIMITIVE_RESTART_INDEX_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ADDRESS_BINDING_UNRESTRICTED_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ADDRESS_BINDING_UNRESTRICTED_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_12_FEATURES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_12_FEATURES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_12_PROPERTIES_KHR:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_12_PROPERTIES_KHR";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_TILING_CONTROL_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_TILING_CONTROL_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_IMAGE_TILING_CONTROL_CREATE_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_IMAGE_TILING_CONTROL_CREATE_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_DECODE_VECTOR_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_DECODE_VECTOR_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_VECTOR_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_VECTOR_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_VECTOR_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_VECTOR_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_COOPERATIVE_VECTOR_PROPERTIES_EXT:
            jdata = "VK_STRUCTURE_TYPE_COOPERATIVE_VECTOR_PROPERTIES_EXT";
            break;
        case VK_STRUCTURE_TYPE_CONVERT_COOPERATIVE_VECTOR_MATRIX_INFO_EXT:
            jdata = "VK_STRUCTURE_TYPE_CONVERT_COOPERATIVE_VECTOR_MATRIX_INFO_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_EARLY_AND_LATE_FRAGMENT_TESTS_FEATURES_EXT:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_EARLY_AND_LATE_FRAGMENT_TESTS_FEATURES_EXT";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIVATE_DATA_BASE_HANDLE_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIVATE_DATA_BASE_HANDLE_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INFO_PROPERTIES_INTEL:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INFO_PROPERTIES_INTEL";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_ALLOCATION_ALIGNMENT_FEATURES_VALVE:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_ALLOCATION_ALIGNMENT_FEATURES_VALVE";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_ALLOCATION_ALIGNMENT_PROPERTIES_VALVE:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_ALLOCATION_ALIGNMENT_PROPERTIES_VALVE";
            break;
        case VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_ALIGNMENT_ALLOCATE_INFO_VALVE:
            jdata = "VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_ALIGNMENT_ALLOCATE_INFO_VALVE";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_IMAGE_MIPMAPS_FEATURES_NV:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_IMAGE_MIPMAPS_FEATURES_NV";
            break;
        case VK_STRUCTURE_TYPE_YCBCR_IMAGE_MIPMAPS_IMAGE_FORMAT_PROPERTIES_NV:
            jdata = "VK_STRUCTURE_TYPE_YCBCR_IMAGE_MIPMAPS_IMAGE_FORMAT_PROPERTIES_NV";
            break;
        case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HDR_SMPTE_ST_209450_FEATURES_GOOGLE:
            jdata = "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HDR_SMPTE_ST_209450_FEATURES_GOOGLE";
            break;
        case VK_STRUCTURE_TYPE_HDR_SMPTE_ST_209450_GOOGLE:
            jdata = "VK_STRUCTURE_TYPE_HDR_SMPTE_ST_209450_GOOGLE";
            break;
        case VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_HDR_SMPTE_ST_209450_GOOGLE:
            jdata = "VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_HDR_SMPTE_ST_209450_GOOGLE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSubgroupFeatureFlagBits& value)
{
    switch (value) {
        case VK_SUBGROUP_FEATURE_BASIC_BIT:
            jdata = "VK_SUBGROUP_FEATURE_BASIC_BIT";
            break;
        case VK_SUBGROUP_FEATURE_VOTE_BIT:
            jdata = "VK_SUBGROUP_FEATURE_VOTE_BIT";
            break;
        case VK_SUBGROUP_FEATURE_ARITHMETIC_BIT:
            jdata = "VK_SUBGROUP_FEATURE_ARITHMETIC_BIT";
            break;
        case VK_SUBGROUP_FEATURE_BALLOT_BIT:
            jdata = "VK_SUBGROUP_FEATURE_BALLOT_BIT";
            break;
        case VK_SUBGROUP_FEATURE_SHUFFLE_BIT:
            jdata = "VK_SUBGROUP_FEATURE_SHUFFLE_BIT";
            break;
        case VK_SUBGROUP_FEATURE_SHUFFLE_RELATIVE_BIT:
            jdata = "VK_SUBGROUP_FEATURE_SHUFFLE_RELATIVE_BIT";
            break;
        case VK_SUBGROUP_FEATURE_CLUSTERED_BIT:
            jdata = "VK_SUBGROUP_FEATURE_CLUSTERED_BIT";
            break;
        case VK_SUBGROUP_FEATURE_QUAD_BIT:
            jdata = "VK_SUBGROUP_FEATURE_QUAD_BIT";
            break;
        case VK_SUBGROUP_FEATURE_ROTATE_BIT:
            jdata = "VK_SUBGROUP_FEATURE_ROTATE_BIT";
            break;
        case VK_SUBGROUP_FEATURE_ROTATE_CLUSTERED_BIT:
            jdata = "VK_SUBGROUP_FEATURE_ROTATE_CLUSTERED_BIT";
            break;
        case VK_SUBGROUP_FEATURE_PARTITIONED_BIT_EXT:
            jdata = "VK_SUBGROUP_FEATURE_PARTITIONED_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSubmitFlagBits& value)
{
    switch (value) {
        case VK_SUBMIT_PROTECTED_BIT:
            jdata = "VK_SUBMIT_PROTECTED_BIT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSubpassContents& value)
{
    switch (value) {
        case VK_SUBPASS_CONTENTS_INLINE:
            jdata = "VK_SUBPASS_CONTENTS_INLINE";
            break;
        case VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS:
            jdata = "VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS";
            break;
        case VK_SUBPASS_CONTENTS_INLINE_AND_SECONDARY_COMMAND_BUFFERS_KHR:
            jdata = "VK_SUBPASS_CONTENTS_INLINE_AND_SECONDARY_COMMAND_BUFFERS_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSubpassDescriptionFlagBits& value)
{
    switch (value) {
        case VK_SUBPASS_DESCRIPTION_PER_VIEW_ATTRIBUTES_BIT_NVX:
            jdata = "VK_SUBPASS_DESCRIPTION_PER_VIEW_ATTRIBUTES_BIT_NVX";
            break;
        case VK_SUBPASS_DESCRIPTION_PER_VIEW_POSITION_X_ONLY_BIT_NVX:
            jdata = "VK_SUBPASS_DESCRIPTION_PER_VIEW_POSITION_X_ONLY_BIT_NVX";
            break;
        case VK_SUBPASS_DESCRIPTION_TILE_SHADING_APRON_BIT_QCOM:
            jdata = "VK_SUBPASS_DESCRIPTION_TILE_SHADING_APRON_BIT_QCOM";
            break;
        case VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_COLOR_ACCESS_BIT_EXT:
            jdata = "VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_COLOR_ACCESS_BIT_EXT";
            break;
        case VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT:
            jdata = "VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT";
            break;
        case VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT:
            jdata = "VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT";
            break;
        case VK_SUBPASS_DESCRIPTION_ENABLE_LEGACY_DITHERING_BIT_EXT:
            jdata = "VK_SUBPASS_DESCRIPTION_ENABLE_LEGACY_DITHERING_BIT_EXT";
            break;
        case VK_SUBPASS_DESCRIPTION_FRAGMENT_REGION_BIT_EXT:
            jdata = "VK_SUBPASS_DESCRIPTION_FRAGMENT_REGION_BIT_EXT";
            break;
        case VK_SUBPASS_DESCRIPTION_CUSTOM_RESOLVE_BIT_EXT:
            jdata = "VK_SUBPASS_DESCRIPTION_CUSTOM_RESOLVE_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSubpassMergeStatusEXT& value)
{
    switch (value) {
        case VK_SUBPASS_MERGE_STATUS_MERGED_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_MERGED_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_DISALLOWED_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_DISALLOWED_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_SIDE_EFFECTS_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_SIDE_EFFECTS_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_SAMPLES_MISMATCH_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_SAMPLES_MISMATCH_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_VIEWS_MISMATCH_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_VIEWS_MISMATCH_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_ALIASING_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_ALIASING_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_DEPENDENCIES_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_DEPENDENCIES_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_INCOMPATIBLE_INPUT_ATTACHMENT_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_INCOMPATIBLE_INPUT_ATTACHMENT_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_TOO_MANY_ATTACHMENTS_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_TOO_MANY_ATTACHMENTS_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_INSUFFICIENT_STORAGE_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_INSUFFICIENT_STORAGE_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_DEPTH_STENCIL_COUNT_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_DEPTH_STENCIL_COUNT_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_RESOLVE_ATTACHMENT_REUSE_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_RESOLVE_ATTACHMENT_REUSE_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_SINGLE_SUBPASS_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_SINGLE_SUBPASS_EXT";
            break;
        case VK_SUBPASS_MERGE_STATUS_NOT_MERGED_UNSPECIFIED_EXT:
            jdata = "VK_SUBPASS_MERGE_STATUS_NOT_MERGED_UNSPECIFIED_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSurfaceCounterFlagBitsEXT& value)
{
    switch (value) {
        case VK_SURFACE_COUNTER_VBLANK_BIT_EXT:
            jdata = "VK_SURFACE_COUNTER_VBLANK_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSurfaceTransformFlagBitsKHR& value)
{
    switch (value) {
        case VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR";
            break;
        case VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR";
            break;
        case VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR";
            break;
        case VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR";
            break;
        case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_BIT_KHR";
            break;
        case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_90_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_90_BIT_KHR";
            break;
        case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_180_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_180_BIT_KHR";
            break;
        case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_270_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_270_BIT_KHR";
            break;
        case VK_SURFACE_TRANSFORM_INHERIT_BIT_KHR:
            jdata = "VK_SURFACE_TRANSFORM_INHERIT_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSwapchainCreateFlagBitsKHR& value)
{
    switch (value) {
        case VK_SWAPCHAIN_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR:
            jdata = "VK_SWAPCHAIN_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR";
            break;
        case VK_SWAPCHAIN_CREATE_PROTECTED_BIT_KHR:
            jdata = "VK_SWAPCHAIN_CREATE_PROTECTED_BIT_KHR";
            break;
        case VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR:
            jdata = "VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR";
            break;
        case VK_SWAPCHAIN_CREATE_PRESENT_TIMING_BIT_EXT:
            jdata = "VK_SWAPCHAIN_CREATE_PRESENT_TIMING_BIT_EXT";
            break;
        case VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR:
            jdata = "VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR";
            break;
        case VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR:
            jdata = "VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR";
            break;
        case VK_SWAPCHAIN_CREATE_DEFERRED_MEMORY_ALLOCATION_BIT_KHR:
            jdata = "VK_SWAPCHAIN_CREATE_DEFERRED_MEMORY_ALLOCATION_BIT_KHR";
            break;
        case VK_SWAPCHAIN_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT:
            jdata = "VK_SWAPCHAIN_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkSystemAllocationScope& value)
{
    switch (value) {
        case VK_SYSTEM_ALLOCATION_SCOPE_COMMAND:
            jdata = "VK_SYSTEM_ALLOCATION_SCOPE_COMMAND";
            break;
        case VK_SYSTEM_ALLOCATION_SCOPE_OBJECT:
            jdata = "VK_SYSTEM_ALLOCATION_SCOPE_OBJECT";
            break;
        case VK_SYSTEM_ALLOCATION_SCOPE_CACHE:
            jdata = "VK_SYSTEM_ALLOCATION_SCOPE_CACHE";
            break;
        case VK_SYSTEM_ALLOCATION_SCOPE_DEVICE:
            jdata = "VK_SYSTEM_ALLOCATION_SCOPE_DEVICE";
            break;
        case VK_SYSTEM_ALLOCATION_SCOPE_INSTANCE:
            jdata = "VK_SYSTEM_ALLOCATION_SCOPE_INSTANCE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkTensorTilingARM& value)
{
    switch (value) {
        case VK_TENSOR_TILING_OPTIMAL_ARM:
            jdata = "VK_TENSOR_TILING_OPTIMAL_ARM";
            break;
        case VK_TENSOR_TILING_LINEAR_ARM:
            jdata = "VK_TENSOR_TILING_LINEAR_ARM";
            break;
        case VK_TENSOR_TILING_BRICK_16_WIDE_ARM:
            jdata = "VK_TENSOR_TILING_BRICK_16_WIDE_ARM";
            break;
        case VK_TENSOR_TILING_BRICK_8_WIDE_ARM:
            jdata = "VK_TENSOR_TILING_BRICK_8_WIDE_ARM";
            break;
        case VK_TENSOR_TILING_BRICK_4_WIDE_ARM:
            jdata = "VK_TENSOR_TILING_BRICK_4_WIDE_ARM";
            break;
        case VK_TENSOR_TILING_BLOCK_U_INTERLEAVED_ARM:
            jdata = "VK_TENSOR_TILING_BLOCK_U_INTERLEAVED_ARM";
            break;
        case VK_TENSOR_TILING_BLOCK_U_INTERLEAVED_64K_ARM:
            jdata = "VK_TENSOR_TILING_BLOCK_U_INTERLEAVED_64K_ARM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkTessellationDomainOrigin& value)
{
    switch (value) {
        case VK_TESSELLATION_DOMAIN_ORIGIN_UPPER_LEFT:
            jdata = "VK_TESSELLATION_DOMAIN_ORIGIN_UPPER_LEFT";
            break;
        case VK_TESSELLATION_DOMAIN_ORIGIN_LOWER_LEFT:
            jdata = "VK_TESSELLATION_DOMAIN_ORIGIN_LOWER_LEFT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkThrottleHintTypeSEC& value)
{
    switch (value) {
        case VK_THROTTLE_HINT_TYPE_DEFAULT_SEC:
            jdata = "VK_THROTTLE_HINT_TYPE_DEFAULT_SEC";
            break;
        case VK_THROTTLE_HINT_TYPE_LOW_SEC:
            jdata = "VK_THROTTLE_HINT_TYPE_LOW_SEC";
            break;
        case VK_THROTTLE_HINT_TYPE_HIGH_SEC:
            jdata = "VK_THROTTLE_HINT_TYPE_HIGH_SEC";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkTileShadingRenderPassFlagBitsQCOM& value)
{
    switch (value) {
        case VK_TILE_SHADING_RENDER_PASS_ENABLE_BIT_QCOM:
            jdata = "VK_TILE_SHADING_RENDER_PASS_ENABLE_BIT_QCOM";
            break;
        case VK_TILE_SHADING_RENDER_PASS_PER_TILE_EXECUTION_BIT_QCOM:
            jdata = "VK_TILE_SHADING_RENDER_PASS_PER_TILE_EXECUTION_BIT_QCOM";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkTimeDomainKHR& value)
{
    switch (value) {
        case VK_TIME_DOMAIN_DEVICE_KHR:
            jdata = "VK_TIME_DOMAIN_DEVICE_KHR";
            break;
        case VK_TIME_DOMAIN_CLOCK_MONOTONIC_KHR:
            jdata = "VK_TIME_DOMAIN_CLOCK_MONOTONIC_KHR";
            break;
        case VK_TIME_DOMAIN_CLOCK_MONOTONIC_RAW_KHR:
            jdata = "VK_TIME_DOMAIN_CLOCK_MONOTONIC_RAW_KHR";
            break;
        case VK_TIME_DOMAIN_QUERY_PERFORMANCE_COUNTER_KHR:
            jdata = "VK_TIME_DOMAIN_QUERY_PERFORMANCE_COUNTER_KHR";
            break;
        case VK_TIME_DOMAIN_PRESENT_STAGE_LOCAL_EXT:
            jdata = "VK_TIME_DOMAIN_PRESENT_STAGE_LOCAL_EXT";
            break;
        case VK_TIME_DOMAIN_SWAPCHAIN_LOCAL_EXT:
            jdata = "VK_TIME_DOMAIN_SWAPCHAIN_LOCAL_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkToolPurposeFlagBits& value)
{
    switch (value) {
        case VK_TOOL_PURPOSE_VALIDATION_BIT:
            jdata = "VK_TOOL_PURPOSE_VALIDATION_BIT";
            break;
        case VK_TOOL_PURPOSE_PROFILING_BIT:
            jdata = "VK_TOOL_PURPOSE_PROFILING_BIT";
            break;
        case VK_TOOL_PURPOSE_TRACING_BIT:
            jdata = "VK_TOOL_PURPOSE_TRACING_BIT";
            break;
        case VK_TOOL_PURPOSE_ADDITIONAL_FEATURES_BIT:
            jdata = "VK_TOOL_PURPOSE_ADDITIONAL_FEATURES_BIT";
            break;
        case VK_TOOL_PURPOSE_MODIFYING_FEATURES_BIT:
            jdata = "VK_TOOL_PURPOSE_MODIFYING_FEATURES_BIT";
            break;
        case VK_TOOL_PURPOSE_DEBUG_REPORTING_BIT_EXT:
            jdata = "VK_TOOL_PURPOSE_DEBUG_REPORTING_BIT_EXT";
            break;
        case VK_TOOL_PURPOSE_DEBUG_MARKERS_BIT_EXT:
            jdata = "VK_TOOL_PURPOSE_DEBUG_MARKERS_BIT_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkValidationCacheHeaderVersionEXT& value)
{
    switch (value) {
        case VK_VALIDATION_CACHE_HEADER_VERSION_ONE_EXT:
            jdata = "VK_VALIDATION_CACHE_HEADER_VERSION_ONE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkValidationCheckEXT& value)
{
    switch (value) {
        case VK_VALIDATION_CHECK_ALL_EXT:
            jdata = "VK_VALIDATION_CHECK_ALL_EXT";
            break;
        case VK_VALIDATION_CHECK_SHADERS_EXT:
            jdata = "VK_VALIDATION_CHECK_SHADERS_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkValidationFeatureDisableEXT& value)
{
    switch (value) {
        case VK_VALIDATION_FEATURE_DISABLE_ALL_EXT:
            jdata = "VK_VALIDATION_FEATURE_DISABLE_ALL_EXT";
            break;
        case VK_VALIDATION_FEATURE_DISABLE_SHADERS_EXT:
            jdata = "VK_VALIDATION_FEATURE_DISABLE_SHADERS_EXT";
            break;
        case VK_VALIDATION_FEATURE_DISABLE_THREAD_SAFETY_EXT:
            jdata = "VK_VALIDATION_FEATURE_DISABLE_THREAD_SAFETY_EXT";
            break;
        case VK_VALIDATION_FEATURE_DISABLE_API_PARAMETERS_EXT:
            jdata = "VK_VALIDATION_FEATURE_DISABLE_API_PARAMETERS_EXT";
            break;
        case VK_VALIDATION_FEATURE_DISABLE_OBJECT_LIFETIMES_EXT:
            jdata = "VK_VALIDATION_FEATURE_DISABLE_OBJECT_LIFETIMES_EXT";
            break;
        case VK_VALIDATION_FEATURE_DISABLE_CORE_CHECKS_EXT:
            jdata = "VK_VALIDATION_FEATURE_DISABLE_CORE_CHECKS_EXT";
            break;
        case VK_VALIDATION_FEATURE_DISABLE_UNIQUE_HANDLES_EXT:
            jdata = "VK_VALIDATION_FEATURE_DISABLE_UNIQUE_HANDLES_EXT";
            break;
        case VK_VALIDATION_FEATURE_DISABLE_SHADER_VALIDATION_CACHE_EXT:
            jdata = "VK_VALIDATION_FEATURE_DISABLE_SHADER_VALIDATION_CACHE_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkValidationFeatureEnableEXT& value)
{
    switch (value) {
        case VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_EXT:
            jdata = "VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_EXT";
            break;
        case VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_RESERVE_BINDING_SLOT_EXT:
            jdata = "VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_RESERVE_BINDING_SLOT_EXT";
            break;
        case VK_VALIDATION_FEATURE_ENABLE_BEST_PRACTICES_EXT:
            jdata = "VK_VALIDATION_FEATURE_ENABLE_BEST_PRACTICES_EXT";
            break;
        case VK_VALIDATION_FEATURE_ENABLE_DEBUG_PRINTF_EXT:
            jdata = "VK_VALIDATION_FEATURE_ENABLE_DEBUG_PRINTF_EXT";
            break;
        case VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT:
            jdata = "VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVendorId& value)
{
    switch (value) {
        case VK_VENDOR_ID_KHRONOS:
            jdata = "VK_VENDOR_ID_KHRONOS";
            break;
        case VK_VENDOR_ID_VIV:
            jdata = "VK_VENDOR_ID_VIV";
            break;
        case VK_VENDOR_ID_VSI:
            jdata = "VK_VENDOR_ID_VSI";
            break;
        case VK_VENDOR_ID_KAZAN:
            jdata = "VK_VENDOR_ID_KAZAN";
            break;
        case VK_VENDOR_ID_CODEPLAY:
            jdata = "VK_VENDOR_ID_CODEPLAY";
            break;
        case VK_VENDOR_ID_MESA:
            jdata = "VK_VENDOR_ID_MESA";
            break;
        case VK_VENDOR_ID_POCL:
            jdata = "VK_VENDOR_ID_POCL";
            break;
        case VK_VENDOR_ID_MOBILEYE:
            jdata = "VK_VENDOR_ID_MOBILEYE";
            break;
        case VK_VENDOR_ID_APE:
            jdata = "VK_VENDOR_ID_APE";
            break;
        case VK_VENDOR_ID_APEX:
            jdata = "VK_VENDOR_ID_APEX";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVertexInputRate& value)
{
    switch (value) {
        case VK_VERTEX_INPUT_RATE_VERTEX:
            jdata = "VK_VERTEX_INPUT_RATE_VERTEX";
            break;
        case VK_VERTEX_INPUT_RATE_INSTANCE:
            jdata = "VK_VERTEX_INPUT_RATE_INSTANCE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoCapabilityFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_CAPABILITY_PROTECTED_CONTENT_BIT_KHR:
            jdata = "VK_VIDEO_CAPABILITY_PROTECTED_CONTENT_BIT_KHR";
            break;
        case VK_VIDEO_CAPABILITY_SEPARATE_REFERENCE_IMAGES_BIT_KHR:
            jdata = "VK_VIDEO_CAPABILITY_SEPARATE_REFERENCE_IMAGES_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoChromaSubsamplingFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_CHROMA_SUBSAMPLING_INVALID_KHR:
            jdata = "VK_VIDEO_CHROMA_SUBSAMPLING_INVALID_KHR";
            break;
        case VK_VIDEO_CHROMA_SUBSAMPLING_MONOCHROME_BIT_KHR:
            jdata = "VK_VIDEO_CHROMA_SUBSAMPLING_MONOCHROME_BIT_KHR";
            break;
        case VK_VIDEO_CHROMA_SUBSAMPLING_420_BIT_KHR:
            jdata = "VK_VIDEO_CHROMA_SUBSAMPLING_420_BIT_KHR";
            break;
        case VK_VIDEO_CHROMA_SUBSAMPLING_422_BIT_KHR:
            jdata = "VK_VIDEO_CHROMA_SUBSAMPLING_422_BIT_KHR";
            break;
        case VK_VIDEO_CHROMA_SUBSAMPLING_444_BIT_KHR:
            jdata = "VK_VIDEO_CHROMA_SUBSAMPLING_444_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoCodecOperationFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_CODEC_OPERATION_NONE_KHR:
            jdata = "VK_VIDEO_CODEC_OPERATION_NONE_KHR";
            break;
        case VK_VIDEO_CODEC_OPERATION_ENCODE_H264_BIT_KHR:
            jdata = "VK_VIDEO_CODEC_OPERATION_ENCODE_H264_BIT_KHR";
            break;
        case VK_VIDEO_CODEC_OPERATION_ENCODE_H265_BIT_KHR:
            jdata = "VK_VIDEO_CODEC_OPERATION_ENCODE_H265_BIT_KHR";
            break;
        case VK_VIDEO_CODEC_OPERATION_DECODE_H264_BIT_KHR:
            jdata = "VK_VIDEO_CODEC_OPERATION_DECODE_H264_BIT_KHR";
            break;
        case VK_VIDEO_CODEC_OPERATION_DECODE_H265_BIT_KHR:
            jdata = "VK_VIDEO_CODEC_OPERATION_DECODE_H265_BIT_KHR";
            break;
        case VK_VIDEO_CODEC_OPERATION_DECODE_AV1_BIT_KHR:
            jdata = "VK_VIDEO_CODEC_OPERATION_DECODE_AV1_BIT_KHR";
            break;
        case VK_VIDEO_CODEC_OPERATION_ENCODE_AV1_BIT_KHR:
            jdata = "VK_VIDEO_CODEC_OPERATION_ENCODE_AV1_BIT_KHR";
            break;
        case VK_VIDEO_CODEC_OPERATION_DECODE_VP9_BIT_KHR:
            jdata = "VK_VIDEO_CODEC_OPERATION_DECODE_VP9_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoCodingControlFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_CODING_CONTROL_RESET_BIT_KHR:
            jdata = "VK_VIDEO_CODING_CONTROL_RESET_BIT_KHR";
            break;
        case VK_VIDEO_CODING_CONTROL_ENCODE_RATE_CONTROL_BIT_KHR:
            jdata = "VK_VIDEO_CODING_CONTROL_ENCODE_RATE_CONTROL_BIT_KHR";
            break;
        case VK_VIDEO_CODING_CONTROL_ENCODE_QUALITY_LEVEL_BIT_KHR:
            jdata = "VK_VIDEO_CODING_CONTROL_ENCODE_QUALITY_LEVEL_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoComponentBitDepthFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_COMPONENT_BIT_DEPTH_INVALID_KHR:
            jdata = "VK_VIDEO_COMPONENT_BIT_DEPTH_INVALID_KHR";
            break;
        case VK_VIDEO_COMPONENT_BIT_DEPTH_8_BIT_KHR:
            jdata = "VK_VIDEO_COMPONENT_BIT_DEPTH_8_BIT_KHR";
            break;
        case VK_VIDEO_COMPONENT_BIT_DEPTH_10_BIT_KHR:
            jdata = "VK_VIDEO_COMPONENT_BIT_DEPTH_10_BIT_KHR";
            break;
        case VK_VIDEO_COMPONENT_BIT_DEPTH_12_BIT_KHR:
            jdata = "VK_VIDEO_COMPONENT_BIT_DEPTH_12_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoDecodeCapabilityFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_DECODE_CAPABILITY_DPB_AND_OUTPUT_COINCIDE_BIT_KHR:
            jdata = "VK_VIDEO_DECODE_CAPABILITY_DPB_AND_OUTPUT_COINCIDE_BIT_KHR";
            break;
        case VK_VIDEO_DECODE_CAPABILITY_DPB_AND_OUTPUT_DISTINCT_BIT_KHR:
            jdata = "VK_VIDEO_DECODE_CAPABILITY_DPB_AND_OUTPUT_DISTINCT_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoDecodeH264PictureLayoutFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_PROGRESSIVE_KHR:
            jdata = "VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_PROGRESSIVE_KHR";
            break;
        case VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_INTERLACED_INTERLEAVED_LINES_BIT_KHR:
            jdata = "VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_INTERLACED_INTERLEAVED_LINES_BIT_KHR";
            break;
        case VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_INTERLACED_SEPARATE_PLANES_BIT_KHR:
            jdata = "VK_VIDEO_DECODE_H264_PICTURE_LAYOUT_INTERLACED_SEPARATE_PLANES_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoDecodeUsageFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_DECODE_USAGE_DEFAULT_KHR:
            jdata = "VK_VIDEO_DECODE_USAGE_DEFAULT_KHR";
            break;
        case VK_VIDEO_DECODE_USAGE_TRANSCODING_BIT_KHR:
            jdata = "VK_VIDEO_DECODE_USAGE_TRANSCODING_BIT_KHR";
            break;
        case VK_VIDEO_DECODE_USAGE_OFFLINE_BIT_KHR:
            jdata = "VK_VIDEO_DECODE_USAGE_OFFLINE_BIT_KHR";
            break;
        case VK_VIDEO_DECODE_USAGE_STREAMING_BIT_KHR:
            jdata = "VK_VIDEO_DECODE_USAGE_STREAMING_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1CapabilityFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_AV1_CAPABILITY_PER_RATE_CONTROL_GROUP_MIN_MAX_Q_INDEX_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_CAPABILITY_PER_RATE_CONTROL_GROUP_MIN_MAX_Q_INDEX_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_CAPABILITY_GENERATE_OBU_EXTENSION_HEADER_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_CAPABILITY_GENERATE_OBU_EXTENSION_HEADER_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_CAPABILITY_PRIMARY_REFERENCE_CDF_ONLY_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_CAPABILITY_PRIMARY_REFERENCE_CDF_ONLY_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_CAPABILITY_FRAME_SIZE_OVERRIDE_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_CAPABILITY_FRAME_SIZE_OVERRIDE_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_CAPABILITY_MOTION_VECTOR_SCALING_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_CAPABILITY_MOTION_VECTOR_SCALING_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_CAPABILITY_COMPOUND_PREDICTION_INTRA_REFRESH_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_CAPABILITY_COMPOUND_PREDICTION_INTRA_REFRESH_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1PredictionModeKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_AV1_PREDICTION_MODE_INTRA_ONLY_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_PREDICTION_MODE_INTRA_ONLY_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_PREDICTION_MODE_SINGLE_REFERENCE_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_PREDICTION_MODE_SINGLE_REFERENCE_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_PREDICTION_MODE_UNIDIRECTIONAL_COMPOUND_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_PREDICTION_MODE_UNIDIRECTIONAL_COMPOUND_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_PREDICTION_MODE_BIDIRECTIONAL_COMPOUND_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_PREDICTION_MODE_BIDIRECTIONAL_COMPOUND_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1RateControlFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REGULAR_GOP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REGULAR_GOP_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_TEMPORAL_LAYER_PATTERN_DYADIC_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_RATE_CONTROL_TEMPORAL_LAYER_PATTERN_DYADIC_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REFERENCE_PATTERN_DYADIC_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_RATE_CONTROL_REFERENCE_PATTERN_DYADIC_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1RateControlGroupKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_GROUP_INTRA_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_RATE_CONTROL_GROUP_INTRA_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_GROUP_PREDICTIVE_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_RATE_CONTROL_GROUP_PREDICTIVE_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_RATE_CONTROL_GROUP_BIPREDICTIVE_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_RATE_CONTROL_GROUP_BIPREDICTIVE_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1StdFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_AV1_STD_UNIFORM_TILE_SPACING_FLAG_SET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_STD_UNIFORM_TILE_SPACING_FLAG_SET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_STD_SKIP_MODE_PRESENT_UNSET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_STD_SKIP_MODE_PRESENT_UNSET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_STD_PRIMARY_REF_FRAME_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_STD_PRIMARY_REF_FRAME_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_STD_DELTA_Q_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_STD_DELTA_Q_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeAV1SuperblockSizeFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_AV1_SUPERBLOCK_SIZE_64_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_SUPERBLOCK_SIZE_64_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_AV1_SUPERBLOCK_SIZE_128_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_AV1_SUPERBLOCK_SIZE_128_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeCapabilityFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_CAPABILITY_PRECEDING_EXTERNALLY_ENCODED_BYTES_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_CAPABILITY_PRECEDING_EXTERNALLY_ENCODED_BYTES_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_CAPABILITY_INSUFFICIENT_BITSTREAM_BUFFER_RANGE_DETECTION_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_CAPABILITY_INSUFFICIENT_BITSTREAM_BUFFER_RANGE_DETECTION_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_CAPABILITY_QUANTIZATION_DELTA_MAP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_CAPABILITY_QUANTIZATION_DELTA_MAP_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_CAPABILITY_EMPHASIS_MAP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_CAPABILITY_EMPHASIS_MAP_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeContentFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_CONTENT_DEFAULT_KHR:
            jdata = "VK_VIDEO_ENCODE_CONTENT_DEFAULT_KHR";
            break;
        case VK_VIDEO_ENCODE_CONTENT_CAMERA_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_CONTENT_CAMERA_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_CONTENT_DESKTOP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_CONTENT_DESKTOP_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_CONTENT_RENDERED_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_CONTENT_RENDERED_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeFeedbackFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_HAS_OVERRIDES_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_HAS_OVERRIDES_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_AVERAGE_QUANTIZATION_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_AVERAGE_QUANTIZATION_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_MIN_QUANTIZATION_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_MIN_QUANTIZATION_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_MAX_QUANTIZATION_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_MAX_QUANTIZATION_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_INTRA_PIXELS_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_INTRA_PIXELS_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_INTER_PIXELS_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_INTER_PIXELS_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_SKIPPED_PIXELS_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_SKIPPED_PIXELS_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_FEEDBACK_PICTURE_PARTITION_COUNT_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_FEEDBACK_PICTURE_PARTITION_COUNT_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_INTRA_REFRESH_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_INTRA_REFRESH_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_WITH_QUANTIZATION_DELTA_MAP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_WITH_QUANTIZATION_DELTA_MAP_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_WITH_EMPHASIS_MAP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_WITH_EMPHASIS_MAP_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeH264CapabilityFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_H264_CAPABILITY_HRD_COMPLIANCE_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_HRD_COMPLIANCE_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_PREDICTION_WEIGHT_TABLE_GENERATED_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_PREDICTION_WEIGHT_TABLE_GENERATED_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_ROW_UNALIGNED_SLICE_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_ROW_UNALIGNED_SLICE_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_DIFFERENT_SLICE_TYPE_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_DIFFERENT_SLICE_TYPE_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_B_FRAME_IN_L0_LIST_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_B_FRAME_IN_L0_LIST_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_B_FRAME_IN_L1_LIST_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_B_FRAME_IN_L1_LIST_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_PER_PICTURE_TYPE_MIN_MAX_QP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_PER_PICTURE_TYPE_MIN_MAX_QP_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_PER_SLICE_CONSTANT_QP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_PER_SLICE_CONSTANT_QP_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_GENERATE_PREFIX_NALU_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_GENERATE_PREFIX_NALU_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_B_PICTURE_INTRA_REFRESH_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_B_PICTURE_INTRA_REFRESH_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_CAPABILITY_MB_QP_DIFF_WRAPAROUND_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_CAPABILITY_MB_QP_DIFF_WRAPAROUND_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeH264RateControlFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_H264_RATE_CONTROL_ATTEMPT_HRD_COMPLIANCE_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_RATE_CONTROL_ATTEMPT_HRD_COMPLIANCE_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_RATE_CONTROL_REGULAR_GOP_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_RATE_CONTROL_REGULAR_GOP_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_DYADIC_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_DYADIC_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_RATE_CONTROL_TEMPORAL_LAYER_PATTERN_DYADIC_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_RATE_CONTROL_TEMPORAL_LAYER_PATTERN_DYADIC_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeH264StdFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_H264_STD_SEPARATE_COLOR_PLANE_FLAG_SET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_SEPARATE_COLOR_PLANE_FLAG_SET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_QPPRIME_Y_ZERO_TRANSFORM_BYPASS_FLAG_SET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_QPPRIME_Y_ZERO_TRANSFORM_BYPASS_FLAG_SET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_SCALING_MATRIX_PRESENT_FLAG_SET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_SCALING_MATRIX_PRESENT_FLAG_SET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_CHROMA_QP_INDEX_OFFSET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_CHROMA_QP_INDEX_OFFSET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_SECOND_CHROMA_QP_INDEX_OFFSET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_SECOND_CHROMA_QP_INDEX_OFFSET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_PIC_INIT_QP_MINUS26_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_PIC_INIT_QP_MINUS26_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_WEIGHTED_PRED_FLAG_SET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_WEIGHTED_PRED_FLAG_SET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_WEIGHTED_BIPRED_IDC_EXPLICIT_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_WEIGHTED_BIPRED_IDC_EXPLICIT_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_WEIGHTED_BIPRED_IDC_IMPLICIT_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_WEIGHTED_BIPRED_IDC_IMPLICIT_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_TRANSFORM_8X8_MODE_FLAG_SET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_TRANSFORM_8X8_MODE_FLAG_SET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_DIRECT_SPATIAL_MV_PRED_FLAG_UNSET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_DIRECT_SPATIAL_MV_PRED_FLAG_UNSET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_UNSET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_UNSET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_SET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_SET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_DIRECT_8X8_INFERENCE_FLAG_UNSET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_DIRECT_8X8_INFERENCE_FLAG_UNSET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_CONSTRAINED_INTRA_PRED_FLAG_SET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_CONSTRAINED_INTRA_PRED_FLAG_SET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_DISABLED_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_DISABLED_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_ENABLED_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_ENABLED_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_PARTIAL_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_DEBLOCKING_FILTER_PARTIAL_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_SLICE_QP_DELTA_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_SLICE_QP_DELTA_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H264_STD_DIFFERENT_SLICE_QP_DELTA_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H264_STD_DIFFERENT_SLICE_QP_DELTA_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeH265CtbSizeFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_H265_CTB_SIZE_16_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H265_CTB_SIZE_16_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H265_CTB_SIZE_32_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H265_CTB_SIZE_32_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_H265_CTB_SIZE_64_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_H265_CTB_SIZE_64_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeIntraRefreshModeFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_NONE_KHR:
            jdata = "VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_NONE_KHR";
            break;
        case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_PER_PICTURE_PARTITION_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_PER_PICTURE_PARTITION_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_BASED_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_BASED_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_ROW_BASED_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_ROW_BASED_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_COLUMN_BASED_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_INTRA_REFRESH_MODE_BLOCK_COLUMN_BASED_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodePerPartitionFeedbackFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_STATUS_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_STATUS_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_PER_PARTITION_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRateControlModeFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DEFAULT_KHR:
            jdata = "VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DEFAULT_KHR";
            break;
        case VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DISABLED_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DISABLED_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_RATE_CONTROL_MODE_CBR_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_RATE_CONTROL_MODE_CBR_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_RATE_CONTROL_MODE_VBR_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_RATE_CONTROL_MODE_VBR_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRgbChromaOffsetFlagBitsVALVE& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_RGB_CHROMA_OFFSET_COSITED_EVEN_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_CHROMA_OFFSET_COSITED_EVEN_BIT_VALVE";
            break;
        case VK_VIDEO_ENCODE_RGB_CHROMA_OFFSET_MIDPOINT_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_CHROMA_OFFSET_MIDPOINT_BIT_VALVE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRgbModelConversionFlagBitsVALVE& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_RGB_IDENTITY_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_RGB_IDENTITY_BIT_VALVE";
            break;
        case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_IDENTITY_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_IDENTITY_BIT_VALVE";
            break;
        case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_709_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_709_BIT_VALVE";
            break;
        case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_601_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_601_BIT_VALVE";
            break;
        case VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_2020_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_MODEL_CONVERSION_YCBCR_2020_BIT_VALVE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeRgbRangeCompressionFlagBitsVALVE& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_RGB_RANGE_COMPRESSION_FULL_RANGE_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_RANGE_COMPRESSION_FULL_RANGE_BIT_VALVE";
            break;
        case VK_VIDEO_ENCODE_RGB_RANGE_COMPRESSION_NARROW_RANGE_BIT_VALVE:
            jdata = "VK_VIDEO_ENCODE_RGB_RANGE_COMPRESSION_NARROW_RANGE_BIT_VALVE";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeTuningModeKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_TUNING_MODE_DEFAULT_KHR:
            jdata = "VK_VIDEO_ENCODE_TUNING_MODE_DEFAULT_KHR";
            break;
        case VK_VIDEO_ENCODE_TUNING_MODE_HIGH_QUALITY_KHR:
            jdata = "VK_VIDEO_ENCODE_TUNING_MODE_HIGH_QUALITY_KHR";
            break;
        case VK_VIDEO_ENCODE_TUNING_MODE_LOW_LATENCY_KHR:
            jdata = "VK_VIDEO_ENCODE_TUNING_MODE_LOW_LATENCY_KHR";
            break;
        case VK_VIDEO_ENCODE_TUNING_MODE_ULTRA_LOW_LATENCY_KHR:
            jdata = "VK_VIDEO_ENCODE_TUNING_MODE_ULTRA_LOW_LATENCY_KHR";
            break;
        case VK_VIDEO_ENCODE_TUNING_MODE_LOSSLESS_KHR:
            jdata = "VK_VIDEO_ENCODE_TUNING_MODE_LOSSLESS_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoEncodeUsageFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_ENCODE_USAGE_DEFAULT_KHR:
            jdata = "VK_VIDEO_ENCODE_USAGE_DEFAULT_KHR";
            break;
        case VK_VIDEO_ENCODE_USAGE_TRANSCODING_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_USAGE_TRANSCODING_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_USAGE_STREAMING_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_USAGE_STREAMING_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_USAGE_RECORDING_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_USAGE_RECORDING_BIT_KHR";
            break;
        case VK_VIDEO_ENCODE_USAGE_CONFERENCING_BIT_KHR:
            jdata = "VK_VIDEO_ENCODE_USAGE_CONFERENCING_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoSessionCreateFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_SESSION_CREATE_PROTECTED_CONTENT_BIT_KHR:
            jdata = "VK_VIDEO_SESSION_CREATE_PROTECTED_CONTENT_BIT_KHR";
            break;
        case VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_PARAMETER_OPTIMIZATIONS_BIT_KHR:
            jdata = "VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_PARAMETER_OPTIMIZATIONS_BIT_KHR";
            break;
        case VK_VIDEO_SESSION_CREATE_INLINE_QUERIES_BIT_KHR:
            jdata = "VK_VIDEO_SESSION_CREATE_INLINE_QUERIES_BIT_KHR";
            break;
        case VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR:
            jdata = "VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR";
            break;
        case VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_EMPHASIS_MAP_BIT_KHR:
            jdata = "VK_VIDEO_SESSION_CREATE_ALLOW_ENCODE_EMPHASIS_MAP_BIT_KHR";
            break;
        case VK_VIDEO_SESSION_CREATE_INLINE_SESSION_PARAMETERS_BIT_KHR:
            jdata = "VK_VIDEO_SESSION_CREATE_INLINE_SESSION_PARAMETERS_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkVideoSessionParametersCreateFlagBitsKHR& value)
{
    switch (value) {
        case VK_VIDEO_SESSION_PARAMETERS_CREATE_QUANTIZATION_MAP_COMPATIBLE_BIT_KHR:
            jdata = "VK_VIDEO_SESSION_PARAMETERS_CREATE_QUANTIZATION_MAP_COMPATIBLE_BIT_KHR";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

void to_json(nlohmann::ordered_json& jdata, const VkViewportCoordinateSwizzleNV& value)
{
    switch (value) {
        case VK_VIEWPORT_COORDINATE_SWIZZLE_POSITIVE_X_NV:
            jdata = "VK_VIEWPORT_COORDINATE_SWIZZLE_POSITIVE_X_NV";
            break;
        case VK_VIEWPORT_COORDINATE_SWIZZLE_NEGATIVE_X_NV:
            jdata = "VK_VIEWPORT_COORDINATE_SWIZZLE_NEGATIVE_X_NV";
            break;
        case VK_VIEWPORT_COORDINATE_SWIZZLE_POSITIVE_Y_NV:
            jdata = "VK_VIEWPORT_COORDINATE_SWIZZLE_POSITIVE_Y_NV";
            break;
        case VK_VIEWPORT_COORDINATE_SWIZZLE_NEGATIVE_Y_NV:
            jdata = "VK_VIEWPORT_COORDINATE_SWIZZLE_NEGATIVE_Y_NV";
            break;
        case VK_VIEWPORT_COORDINATE_SWIZZLE_POSITIVE_Z_NV:
            jdata = "VK_VIEWPORT_COORDINATE_SWIZZLE_POSITIVE_Z_NV";
            break;
        case VK_VIEWPORT_COORDINATE_SWIZZLE_NEGATIVE_Z_NV:
            jdata = "VK_VIEWPORT_COORDINATE_SWIZZLE_NEGATIVE_Z_NV";
            break;
        case VK_VIEWPORT_COORDINATE_SWIZZLE_POSITIVE_W_NV:
            jdata = "VK_VIEWPORT_COORDINATE_SWIZZLE_POSITIVE_W_NV";
            break;
        case VK_VIEWPORT_COORDINATE_SWIZZLE_NEGATIVE_W_NV:
            jdata = "VK_VIEWPORT_COORDINATE_SWIZZLE_NEGATIVE_W_NV";
            break;
        default:
            jdata = gfxrecon::decode::to_hex_fixed_width(value);
            break;
    }
}

