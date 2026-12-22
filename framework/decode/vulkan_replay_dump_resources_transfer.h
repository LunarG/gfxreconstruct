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

#ifndef GFXRECON_GENERATED_VULKAN_REPLAY_DUMP_RESOURCES_TRANSFER_H
#define GFXRECON_GENERATED_VULKAN_REPLAY_DUMP_RESOURCES_TRANSFER_H

#include "decode/api_decoder.h"
#include "decode/common_object_info_table.h"
#include "decode/vulkan_object_info.h"
#include "decode/vulkan_replay_dump_resources_common.h"
#include "decode/vulkan_replay_dump_resources_delegate_dumped_resources.h"
#include "decode/vulkan_replay_options.h"
#include "format/format.h"
#include "generated/generated_vulkan_dispatch_table.h"
#include "graphics/vulkan_injected_calls.h"
#include "util/defines.h"
#include "util/logging.h"

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <utility>
#include <variant>
#include <vector>
#include <vulkan/vulkan_core.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// Defined in vulkan_replay_dump_resources_delegate.h
struct VulkanDelegateDumpResourceContext;

// This class handles the context related to dumping the destinations of transfer commands.
//
// It owns the transfer slots of the DumpingContextWindows of its (BeginCommandBuffer, QueueSubmit) pair. While the
// command buffer is recorded it notes the parameters of each target command and closes the window there. Once the
// windows have executed a window it dumps the destination of the command straight from the original buffer or image,
// which at that moment holds exactly the state after (or, with --dump-resources-before, before) the command. Buffers
// and images are never copied.
//
// The transfer meta commands of the state setup section have no command buffer. They are handled by
// StateSetupTransferDumpingContext.
class TransferDumpingContext : public DumpingContextBase
{
  public:
    // replaced_acceleration_structures_context holds, while an acceleration structure command is replayed, the
    // entries of acceleration_structures_context that the command replaced.
    TransferDumpingContext(std::shared_ptr<DumpingContextWindows>            windows,
                           decode::Index                                     bcb_index,
                           decode::Index                                     qs_index,
                           CommonObjectInfoTable&                            object_info_table,
                           const VulkanReplayOptions&                        options,
                           VulkanDumpResourcesDelegate&                      delegate,
                           const util::Compressor*                           compressor,
                           const DumpResourcesAccelerationStructuresContext& acceleration_structures_context,
                           const DumpResourcesAccelerationStructuresContext& replaced_acceleration_structures_context,
                           const VulkanPerDeviceContexts&                    device_contexts);

    ~TransferDumpingContext() { Release(); }

    VkResult BeginCommandBuffer(const VulkanCommandBufferInfo*             orig_cmd_buf_info,
                                const graphics::VulkanInjectedDeviceCalls& dev_table,
                                const graphics::VulkanInstanceTable*       inst_table) override;

    // This context does not record the transfer commands: VulkanReplayDumpResourcesBase records every one of them
    // into the clone taking work. It only brackets the ones it dumps. Before*() is called right before the command is
    // recorded and After*() right after; they do nothing for a command that is not dumped.
    //
    // Before*(): stores the command's parameters, then with --dump-resources-before closes the window that ends
    //            right before the command.
    // After*(): closes the window that ends with the command.
    void BeforeCopyBuffer(Index                   index,
                          const VulkanBufferInfo* srcBuffer,
                          const VulkanBufferInfo* dstBuffer,
                          uint32_t                regionCount,
                          const VkBufferCopy*     pRegions);

    void BeforeCopyBuffer2(Index index, StructPointerDecoder<Decoded_VkCopyBufferInfo2>* pCopyBufferInfo);

    void BeforeCopyBufferToImage(Index                    index,
                                 const VulkanBufferInfo*  srcBuffer,
                                 const VulkanImageInfo*   dstImage,
                                 VkImageLayout            dstImageLayout,
                                 uint32_t                 regionCount,
                                 const VkBufferImageCopy* pRegions);

    void BeforeCopyBufferToImage2(Index                                                   index,
                                  StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2>* pCopyBufferToImageInfo);

    void BeforeCopyImage(Index                  index,
                         const VulkanImageInfo* srcImage,
                         VkImageLayout          srcImageLayout,
                         const VulkanImageInfo* dstImage,
                         VkImageLayout          dstImageLayout,
                         uint32_t               regionCount,
                         const VkImageCopy*     pRegions);

