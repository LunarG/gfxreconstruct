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

#ifndef GFXRECON_VULKAN_REPLAY_DUMP_RESOURCES_DELEGATE_DUMPED_RESOURCES_COMMON_H
#define GFXRECON_VULKAN_REPLAY_DUMP_RESOURCES_DELEGATE_DUMPED_RESOURCES_COMMON_H

#include "decode/vulkan_object_info.h"
#include "decode/vulkan_replay_dump_resources_as.h"
#include "decode/vulkan_replay_dump_resources_request.h"
#include "decode/vulkan_replay_options.h"
#include "util/defines.h"
#include "format/format.h"
#include "util/logging.h"

#include <list>
#include <optional>
#include <stdint.h>
#include <string>
#include <variant>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

static constexpr Index UNDEFINED_INDEX = ~(static_cast<Index>(0x0));

enum class DumpResourcesPipelineStage
{
    kNone,
    kGraphics,
    kCompute,
    kRayTracing,
    kTransfer,
    kResources
};

enum class DumpResourceType
{
    kNone,
    kRtv,
    kDsv,
    kVertex,
    kIndex,
    kImageDescriptor,
    kBufferDescriptor,
    kInlineUniformBufferDescriptor,
    kDispatchTraceRaysImage,
    kDispatchTraceRaysBuffer,
    kDispatchTraceRaysImageDescriptor,
    kDispatchTraceRaysBufferDescriptor,
    kDispatchTraceRaysInlineUniformBufferDescriptor,
    kAccelerationStructure,
    // Transfer related types
    kInitBufferMetaCommand,
    kInitImageMetaCommand,
    kCopyBuffer,
    kCopyBufferToImage,
    kCopyImage,
    kCopyImageToBuffer,
    kBlitImage,
    kBuildAccelerationStructure,
    kCopyAccelerationStructure,
    // "Resources" requests
    kSnapshotBuffer,
    kSnapshotImage,
    kSnapshotAccelerationStructure,
};

using DumpedHostData                  = std::vector<uint8_t>;
using DumpedImageHostData             = std::vector<DumpedHostData>;
using DumpedCopyBufferRegionsHostData = std::vector<DumpedHostData>;

struct AccelerationStructureDumpedHostData
{
    void clear()
    {
        build_data.clear();
        serialized_data.clear();
        blass_dumped_data.clear();
    }

    struct TrianglesBuffers
    {
        DumpedHostData vertex_buffer;
        DumpedHostData index_buffer;
        DumpedHostData transform_buffer;
    };

    struct AABBBuffer
    {
        DumpedHostData aabb_buffer;
    };

    struct InstanceBuffer
    {
        DumpedHostData instance_buffer;
    };

    std::vector<std::variant<std::monostate, TrianglesBuffers, AABBBuffer, InstanceBuffer>> build_data;

    DumpedHostData serialized_data;

    // Used only by TLASes
    std::vector<AccelerationStructureDumpedHostData> blass_dumped_data;
};

enum ImageDumpResult
{
    kCanDump,
    kCanNotResolve,
    kFormatNotSupported,
    kNoGraphicsQueue
};

struct DumpedFile
{
    DumpedFile() = default;
    DumpedFile(VkDeviceSize s) : size(s) {}

    std::string  filename;
    VkDeviceSize size{ 0 };
    VkDeviceSize compressed_size{ 0 };
};

struct DumpedBuffer : DumpedFile
{
    DumpedBuffer() = default;

    DumpedBuffer(VkBuffer buffer, format::HandleId id, VkDeviceSize o, VkDeviceSize s) :
        DumpedFile(s), buffer_info(buffer, id), offset(o)
    {}

    DumpedBuffer(VkBuffer buffer, VkDeviceSize s) : DumpedFile(s), buffer_info(buffer, format::kNullHandleId), offset(0)
    {}

    DumpedBuffer(VkDeviceSize s) : DumpedFile(s), buffer_info(VK_NULL_HANDLE, format::kNullHandleId), offset(0) {}

    struct BufferInfo
    {
        BufferInfo() = default;
        BufferInfo(VkBuffer b, format::HandleId id) : handle(b), capture_id(id) {}

        VkBuffer         handle{ VK_NULL_HANDLE };
        format::HandleId capture_id{ format::kNullHandleId };
    };

