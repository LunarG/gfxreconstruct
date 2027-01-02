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

#ifndef GFXRECON_VULKAN_REPLAY_DUMP_RESOURCES_DELEGATE_H
#define GFXRECON_VULKAN_REPLAY_DUMP_RESOURCES_DELEGATE_H

#include "decode/vulkan_replay_dump_resources_draw_calls.h"
#include "decode/vulkan_replay_dump_resources_compute_ray_tracing.h"
#include "decode/vulkan_replay_dump_resources_transfer.h"
#include "decode/vulkan_replay_dump_resources_snapshot.h"
#include "decode/vulkan_replay_dump_resources_json.h"
#include "format/format.h"
#include "graphics/vulkan_injected_calls.h"
#include "util/compressor.h"
#include "util/logging.h"

#include <cstdint>
#include <limits>
#include <optional>
#include <variant>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// The command, or the "Resources" snapshot, a dump belongs to
using VulkanDelegateCommandParameters = std::variant<const DrawCallsDumpingContext::DrawCallParams*,
                                                     const DispatchTraceRaysDumpingContext::DispatchParams*,
                                                     const DispatchTraceRaysDumpingContext::TraceRaysParams*,
                                                     const TransferDumpingContext::TransferParams*,
                                                     const ResourcesSnapshotParams*>;

struct VulkanDelegateDumpDrawCallContext
{
    VulkanDelegateDumpDrawCallContext(DumpResourcesPipelineStage                     t,
                                      const graphics::VulkanInstanceTable*           it,
                                      const graphics::VulkanInjectedDeviceCalls&     dt,
                                      const DrawCallsDumpingContext::DrawCallParams* dc_params) :
        command_type(t),
        instance_table(it), device_table(dt), command_parameters(dc_params)
    {
        GFXRECON_ASSERT(t == DumpResourcesPipelineStage::kGraphics);
    }

    VulkanDelegateDumpDrawCallContext(DumpResourcesPipelineStage                             t,
                                      const graphics::VulkanInstanceTable*                   it,
                                      const graphics::VulkanInjectedDeviceCalls&             dt,
                                      const DispatchTraceRaysDumpingContext::DispatchParams* disp_params) :
        command_type(t),
        instance_table(it), device_table(dt), command_parameters(disp_params)
    {
        GFXRECON_ASSERT(t == DumpResourcesPipelineStage::kCompute);
    }

    VulkanDelegateDumpDrawCallContext(DumpResourcesPipelineStage                              t,
                                      const graphics::VulkanInstanceTable*                    it,
                                      const graphics::VulkanInjectedDeviceCalls&              dt,
                                      const DispatchTraceRaysDumpingContext::TraceRaysParams* tr_params) :
        command_type(t),
        instance_table(it), device_table(dt), command_parameters(tr_params)
    {
        GFXRECON_ASSERT(t == DumpResourcesPipelineStage::kRayTracing);
    }

    VulkanDelegateDumpDrawCallContext(DumpResourcesPipelineStage                    t,
                                      const graphics::VulkanInstanceTable*          it,
                                      const graphics::VulkanInjectedDeviceCalls&    dt,
                                      const TransferDumpingContext::TransferParams* tr_params) :
        command_type(t),
        instance_table(it), device_table(dt), command_parameters(tr_params)
    {
        GFXRECON_ASSERT(t == DumpResourcesPipelineStage::kTransfer);
    }

    // A "Resources" snapshot. Not a command, but its info is written out the same way.
    VulkanDelegateDumpDrawCallContext(DumpResourcesPipelineStage                 t,
                                      const graphics::VulkanInstanceTable*       it,
                                      const graphics::VulkanInjectedDeviceCalls& dt,
                                      const ResourcesSnapshotParams*             snapshot_params) :
        command_type(t),
        instance_table(it), device_table(dt), command_parameters(snapshot_params)
    {
        GFXRECON_ASSERT(t == DumpResourcesPipelineStage::kResources);
    }