    void BeforeCopyImage2(Index index, StructPointerDecoder<Decoded_VkCopyImageInfo2>* pCopyImageInfo);

    void BeforeCopyImageToBuffer(Index                    index,
                                 const VulkanImageInfo*   srcImage,
                                 VkImageLayout            srcImageLayout,
                                 const VulkanBufferInfo*  dstBuffer,
                                 uint32_t                 regionCount,
                                 const VkBufferImageCopy* pRegions);

    void BeforeCopyImageToBuffer2(Index                                                   index,
                                  StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2>* pCopyImageToBufferInfo);

    void BeforeBlitImage(Index                  index,
                         const VulkanImageInfo* srcImage,
                         VkImageLayout          srcImageLayout,
                         const VulkanImageInfo* dstImage,
                         VkImageLayout          dstImageLayout,
                         uint32_t               regionCount,
                         const VkImageBlit*     pRegions,
                         VkFilter               filter);

    void BeforeBlitImage2(Index index, StructPointerDecoder<Decoded_VkBlitImageInfo2>* pBlitImageInfo);

    // For the commands above
    void AfterTransfer(Index index);

    // The acceleration structure commands. The destination is read as it is too (serialized), but it is dumped
    // together with the buffers it was built from, which the application can reuse right after the command. So:
    //
    // Before*(): with --dump-resources-before, keeps what the destination was built from before the command: the
    //            entry that the command replaced in the context of acceleration structures shared by all dumping
    //            contexts.
    // After*():  a build copies its input buffers, into the clone that has just taken the build. A copy keeps the
    //            new entry of the destination. Then closes the window that ends with the command.
    void BeforeBuildAccelerationStructures(
        Index                                                                      index,
        uint32_t                                                                   infoCount,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos);

    void AfterBuildAccelerationStructures(
        Index                                                                      index,
        uint32_t                                                                   infoCount,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos);

    void BeforeCopyAccelerationStructure(Index                                                             index,
                                         StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* pInfo);

    void AfterCopyAccelerationStructure(Index                                                             index,
                                        StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR>* pInfo);

    // True when the command with the given block index is the next one this context dumps
    bool MustDumpTransfer(Index index) const;

    void Release();

    // DumpingContextBase
    VkResult DumpSlot(const WindowSlot& slot,
                      size_t            window_index,
                      VkQueue           queue,
                      Index             submit_info_index,
                      Index             submit_info_cmd_buf_index) override;

    void ResetDumpedResources() override;

    void PrepareSecondary(DumpingContextBase& secondary_owner) override;

    void ExecuteSecondarySlot(DumpingContextBase& secondary_owner,
                              const WindowSlot&   secondary_slot,
                              Index               execute_cmd_index,
                              Index               command_buffer_execute_index) override;

    static const char* TransferCommandTypeToStr(DumpResourceType type)
    {
        switch (type)
        {
            case DumpResourceType::kInitBufferMetaCommand:
                return "InitBufferMetaCommand";
            case DumpResourceType::kInitImageMetaCommand:
                return "InitImageMetaCommand";
            case DumpResourceType::kCopyBuffer:
                return "vkCmdCopyBuffer";
            case DumpResourceType::kCopyBufferToImage:
                return "vkCmdCopyBufferToImage";
            case DumpResourceType::kCopyImage:
                return "vkCmdCopyImage";
            case DumpResourceType::kCopyImageToBuffer:
                return "vkCmdCopyImageToBuffer";
            case DumpResourceType::kBlitImage:
                return "vkCmdBlitImage";
            case DumpResourceType::kBuildAccelerationStructure:
                return "vkCmdBuildAccelerationStructures";
            case DumpResourceType::kCopyAccelerationStructure:
                return "vkCmdCopyAccelerationStructure";

            default:
                GFXRECON_LOG_ERROR("%s(): Unrecognized transfer command type (%d)", __func__, static_cast<int>(type));
                GFXRECON_ASSERT(0);
                return "XXX";
        }
    }

    struct TransferParams
    {
        struct TransferParamsBase
        {
            TransferParamsBase(DumpResourceType t, bool hb, const VulkanDeviceInfo* pdi) :
                parent_device_info_(pdi), has_before_command(hb), dumped_command(DumpedResourceBase(), t)
            {}