    BufferInfo buffer_info;

    VkDeviceSize offset{ 0 };

    DumpedBuffer& operator=(const DumpedBuffer& other)
    {
        if (this == &other)
        {
            return *this;
        }

        buffer_info.handle     = other.buffer_info.handle;
        buffer_info.capture_id = other.buffer_info.capture_id;
        offset                 = other.offset;
        filename               = other.filename;
        size                   = other.size;
        compressed_size        = other.compressed_size;

        return *this;
    }
};

struct DumpedImage
{
    DumpedImage() = default;

    DumpedImage(const VulkanImageInfo* inf, ImageDumpResult cd) :
        image_info(inf), scaling_failed(false), dumped_raw(false), dumped_format(VK_FORMAT_UNDEFINED), can_dump(cd)
    {}

    struct DumpedImageSubresource : DumpedFile
    {
        DumpedImageSubresource() = default;

        DumpedImageSubresource(
            VkImageAspectFlagBits a, const VkExtent3D& e, const VkExtent3D& se, uint32_t le, uint32_t la, uint32_t d) :
            aspect(a),
            extent(e), scaled_extent(se), level(le), layer(la), depth(d)
        {}

        VkImageAspectFlagBits aspect{ VkImageAspectFlagBits(0) };
        VkExtent3D            extent{ 0, 0, 0 };
        VkExtent3D            scaled_extent{ 0, 0, 0 };
        uint32_t              level{ 0 };
        uint32_t              layer{ 0 };
        uint32_t              depth{ 0 };
    };

    DumpedImage& operator=(const DumpedImage& other)
    {
        if (this == &other)
        {
            return *this;
        }

        image_info          = other.image_info;
        scaling_failed      = other.scaling_failed;
        dumped_raw          = other.dumped_raw;
        separate_alpha      = other.separate_alpha;
        dumped_format       = other.dumped_format;
        can_dump            = other.can_dump;
        dumped_subresources = other.dumped_subresources;

        return *this;
    }

    const VulkanImageInfo* image_info;
    bool                   scaling_failed;
    bool                   dumped_raw;

    // True if the image was dumped with the DumpSeparateAlpha option. In this case the alpha channel of each
    // subresource is in a file of its own, if the format has one and the image was not dumped raw.
    bool separate_alpha{ false };

    VkFormat dumped_format;

    // Scaling is done with vkCmdBlitImage. It is possible that an implementation does not supporting blit for some
    // specific formats. In these cases, since we can't scale the images with BlitImage, we dump them in their original
    // dimensions and mark them with an entry in the output json.
    ImageDumpResult can_dump;

    std::vector<DumpedImageSubresource> dumped_subresources;
};

struct DumpedAccelerationStructure
{
    static constexpr uint32_t instance_buffer_stride{ static_cast<uint32_t>(
        sizeof(VkAccelerationStructureInstanceKHR)) };

    DumpedAccelerationStructure() = delete;

    DumpedAccelerationStructure(const VulkanAccelerationStructureKHRInfo* as_info, bool dump_input_buffers) :
        as_info(as_info), dump_build_input_buffers(dump_input_buffers)
    {}

    DumpedAccelerationStructure& operator=(const DumpedAccelerationStructure& other)
    {
        if (this == &other)
        {
            return *this;
        }
        input_buffers            = other.input_buffers;
        serialized_buffer        = other.serialized_buffer;
        dump_build_input_buffers = other.dump_build_input_buffers;
        as_info                  = other.as_info;
        BLASes                   = other.BLASes;

        return *this;
    }

    struct DumpedBuildInputTriangleBuffer
    {
        DumpedBuildInputTriangleBuffer() = delete;

        DumpedBuildInputTriangleBuffer(const AccelerationStructureDumpResourcesContext::Triangles& triangles) :
            vertex_format(triangles.vertex_format), max_vertex(triangles.max_vertex),
            vertex_buffer_stride(triangles.vertex_buffer_stride),
            vertex_buffer(triangles.vertex_buffer, triangles.vertex_buffer_size), index_type(triangles.index_type),
            index_buffer(triangles.index_buffer, triangles.index_buffer_size),
            transform_buffer(triangles.transform_buffer, triangles.transform_buffer_size), range(triangles.range)
        {}

