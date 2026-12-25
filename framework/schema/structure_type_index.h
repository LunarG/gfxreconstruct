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

// StructureTypeIndex indexes a list of structure API elements by their structure_type. The pNext decoder and encoder
// and the deep-copy dispatch call StructureTypeVisit over it to reach the API element for a run-time sType. Two API
// elements with the same structure_type fail to compile: the index is a constexpr util::KeyIndex.
#ifndef GFXRECON_SCHEMA_STRUCTURE_TYPE_INDEX_H
#define GFXRECON_SCHEMA_STRUCTURE_TYPE_INDEX_H

#include "schema/schema.h"
#include "util/defines.h"
#include "util/key_index.h"
#include "util/type_list.h"

#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(schema)

GFXRECON_BEGIN_NAMESPACE(detail)

// Returns the structure_type of each API element, as an array parallel to the list. The array's type is that of the
// first API element's structure_type. Fails to compile at the return when an API element has no structure_type, or
// has one that does not convert to that type.
template <typename... Elements>
constexpr auto MakeStructureTypeArray(util::TypeList<Elements...>)
{
    using Key = std::remove_cv_t<decltype(util::TypeListFront_t<util::TypeList<Elements...>>::structure_type)>;
    return std::array<Key, sizeof...(Elements)>{ Elements::structure_type... };
}

GFXRECON_END_NAMESPACE(detail)

// Find returns the position of a structure_type in List, or End(). util::Visit takes a position that is not End().
// List is a TypeList or a struct derived from one.
template <typename List>
requires util::TypeListLike<List>
class StructureTypeIndex
{
  public:
    using list     = List;
    using position = util::IndexPosition<StructureTypeIndex>;
    using key_type = typename decltype(detail::MakeStructureTypeArray(List{}))::value_type;

    static constexpr size_t kSize = util::TypeListSize_v<List>;

    static constexpr position Find(key_type key) { return position{ kKeys.Find(key) }; }
    static constexpr position End() { return position{ kSize }; }

  private:
    static constexpr util::KeyIndex<key_type, kSize> kKeys{ detail::MakeStructureTypeArray(List{}) };
};

// Visits the API element in List whose structure_type is key: on_find(Element{}, args...) when found,
// on_miss(args...) when not. on_find takes the API element as a tag, then the arguments on_miss takes, and the two
// return the same type. on_find is instantiated for every API element, so its constraint must hold for all of List.
template <typename List, typename Key, typename OnFind, typename OnMiss, typename... Args>
decltype(auto) StructureTypeVisit(const Key& key, OnFind&& on_find, OnMiss&& on_miss, Args&&... args)
{
    using Index = StructureTypeIndex<List>;
    static_assert(std::is_same_v<Key, typename Index::key_type>, "StructureTypeVisit: key type mismatch");

    if (const auto position = Index::Find(key); position != Index::End())
    {
        return util::Visit(position, on_find, std::forward<Args>(args)...);
    }
    else
    {
        return on_miss(std::forward<Args>(args)...);
    }
}
GFXRECON_END_NAMESPACE(schema)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_SCHEMA_STRUCTURE_TYPE_INDEX_H
