/*
** Copyright (c) 2019-2020 Valve Corporation
** Copyright (c) 2019-2023 LunarG, Inc.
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

#ifndef GFXRECON_DECODE_HANDLE_POINTER_DECODER_H
#define GFXRECON_DECODE_HANDLE_POINTER_DECODER_H

#include "decode/decode_allocator.h"
#include "decode/pointer_decoder.h"
#include "util/monotonic_allocator.h"

#include <cassert>
#include <memory>
#include <span>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

template <typename T>
class HandlePointerDecoder
{
  public:
    using HandleType = T;

    HandlePointerDecoder() : handle_data_(nullptr), handle_data_len_(0), capacity_(0), is_memory_external_(false) {}

    ~HandlePointerDecoder() {}

    bool IsNull() const { return decoder_.IsNull(); }

    bool HasAddress() const { return decoder_.HasAddress(); }

    bool HasData() const { return decoder_.HasData(); }

    bool IsArray() const { return decoder_.IsArray(); }

    uint32_t GetAttributeMask() const { return decoder_.GetAttributeMask(); }

    uint64_t GetAddress() const { return decoder_.GetAddress(); }

    size_t GetLength() const { return decoder_.GetLength(); }

    // See PointerDecoderBase::SetLength(): overrides the decoded array length reported by
    // GetLength() without touching the underlying data/output buffers.
    void SetLength(size_t len) { decoder_.SetLength(len); }

    const format::HandleId* GetPointer() const { return decoder_.GetPointer(); }

    format::HandleId* GetPointerMutable() { return decoder_.GetPointer(); }

    std::span<const format::HandleId> GetSpan() const { return decoder_.GetSpan(); }

    // See PointerDecoder::KeepIndices(). The handles are not kept, so this has to be called before SetHandleLength().
    void KeepIndices(std::span<const uint32_t> indices)
    {
        GFXRECON_ASSERT(handle_data_len_ == 0);
        decoder_.KeepIndices(indices);
    }

    void SetExternalMemory(T* data, size_t capacity)
    {
        assert(handle_data_ == nullptr);

        if ((data != nullptr) && (capacity > 0))
        {
            handle_data_        = data;
            capacity_           = capacity;
            is_memory_external_ = true;
        }
        else
        {
            GFXRECON_LOG_WARNING("Handle pointer decoder's external memory was initialized with a NULL pointer");
        }
    }

    // See PointerDecoderBase::SetExpectedLength().
    void SetExpectedLength(size_t len) { decoder_.SetExpectedLength(len); }

    void SetHandleLength(size_t len, util::MonotonicAllocator& arena)
    {
        handle_data_len_ = len;

        if (!is_memory_external_)
        {
            handle_data_ = decoder_.AllocateOutputData(len, arena);
        }
    }

    size_t GetHandleLength() const { return handle_data_len_; }

    T* GetHandlePointer() { return handle_data_; }

    const T* GetHandlePointer() const { return handle_data_; }

    std::span<const T> GetHandleSpan() const { return std::span<const T>(GetHandlePointer(), GetHandleLength()); }

    size_t Decode(const uint8_t* buffer, size_t buffer_size, util::MonotonicAllocator& arena)
    {
        size_t bytes_read = decoder_.DecodeHandleId(buffer, buffer_size, arena);

        if (is_memory_external_ && !decoder_.IsNull())
        {
            decoder_.CheckExpectedLength("Handle pointer", capacity_);
        }

        return bytes_read;
    }

    // The value returned is only guaranteed to be valid if the current consumer has called SetConsumerData.
    void* GetConsumerData(size_t index) const
    {
        void* consumer_data = nullptr;

        if ((consumer_data_ != nullptr) && (index < handle_data_len_))
        {
            consumer_data = consumer_data_[index];
        }

        return consumer_data;
    }

    void SetConsumerData(size_t index, void* consumer_data, util::MonotonicAllocator& arena)
    {
        if (index < handle_data_len_)
        {
            if (consumer_data_ == nullptr)
            {
                consumer_data_ = arena.Allocate<void*>(handle_data_len_);
            }

            consumer_data_[index] = consumer_data;
        }
    }

  private:
    PointerDecoder<format::HandleId, T> decoder_;
    T*                                  handle_data_;
    size_t                              handle_data_len_;
    size_t                              capacity_;
    bool                                is_memory_external_;
    void**                              consumer_data_{ nullptr };
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_HANDLE_POINTER_DECODER_H