    DumpResourcesPipelineStage           command_type;
    const graphics::VulkanInstanceTable* instance_table;
    graphics::VulkanInjectedDeviceCalls  device_table;

    VulkanDelegateCommandParameters command_parameters;
};

struct VulkanDelegateBufferDumpedData
{
    VulkanDelegateBufferDumpedData() = default;

    DumpedHostData data;
};

struct VulkanDelegateImageDumpedData
{
    VulkanDelegateImageDumpedData() = default;

    DumpedImageHostData data;
};

struct VulkanDelegateAccelerationStructureDumpedData
{
    VulkanDelegateAccelerationStructureDumpedData() = default;

    AccelerationStructureDumpedHostData data;
};

struct VulkanDelegateDumpedCopyBufferRegions
{
    DumpedCopyBufferRegionsHostData regions_data;
};

struct VulkanDelegateDumpedBuildAccelerationStructures
{
    std::vector<AccelerationStructureDumpedHostData> data;
};

struct VulkanDelegateDumpedCopyAccelerationStructure
{
    AccelerationStructureDumpedHostData data;
};

struct VulkanDelegateTransferCommandDumpedData
{
    std::variant<std::monostate,
                 VulkanDelegateBufferDumpedData,
                 VulkanDelegateImageDumpedData,
                 VulkanDelegateDumpedCopyBufferRegions,
                 VulkanDelegateDumpedBuildAccelerationStructures,
                 VulkanDelegateDumpedCopyAccelerationStructure>
        dumped_data;
};

struct VulkanDelegateDumpResourceContext
{
    VulkanDelegateDumpResourceContext() = delete;

    VulkanDelegateDumpResourceContext(const graphics::VulkanInstanceTable*       it,
                                      const graphics::VulkanInjectedDeviceCalls& dt,
                                      const util::Compressor*                    c  = nullptr,
                                      bool                                       bc = false) :
        instance_table(it),
        device_table(dt), compressor(c), before_command(bc), dumped_resource(nullptr)
    {}

    const graphics::VulkanInstanceTable* instance_table;
    graphics::VulkanInjectedDeviceCalls  device_table;

    const util::Compressor* compressor;
    bool                    before_command;

    DumpedResourceBase* dumped_resource;

    // The command the resource belongs to, which its file meta describes. Unset holds a null pointer.
    VulkanDelegateCommandParameters command_parameters;

    // Used only by transfer commands, for which dumped_resource does no more than identify the command: the
    // parameters of the command, which is also where the delegate notes the files it dumps. The same object
    // command_parameters refers to, which is const there.
    TransferDumpingContext::TransferParams* transfer_params{ nullptr };

    std::variant<std::monostate,
                 VulkanDelegateBufferDumpedData,
                 VulkanDelegateImageDumpedData,
                 VulkanDelegateAccelerationStructureDumpedData,
                 VulkanDelegateTransferCommandDumpedData>
        dumped_data;

    VulkanDelegateDumpResourceContext& operator=(const VulkanDelegateDumpDrawCallContext& draw_call_info)
    {
        instance_table = draw_call_info.instance_table;
        device_table   = draw_call_info.device_table;
        return *this;
    }
};

class VulkanDumpResourcesDelegate
{
  public:
    VulkanDumpResourcesDelegate(const VulkanReplayOptions& options) {}
    virtual ~VulkanDumpResourcesDelegate() {}

    virtual bool Open()                                                                    = 0;
    virtual void DumpDrawCallInfo(const VulkanDelegateDumpDrawCallContext& draw_call_info) = 0;
    virtual void DumpStart()                                                               = 0;
    virtual bool DumpResource(const VulkanDelegateDumpResourceContext& delegate_context)   = 0;
    virtual void DumpEnd()                                                                 = 0;
    virtual void Close()                                                                   = 0;
};

