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

#ifndef GFXRECON_DECODE_VULKAN_STAGE_GRAPH_H
#define GFXRECON_DECODE_VULKAN_STAGE_GRAPH_H

#include "decode/vulkan_consumer_stage_base.h"
#include "decode/vulkan_stage_graph_file.h"
#include "decode/vulkan_stage_registry.h"
#include "util/defines.h"

#include <memory>
#include <span>
#include <string>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// The stages of a stage graph file, linked as a tree rooted at stages[0] so that each stage receives each call once.
// The kReplayStageName entry is replay_consumer, which the caller owns. Destroy the graph before replay_consumer,
// because the stages hold raw pointers to it.
class VulkanStageGraph
{
  public:
    // Returns nullptr and sets error_message when the stages fail CheckStages() or CheckGraph(), or a stage fails
    // to create.
    static std::unique_ptr<VulkanStageGraph> Build(std::span<const StageCreateInfo>    stages,
                                                   VulkanConsumer*                     replay_consumer,
                                                   std::string&                        error_message,
                                                   std::span<const StageRegistryEntry> registry = GetStageRegistry());

    // The consumer to give to the decoder.
    VulkanConsumer* Root() const { return Consumer(0); }

    // One line, for example: 0 NULLOP -> 1, 2; 1 NULLOP; 2 VULKAN_REPLAY
    std::string Describe() const;

  private:
    explicit VulkanStageGraph(VulkanConsumer* replay_consumer) : replay_consumer_(replay_consumer) {}

    // The consumer at an index of the stages array.
    VulkanConsumer* Consumer(size_t index) const;

    std::vector<std::unique_ptr<VulkanConsumerStageBase>> stages_;
    VulkanConsumer*                                       replay_consumer_ = nullptr;

    // The next indices of each StageCreateInfo, for Describe().
    std::vector<std::vector<size_t>> next_;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_STAGE_GRAPH_H
