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

#include "decode/vulkan_stage_spec.h"

#include <initializer_list>
#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{

constexpr char kVersionKey[] = "version";
constexpr char kTreeKey[]    = "tree";
constexpr char kStageKey[]   = "stage";
constexpr char kParamsKey[]  = "params";
constexpr char kNextKey[]    = "next";

bool CheckKeys(const nlohmann::json&                   object,
               std::initializer_list<std::string_view> allowed_keys,
               const std::string&                      where,
               std::string&                            error_message)
{
    for (auto it = object.begin(); it != object.end(); ++it)
    {
        bool allowed = false;
        for (const std::string_view allowed_key : allowed_keys)
        {
            allowed = allowed || (it.key() == allowed_key);
        }

        if (!allowed)
        {
            error_message = where + " has the key \"" + it.key() + "\", which the format does not define";
            return false;
        }
    }

    return true;
}

bool ParseNode(const nlohmann::json& value, const std::string& path, StageNode& node, std::string& error_message)
{
    if (!value.is_object())
    {
        error_message = path + " must be an object";
        return false;
    }

    if (!CheckKeys(value, { kStageKey, kParamsKey, kNextKey }, path, error_message))
    {
        return false;
    }

    const auto stage = value.find(kStageKey);
    if (stage == value.end())
    {
        error_message = path + ".stage is missing";
        return false;
    }

    if (!stage->is_string())
    {
        error_message = path + ".stage must be a string";
        return false;
    }

    node.stage = stage->get<std::string>();
    if (node.stage.empty())
    {
        error_message = path + ".stage is empty";
        return false;
    }

    const auto params = value.find(kParamsKey);
    if (params != value.end())
    {
        if (!params->is_object())
        {
            error_message = path + ".params must be an object";
            return false;
        }

        node.params = *params;
    }

    const auto next = value.find(kNextKey);
    if (next != value.end())
    {
        if (!next->is_array())
        {
            error_message = path + ".next must be an array";
            return false;
        }

        for (size_t i = 0; i < next->size(); ++i)
        {
            StageNode child;
            if (!ParseNode((*next)[i], path + ".next[" + std::to_string(i) + "]", child, error_message))
            {
                return false;
            }

            node.next.push_back(std::move(child));
        }
    }

    return true;
}

} // namespace

bool ParseStageTree(std::string_view json_text, StageNode& tree, std::string& error_message)
{
    nlohmann::json document;
    try
    {
        document = nlohmann::json::parse(json_text.begin(), json_text.end());
    }
    catch (const nlohmann::json::parse_error& error)
    {
        error_message = std::string("not valid JSON: ") + error.what();
        return false;
    }

    if (!document.is_object())
    {
        error_message = "the top level must be an object";
        return false;
    }

    if (!CheckKeys(document, { kVersionKey, kTreeKey }, "the top level", error_message))
    {
        return false;
    }

    const auto version = document.find(kVersionKey);
    if (version == document.end())
    {
        error_message = "version is missing";
        return false;
    }

    if (!version->is_number_integer() || (*version != 1))
    {
        error_message = "version must be 1, and is " + version->dump();
        return false;
    }

    const auto root = document.find(kTreeKey);
    if (root == document.end())
    {
        error_message = "tree is missing";
        return false;
    }

    StageNode parsed;
    if (!ParseNode(*root, kTreeKey, parsed, error_message))
    {
        return false;
    }

    tree = std::move(parsed);
    return true;
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