class DefaultVulkanDumpResourcesDelegate : public VulkanDumpResourcesDelegate
{
  public:
    DefaultVulkanDumpResourcesDelegate(const VulkanReplayOptions& options, CommonObjectInfoTable& object_info_table) :
        VulkanDumpResourcesDelegate(options), dump_json_(options), options_(options),
        top_level_command_options_(GetCommandDumpingOptions(options)), object_info_table_(object_info_table)
    {}
    virtual ~DefaultVulkanDumpResourcesDelegate() {}

    virtual bool Open() override
    {
        return dump_json_.Open(
            options_.capture_filename, options_.dump_resources_output_dir, { { "producer", "dumpResources" } });
    }

    virtual void DumpDrawCallInfo(const VulkanDelegateDumpDrawCallContext& draw_call_info) override;

    virtual void DumpStart() override { dump_json_.BlockStart(); }

    virtual bool DumpResource(const VulkanDelegateDumpResourceContext& delegate_context) override;

    virtual void DumpEnd() override { dump_json_.BlockEnd(); }

    virtual void Close() override { dump_json_.Close(); }

  private:
    using TransferParams = TransferDumpingContext::TransferParams;

    // Images
    bool DumpImageToFile(const VulkanDelegateDumpResourceContext& delegate_context);

    bool DumpImageToFile(DumpedResourceBase*                    dumped_resource,
                         DumpedImage&                           dumped_image,
                         const DumpedImageHostData&             image_dumped_data,
                         bool                                   before_command,
                         const util::Compressor*                compressor,
                         const VulkanDelegateCommandParameters& command_parameters);

    void HashDumpedResourceBase(uint64_t& seed, const DumpedResourceBase& dumped_resource) const;

    static constexpr uint32_t NO_INDEX = std::numeric_limits<uint32_t>::max();

    std::string GenerateBufferFilename(const DumpedResourceBase& dumped_resource,
                                       bool                      before_command,
                                       uint32_t                  region_index    = NO_INDEX,
                                       const TransferParams*     transfer_params = nullptr) const;

    std::string GenerateImageFilename(const DumpedResourceBase& dumped_resource,
                                      DumpedImageFormat         output_image_format,
                                      VkImageAspectFlagBits     aspect,
                                      uint32_t                  mip_level,
                                      uint32_t                  layer,
                                      uint32_t                  depth,
                                      bool                      before_command,
                                      const TransferParams*     transfer_params = nullptr) const;

    enum class AccelerationStructureDumpedBufferType
    {
        kInstance,
        kVertex,
        kIndex,
        kAABB,
        kTransform,
        kSerializedBlas,
        kSerializedTlas
    };

    // Where a file sits in a dumped acceleration structure
    struct AccelerationStructureFile
    {
        AccelerationStructureDumpedBufferType type;
        uint32_t                              blas;  // Index in the TLAS's BLASes, or NO_INDEX
        uint32_t                              input; // Index in the build inputs, or NO_INDEX
    };

    // The command, resource and side that produced a dumped file, from which its remote meta is built
    struct DumpedFileInfo
    {
        VulkanDelegateCommandParameters          command_parameters;
        const DumpedResourceBase*                resource;
        bool                                     before_command;
        uint32_t                                 index; // Subresource, region or build on its side, or NO_INDEX
        std::optional<AccelerationStructureFile> as_file{};

        DumpedFileInfo WithASFile(const AccelerationStructureFile& file) const
        {
            DumpedFileInfo file_info = *this;
            file_info.as_file        = file;
            return file_info;
        }
    };

    // Buffers
    bool DumpBufferToFile(const VulkanDelegateDumpResourceContext& delegate_context);

    bool DumpBufferToFile(DumpedBuffer&           dumped_buffer,
                          const std::string&      filename,
                          const DumpedHostData&   data,
                          const util::Compressor* compressor,
                          const DumpedFileInfo&   file_info);

