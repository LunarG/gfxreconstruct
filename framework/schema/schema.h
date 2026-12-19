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

// A Schema is the ordered Field list for one API element; this header holds the algorithms over it.
// NOTE: a Schema specialization is visible only where the API's schema definitions are included; elsewhere
// HasSchemaFields is false and WalkFields rejects the API element.

#ifndef GFXRECON_SCHEMA_SCHEMA_H
#define GFXRECON_SCHEMA_SCHEMA_H

#include "util/defines.h"
#include "schema/field.h"
#include "util/type_list.h"

#include <algorithm>
#include <array>
#include <concepts>
#include <initializer_list>
#include <type_traits>
#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(schema)

// Schema<ApiElement> is specialized in generated/generated_<api>_schema.h: Fields for a structure, Alternatives for a
// union, Parameters and Return for a command.
template <typename ApiElement>
struct Schema;

// TypedStructApiElement matches an API element with an enum structure_type: a structure the API discriminates by the
// type value in its first member carries that value on its API element.
template <typename Element>
concept TypedStructApiElement = requires
{
    Element::structure_type;
}
&&std::is_enum_v<std::remove_cv_t<decltype(Element::structure_type)>>;

// BitvaluesApiElement matches a bits enum: an enum API element that carries the Bitvalues token.
template <typename Element>
concept BitvaluesApiElement =
    EnumApiElement<Element> && util::TypeListContains_v<typename Element::semantics, semantic::Bitvalues>;

// HasSchemaFields is true when Schema<ApiElement> lists Fields. A union's Schema lists Alternatives, not Fields, so a
// union does not satisfy it; generated/generated_<api>_schema_checks.cpp asserts that.
template <typename ApiElement>
concept HasSchemaFields = requires
{
    typename Schema<ApiElement>::Fields;
    requires util::IsTypeList_v<typename Schema<ApiElement>::Fields>;
};

// HasCommandSchema is true when Schema<ApiElement> lists Parameters, the Fields of the command's parameters, and
// declares Return, the type description of the value the command returns: Void for a command that returns none.
// Return is not a Field: the API gives the returned value no name.
template <typename ApiElement>
concept HasCommandSchema = requires
{
    typename Schema<ApiElement>::Parameters;
    typename Schema<ApiElement>::Return;
    requires util::IsTypeList_v<typename Schema<ApiElement>::Parameters>;
    requires IsTypeDescription_v<typename Schema<ApiElement>::Return>;
};

template <typename Action, typename Storage, typename Field>
concept FieldActionFor = requires(Action& action, Storage& storage, Field field)
{
    action.Apply(storage, field);
};

GFXRECON_BEGIN_NAMESPACE(detail)

// Calls action.Apply(storage, Field{}) for each Field of the list, in list order.
// NOTE: the expansion MUST stay a braced list and never become a fold expression; util/type_list.h states why.
template <typename Action, typename Storage, typename... Fields>
void WalkFieldsImpl(Action& action, Storage& storage, util::TypeList<Fields...>)
{
    static_assert(util::CountOf(std::array<bool, sizeof...(Fields)>{ FieldActionFor<Action, Storage, Fields>... }) ==
                      sizeof...(Fields),
                  "Action must support Apply(Storage&, Field)");
    (void)std::initializer_list<int>{ (action.Apply(storage, Fields{}), 0)... };
}

GFXRECON_END_NAMESPACE(detail)

// Calls action.Apply(storage, Field{}) for each Field in Schema order; overload resolution selects the Apply from the
// Field's type description. If no overload accepts a Field, the static_assert in detail::WalkFieldsImpl stops the
// compile, and the compiler's error on the Apply call shows the Field.
template <HasSchemaFields ApiElement, typename Action, typename Storage>
void WalkFields(Action& action, Storage& storage)
{
    detail::WalkFieldsImpl(action, storage, typename Schema<ApiElement>::Fields{});
}

// Calls action.Apply(storage, Alternative{}) for the Alternative of Union whose selections hold selector_value, and
// calls nothing for a value no Alternative lists. Storage holds the union's members. If no overload accepts an
// Alternative, the static_assert below stops the compile and the diagnostic shows the Alternative.
// NOTE: every Alternative MUST carry selections. Two Alternatives that list one value are both applied for it.
template <UnionApiElement Union, typename Action, typename Storage, typename Selector>
void WalkSelectedAlternative(Action& action, Storage& storage, const Selector& selector_value)
{
    util::TypeListForEach<typename Schema<Union>::Alternatives>([&]<typename Alternative>(Alternative) {
        if constexpr (FieldActionFor<Action, Storage, Alternative>)
        {
            const auto& selections = Alternative::selections;

            if (std::find(selections.begin(), selections.end(), selector_value) != selections.end())
            {
                action.Apply(storage, Alternative{});
            }
        }
        else
        {
            static_assert(FieldActionFor<Action, Storage, Alternative>,
                          "Action must support Apply(Storage&, Alternative)");
        }
    });
}

// Calls action.Apply(storage, Parameter{}) for each parameter of a command in Schema order, as WalkFields does for
// the Fields of a structure. The command's returned value is not a Field and is not visited.
template <HasCommandSchema ApiElement, typename Action, typename Storage>
void WalkParameters(Action& action, Storage& storage)
{
    detail::WalkFieldsImpl(action, storage, typename Schema<ApiElement>::Parameters{});
}

GFXRECON_BEGIN_NAMESPACE(detail)

template <typename ApiElement, typename Function, typename Storage, typename... Fields>
constexpr bool InvocableFromFieldsImpl(util::TypeList<Fields...>)
{
    return requires(Function && function, Storage & storage)
    {
        {
            std::forward<Function>(function)(Fields::GetRef(storage)...)
            } -> std::same_as<ApiTypeOf_t<typename Schema<ApiElement>::Return>>;
    };
}

GFXRECON_END_NAMESPACE(detail)

template <typename ApiElement, typename Function, typename Storage>
concept InvocableFromFields = HasCommandSchema<ApiElement> &&
    detail::InvocableFromFieldsImpl<ApiElement, Function, Storage>(typename Schema<ApiElement>::Parameters{});

// Calls function(Parameter::GetRef(storage)...) with the command's parameters in Schema order and returns its result.
// InvocableFromFields requires the result to be the C type of the command's Return.
template <HasCommandSchema ApiElement, typename Function, typename Storage>
requires InvocableFromFields<ApiElement, Function, Storage>
decltype(auto) InvokeFromFields(Function&& function, Storage& storage)
{
    return util::ApplyFields<typename Schema<ApiElement>::Parameters>(
        [&]<typename Field>(Field) -> decltype(auto) { return Field::GetRef(storage); },
        std::forward<Function>(function));
}

GFXRECON_END_NAMESPACE(schema)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_SCHEMA_SCHEMA_H
