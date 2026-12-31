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

// VulkanDecoder: the decoder of Vulkan function calls. DecodeFunctionCall decodes one call through
// VulkanDecoderBase::DecodeCommand and delivers it to the Consumers; VulkanDecoderBase holds everything else. No
// member function exists for a command.

#ifndef GFXRECON_DECODE_VULKAN_DECODER_H
#define GFXRECON_DECODE_VULKAN_DECODER_H

#include "decode/api_decoder.h"
#include "decode/vulkan_decoder_base.h"
#include "format/api_call_id.h"
#include "util/defines.h"

#include <cstddef>
#include <cstdint>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

class VulkanDecoder : public VulkanDecoderBase
{
  public:
    // Decodes one function call. binding::vulkan::VisitCommand finds the command API element of call_id, and
    // DecodeCommand decodes the command and delivers it to the Consumers. A call id with no command API element
    // reaches VulkanDecoderBase::DecodeFunctionCall, which decodes nothing.
    void DecodeFunctionCall(format::ApiCallId  call_id,
                            const ApiCallInfo& call_info,
                            const uint8_t*     parameter_buffer,
                            size_t             buffer_size) override;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_DECODER_H