        VkFormat     vertex_format{ VK_FORMAT_UNDEFINED };
        uint32_t     max_vertex{ 0 };
        VkDeviceSize vertex_buffer_stride{ 0 };
        DumpedBuffer vertex_buffer;

        VkIndexType  index_type{ VK_INDEX_TYPE_NONE_KHR };
        DumpedBuffer index_buffer;

        DumpedBuffer transform_buffer;

        VkAccelerationStructureBuildRangeInfoKHR range;
    };

    struct DumpedBuildInputAABBBuffer
    {
        DumpedBuildInputAABBBuffer() = delete;

        DumpedBuildInputAABBBuffer(const AccelerationStructureDumpResourcesContext::AABBS& aabbs) :
            aabb_buffer(aabbs.buffer, aabbs.buffer_size), range(aabbs.range){};

        DumpedBuffer aabb_buffer;

        VkAccelerationStructureBuildRangeInfoKHR range;
    };

    struct DumpedBuildInputInstanceBuffer
    {
        DumpedBuildInputInstanceBuffer() = delete;
        DumpedBuildInputInstanceBuffer(const AccelerationStructureDumpResourcesContext::Instances& instance) :
            instance_buffer(instance.instance_buffer, static_cast<VkDeviceSize>(instance.instance_buffer_size))
        {}

        DumpedBuffer instance_buffer;
    };

    std::vector<std::variant<std::monostate,
                             DumpedBuildInputTriangleBuffer,
                             DumpedBuildInputAABBBuffer,
                             DumpedBuildInputInstanceBuffer>>
        input_buffers;

    const VulkanAccelerationStructureKHRInfo* as_info;
    bool                                      dump_build_input_buffers;
    DumpedBuffer                              serialized_buffer;

    // Used by TLASes
    std::vector<DumpedAccelerationStructure> BLASes;
};

struct DumpedResourceBase
{
    DumpedResourceBase() = default;

    DumpedResourceBase(DumpResourcesPipelineStage ps,
                       uint64_t                   bcb,
                       uint64_t                   cmd,
                       uint64_t                   qs,
                       Index                      sii,
                       uint64_t                   sicbi,
                       Index                      sci,
                       Index                      eccbi) :
        ppl_stage(ps),
        bcb_index(bcb), cmd_index(cmd), qs_index(qs), render_pass(UNDEFINED_INDEX), subpass(UNDEFINED_INDEX),
        submit_info_index(sii), submit_info_cmd_buf_index(sicbi), execute_cmds_index(sci),
        execute_cmds_cmd_buf_index(eccbi)
    {}

    DumpedResourceBase(DumpResourcesPipelineStage ps,
                       uint64_t                   bcb,
                       uint64_t                   cmd,
                       uint64_t                   qs,
                       uint64_t                   rp,
                       uint64_t                   sp,
                       Index                      sii,
                       uint64_t                   sicbi,
                       Index                      sci,
                       Index                      eccbi) :
        ppl_stage(ps),
        bcb_index(bcb), cmd_index(cmd), qs_index(qs), render_pass(rp), subpass(sp), submit_info_index(sii),
        submit_info_cmd_buf_index(sicbi), execute_cmds_index(sci), execute_cmds_cmd_buf_index(eccbi)
    {}

    DumpedResourceBase(const DumpedResourceBase& other, DumpResourceType t) : DumpedResourceBase(other) { type = t; }

    DumpResourceType type{ DumpResourceType::kNone };

    DumpResourcesPipelineStage ppl_stage{ DumpResourcesPipelineStage::kNone };

    // BeginCommandBuffer index
    Index bcb_index{ UNDEFINED_INDEX };

    // The command's index (vkCmdDraw, vkCmdDispatch, etc)
    Index cmd_index{ UNDEFINED_INDEX };

    // The QueueSubmit index
    Index qs_index{ UNDEFINED_INDEX };

    // Block index of the vkCmdBeginRenderPass/vkCmdBeginRendering in which this resource is dumped
    Index render_pass{ UNDEFINED_INDEX };

    // The sub pass index in which this resource is dumped
    Index subpass{ UNDEFINED_INDEX };

    // The submit info index from the queue submission
    Index submit_info_index{ UNDEFINED_INDEX };