            virtual ~TransferParamsBase() {}

            const VulkanDeviceInfo* parent_device_info_;
            bool                    has_before_command;
            DumpedResourceBase      dumped_command;
        };

        // kInitBufferCommand
        struct InitBufferMetaCommand : TransferParamsBase
        {
            InitBufferMetaCommand() = delete;

            InitBufferMetaCommand(DumpResourceType        t,
                                  bool                    hb,
                                  const VulkanDeviceInfo* pdi,
                                  format::HandleId        b,
                                  const uint8_t*          d_p,
                                  uint64_t                size) :
                TransferParamsBase(t, hb, pdi),
                dst_buffer(b), data(d_p, d_p + size), dumped_buffer(size)
            {}

            format::HandleId dst_buffer;
            DumpedHostData   data;

            // The file the data was dumped to
            DumpedBuffer dumped_buffer;
        };

        // kInitImageCommand
        struct InitImageMetaCommand : TransferParamsBase
        {
            InitImageMetaCommand() = delete;

            InitImageMetaCommand(DumpResourceType        t,
                                 bool                    hb,
                                 const VulkanDeviceInfo* pdi,
                                 const VulkanImageInfo&  ii,
                                 VkImageAspectFlagBits   a,
                                 VkImageLayout           l) :
                TransferParamsBase(t, hb, pdi),
                dst_image(ii, l), aspect(a), dumped_image(&dst_image.image_info, ImageDumpResult::kCanDump)
            {}

            // The image as it was when the command was replayed, and the layout the command left it in. The image
            // itself is read at the end of the state setup section.
            TransferedImageInfo   dst_image;
            VkImageAspectFlagBits aspect;

            // The files the image was dumped to. It refers to dst_image.
            DumpedImage dumped_image;
        };

        // CmdCopyBuffer
        struct CopyBuffer : TransferParamsBase
        {
            CopyBuffer() = delete;

            CopyBuffer(DumpResourceType        t,
                       bool                    hb,
                       const VulkanDeviceInfo* pdi,
                       format::HandleId        s,
                       const VulkanBufferInfo& d) :
                TransferParamsBase(t, hb, pdi),
                src_buffer(s), dst_buffer(d.capture_id), dst_buffer_handle(d.handle)
            {}

            struct CopiedRegion
            {
                CopiedRegion() = delete;
                explicit CopiedRegion(const VkBufferCopy& r) : region(r) {}

                VkBufferCopy region;

                // The file this region of the destination was dumped to, once the window of the command has executed
                DumpedBuffer dumped_buffer;

                // The same for the window that ends right before the command. Used only with --dump-resources-before.
                DumpedBuffer dumped_buffer_before;
            };

            format::HandleId src_buffer;
            format::HandleId dst_buffer;

            // The destination. Each region of it is read once the window of the command has executed.
            VkBuffer dst_buffer_handle;

            std::vector<CopiedRegion> regions;
        };

        // CmdCopyBufferToImage
        struct CopyBufferToImage : TransferParamsBase
        {
            CopyBufferToImage() = delete;

            CopyBufferToImage(DumpResourceType        t,
                              bool                    hb,
                              const VulkanDeviceInfo* pdi,
                              format::HandleId        sb,
                              VkImageLayout           dil,
                              const VulkanImageInfo&  ii) :
                TransferParamsBase(t, hb, pdi),
                src_buffer(sb), dst_image(ii, dil)
            {}

            format::HandleId src_buffer;

            // The destination and the layout the command expects it in. It is read once the window of the command has
            // executed.
            TransferedImageInfo dst_image;

            std::vector<VkBufferImageCopy> regions;

            // The files the destination was dumped to once the window of the command has executed. It refers to
            // dst_image.
            DumpedImage dumped_image{};

            // The same for the window that ends right before the command. Used only with --dump-resources-before.
            DumpedImage dumped_image_before{};
        };

        // CmdCopyImage
        struct CopyImage : TransferParamsBase
        {
            CopyImage() = delete;

            CopyImage(DumpResourceType        t,
                      bool                    hb,
                      const VulkanDeviceInfo* pdi,
                      const VulkanImageInfo&  si,
                      VkImageLayout           sl,
                      const VulkanImageInfo&  di,
                      VkImageLayout           dl) :
                TransferParamsBase(t, hb, pdi),
                src_image(si, sl), dst_image(di, dl)
            {}

