/*
** Copyright (c) 2018-2020 Valve Corporation
** Copyright (c) 2018-2020 LunarG, Inc.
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

#ifndef GFXRECON_DECODE_STRUCT_POINTER_DECODER_H
#define GFXRECON_DECODE_STRUCT_POINTER_DECODER_H

#include "decode/custom_vulkan_struct_decoders_forward.h"
#include "decode/pointer_decoder_base.h"
#include "decode/decode_allocator.h"
#include "decode/value_decoder.h"
#include "format/format.h"
#include "generated/generated_vulkan_struct_decoders_forward.h"
#include "util/defines.h"
#include "util/monotonic_allocator.h"

#if defined(D3D12_SUPPORT)
#include "decode/custom_dx12_struct_decoders_forward.h"
#include "generated/generated_dx12_struct_decoders_forward.h"
#endif // defined(D3D12_SUPPORT)

#include <cassert>
#include <memory>
#include <type_traits>
#include <utility>
#include <span>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

template <typename T, typename = void>
struct DecoderHasOutputAllocator : std::false_type
{};

template <typename T>
struct DecoderHasOutputAllocator<
    T,
    std::void_t<decltype(std::declval<T>().AllocateOutputData(size_t(1), std::declval<util::MonotonicAllocator&>()))>>
    : std::true_type
{};

template <typename T>
std::enable_if_t<!DecoderHasOutputAllocator<T>::value, typename T::struct_type*>
StructPointerOutputDataAllocator(T*, size_t len, util::MonotonicAllocator& arena)
{
    return arena.Allocate<typename T::struct_type>(len);
}

template <typename T>
std::enable_if_t<DecoderHasOutputAllocator<T>::value, typename T::struct_type*>
StructPointerOutputDataAllocator(T* decoded_value, size_t len, util::MonotonicAllocator& arena)
{
    return decoded_value->AllocateOutputData(len, arena);
}

template <typename T>
class StructPointerDecoder : public PointerDecoderBase
{
  public:
    StructPointerDecoder() :
        decoded_structs_(nullptr), struct_memory_(nullptr), capacity_(0), is_memory_external_(false)
    {}

    T* GetMetaStructPointer() { return decoded_structs_; }

    const T* GetMetaStructPointer() const { return decoded_structs_; }

    typename T::struct_type* GetPointer() { return struct_memory_; }

    std::span<typename T::struct_type> GetSpan() { return std::span(GetPointer(), GetLength()); }

    std::span<T> GetMetaStructSpan() { return std::span(GetMetaStructPointer(), GetLength()); }

    const typename T::struct_type* GetPointer() const { return struct_memory_; }

    const std::span<typename T::struct_type> GetSpan() const { return std::span(GetPointer(), GetLength()); }

    std::span<const T> GetMetaStructSpan() const { return std::span(GetMetaStructPointer(), GetLength()); }

    size_t GetOutputLength() const { return output_len_; }

    typename T::struct_type* GetOutputPointer() { return output_data_; }

    const typename T::struct_type* GetOutputPointer() const { return output_data_; }

    typename T::struct_type* AllocateOutputData(size_t len, util::MonotonicAllocator& arena)
    {
        output_len_  = len;
        output_data_ = StructPointerOutputDataAllocator(decoded_structs_, len, arena);
        return output_data_;
    }

    typename T::struct_type*
    AllocateOutputData(size_t len, const typename T::struct_type& init, util::MonotonicAllocator& arena)
    {
        assert(!DecoderHasOutputAllocator<T>::value);
        output_len_  = len;
        output_data_ = arena.Allocate<typename T::struct_type>(len);

        for (size_t i = 0; i < len; ++i)
        {
            output_data_[i] = init;
        }

        return output_data_;
    }

    void SetExternalMemory(typename T::struct_type* data, size_t capacity)
    {
        if ((data != nullptr) && (capacity > 0))
        {
            struct_memory_      = data;
            capacity_           = capacity;
            is_memory_external_ = true;
        }
        else
        {
            GFXRECON_LOG_WARNING("Struct pointer decoder's external memory was initialized with a NULL pointer");
        }
    }

    size_t Decode(const uint8_t* buffer, size_t buffer_size, util::MonotonicAllocator& arena)
    {
        size_t bytes_read = DecodeAttributes(buffer, buffer_size);

        // We should only be decoding structs.
        assert((GetAttributeMask() & format::PointerAttributes::kIsStruct) == format::PointerAttributes::kIsStruct);

        if (!IsNull())
        {
            size_t len = GetLength();

            if (!is_memory_external_)
            {
                assert(struct_memory_ == nullptr);

                struct_memory_ = arena.Allocate<typename T::struct_type>(len);
                capacity_      = len;
            }
            else
            {
                assert(struct_memory_ != nullptr);
                assert(len <= capacity_);

                CheckExpectedLength("Struct pointer", capacity_);

                if ((struct_memory_ == nullptr) || (len > capacity_))
                {
                    GFXRECON_LOG_WARNING("Struct pointer decoder's external memory capacity (%" PRIuPTR
                                         ") is smaller than the decoded array size (%" PRIuPTR
                                         "); an internal memory allocation will be used instead",
                                         capacity_,
                                         len);

                    is_memory_external_ = false;
                    struct_memory_      = arena.Allocate<typename T::struct_type>(len);
                    capacity_           = len;
                }
            }

            decoded_structs_ = arena.Allocate<T>(len);

            if (HasData())
            {
                for (size_t i = 0; i < len; ++i)
                {
                    decoded_structs_[i].decoded_value = &struct_memory_[i];

                    // Note: We only expect this class to be used with structs that have a decode_struct function.
                    //       If an error is encountered here due to a new struct type, the struct decoders need to be
                    //       updated to support the new type.
                    bytes_read +=
                        DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), &decoded_structs_[i], arena);
                }
            }
        }

        return bytes_read;
    }

    // When a parent (BaseHeader) struct pointer was being decoded, determine what child is actually being used
    // and allocate and decode the appropriate child.
    size_t DecodeBaseHeader(const uint8_t* buffer, size_t buffer_size, util::MonotonicAllocator& arena)
    {
        size_t bytes_read = DecodeAttributes(buffer, buffer_size);

        // We should only be decoding structs.
        GFXRECON_ASSERT((GetAttributeMask() & format::PointerAttributes::kIsStruct) ==
                        format::PointerAttributes::kIsStruct);

        if (!IsNull())
        {
            size_t len = GetLength();

            if (!is_memory_external_)
            {
                GFXRECON_ASSERT(struct_memory_ == nullptr);

                struct_memory_ =
                    reinterpret_cast<typename T::struct_type*>(arena.Allocate<typename T::union_size_type>(len));
                capacity_ = len;
            }
            else
            {
                GFXRECON_ASSERT(struct_memory_ != nullptr);
                GFXRECON_ASSERT(len <= capacity_);

                if ((struct_memory_ == nullptr) || (len > capacity_))
                {
                    GFXRECON_LOG_WARNING("Struct pointer decoder's external memory capacity (%" PRIuPTR
                                         ") is smaller than the decoded array size (%" PRIuPTR
                                         "); an internal memory allocation will be used instead",
                                         capacity_,
                                         len);

                    is_memory_external_ = false;
                    struct_memory_ =
                        reinterpret_cast<typename T::struct_type*>(arena.Allocate<typename T::union_size_type>(len));
                    capacity_ = len;
                }
            }

            decoded_structs_ =
                T::AllocateAppropriate((buffer + bytes_read), (buffer_size - bytes_read), len, true, arena);

            if (HasData())
            {
                for (size_t i = 0; i < len; ++i)
                {
                    decoded_structs_[i].decoded_value = &struct_memory_[i];

                    // Note: We only expect this class to be used with structs that have a decode_struct function.
                    //       If an error is encountered here due to a new struct type, the struct decoders need to be
                    //       updated to support the new type.
                    bytes_read += T::DecodeAppropriate(
                        (buffer + bytes_read), (buffer_size - bytes_read), &decoded_structs_[i], arena);
                }
            }
        }

        return bytes_read;
    }

  private:
    /// Memory to hold decoded data. Points to an internal allocation when #is_memory_external_ is false and
    /// to an externally provided allocation when #is_memory_external_ is true.
    T*                       decoded_structs_;
    typename T::struct_type* struct_memory_; ///< Decoded Vulkan structures.
    size_t capacity_; ///< Size of external memory allocation referenced by #data_ when #is_memory_external_ is true.
    bool   is_memory_external_; ///< Indicates that the memory referenced by #data_ is an external allocation.

    /// Optional memory allocated for output pramaters when retrieving data from a function call. Allows both the data
    /// read from the file and the data retrieved from an API call to exist simultaneously, allowing the values to be
    /// compared.
    typename T::struct_type* output_data_{ nullptr };
    size_t                   output_len_; ///< Size of #output_data_.
};

template <typename T>
class StructPointerDecoder<T*> : public PointerDecoderBase
{
  public:
    StructPointerDecoder() : decoded_structs_(nullptr), struct_memory_(nullptr) {}

    T** GetMetaStructPointer() { return decoded_structs_; }

    const T* const* GetMetaStructPointer() const { return decoded_structs_; }

    typename T::struct_type** GetPointer() { return struct_memory_; }

    const typename T::struct_type** GetPointer() const { return struct_memory_; }

    size_t Decode(const uint8_t* buffer, size_t buffer_size, util::MonotonicAllocator& arena)
    {
        size_t bytes_read = DecodeAttributes(buffer, buffer_size);

        // We should only be decoding 2D struct arrays.
        assert((GetAttributeMask() & (format::PointerAttributes::kIsStruct | format::PointerAttributes::kIsArray2D)) ==
               (format::PointerAttributes::kIsStruct | format::PointerAttributes::kIsArray2D));

        if (!IsNull() && HasData())
        {
            assert(struct_memory_ == nullptr);

            size_t len       = GetLength();
            struct_memory_   = arena.Allocate<typename T::struct_type*>(len, false);
            decoded_structs_ = arena.Allocate<T*>(len, false);
            inner_lens_.resize(len);
            for (size_t i = 0; i < len; ++i)
            {
                uint32_t attrib = 0;
                bytes_read +=
                    ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &attrib);

                if ((attrib & format::PointerAttributes::kIsNull) != format::PointerAttributes::kIsNull)
                {
                    if ((attrib & format::PointerAttributes::kHasAddress) == format::PointerAttributes::kHasAddress)
                    {
                        uint64_t address;
                        bytes_read +=
                            ValueDecoder::DecodeAddress((buffer + bytes_read), (buffer_size - bytes_read), &address);
                    }

                    assert((attrib & format::PointerAttributes::kIsStruct) == format::PointerAttributes::kIsStruct);

                    bytes_read += ValueDecoder::DecodeSizeTValue(
                        (buffer + bytes_read), (buffer_size - bytes_read), &inner_lens_[i]);

                    typename T::struct_type* inner_struct_memory =
                        arena.Allocate<typename T::struct_type>(inner_lens_[i]);
                    // TODO: We initialize == true because the nexe field isn't always cleared on kIsNull in the lower
                    //       level decoders.  If this is a performance bottleneck, can clean up the lower decoders to
                    //       initialize all fields.
                    T* inner_decoded_structs = arena.Allocate<T>(inner_lens_[i], true);

                    for (size_t j = 0; j < inner_lens_[i]; ++j)
                    {
                        inner_decoded_structs[j].decoded_value = &inner_struct_memory[j];
                        // Note: We only expect this class to be used with structs that have a decode_struct function.
                        //       If an error is encountered here due to a new struct type, the struct decoders need to
                        //       be updated to support the new type.
                        bytes_read += DecodeStruct(
                            (buffer + bytes_read), (buffer_size - bytes_read), &inner_decoded_structs[j], arena);
                    }

                    struct_memory_[i]   = inner_struct_memory;
                    decoded_structs_[i] = inner_decoded_structs;
                }
                else
                {
                    struct_memory_[i]   = nullptr;
                    decoded_structs_[i] = nullptr;
                }
            }
        }

        return bytes_read;
    }

    size_t GetInnerLength(size_t index) const { return inner_lens_[index]; }

    // When a parent (BaseHeader) struct pointer was being decoded, determine what child is actually being used
    // and allocate and decode the appropriate child.
    size_t DecodeBaseHeader(const uint8_t* buffer, size_t buffer_size, util::MonotonicAllocator& arena)
    {
        size_t bytes_read = DecodeAttributes(buffer, buffer_size);

        // We should only be decoding 2D struct arrays.
        GFXRECON_ASSERT(
            (GetAttributeMask() & (format::PointerAttributes::kIsStruct | format::PointerAttributes::kIsArray2D)) ==
            (format::PointerAttributes::kIsStruct | format::PointerAttributes::kIsArray2D));

        if (!IsNull() && HasData())
        {
            GFXRECON_ASSERT(struct_memory_ == nullptr);

            size_t len       = GetLength();
            struct_memory_   = arena.Allocate<typename T::struct_type*>(len, false);
            decoded_structs_ = arena.Allocate<T*>(len, false);
            inner_lens_.resize(len);
            for (size_t i = 0; i < len; ++i)
            {
                uint32_t attrib = 0;
                bytes_read +=
                    ValueDecoder::DecodeUInt32Value((buffer + bytes_read), (buffer_size - bytes_read), &attrib);

                if ((attrib & format::PointerAttributes::kIsNull) != format::PointerAttributes::kIsNull)
                {
                    if ((attrib & format::PointerAttributes::kHasAddress) == format::PointerAttributes::kHasAddress)
                    {
                        uint64_t address;
                        bytes_read +=
                            ValueDecoder::DecodeAddress((buffer + bytes_read), (buffer_size - bytes_read), &address);
                    }

                    GFXRECON_ASSERT((attrib & format::PointerAttributes::kIsStruct) ==
                                    format::PointerAttributes::kIsStruct);

                    bytes_read += ValueDecoder::DecodeSizeTValue(
                        (buffer + bytes_read), (buffer_size - bytes_read), &inner_lens_[i]);

                    typename T::struct_type* inner_struct_memory = reinterpret_cast<typename T::struct_type*>(
                        arena.Allocate<typename T::union_size_type>(inner_lens_[i]));
                    // TODO: We initialize == true because the next field isn't always cleared on kIsNull in the lower
                    //       level decoders.  If this is a performance bottleneck, can clean up the lower decoders to
                    //       initialize all fields.
                    T* inner_decoded_structs = T::AllocateAppropriate(
                        (buffer + bytes_read), (buffer_size - bytes_read), inner_lens_[i], true, arena);

                    for (size_t j = 0; j < inner_lens_[i]; ++j)
                    {
                        inner_decoded_structs[j].decoded_value = &inner_struct_memory[j];
                        // Note: We only expect this class to be used with structs that have a decode_struct function.
                        //       If an error is encountered here due to a new struct type, the struct decoders need to
                        //       be updated to support the new type.
                        bytes_read += T::DecodeAppropriate(
                            (buffer + bytes_read), (buffer_size - bytes_read), &inner_decoded_structs[j], arena);
                    }

                    struct_memory_[i]   = inner_struct_memory;
                    decoded_structs_[i] = inner_decoded_structs;
                }
                else
                {
                    struct_memory_[i]   = nullptr;
                    decoded_structs_[i] = nullptr;
                }
            }
        }

        return bytes_read;
    }

  private:
    T**                       decoded_structs_; ///< Memory to hold decoded data.
    std::vector<size_t>       inner_lens_;
    typename T::struct_type** struct_memory_;   ///< Decoded Vulkan structures.
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_STRUCT_POINTER_DECODER_H
