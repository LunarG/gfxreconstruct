/*
** Copyright (c) 2025 LunarG, Inc.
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

#include "decode/vulkan_object_info.h"
#include "decode/vulkan_replay_dump_resources_delegate.h"
#include "decode/vulkan_replay_dump_resources_common.h"
#include "decode/vulkan_replay_dump_resources_delegate_dumped_resources.h"
#include "generated/generated_vulkan_enum_to_string.h"
#include "util/buffer_writer.h"
#include "util/hash.h"
#include "util/image_writer.h"
#include "util/logging.h"
#include "util/remote_channel.h"
#include "Vulkan-Utility-Libraries/vk_format_utils.h"

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <unordered_set>
#include <variant>
#include <vulkan/vulkan_core.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// A command can be dumped several times: its command buffer may be listed more than once in a vkQueueSubmit, and a
// secondary may be executed more than once. The two helpers below report which execution a dump is of, in the name
// of a per-command json file and in the json entry itself.
//
// The meta commands of the state setup block are not part of a submission: they have no submit_position.

// <qs>, the pSubmits (si) and pCommandBuffers (cb) indices of the command buffer in it, <bcb> and, for a command of
// a secondary, the vkCmdExecuteCommands (ec) and the index of the secondary in its pCommandBuffers (ecp, the
// "executeCommandsPosition" of the json entry). Each token appears once, so a name can be parsed by token.
static std::string CommandLocationFileNameSuffix(const DumpedCommandLocation& dumped_resources)
{
    std::stringstream suffix;
    suffix << "_qs_" << dumped_resources.qs_index;
    if (dumped_resources.submit_position.has_value())
    {
        suffix << "_si_" << dumped_resources.submit_position->first << "_cb_"
               << dumped_resources.submit_position->second;
    }

    suffix << "_bcb_" << dumped_resources.bcb_index;
    if (dumped_resources.execute_cmds_index != UNDEFINED_INDEX)
    {
        suffix << "_ec_" << dumped_resources.execute_cmds_index << "_ecp_"
               << dumped_resources.execute_cmds_cmd_buf_index;
    }

    return suffix.str();
}

static void WriteCommandLocation(nlohmann::ordered_json& json_entry, const DumpedCommandLocation& dumped_resources)
{
    json_entry["beginCommandBufferIndex"] = dumped_resources.bcb_index;
    json_entry["queueSubmitIndex"]        = dumped_resources.qs_index;

    // The "Position" of the command buffer in the input json: [pSubmits index, pCommandBuffers index]
    if (dumped_resources.submit_position.has_value())
    {
        json_entry["queueSubmitPosition"] = nlohmann::ordered_json::array(
            { dumped_resources.submit_position->first, dumped_resources.submit_position->second });
    }

    // Commands recorded in a secondary command buffer report the vkCmdExecuteCommands that executed them and the
    // "Position" of the secondary in it: its index in pCommandBuffers. Together they tell the executions of the same
    // secondary apart. For commands recorded directly in the primary, and for the meta commands of the state setup
    // section, both are left out.
    if (dumped_resources.execute_cmds_index != UNDEFINED_INDEX)
    {
        json_entry["executeCommandsIndex"]    = dumped_resources.execute_cmds_index;
        json_entry["executeCommandsPosition"] = dumped_resources.execute_cmds_cmd_buf_index;
    }
}

// Returns the options the command, or the snapshot, a dump belongs to is dumped with
static const DumpResourcesCommandOptions& GetCommandOptions(const VulkanDelegateCommandParameters& command_parameters)
{
    return std::visit(
        [](const auto* params) -> const DumpResourcesCommandOptions& {
            GFXRECON_ASSERT(params != nullptr);
            return params->options;
        },
        command_parameters);
}

void DefaultVulkanDumpResourcesDelegate::InsertCommandOptions(nlohmann::ordered_json&            command_entry,
                                                              const DumpResourcesCommandOptions& command_options)
{
    if (command_options != top_level_command_options_)
    {
        dump_json_.InsertCommandOptions(command_entry, command_options);
    }
}

void DefaultVulkanDumpResourcesDelegate::DumpDrawCallInfo(const VulkanDelegateDumpDrawCallContext& draw_call_info)
{
    switch (draw_call_info.command_type)
    {
        case DumpResourcesPipelineStage::kGraphics:
            GenerateOutputJsonDrawCallInfo(draw_call_info);
            break;
        case DumpResourcesPipelineStage::kCompute:
            GenerateOutputJsonDispatchInfo(draw_call_info);
            break;
        case DumpResourcesPipelineStage::kRayTracing:
            GenerateOutputJsonTraceRaysIndex(draw_call_info);
            break;
        case DumpResourcesPipelineStage::kTransfer:
            GenerateOutputJsonTransferInfo(draw_call_info);
            break;
        case DumpResourcesPipelineStage::kResources:
            GenerateOutputJsonResourcesInfo(draw_call_info);
            break;
        default:
            break;
    }
}

bool DefaultVulkanDumpResourcesDelegate::DumpResource(const VulkanDelegateDumpResourceContext& delegate_context)
{
    const DumpedResourceBase* resource_info = delegate_context.dumped_resource;
    switch (resource_info->type)
    {
        case DumpResourceType::kRtv:
        case DumpResourceType::kDsv:
        case DumpResourceType::kImageDescriptor:
        case DumpResourceType::kDispatchTraceRaysImage:
        case DumpResourceType::kDispatchTraceRaysImageDescriptor:
            return DumpImageToFile(delegate_context);
            break;

        case DumpResourceType::kVertex:
        case DumpResourceType::kIndex:
        case DumpResourceType::kBufferDescriptor:
        case DumpResourceType::kDispatchTraceRaysBuffer:
        case DumpResourceType::kDispatchTraceRaysBufferDescriptor:
        case DumpResourceType::kInlineUniformBufferDescriptor:
        case DumpResourceType::kDispatchTraceRaysInlineUniformBufferDescriptor:
            return DumpBufferToFile(delegate_context);
            break;

        case DumpResourceType::kAccelerationStructure:
            return DumpAccelerationStructureToFile(delegate_context);
            break;

        case DumpResourceType::kInitBufferMetaCommand:
        case DumpResourceType::kInitImageMetaCommand:
        case DumpResourceType::kCopyBuffer:
        case DumpResourceType::kCopyBufferToImage:
        case DumpResourceType::kCopyImage:
        case DumpResourceType::kCopyImageToBuffer:
        case DumpResourceType::kBlitImage:
        case DumpResourceType::kBuildAccelerationStructure:
        case DumpResourceType::kCopyAccelerationStructure:
            return DumpTransferCommandToFile(delegate_context);
            break;

        case DumpResourceType::kSnapshotBuffer:
        case DumpResourceType::kSnapshotImage:
        case DumpResourceType::kSnapshotAccelerationStructure:
            return DumpSnapshotResourceToFile(delegate_context);
            break;

        default:
            GFXRECON_LOG_ERROR("%s(): Unexpected resources type (%d)", __func__, static_cast<int>(resource_info->type));
            GFXRECON_ASSERT(0);
            break;
    }

    return false;
}

// Disk writes drop meta, so it is only built for a remote session.
static nlohmann::ordered_json ProducerMeta()
{
    nlohmann::ordered_json meta;
    if (util::RemoteChannel::IsActive())
    {
        meta["producer"] = "dumpResources";
    }
    return meta;
}

nlohmann::ordered_json DefaultVulkanDumpResourcesDelegate::GenerateFileMeta(const DumpedFileInfo& file_info)
{
    nlohmann::ordered_json meta = ProducerMeta();
    if (meta.is_null())
    {
        return meta;
    }

    GFXRECON_ASSERT(file_info.resource != nullptr);
    if (std::visit([](const auto* params) { return params == nullptr; }, file_info.command_parameters))
    {
        GFXRECON_LOG_ERROR("%s(): Missing command parameters", __func__);
        GFXRECON_ASSERT(0);
        return meta;
    }

    if (const auto* dc_params =
            std::get_if<const DrawCallsDumpingContext::DrawCallParams*>(&file_info.command_parameters))
    {
        auto& entry = meta["drawCallCommands"];
        GenerateDrawCallHeader(**dc_params, entry);
        InsertDrawCallFile(**dc_params, entry, file_info);
    }
    else if (const auto* disp_params =
                 std::get_if<const DispatchTraceRaysDumpingContext::DispatchParams*>(&file_info.command_parameters))
    {
        // Every file a dispatch or trace rays writes belongs to a descriptor
        auto& entry = meta["dispatchCommands"];
        GenerateDispatchHeader(**disp_params, entry);
        InsertDescriptorFile(entry, file_info);
    }
    else if (const auto* tr_params =
                 std::get_if<const DispatchTraceRaysDumpingContext::TraceRaysParams*>(&file_info.command_parameters))
    {
        auto& entry = meta["traceRaysCommands"];
        GenerateTraceRaysHeader(**tr_params, entry);
        InsertDescriptorFile(entry, file_info);
    }
    else if (const auto* snapshot_params = std::get_if<const ResourcesSnapshotParams*>(&file_info.command_parameters))
    {
        auto& entry = meta["resourceSnapshots"];
        GenerateResourcesHeader(**snapshot_params, entry);
        InsertSnapshotFile(entry, file_info);
    }
    else
    {
        const auto* transfer_params = std::get<const TransferParams*>(file_info.command_parameters);
        auto&       entry           = meta["transferCommands"];
        GenerateTransferHeader(*transfer_params, entry);
        InsertTransferFile(entry["parameters"], file_info);
    }

    return meta;
}

bool DefaultVulkanDumpResourcesDelegate::DumpBufferToFile(DumpedBuffer&           dumped_buffer,
                                                          const std::string&      filename,
                                                          const DumpedHostData&   data,
                                                          const util::Compressor* compressor,
                                                          const DumpedFileInfo&   file_info)
{
    dumped_buffer.filename            = filename;
    const nlohmann::ordered_json meta = GenerateFileMeta(file_info);

    const size_t bytes_written = util::bufferwriter::WriteBuffer(filename, data.data(), data.size(), compressor, meta);

    if (!bytes_written)
    {
        GFXRECON_LOG_ERROR("Error writing file %s", filename.c_str());
        dumped_buffer.filename.clear();
        return false;
    }

    if (bytes_written && bytes_written != data.size())
    {
        GFXRECON_ASSERT(compressor != nullptr);
        dumped_buffer.compressed_size = bytes_written;
    }

    return bytes_written ? true : false;
}

std::string DefaultVulkanDumpResourcesDelegate::GenerateBufferFilename(const DumpedResourceBase& dumped_resource,
                                                                       bool                      before_command,
                                                                       uint32_t                  region_index,
                                                                       const TransferParams*     transfer_params) const
{
    uint64_t hash = 0;

    switch (dumped_resource.type)
    {
        case DumpResourceType::kVertex:
        case DumpResourceType::kIndex:
        {
            GFXRECON_ASSERT(region_index == NO_INDEX);

            const DumpedVertexIndexBuffer& vertex_index_buffer =
                static_cast<const DumpedVertexIndexBuffer&>(dumped_resource);
            util::hash::hash_combine_64(hash, vertex_index_buffer.buffer.buffer_info.capture_id);

            if (dumped_resource.type == DumpResourceType::kVertex)
            {
                util::hash::hash_combine_64(hash, vertex_index_buffer.binding);
            }
            else
            {
                util::hash::hash_combine_64(hash, vertex_index_buffer.index_type);
            }
        }
        break;

        case DumpResourceType::kBufferDescriptor:
        case DumpResourceType::kDispatchTraceRaysBuffer:
        case DumpResourceType::kDispatchTraceRaysBufferDescriptor:
        case DumpResourceType::kInlineUniformBufferDescriptor:
        case DumpResourceType::kDispatchTraceRaysInlineUniformBufferDescriptor:
        {
            GFXRECON_ASSERT(region_index == NO_INDEX);

            const DumpedDescriptor& dumped_buffer_desc = static_cast<const DumpedDescriptor&>(dumped_resource);
            const DumpedBuffer*     dumped_buffer      = std::get_if<DumpedBuffer>(&dumped_buffer_desc.dumped_resource);
            GFXRECON_ASSERT(dumped_buffer != nullptr);

            util::hash::hash_combine_64(hash, dumped_buffer->buffer_info.capture_id);
            util::hash::hash_combine_64(hash, dumped_buffer_desc.stages);
            util::hash::hash_combine_64(
                hash, static_cast<std::underlying_type_t<VkDescriptorType>>(dumped_buffer_desc.desc_type));
            util::hash::hash_combine_64(hash, dumped_buffer_desc.desc_tuple.set);
            util::hash::hash_combine_64(hash, dumped_buffer_desc.desc_tuple.binding);
            util::hash::hash_combine_64(hash, dumped_buffer_desc.desc_tuple.array_index);
        }
        break;

        case DumpResourceType::kInitBufferMetaCommand:
        {
            GFXRECON_ASSERT(region_index == NO_INDEX);
            GFXRECON_ASSERT(transfer_params != nullptr);

            const auto* init_buffer =
                static_cast<const TransferParams::InitBufferMetaCommand*>(transfer_params->params.get());

            util::hash::hash_combine_64(hash, init_buffer->dst_buffer);
        }
        break;

        case DumpResourceType::kCopyBuffer:
        {
            GFXRECON_ASSERT(region_index != NO_INDEX);
            GFXRECON_ASSERT(transfer_params != nullptr);

            const auto* copy_buffer = static_cast<const TransferParams::CopyBuffer*>(transfer_params->params.get());

            util::hash::hash_combine_64(hash, copy_buffer->dst_buffer);
            util::hash::hash_combine_64(hash, region_index);
        }
        break;

        case DumpResourceType::kCopyImageToBuffer:
        {
            GFXRECON_ASSERT(region_index != NO_INDEX);
            GFXRECON_ASSERT(transfer_params != nullptr);

            const auto* copy_image_to_buffer =
                static_cast<const TransferParams::CopyImageToBuffer*>(transfer_params->params.get());

            util::hash::hash_combine_64(hash, copy_image_to_buffer->dst_buffer);
            util::hash::hash_combine_64(hash, region_index);
        }
        break;

        case DumpResourceType::kSnapshotBuffer:
        {
            GFXRECON_ASSERT(region_index == NO_INDEX);

            const auto& dumped_snapshot_resource = static_cast<const DumpedSnapshotResource&>(dumped_resource);
            util::hash::hash_combine_64(hash, dumped_snapshot_resource.capture_id);
        }
        break;

        default:
            GFXRECON_LOG_ERROR("%s(): Unexpected resource type", __func__);
    }

    // Common details
    HashDumpedResourceBase(hash, dumped_resource);
    if (options_.dump_resources_before)
    {
        util::hash::hash_combine_64(hash, before_command);
    }

    std::stringstream filename;
    filename << "buffer_" << hash << ".bin";

    std::filesystem::path filedirname(options_.dump_resources_output_dir);
    std::filesystem::path filebasename(filename.str());
    return (filedirname / filebasename).string();
}

bool DefaultVulkanDumpResourcesDelegate::DumpBufferToFile(const VulkanDelegateDumpResourceContext& delegate_context)
{
    DumpedResourceBase* dumped_resource = delegate_context.dumped_resource;
    GFXRECON_ASSERT(dumped_resource != nullptr);

    DumpedBuffer* dumped_buffer;

    switch (dumped_resource->type)
    {
        case DumpResourceType::kVertex:
        case DumpResourceType::kIndex:
        {
            GFXRECON_ASSERT(!delegate_context.before_command);
            DumpedVertexIndexBuffer* dumped_vertex_index_buffer =
                static_cast<DumpedVertexIndexBuffer*>(dumped_resource);
            dumped_buffer = &dumped_vertex_index_buffer->buffer;
        }
        break;

        case DumpResourceType::kBufferDescriptor:
        case DumpResourceType::kDispatchTraceRaysBuffer:
        case DumpResourceType::kDispatchTraceRaysBufferDescriptor:
        case DumpResourceType::kInlineUniformBufferDescriptor:
        case DumpResourceType::kDispatchTraceRaysInlineUniformBufferDescriptor:
        {
            DumpedDescriptor* dumped_buffer_desc = static_cast<DumpedDescriptor*>(delegate_context.dumped_resource);
            GFXRECON_ASSERT(dumped_buffer_desc != nullptr);

            dumped_buffer = !delegate_context.before_command
                                ? std::get_if<DumpedBuffer>(&dumped_buffer_desc->dumped_resource)
                                : std::get_if<DumpedBuffer>(&dumped_buffer_desc->dumped_resource_before);
            GFXRECON_ASSERT(dumped_buffer != nullptr);
        }
        break;

        default:
            GFXRECON_LOG_ERROR("%s(): Unexpected resource type", __func__)
    }

    const VulkanDelegateBufferDumpedData& buffer_data =
        std::get<VulkanDelegateBufferDumpedData>(delegate_context.dumped_data);

    const std::string filename = GenerateBufferFilename(*dumped_resource, delegate_context.before_command);
    return DumpBufferToFile(
        *dumped_buffer,
        filename,
        buffer_data.data,
        delegate_context.compressor,
        DumpedFileInfo{
            delegate_context.command_parameters, dumped_resource, delegate_context.before_command, NO_INDEX });
}

static constexpr util::imagewriter::DataFormats VkFormatToImageWriterDataFormat(VkFormat              format,
                                                                                VkImageAspectFlagBits aspect)
{
    if (aspect == VK_IMAGE_ASPECT_COLOR_BIT)
    {
        if (format == VK_FORMAT_R8G8B8_SRGB || format == VK_FORMAT_R8G8B8_UNORM)
        {
            return util::imagewriter::DataFormats::kFormat_RGB;
        }
        else if (format == VK_FORMAT_R8G8B8A8_SRGB || format == VK_FORMAT_R8G8B8A8_UNORM)
        {
            return util::imagewriter::DataFormats::kFormat_RGBA;
        }
        else if (format == VK_FORMAT_B8G8R8_SRGB || format == VK_FORMAT_B8G8R8_UNORM)
        {
            return util::imagewriter::DataFormats::kFormat_BGR;
        }
        else if (format == VK_FORMAT_B8G8R8A8_SRGB || format == VK_FORMAT_B8G8R8A8_UNORM)
        {
            return util::imagewriter::DataFormats::kFormat_BGRA;
        }
    }
    else if (aspect == VK_IMAGE_ASPECT_DEPTH_BIT)
    {
        if (format == VK_FORMAT_D32_SFLOAT || format == VK_FORMAT_D32_SFLOAT_S8_UINT)
        {
            return util::imagewriter::DataFormats::kFormat_D32_FLOAT;
        }
        else if (format == VK_FORMAT_D24_UNORM_S8_UINT || format == VK_FORMAT_X8_D24_UNORM_PACK32)
        {
            return util::imagewriter::DataFormats::kFormat_D24_UNORM;
        }
        else if (format == VK_FORMAT_D16_UNORM || format == VK_FORMAT_D16_UNORM_S8_UINT)
        {
            return util::imagewriter::DataFormats::kFormat_D16_UNORM;
        }
    }
    else if (aspect == VK_IMAGE_ASPECT_STENCIL_BIT)
    {
        if (format == VK_FORMAT_D32_SFLOAT_S8_UINT || format == VK_FORMAT_D16_UNORM_S8_UINT ||
            format == VK_FORMAT_D24_UNORM_S8_UINT)
        {
            return util::imagewriter::DataFormats::kFormat_S8_UINT;
        }
    }

    GFXRECON_LOG_WARNING("%s(): Unrecognized format - aspect combination (%s - %s)",
                         __func__,
                         util::ToString(format).c_str(),
                         util::ToString(aspect).c_str());
    return util::imagewriter::DataFormats::kFormat_UNSPECIFIED;
}

static const std::unordered_set<VkFormat> FormatsDumpedAsImages = {

    VK_FORMAT_R8G8B8_SRGB, VK_FORMAT_R8G8B8_UNORM,       VK_FORMAT_R8G8B8A8_SRGB,     VK_FORMAT_R8G8B8A8_UNORM,
    VK_FORMAT_B8G8R8_SRGB, VK_FORMAT_B8G8R8_UNORM,       VK_FORMAT_B8G8R8A8_SRGB,     VK_FORMAT_B8G8R8A8_UNORM,
    VK_FORMAT_D32_SFLOAT,  VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_X8_D24_UNORM_PACK32,
    VK_FORMAT_D16_UNORM
};

static constexpr DumpedImageFormat
GetDumpedImageFormat(const DumpedImage& dumped_image, bool dump_images_raw, util::ScreenshotFormat image_file_format)
{
    if (dump_images_raw)
    {
        return KFormatRaw;
    }

    if (!FormatsDumpedAsImages.count(dumped_image.dumped_format))
    {
        return KFormatRaw;
    }

    // Choose the requested preference for image file extension
    switch (image_file_format)
    {
        case util::ScreenshotFormat::kBmp:
            return kFormatBMP;

        case util::ScreenshotFormat::kPng:
            return KFormatPNG;

        default:
            GFXRECON_LOG_ERROR("Unexpected image file format");
    }

    return KFormatRaw;
}

bool DefaultVulkanDumpResourcesDelegate::DumpImageToFile(DumpedResourceBase*                    dumped_resource,
                                                         DumpedImage&                           dumped_image,
                                                         const DumpedImageHostData&             image_dumped_data,
                                                         bool                                   before_command,
                                                         const util::Compressor*                compressor,
                                                         const VulkanDelegateCommandParameters& command_parameters)
{
    const VulkanImageInfo* image_info = dumped_image.image_info;

    // The image is written with the options of the command it is dumped for
    const DumpResourcesCommandOptions& command_options = GetCommandOptions(command_parameters);

    const DumpedImageFormat output_image_format =
        GetDumpedImageFormat(dumped_image, command_options.dump_raw_images, command_options.image_format);

    dumped_image.dumped_raw     = (output_image_format == DumpedImageFormat::KFormatRaw);
    dumped_image.separate_alpha = command_options.dump_separate_alpha;

    const bool has_alpha = vkuFormatHasAlpha(image_info->format);

    GFXRECON_ASSERT(!dumped_image.dumped_subresources.empty());
    GFXRECON_ASSERT(image_dumped_data.size() == dumped_image.dumped_subresources.size());

    GFXRECON_ASSERT(dumped_resource != nullptr);

    // Set only when the image is the destination of a transfer command
    const auto*           transfer_command = std::get_if<const TransferParams*>(&command_parameters);
    const TransferParams* transfer_params  = (transfer_command != nullptr) ? *transfer_command : nullptr;

    for (size_t i = 0; i < dumped_image.dumped_subresources.size(); ++i)
    {
        auto& sub_res = dumped_image.dumped_subresources[i];

        const std::string filename = GenerateImageFilename(*dumped_resource,
                                                           output_image_format,
                                                           sub_res.aspect,
                                                           sub_res.level,
                                                           sub_res.layer,
                                                           sub_res.depth,
                                                           before_command,
                                                           transfer_params);

        sub_res.filename = filename;
        if (output_image_format == KFormatRaw)
        {
            sub_res.size = image_dumped_data[i].size();
        }
        const nlohmann::ordered_json meta = GenerateFileMeta(
            DumpedFileInfo{ command_parameters, dumped_resource, before_command, static_cast<uint32_t>(i) });

        if (output_image_format != KFormatRaw)
        {
            const util::imagewriter::DataFormats image_writer_format =
                VkFormatToImageWriterDataFormat(dumped_image.dumped_format, sub_res.aspect);
            assert(image_writer_format != util::imagewriter::DataFormats::kFormat_UNSPECIFIED);

            const uint32_t texel_size =
                graphics::GetFormatElementSizeWithAspect(dumped_image.dumped_format, sub_res.aspect);
            const uint32_t stride = texel_size * sub_res.scaled_extent.width;

            // Only BMP and PNG reach here; KFormatRaw takes the branch below.
            // separate_alpha picks the two-file encoders and write_alpha keeps
            // the channel in a single file, which is what the four calls this
            // replaced did between them.
            const bool separate_alpha = command_options.dump_separate_alpha && has_alpha;

            util::imagewriter::WriteImage(filename,
                                          output_image_format == kFormatBMP ? util::ScreenshotFormat::kBmp
                                                                            : util::ScreenshotFormat::kPng,
                                          sub_res.scaled_extent.width,
                                          sub_res.scaled_extent.height,
                                          static_cast<const void*>(image_dumped_data[i].data()),
                                          stride,
                                          image_writer_format,
                                          has_alpha,
                                          separate_alpha,
                                          meta);
        }
        else
        {
            if (!command_options.dump_raw_images)
            {
                GFXRECON_LOG_WARNING(
                    "%s format is not handled. Images with that format will be dump as a plain binary file.",
                    util::ToString<VkFormat>(image_info->format).c_str());
            }

            const size_t bytes_written =
                util::bufferwriter::WriteBuffer(filename,
                                                static_cast<const void*>(image_dumped_data[i].data()),
                                                image_dumped_data[i].size(),
                                                compressor,
                                                meta);

            if (!bytes_written)
            {
                GFXRECON_LOG_ERROR("Failed writing file %s", filename.c_str());
                return false;
            }

            if (compressor != nullptr)
            {
                sub_res.compressed_size = bytes_written;
            }
        }
    }

    return true;
}

bool DefaultVulkanDumpResourcesDelegate::DumpImageToFile(const VulkanDelegateDumpResourceContext& delegate_context)
{
    DumpedResourceBase* dumped_resource = delegate_context.dumped_resource;
    GFXRECON_ASSERT(dumped_resource != nullptr);

    DumpedImage* dumped_image;

    switch (dumped_resource->type)
    {
        case DumpResourceType::kRtv:
        case DumpResourceType::kDsv:
        {
            DumpedRenderTarget* dumped_rt = static_cast<DumpedRenderTarget*>(dumped_resource);
            dumped_image = delegate_context.before_command ? &dumped_rt->dumped_image_before : &dumped_rt->dumped_image;
        }
        break;

        case DumpResourceType::kImageDescriptor:
        case DumpResourceType::kDispatchTraceRaysImage:
        case DumpResourceType::kDispatchTraceRaysImageDescriptor:
        {
            DumpedDescriptor* dumped_desc = static_cast<DumpedDescriptor*>(dumped_resource);
            dumped_image                  = delegate_context.before_command
                                                ? std::get_if<DumpedImage>(&dumped_desc->dumped_resource_before)
                                                : std::get_if<DumpedImage>(&dumped_desc->dumped_resource);
            GFXRECON_ASSERT(dumped_image != nullptr);
        }
        break;

        default:
            GFXRECON_LOG_ERROR("%s(): Unexpected resource type", __func__)
    }

    const VulkanDelegateImageDumpedData& image_dumped_data =
        std::get<VulkanDelegateImageDumpedData>(delegate_context.dumped_data);

    return DumpImageToFile(dumped_resource,
                           *dumped_image,
                           image_dumped_data.data,
                           delegate_context.before_command,
                           delegate_context.compressor,
                           delegate_context.command_parameters);
}

bool DefaultVulkanDumpResourcesDelegate::DumpTLASToFile(const DumpedFileInfo&                      as_root,
                                                        DumpedAccelerationStructure&               dumped_as,
                                                        const AccelerationStructureDumpedHostData& dumped_as_data,
                                                        const util::Compressor*                    compressor)
{
    GFXRECON_ASSERT(as_root.resource != nullptr);
    GFXRECON_ASSERT(dumped_as.as_info != nullptr);
    GFXRECON_ASSERT(dumped_as.as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR);

    const auto dump_buffer = [&](AccelerationStructureDumpedBufferType type,
                                 uint32_t                              input,
                                 DumpedBuffer&                         buffer,
                                 const DumpedHostData&                 data) {
        const std::string filename = GenerateASDumpedBufferFilename(
            *as_root.resource, dumped_as.as_info->capture_id, type, as_root.before_command, input);
        DumpBufferToFile(buffer, filename, data, compressor, as_root.WithASFile({ type, NO_INDEX, input }));
    };

    // Dump serialized version
    if (dumped_as.serialized_buffer.size)
    {
        dump_buffer(AccelerationStructureDumpedBufferType::kSerializedTlas,
                    NO_INDEX,
                    dumped_as.serialized_buffer,
                    dumped_as_data.serialized_data);
    }

    // Dump instance buffers
    for (size_t i = 0; i < dumped_as_data.build_data.size(); ++i)
    {
        GFXRECON_ASSERT(std::get_if<AccelerationStructureDumpedHostData::TrianglesBuffers>(
                            &dumped_as_data.build_data[i]) == nullptr);
        GFXRECON_ASSERT(std::get_if<AccelerationStructureDumpedHostData::AABBBuffer>(&dumped_as_data.build_data[i]) ==
                        nullptr);

        const auto* instance_buffer_host_data =
            std::get_if<AccelerationStructureDumpedHostData::InstanceBuffer>(&dumped_as_data.build_data[i]);
        GFXRECON_ASSERT(instance_buffer_host_data != nullptr);

        auto* instance_buffer =
            std::get_if<DumpedAccelerationStructure::DumpedBuildInputInstanceBuffer>(&dumped_as.input_buffers[i]);
        if (instance_buffer->instance_buffer.size)
        {
            dump_buffer(AccelerationStructureDumpedBufferType::kInstance,
                        static_cast<uint32_t>(i),
                        instance_buffer->instance_buffer,
                        instance_buffer_host_data->instance_buffer);
        }
    }

    // Dump referenced BLASes
    for (size_t i = 0; i < dumped_as.BLASes.size(); ++i)
    {
        if (!DumpBLASToFile(as_root,
                            static_cast<uint32_t>(i),
                            dumped_as.BLASes[i],
                            dumped_as_data.blass_dumped_data[i],
                            compressor))
        {
            return false;
        }
    }

    if (!dumped_as.dump_build_input_buffers)
    {
        return true;
    }

    // Dump instance buffers
    for (size_t i = 0; i < dumped_as_data.build_data.size(); ++i)
    {
        GFXRECON_ASSERT(std::get_if<AccelerationStructureDumpedHostData::TrianglesBuffers>(
                            &dumped_as_data.build_data[i]) == nullptr);
        GFXRECON_ASSERT(std::get_if<AccelerationStructureDumpedHostData::AABBBuffer>(&dumped_as_data.build_data[i]) ==
                        nullptr);
    }

    return true;
}

bool DefaultVulkanDumpResourcesDelegate::DumpBLASToFile(const DumpedFileInfo&                      as_root,
                                                        uint32_t                                   blas,
                                                        DumpedAccelerationStructure&               dumped_as,
                                                        const AccelerationStructureDumpedHostData& dumped_as_data,
                                                        const util::Compressor*                    compressor)
{
    GFXRECON_ASSERT(as_root.resource != nullptr);
    GFXRECON_ASSERT(dumped_as.as_info != nullptr);
    GFXRECON_ASSERT(dumped_as.as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR);

    const auto dump_buffer = [&](AccelerationStructureDumpedBufferType type,
                                 uint32_t                              input,
                                 DumpedBuffer&                         buffer,
                                 const DumpedHostData&                 data) {
        const std::string filename = GenerateASDumpedBufferFilename(
            *as_root.resource, dumped_as.as_info->capture_id, type, as_root.before_command, input);
        DumpBufferToFile(buffer, filename, data, compressor, as_root.WithASFile({ type, blas, input }));
    };

    // Dump serialized version
    if (dumped_as.serialized_buffer.size)
    {
        dump_buffer(AccelerationStructureDumpedBufferType::kSerializedBlas,
                    NO_INDEX,
                    dumped_as.serialized_buffer,
                    dumped_as_data.serialized_data);
    }

    if (!dumped_as.dump_build_input_buffers)
    {
        return true;
    }

    // Build input buffers
    for (size_t i = 0; i < dumped_as_data.build_data.size(); ++i)
    {
        GFXRECON_ASSERT(
            std::get_if<AccelerationStructureDumpedHostData::InstanceBuffer>(&dumped_as_data.build_data[i]) == nullptr);
        const auto input = static_cast<uint32_t>(i);

        // Triangles
        if (const auto* triangles_data =
                std::get_if<AccelerationStructureDumpedHostData::TrianglesBuffers>(&dumped_as_data.build_data[i]))
        {
            auto* triangles =
                std::get_if<DumpedAccelerationStructure::DumpedBuildInputTriangleBuffer>(&dumped_as.input_buffers[i]);
            GFXRECON_ASSERT(triangles != nullptr);

            // Vertex buffer
            if (triangles->vertex_buffer.size)
            {
                dump_buffer(AccelerationStructureDumpedBufferType::kVertex,
                            input,
                            triangles->vertex_buffer,
                            triangles_data->vertex_buffer);
            }

            // Index buffer
            if (triangles->index_type != VK_INDEX_TYPE_NONE_KHR && triangles->index_buffer.size)
            {
                dump_buffer(AccelerationStructureDumpedBufferType::kIndex,
                            input,
                            triangles->index_buffer,
                            triangles_data->index_buffer);
            }

            // Transform buffer
            if (triangles->transform_buffer.size)
            {
                dump_buffer(AccelerationStructureDumpedBufferType::kTransform,
                            input,
                            triangles->transform_buffer,
                            triangles_data->transform_buffer);
            }
        }
        // AABBs
        else if (const auto* aabb_data =
                     std::get_if<AccelerationStructureDumpedHostData::AABBBuffer>(&dumped_as_data.build_data[i]))
        {
            auto* aabb =
                std::get_if<DumpedAccelerationStructure::DumpedBuildInputAABBBuffer>(&dumped_as.input_buffers[i]);
            GFXRECON_ASSERT(aabb != nullptr);

            if (aabb->aabb_buffer.size)
            {
                dump_buffer(
                    AccelerationStructureDumpedBufferType::kAABB, input, aabb->aabb_buffer, aabb_data->aabb_buffer);
            }
        }
    }

    return true;
}

bool DefaultVulkanDumpResourcesDelegate::DumpAccelerationStructureToFile(
    const VulkanDelegateDumpResourceContext& delegate_context)
{
    DumpedResourceBase* dumped_resource = delegate_context.dumped_resource;
    GFXRECON_ASSERT(dumped_resource != nullptr);

    DumpedDescriptor* dumped_descriptor = static_cast<DumpedDescriptor*>(dumped_resource);
    GFXRECON_ASSERT(dumped_descriptor != nullptr);
    DumpedAccelerationStructure* dumped_as =
        std::get_if<DumpedAccelerationStructure>(&dumped_descriptor->dumped_resource);

    GFXRECON_ASSERT(dumped_as != nullptr);

    const VulkanDelegateAccelerationStructureDumpedData& dumped_as_host_data =
        std::get<VulkanDelegateAccelerationStructureDumpedData>(delegate_context.dumped_data);

    GFXRECON_ASSERT(dumped_as_host_data.data.build_data.size() == dumped_as->input_buffers.size());
    GFXRECON_ASSERT(dumped_as->as_info != nullptr);
    const DumpedFileInfo as_root{
        delegate_context.command_parameters, dumped_resource, delegate_context.before_command, NO_INDEX
    };
    if (dumped_as->as_info != nullptr && dumped_as->as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR)
    {
        return DumpTLASToFile(as_root, *dumped_as, dumped_as_host_data.data, delegate_context.compressor);
    }
    else if (dumped_as->as_info != nullptr &&
             dumped_as->as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR)
    {
        return DumpBLASToFile(as_root, NO_INDEX, *dumped_as, dumped_as_host_data.data, delegate_context.compressor);
    }

    return true;
}

void DefaultVulkanDumpResourcesDelegate::HashDumpedResourceBase(uint64_t&                 seed,
                                                                const DumpedResourceBase& dumped_resource) const
{
    GFXRECON_ASSERT(dumped_resource.type != DumpResourceType::kNone);
    util::hash::hash_combine_64(seed, static_cast<std::underlying_type_t<DumpResourceType>>(dumped_resource.type));

    GFXRECON_ASSERT(dumped_resource.ppl_stage != DumpResourcesPipelineStage::kNone);
    util::hash::hash_combine_64(
        seed, static_cast<std::underlying_type_t<DumpResourcesPipelineStage>>(dumped_resource.ppl_stage));

    GFXRECON_ASSERT(dumped_resource.bcb_index != UNDEFINED_INDEX);
    util::hash::hash_combine_64(seed, dumped_resource.bcb_index);

    GFXRECON_ASSERT(dumped_resource.cmd_index != UNDEFINED_INDEX);
    util::hash::hash_combine_64(seed, dumped_resource.cmd_index);

    GFXRECON_ASSERT(dumped_resource.qs_index != UNDEFINED_INDEX);
    util::hash::hash_combine_64(seed, dumped_resource.qs_index);

    GFXRECON_ASSERT(dumped_resource.submit_info_index != UNDEFINED_INDEX);
    util::hash::hash_combine_64(seed, dumped_resource.submit_info_index);

    GFXRECON_ASSERT(dumped_resource.submit_info_cmd_buf_index != UNDEFINED_INDEX);
    util::hash::hash_combine_64(seed, dumped_resource.submit_info_cmd_buf_index);

    if (dumped_resource.render_pass != UNDEFINED_INDEX && dumped_resource.subpass != UNDEFINED_INDEX)
    {
        util::hash::hash_combine_64(seed, dumped_resource.render_pass);
        util::hash::hash_combine_64(seed, dumped_resource.subpass);
    }

    if (dumped_resource.execute_cmds_index != UNDEFINED_INDEX &&
        dumped_resource.execute_cmds_cmd_buf_index != UNDEFINED_INDEX)
    {
        util::hash::hash_combine_64(seed, dumped_resource.execute_cmds_index);
        util::hash::hash_combine_64(seed, dumped_resource.execute_cmds_cmd_buf_index);
    }
}

std::string DefaultVulkanDumpResourcesDelegate::GenerateImageFilename(const DumpedResourceBase& dumped_resource,
                                                                      DumpedImageFormat         output_image_format,
                                                                      VkImageAspectFlagBits     aspect,
                                                                      uint32_t                  mip_level,
                                                                      uint32_t                  layer,
                                                                      uint32_t                  depth,
                                                                      bool                      before_command,
                                                                      const TransferParams*     transfer_params) const
{
    uint64_t hash = 0;

    // Resource type details
    switch (dumped_resource.type)
    {
        case DumpResourceType::kRtv:
        case DumpResourceType::kDsv:
        {
            const DumpedRenderTarget& rt_resource_info = static_cast<const DumpedRenderTarget&>(dumped_resource);
            const VulkanImageInfo*    image_info       = rt_resource_info.dumped_image.image_info;

            util::hash::hash_combine_64(hash, image_info->capture_id);
            util::hash::hash_combine_64(hash, rt_resource_info.location);
        }
        break;

        case DumpResourceType::kImageDescriptor:
        case DumpResourceType::kDispatchTraceRaysImage:
        case DumpResourceType::kDispatchTraceRaysImageDescriptor:
        {
            const DumpedDescriptor& dumped_image_desc = static_cast<const DumpedDescriptor&>(dumped_resource);
            const DumpedImage*      dumped_image      = std::get_if<DumpedImage>(&dumped_image_desc.dumped_resource);
            GFXRECON_ASSERT(dumped_image != nullptr);
            const VulkanImageInfo* image_info = dumped_image->image_info;
            GFXRECON_ASSERT(image_info != nullptr);

            util::hash::hash_combine_64(hash, image_info->capture_id);
            util::hash::hash_combine_64(hash, dumped_image_desc.stages);
            util::hash::hash_combine_64(
                hash, static_cast<std::underlying_type_t<VkDescriptorType>>(dumped_image_desc.desc_type));
            util::hash::hash_combine_64(hash, dumped_image_desc.desc_tuple.set);
            util::hash::hash_combine_64(hash, dumped_image_desc.desc_tuple.binding);
            util::hash::hash_combine_64(hash, dumped_image_desc.desc_tuple.array_index);
        }
        break;

        case DumpResourceType::kInitImageMetaCommand:
        {
            GFXRECON_ASSERT(transfer_params != nullptr);
            const auto* init_image =
                static_cast<const TransferParams::InitImageMetaCommand*>(transfer_params->params.get());

            util::hash::hash_combine_64(hash, init_image->dst_image.image_info.capture_id);
        }
        break;

        case DumpResourceType::kCopyBufferToImage:
        {
            GFXRECON_ASSERT(transfer_params != nullptr);
            const auto* copy_buffer_to_image =
                static_cast<const TransferParams::CopyBufferToImage*>(transfer_params->params.get());

            util::hash::hash_combine_64(hash, copy_buffer_to_image->dst_image.image_info.capture_id);
        }
        break;

        case DumpResourceType::kCopyImage:
        {
            GFXRECON_ASSERT(transfer_params != nullptr);
            const auto* copy_image = static_cast<const TransferParams::CopyImage*>(transfer_params->params.get());

            util::hash::hash_combine_64(hash, copy_image->dst_image.image_info.capture_id);
        }
        break;

        case DumpResourceType::kBlitImage:
        {
            GFXRECON_ASSERT(transfer_params != nullptr);
            const auto* blit_image = static_cast<const TransferParams::BlitImage*>(transfer_params->params.get());

            util::hash::hash_combine_64(hash, blit_image->dst_image.image_info.capture_id);
        }
        break;

        case DumpResourceType::kSnapshotImage:
        {
            const auto& dumped_snapshot_resource = static_cast<const DumpedSnapshotResource&>(dumped_resource);
            util::hash::hash_combine_64(hash, dumped_snapshot_resource.capture_id);
        }
        break;

        default:
            GFXRECON_LOG_ERROR("%s(): Unexpected resource type", __func__)
    }

    // Image specific details
    util::hash::hash_combine_64(hash, static_cast<uint32_t>(aspect));
    util::hash::hash_combine_64(hash, mip_level);
    util::hash::hash_combine_64(hash, layer);
    util::hash::hash_combine_64(hash, depth);

    // Common details
    HashDumpedResourceBase(hash, dumped_resource);
    if (options_.dump_resources_before)
    {
        util::hash::hash_combine_64(hash, before_command);
    }

    std::stringstream filename;
    filename << "image_" << hash << ImageFileExtension(output_image_format);

    std::filesystem::path filedirname(options_.dump_resources_output_dir);
    std::filesystem::path filebasename(filename.str());
    return (filedirname / filebasename).string();
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonDrawCallInfo(
    const VulkanDelegateDumpDrawCallContext& draw_call_info)
{
    const DrawCallsDumpingContext::DrawCallParams* dc_params =
        std::get<const DrawCallsDumpingContext::DrawCallParams*>(draw_call_info.command_parameters);
    GFXRECON_ASSERT(dc_params != nullptr);

    const DumpedResourcesInfo& dumped_resources = dc_params->dumped_resources;

    nlohmann::ordered_json draw_call_entry;
    GenerateDrawCallEntry(*dc_params, draw_call_entry);

    const uint32_t draw_call_json_entry = dump_json_.FetchAndAddDrawCallsEntryIndex();

    if (options_.dump_resources_json_per_command)
    {
        std::stringstream filename;
        filename << "DrawCall_" << dumped_resources.cmd_index << CommandLocationFileNameSuffix(dumped_resources);
        nlohmann::ordered_json meta = ProducerMeta();
        if (!meta.is_null())
        {
            GenerateDrawCallHeader(*dc_params, meta["drawCallCommands"]);
        }
        dump_json_.Open(filename.str(), options_.dump_resources_output_dir, meta);
        dump_json_.BlockStart();
        dump_json_.GetCurrentSubEntry() = std::move(draw_call_entry);
        dump_json_.BlockEnd();
        dump_json_.Close();
    }
    else
    {
        dump_json_.GetCurrentSubEntry()["drawCallCommands"][draw_call_json_entry] = std::move(draw_call_entry);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateDrawCallHeader(
    const DrawCallsDumpingContext::DrawCallParams& dc_params, nlohmann::ordered_json& draw_call_entry)
{
    const DumpedResourcesInfo& dumped_resources = dc_params.dumped_resources;

    if (options_.using_dump_resources_target)
    {
        draw_call_entry["queueSubmitCallIndex"]   = options_.dump_resources_target.submit_index;
        draw_call_entry["commandBufferCallIndex"] = options_.dump_resources_target.command_index;
        draw_call_entry["drawCallIndex"]          = options_.dump_resources_target.draw_call_index;
    }

    draw_call_entry["drawIndex"] = dumped_resources.cmd_index;
    WriteCommandLocation(draw_call_entry, dumped_resources);
    InsertCommandOptions(draw_call_entry, dc_params.options);

    draw_call_entry["parameters"]["drawCallType"] = DrawCallsDumpingContext::DrawCallTypeToStr(dc_params.type);
}

void DefaultVulkanDumpResourcesDelegate::GenerateDrawCallArguments(
    const DrawCallsDumpingContext::DrawCallParams& dc_params, nlohmann::ordered_json& dc_params_json_entry)
{
    switch (dc_params.type)
    {
        case DrawCallsDumpingContext::DrawCallType::kDraw:
        {
            const VkDrawIndirectCommand& draw_call_parameters = dc_params.dc_params_union.draw;

            dc_params_json_entry["vertexCount"]   = draw_call_parameters.vertexCount;
            dc_params_json_entry["instanceCount"] = draw_call_parameters.instanceCount;
            dc_params_json_entry["firstVertex"]   = draw_call_parameters.firstVertex;
            dc_params_json_entry["firstInstance"] = draw_call_parameters.firstInstance;
        }
        break;

        case DrawCallsDumpingContext::DrawCallType::kDrawIndexed:
        {
            const VkDrawIndexedIndirectCommand& draw_call_parameters = dc_params.dc_params_union.draw_indexed;

            dc_params_json_entry["indexCount"]    = draw_call_parameters.indexCount;
            dc_params_json_entry["instanceCount"] = draw_call_parameters.instanceCount;
            dc_params_json_entry["firstIndex"]    = draw_call_parameters.firstIndex;
            dc_params_json_entry["vertexOffset"]  = draw_call_parameters.vertexOffset;
            dc_params_json_entry["firstInstance"] = draw_call_parameters.firstInstance;
        }
        break;

        case DrawCallsDumpingContext::DrawCallType::kDrawIndirect:
        {
            const auto& draw_call_parameters = dc_params.dc_params_union.draw_indirect;

            assert((draw_call_parameters.draw_count && draw_call_parameters.draw_params != nullptr) ||
                   !draw_call_parameters.draw_count);

            dc_params_json_entry["drawCount"] = draw_call_parameters.draw_count;
            auto& indirect_param_entries      = dc_params_json_entry["indirectParams"];
            for (uint32_t di = 0; di < draw_call_parameters.draw_count; ++di)
            {
                indirect_param_entries[di]["vertexCount"]   = draw_call_parameters.draw_params[di].vertexCount;
                indirect_param_entries[di]["instanceCount"] = draw_call_parameters.draw_params[di].instanceCount;
                indirect_param_entries[di]["firstVertex"]   = draw_call_parameters.draw_params[di].firstVertex;
                indirect_param_entries[di]["firstInstance"] = draw_call_parameters.draw_params[di].firstInstance;
            }
        }
        break;

        case DrawCallsDumpingContext::DrawCallType::kDrawIndexedIndirect:
        {
            const auto& draw_call_parameters = dc_params.dc_params_union.draw_indirect;

            assert((draw_call_parameters.draw_count && draw_call_parameters.draw_indexed_params != nullptr) ||
                   !draw_call_parameters.draw_count);

            dc_params_json_entry["drawCount"] = draw_call_parameters.draw_count;
            auto& indirect_param_entries      = dc_params_json_entry["indirectParams"];
            for (uint32_t di = 0; di < draw_call_parameters.draw_count; ++di)
            {
                indirect_param_entries[di]["indexCount"] = draw_call_parameters.draw_indexed_params[di].indexCount;
                indirect_param_entries[di]["instanceCount"] =
                    draw_call_parameters.draw_indexed_params[di].instanceCount;
                indirect_param_entries[di]["firstIndex"]   = draw_call_parameters.draw_indexed_params[di].firstIndex;
                indirect_param_entries[di]["vertexOffset"] = draw_call_parameters.draw_indexed_params[di].vertexOffset;
                indirect_param_entries[di]["firstInstance"] =
                    draw_call_parameters.draw_indexed_params[di].firstInstance;
            }
        }
        break;

        case DrawCallsDumpingContext::DrawCallType::kDrawIndirectCount:
        case DrawCallsDumpingContext::DrawCallType::kDrawIndirectCountKHR:
        case DrawCallsDumpingContext::DrawCallType::kDrawIndirectCountAMD:
        {
            const auto& draw_call_parameters = dc_params.dc_params_union.draw_indirect_count;

            dc_params_json_entry["maxDrawCount"]    = draw_call_parameters.max_draw_count;
            dc_params_json_entry["actualDrawCount"] = draw_call_parameters.actual_draw_count;

            auto& indirect_param_entries = dc_params_json_entry["indirectParams"];
            for (uint32_t di = 0; di < draw_call_parameters.actual_draw_count; ++di)
            {
                indirect_param_entries[di]["vertexCount"]   = draw_call_parameters.draw_params[di].vertexCount;
                indirect_param_entries[di]["instanceCount"] = draw_call_parameters.draw_params[di].instanceCount;
                indirect_param_entries[di]["firstVertex"]   = draw_call_parameters.draw_params[di].firstVertex;
                indirect_param_entries[di]["firstInstance"] = draw_call_parameters.draw_params[di].firstInstance;
            }
        }
        break;

        case DrawCallsDumpingContext::DrawCallType::kDrawIndirectByteCountEXT:
        {
            const auto& draw_call_parameters = dc_params.dc_params_union.draw_indirect_byte_count;

            dc_params_json_entry["instanceCount"] = draw_call_parameters.instance_count;
            dc_params_json_entry["firstInstance"] = draw_call_parameters.first_instance;
            dc_params_json_entry["counterOffset"] = draw_call_parameters.counter_offset;
            dc_params_json_entry["vertexStride"]  = draw_call_parameters.vertex_stride;

            // The value of the counter buffer when the draw call was executed and the vertex count derived from it
            dc_params_json_entry["byteCount"]   = draw_call_parameters.byte_count;
            dc_params_json_entry["vertexCount"] = draw_call_parameters.vertex_count;
        }
        break;

        case DrawCallsDumpingContext::DrawCallType::kDrawIndexedIndirectCount:
        case DrawCallsDumpingContext::DrawCallType::kDrawIndexedIndirectCountKHR:
        case DrawCallsDumpingContext::DrawCallType::kDrawIndexedIndirectCountAMD:
        {
            const auto& draw_call_parameters = dc_params.dc_params_union.draw_indirect_count;

            dc_params_json_entry["maxDrawCount"]    = draw_call_parameters.max_draw_count;
            dc_params_json_entry["actualDrawCount"] = draw_call_parameters.actual_draw_count;

            auto& indirect_param_entries = dc_params_json_entry["indirectParams"];
            for (uint32_t di = 0; di < draw_call_parameters.actual_draw_count; ++di)
            {
                indirect_param_entries[di]["indexCount"] = draw_call_parameters.draw_indexed_params[di].indexCount;
                indirect_param_entries[di]["instanceCount"] =
                    draw_call_parameters.draw_indexed_params[di].instanceCount;
                indirect_param_entries[di]["firstIndex"]   = draw_call_parameters.draw_indexed_params[di].firstIndex;
                indirect_param_entries[di]["vertexOffset"] = draw_call_parameters.draw_indexed_params[di].vertexOffset;
                indirect_param_entries[di]["firstInstance"] =
                    draw_call_parameters.draw_indexed_params[di].firstInstance;
            }
        }
        break;

        default:
            assert(0);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateDrawCallEntry(const DrawCallsDumpingContext::DrawCallParams& dc_params,
                                                               nlohmann::ordered_json& draw_call_entry)
{
    const DumpedResourcesInfo& dumped_resources = dc_params.dumped_resources;

    GenerateDrawCallHeader(dc_params, draw_call_entry);
    GenerateDrawCallArguments(dc_params, draw_call_entry["parameters"]);

    size_t rt_json_entries = 0;
    for (const auto& rt : dumped_resources.dumped_render_targets)
    {
        const bool is_depth_attachment = rt.location == DEPTH_ATTACHMENT;
        auto&      rt_entries =
            !is_depth_attachment ? draw_call_entry["colorAttachments"] : draw_call_entry["depthAttachment"];
        auto& rt_entry = !is_depth_attachment ? rt_entries[rt_json_entries++] : rt_entries;

        GenerateRenderTargetJson(rt, rt.dumped_image, rt_entry);

        if (rt.dumped_image.can_dump == ImageDumpResult::kCanDump)
        {
            const VkFormat format = rt.dumped_image.image_info->format;
            for (size_t sr = 0; sr < rt.dumped_image.dumped_subresources.size(); ++sr)
            {
                auto& subresource_json_entry = rt_entry["subresources"][sr];
                InsertImageSubresourceFile(subresource_json_entry, rt.dumped_image, static_cast<uint32_t>(sr), false);

                if (options_.dump_resources_before && (sr < rt.dumped_image_before.dumped_subresources.size()))
                {
                    dump_json_.InsertBeforeImageSubresourceInfo(subresource_json_entry,
                                                                rt.dumped_image_before.dumped_subresources[sr],
                                                                format,
                                                                rt.dumped_image_before.separate_alpha,
                                                                rt.dumped_image.dumped_raw);
                }
            }
        }
    }

    if (dc_params.options.dump_vertex_index_buffer)
    {
        GenerateVertexInputLayoutJson(dc_params, draw_call_entry);

        size_t vertex_buffer_entries = 0;
        for (const auto& vib : dumped_resources.dumped_vertex_index_buffers)
        {
            auto& vertex_input_state = draw_call_entry["vertexInputState"];
            GenerateVertexIndexBufferJson(vib,
                                          vib.index_type != VK_INDEX_TYPE_NONE_KHR
                                              ? vertex_input_state["indexBuffer"]
                                              : vertex_input_state["vertexBuffers"][vertex_buffer_entries++]);
        }
    }

    if (dc_params.options.dump_all_descriptors)
    {
        GenerateDescriptorsJsonInfo(draw_call_entry, dumped_resources);
    }
}

void DefaultVulkanDumpResourcesDelegate::InsertDrawCallFile(const DrawCallsDumpingContext::DrawCallParams& dc_params,
                                                            nlohmann::ordered_json&                        entry,
                                                            const DumpedFileInfo&                          file_info)
{
    switch (file_info.resource->type)
    {
        case DumpResourceType::kRtv:
        case DumpResourceType::kDsv:
        {
            const auto&        rt    = static_cast<const DumpedRenderTarget&>(*file_info.resource);
            const DumpedImage& image = file_info.before_command ? rt.dumped_image_before : rt.dumped_image;
            auto& rt_entry = rt.location == DEPTH_ATTACHMENT ? entry["depthAttachment"] : entry["colorAttachments"][0];
            GenerateRenderTargetJson(rt, image, rt_entry);
            InsertImageSubresourceFile(rt_entry["subresources"][0], image, file_info.index, file_info.before_command);
        }
        break;

        case DumpResourceType::kVertex:
        case DumpResourceType::kIndex:
        {
            const auto& vib = static_cast<const DumpedVertexIndexBuffer&>(*file_info.resource);
            GenerateVertexInputLayoutJson(dc_params, entry);
            auto& vertex_input_state = entry["vertexInputState"];
            GenerateVertexIndexBufferJson(vib,
                                          vib.index_type != VK_INDEX_TYPE_NONE_KHR
                                              ? vertex_input_state["indexBuffer"]
                                              : vertex_input_state["vertexBuffers"][0]);
        }
        break;

        case DumpResourceType::kImageDescriptor:
        case DumpResourceType::kBufferDescriptor:
        case DumpResourceType::kInlineUniformBufferDescriptor:
        case DumpResourceType::kAccelerationStructure:
            InsertDescriptorFile(entry, file_info);
            break;

        default:
            GFXRECON_LOG_ERROR(
                "%s(): Unexpected resource type (%d)", __func__, static_cast<int>(file_info.resource->type));
            GFXRECON_ASSERT(0);
    }
}

static void InsertDumpFailure(nlohmann::ordered_json& entry, ImageDumpResult can_dump)
{
    if (can_dump == ImageDumpResult::kCanNotResolve)
    {
        entry["dumpFailure"] = "CouldNotResolve";
    }
    else if (can_dump == ImageDumpResult::kFormatNotSupported)
    {
        entry["dumpFailure"] = "FormatNotSupported";
    }
    else if (can_dump == ImageDumpResult::kNoGraphicsQueue)
    {
        entry["dumpFailure"] = "NoGraphicsQueue";
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateRenderTargetJson(const DumpedRenderTarget& rt,
                                                                  const DumpedImage&        image,
                                                                  nlohmann::ordered_json&   rt_entry)
{
    GFXRECON_ASSERT(image.image_info != nullptr);
    dump_json_.InsertImageInfo(rt_entry, *image.image_info);

    if (rt.location != DEPTH_ATTACHMENT)
    {
        rt_entry["location"] = rt.location;
    }

    if (image.scaling_failed)
    {
        rt_entry["scaleFailed"] = true;
    }

    InsertDumpFailure(rt_entry, image.can_dump);
}

void DefaultVulkanDumpResourcesDelegate::InsertImageSubresourceFile(nlohmann::ordered_json& subresource_entry,
                                                                    const DumpedImage&      image,
                                                                    uint32_t                subresource,
                                                                    bool                    before_command)
{
    GFXRECON_ASSERT(subresource < image.dumped_subresources.size());
    const DumpedImage::DumpedImageSubresource& dumped_subresource = image.dumped_subresources[subresource];
    const VkFormat                             format             = image.image_info->format;

    if (before_command)
    {
        dump_json_.InsertImageSubresource(subresource_entry, dumped_subresource);
        dump_json_.InsertBeforeImageSubresourceInfo(
            subresource_entry, dumped_subresource, format, image.separate_alpha, image.dumped_raw);
    }
    else
    {
        dump_json_.InsertImageSubresourceInfo(
            subresource_entry, dumped_subresource, format, image.separate_alpha, image.dumped_raw);
    }
}

void DefaultVulkanDumpResourcesDelegate::InsertBufferFile(nlohmann::ordered_json& entry,
                                                          const DumpedBuffer&     buffer,
                                                          bool                    before_command)
{
    if (before_command)
    {
        dump_json_.InsertBufferRange(entry, buffer);
        dump_json_.InsertBeforeBufferInfo(entry, buffer);
    }
    else
    {
        dump_json_.InsertBufferInfo(entry, buffer);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateVertexInputLayoutJson(
    const DrawCallsDumpingContext::DrawCallParams& dc_params, nlohmann::ordered_json& draw_call_entry)
{
    if (!dc_params.vertex_input_state.vertex_input_binding_map.empty())
    {
        auto&    bindings_json_entry = draw_call_entry["vertexInputState"]["bindings"];
        uint32_t i                   = 0;
        for (const auto& [binding_index, vb_binding] : dc_params.vertex_input_state.vertex_input_binding_map)
        {
            bindings_json_entry[i]["binding"]   = binding_index;
            bindings_json_entry[i]["stride"]    = vb_binding.stride;
            bindings_json_entry[i]["inputRate"] = util::ToString<VkVertexInputRate>(vb_binding.inputRate);

            if (!dc_params.options.dump_unused_vertex_bindings &&
                !dc_params.vertex_input_state.IsVertexBindingReferenced(binding_index))
            {
                bindings_json_entry[i]["unused"] = true;
            }

            ++i;
        }
    }

    if (!dc_params.vertex_input_state.vertex_input_attribute_map.empty())
    {
        auto&    attributes_json_entry = draw_call_entry["vertexInputState"]["attributes"];
        uint32_t i                     = 0;
        for (const auto& vb_attribute : dc_params.vertex_input_state.vertex_input_attribute_map)
        {
            attributes_json_entry[i]["location"] = vb_attribute.first;
            attributes_json_entry[i]["binding"]  = vb_attribute.second.binding;
            attributes_json_entry[i]["format"]   = vb_attribute.second.format;
            attributes_json_entry[i]["offset"]   = vb_attribute.second.offset;
            ++i;
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateVertexIndexBufferJson(const DumpedVertexIndexBuffer& vib,
                                                                       nlohmann::ordered_json&        vib_entry)
{
    if (vib.index_type != VK_INDEX_TYPE_NONE_KHR)
    {
        vib_entry["indexType"] = util::ToString<VkIndexType>(vib.index_type);
    }
    else
    {
        vib_entry["vertexBufferBinding"] = vib.binding;
    }

    dump_json_.InsertBufferInfo(vib_entry, vib.buffer);
}

static void GenerateBLASHeaderJson(nlohmann::ordered_json& blas_entry, const DumpedAccelerationStructure& dumped_blas)
{
    blas_entry["BlasId"]               = dumped_blas.as_info->capture_id;
    blas_entry["CaptureDeviceAddress"] = dumped_blas.as_info->capture_address;
    blas_entry["ReplayDeviceAddress"]  = dumped_blas.as_info->replay_address;
}

static const char* BLASInputsKey(const DumpedAccelerationStructure& dumped_blas)
{
    GFXRECON_ASSERT(!dumped_blas.input_buffers.empty());
    return std::get_if<DumpedAccelerationStructure::DumpedBuildInputTriangleBuffer>(&dumped_blas.input_buffers[0])
               ? "Triangles"
               : "AABBs";
}

void DefaultVulkanDumpResourcesDelegate::GenerateBLASJsonInfo(nlohmann::ordered_json&            blas_json_entry,
                                                              const DumpedAccelerationStructure& dumped_as)
{
    GFXRECON_ASSERT(dumped_as.as_info != nullptr);
    GFXRECON_ASSERT(dumped_as.as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR);

    GenerateBLASHeaderJson(blas_json_entry, dumped_as);

    // BLAS serialized data
    if (dumped_as.serialized_buffer.size)
    {
        auto& serialized_entry = blas_json_entry["SerializedData"];
        dump_json_.InsertBufferInfo(serialized_entry, dumped_as.serialized_buffer);
    }

    if (dumped_as.input_buffers.empty())
    {
        return;
    }

    auto& inputs_array_entries = blas_json_entry["BuildInputs"][BLASInputsKey(dumped_as)];
    for (uint32_t blas_input = 0; blas_input < dumped_as.input_buffers.size(); ++blas_input)
    {
        if (const auto* triangles = std::get_if<DumpedAccelerationStructure::DumpedBuildInputTriangleBuffer>(
                &dumped_as.input_buffers[blas_input]))
        {
            auto& input_entry = inputs_array_entries[blas_input];
            InsertBLASInputFile(input_entry, dumped_as, blas_input, AccelerationStructureDumpedBufferType::kVertex);

            if (triangles->index_type != VK_INDEX_TYPE_NONE_KHR)
            {
                InsertBLASInputFile(input_entry, dumped_as, blas_input, AccelerationStructureDumpedBufferType::kIndex);
            }

            if (triangles->transform_buffer.size)
            {
                InsertBLASInputFile(
                    input_entry, dumped_as, blas_input, AccelerationStructureDumpedBufferType::kTransform);
            }
        }
        else if (std::get_if<DumpedAccelerationStructure::DumpedBuildInputAABBBuffer>(
                     &dumped_as.input_buffers[blas_input]) != nullptr)
        {
            InsertBLASInputFile(
                inputs_array_entries[blas_input], dumped_as, blas_input, AccelerationStructureDumpedBufferType::kAABB);
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::InsertBLASInputFile(nlohmann::ordered_json&               input_entry,
                                                             const DumpedAccelerationStructure&    dumped_blas,
                                                             uint32_t                              input,
                                                             AccelerationStructureDumpedBufferType type)
{
    GFXRECON_ASSERT(input < dumped_blas.input_buffers.size());
    const auto& input_buffer = dumped_blas.input_buffers[input];

    if (const auto* triangles = std::get_if<DumpedAccelerationStructure::DumpedBuildInputTriangleBuffer>(&input_buffer))
    {
        dump_json_.InsertASBuildRangeInfo(input_entry, triangles->range);

        switch (type)
        {
            case AccelerationStructureDumpedBufferType::kVertex:
            {
                auto& vertex_buffer_entry        = input_entry["VertexBuffer"];
                vertex_buffer_entry["Format"]    = util::ToString(triangles->vertex_format);
                vertex_buffer_entry["MaxVertex"] = triangles->max_vertex;
                vertex_buffer_entry["Stride"]    = triangles->vertex_buffer_stride;
                dump_json_.InsertBufferInfo(vertex_buffer_entry, triangles->vertex_buffer);
            }
            break;

            case AccelerationStructureDumpedBufferType::kIndex:
            {
                auto& index_buffer_entry        = input_entry["IndexBuffer"];
                index_buffer_entry["IndexType"] = util::ToString(triangles->index_type);
                dump_json_.InsertBufferInfo(index_buffer_entry, triangles->index_buffer);
            }
            break;

            case AccelerationStructureDumpedBufferType::kTransform:
                dump_json_.InsertBufferInfo(input_entry["TransformBuffer"], triangles->transform_buffer);
                break;

            default:
                GFXRECON_LOG_ERROR("%s(): Unexpected triangles buffer type (%d)", __func__, static_cast<int>(type));
                GFXRECON_ASSERT(0);
        }
    }
    else if (const auto* aabbs = std::get_if<DumpedAccelerationStructure::DumpedBuildInputAABBBuffer>(&input_buffer))
    {
        GFXRECON_ASSERT(type == AccelerationStructureDumpedBufferType::kAABB);
        dump_json_.InsertASBuildRangeInfo(input_entry, aabbs->range);
        dump_json_.InsertBufferInfo(input_entry["AABBBuffer"], aabbs->aabb_buffer);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateTLASJsonInfo(nlohmann::ordered_json&            tlas_json_entry,
                                                              const DumpedAccelerationStructure& dumped_as)
{
    GFXRECON_ASSERT(dumped_as.as_info != nullptr);
    GFXRECON_ASSERT(dumped_as.as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR);

    if (!dumped_as.input_buffers.empty() && dumped_as.dump_build_input_buffers)
    {
        auto& instances_entries = tlas_json_entry["InstanceBuffers"];
        for (uint32_t inst_idx = 0; inst_idx < dumped_as.input_buffers.size(); ++inst_idx)
        {
            InsertTLASInstanceFile(instances_entries[inst_idx], dumped_as, inst_idx);
        }
    }

    // TLAS serialized data
    if (dumped_as.serialized_buffer.size)
    {
        auto& serialized_entry = tlas_json_entry["SerializedData"];
        dump_json_.InsertBufferInfo(serialized_entry, dumped_as.serialized_buffer);
    }

    // Iterate BLASes
    if (!dumped_as.BLASes.empty())
    {
        auto& blas_entries = tlas_json_entry["BLASes"];
        for (size_t blas = 0; blas < dumped_as.BLASes.size(); ++blas)
        {
            auto& blas_entry = blas_entries[blas];
            GenerateBLASJsonInfo(blas_entry, dumped_as.BLASes[blas]);
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::InsertTLASInstanceFile(nlohmann::ordered_json&            instance_entry,
                                                                const DumpedAccelerationStructure& dumped_tlas,
                                                                uint32_t                           input)
{
    GFXRECON_ASSERT(input < dumped_tlas.input_buffers.size());
    GFXRECON_ASSERT(std::get_if<DumpedAccelerationStructure::DumpedBuildInputTriangleBuffer>(
                        &dumped_tlas.input_buffers[input]) == nullptr);
    GFXRECON_ASSERT(std::get_if<DumpedAccelerationStructure::DumpedBuildInputAABBBuffer>(
                        &dumped_tlas.input_buffers[input]) == nullptr);
    const auto* instance_buffer =
        std::get_if<DumpedAccelerationStructure::DumpedBuildInputInstanceBuffer>(&dumped_tlas.input_buffers[input]);
    GFXRECON_ASSERT(instance_buffer != nullptr);

    instance_entry["Stride"] = dumped_tlas.instance_buffer_stride;
    dump_json_.InsertBufferInfo(instance_entry, instance_buffer->instance_buffer);
}

void DefaultVulkanDumpResourcesDelegate::InsertAccelerationStructureFile(nlohmann::ordered_json&            as_entry,
                                                                         const DumpedAccelerationStructure& dumped_as,
                                                                         const AccelerationStructureFile&   file)
{
    const DumpedAccelerationStructure* target       = &dumped_as;
    nlohmann::ordered_json*            target_entry = &as_entry;
    if (file.blas != NO_INDEX)
    {
        GFXRECON_ASSERT(file.blas < dumped_as.BLASes.size());
        target       = &dumped_as.BLASes[file.blas];
        target_entry = &as_entry["BLASes"][0];
    }

    GFXRECON_ASSERT(target->as_info != nullptr);
    if (target->as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR)
    {
        GenerateBLASHeaderJson(*target_entry, *target);
    }

    switch (file.type)
    {
        case AccelerationStructureDumpedBufferType::kSerializedTlas:
        case AccelerationStructureDumpedBufferType::kSerializedBlas:
            dump_json_.InsertBufferInfo((*target_entry)["SerializedData"], target->serialized_buffer);
            break;

        case AccelerationStructureDumpedBufferType::kInstance:
            InsertTLASInstanceFile((*target_entry)["InstanceBuffers"][0], *target, file.input);
            break;

        case AccelerationStructureDumpedBufferType::kVertex:
        case AccelerationStructureDumpedBufferType::kIndex:
        case AccelerationStructureDumpedBufferType::kTransform:
        case AccelerationStructureDumpedBufferType::kAABB:
            InsertBLASInputFile(
                (*target_entry)["BuildInputs"][BLASInputsKey(*target)][0], *target, file.input, file.type);
            break;
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateDescriptorsJsonInfo(nlohmann::ordered_json&    dispatch_json_entry,
                                                                     const DumpedResourcesInfo& dumped_resources)
{
    std::unordered_map<std::string, uint32_t> per_stage_json_entry_indices;
    for (const auto& desc : dumped_resources.dumped_descriptors)
    {
        const VkShaderStageFlags stages = desc.stages;
        std::vector<std::string> shader_stages_names;
        ShaderStageFlagsToStageNames(stages, shader_stages_names);

        if (const DumpedImage* dumped_image = std::get_if<DumpedImage>(&desc.dumped_resource))
        {
            const VulkanImageInfo* img_info = dumped_image->image_info;
            GFXRECON_ASSERT(img_info != nullptr);

            const DumpedImage* dumped_image_before =
                options_.dump_resources_before ? std::get_if<DumpedImage>(&desc.dumped_resource_before) : nullptr;

            for (const std::string& stage_name : shader_stages_names)
            {
                uint32_t& stage_entry_index = per_stage_json_entry_indices[stage_name];
                auto&     entry             = dispatch_json_entry["descriptors"][stage_name][stage_entry_index++];
                GenerateDescriptorJson(desc, entry);
                GenerateDescriptorImageJson(*dumped_image, entry);

                if (dumped_image->can_dump == ImageDumpResult::kCanDump)
                {
                    for (uint32_t sr = 0; sr < dumped_image->dumped_subresources.size(); ++sr)
                    {
                        auto& subresource_json_entry = entry["subresources"];
                        InsertImageSubresourceFile(subresource_json_entry[sr], *dumped_image, sr, false);

                        if (dumped_image_before != nullptr && (sr < dumped_image_before->dumped_subresources.size()))
                        {
                            const DumpedImage::DumpedImageSubresource& dumped_image_before_sub_resource =
                                dumped_image_before->dumped_subresources[sr];

                            dump_json_.InsertBeforeImageSubresourceInfo(subresource_json_entry[sr],
                                                                        dumped_image_before_sub_resource,
                                                                        img_info->format,
                                                                        dumped_image_before->separate_alpha,
                                                                        dumped_image_before->dumped_raw);
                        }
                    }
                }
            }
        }
        else if (const DumpedBuffer* dumped_buffer = std::get_if<DumpedBuffer>(&desc.dumped_resource))
        {
            for (const std::string& stage_name : shader_stages_names)
            {
                uint32_t& stage_entry_index = per_stage_json_entry_indices[stage_name];
                auto&     entry             = dispatch_json_entry["descriptors"][stage_name][stage_entry_index++];
                GenerateDescriptorJson(desc, entry);

                const DumpedBuffer* dumped_buffer_before =
                    options_.dump_resources_before ? std::get_if<DumpedBuffer>(&desc.dumped_resource_before) : nullptr;

                dump_json_.InsertBufferInfo(entry, *dumped_buffer);

                if (dumped_buffer_before != nullptr)
                {
                    dump_json_.InsertBeforeBufferInfo(entry, *dumped_buffer_before);
                }
            }
        }
        else
        {
            const DumpedAccelerationStructure* tlas = std::get_if<DumpedAccelerationStructure>(&desc.dumped_resource);
            GFXRECON_ASSERT(tlas != nullptr);
            GFXRECON_ASSERT(tlas->as_info != nullptr);
            GFXRECON_ASSERT(tlas->as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR);

            for (const std::string& stage_name : shader_stages_names)
            {
                uint32_t& stage_entry_index = per_stage_json_entry_indices[stage_name];
                auto&     entry             = dispatch_json_entry["descriptors"][stage_name][stage_entry_index++];
                GenerateDescriptorJson(desc, entry);
                entry["TlasId"]             = tlas->as_info->capture_id;

                if (tlas->input_buffers.empty() && tlas->BLASes.empty())
                {
                    continue;
                }

                auto& tlas_content_entries = entry["TlasContent"];
                GenerateTLASJsonInfo(tlas_content_entries, *tlas);
            }
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateDescriptorJson(const DumpedDescriptor& desc,
                                                                nlohmann::ordered_json& desc_entry)
{
    desc_entry["type"]       = util::ToString<VkDescriptorType>(desc.desc_type);
    desc_entry["set"]        = desc.desc_tuple.set;
    desc_entry["binding"]    = desc.desc_tuple.binding;
    desc_entry["arrayIndex"] = desc.desc_tuple.array_index;
}

void DefaultVulkanDumpResourcesDelegate::GenerateDescriptorImageJson(const DumpedImage&      image,
                                                                     nlohmann::ordered_json& desc_entry)
{
    GFXRECON_ASSERT(image.image_info != nullptr);
    dump_json_.InsertImageInfo(desc_entry, *image.image_info);

    if (image.scaling_failed)
    {
        desc_entry["scaleFailed"] = true;
    }

    InsertDumpFailure(desc_entry, image.can_dump);
}

static bool IsDumpedDescriptor(DumpResourceType type)
{
    switch (type)
    {
        case DumpResourceType::kImageDescriptor:
        case DumpResourceType::kBufferDescriptor:
        case DumpResourceType::kInlineUniformBufferDescriptor:
        case DumpResourceType::kDispatchTraceRaysImage:
        case DumpResourceType::kDispatchTraceRaysBuffer:
        case DumpResourceType::kDispatchTraceRaysImageDescriptor:
        case DumpResourceType::kDispatchTraceRaysBufferDescriptor:
        case DumpResourceType::kDispatchTraceRaysInlineUniformBufferDescriptor:
        case DumpResourceType::kAccelerationStructure:
            return true;

        default:
            return false;
    }
}

void DefaultVulkanDumpResourcesDelegate::InsertDescriptorFile(nlohmann::ordered_json& command_entry,
                                                              const DumpedFileInfo&   file_info)
{
    if (!IsDumpedDescriptor(file_info.resource->type))
    {
        GFXRECON_LOG_ERROR("%s(): Unexpected resource type (%d)", __func__, static_cast<int>(file_info.resource->type));
        GFXRECON_ASSERT(0);
        return;
    }

    const auto&         desc   = static_cast<const DumpedDescriptor&>(*file_info.resource);
    const DumpedImage*  image  = file_info.before_command ? std::get_if<DumpedImage>(&desc.dumped_resource_before)
                                                          : std::get_if<DumpedImage>(&desc.dumped_resource);
    const DumpedBuffer* buffer = file_info.before_command ? std::get_if<DumpedBuffer>(&desc.dumped_resource_before)
                                                          : std::get_if<DumpedBuffer>(&desc.dumped_resource);

    nlohmann::ordered_json desc_entry;
    GenerateDescriptorJson(desc, desc_entry);
    if (image != nullptr)
    {
        GenerateDescriptorImageJson(*image, desc_entry);
        InsertImageSubresourceFile(desc_entry["subresources"][0], *image, file_info.index, file_info.before_command);
    }
    else if (buffer != nullptr)
    {
        InsertBufferFile(desc_entry, *buffer, file_info.before_command);
    }
    else if (const auto* tlas = std::get_if<DumpedAccelerationStructure>(&desc.dumped_resource))
    {
        GFXRECON_ASSERT(!file_info.before_command);
        GFXRECON_ASSERT(file_info.as_file.has_value());
        desc_entry["TlasId"] = tlas->as_info->capture_id;
        InsertAccelerationStructureFile(desc_entry["TlasContent"], *tlas, *file_info.as_file);
    }

    // dr.json lists a descriptor under every stage that uses it
    std::vector<std::string> stage_names;
    ShaderStageFlagsToStageNames(desc.stages, stage_names);
    for (const std::string& stage_name : stage_names)
    {
        command_entry["descriptors"][stage_name][0] = desc_entry;
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonDispatchInfo(
    const VulkanDelegateDumpDrawCallContext& draw_call_info)
{
    const DispatchTraceRaysDumpingContext::DispatchParams* disp_params =
        std::get<const DispatchTraceRaysDumpingContext::DispatchParams*>(draw_call_info.command_parameters);

    if (disp_params == nullptr)
    {
        return;
    }

    const DumpedResourcesInfo& dumped_resources = disp_params->dumped_resources;

    nlohmann::ordered_json dispatch_entry;
    GenerateDispatchEntry(*disp_params, dispatch_entry);

    const uint32_t dispatch_json_entry_index = dump_json_.FetchAndAddDispatchEntryIndex();

    if (options_.dump_resources_json_per_command)
    {
        std::stringstream filename;
        filename << "Dispatch_" << dumped_resources.cmd_index << CommandLocationFileNameSuffix(dumped_resources);
        nlohmann::ordered_json meta = ProducerMeta();
        if (!meta.is_null())
        {
            GenerateDispatchHeader(*disp_params, meta["dispatchCommands"]);
        }
        dump_json_.Open(filename.str(), options_.dump_resources_output_dir, meta);
        dump_json_.BlockStart();
        dump_json_.GetData() = std::move(dispatch_entry);
        dump_json_.BlockEnd();
        dump_json_.Close();
    }
    else
    {
        dump_json_.GetCurrentSubEntry()["dispatchCommands"][dispatch_json_entry_index] = std::move(dispatch_entry);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateDispatchEntry(
    const DispatchTraceRaysDumpingContext::DispatchParams& disp_params, nlohmann::ordered_json& dispatch_json_entry)
{
    GenerateDispatchHeader(disp_params, dispatch_json_entry);
    GenerateDispatchArguments(disp_params, dispatch_json_entry["parameters"]);
    GenerateDescriptorsJsonInfo(dispatch_json_entry, disp_params.dumped_resources);
}

void DefaultVulkanDumpResourcesDelegate::GenerateDispatchHeader(
    const DispatchTraceRaysDumpingContext::DispatchParams& disp_params, nlohmann::ordered_json& dispatch_json_entry)
{
    const DumpedResourcesInfo& dumped_resources = disp_params.dumped_resources;

    if (options_.using_dump_resources_target)
    {
        dispatch_json_entry["queueSubmitCallIndex"]   = options_.dump_resources_target.submit_index;
        dispatch_json_entry["commandBufferCallIndex"] = options_.dump_resources_target.command_index;
        dispatch_json_entry["drawCallIndex"]          = options_.dump_resources_target.draw_call_index;
    }

    dispatch_json_entry["dispatchIndex"] = dumped_resources.cmd_index;
    WriteCommandLocation(dispatch_json_entry, dumped_resources);
    InsertCommandOptions(dispatch_json_entry, disp_params.options);

    dispatch_json_entry["parameters"]["dispatchType"] =
        DispatchTraceRaysDumpingContext::DispatchTypeToStr(disp_params.type);
}

void DefaultVulkanDumpResourcesDelegate::GenerateDispatchArguments(
    const DispatchTraceRaysDumpingContext::DispatchParams& disp_params, nlohmann::ordered_json& params_json_entries)
{
    switch (disp_params.type)
    {
        case DispatchTraceRaysDumpingContext::DispatchTypes::kDispatch:
        {
            const auto& ds_params = disp_params.dispatch_params_union.dispatch;

            params_json_entries["groupCountX"] = ds_params.groupCountX;
            params_json_entries["groupCountY"] = ds_params.groupCountY;
            params_json_entries["groupCountZ"] = ds_params.groupCountZ;
        }
        break;

        case DispatchTraceRaysDumpingContext::DispatchTypes::kDispatchIndirect:
        {
            const auto& ds_params = disp_params.dispatch_params_union.dispatch_indirect;

            params_json_entries["groupCountX"] = ds_params.fetched_dispatch_params.groupCountX;
            params_json_entries["groupCountY"] = ds_params.fetched_dispatch_params.groupCountY;
            params_json_entries["groupCountZ"] = ds_params.fetched_dispatch_params.groupCountZ;
        }
        break;

        case DispatchTraceRaysDumpingContext::DispatchTypes::kDispatchBase:
        {
            const auto& ds_params = disp_params.dispatch_params_union.dispatch_base;

            params_json_entries["baseGroupX"]  = ds_params.baseGroupX;
            params_json_entries["baseGroupY"]  = ds_params.baseGroupY;
            params_json_entries["baseGroupZ"]  = ds_params.baseGroupZ;
            params_json_entries["groupCountX"] = ds_params.groupCountX;
            params_json_entries["groupCountY"] = ds_params.groupCountY;
            params_json_entries["groupCountZ"] = ds_params.groupCountZ;
        }
        break;

        default:
            assert(0);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonTraceRaysIndex(
    const VulkanDelegateDumpDrawCallContext& draw_call_info)
{
    const DispatchTraceRaysDumpingContext::TraceRaysParams* tr_params =
        std::get<const DispatchTraceRaysDumpingContext::TraceRaysParams*>(draw_call_info.command_parameters);

    if (tr_params == nullptr)
    {
        return;
    }

    const DumpedResourcesInfo& dumped_resources = tr_params->dumped_resources;

    nlohmann::ordered_json tr_entry;
    GenerateTraceRaysEntry(*tr_params, tr_entry);

    const uint32_t trace_rays_json_entry_index = dump_json_.FetchAndAddTraceRaysEntryIndex();

    if (options_.dump_resources_json_per_command)
    {
        std::stringstream filename;
        filename << "TraceRays_" << dumped_resources.cmd_index << CommandLocationFileNameSuffix(dumped_resources);
        nlohmann::ordered_json meta = ProducerMeta();
        if (!meta.is_null())
        {
            GenerateTraceRaysHeader(*tr_params, meta["traceRaysCommands"]);
        }
        dump_json_.Open(filename.str(), options_.dump_resources_output_dir, meta);
        dump_json_.BlockStart();
        dump_json_.GetData() = std::move(tr_entry);
        dump_json_.BlockEnd();
        dump_json_.Close();
    }
    else
    {
        dump_json_.GetCurrentSubEntry()["traceRaysCommands"][trace_rays_json_entry_index] = std::move(tr_entry);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateTraceRaysEntry(
    const DispatchTraceRaysDumpingContext::TraceRaysParams& tr_params, nlohmann::ordered_json& tr_entry)
{
    GenerateTraceRaysHeader(tr_params, tr_entry);
    GenerateTraceRaysArguments(tr_params, tr_entry["parameters"]);
    GenerateDescriptorsJsonInfo(tr_entry, tr_params.dumped_resources);
}

void DefaultVulkanDumpResourcesDelegate::GenerateTraceRaysHeader(
    const DispatchTraceRaysDumpingContext::TraceRaysParams& tr_params, nlohmann::ordered_json& tr_entry)
{
    const DumpedResourcesInfo& dumped_resources = tr_params.dumped_resources;

    if (options_.using_dump_resources_target)
    {
        tr_entry["queueSubmitCallIndex"]   = options_.dump_resources_target.submit_index;
        tr_entry["commandBufferCallIndex"] = options_.dump_resources_target.command_index;
        tr_entry["drawCallIndex"]          = options_.dump_resources_target.draw_call_index;
    }

    tr_entry["traceRaysIndex"] = dumped_resources.cmd_index;
    WriteCommandLocation(tr_entry, dumped_resources);
    InsertCommandOptions(tr_entry, tr_params.options);

    tr_entry["parameters"]["traceRaysType"] = DispatchTraceRaysDumpingContext::TraceRaysTypeToStr(tr_params.type);
}

void DefaultVulkanDumpResourcesDelegate::GenerateTraceRaysArguments(
    const DispatchTraceRaysDumpingContext::TraceRaysParams& tr_params, nlohmann::ordered_json& params_json_entries)
{
    switch (tr_params.type)
    {
        case DispatchTraceRaysDumpingContext::TraceRaysTypes::kTraceRays:
        {
            const auto& params = tr_params.trace_rays_params_union.trace_rays;

            params_json_entries["width"]  = params.width;
            params_json_entries["height"] = params.height;
            params_json_entries["depth"]  = params.depth;
        }
        break;

        case DispatchTraceRaysDumpingContext::TraceRaysTypes::kTraceRaysIndirect:
        {
            const auto& params = tr_params.trace_rays_params_union.trace_rays_indirect;

            params_json_entries["width"]  = params.trace_rays_params.width;
            params_json_entries["height"] = params.trace_rays_params.height;
            params_json_entries["depth"]  = params.trace_rays_params.depth;
        }
        break;

        case DispatchTraceRaysDumpingContext::TraceRaysTypes::kTraceRaysIndirect2:
        {
            const auto& params = tr_params.trace_rays_params_union.trace_rays_indirect2;

            params_json_entries["width"]  = params.trace_rays_params.width;
            params_json_entries["height"] = params.trace_rays_params.height;
            params_json_entries["depth"]  = params.trace_rays_params.depth;
        }
        break;

        default:
            assert(0);
    }
}

std::string
DefaultVulkanDumpResourcesDelegate::GenerateASDumpedBufferFilename(const DumpedResourceBase& dumped_resource_base,
                                                                   format::HandleId          handle_id,
                                                                   AccelerationStructureDumpedBufferType type,
                                                                   bool                                  before_command,
                                                                   uint32_t                              buffer_index)
{
    uint64_t hash = 0;

    util::hash::hash_combine_64(hash, static_cast<std::underlying_type_t<AccelerationStructureDumpedBufferType>>(type));

    if (options_.dump_resources_before)
    {
        util::hash::hash_combine_64(hash, before_command);
    }

    util::hash::hash_combine_64(hash, handle_id);

    if (type != AccelerationStructureDumpedBufferType::kSerializedBlas &&
        type != AccelerationStructureDumpedBufferType::kSerializedTlas)
    {
        GFXRECON_ASSERT(buffer_index != std::numeric_limits<uint32_t>::max())
        util::hash::hash_combine_64(hash, buffer_index);
    }

    std::stringstream filename;
    if (type == AccelerationStructureDumpedBufferType::kVertex ||
        type == AccelerationStructureDumpedBufferType::kIndex || type == AccelerationStructureDumpedBufferType::kAABB ||
        type == AccelerationStructureDumpedBufferType::kTransform ||
        type == AccelerationStructureDumpedBufferType::kSerializedBlas)
    {
        filename << "BLAS_";
    }
    else
    {
        filename << "TLAS_";
    }

    // Keep the "serialized" part in the filename as serialized ASes are treated separately in CI
    if (type == AccelerationStructureDumpedBufferType::kSerializedBlas ||
        type == AccelerationStructureDumpedBufferType::kSerializedTlas)
    {
        filename << "serialized_";
    }

    HashDumpedResourceBase(hash, dumped_resource_base);

    filename << hash << ".bin";

    std::filesystem::path filedirname(options_.dump_resources_output_dir);
    std::filesystem::path filebasename(filename.str());
    return (filedirname / filebasename).string();
}

bool DefaultVulkanDumpResourcesDelegate::DumpTransferCommandToFile(
    const VulkanDelegateDumpResourceContext& delegate_context)
{
    const auto* dumped_transfer_host_data =
        std::get_if<VulkanDelegateTransferCommandDumpedData>(&delegate_context.dumped_data);
    GFXRECON_ASSERT(dumped_transfer_host_data != nullptr);

    // Identifies the command, for the names of the files
    DumpedResourceBase* resource_info = delegate_context.dumped_resource;
    GFXRECON_ASSERT(resource_info != nullptr);

    // The parameters of the command. The files that are written here are noted in them, next to what they are the
    // content of.
    TransferParams* transfer_params = delegate_context.transfer_params;
    GFXRECON_ASSERT(transfer_params != nullptr);
    TransferParams::TransferParamsBase* params = transfer_params->params.get();

    const bool before_command = delegate_context.before_command;

    if (const auto* init_buffer_host_data =
            std::get_if<VulkanDelegateBufferDumpedData>(&dumped_transfer_host_data->dumped_data))
    {
        GFXRECON_ASSERT(resource_info->type == DumpResourceType::kInitBufferMetaCommand);

        auto*             init_buffer = static_cast<TransferParams::InitBufferMetaCommand*>(params);
        const std::string filename    = GenerateBufferFilename(*resource_info, false, NO_INDEX, transfer_params);
        DumpBufferToFile(init_buffer->dumped_buffer,
                         filename,
                         init_buffer_host_data->data,
                         delegate_context.compressor,
                         DumpedFileInfo{ delegate_context.command_parameters, resource_info, false, NO_INDEX });
    }
    else if (const auto* buffer_copy_host_data =
                 std::get_if<VulkanDelegateDumpedCopyBufferRegions>(&dumped_transfer_host_data->dumped_data))
    {
        const auto region_count = GFXRECON_NARROWING_CAST(uint32_t, buffer_copy_host_data->regions_data.size());

        if (resource_info->type == DumpResourceType::kCopyBuffer)
        {
            auto* copy_buffer = static_cast<TransferParams::CopyBuffer*>(params);

            GFXRECON_ASSERT(buffer_copy_host_data->regions_data.size() == copy_buffer->regions.size());
            for (uint32_t i = 0; i < region_count; ++i)
            {
                auto&             region   = copy_buffer->regions[i];
                const std::string filename = GenerateBufferFilename(*resource_info, before_command, i, transfer_params);
                DumpBufferToFile(
                    before_command ? region.dumped_buffer_before : region.dumped_buffer,
                    filename,
                    buffer_copy_host_data->regions_data[i],
                    delegate_context.compressor,
                    DumpedFileInfo{ delegate_context.command_parameters, resource_info, before_command, i });
            }
        }
        else
        {
            GFXRECON_ASSERT(resource_info->type == DumpResourceType::kCopyImageToBuffer)

            auto* copy_image_to_buffer = static_cast<TransferParams::CopyImageToBuffer*>(params);

            GFXRECON_ASSERT(buffer_copy_host_data->regions_data.size() == copy_image_to_buffer->regions.size());
            for (uint32_t i = 0; i < region_count; ++i)
            {
                auto&             region   = copy_image_to_buffer->regions[i];
                const std::string filename = GenerateBufferFilename(*resource_info, before_command, i, transfer_params);
                DumpBufferToFile(
                    before_command ? region.dumped_buffer_before : region.dumped_buffer,
                    filename,
                    buffer_copy_host_data->regions_data[i],
                    delegate_context.compressor,
                    DumpedFileInfo{ delegate_context.command_parameters, resource_info, before_command, i });
            }
        }
    }
    else if (const auto* image_copy_host_data =
                 std::get_if<VulkanDelegateImageDumpedData>(&dumped_transfer_host_data->dumped_data))
    {
        // The destination image of the command
        DumpedImage* dumped_image = nullptr;
        if (resource_info->type == DumpResourceType::kCopyBufferToImage)
        {
            auto* copy_buffer_to_image = static_cast<TransferParams::CopyBufferToImage*>(params);
            dumped_image =
                before_command ? &copy_buffer_to_image->dumped_image_before : &copy_buffer_to_image->dumped_image;
        }
        else if (resource_info->type == DumpResourceType::kCopyImage)
        {
            auto* copy_image = static_cast<TransferParams::CopyImage*>(params);
            dumped_image     = before_command ? &copy_image->dumped_image_before : &copy_image->dumped_image;
        }
        else if (resource_info->type == DumpResourceType::kBlitImage)
        {
            auto* blit_image = static_cast<TransferParams::BlitImage*>(params);
            dumped_image     = before_command ? &blit_image->dumped_image_before : &blit_image->dumped_image;
        }
        else if (resource_info->type == DumpResourceType::kInitImageMetaCommand)
        {
            dumped_image = &static_cast<TransferParams::InitImageMetaCommand*>(params)->dumped_image;
        }

        if (dumped_image != nullptr)
        {
            DumpImageToFile(resource_info,
                            *dumped_image,
                            image_copy_host_data->data,
                            before_command,
                            delegate_context.compressor,
                            delegate_context.command_parameters);
        }
    }
    else if (const auto* build_as_host_data =
                 std::get_if<VulkanDelegateDumpedBuildAccelerationStructures>(&dumped_transfer_host_data->dumped_data))
    {
        // What the destinations held before the command is kept in a set of parameters of its own
        auto* build_as = static_cast<TransferParams::BuildAccelerationStructure*>(
            before_command ? transfer_params->before_params.get() : params);
        GFXRECON_ASSERT(build_as != nullptr);

        GFXRECON_ASSERT(build_as->build_infos.size() == build_as_host_data->data.size());
        for (size_t i = 0; i < build_as->build_infos.size(); ++i)
        {
            // Nothing was dumped for a destination that had not been built before the command
            auto& dumped_as = build_as->build_infos[i].vk_objects.dumped_as;
            if (!dumped_as.has_value())
            {
                continue;
            }

            const DumpedFileInfo as_root{
                delegate_context.command_parameters, resource_info, before_command, static_cast<uint32_t>(i)
            };
            if (dumped_as->as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR)
            {
                DumpTLASToFile(as_root, *dumped_as, build_as_host_data->data[i], delegate_context.compressor);
            }
            else
            {
                DumpBLASToFile(as_root, NO_INDEX, *dumped_as, build_as_host_data->data[i], delegate_context.compressor);
            }
        }
    }
    else if (const auto* copy_as_host_data =
                 std::get_if<VulkanDelegateDumpedCopyAccelerationStructure>(&dumped_transfer_host_data->dumped_data))
    {
        // What the destination held before the command is kept in a set of parameters of its own
        auto* copy_as = static_cast<TransferParams::CopyAccelerationStructure*>(
            before_command ? transfer_params->before_params.get() : params);
        GFXRECON_ASSERT(copy_as != nullptr);

        auto& dumped_as = copy_as->vk_objects.dumped_as;
        GFXRECON_ASSERT(dumped_as.has_value());

        const DumpedFileInfo as_root{ delegate_context.command_parameters, resource_info, before_command, NO_INDEX };
        if (dumped_as->as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR)
        {
            return DumpTLASToFile(as_root, *dumped_as, copy_as_host_data->data, delegate_context.compressor);
        }
        else
        {
            return DumpBLASToFile(as_root, NO_INDEX, *dumped_as, copy_as_host_data->data, delegate_context.compressor);
        }
    }
    else
    {
        GFXRECON_LOG_ERROR("%s(): Unexpected transfer command type", __func__);
        GFXRECON_ASSERT(0);
    }

    return true;
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonTransferImage(nlohmann::ordered_json&    json_entry,
                                                                         const TransferedImageInfo& transf_img_info)
{
    dump_json_.InsertImageInfo(json_entry, transf_img_info.image_info);
    json_entry["layout"] = util::ToString<VkImageLayout>(transf_img_info.layout);
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonInitBufferCommand(
    const TransferParams::InitBufferMetaCommand& init_buffer, nlohmann::ordered_json& json_entry)
{
    GFXRECON_ASSERT(init_buffer.dumped_command.type == DumpResourceType::kInitBufferMetaCommand);

    json_entry["buffer"] = init_buffer.dst_buffer;
    dump_json_.InsertBufferInfo(json_entry, init_buffer.dumped_buffer);
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonInitImageCommand(
    const TransferParams::InitImageMetaCommand& init_image, nlohmann::ordered_json& json_entry)
{
    GFXRECON_ASSERT(init_image.dumped_command.type == DumpResourceType::kInitImageMetaCommand);

    auto& dst_image_json_entry = json_entry["dstImage"];
    GenerateOutputJsonTransferImage(dst_image_json_entry, init_image.dst_image);

    for (uint32_t sr = 0; sr < init_image.dumped_image.dumped_subresources.size(); ++sr)
    {
        InsertImageSubresourceFile(json_entry["subresources"][sr], init_image.dumped_image, sr, false);
    }
}

static void GenerateBufferCopyRegionJson(const VkBufferCopy& region, nlohmann::ordered_json& region_entry)
{
    region_entry["srcOffset"] = region.srcOffset;
    region_entry["dstOffset"] = region.dstOffset;
    region_entry["size"]      = region.size;
}

static void GenerateImageToBufferRegionJson(const VkBufferImageCopy& region, nlohmann::ordered_json& region_entry)
{
    region_entry["bufferOffset"]      = region.bufferOffset;
    region_entry["bufferRowLength"]   = region.bufferRowLength;
    region_entry["bufferImageHeight"] = region.bufferImageHeight;

    auto& img_subresource_entry             = region_entry["imageSubresource"];
    img_subresource_entry["aspectMask"]     = region.imageSubresource.aspectMask;
    img_subresource_entry["mipLevel"]       = region.imageSubresource.mipLevel;
    img_subresource_entry["baseArrayLayer"] = region.imageSubresource.baseArrayLayer;
    img_subresource_entry["layerCount"]     = region.imageSubresource.layerCount;

    auto& image_offset = region_entry["imageOffset"];
    image_offset["x"]  = region.imageOffset.x;
    image_offset["y"]  = region.imageOffset.y;
    image_offset["z"]  = region.imageOffset.z;

    auto& image_extent     = region_entry["imageExtent"];
    image_extent["width"]  = region.imageExtent.width;
    image_extent["height"] = region.imageExtent.height;
    image_extent["depth"]  = region.imageExtent.depth;
}

void DefaultVulkanDumpResourcesDelegate::InsertTransferImageSubresourcesJson(nlohmann::ordered_json& subresources_entry,
                                                                             const DumpedImage&      image,
                                                                             const DumpedImage*      image_before)
{
    for (uint32_t sr = 0; sr < image.dumped_subresources.size(); ++sr)
    {
        InsertImageSubresourceFile(subresources_entry[sr], image, sr, false);

        if (image_before != nullptr && (sr < image_before->dumped_subresources.size()))
        {
            dump_json_.InsertBeforeImageSubresourceInfo(subresources_entry[sr],
                                                        image_before->dumped_subresources[sr],
                                                        image_before->image_info->format,
                                                        image_before->separate_alpha,
                                                        image_before->dumped_raw);
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonCopyBufferCommand(
    const TransferParams::CopyBuffer& copy_buffer, nlohmann::ordered_json& json_entry)
{
    GFXRECON_ASSERT(copy_buffer.dumped_command.type == DumpResourceType::kCopyBuffer);

    GenerateCopyBufferJson(copy_buffer, json_entry);

    auto& regions_entries = json_entry["regions"];
    for (size_t i = 0; i < copy_buffer.regions.size(); ++i)
    {
        const auto& region = copy_buffer.regions[i];
        GenerateBufferCopyRegionJson(region.region, regions_entries[i]);
        dump_json_.InsertBufferInfo(regions_entries[i], region.dumped_buffer);

        if (copy_buffer.has_before_command)
        {
            dump_json_.InsertBeforeBufferInfo(regions_entries[i], region.dumped_buffer_before);
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateCopyBufferJson(const TransferParams::CopyBuffer& copy_buffer,
                                                                nlohmann::ordered_json&           json_entry)
{
    json_entry["srcBuffer"] = copy_buffer.src_buffer;
    json_entry["dstBuffer"] = copy_buffer.dst_buffer;
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonCopyBufferToImageCommand(
    const TransferParams::CopyBufferToImage& copy_buffer_to_image, nlohmann::ordered_json& json_entry)
{
    GFXRECON_ASSERT(copy_buffer_to_image.dumped_command.type == DumpResourceType::kCopyBufferToImage);

    GenerateCopyBufferToImageJson(copy_buffer_to_image, json_entry);
    InsertTransferImageSubresourcesJson(
        json_entry["dstImage"]["subresources"],
        copy_buffer_to_image.dumped_image,
        copy_buffer_to_image.has_before_command ? &copy_buffer_to_image.dumped_image_before : nullptr);
}

void DefaultVulkanDumpResourcesDelegate::GenerateCopyBufferToImageJson(
    const TransferParams::CopyBufferToImage& copy_buffer_to_image, nlohmann::ordered_json& json_entry)
{
    json_entry["srcBuffer"] = copy_buffer_to_image.src_buffer;

    auto& dst_image_json_entry = json_entry["dstImage"];
    GenerateOutputJsonTransferImage(dst_image_json_entry, copy_buffer_to_image.dst_image);

    auto& regions_entries = json_entry["regions"];
    for (size_t i = 0; i < copy_buffer_to_image.regions.size(); ++i)
    {
        const auto& region = copy_buffer_to_image.regions[i];

        auto& region_entry                = regions_entries[i];
        region_entry["bufferOffset"]      = region.bufferOffset;
        region_entry["bufferRowLength"]   = region.bufferRowLength;
        region_entry["bufferImageHeight"] = region.bufferImageHeight;
        auto& img_subresource             = region_entry["imageSubresource"];
        img_subresource["aspectMask"] =
            util::ToString(static_cast<VkImageAspectFlagBits>(region.imageSubresource.aspectMask));
        img_subresource["mipLevel"]       = region.imageSubresource.mipLevel;
        img_subresource["baseArrayLayer"] = region.imageSubresource.baseArrayLayer;
        img_subresource["layerCount"]     = region.imageSubresource.layerCount;

        auto& img_offset = region_entry["imageOffset"];
        img_offset["x"]  = region.imageOffset.x;
        img_offset["y"]  = region.imageOffset.y;
        img_offset["z"]  = region.imageOffset.z;

        auto& img_extent     = region_entry["imageExtent"];
        img_extent["width"]  = region.imageExtent.width;
        img_extent["height"] = region.imageExtent.height;
        img_extent["depth"]  = region.imageExtent.depth;
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonCopyImageCommand(const TransferParams::CopyImage& copy_image,
                                                                            nlohmann::ordered_json&          json_entry)
{
    GFXRECON_ASSERT(copy_image.dumped_command.type == DumpResourceType::kCopyImage);

    GenerateCopyImageJson(copy_image, json_entry);
    InsertTransferImageSubresourcesJson(json_entry["dstImage"]["subresources"],
                                        copy_image.dumped_image,
                                        copy_image.has_before_command ? &copy_image.dumped_image_before : nullptr);
}

void DefaultVulkanDumpResourcesDelegate::GenerateCopyImageJson(const TransferParams::CopyImage& copy_image,
                                                               nlohmann::ordered_json&          json_entry)
{
    auto& src_image_json_entry = json_entry["srcImage"];
    GenerateOutputJsonTransferImage(src_image_json_entry, copy_image.src_image);

    auto& dst_image_json_entry = json_entry["dstImage"];
    GenerateOutputJsonTransferImage(dst_image_json_entry, copy_image.dst_image);

    auto& regions_entries = json_entry["regions"];
    for (size_t i = 0; i < copy_image.regions.size(); ++i)
    {
        const auto& region = copy_image.regions[i];

        auto& region_entry    = regions_entries[i];
        auto& src_subresource = region_entry["srcSubresource"];
        src_subresource["aspectMask"] =
            util::ToString(static_cast<VkImageAspectFlagBits>(region.srcSubresource.aspectMask));
        src_subresource["mipLevel"]       = region.srcSubresource.mipLevel;
        src_subresource["baseArrayLayer"] = region.srcSubresource.baseArrayLayer;
        src_subresource["layerCount"]     = region.srcSubresource.layerCount;

        auto& srcOffset = region_entry["srcOffset"];
        srcOffset["x"]  = region.srcOffset.x;
        srcOffset["y"]  = region.srcOffset.y;
        srcOffset["z"]  = region.srcOffset.z;

        auto& dst_subresource = region_entry["dstSubresource"];
        dst_subresource["aspectMask"] =
            util::ToString(static_cast<VkImageAspectFlagBits>(region.dstSubresource.aspectMask));
        dst_subresource["mipLevel"]       = region.dstSubresource.mipLevel;
        dst_subresource["baseArrayLayer"] = region.dstSubresource.baseArrayLayer;
        dst_subresource["layerCount"]     = region.dstSubresource.layerCount;

        auto& dstOffset = region_entry["dstOffset"];
        dstOffset["x"]  = region.dstOffset.x;
        dstOffset["y"]  = region.dstOffset.y;
        dstOffset["z"]  = region.dstOffset.z;

        auto& extent     = region_entry["extent"];
        extent["width"]  = region.extent.width;
        extent["height"] = region.extent.height;
        extent["depth"]  = region.extent.depth;
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonCopyImageToBufferCommand(
    const TransferParams::CopyImageToBuffer& copy_image_to_buffer, nlohmann::ordered_json& json_entry)
{
    GFXRECON_ASSERT(copy_image_to_buffer.dumped_command.type == DumpResourceType::kCopyImageToBuffer);

    GenerateCopyImageToBufferJson(copy_image_to_buffer, json_entry);

    auto& regions_entries = json_entry["regions"];
    for (size_t i = 0; i < copy_image_to_buffer.regions.size(); ++i)
    {
        const auto& region       = copy_image_to_buffer.regions[i];
        auto&       region_entry = regions_entries[i];
        GenerateImageToBufferRegionJson(region.region, region_entry);
        dump_json_.InsertBufferInfo(region_entry, region.dumped_buffer);

        if (copy_image_to_buffer.has_before_command)
        {
            dump_json_.InsertBeforeBufferInfo(region_entry, region.dumped_buffer_before);
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateCopyImageToBufferJson(
    const TransferParams::CopyImageToBuffer& copy_image_to_buffer, nlohmann::ordered_json& json_entry)
{
    auto& src_image_json_entry = json_entry["srcImage"];
    GenerateOutputJsonTransferImage(src_image_json_entry, copy_image_to_buffer.src_image);

    json_entry["dstBuffer"] = copy_image_to_buffer.dst_buffer;
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonBlitImageCommand(const TransferParams::BlitImage& blit_image,
                                                                            nlohmann::ordered_json&          json_entry)
{
    GFXRECON_ASSERT(blit_image.dumped_command.type == DumpResourceType::kBlitImage);

    GenerateBlitImageJson(blit_image, json_entry);
    InsertTransferImageSubresourcesJson(json_entry["dstImage"]["subresources"],
                                        blit_image.dumped_image,
                                        blit_image.has_before_command ? &blit_image.dumped_image_before : nullptr);
}

void DefaultVulkanDumpResourcesDelegate::GenerateBlitImageJson(const TransferParams::BlitImage& blit_image,
                                                               nlohmann::ordered_json&          json_entry)
{
    auto& src_image_json_entry = json_entry["srcImage"];
    GenerateOutputJsonTransferImage(src_image_json_entry, blit_image.src_image);

    auto& dst_image_json_entry = json_entry["dstImage"];
    GenerateOutputJsonTransferImage(dst_image_json_entry, blit_image.dst_image);

    json_entry["filter"] = util::ToString<VkFilter>(blit_image.filter);

    auto& regions_entries = json_entry["regions"];
    for (size_t i = 0; i < blit_image.regions.size(); ++i)
    {
        const auto& region          = blit_image.regions[i];
        auto&       region_entry    = regions_entries[i];
        auto&       src_subresource = region_entry["srcSubresource"];
        src_subresource["aspectMask"] =
            util::ToString(static_cast<VkImageAspectFlagBits>(region.srcSubresource.aspectMask));
        src_subresource["mipLevel"]       = region.srcSubresource.mipLevel;
        src_subresource["baseArrayLayer"] = region.srcSubresource.baseArrayLayer;
        src_subresource["layerCount"]     = region.srcSubresource.layerCount;

        auto& srcOffsets    = region_entry["srcOffset"];
        srcOffsets["[0].x"] = region.srcOffsets[0].x;
        srcOffsets["[0].y"] = region.srcOffsets[0].y;
        srcOffsets["[0].z"] = region.srcOffsets[0].z;
        srcOffsets["[1].x"] = region.srcOffsets[1].x;
        srcOffsets["[1].y"] = region.srcOffsets[1].y;
        srcOffsets["[1].z"] = region.srcOffsets[1].z;

        auto& dst_subresource = region_entry["dstSubresource"];
        dst_subresource["aspectMask"] =
            util::ToString(static_cast<VkImageAspectFlagBits>(region.dstSubresource.aspectMask));
        dst_subresource["mipLevel"]       = region.dstSubresource.mipLevel;
        dst_subresource["baseArrayLayer"] = region.dstSubresource.baseArrayLayer;
        dst_subresource["layerCount"]     = region.dstSubresource.layerCount;

        auto& dstOffsets    = region_entry["dstOffset"];
        dstOffsets["[0].x"] = region.dstOffsets[0].x;
        dstOffsets["[0].y"] = region.dstOffsets[0].y;
        dstOffsets["[0].z"] = region.dstOffsets[0].z;
        dstOffsets["[1].x"] = region.dstOffsets[1].x;
        dstOffsets["[1].y"] = region.dstOffsets[1].y;
        dstOffsets["[1].z"] = region.dstOffsets[1].z;
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateAccelerationStructureJsonInfo(
    nlohmann::ordered_json& as_json_entry, const DumpedAccelerationStructure& dumped_as)
{
    GFXRECON_ASSERT(dumped_as.as_info != nullptr);

    if (dumped_as.as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR)
    {
        GenerateTLASJsonInfo(as_json_entry, dumped_as);
    }
    else if (dumped_as.as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR)
    {
        GenerateBLASJsonInfo(as_json_entry, dumped_as);
    }
    else
    {
        GFXRECON_LOG_ERROR("%s() Unhandled AS type %d", __func__, static_cast<int>(dumped_as.as_info->type));
        GFXRECON_ASSERT(0);
    }
}

static void
GenerateBuildASInfoJson(nlohmann::ordered_json& build_entry,
                        const TransferDumpingContext::TransferParams::BuildAccelerationStructure::BuildInfo& build_info)
{
    build_entry["srcAccelerationStructure"] = build_info.src_as;
    build_entry["dstAccelerationStructure"] = build_info.dst_as;
    build_entry["mode"]                     = util::ToString(build_info.mode);
    build_entry["dstAccelerationStructureType"] =
        util::ToString<VkAccelerationStructureTypeKHR>(build_info.vk_objects.as_info->type);
}

static void GenerateCopyASInfoJson(nlohmann::ordered_json& copy_info_entry,
                                   const TransferDumpingContext::TransferParams::CopyAccelerationStructure& copy_as)
{
    copy_info_entry["src"]  = copy_as.src_as;
    copy_info_entry["dst"]  = copy_as.dst_as;
    copy_info_entry["mode"] = util::ToString(copy_as.mode);
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonBuildAccelerationStructuresCommand(
    const TransferParams::BuildAccelerationStructure& build_as,
    const TransferParams::BuildAccelerationStructure* build_as_before,
    nlohmann::ordered_json&                           json_entry)
{
    GFXRECON_ASSERT(build_as.dumped_command.type == DumpResourceType::kBuildAccelerationStructure);

    auto& builds_entries = json_entry["builds"];
    for (size_t i = 0; i < build_as.build_infos.size(); ++i)
    {
        const auto& build_info = build_as.build_infos[i];
        GenerateBuildASInfoJson(builds_entries[i], build_info);

        const auto& dumped_as = build_info.vk_objects.dumped_as;
        GFXRECON_ASSERT(dumped_as.has_value());
        if (dumped_as.has_value())
        {
            GenerateAccelerationStructureJsonInfo(builds_entries[i]["asContent"], *dumped_as);
        }

        // What the destinations held before the command is kept in a set of parameters of its own, with the build
        // infos in the same order
        if (build_as_before == nullptr || i >= build_as_before->build_infos.size())
        {
            continue;
        }

        const auto& build_info_before = build_as_before->build_infos[i];
        GFXRECON_ASSERT(build_info_before.dst_as == build_info.dst_as);

        // The previous build of a destination can have had other inputs than this one, so what the destination held
        // before the command is described on its own, instead of with a "beforeFile" next to each "file". Nothing
        // was dumped for a destination that had not been built yet.
        const auto& dumped_as_before = build_info_before.vk_objects.dumped_as;
        if (dumped_as_before.has_value())
        {
            GenerateAccelerationStructureJsonInfo(builds_entries[i]["beforeAsContent"], *dumped_as_before);
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonCopyAccelerationStructureCommand(
    const TransferParams::CopyAccelerationStructure& copy_as,
    const TransferParams::CopyAccelerationStructure* copy_as_before,
    nlohmann::ordered_json&                          json_entry)
{
    GFXRECON_ASSERT(copy_as.dumped_command.type == DumpResourceType::kCopyAccelerationStructure);

    auto& copy_info_entries = json_entry["copyInfo"];
    GenerateCopyASInfoJson(copy_info_entries, copy_as);

    const auto& dumped_as = copy_as.vk_objects.dumped_as;
    GFXRECON_ASSERT(dumped_as.has_value());
    if (dumped_as.has_value())
    {
        GenerateAccelerationStructureJsonInfo(copy_info_entries["asContent"], *dumped_as);
    }

    // What the destination held before the command is kept in a set of parameters of its own. Nothing was dumped for
    // a destination that had not been built or copied to yet.
    if (copy_as_before != nullptr && copy_as_before->vk_objects.dumped_as.has_value())
    {
        const DumpedAccelerationStructure& dumped_as_before = *copy_as_before->vk_objects.dumped_as;
        if (dumped_as_before.serialized_buffer.size || !dumped_as_before.input_buffers.empty() ||
            !dumped_as_before.BLASes.empty())
        {
            GenerateAccelerationStructureJsonInfo(copy_info_entries["beforeAsContent"], dumped_as_before);
        }
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonTransferInfo(
    const VulkanDelegateDumpDrawCallContext& draw_call_info)
{
    const TransferParams* transfer_cmd_params = std::get<const TransferParams*>(draw_call_info.command_parameters);
    GFXRECON_ASSERT(transfer_cmd_params != nullptr);

    const DumpedResourceBase& dumped_command = transfer_cmd_params->params->dumped_command;

    nlohmann::ordered_json transfer_entry;
    GenerateTransferEntry(*transfer_cmd_params, transfer_entry);

    const uint32_t transfer_json_entry = dump_json_.FetchAndAddTransferEntryIndex();

    if (options_.dump_resources_json_per_command)
    {
        std::stringstream filename;
        filename << "transfer_" << dumped_command.cmd_index
                 << CommandLocationFileNameSuffix(DumpedCommandLocation(dumped_command));
        nlohmann::ordered_json meta = ProducerMeta();
        if (!meta.is_null())
        {
            GenerateTransferHeader(*transfer_cmd_params, meta["transferCommands"]);
        }
        dump_json_.Open(filename.str(), options_.dump_resources_output_dir, meta);
        dump_json_.BlockStart();
        dump_json_.GetCurrentSubEntry() = std::move(transfer_entry);
        dump_json_.BlockEnd();
        dump_json_.Close();
    }
    else
    {
        dump_json_.GetCurrentSubEntry()["transferCommands"][transfer_json_entry] = std::move(transfer_entry);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateTransferHeader(const TransferParams&   transfer_cmd_params,
                                                                nlohmann::ordered_json& transfer_entry)
{
    const DumpedResourceBase& dumped_command = transfer_cmd_params.params->dumped_command;
    GFXRECON_ASSERT(dumped_command.cmd_index != UNDEFINED_INDEX);

    transfer_entry["cmdType"]  = TransferDumpingContext::TransferCommandTypeToStr(dumped_command.type);
    transfer_entry["cmdIndex"] = dumped_command.cmd_index;
    WriteCommandLocation(transfer_entry, DumpedCommandLocation(dumped_command));
    InsertCommandOptions(transfer_entry, transfer_cmd_params.options);
}

void DefaultVulkanDumpResourcesDelegate::GenerateTransferEntry(const TransferParams&   transfer_cmd_params,
                                                               nlohmann::ordered_json& transfer_entry)
{
    // Everything about the command is in its parameters: what it was called with, the files dumped for it and what
    // identifies it
    const TransferParams::TransferParamsBase& params        = *transfer_cmd_params.params;
    const TransferParams::TransferParamsBase* before_params = transfer_cmd_params.before_params.get();

    GenerateTransferHeader(transfer_cmd_params, transfer_entry);

    auto& transf_params_json_entry = transfer_entry["parameters"];

    switch (params.dumped_command.type)
    {
        case DumpResourceType::kInitBufferMetaCommand:
            GenerateOutputJsonInitBufferCommand(static_cast<const TransferParams::InitBufferMetaCommand&>(params),
                                                transf_params_json_entry);
            break;

        case DumpResourceType::kInitImageMetaCommand:
            GenerateOutputJsonInitImageCommand(static_cast<const TransferParams::InitImageMetaCommand&>(params),
                                               transf_params_json_entry);
            break;

        case DumpResourceType::kCopyBuffer:
            GenerateOutputJsonCopyBufferCommand(static_cast<const TransferParams::CopyBuffer&>(params),
                                                transf_params_json_entry);
            break;

        case DumpResourceType::kCopyBufferToImage:
            GenerateOutputJsonCopyBufferToImageCommand(static_cast<const TransferParams::CopyBufferToImage&>(params),
                                                       transf_params_json_entry);
            break;

        case DumpResourceType::kCopyImage:
            GenerateOutputJsonCopyImageCommand(static_cast<const TransferParams::CopyImage&>(params),
                                               transf_params_json_entry);
            break;

        case DumpResourceType::kCopyImageToBuffer:
            GenerateOutputJsonCopyImageToBufferCommand(static_cast<const TransferParams::CopyImageToBuffer&>(params),
                                                       transf_params_json_entry);
            break;

        case DumpResourceType::kBlitImage:
            GenerateOutputJsonBlitImageCommand(static_cast<const TransferParams::BlitImage&>(params),
                                               transf_params_json_entry);
            break;

        case DumpResourceType::kBuildAccelerationStructure:
            GenerateOutputJsonBuildAccelerationStructuresCommand(
                static_cast<const TransferParams::BuildAccelerationStructure&>(params),
                static_cast<const TransferParams::BuildAccelerationStructure*>(before_params),
                transf_params_json_entry);
            break;

        case DumpResourceType::kCopyAccelerationStructure:
            GenerateOutputJsonCopyAccelerationStructureCommand(
                static_cast<const TransferParams::CopyAccelerationStructure&>(params),
                static_cast<const TransferParams::CopyAccelerationStructure*>(before_params),
                transf_params_json_entry);
            break;

        default:
            GFXRECON_LOG_WARNING(
                "%s(): Transfer command type %d not handled", __func__, static_cast<int>(params.dumped_command.type));
            GFXRECON_ASSERT(0);
    }
}

void DefaultVulkanDumpResourcesDelegate::InsertTransferFile(nlohmann::ordered_json& params_entry,
                                                            const DumpedFileInfo&   file_info)
{
    const auto* transfer_params = std::get<const TransferParams*>(file_info.command_parameters);
    GFXRECON_ASSERT(transfer_params != nullptr);

    const bool                                before_command = file_info.before_command;
    const TransferParams::TransferParamsBase& params         = *transfer_params->params;

    // What the destinations of an acceleration structure command held before it is kept in a set of parameters of its
    // own. The other commands keep both sides in the same one.
    const TransferParams::TransferParamsBase* as_params =
        before_command ? transfer_params->before_params.get() : transfer_params->params.get();

    switch (params.dumped_command.type)
    {
        case DumpResourceType::kInitBufferMetaCommand:
        {
            const auto& init_buffer = static_cast<const TransferParams::InitBufferMetaCommand&>(params);
            params_entry["buffer"]  = init_buffer.dst_buffer;
            InsertBufferFile(params_entry, init_buffer.dumped_buffer, before_command);
        }
        break;

        case DumpResourceType::kInitImageMetaCommand:
        {
            const auto& init_image = static_cast<const TransferParams::InitImageMetaCommand&>(params);
            GenerateOutputJsonTransferImage(params_entry["dstImage"], init_image.dst_image);
            InsertImageSubresourceFile(
                params_entry["subresources"][0], init_image.dumped_image, file_info.index, before_command);
        }
        break;

        case DumpResourceType::kCopyBuffer:
        {
            const auto& copy_buffer = static_cast<const TransferParams::CopyBuffer&>(params);
            GFXRECON_ASSERT(file_info.index < copy_buffer.regions.size());
            const auto& region = copy_buffer.regions[file_info.index];
            GenerateCopyBufferJson(copy_buffer, params_entry);
            auto& region_entry = params_entry["regions"][0];
            GenerateBufferCopyRegionJson(region.region, region_entry);
            InsertBufferFile(
                region_entry, before_command ? region.dumped_buffer_before : region.dumped_buffer, before_command);
        }
        break;

        case DumpResourceType::kCopyBufferToImage:
        {
            const auto& copy_buffer_to_image = static_cast<const TransferParams::CopyBufferToImage&>(params);
            GenerateCopyBufferToImageJson(copy_buffer_to_image, params_entry);
            InsertImageSubresourceFile(params_entry["dstImage"]["subresources"][0],
                                       before_command ? copy_buffer_to_image.dumped_image_before
                                                      : copy_buffer_to_image.dumped_image,
                                       file_info.index,
                                       before_command);
        }
        break;

        case DumpResourceType::kCopyImage:
        {
            const auto& copy_image = static_cast<const TransferParams::CopyImage&>(params);
            GenerateCopyImageJson(copy_image, params_entry);
            InsertImageSubresourceFile(params_entry["dstImage"]["subresources"][0],
                                       before_command ? copy_image.dumped_image_before : copy_image.dumped_image,
                                       file_info.index,
                                       before_command);
        }
        break;

        case DumpResourceType::kCopyImageToBuffer:
        {
            const auto& copy_image_to_buffer = static_cast<const TransferParams::CopyImageToBuffer&>(params);
            GFXRECON_ASSERT(file_info.index < copy_image_to_buffer.regions.size());
            const auto& region = copy_image_to_buffer.regions[file_info.index];
            GenerateCopyImageToBufferJson(copy_image_to_buffer, params_entry);
            auto& region_entry = params_entry["regions"][0];
            GenerateImageToBufferRegionJson(region.region, region_entry);
            InsertBufferFile(
                region_entry, before_command ? region.dumped_buffer_before : region.dumped_buffer, before_command);
        }
        break;

        case DumpResourceType::kBlitImage:
        {
            const auto& blit_image = static_cast<const TransferParams::BlitImage&>(params);
            GenerateBlitImageJson(blit_image, params_entry);
            InsertImageSubresourceFile(params_entry["dstImage"]["subresources"][0],
                                       before_command ? blit_image.dumped_image_before : blit_image.dumped_image,
                                       file_info.index,
                                       before_command);
        }
        break;

        case DumpResourceType::kBuildAccelerationStructure:
        {
            const auto* build_as = static_cast<const TransferParams::BuildAccelerationStructure*>(as_params);
            GFXRECON_ASSERT(build_as != nullptr);
            GFXRECON_ASSERT(file_info.index < build_as->build_infos.size());
            GFXRECON_ASSERT(file_info.as_file.has_value());
            const auto& build_info = build_as->build_infos[file_info.index];
            GFXRECON_ASSERT(build_info.vk_objects.dumped_as.has_value());
            auto& build_entry = params_entry["builds"][0];
            GenerateBuildASInfoJson(build_entry, build_info);
            InsertAccelerationStructureFile(build_entry[before_command ? "beforeAsContent" : "asContent"],
                                            *build_info.vk_objects.dumped_as,
                                            *file_info.as_file);
        }
        break;

        case DumpResourceType::kCopyAccelerationStructure:
        {
            const auto* copy_as = static_cast<const TransferParams::CopyAccelerationStructure*>(as_params);
            GFXRECON_ASSERT(copy_as != nullptr);
            GFXRECON_ASSERT(file_info.as_file.has_value());
            GFXRECON_ASSERT(copy_as->vk_objects.dumped_as.has_value());
            auto& copy_entry = params_entry["copyInfo"];
            GenerateCopyASInfoJson(copy_entry, *copy_as);
            InsertAccelerationStructureFile(copy_entry[before_command ? "beforeAsContent" : "asContent"],
                                            *copy_as->vk_objects.dumped_as,
                                            *file_info.as_file);
        }
        break;

        default:
            GFXRECON_LOG_ERROR(
                "%s(): Unexpected transfer command type (%d)", __func__, static_cast<int>(params.dumped_command.type));
            GFXRECON_ASSERT(0);
    }
}

bool DefaultVulkanDumpResourcesDelegate::DumpSnapshotResourceToFile(
    const VulkanDelegateDumpResourceContext& delegate_context)
{
    auto* dumped_snapshot_resource = static_cast<DumpedSnapshotResource*>(delegate_context.dumped_resource);
    GFXRECON_ASSERT(dumped_snapshot_resource != nullptr);

    // A snapshot is taken after its block. There is no "before".
    GFXRECON_ASSERT(!delegate_context.before_command);

    const DumpedFileInfo file_info{ delegate_context.command_parameters, dumped_snapshot_resource, false, NO_INDEX };

    if (auto* dumped_buffer = std::get_if<DumpedBuffer>(&dumped_snapshot_resource->dumped_resource))
    {
        const auto* buffer_host_data = std::get_if<VulkanDelegateBufferDumpedData>(&delegate_context.dumped_data);
        GFXRECON_ASSERT(buffer_host_data != nullptr);

        const std::string filename = GenerateBufferFilename(*dumped_snapshot_resource, false);
        return DumpBufferToFile(
            *dumped_buffer, filename, buffer_host_data->data, delegate_context.compressor, file_info);
    }
    else if (auto* dumped_image = std::get_if<DumpedImage>(&dumped_snapshot_resource->dumped_resource))
    {
        const auto* image_host_data = std::get_if<VulkanDelegateImageDumpedData>(&delegate_context.dumped_data);
        GFXRECON_ASSERT(image_host_data != nullptr);

        return DumpImageToFile(dumped_snapshot_resource,
                               *dumped_image,
                               image_host_data->data,
                               false,
                               delegate_context.compressor,
                               delegate_context.command_parameters);
    }
    else if (auto* dumped_as = std::get_if<DumpedAccelerationStructure>(&dumped_snapshot_resource->dumped_resource))
    {
        const auto* as_host_data =
            std::get_if<VulkanDelegateAccelerationStructureDumpedData>(&delegate_context.dumped_data);
        GFXRECON_ASSERT(as_host_data != nullptr);
        GFXRECON_ASSERT(dumped_as->as_info != nullptr);

        if (dumped_as->as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR)
        {
            return DumpTLASToFile(file_info, *dumped_as, as_host_data->data, delegate_context.compressor);
        }
        else if (dumped_as->as_info->type == VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR)
        {
            return DumpBLASToFile(file_info, NO_INDEX, *dumped_as, as_host_data->data, delegate_context.compressor);
        }

        return true;
    }

    GFXRECON_LOG_ERROR("%s(): Unexpected snapshot resource", __func__);
    GFXRECON_ASSERT(0);

    return false;
}

// A snapshot taken after a block that is not recorded in a command buffer is not part of a submission: both
// indices are zero for it, as for the meta commands of the state setup block.
static bool IsSnapshotInCommandBuffer(const DumpedResourcesInfo& dumped_resources)
{
    return (dumped_resources.bcb_index != 0) || (dumped_resources.qs_index != 0);
}

void DefaultVulkanDumpResourcesDelegate::GenerateResourcesHeader(const ResourcesSnapshotParams& snapshot_params,
                                                                 nlohmann::ordered_json&        snapshot_entry)
{
    const DumpedResourcesInfo& dumped_resources = snapshot_params.dumped_resources;

    // The block the snapshot is taken after
    snapshot_entry["index"] = dumped_resources.cmd_index;
    if (IsSnapshotInCommandBuffer(dumped_resources))
    {
        WriteCommandLocation(snapshot_entry, dumped_resources);
    }

    InsertCommandOptions(snapshot_entry, snapshot_params.options);
}

void DefaultVulkanDumpResourcesDelegate::GenerateSnapshotImageJson(const DumpedSnapshotResource& resource,
                                                                   const DumpedImage&            image,
                                                                   nlohmann::ordered_json&       image_entry)
{
    GFXRECON_ASSERT(image.image_info != nullptr);
    dump_json_.InsertImageInfo(image_entry, *image.image_info);
    image_entry["layout"] = util::ToString<VkImageLayout>(resource.layout);

    if (image.scaling_failed)
    {
        image_entry["scaleFailed"] = true;
    }
}

// A snapshot's acceleration structure, without the files
static void GenerateSnapshotAccelerationStructureJson(const DumpedSnapshotResource&      resource,
                                                      const DumpedAccelerationStructure& dumped_as,
                                                      nlohmann::ordered_json&            as_entry)
{
    GFXRECON_ASSERT(dumped_as.as_info != nullptr);
    as_entry["accelerationStructureId"] = resource.capture_id;
    as_entry["type"]                    = util::ToString<VkAccelerationStructureTypeKHR>(dumped_as.as_info->type);
}

void DefaultVulkanDumpResourcesDelegate::InsertSnapshotFile(nlohmann::ordered_json& snapshot_entry,
                                                            const DumpedFileInfo&   file_info)
{
    if (file_info.resource->type != DumpResourceType::kSnapshotBuffer &&
        file_info.resource->type != DumpResourceType::kSnapshotImage &&
        file_info.resource->type != DumpResourceType::kSnapshotAccelerationStructure)
    {
        GFXRECON_LOG_ERROR("%s(): Unexpected resource type (%d)", __func__, static_cast<int>(file_info.resource->type));
        GFXRECON_ASSERT(0);
        return;
    }

    // A snapshot is taken after its block. There is no "before".
    GFXRECON_ASSERT(!file_info.before_command);

    const auto& resource = static_cast<const DumpedSnapshotResource&>(*file_info.resource);
    if (const auto* buffer = std::get_if<DumpedBuffer>(&resource.dumped_resource))
    {
        InsertBufferFile(snapshot_entry["buffers"][0], *buffer, false);
    }
    else if (const auto* image = std::get_if<DumpedImage>(&resource.dumped_resource))
    {
        auto& image_entry = snapshot_entry["images"][0];
        GenerateSnapshotImageJson(resource, *image, image_entry);
        InsertImageSubresourceFile(image_entry["subresources"][0], *image, file_info.index, false);
    }
    else if (const auto* dumped_as = std::get_if<DumpedAccelerationStructure>(&resource.dumped_resource))
    {
        GFXRECON_ASSERT(file_info.as_file.has_value());
        auto& as_entry = snapshot_entry["accelerationStructures"][0];
        GenerateSnapshotAccelerationStructureJson(resource, *dumped_as, as_entry);
        InsertAccelerationStructureFile(as_entry, *dumped_as, *file_info.as_file);
    }
}

void DefaultVulkanDumpResourcesDelegate::GenerateOutputJsonResourcesInfo(
    const VulkanDelegateDumpDrawCallContext& draw_call_info)
{
    const ResourcesSnapshotParams* snapshot_params =
        std::get<const ResourcesSnapshotParams*>(draw_call_info.command_parameters);
    GFXRECON_ASSERT(snapshot_params != nullptr);

    const DumpedResourcesInfo& dumped_resources = snapshot_params->dumped_resources;

    if (options_.dump_resources_json_per_command)
    {
        std::stringstream filename;
        filename << "resources_" << dumped_resources.cmd_index;
        if (IsSnapshotInCommandBuffer(dumped_resources))
        {
            filename << CommandLocationFileNameSuffix(dumped_resources);
        }

        nlohmann::ordered_json meta = ProducerMeta();
        if (!meta.is_null())
        {
            GenerateResourcesHeader(*snapshot_params, meta["resourceSnapshots"]);
        }
        dump_json_.Open(filename.str(), options_.dump_resources_output_dir, meta);
        dump_json_.BlockStart();
    }

    auto& current_block = dump_json_.GetCurrentSubEntry();
    auto& snapshot_json_entries =
        !options_.dump_resources_json_per_command ? current_block["resourceSnapshots"] : current_block;

    const uint32_t snapshot_json_entry = dump_json_.FetchAndAddResourcesEntryIndex();
    auto&          snapshot_entry =
        !options_.dump_resources_json_per_command ? snapshot_json_entries[snapshot_json_entry] : snapshot_json_entries;

    GenerateResourcesHeader(*snapshot_params, snapshot_entry);

    uint32_t buffer_count = 0;
    uint32_t image_count  = 0;
    uint32_t as_count     = 0;
    for (const DumpedSnapshotResource& resource : dumped_resources.dumped_snapshot_resources)
    {
        if (const auto* dumped_buffer = std::get_if<DumpedBuffer>(&resource.dumped_resource))
        {
            InsertBufferFile(snapshot_entry["buffers"][buffer_count++], *dumped_buffer, false);
        }
        else if (const auto* dumped_image = std::get_if<DumpedImage>(&resource.dumped_resource))
        {
            auto& image_entry = snapshot_entry["images"][image_count++];
            GenerateSnapshotImageJson(resource, *dumped_image, image_entry);

            auto& subresource_entries = image_entry["subresources"];
            for (uint32_t sr = 0; sr < dumped_image->dumped_subresources.size(); ++sr)
            {
                InsertImageSubresourceFile(subresource_entries[sr], *dumped_image, sr, false);
            }
        }
        else if (const auto* dumped_as = std::get_if<DumpedAccelerationStructure>(&resource.dumped_resource))
        {
            auto& as_entry = snapshot_entry["accelerationStructures"][as_count++];
            GenerateSnapshotAccelerationStructureJson(resource, *dumped_as, as_entry);
            GenerateAccelerationStructureJsonInfo(as_entry, *dumped_as);
        }
    }

    // What the snapshot left out, and why
    for (size_t i = 0; i < dumped_resources.skipped_snapshot_resources.size(); ++i)
    {
        const SkippedSnapshotResource& skipped = dumped_resources.skipped_snapshot_resources[i];

        auto& skipped_entry = snapshot_entry["skipped"][i];
        skipped_entry["id"] = skipped.capture_id;
        switch (skipped.type)
        {
            case SkippedSnapshotResource::Type::kBuffer:
                skipped_entry["type"] = "buffer";
                break;
            case SkippedSnapshotResource::Type::kImage:
                skipped_entry["type"] = "image";
                break;
            case SkippedSnapshotResource::Type::kAccelerationStructure:
                skipped_entry["type"] = "accelerationStructure";
                break;
            default:
                skipped_entry["type"] = "unknown";
                break;
        }
        skipped_entry["reason"] = skipped.reason;
    }

    if (options_.dump_resources_json_per_command)
    {
        dump_json_.BlockEnd();
        dump_json_.Close();
    }
}

GFXRECON_END_NAMESPACE(gfxrecon)
GFXRECON_END_NAMESPACE(decode)