    // The index of the command buffer in the pCommandBuffers from the submit info
    Index submit_info_cmd_buf_index{ UNDEFINED_INDEX };

    // The block index of the execute commands (only for secondaries)
    Index execute_cmds_index{ UNDEFINED_INDEX };

    // The index of the se secondary command buffer in the pCommandBuffers of execute commands (only for secondaries)
    Index execute_cmds_cmd_buf_index{ UNDEFINED_INDEX };
};

struct DumpedVertexIndexBuffer : DumpedResourceBase
{
    // Due to multiple member variable it's easy to forget seting some of them.
    // Deleting the default construct should help to ensure that variable are set
    DumpedVertexIndexBuffer() = delete;

    // For vertex buffers
    DumpedVertexIndexBuffer(const DumpedResourceBase& dumped_resource_base,
                            DumpResourceType          t,
                            uint32_t                  b,
                            VkBuffer                  buffer,
                            format::HandleId          id,
                            VkDeviceSize              s,
                            VkDeviceSize              o) :
        DumpedResourceBase(dumped_resource_base, t),
        buffer(buffer, id, o, s), binding(b)
    {
        GFXRECON_ASSERT(ppl_stage == DumpResourcesPipelineStage::kGraphics);
        GFXRECON_ASSERT(t == DumpResourceType::kVertex);
    }

    // For index buffers
    DumpedVertexIndexBuffer(const DumpedResourceBase& dumped_resource_base,
                            DumpResourceType          t,
                            VkIndexType               it,
                            VkBuffer                  buffer,
                            format::HandleId          id,
                            VkDeviceSize              s,
                            VkDeviceSize              o) :
        DumpedResourceBase(dumped_resource_base, t),
        buffer(buffer, id, o, s), index_type(it)
    {
        GFXRECON_ASSERT(ppl_stage == DumpResourcesPipelineStage::kGraphics);
        GFXRECON_ASSERT(t == DumpResourceType::kIndex);
    }

    DumpedBuffer buffer;

    // For vertex buffer attributes
    uint32_t binding{ 0 };

    // For index buffer
    VkIndexType index_type{ VK_INDEX_TYPE_NONE_KHR };
};

struct DumpedDescriptor : DumpedResourceBase
{
    // Due to multiple member variable it's easy to forget seting some of them.
    // Deleting the default construct should help to ensure that variable are set
    DumpedDescriptor() = delete;

    // The pipeline stage is taken from dumped_resource_base in all constructors

    // Buffer descriptors
    DumpedDescriptor(const DumpedResourceBase& dumped_resource_base,
                     DumpResourceType          t,
                     VkShaderStageFlags        ss,
                     VkDescriptorType          dt,
                     const DescriptorLocation& desc_tu,
                     VkBuffer                  buffer,
                     format::HandleId          id,
                     VkDeviceSize              offset,
                     VkDeviceSize              size) :
        DumpedResourceBase(dumped_resource_base, t),
        stages(ss), desc_type(dt), desc_tuple(desc_tu),
        dumped_resource(std::in_place_type<DumpedBuffer>, buffer, id, offset, size)
    {}

    // Inline uniform buffers
    DumpedDescriptor(const DumpedResourceBase& dumped_resource_base,
                     DumpResourceType          t,
                     VkShaderStageFlags        ss,
                     VkDescriptorType          dt,
                     const DescriptorLocation& desc_tu) :
        DumpedResourceBase(dumped_resource_base, t),
        stages(ss), desc_type(dt), desc_tuple(desc_tu), dumped_resource(std::in_place_type<DumpedBuffer>, 0)
    {}

    // Image descriptors
    DumpedDescriptor(const DumpedResourceBase& dumped_resource_base,
                     DumpResourceType          t,
                     VkShaderStageFlags        ss,
                     VkDescriptorType          dt,
                     const DescriptorLocation& desc_tu,
                     const VulkanImageInfo*    img_info,
                     ImageDumpResult           cd) :
        DumpedResourceBase(dumped_resource_base, t),
        stages(ss), desc_type(dt), desc_tuple(desc_tu), dumped_resource(std::in_place_type<DumpedImage>, img_info, cd)
    {}