    // Remote file meta (see docs/remote_protocol.md): the command's header and the chain of elements down to the file,
    // built by the dr.json element builders
    nlohmann::ordered_json GenerateFileMeta(const DumpedFileInfo& file_info);

    // Acceleration structures
    bool DumpAccelerationStructureToFile(const VulkanDelegateDumpResourceContext& delegate_context);

    // as_root gives the command, resource and side; each file adds its place in the structure
    bool DumpTLASToFile(const DumpedFileInfo&                      as_root,
                        DumpedAccelerationStructure&               dumped_tlas,
                        const AccelerationStructureDumpedHostData& dumped_tlas_data,
                        const util::Compressor*                    compressor);

    // blas is the BLAS's index in the TLAS being dumped, or NO_INDEX
    bool DumpBLASToFile(const DumpedFileInfo&                      as_root,
                        uint32_t                                   blas,
                        DumpedAccelerationStructure&               dumped_blas,
                        const AccelerationStructureDumpedHostData& dumped_blas_data,
                        const util::Compressor*                    compressor);

    std::string GenerateASDumpedBufferFilename(const DumpedResourceBase&             resource_info,
                                               format::HandleId                      handle_id,
                                               AccelerationStructureDumpedBufferType type,
                                               bool                                  before_command,
                                               uint32_t buffer_index = std::numeric_limits<uint32_t>::max());

    // Transfer
    bool DumpTransferCommandToFile(const VulkanDelegateDumpResourceContext& delegate_context);

    // A buffer, image or acceleration structure of a "Resources" snapshot
    bool DumpSnapshotResourceToFile(const VulkanDelegateDumpResourceContext& delegate_context);

    void GenerateOutputJsonTransferImage(nlohmann::ordered_json&    json_entry,
                                         const TransferedImageInfo& transf_img_info);

    // Json generators
    void GenerateOutputJsonDrawCallInfo(const VulkanDelegateDumpDrawCallContext& draw_call_info);

    void GenerateDrawCallEntry(const DrawCallsDumpingContext::DrawCallParams& dc_params,
                               nlohmann::ordered_json&                        draw_call_entry);

    // The chain from a draw call's entry down to the file
    void InsertDrawCallFile(const DrawCallsDumpingContext::DrawCallParams& dc_params,
                            nlohmann::ordered_json&                        draw_call_entry,
                            const DumpedFileInfo&                          file_info);

    // Element builders, shared by the dr.json entries and the file meta
    void GenerateDrawCallHeader(const DrawCallsDumpingContext::DrawCallParams& dc_params,
                                nlohmann::ordered_json&                        draw_call_entry);

    // Left out of file meta: indirect arguments are read back only after the "before" files are written
    void GenerateDrawCallArguments(const DrawCallsDumpingContext::DrawCallParams& dc_params,
                                   nlohmann::ordered_json&                        params_entry);

    void
    GenerateRenderTargetJson(const DumpedRenderTarget& rt, const DumpedImage& image, nlohmann::ordered_json& rt_entry);

    void GenerateVertexInputLayoutJson(const DrawCallsDumpingContext::DrawCallParams& dc_params,
                                       nlohmann::ordered_json&                        draw_call_entry);

    void GenerateVertexIndexBufferJson(const DumpedVertexIndexBuffer& vib, nlohmann::ordered_json& vib_entry);

    void GenerateDescriptorJson(const DumpedDescriptor& desc, nlohmann::ordered_json& desc_entry);

    void GenerateDescriptorImageJson(const DumpedImage& image, nlohmann::ordered_json& desc_entry);

    // The subresource and the keys of the file one side wrote for it
    void InsertImageSubresourceFile(nlohmann::ordered_json& subresource_entry,
                                    const DumpedImage&      image,
                                    uint32_t                subresource,
                                    bool                    before_command);

    void InsertBufferFile(nlohmann::ordered_json& entry, const DumpedBuffer& buffer, bool before_command);

