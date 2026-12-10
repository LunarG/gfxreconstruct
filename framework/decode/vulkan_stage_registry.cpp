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

#include "decode/vulkan_stage_registry.h"

#include "generated/generated_vulkan_consumer_stage.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{

// The generated VulkanConsumerStage forwards every call unchanged.
std::unique_ptr<VulkanConsumerStageBase> CreateNullop(const StageContext&)
{
    return std::make_unique<VulkanConsumerStage>();
}

// Every stage that a --stages tree file can name. To add a stage, add an entry:
//   name:        name as specified in the tree file.
//   description: one line for the --stages help.
//   create:      create function called once per tree node with the node's params.
// The list is explicit because the linker can drop self-registering static objects from a static library.
constexpr StageRegistryEntry kStageRegistry[] = {
    { "nullop", "Pass every call through unchanged.", &CreateNullop },
};

} // namespace

std::span<const StageRegistryEntry> GetStageRegistry()
{
    return kStageRegistry;
}

const StageRegistryEntry* FindStage(std::span<const StageRegistryEntry> registry, std::string_view name)
{
    for (const StageRegistryEntry& entry : registry)
    {
        if (name == entry.name)
        {
            return &entry;
        }
    }

    return nullptr;
}

const StageRegistryEntry* FindStage(std::string_view name)
{
    return FindStage(GetStageRegistry(), name);
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
