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

// Defines the command decode of VulkanDecoderBase: DecodeCommand, the Decode that walks a command's Parameters,
// CopyDecodedValueToArgs, and Emit. It includes the whole schema, so only decode/vulkan_decoder.cpp, which
// instantiates DecodeCommand for every command, includes it.
//
// Typical pattern, for the command API element Command and its Decoded_ wrapper:
//
//     Wrapper wrapper{};                      // DecodeCommand creates the wrapper and its Arguments.
//     Decode(buffer, buffer_size, &wrapper);  // Reads the parameters and the returned value: the walk, or an overload.
//     Emit(wrapper);                          // Copies the simple parameters from Arguments into wrapper.args, and
//                                             // calls Process(call_info, wrapper.args) on each Consumer.
//     Epilog(wrapper);                        // Does nothing, or an overload's step after the Consumers.
//
// A command customizes its decode with a Decode overload for its wrapper, and a step after the Consumers with an
// Epilog overload for its wrapper. decode/vulkan_decoder_base.h declares both.

#ifndef GFXRECON_DECODE_VULKAN_DECODE_COMMAND_IMPL_H
#define GFXRECON_DECODE_VULKAN_DECODE_COMMAND_IMPL_H

#include "binding/decoded_type_of.h"
#include "binding/vulkan_wire_type.h"
#include "decode/value_decoder.h"
#include "decode/vulkan_decode_action.h"
#include "decode/vulkan_decoder_args.h"
#include "decode/vulkan_decoder_base.h"
#include "generated/generated_vulkan_command_decoders.h"
#include "generated/generated_vulkan_decoded_type.h"
#include "generated/generated_vulkan_decoder_args.h"
#include "generated/generated_vulkan_schema.h"
#include "schema/field.h"
#include "schema/schema.h"
#include "util/defines.h"
#include "util/logging.h"

#include <cstddef>
#include <cstdint>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// Decodes the parameters of one command into its wrapper, in Schema order, then the value the command returned into
// decoded_result, and returns the bytes read. A command whose Return is Void has no returned value in the capture.
// NOTE: wrapper->decoded_value MUST point at the wrapper's struct_type.
template <binding::DecodedWrapper Wrapper>
requires schema::HasCommandSchema<typename Wrapper::api_element>
    size_t Decode(const uint8_t* buffer, size_t buffer_size, Wrapper* wrapper)
{
    using Command = typename Wrapper::api_element;
    using Return  = typename schema::Schema<Command>::Return;

    GFXRECON_ASSERT((wrapper != nullptr) && (wrapper->decoded_value != nullptr));

    DecodeStructAction action(buffer, buffer_size);

    schema::WalkParameters<Command>(action, *wrapper);

    size_t bytes_read = action.BytesRead();

    if constexpr (!schema::VoidApiElement<Return>)
    {
        bytes_read += ValueDecoder::DecodeAs<binding::WireTypeOf_t<Return>>(
            (buffer + bytes_read), (buffer_size - bytes_read), &wrapper->decoded_result);
    }

    return bytes_read;
}

// CopySimpleParametersAction: the schema::WalkParameters Action of CopyDecodedValueToArgs. Its first Apply accepts a
// SimpleValueField and copies it from the walked storage into the destination. The second Apply accepts every other
// Field and copies nothing: a handle, a generic handle, a pointer or an array is held once, in the args member.
template <typename Destination>
class CopySimpleParametersAction
{
  public:
    explicit CopySimpleParametersAction(Destination& destination) : destination_(destination) {}

    template <typename Storage, typename Field>
    requires schema::SimpleValueField<Field>
    void Apply(const Storage& storage, Field field) { schema::Set(destination_, field, schema::Get(storage, field)); }

    template <typename Storage, typename Field>
    void Apply(const Storage&, Field)
    {}

  private:
    Destination& destination_;
};

// Copies each simple parameter of the command from *wrapper.decoded_value into wrapper.args, which the decode walk
// leaves stale, and returns wrapper.args, so a Consumer never sees it before the copy. Emit calls it before the
// Consumers run, so a transform node that emits a wrapper publishes the simple parameters it changed in Arguments the
// same way.
// NOTE: wrapper.decoded_value MUST point at the wrapper's struct_type.
template <binding::DecodedWrapper Wrapper>
requires schema::HasCommandSchema<typename Wrapper::api_element>
typename Wrapper::args_type& CopyDecodedValueToArgs(Wrapper& wrapper)
{
    GFXRECON_ASSERT(wrapper.decoded_value != nullptr);

    CopySimpleParametersAction action(wrapper.args);

    schema::WalkParameters<typename Wrapper::api_element>(action, *wrapper.decoded_value);

    return wrapper.args;
}

// A command with no Schema has a hand-written CopyDecodedValueToArgs overload beside its Decode overload, in
// decode/vulkan_decoder_base.h; a wrapper with neither fails to compile here.

template <typename Command>
size_t VulkanDecoderBase::DecodeCommand(Command,
                                        const ApiCallInfo& call_info,
                                        const uint8_t*     parameter_buffer,
                                        size_t             buffer_size)
{
    using Wrapper = binding::DecodedTypeOf_t<Command>;

    typename Wrapper::struct_type arguments{};
    Wrapper                       wrapper{};

    wrapper.decoded_value = &arguments;
    wrapper.call_info     = call_info;

    const size_t bytes_read = Decode(parameter_buffer, buffer_size, &wrapper);

    Emit(wrapper);
    Epilog(wrapper);

    return bytes_read;
}

template <typename Wrapper>
void VulkanDecoderBase::Emit(Wrapper& wrapper)
{
    auto& args = CopyDecodedValueToArgs(wrapper);

    for (auto consumer : consumers_)
    {
        consumer->Process(wrapper.call_info, args);
    }
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_DECODE_COMMAND_IMPL_H