            TransferedImageInfo src_image;

            // The destination and the layout the command expects it in. It is read once the window of the command has
            // executed.
            TransferedImageInfo dst_image;

            std::vector<VkImageCopy> regions;

            // The files the destination was dumped to once the window of the command has executed. It refers to
            // dst_image.
            DumpedImage dumped_image{};

            // The same for the window that ends right before the command. Used only with --dump-resources-before.
            DumpedImage dumped_image_before{};
        };

        // CmdCopyImageToBuffer
        struct CopyImageToBuffer : TransferParamsBase
        {
            CopyImageToBuffer() = delete;

            CopyImageToBuffer(DumpResourceType        t,
                              bool                    hb,
                              const VulkanDeviceInfo* pdi,
                              const VulkanImageInfo&  si,
                              VkImageLayout           sl,
                              const VulkanBufferInfo& d) :
                TransferParamsBase(t, hb, pdi),
                src_image(si, sl), dst_buffer(d.capture_id), dst_buffer_handle(d.handle)
            {}

            struct CopiedRegion
            {
                CopiedRegion() = delete;
                CopiedRegion(const VkBufferImageCopy& r, VkDeviceSize s) : region(r), size(s) {}

                VkBufferImageCopy region;

                // How many bytes of the destination buffer the region covers, starting at region.bufferOffset
                VkDeviceSize size;

                // The file these bytes of the destination were dumped to, once the window of the command has executed
                DumpedBuffer dumped_buffer;

                // The same for the window that ends right before the command. Used only with --dump-resources-before.
                DumpedBuffer dumped_buffer_before;
            };

            TransferedImageInfo src_image;
            format::HandleId    dst_buffer;

            // The destination. Each region of it is read once the window of the command has executed.
            VkBuffer dst_buffer_handle;

            std::vector<CopiedRegion> regions;
        };

        // CmdBlitImage
        struct BlitImage : TransferParamsBase
        {
            BlitImage() = delete;

            BlitImage(DumpResourceType        t,
                      bool                    hb,
                      const VulkanDeviceInfo* pdi,
                      const VulkanImageInfo&  si,
                      VkImageLayout           sl,
                      const VulkanImageInfo&  di,
                      VkImageLayout           dl,
                      VkFilter                f) :
                TransferParamsBase(t, hb, pdi),
                src_image(si, sl), dst_image(di, dl), filter(f)
            {}

            TransferedImageInfo src_image;

            // The destination and the layout the command expects it in. It is read once the window of the command has
            // executed.
            TransferedImageInfo dst_image;

            VkFilter filter;

            std::vector<VkImageBlit> regions;

            // The files the destination was dumped to once the window of the command has executed. It refers to
            // dst_image.
            DumpedImage dumped_image{};

            // The same for the window that ends right before the command. Used only with --dump-resources-before.
            DumpedImage dumped_image_before{};
        };

        // The destination of an acceleration structure command and what it is dumped with. Despite the name, kept from
        // when the destination was cloned, nothing of the acceleration structure itself is copied.
        struct CopiedAccelerationStructure
        {
            CopiedAccelerationStructure() = delete;

            explicit CopiedAccelerationStructure(const VulkanAccelerationStructureKHRInfo* asi) : as_info(asi)
            {
                GFXRECON_ASSERT(asi != nullptr);
            }

            // The application's acceleration structure. It is serialized as it is once the window of the command (or
            // the one that ends right before the command) has executed.
            const VulkanAccelerationStructureKHRInfo* as_info;

            // What the acceleration structure is built from at that point: copies of the build input buffers and,
            // once it is dumped, the serialized acceleration structure. It refers to as_info. Either a context of
            // this command's own, or the entry of the acceleration structure in the context shared by all dumping
            // contexts (DumpResourcesAccelerationStructuresContext), kept alive from here after the next build or
            // copy replaces it there. Null when there is nothing to dump.
            std::shared_ptr<AccelerationStructureDumpResourcesContext> as_context;

            // The files the acceleration structure, and what it is built from, were dumped to. Empty until it is
            // dumped, and when there is nothing to dump.
            std::optional<DumpedAccelerationStructure> dumped_as;
        };

