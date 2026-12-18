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

// Instantiates VulkanDecoderBase::DecodeCommand for every command: the one translation unit that includes
// decode/vulkan_decode_command_impl.h and, through it, the whole schema.

#include "decode/vulkan_decoder.h"

#include "decode/vulkan_decode_command_impl.h"
#include "generated/generated_vulkan_call_id.h"
#include "util/defines.h"

#include <cstddef>
#include <cstdint>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

void VulkanDecoder::DecodeFunctionCall(format::ApiCallId  call_id,
                                       const ApiCallInfo& call_info,
                                       const uint8_t*     parameter_buffer,
                                       size_t             buffer_size)
{
    binding::vulkan::VisitCommand(
        call_id,
        [this](auto command, format::ApiCallId, const ApiCallInfo& info, const uint8_t* buffer, size_t size) {
            DecodeCommand(command, info, buffer, size);
        },
        [this](format::ApiCallId id, const ApiCallInfo& info, const uint8_t* buffer, size_t size) {
            VulkanDecoderBase::DecodeFunctionCall(id, info, buffer, size);
        },
        call_info,
        parameter_buffer,
        buffer_size);
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
