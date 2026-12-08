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

#include <catch2/catch.hpp>

#include "util/monotonic_allocator.h"

#include <memory>

namespace
{

int destruction_count = 0;

// Counts its destructions, so the test sees which allocator destroys it.
struct Counted
{
    int value{ 0 };

    ~Counted() { ++destruction_count; }
};

} // namespace

TEST_CASE("A moved MonotonicAllocator keeps its objects", "[monotonic_allocator]")
{
    using gfxrecon::util::MonotonicAllocator;

    destruction_count = 0;

    auto     source = std::make_unique<MonotonicAllocator>(64);
    Counted* object = source->Allocate<Counted>();
    object->value   = 42;

    MonotonicAllocator target(std::move(*source));
    source.reset();

    // The source gave its block to the target, so destroying the source left the object alone.
    REQUIRE(destruction_count == 0);
    REQUIRE(object->value == 42);

    // The target goes on filling the same block, right after the object.
    int* next = target.Allocate<int>();
    REQUIRE(next == reinterpret_cast<int*>(object + 1));

    target.Clear(true);
    REQUIRE(destruction_count == 1);
}
