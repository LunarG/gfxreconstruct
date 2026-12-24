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

#ifndef GFXRECON_DECODE_VULKAN_STAGE_GRAPH_FILE_H
#define GFXRECON_DECODE_VULKAN_STAGE_GRAPH_FILE_H

#include "util/defines.h"

#include "nlohmann/json.hpp"

#include <string>
#include <string_view>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// A stage graph file is the JSON file that --stages names. VulkanStageGraph::Build() creates a stage from each entry
// of its stages array, and stages[0] receives the calls from the decoder.

// The name that stands for the replay consumer in a stage graph file.
constexpr char kReplayStageName[] = "VULKAN_REPLAY";

// One entry of a stage graph file's stages array.
struct StageCreateInfo
{
    std::string    name;
    nlohmann::json params;

    std::vector<size_t> next; // Indices into the stages array.
};

// Checks the format, and that every index in next names an entry of stages.
// VulkanStageGraph::Build() checks the names and the graph.
bool ParseStageGraph(std::string_view json_text, std::vector<StageCreateInfo>& stages, std::string& error_message);

// The stages that replay runs without --stages: only the replay consumer.
std::vector<StageCreateInfo> GetDefaultStages();

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_STAGE_GRAPH_FILE_H
