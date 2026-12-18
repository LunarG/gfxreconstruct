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

#include "decode/vulkan_stage_pipeline.h"

#include "util/logging.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{

std::string JoinNames(std::span<const StageRegistryEntry> registry)
{
    if (registry.empty())
    {
        return "none";
    }

    std::string names;
    for (const StageRegistryEntry& entry : registry)
    {
        if (!names.empty())
        {
            names += ", ";
        }
        names += entry.name;
    }
    return names;
}

} // namespace

std::unique_ptr<VulkanStagePipeline> VulkanStagePipeline::Build(const StageNode*                    tree,
                                                                VulkanConsumer*                     replay_consumer,
                                                                std::span<const StageRegistryEntry> registry)
{
    if (replay_consumer == nullptr)
    {
        GFXRECON_LOG_ERROR("Cannot build the stage pipeline without a replay consumer");
        return nullptr;
    }

    // The constructor is private, so make_unique cannot reach it.
    std::unique_ptr<VulkanStagePipeline> pipeline(new VulkanStagePipeline());

    size_t position = 1;
    for (const StageNode* node = tree; node != nullptr; ++position)
    {
        if (node->next.size() > 1)
        {
            GFXRECON_LOG_ERROR("Cannot build the stages: stage %zu (%s) has %zu next stages, and branching needs a "
                               "second consumer, which replay does not support yet",
                               position,
                               node->stage.c_str(),
                               node->next.size());
            return nullptr;
        }

        const StageRegistryEntry* entry = FindStage(registry, node->stage);
        if (entry == nullptr)
        {
            GFXRECON_LOG_ERROR("Cannot build the stages: stage %zu names \"%s\", which is not a stage. The stages "
                               "are: %s",
                               position,
                               node->stage.c_str(),
                               JoinNames(registry).c_str());
            return nullptr;
        }

        std::unique_ptr<VulkanConsumerStageBase> consumer = entry->create(StageContext{ node->params });
        if (consumer == nullptr)
        {
            GFXRECON_LOG_ERROR(
                "Cannot build the stages: stage %zu (%s) failed to create, check its params", position, entry->name);
            return nullptr;
        }

        pipeline->stages_.push_back({ entry->name, std::move(consumer) });

        node = node->next.empty() ? nullptr : &node->next.front();
    }

    for (size_t i = 1; i < pipeline->stages_.size(); ++i)
    {
        pipeline->stages_[i - 1].consumer->AddNext(pipeline->stages_[i].consumer.get());
    }

    if (pipeline->stages_.empty())
    {
        pipeline->root_ = replay_consumer;
    }
    else
    {
        pipeline->stages_.back().consumer->AddNext(replay_consumer);
        pipeline->root_ = pipeline->stages_.front().consumer.get();
    }

    return pipeline;
}

std::string VulkanStagePipeline::Describe() const
{
    std::string text;
    for (const Stage& stage : stages_)
    {
        text += stage.name;
        text += " -> ";
    }
    text += "replay";
    return text;
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