    // The file's descriptor, under every stage that uses it
    void InsertDescriptorFile(nlohmann::ordered_json& command_entry, const DumpedFileInfo& file_info);

    void GenerateOutputJsonDispatchInfo(const VulkanDelegateDumpDrawCallContext& draw_call_info);

    void GenerateDispatchEntry(const DispatchTraceRaysDumpingContext::DispatchParams& disp_params,
                               nlohmann::ordered_json&                                dispatch_entry);

    void GenerateDispatchHeader(const DispatchTraceRaysDumpingContext::DispatchParams& disp_params,
                                nlohmann::ordered_json&                                dispatch_entry);

    void GenerateDispatchArguments(const DispatchTraceRaysDumpingContext::DispatchParams& disp_params,
                                   nlohmann::ordered_json&                                params_entry);

    void GenerateOutputJsonTraceRaysIndex(const VulkanDelegateDumpDrawCallContext& draw_call_info);

    void GenerateTraceRaysEntry(const DispatchTraceRaysDumpingContext::TraceRaysParams& tr_params,
                                nlohmann::ordered_json&                                 tr_entry);

    void GenerateTraceRaysHeader(const DispatchTraceRaysDumpingContext::TraceRaysParams& tr_params,
                                 nlohmann::ordered_json&                                 tr_entry);

    void GenerateTraceRaysArguments(const DispatchTraceRaysDumpingContext::TraceRaysParams& tr_params,
                                    nlohmann::ordered_json&                                 params_entry);

    void GenerateOutputJsonTransferInfo(const VulkanDelegateDumpDrawCallContext& draw_call_info);

    void GenerateTransferEntry(const TransferParams& transfer_cmd_params, nlohmann::ordered_json& transfer_entry);

    // The chain from a transfer command's parameters down to the file
    void InsertTransferFile(nlohmann::ordered_json& params_entry, const DumpedFileInfo& file_info);

    void GenerateTransferHeader(const TransferParams& transfer_cmd_params, nlohmann::ordered_json& transfer_entry);

    // A transfer command's parameters, without the files. Regions are included where they name no file.
    void GenerateCopyBufferJson(const TransferParams::CopyBuffer& copy_buffer, nlohmann::ordered_json& json_entry);

    void GenerateCopyBufferToImageJson(const TransferParams::CopyBufferToImage& copy_buffer_to_image,
                                       nlohmann::ordered_json&                  json_entry);

    void GenerateCopyImageJson(const TransferParams::CopyImage& copy_image, nlohmann::ordered_json& json_entry);

    void GenerateCopyImageToBufferJson(const TransferParams::CopyImageToBuffer& copy_image_to_buffer,
                                       nlohmann::ordered_json&                  json_entry);

    void GenerateBlitImageJson(const TransferParams::BlitImage& blit_image, nlohmann::ordered_json& json_entry);

    void InsertTransferImageSubresourcesJson(nlohmann::ordered_json& subresources_entry,
                                             const DumpedImage&      image,
                                             const DumpedImage*      image_before);

    void GenerateOutputJsonResourcesInfo(const VulkanDelegateDumpDrawCallContext& draw_call_info);

    void GenerateResourcesHeader(const ResourcesSnapshotParams& snapshot_params,
                                 nlohmann::ordered_json&        snapshot_entry);

    // The chain from a snapshot's entry down to the file
    void InsertSnapshotFile(nlohmann::ordered_json& snapshot_entry, const DumpedFileInfo& file_info);

    // A snapshot's image, without the files
    void GenerateSnapshotImageJson(const DumpedSnapshotResource& resource,
                                   const DumpedImage&            image,
                                   nlohmann::ordered_json&       image_entry);

    // One for each transfer command. Everything about the command is in its parameters: what it was called with and
    // the files that were dumped for it.
    void GenerateOutputJsonInitBufferCommand(const TransferParams::InitBufferMetaCommand& init_buffer,
                                             nlohmann::ordered_json&                      json_entry);

