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

#include "decode/vulkan_stage_graph_file.h"

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{

constexpr char kVersionKey[] = "version";
constexpr char kStagesKey[]  = "stages";
constexpr char kNameKey[]    = "name";
constexpr char kParamsKey[]  = "params";
constexpr char kNextKey[]    = "next";

bool CheckKeys(const nlohmann::json&                   object,
               std::initializer_list<std::string_view> allowed_keys,
               const std::string&                      where,
               std::string&                            error_message)
{
    for (auto it = object.begin(); it != object.end(); ++it)
    {
        if (std::find(allowed_keys.begin(), allowed_keys.end(), it.key()) == allowed_keys.end())
        {
            error_message = where + " has the key \"" + it.key() + "\", which the format does not define";
            return false;
        }
    }

    return true;
}

bool ParseStageCreateInfo(const nlohmann::json& value,
                          const std::string&    path,
                          size_t                stage_count,
                          StageCreateInfo&      create_info,
                          std::string&          error_message)
{
    if (!value.is_object())
    {
        error_message = path + " must be an object";
        return false;
    }

    if (!CheckKeys(value, { kNameKey, kParamsKey, kNextKey }, path, error_message))
    {
        return false;
    }

    const auto name = value.find(kNameKey);
    if (name == value.end())
    {
        error_message = path + ".name is missing";
        return false;
    }

    if (!name->is_string())
    {
        error_message = path + ".name must be a string";
        return false;
    }

    create_info.name = name->get<std::string>();
    if (create_info.name.empty())
    {
        error_message = path + ".name is empty";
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

        create_info.params = *params;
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
            const nlohmann::json& index      = (*next)[i];
            const std::string     index_path = path + ".next[" + std::to_string(i) + "]";

            if (!index.is_number_unsigned())
            {
                error_message = index_path + " must be an index into stages, and is " + index.dump();
                return false;
            }

            // Compare before narrowing, because size_t can be 32 bits.
            const uint64_t index_value = index.get<uint64_t>();
            if (index_value >= stage_count)
            {
                error_message = index_path + " is " + std::to_string(index_value) +
                                ", and the last index in stages is " + std::to_string(stage_count - 1);
                return false;
            }

            create_info.next.push_back(static_cast<size_t>(index_value));
        }
    }

    return true;
}

} // namespace

bool ParseStageGraph(std::string_view json_text, std::vector<StageCreateInfo>& stages, std::string& error_message)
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

    if (!CheckKeys(document, { kVersionKey, kStagesKey }, "the top level", error_message))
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

    const auto stages_value = document.find(kStagesKey);
    if (stages_value == document.end())
    {
        error_message = "stages is missing";
        return false;
    }

    if (!stages_value->is_array())
    {
        error_message = "stages must be an array";
        return false;
    }

    // stages[0] receives the calls, so it must exist.
    if (stages_value->empty())
    {
        error_message = "stages is empty";
        return false;
    }

    std::vector<StageCreateInfo> parsed(stages_value->size());
    for (size_t i = 0; i < parsed.size(); ++i)
    {
        const std::string path = std::string(kStagesKey) + "[" + std::to_string(i) + "]";
        if (!ParseStageCreateInfo((*stages_value)[i], path, parsed.size(), parsed[i], error_message))
        {
            return false;
        }
    }

    stages = std::move(parsed);
    return true;
}

std::vector<StageCreateInfo> GetDefaultStages()
{
    StageCreateInfo replay;
    replay.name = kReplayStageName;
    return { replay };
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
