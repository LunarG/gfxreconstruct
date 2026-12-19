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

// DecodedCommandBase: the base of a command's Decoded_ wrapper. Args is the command's decode::args structure; the base
// contains it as args, the store a Consumer's Process(const ApiCallInfo&, args::X&) receives, with no copy. The base
// also holds decoded_value, which points at the command API element's Arguments, and call_info.
//
// The wrapper declares one member per parameter that is not a simple value, under the parameter's name, referring to
// the args member in the shape a structure's wrapper gives it: a member a structure's wrapper holds as a pointer is a
// pointer set to the args member's address, and a member it holds by value is a reference to the args member; and
// decoded_result is a reference to args.result for a command that returns a value. The decode walk reads and writes
// these as it does a structure wrapper's members.
//
// A simple parameter, a scalar, enum or bitmask, is held twice: in Arguments, which the decode walk writes, and in
// args, which CopyDecodedValueToArgs writes from Arguments. Until that copy the args member is stale.
// NOTE: code that writes a simple parameter in one store MUST write it in the other.
//
// Typical pattern:
//
//     struct Decoded_vkCmdBindVertexBuffers : DecodedCommandBase<args::CmdBindVertexBuffers>
//     {
//         format::HandleId&                commandBuffer{ args.commandBuffer };
//         HandlePointerDecoder<VkBuffer>&  pBuffers{ args.pBuffers };
//         PointerDecoder<VkDeviceSize>&    pOffsets{ args.pOffsets };
//     };

#ifndef GFXRECON_DECODE_DECODED_COMMAND_BASE_H
#define GFXRECON_DECODE_DECODED_COMMAND_BASE_H

#include "decode/api_decoder.h"
#include "util/defines.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

template <typename Args>
struct DecodedCommandBase
{
    using args_type   = Args;
    using api_element = typename Args::api_element;
    using struct_type = typename api_element::Arguments;

    DecodedCommandBase() = default;

    // NOTE: MUST NOT copy or move: a wrapper's members refer into its own args, and the implicit copy would copy them
    // from the source, so the copy's members would refer into the source's args. Deleted so that mistake does not
    // compile.
    DecodedCommandBase(const DecodedCommandBase&)            = delete;
    DecodedCommandBase& operator=(const DecodedCommandBase&) = delete;

    Args         args{};
    struct_type* decoded_value{ nullptr };
    ApiCallInfo  call_info{};
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_DECODED_COMMAND_BASE_H
