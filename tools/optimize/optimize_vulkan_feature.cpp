/*
** Copyright (c) 2020-2026 LunarG, Inc.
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

#include "optimize_vulkan_feature.h"

#if defined(GFXRECON_ENABLE_VULKAN)
// The modifier writes its block through gfxrecon_encode, we need to apply the same guard here
#include "vulkan_aliasing_group_modifier.h"
#include "vulkan_unused_descriptor_set_modifier.h"
#endif
#include "vulkan_file_optimizer.h"
#include "decode/annotation_handler.h"
#include "decode/file_processor.h"
#include "generated/generated_vulkan_referenced_resource_consumer.h"
#include "util/api_version_info.h"
#include "util/feature_module_registry.h"
#include "util/logging.h"

#include <nlohmann/json.hpp>

#include <cinttypes>
#include <memory>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(optimize)

GFXR_UTIL_REGISTER_FEATURE_CREATOR(OptimizeFeature, OptimizeVulkanFeature)

// Recording the resource aliasing groups changes where a replayer places aliased resources, so
// every existing caller of this tool gets that change by default and needs a way back.
constexpr char kNoAliasingMetadata[] = "--no-aliasing-metadata";

namespace
{

// Shows the capture's operation annotation to the modifiers during the scan pass.  The modification
// pass offers it to them again, to edit.
class OperationAnnotationScanner : public decode::AnnotationHandler
{
  public:
    explicit OperationAnnotationScanner(const VulkanFileOptimizer::Modifiers& modifiers) : modifiers_(modifiers) {}

    void ProcessAnnotation(uint64_t               block_index,
                           format::AnnotationType type,
                           const std::string&     label,
                           const std::string&     data) override
    {
        GFXRECON_UNREFERENCED_PARAMETER(block_index);

        if ((type != format::AnnotationType::kJson) || (label != format::kAnnotationLabelOperation))
        {
            return;
        }

        // Only an object can be edited, so nothing else counts as an operation annotation.
        const auto operation = nlohmann::ordered_json::parse(data, nullptr, false);
        if (operation.is_object())
        {
            for (const auto& modifier : modifiers_)
            {
                modifier->ScanOperationAnnotation(operation);
            }
        }
    }

  private:
    const VulkanFileOptimizer::Modifiers& modifiers_;
};

} // namespace

std::vector<util::FeatureOptionDesc> OptimizeVulkanFeature::GetOptionDescs() const
{
    return { { .name          = "",
               .description   = { "Do not detect aliased resources and do not record the resource aliasing",
                                  "groups in the capture, and remove the ones the input already has. Replay",
                                  "then places aliased resources one bind at a time, as it does for a",
                                  "capture this tool has not seen." },
               .has_argument  = false,
               .trigger_names = kNoAliasingMetadata } };
}

std::string OptimizeVulkanFeature::CompiledHeaderVersionString() const
{
#if defined(GFXRECON_ENABLE_VULKAN)
    return util::GetVulkanHeaderVersionString();
#else
    return "";
#endif
}

void OptimizeVulkanFeature::RegisterDetectionDecoder(decode::FileProcessor& file_processor, uint64_t block_limit)
{
    // Destroy decoder before consumer: decoder holds a raw pointer to consumer.
    detection_decoder_.reset();
    detection_consumer_ = std::make_unique<decode::VulkanDetectionConsumer>(block_limit);
    detection_decoder_  = std::make_unique<decode::VulkanDecoder>();
    detection_decoder_->AddConsumer(detection_consumer_.get());
    file_processor.AddDecoder(detection_decoder_.get());
}

bool OptimizeVulkanFeature::WasDetected() const
{
    return detection_consumer_ != nullptr && detection_consumer_->WasVulkanAPIDetected();
}

bool OptimizeVulkanFeature::ShouldRun(const util::ArgumentParser& args) const
{
    return WasDetected();
}

bool OptimizeVulkanFeature::ScanInput(const std::string&                    input_filename,
                                      const util::ArgumentParser&           args,
                                      std::unordered_set<format::HandleId>& unreferenced_ids,
                                      VulkanFileOptimizer::Modifiers&       modifiers)
{
    // Modifiers are constructed here, then dropped again if the scan finds nothing for them to do.
    VulkanFileOptimizer::Modifiers candidates;

#if defined(GFXRECON_ENABLE_VULKAN)
    // Runs even with the opt-out, to strip the groups an earlier run recorded.
    candidates.push_back(std::make_unique<VulkanAliasingGroupModifier>(!args.IsOptionSet(kNoAliasingMetadata)));
    candidates.push_back(std::make_unique<VulkanUnusedDescriptorSetModifier>());
#endif

    decode::FileProcessor file_processor;
    if (!file_processor.Initialize(input_filename))
    {
        return false;
    }

    decode::VulkanDecoder                    decoder;
    decode::VulkanReferencedResourceConsumer resref_consumer;
    decoder.AddConsumer(&resref_consumer);
    for (auto& candidate : candidates)
    {
        decoder.AddConsumer(candidate.get());
    }
    file_processor.AddDecoder(&decoder);

    OperationAnnotationScanner annotation_scanner(candidates);
    file_processor.SetAnnotationProcessor(&annotation_scanner);

    file_processor.ProcessAllFrames();

    if (file_processor.GetErrorState() != decode::BlockIOError::kErrorNone)
    {
        GFXRECON_WRITE_CONSOLE("A failure has occurred during file processing");
        return false;
    }

    // Command buffer submissions provide resource usage for frameless captures.
    if (file_processor.GetCurrentFrameNumber() == 0 && !resref_consumer.WasCommandBufferSubmissionSeen())
    {
        GFXRECON_WRITE_CONSOLE("File did not contain any frames or command buffer submissions");
        return false;
    }

    resref_consumer.GetReferencedHandleIds(nullptr, &unreferenced_ids);

    for (auto& candidate : candidates)
    {
        if (candidate->CanOptimize())
        {
            modifiers.push_back(std::move(candidate));
        }
    }
    return true;
}

bool OptimizeVulkanFeature::WriteOptimizedFile(const std::string&                          input_filename,
                                               const std::string&                          output_filename,
                                               const std::unordered_set<format::HandleId>& unreferenced_ids,
                                               VulkanFileOptimizer::Modifiers              modifiers)
{
    // Stream the input to the output, dropping unreferenced calls and data and applying the modifiers.
    VulkanFileOptimizer file_optimizer(unreferenced_ids, std::move(modifiers));
    if (!file_optimizer.Initialize(input_filename, output_filename, "optimize"))
    {
        return false;
    }

    file_optimizer.Process();

    if (file_optimizer.GetErrorState() != decode::BlockIOError::kErrorNone)
    {
        GFXRECON_WRITE_CONSOLE("A failure has occurred during file processing");
        return false;
    }

    GFXRECON_WRITE_CONSOLE("Resource filtering complete - Removed %" PRIu32 " blocks",
                           file_optimizer.GetNumRemovedBlocks());
    GFXRECON_WRITE_CONSOLE("\tOriginal file size: %" PRIu64 " bytes", file_optimizer.GetNumBytesRead());
    GFXRECON_WRITE_CONSOLE("\tOptimized file size: %" PRIu64 " bytes", file_optimizer.GetNumBytesWritten());
    return true;
}

bool OptimizeVulkanFeature::Optimize(const std::string&          input_filename,
                                     const std::string&          output_filename,
                                     const util::ArgumentParser& args)
{
    GFXRECON_WRITE_CONSOLE("Scanning Vulkan file %s for optimizations.", input_filename.c_str());

    std::unordered_set<format::HandleId> unreferenced_ids;
    VulkanFileOptimizer::Modifiers       modifiers;
    if (!ScanInput(input_filename, args, unreferenced_ids, modifiers))
    {
        return false;
    }

    if (unreferenced_ids.empty() && modifiers.empty())
    {
        GFXRECON_WRITE_CONSOLE("Nothing to optimize. A new file will not be created.");
        return true;
    }

    if (!unreferenced_ids.empty())
    {
        GFXRECON_WRITE_CONSOLE("Writing optimized file, removing initialization data for %" PRIu64 " unused resources.",
                               unreferenced_ids.size());
    }

    return WriteOptimizedFile(input_filename, output_filename, unreferenced_ids, std::move(modifiers));
}

GFXRECON_END_NAMESPACE(optimize)
GFXRECON_END_NAMESPACE(gfxrecon)
