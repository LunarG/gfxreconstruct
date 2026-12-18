/*
** Copyright (c) 2026 LunarG, Inc.
** Copyright (c) 2026 Arm Limited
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

#ifndef GFXRECON_DECODE_VULKAN_DECODER_ARGS_H
#define GFXRECON_DECODE_VULKAN_DECODER_ARGS_H

#include "decode/custom_vulkan_struct_decoders.h"
#include "decode/decoded_command_base.h"
#include "decode/handle_pointer_decoder.h"
#include "decode/pointer_decoder.h"
#include "decode/string_array_decoder.h"
#include "decode/string_decoder.h"
#include "decode/struct_pointer_decoder.h"
#include "decode/vulkan_pnext_node.h"
#include "format/format.h"
#include "generated/generated_vulkan_schema_types.h"
#include "generated/generated_vulkan_struct_decoders.h"
#include "util/defines.h"

#include "vulkan/vulkan.h"
#include "vk_video/vulkan_video_codec_h264std.h"
#include "vk_video/vulkan_video_codec_h264std_decode.h"
#include "vk_video/vulkan_video_codec_h264std_encode.h"
#include "vk_video/vulkan_video_codec_h265std.h"
#include "vk_video/vulkan_video_codec_h265std_decode.h"
#include "vk_video/vulkan_video_codec_h265std_encode.h"
#include "vk_video/vulkan_video_codecs_common.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// The args structures of the commands with a hand-written decoder. Each declares its command API element as
// api_element, as the generated structures do.
// NOTE: member names MUST match the corresponding schema Field names.
GFXRECON_BEGIN_NAMESPACE(args)

struct UpdateDescriptorSetWithTemplate
{
    using api_element = schema::vulkan::api_elements::vkUpdateDescriptorSetWithTemplate;

    format::HandleId                device;
    format::HandleId                descriptorSet;
    format::HandleId                descriptorUpdateTemplate;
    DescriptorUpdateTemplateDecoder pData;
};

struct UpdateDescriptorSetWithTemplateKHR
{
    using api_element = schema::vulkan::api_elements::vkUpdateDescriptorSetWithTemplateKHR;

    format::HandleId                device;
    format::HandleId                descriptorSet;
    format::HandleId                descriptorUpdateTemplate;
    DescriptorUpdateTemplateDecoder pData;
};

struct CmdPushDescriptorSetWithTemplate
{
    using api_element = schema::vulkan::api_elements::vkCmdPushDescriptorSetWithTemplate;

    format::HandleId                commandBuffer;
    format::HandleId                descriptorUpdateTemplate;
    format::HandleId                layout;
    uint32_t                        set;
    DescriptorUpdateTemplateDecoder pData;
};

// Same fields as the core command, in a separate type so the args type names the call.
struct CmdPushDescriptorSetWithTemplateKHR : CmdPushDescriptorSetWithTemplate
{
    using api_element = schema::vulkan::api_elements::vkCmdPushDescriptorSetWithTemplateKHR;
};

struct CmdPushDescriptorSetWithTemplate2
{
    using api_element = schema::vulkan::api_elements::vkCmdPushDescriptorSetWithTemplate2;

    format::HandleId                                                  commandBuffer;
    StructPointerDecoder<Decoded_VkPushDescriptorSetWithTemplateInfo> pPushDescriptorSetWithTemplateInfo;
};

// Same fields as the core command, in a separate type so the args type names the call.
struct CmdPushDescriptorSetWithTemplate2KHR : CmdPushDescriptorSetWithTemplate2
{
    using api_element = schema::vulkan::api_elements::vkCmdPushDescriptorSetWithTemplate2KHR;
};

struct CreateRayTracingPipelinesKHR
{
    using api_element = schema::vulkan::api_elements::vkCreateRayTracingPipelinesKHR;

    VkResult                                                        result;
    format::HandleId                                                device;
    format::HandleId                                                deferredOperation;
    format::HandleId                                                pipelineCache;
    uint32_t                                                        createInfoCount;
    StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoKHR> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks>             pAllocator;
    HandlePointerDecoder<VkPipeline>                                pPipelines;
};

struct DeferredOperationJoinKHR
{
    using api_element = schema::vulkan::api_elements::vkDeferredOperationJoinKHR;

    VkResult         result;
    format::HandleId device;
    format::HandleId operation;
};

GFXRECON_END_NAMESPACE(args)

// The Decoded_ wrappers of the six commands the field walk does not read, those
// framework/generated/khronos_generators/vulkan_generators/blacklists.json lists as
// "functions-all-except-api-element": each takes descriptor update template data, which
// DescriptorUpdateTemplateDecoder reads. Each is declared as a generated one is: DecodedCommandBase contains the
// args:: structure above, and the wrapper declares a member referring to each parameter that is not a simple value,
// a pointer where a structure's wrapper holds the member as a pointer and a reference where it holds it by value; set
// is the one simple parameter.
// generated/generated_vulkan_command_decoders.h holds the wrapper of every other command.

struct Decoded_vkUpdateDescriptorSetWithTemplate : DecodedCommandBase<args::UpdateDescriptorSetWithTemplate>
{
    format::HandleId&                device{ args.device };
    format::HandleId&                descriptorSet{ args.descriptorSet };
    format::HandleId&                descriptorUpdateTemplate{ args.descriptorUpdateTemplate };
    DescriptorUpdateTemplateDecoder& pData{ args.pData };
};

struct Decoded_vkUpdateDescriptorSetWithTemplateKHR : DecodedCommandBase<args::UpdateDescriptorSetWithTemplateKHR>
{
    format::HandleId&                device{ args.device };
    format::HandleId&                descriptorSet{ args.descriptorSet };
    format::HandleId&                descriptorUpdateTemplate{ args.descriptorUpdateTemplate };
    DescriptorUpdateTemplateDecoder& pData{ args.pData };
};

struct Decoded_vkCmdPushDescriptorSetWithTemplate : DecodedCommandBase<args::CmdPushDescriptorSetWithTemplate>
{
    format::HandleId&                commandBuffer{ args.commandBuffer };
    format::HandleId&                descriptorUpdateTemplate{ args.descriptorUpdateTemplate };
    format::HandleId&                layout{ args.layout };
    DescriptorUpdateTemplateDecoder& pData{ args.pData };
};

struct Decoded_vkCmdPushDescriptorSetWithTemplateKHR : DecodedCommandBase<args::CmdPushDescriptorSetWithTemplateKHR>
{
    format::HandleId&                commandBuffer{ args.commandBuffer };
    format::HandleId&                descriptorUpdateTemplate{ args.descriptorUpdateTemplate };
    format::HandleId&                layout{ args.layout };
    DescriptorUpdateTemplateDecoder& pData{ args.pData };
};

struct Decoded_vkCmdPushDescriptorSetWithTemplate2 : DecodedCommandBase<args::CmdPushDescriptorSetWithTemplate2>
{
    format::HandleId&                                                  commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPushDescriptorSetWithTemplateInfo>* pPushDescriptorSetWithTemplateInfo{
        &args.pPushDescriptorSetWithTemplateInfo
    };
};

struct Decoded_vkCmdPushDescriptorSetWithTemplate2KHR : DecodedCommandBase<args::CmdPushDescriptorSetWithTemplate2KHR>
{
    format::HandleId&                                                  commandBuffer{ args.commandBuffer };
    StructPointerDecoder<Decoded_VkPushDescriptorSetWithTemplateInfo>* pPushDescriptorSetWithTemplateInfo{
        &args.pPushDescriptorSetWithTemplateInfo
    };
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_DECODER_ARGS_H
