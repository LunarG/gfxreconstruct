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

#ifndef GFXRECON_DECODE_VULKAN_STAGE_PIPELINE_H
#define GFXRECON_DECODE_VULKAN_STAGE_PIPELINE_H

#include "decode/vulkan_consumer_stage_base.h"
#include "decode/vulkan_stage_registry.h"
#include "decode/vulkan_stage_spec.h"
#include "util/defines.h"

#include <memory>
#include <span>
#include <string>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// Chains the stages of a tree between the decoder and the replay consumer. Each stage holds a raw pointer to the next
// consumer, so destroy the pipeline before the replay consumer.
class VulkanStagePipeline
{
  public:
    // Returns nullptr and logs an error when a stage is unknown, fails to create, or has more than one next.
    static std::unique_ptr<VulkanStagePipeline>
    Build(const StageNode*                    tree,
          VulkanConsumer*                     replay_consumer,
          std::span<const StageRegistryEntry> registry = GetStageRegistry());

    // The consumer to give to the decoder.
    VulkanConsumer* Root() const { return root_; }

    std::string Describe() const;

  private:
    struct Stage
    {
        std::string                              name;
        std::unique_ptr<VulkanConsumerStageBase> consumer;
    };

    VulkanStagePipeline() = default;

    std::vector<Stage> stages_;
    VulkanConsumer*    root_ = nullptr;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_STAGE_PIPELINE_H