    // Acceleration structures
    DumpedDescriptor(const DumpedResourceBase&                 dumped_resource_base,
                     DumpResourceType                          t,
                     VkShaderStageFlags                        ss,
                     VkDescriptorType                          dt,
                     const DescriptorLocation&                 desc_tu,
                     const VulkanAccelerationStructureKHRInfo* as_info,
                     bool                                      dbib) :
        DumpedResourceBase(dumped_resource_base, t),
        stages(ss), desc_type(dt), desc_tuple(desc_tu),
        dumped_resource(std::in_place_type<DumpedAccelerationStructure>, as_info, dbib)
    {}

    // The dumped resource
    std::variant<std::monostate, DumpedImage, DumpedBuffer, DumpedAccelerationStructure> dumped_resource;

    bool has_before{ false };

    // The dumped resource before the execution of the command.
    // Used only when --dump-resources-before-draw is used.
    std::variant<std::monostate, DumpedImage, DumpedBuffer> dumped_resource_before;

    VkShaderStageFlags stages{ VkShaderStageFlagBits(0) };

    VkDescriptorType   desc_type{ VK_DESCRIPTOR_TYPE_MAX_ENUM };
    DescriptorLocation desc_tuple;
};

struct DumpedRenderTarget : DumpedResourceBase
{
    // Due to multiple member variable it's easy to forget seting some of them.
    // Deleting the default construct should help to ensure that variable are set
    DumpedRenderTarget() = delete;

    DumpedRenderTarget(const DumpedResourceBase& base,
                       DumpResourceType          t,
                       uint32_t                  l,
                       bool                      before,
                       const VulkanImageInfo*    img_info,
                       ImageDumpResult           cd) :
        DumpedResourceBase(base, t),
        location(l), dumped_image(img_info, cd)
    {
        if (before)
        {
            dumped_image_before = DumpedImage(img_info, cd);
        }
    }

    // The dumped image resource
    DumpedImage dumped_image;

    // The dumped image resource before the execution of the command.
    // Used only when --dump-resources-before-draw is used.
    DumpedImage dumped_image_before;

    // The render target location
    uint32_t location{ 0 };
};

struct TransferedImageInfo
{
    TransferedImageInfo() = delete;

    TransferedImageInfo(const VulkanImageInfo& img_info, VkImageLayout l) : image_info(img_info), layout(l) {}

    TransferedImageInfo(const TransferedImageInfo& other) : image_info(other.image_info), layout(other.layout) {}

    const VulkanImageInfo image_info;
    VkImageLayout         layout;
};

// Which execution of a command was dumped, in the form the output json reports it
struct DumpedCommandLocation
{
    DumpedCommandLocation() = default;

    explicit DumpedCommandLocation(const DumpedResourceBase& location) { SetLocation(location); }

    uint64_t bcb_index{ 0 };
    uint64_t cmd_index{ 0 };
    uint64_t qs_index{ 0 };

    // The appearance of the command buffer in its vkQueueSubmit: (pSubmits index, index in that submit info's
    // pCommandBuffers). Not set for the meta commands of the state setup block, which are not part of a submission.
    std::optional<SubmitPosition> submit_position;

    // For a command recorded in a secondary command buffer: the block index of the vkCmdExecuteCommands that executed
    // it and the index of the secondary in that call's pCommandBuffers. execute_cmds_index is UNDEFINED_INDEX for a
    // command of the submitted command buffer itself.
    uint64_t execute_cmds_index{ UNDEFINED_INDEX };
    uint32_t execute_cmds_cmd_buf_index{ 0 };

    // Which execution of the command the dumped resources belong to
    void SetLocation(const DumpedResourceBase& location)
    {
        bcb_index = location.bcb_index;
        cmd_index = location.cmd_index;
        qs_index  = location.qs_index;

        // The state setup block has queue submit index 0
        if (location.qs_index != 0 && location.submit_info_index != UNDEFINED_INDEX &&
            location.submit_info_cmd_buf_index != UNDEFINED_INDEX)
        {
            submit_position = SubmitPosition(GFXRECON_NARROWING_CAST(uint32_t, location.submit_info_index),
                                             GFXRECON_NARROWING_CAST(uint32_t, location.submit_info_cmd_buf_index));
        }
        else
        {
            submit_position.reset();
        }

        execute_cmds_index         = location.execute_cmds_index;
        execute_cmds_cmd_buf_index = (location.execute_cmds_index != UNDEFINED_INDEX)
                                         ? GFXRECON_NARROWING_CAST(uint32_t, location.execute_cmds_cmd_buf_index)
                                         : 0;
    }
};