    void GenerateOutputJsonInitImageCommand(const TransferParams::InitImageMetaCommand& init_image,
                                            nlohmann::ordered_json&                     json_entry);

    void GenerateOutputJsonCopyBufferCommand(const TransferParams::CopyBuffer& copy_buffer,
                                             nlohmann::ordered_json&           json_entry);

    void GenerateOutputJsonCopyBufferToImageCommand(const TransferParams::CopyBufferToImage& copy_buffer_to_image,
                                                    nlohmann::ordered_json&                  json_entry);

    void GenerateOutputJsonCopyImageCommand(const TransferParams::CopyImage& copy_image,
                                            nlohmann::ordered_json&          json_entry);

    void GenerateOutputJsonCopyImageToBufferCommand(const TransferParams::CopyImageToBuffer& copy_image_to_buffer,
                                                    nlohmann::ordered_json&                  json_entry);

    void GenerateOutputJsonBlitImageCommand(const TransferParams::BlitImage& blit_image,
                                            nlohmann::ordered_json&          json_entry);

    // The acceleration structure commands have a second set of parameters with --dump-resources-before, for what
    // their destinations held before the command. Null without it.
    void GenerateOutputJsonBuildAccelerationStructuresCommand(
        const TransferParams::BuildAccelerationStructure& build_as,
        const TransferParams::BuildAccelerationStructure* build_as_before,
        nlohmann::ordered_json&                           json_entry);

    void
    GenerateOutputJsonCopyAccelerationStructureCommand(const TransferParams::CopyAccelerationStructure& copy_as,
                                                       const TransferParams::CopyAccelerationStructure* copy_as_before,
                                                       nlohmann::ordered_json&                          json_entry);

    void GenerateDescriptorsJsonInfo(nlohmann::ordered_json&    dispatch_json_entry,
                                     const DumpedResourcesInfo& dumped_resources);

    void GenerateTLASJsonInfo(nlohmann::ordered_json&            dispatch_json_entry,
                              const DumpedAccelerationStructure& dumped_as);

    void GenerateBLASJsonInfo(nlohmann::ordered_json&            dispatch_json_entry,
                              const DumpedAccelerationStructure& dumped_as);

    // The content of an acceleration structure of either type
    void GenerateAccelerationStructureJsonInfo(nlohmann::ordered_json&            as_json_entry,
                                               const DumpedAccelerationStructure& dumped_as);

    void InsertTLASInstanceFile(nlohmann::ordered_json&            instance_entry,
                                const DumpedAccelerationStructure& dumped_tlas,
                                uint32_t                           input);

    // The input's build range and its buffer of the given type
    void InsertBLASInputFile(nlohmann::ordered_json&               input_entry,
                             const DumpedAccelerationStructure&    dumped_blas,
                             uint32_t                              input,
                             AccelerationStructureDumpedBufferType type);

    // The chain from an acceleration structure's content down to the file
    void InsertAccelerationStructureFile(nlohmann::ordered_json&            as_entry,
                                         const DumpedAccelerationStructure& dumped_as,
                                         const AccelerationStructureFile&   file);

    // Inserts the options a command, or a snapshot, was dumped with in its header. Nothing is inserted for a command
    // that was dumped with the top-level options, which are in the header of the file.
    void InsertCommandOptions(nlohmann::ordered_json&            command_entry,
                              const DumpResourcesCommandOptions& command_options);

    VulkanReplayDumpResourcesJson dump_json_;
    const VulkanReplayOptions&    options_;

    // The options of a command with no DumpingOptions of its own
    const DumpResourcesCommandOptions top_level_command_options_;

    CommonObjectInfoTable& object_info_table_;
};

GFXRECON_END_NAMESPACE(gfxrecon)
GFXRECON_END_NAMESPACE(decode)

#endif /* GFXRECON_VULKAN_REPLAY_DUMP_RESOURCES_DELEGATE_H */