        // CmdBuildAccelerationStructuresKHR
        struct BuildAccelerationStructure : TransferParamsBase
        {
            BuildAccelerationStructure(DumpResourceType t, bool hb, const VulkanDeviceInfo* pdi) :
                TransferParamsBase(t, hb, pdi)
            {}

            struct BuildInfo
            {
                BuildInfo() = delete;

                BuildInfo(const VulkanAccelerationStructureKHRInfo* s,
                          const VulkanAccelerationStructureKHRInfo* d,
                          VkBuildAccelerationStructureModeKHR       m) :
                    src_as(s != nullptr ? s->capture_id : format::kNullHandleId),
                    dst_as(d->capture_id), mode(m), vk_objects(d)
                {}

                format::HandleId                    src_as;
                format::HandleId                    dst_as;
                VkBuildAccelerationStructureModeKHR mode;

                CopiedAccelerationStructure vk_objects;
            };

            std::vector<BuildInfo> build_infos;
        };

        // CmdCopyAccelerationStructureKHR
        struct CopyAccelerationStructure : TransferParamsBase
        {
            CopyAccelerationStructure() = delete;

            CopyAccelerationStructure(DumpResourceType                          t,
                                      bool                                      hb,
                                      const VulkanDeviceInfo*                   pdi,
                                      format::HandleId                          s,
                                      const VulkanAccelerationStructureKHRInfo* d,
                                      VkCopyAccelerationStructureModeKHR        m) :
                TransferParamsBase(t, hb, pdi),
                src_as(s), dst_as(d->capture_id), mode(m), vk_objects(d)
            {}

            format::HandleId                   src_as;
            format::HandleId                   dst_as;
            VkCopyAccelerationStructureModeKHR mode;
            CopiedAccelerationStructure        vk_objects;
        };

        // TransferParams constructors, one for each transfer command
        TransferParams() = delete;

