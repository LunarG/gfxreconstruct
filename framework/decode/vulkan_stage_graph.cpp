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

#include "decode/vulkan_stage_graph.h"

#include "util/logging.h"

#include <algorithm>
#include <cstdint>
#include <optional>
#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{

std::string JoinNames(std::span<const StageRegistryEntry> registry)
{
    std::string names = kReplayStageName;
    for (const StageRegistryEntry& entry : registry)
    {
        names += ", ";
        names += entry.name;
    }
    return names;
}

// For example: stages[2] (NULLOP)
std::string Label(std::span<const StageCreateInfo> stages, size_t index)
{
    return "stages[" + std::to_string(index) + "] (" + stages[index].name + ")";
}

// Checks the next indices and the name of each StageCreateInfo, and that exactly one names the replay consumer.
bool CheckStages(std::span<const StageCreateInfo>    stages,
                 std::span<const StageRegistryEntry> registry,
                 std::string&                        error_message)
{
    std::optional<size_t> replay_index;

    for (size_t i = 0; i < stages.size(); ++i)
    {
        const StageCreateInfo& create_info = stages[i];

        for (auto next = create_info.next.begin(); next != create_info.next.end(); ++next)
        {
            if (*next >= stages.size())
            {
                error_message = Label(stages, i) + " lists " + std::to_string(*next) +
                                " in next, and the last index in stages is " + std::to_string(stages.size() - 1);
                return false;
            }

            if (std::find(create_info.next.begin(), next, *next) != next)
            {
                error_message = Label(stages, i) + " lists " + std::to_string(*next) + " twice in next";
                return false;
            }
        }

        if (create_info.name == kReplayStageName)
        {
            if (replay_index.has_value())
            {
                error_message = Label(stages, *replay_index) + " and " + Label(stages, i) +
                                " both name the replay consumer. Name it once";
                return false;
            }

            replay_index = i;

            if (!create_info.next.empty())
            {
                error_message = Label(stages, i) + " has next, and the replay consumer is an end point";
                return false;
            }

            // empty() is true for null, the value when the file gives no params.
            if (!create_info.params.empty())
            {
                error_message = Label(stages, i) + " has params, and the replay consumer takes none";
                return false;
            }
        }
        else if (FindStage(registry, create_info.name) == nullptr)
        {
            error_message = "stages[" + std::to_string(i) + "] names \"" + create_info.name +
                            "\", which is not a stage. The stages are: " + JoinNames(registry);
            return false;
        }
    }

    if (!replay_index.has_value())
    {
        error_message = std::string("no stage is ") + kReplayStageName + ", so replay would not run any call";
        return false;
    }

    return true;
}

// Walks the graph depth first from stages[0], and fails on a cycle, on a stage that two stages list in next, and on a
// stage that it does not reach. Expects every next index to name a stage.
bool CheckGraph(std::span<const StageCreateInfo> stages, std::string& error_message)
{
    enum class Visit : uint8_t
    {
        kNotSeen,
        kOnPath,
        kDone,
    };

    struct Step
    {
        size_t stage;
        size_t next_position;
    };

    std::vector<Visit>  visits(stages.size(), Visit::kNotSeen);
    std::vector<size_t> senders(stages.size()); // The stage that lists each entered stage in next.
    std::vector<Step>   path = { { 0, 0 } };
    visits[0]                = Visit::kOnPath;

    while (!path.empty())
    {
        Step&                      step = path.back();
        const std::vector<size_t>& next = stages[step.stage].next;

        if (step.next_position == next.size())
        {
            visits[step.stage] = Visit::kDone;
            path.pop_back();
            continue;
        }

        const size_t child = next[step.next_position];
        ++step.next_position;

        if (visits[child] == Visit::kOnPath)
        {
            // The cycle is the part of the path from child to the top, then back to child.
            std::string cycle;
            for (auto on_path = std::find_if(
                     path.begin(), path.end(), [child](const Step& visited) { return visited.stage == child; });
                 on_path != path.end();
                 ++on_path)
            {
                cycle += Label(stages, on_path->stage) + " -> ";
            }
            cycle += Label(stages, child);

            error_message = "the stages form a cycle: " + cycle;
            return false;
        }

        // A stage that two stages list in next would receive every call twice.
        if (visits[child] == Visit::kDone)
        {
            error_message = Label(stages, senders[child]) + " and " + Label(stages, step.stage) + " both list " +
                            Label(stages, child) + " in next. Only one stage can list a stage in next";
            return false;
        }

        visits[child]  = Visit::kOnPath;
        senders[child] = step.stage;
        path.push_back({ child, 0 }); // step is not valid after this.
    }

    for (size_t i = 0; i < stages.size(); ++i)
    {
        if (visits[i] == Visit::kNotSeen)
        {
            error_message = Label(stages, i) + " never receives a call, because no next path from stages[0] reaches it";
            return false;
        }
    }

    return true;
}

} // namespace

std::unique_ptr<VulkanStageGraph> VulkanStageGraph::Build(std::span<const StageCreateInfo>    stages,
                                                          VulkanConsumer*                     replay_consumer,
                                                          std::string&                        error_message,
                                                          std::span<const StageRegistryEntry> registry)
{
    if (replay_consumer == nullptr)
    {
        error_message = "there is no replay consumer";
        return nullptr;
    }

    if (stages.empty())
    {
        error_message = "there are no stages";
        return nullptr;
    }

    // Check everything before creating a stage, because creating one can have effects, such as opening a file.
    if (!CheckStages(stages, registry, error_message) || !CheckGraph(stages, error_message))
    {
        return nullptr;
    }

    // The constructor is private, so make_unique cannot reach it.
    std::unique_ptr<VulkanStageGraph> graph(new VulkanStageGraph(replay_consumer));
    graph->stages_.reserve(stages.size());
    graph->next_.reserve(stages.size());

    for (size_t i = 0; i < stages.size(); ++i)
    {
        const StageCreateInfo& create_info = stages[i];

        graph->next_.push_back(create_info.next);

        if (create_info.name == kReplayStageName)
        {
            // Consumer() gives the replay consumer for a null entry.
            graph->stages_.push_back(nullptr);
            continue;
        }

        const StageRegistryEntry*                entry = FindStage(registry, create_info.name);
        std::unique_ptr<VulkanConsumerStageBase> stage = entry->create(StageContext{ create_info.params });
        if (stage == nullptr)
        {
            error_message = Label(stages, i) + " failed to create, check its params";
            return nullptr;
        }

        stage->SetName(entry->name);
        graph->stages_.push_back(std::move(stage));
    }

    for (size_t i = 0; i < stages.size(); ++i)
    {
        for (const size_t next : stages[i].next)
        {
            // CheckStages() rejects next on the replay consumer, so only a created stage has next.
            GFXRECON_ASSERT(graph->stages_[i] != nullptr);
            graph->stages_[i]->AddNext(graph->Consumer(next));
        }
    }

    return graph;
}

VulkanConsumer* VulkanStageGraph::Consumer(size_t index) const
{
    return (stages_[index] != nullptr) ? stages_[index].get() : replay_consumer_;
}

std::string VulkanStageGraph::Describe() const
{
    std::string text;
    for (size_t i = 0; i < stages_.size(); ++i)
    {
        if (i > 0)
        {
            text += "; ";
        }

        text += std::to_string(i) + " ";
        text += (stages_[i] != nullptr) ? stages_[i]->GetName() : std::string(kReplayStageName);

        for (size_t j = 0; j < next_[i].size(); ++j)
        {
            text += (j == 0) ? " -> " : ", ";
            text += std::to_string(next_[i][j]);
        }
    }
    return text;
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