// A resource dumped by a "Resources" snapshot: a whole buffer, the requested subresources of an image or an
// acceleration structure, as it is right after the block of the snapshot.
struct DumpedSnapshotResource : DumpedResourceBase
{
    DumpedSnapshotResource() = delete;

    // Buffer
    DumpedSnapshotResource(const DumpedResourceBase& dumped_resource_base,
                           DumpResourceType          t,
                           VkBuffer                  buffer,
                           format::HandleId          id,
                           VkDeviceSize              size) :
        DumpedResourceBase(dumped_resource_base, t),
        capture_id(id), dumped_resource(std::in_place_type<DumpedBuffer>, buffer, id, 0, size)
    {
        GFXRECON_ASSERT(t == DumpResourceType::kSnapshotBuffer);
    }

    // Image. l is the layout the image is in when it is read.
    DumpedSnapshotResource(const DumpedResourceBase& dumped_resource_base,
                           DumpResourceType          t,
                           const VulkanImageInfo*    image_info,
                           ImageDumpResult           can_dump,
                           VkImageLayout             l) :
        DumpedResourceBase(dumped_resource_base, t),
        capture_id(image_info->capture_id), layout(l),
        dumped_resource(std::in_place_type<DumpedImage>, image_info, can_dump)
    {
        GFXRECON_ASSERT(t == DumpResourceType::kSnapshotImage);
    }

    // Acceleration structure
    DumpedSnapshotResource(const DumpedResourceBase&                 dumped_resource_base,
                           DumpResourceType                          t,
                           const VulkanAccelerationStructureKHRInfo* as_info,
                           bool                                      dump_input_buffers) :
        DumpedResourceBase(dumped_resource_base, t),
        capture_id(as_info->capture_id),
        dumped_resource(std::in_place_type<DumpedAccelerationStructure>, as_info, dump_input_buffers)
    {
        GFXRECON_ASSERT(t == DumpResourceType::kSnapshotAccelerationStructure);
    }

    // Capture ID of the buffer, image or acceleration structure
    format::HandleId capture_id{ format::kNullHandleId };

    // Images only
    VkImageLayout layout{ VK_IMAGE_LAYOUT_UNDEFINED };

    std::variant<std::monostate, DumpedBuffer, DumpedImage, DumpedAccelerationStructure> dumped_resource;
};

// A live resource that a "Resources" snapshot did not dump, and why
struct SkippedSnapshotResource
{
    enum class Type
    {
        kUnknown,
        kBuffer,
        kImage,
        kAccelerationStructure
    };

    format::HandleId capture_id{ format::kNullHandleId };
    Type             type{ Type::kUnknown };
    std::string      reason;
};

// What was dumped for a draw call, a dispatch, a trace rays command or a "Resources" snapshot. Transfer commands do
// not use this: what is dumped for one is stored with its parameters (TransferDumpingContext::TransferParams), a
// DumpedResourceBase included.
struct DumpedResourcesInfo : DumpedCommandLocation
{
    DumpedResourcesInfo() = default;

    std::vector<DumpedVertexIndexBuffer> dumped_vertex_index_buffers;
    std::vector<DumpedRenderTarget>      dumped_render_targets;

    // We need to keep references to inserted elements. Use a list instead of a vector
    std::list<DumpedDescriptor> dumped_descriptors;

    // What a "Resources" snapshot dumped, in the order it was dumped, and what it left out. A list, for the same
    // reason as the descriptors.
    std::list<DumpedSnapshotResource>    dumped_snapshot_resources;
    std::vector<SkippedSnapshotResource> skipped_snapshot_resources;

    void Reset()
    {
        dumped_vertex_index_buffers.clear();
        dumped_render_targets.clear();
        dumped_descriptors.clear();
        dumped_snapshot_resources.clear();
        skipped_snapshot_resources.clear();
    }
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_VULKAN_REPLAY_DUMP_RESOURCES_DELEGATE_DUMPED_RESOURCES_COMMON_H