        // kInitBufferCommand
        TransferParams(
            format::HandleId b, const uint8_t* d_p, uint64_t size, const VulkanDeviceInfo* pdi, DumpResourceType t) :
            params(std::make_unique<InitBufferMetaCommand>(t, false, pdi, b, d_p, size))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kInitBufferMetaCommand);
        }

        // kInitImageCommand
        TransferParams(const VulkanImageInfo&  img_info,
                       VkImageAspectFlagBits   a,
                       VkImageLayout           il,
                       const VulkanDeviceInfo* pdi,
                       DumpResourceType        t) :
            params(std::make_unique<InitImageMetaCommand>(t, false, pdi, img_info, a, il))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kInitImageMetaCommand);
        }

        // CmdCopyBuffer
        TransferParams(
            format::HandleId s, const VulkanBufferInfo& d, const VulkanDeviceInfo* pdi, bool bc, DumpResourceType t) :
            params(std::make_unique<CopyBuffer>(t, bc, pdi, s, d))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kCopyBuffer);
        }

        // CmdCopyBufferToImage
        TransferParams(format::HandleId        sb,
                       const VulkanImageInfo&  ii,
                       VkImageLayout           dil,
                       const VulkanDeviceInfo* pdi,
                       bool                    bc,
                       DumpResourceType        t) :
            params(std::make_unique<CopyBufferToImage>(t, bc, pdi, sb, dil, ii))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kCopyBufferToImage);
        }

        // CmdCopyImage
        TransferParams(const VulkanImageInfo&  si,
                       VkImageLayout           sl,
                       const VulkanImageInfo&  di,
                       VkImageLayout           dl,
                       const VulkanDeviceInfo* pdi,
                       bool                    bc,
                       DumpResourceType        t) :
            params(std::make_unique<CopyImage>(t, bc, pdi, si, sl, di, dl))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kCopyImage);
        }

        // CmdCopyImageToBuffer
        TransferParams(const VulkanImageInfo&  si,
                       VkImageLayout           sl,
                       const VulkanBufferInfo& d,
                       const VulkanDeviceInfo* pdi,
                       bool                    bc,
                       DumpResourceType        t) :
            params(std::make_unique<CopyImageToBuffer>(t, bc, pdi, si, sl, d))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kCopyImageToBuffer);
        }

        // CmdBlitImage
        TransferParams(const VulkanImageInfo&  si,
                       VkImageLayout           sl,
                       const VulkanImageInfo&  di,
                       VkImageLayout           dl,
                       VkFilter                f,
                       const VulkanDeviceInfo* pdi,
                       bool                    bc,
                       DumpResourceType        t) :
            params(std::make_unique<BlitImage>(t, bc, pdi, si, sl, di, dl, f))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kBlitImage);
        }

        // CmdBuildAccelerationStructuresKHR
        TransferParams(const VulkanDeviceInfo* pdi, bool bc, DumpResourceType t) :
            params(std::make_unique<BuildAccelerationStructure>(t, bc, pdi))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kBuildAccelerationStructure);

            if (bc)
            {
                before_params = std::make_unique<BuildAccelerationStructure>(t, bc, pdi);
            }
        }

        // CmdCopyAccelerationStructureKHR
        TransferParams(format::HandleId                          s,
                       const VulkanAccelerationStructureKHRInfo* d,
                       VkCopyAccelerationStructureModeKHR        m,
                       const VulkanDeviceInfo*                   pdi,
                       bool                                      bc,
                       DumpResourceType                          t) :
            params(std::make_unique<CopyAccelerationStructure>(t, bc, pdi, s, d, m))
        {
            GFXRECON_ASSERT(t == DumpResourceType::kCopyAccelerationStructure);

            if (bc)
            {
                before_params = std::make_unique<CopyAccelerationStructure>(t, bc, pdi, s, d, m);
            }
        }

        std::unique_ptr<TransferParamsBase> params;

        // Used by the acceleration structure commands with --dump-resources-before: what their destinations were
        // built from before the command. Every command reads its destination itself, but an acceleration structure
        // is dumped together with its build input buffers, and those differ before and after the command.
        std::unique_ptr<TransferParamsBase> before_params;

        // The level of the command buffer the command is recorded in
        DumpResourcesCommandBufferLevel command_buffer_level{ DumpResourcesCommandBufferLevel::kPrimary };

        // The options this command is dumped with
        DumpResourcesCommandOptions options;
    };

  private:
    // Stores the parameters of the command that is about to be recorded
    template <typename... Args>
    TransferParams& InsertNewTransferParams(Index index, Args&&... args)
    {
        auto params                  = std::make_shared<TransferParams>(std::forward<Args>(args)...);
        params->command_buffer_level = GetCommandBufferLevel();
        params->options              = CommandOptions(index);
        transfer_params_.insert_or_assign(index, params);
        return *params;
    }

    DumpResourcesCommandBufferLevel GetCommandBufferLevel() const;

    // With --dump-resources-before closes the window that ends right before the command
    void FinalizeBeforeWindow();

    // Called from vkCmdExecuteCommands on the context of the primary: shares the secondary's parameters of the
    // command and stores under which window of the primary and which vkCmdExecuteCommands this execution runs.
    void MergeSecondaryCommand(TransferDumpingContext& secondary_context,
                               Index                   cmd_index,
                               Index                   window_index,
                               Index                   execute_cmd_index,
                               Index                   command_buffer_execute_index);

    // Reads size bytes of a destination buffer, starting at offset
    VkResult DumpDestinationBufferRegion(VkBuffer buffer, VkDeviceSize offset, VkDeviceSize size, DumpedHostData& data);

    // Reads a destination image, in the layout the command expects it in, and hands it to the delegate. Does nothing
    // for an image that cannot be dumped.
    VkResult DumpDestinationImage(DumpedImage&                       dumped_image,
                                  const TransferedImageInfo&         dst_image,
                                  ImageDumpResult                    can_dump_image,
                                  VulkanDelegateDumpResourceContext& res_info);

    // The entry of the acceleration structure in the context shared by all dumping contexts: what it was last built
    // from. Null if there is none.
    std::shared_ptr<AccelerationStructureDumpResourcesContext>
    FindAccelerationStructureContext(const VulkanAccelerationStructureKHRInfo* as_info) const;

    // What the acceleration structure was built from before the acceleration structure command that is being
    // replayed: the entry the command replaced or, if the command left its entry alone, that one. Null if there was
    // none.
    std::shared_ptr<AccelerationStructureDumpResourcesContext>
    FindPreviousAccelerationStructureContext(const VulkanAccelerationStructureKHRInfo* as_info) const;

    // A context with no build input buffers, for an acceleration structure that is only serialized
    std::shared_ptr<AccelerationStructureDumpResourcesContext>
    NewAccelerationStructureContext(const VulkanAccelerationStructureKHRInfo* as_info) const;

    // Block index of the command : its parameters. Shared with the context of the primary that executes the command
    // buffer, when this is the context of a secondary.
    std::map<Index, std::shared_ptr<TransferParams>> transfer_params_;

    // Used by the context of a primary, for the commands of the secondaries it executes: the vkCmdExecuteCommands
    // that runs each execution of such a command, keyed by the window of this primary that the execution runs in.
    // Filled in by MergeSecondaryCommand. It is not kept with the parameters of the command, which every primary
    // that executes the secondary shares.
    std::map<Index, SecondaryIdentifiers> secondary_identifiers_;

    const DumpResourcesAccelerationStructuresContext& replaced_acceleration_structures_context_;

    const VulkanDeviceInfo* device_info_;
};

