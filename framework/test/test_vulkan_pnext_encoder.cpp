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

// This file tests EncodePNextStruct's dispatch over binding::vulkan::catalog::extensible_structures.

#include <catch2/catch.hpp>

#include "binding/enumerants.h"
#include "encode/parameter_buffer.h"
#include "encode/parameter_encoder.h"
#include "encode/struct_pointer_encoder.h"
#include "generated/generated_vulkan_api_element_of.h"
#include "generated/generated_vulkan_catalog.h"
#include "generated/generated_vulkan_schema_enumerants.h"
#include "generated/generated_vulkan_schema_types.h"
#include "generated/generated_vulkan_struct_encoders.h"
#include "schema/structure_type_index.h"
#include "util/type_list.h"

#include "vulkan/vulkan.h"

#include <cstring>

namespace
{
using namespace gfxrecon;
} // namespace

// Checks that EncodePNextStruct writes the bytes EncodeStructPtr writes for every structure in the catalog, and that
// StructureTypeIndex finds its sType; a structure dispatched to the wrong encoder, or not at all, fails the compare.
// Each structure is zero-initialized with its sType set: enough to tell the structures apart, with no handles to
// register. Per-structure encoding is tested in test_vulkan_schema.cpp.
TEST_CASE("EncodePNextStruct dispatches every extensible structure to its encoder", "[schema][encode][pnext]")
{
    using ExtensibleStructures = binding::vulkan::catalog::extensible_structures;
    using Index                = schema::StructureTypeIndex<ExtensibleStructures>;

    auto same_bytes = [](const encode::ParameterBuffer& actual, const encode::ParameterBuffer& oracle) {
        return actual.GetDataSize() == oracle.GetDataSize() &&
               std::memcmp(actual.GetData(), oracle.GetData(), actual.GetDataSize()) == 0;
    };

    size_t visited = 0;
    util::TypeListForEach<ExtensibleStructures>([&]<typename Element>(Element) {
        using Struct = typename Element::element_type;
        INFO(binding::NameOf(Element::structure_type));

        Struct value{};
        value.sType = Element::structure_type;

        encode::ParameterBuffer  actual_buffer;
        encode::ParameterEncoder actual(&actual_buffer);
        encode::EncodePNextStruct(&actual, &value);

        encode::ParameterBuffer  oracle_buffer;
        encode::ParameterEncoder oracle(&oracle_buffer);
        encode::EncodeStructPtr(&oracle, &value);

        CHECK(same_bytes(actual_buffer, oracle_buffer));
        CHECK(Index::Find(Element::structure_type) != Index::End());
        ++visited;
    });
    CHECK(visited == Index::kSize);

    // A null chain, and a chain whose only node is one the loader adds, both encode as a null pointer.
    {
        VkBaseInStructure loader{ VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO, nullptr };

        encode::ParameterBuffer  oracle_buffer;
        encode::ParameterEncoder oracle(&oracle_buffer);
        oracle.EncodeStructPtrPreamble(nullptr);

        for (const void* chain : { static_cast<const void*>(nullptr), static_cast<const void*>(&loader) })
        {
            encode::ParameterBuffer  actual_buffer;
            encode::ParameterEncoder actual(&actual_buffer);
            encode::EncodePNextStruct(&actual, chain);
            CHECK(same_bytes(actual_buffer, oracle_buffer));
        }
    }

    // A loader node ahead of a recognized one is skipped, and the recognized one is encoded.
    {
        VkAttachmentReferenceStencilLayout stencil{};
        stencil.sType         = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_STENCIL_LAYOUT;
        stencil.stencilLayout = VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL;
        VkBaseInStructure loader{ VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO,
                                  reinterpret_cast<const VkBaseInStructure*>(&stencil) };

        encode::ParameterBuffer  actual_buffer;
        encode::ParameterEncoder actual(&actual_buffer);
        encode::EncodePNextStruct(&actual, &loader);

        encode::ParameterBuffer  oracle_buffer;
        encode::ParameterEncoder oracle(&oracle_buffer);
        encode::EncodeStructPtr(&oracle, &stencil);

        CHECK(same_bytes(actual_buffer, oracle_buffer));
    }

    // The two loader enumerants refer to no structure, so they are misses in the index.
    CHECK(Index::Find(VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO) == Index::End());
    CHECK(Index::Find(VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO) == Index::End());
}