// Dumps the transfer meta commands of the state setup section of a trimmed capture: kInitBufferCommand,
// kInitImageCommand and kVulkanBuildAccelerationStructuresCommand.
//
// These commands are not recorded in a command buffer, so there are no windows to run them through. The replay
// executes each one as it is processed. The context only notes the requested commands and reads their destinations
// when the state end marker is reached, so an image or an acceleration structure is dumped as the state setup
// section leaves it.
class StateSetupTransferDumpingContext
{
  public:
    using TransferParams = TransferDumpingContext::TransferParams;

    StateSetupTransferDumpingContext(const CommandIndices*                             transfer_indices,
                                     CommonObjectInfoTable&                            object_info_table,
                                     const graphics::InstanceDispatchTablesMap&        instance_tables,
                                     const graphics::DeviceDispatchTablesMap&          device_tables,
                                     const VulkanReplayOptions&                        options,
                                     VulkanDumpResourcesDelegate&                      delegate,
                                     const VulkanPerDeviceContexts&                    device_contexts,
                                     const DumpResourcesAccelerationStructuresContext& acceleration_structures_context,
                                     const util::Compressor*                           compressor);

    bool MustDumpTransfer(Index index) const;

    // The data of the command is what the buffer is initialized with, so it is kept and dumped as it is.
    VkResult HandleInitBufferCommand(Index            cmd_index,
                                     format::HandleId device_id,
                                     format::HandleId buffer_id,
                                     uint64_t         data_size,
                                     const uint8_t*   data);

    // layout is the layout the command leaves the image in
    VkResult HandleInitImageCommand(Index                 cmd_index,
                                    format::HandleId      device_id,
                                    format::HandleId      image_id,
                                    VkImageAspectFlagBits aspect,
                                    VkImageLayout         layout);

    // Called after the build has been executed. The build inputs can be reused by the commands that follow, so
    // they are copied here. The acceleration structures are not.
    VkResult HandleBuildAccelerationStructures(
        Index                                                                      cmd_index,
        uint32_t                                                                   infoCount,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR>* pInfos,
        StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*>*   ppBuildRangeInfos);

    // Dumps every noted command. Called when the state setup section ends.
    VkResult Dump();

  private:
    void GetDispatchTables(format::HandleId device_id);

    // Returns the options a meta command is dumped with. Both indices of the (BeginCommandBuffer, QueueSubmit) pair
    // are zero for the state setup section.
    DumpResourcesCommandOptions CommandOptions(Index cmd_index) const
    {
        return GetCommandDumpingOptions(options_, options_.CommandDumpingOptions, CommandLocation(0, 0, cmd_index));
    }

    std::map<Index, TransferParams> transfer_params_;

    CommandIndices                                    transfer_indices_;
    CommonObjectInfoTable&                            object_info_table_;
    const graphics::InstanceDispatchTablesMap&        instance_tables_;
    const graphics::DeviceDispatchTablesMap&          device_tables_;
    const VulkanReplayOptions&                        options_;
    VulkanDumpResourcesDelegate&                      delegate_;
    const util::Compressor*                           compressor_;
    const VulkanPerDeviceContexts&                    device_contexts_;
    const DumpResourcesAccelerationStructuresContext& acceleration_structures_context_;

    // Of the device of the command being handled or dumped
    const graphics::VulkanInstanceTable* instance_table_;
    graphics::VulkanInjectedDeviceCalls  device_table_;
    const VulkanDeviceInfo*              device_info_;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_GENERATED_VULKAN_REPLAY_DUMP_RESOURCES_TRANSFER_H
