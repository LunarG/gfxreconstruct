/*
** Copyright (c) 2023 LunarG, Inc.
** Copyright (c) 2024 Advanced Micro Devices, Inc. All rights reserved.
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

#ifndef GFXRECON_GRAPHICS_VULKAN_RESOURCES_UTIL_H
#define GFXRECON_GRAPHICS_VULKAN_RESOURCES_UTIL_H

#include "format/format.h"
#include "util/defines.h"
#include "generated/generated_vulkan_dispatch_table.h"
#include "graphics/vulkan_device_util.h"
#include "graphics/vulkan_injected_calls.h"
#include "graphics/vulkan_util.h"

#include <array>
#include <vector>
#include <functional>
#include <limits>
#include <map>
#include <mutex>
#include <optional>
#include <span>
#include <vulkan/vulkan_core.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(graphics)

class VulkanResourcesUtil
{
  public:
    // Optional hook called around every vkQueueSubmit this class issues. Host access to a VkQueue must be
    // externally synchronized; when the queue is shared with an application (capture layer) the owner of the
    // queue returns a lock that is held only for the duration of the submit. An empty function, or an empty
    // lock returned from it, disables locking. Replay is single threaded and installs nothing.
    using QueueLockFn = std::function<std::unique_lock<std::mutex>(VkQueue queue)>;

    VulkanResourcesUtil() = delete;

    VulkanResourcesUtil(VkDevice                                               device,
                        VkPhysicalDevice                                       physical_device,
                        const VulkanDeviceTable&                               device_table,
                        const VulkanInstanceTable&                             instance_table,
                        const VulkanDevicePropertyFeatureInfo&                 physical_device_features_info,
                        const VulkanDeviceVersionExtensionInfo&                device_version_extension_info,
                        const VulkanQueueFamilyFlags&                          queue_family_flags,
                        const std::optional<VkPhysicalDeviceMemoryProperties>& memory_properties = {},
                        QueueLockFn                                            queue_lock_fn     = {});

    VulkanResourcesUtil(VkDevice                                               device,
                        VkPhysicalDevice                                       physical_device,
                        const VulkanInjectedDeviceCalls&                       injected_device_calls,
                        const VulkanInstanceTable&                             instance_table,
                        const VulkanDevicePropertyFeatureInfo&                 physical_device_features_info,
                        const VulkanDeviceVersionExtensionInfo&                device_version_extension_info,
                        const VulkanQueueFamilyFlags&                          queue_family_flags,
                        const std::optional<VkPhysicalDeviceMemoryProperties>& memory_properties = {},
                        QueueLockFn                                            queue_lock_fn     = {});

    ~VulkanResourcesUtil();

    // This function creates a staging buffer that will be used by the ReadFromImageResourceStaging() and
    // ReadFromBufferResource() functions. It is not necessary to do so but can be useful when dumping multiple
    // resource and the size of the biggest staging buffer necessary is known in advance.
    VkResult CreateStagingBuffer(VkDeviceSize size);

    // Will return the size requirements and offsets for each subresource contained for an image with the specified
    // attributes. Offsets are Vulkan-valid copy offsets for VkBufferImageCopy regions.
    //
    // The sizes are returned in the subresource_sizes vector and will be in the order:
    //    M0 L0 L1 ... La M1 L0 L1 ... La ... Mm L0 L1 ... La
    // Where M denotes the mip map levels and L the array layers.
    // The offsets will be returned in the subresource_offsets vector in the same manner.
    //
    // Return value is the total size of the image.
    uint64_t GetImageResourceSizesOptimal(VkFormat               format,
                                          const VkExtent3D&      extent,
                                          uint32_t               mip_levels,
                                          uint32_t               array_layers,
                                          VkImageTiling          tiling,
                                          VkImageAspectFlagBits  aspect,
                                          std::vector<uint64_t>* subresource_offsets = nullptr,
                                          std::vector<uint64_t>* subresource_sizes   = nullptr);

    // Behaves like GetImageResourceSizesOptimal but returns the image subresources sizes for a tightly packed
    // image with linear tiling (no hardware imposed alignments). Additionally treats the z indices of 3D images as
    // separate subresources and creates separate entries in subresource_offsets and subresource_sizes
    uint64_t GetImageSubresourceSizesDumpResources(VkFormat               format,
                                                   VkImageType            type,
                                                   const VkExtent3D&      extent,
                                                   uint32_t               mip_levels,
                                                   uint32_t               array_layers,
                                                   VkImageAspectFlagBits  aspect,
                                                   std::vector<uint64_t>& subresource_offsets,
                                                   std::vector<uint64_t>& subresource_sizes);

    // Where one layer of one mip level sits in the host memory of an image-resource
    struct SubresourceLocation
    {
        uint64_t offset = 0; // in bytes from the start of the resource
        uint64_t size   = 0; // bytes of the layer
    };

    // Finds one layer of one mip level in the host memory that ReadImageResources writes for a
    // resource that does not dump resources.  That memory holds one entry for each mip level, and
    // an entry holds all of the layers of its level, so a layer has no entry of its own.  The
    // size of a layer is also not the size of the level divided by the number of layers, because
    // the size of a level holds the bytes that align the level after it as well.
    //
    // A dump-resources read needs no such calculation.  There each level and each layer has an
    // entry of its own from GetImageSubresourceSizesDumpResources.
    //
    // The parameters are those of the data that came back, so a read that converts the format or
    // scales the extent gives the format and the extent it converted or scaled to.  A 3D image has
    // one layer, and the size of that layer is the size of the full level.
    //
    // The returned size is 0 when the level or the layer is outside the image.
    SubresourceLocation GetImageLayerLocationOptimal(VkFormat              format,
                                                     const VkExtent3D&     extent,
                                                     uint32_t              mip_levels,
                                                     uint32_t              array_layers,
                                                     VkImageTiling         tiling,
                                                     VkImageAspectFlagBits aspect,
                                                     uint32_t              level,
                                                     uint32_t              layer);

    // The bytes of one layer of one mip level inside the data of an image-resource, or an empty
    // span when GetImageLayerLocationOptimal does not find the layer inside the data.
    std::span<const uint8_t> GetImageLayerData(std::span<const uint8_t> resource_data,
                                               VkFormat                 format,
                                               const VkExtent3D&        extent,
                                               uint32_t                 mip_levels,
                                               uint32_t                 array_layers,
                                               VkImageTiling            tiling,
                                               VkImageAspectFlagBits    aspect,
                                               uint32_t                 level,
                                               uint32_t                 layer);

    // aggregate type to group information about an image-resource
    struct ImageResource
    {
        format::HandleId   handle_id       = format::kNullHandleId;
        VkImage            image           = VK_NULL_HANDLE;
        VkFormat           format          = VK_FORMAT_UNDEFINED;
        VkImageType        type            = VK_IMAGE_TYPE_2D;
        VkExtent3D         extent          = {};
        uint32_t           level_count     = 0;
        uint32_t           layer_count     = 0;
        VkImageTiling      tiling          = VK_IMAGE_TILING_MAX_ENUM;
        VkSampleCountFlags sample_count    = 0;
        VkImageLayout      layout          = VK_IMAGE_LAYOUT_UNDEFINED;
        bool               external_format = false;
        VkDeviceSize       size            = 0;

        // The queue families of an image that was created with VK_SHARING_MODE_CONCURRENT
        // (graphics::GetConcurrentQueueFamilyIndices), which is then read on one of them. Empty for any other
        // image. Must stay valid until the read returns.
        std::span<const uint32_t> queue_family_indices;

        // optionally provide resource_size
        VkDeviceSize resource_size = 0;

        // optionally provide sizes of sub-resources (mipmap-levels)
        const std::vector<VkDeviceSize>* level_sizes = nullptr;

        VkImageAspectFlagBits aspect         = VK_IMAGE_ASPECT_NONE;
        bool                  dump_resources = false;
        VkFormat              dst_format     = VK_FORMAT_UNDEFINED;

        // A factor for width and one for height.  A negative factor mirrors that axis.
        std::array<float, 2> scale = { 1.0f, 1.0f };

        // The first layer to read.  ReadImageResources reads levels [0, level_count)
        // of the layers [base_layer, base_layer + layer_count), and writes them to
        // host memory one level at a time, each level holding all of its layers:
        // M(0)L(0) ... M(0)L(n-1), M(1)L(0) ... M(1)L(n-1), and so on.
        uint32_t base_layer = 0;
    };

    // signature for a callback-function, providing an ImageResource and a corresponding data-pointer
    using ReadImageResourcesCallbackFn =
        std::function<void(const ImageResource& img_resource, const void* data, size_t num_bytes)>;

    /**
     * @brief   ReadImageResources processes an array of ImageResources in batches,
     *          downloads data from GPU-memory using a staging-buffer and provides that data via callback-function.
     *
     * @param   image_resources     an array of ImageResource-structs
     * @param   call_back           a callback-function, consuming data from staging-buffer
     * @param   staging_buffer_size target size for the staging-buffer in bytes. we might allocate a larger buffer,
     *                              depending on largest resource-size
     */
    VkResult ReadImageResources(const std::vector<ImageResource>&   image_resources,
                                const ReadImageResourcesCallbackFn& call_back,
                                size_t                              staging_buffer_size);

    /**
     * @brief   ReadImageResource downloads image-data from GPU-memory using a staging-buffer
     *
     * @param   image_resource  an ImageResource struct
     * @param   out_data        an output array
     */
    VkResult ReadImageResource(const ImageResource& image_resource, std::vector<uint8_t>& out_data);

    // Use this function to dump the content of a buffer resource into the data vector. queue_family_indices holds
    // the queue families of a buffer that was created with VK_SHARING_MODE_CONCURRENT
    // (graphics::GetConcurrentQueueFamilyIndices), which is then read on one of them.
    VkResult ReadFromBufferResource(VkBuffer                  buffer,
                                    uint64_t                  size,
                                    uint64_t                  offset,
                                    std::vector<uint8_t>&     data,
                                    std::span<const uint32_t> queue_family_indices = {});

    // queue_family_indices is the same as for ReadFromBufferResource.
    VkResult ReadFromTensorResource(VkTensorARM                   tensor,
                                    const VkTensorDescriptionARM* desc,
                                    std::vector<uint8_t>&         data,
                                    std::span<const uint32_t>     queue_family_indices = {});

    struct BufferResource
    {
        format::HandleId handle_id = format::kNullHandleId;
        VkBuffer         buffer    = VK_NULL_HANDLE;
        uint64_t         size      = 0;
        uint64_t         offset    = 0;

        // The queue families of a buffer that was created with VK_SHARING_MODE_CONCURRENT
        // (graphics::GetConcurrentQueueFamilyIndices), which is then read on one of them. Empty for any other
        // buffer. Must stay valid until the read returns.
        std::span<const uint32_t> queue_family_indices;
    };

    // signature for a callback-function, providing a BufferResource and a corresponding data-pointer
    using ReadBufferResourcesCallbackFn = std::function<void(const BufferResource& buffer_resource, const void* data)>;

    /**
     * @brief   ReadBufferResources processes an array of BufferResources in batches,
     *          downloads data from GPU-memory using a staging-buffer and provides that data via callback-function.
     *
     * @param   buffer_resources    an array of BufferResource-structs
     * @param   callback            a callback-function, consuming data from staging-buffer
     * @param   staging_buffer_size target size for the staging-buffer in bytes. we might allocate a larger buffer,
     *                              depending on largest resource-size
     */
    void ReadBufferResources(const std::vector<BufferResource>&   buffer_resources,
                             const ReadBufferResourcesCallbackFn& callback,
                             size_t                               staging_buffer_size);

    // Both return false for a conversion or a scale when the image is not read on a graphics queue family, since a
    // blit can only be recorded on one. That is when no graphics family is enabled on the device, or when the image
    // was created with VK_SHARING_MODE_CONCURRENT and none of its queue families (queue_family_indices, see
    // ImageResource) is an enabled graphics family.
    bool IsBlitSupported(VkFormat                  src_format,
                         VkImageTiling             src_image_tiling,
                         VkFormat                  dst_format,
                         VkImageTiling*            dst_image_tiling     = nullptr,
                         std::span<const uint32_t> queue_family_indices = {}) const;

    bool IsScalingSupported(VkFormat                    src_format,
                            VkImageTiling               src_image_tiling,
                            VkFormat                    dst_format,
                            VkImageType                 type,
                            const VkExtent3D&           extent,
                            const std::array<float, 2>& scale,
                            std::span<const uint32_t>   queue_family_indices = {}) const;

    struct blit_image_params_t
    {
        VkImage             src_img     = VK_NULL_HANDLE;
        VkImage             dst_img     = VK_NULL_HANDLE;
        VkExtent3D          src_extent  = {};
        VkExtent3D          dst_extent  = {};
        VkImageLayout       src_layout  = VK_IMAGE_LAYOUT_UNDEFINED;
        VkImageLayout       dst_layout  = VK_IMAGE_LAYOUT_UNDEFINED;
        VkImageAspectFlags  aspect      = VK_IMAGE_ASPECT_COLOR_BIT;
        VkOffset3D          src_offset  = { 0, 0, 0 };
        VkOffset3D          dst_offset  = { 0, 0, 0 };
        uint32_t            src_layer   = 0;
        uint32_t            dst_layer   = 0;
        uint32_t            layer_count = 1;
        uint32_t            mip_levels  = 1;
        std::array<bool, 3> flip_axis   = { false, false, false };
    };

    void BlitImage(VkCommandBuffer command_buffer, const blit_image_params_t& blit_image_params);

    static bool CanTransferResolve(const VulkanInstanceTable&                        instance_table,
                                   VkPhysicalDevice                                  physical_device,
                                   VkFormat                                          format,
                                   const graphics::VulkanDevicePropertyFeatureInfo&  physical_device_features_info,
                                   const graphics::VulkanDeviceVersionExtensionInfo& device_version_extension_info);

    static bool IsFormatSupported(const VulkanInstanceTable& instance_table,
                                  VkPhysicalDevice           physical_device,
                                  VkFormat                   format,
                                  VkImageTiling              tiling,
                                  VkFormatFeatureFlags       feature_flags,
                                  const VkImageCreateInfo*   create_info = nullptr);

    static bool IsImageSupported(const VulkanInstanceTable& instance_table,
                                 VkPhysicalDevice           physical_device,
                                 VkFormat                   format,
                                 VkImageType                type,
                                 const VkExtent3D&          extent,
                                 uint32_t                   level_count,
                                 uint32_t                   layer_count,
                                 VkSampleCountFlagBits      sample_count,
                                 VkImageTiling              tiling,
                                 VkImageUsageFlags          usage_flags,
                                 VkFormatFeatureFlags       feature_flags,
                                 VkImageCreateFlags         create_flags);

    static bool CanRenderPassResolve(const VulkanInstanceTable&                       instance_table,
                                     VkPhysicalDevice                                 physical_device,
                                     VkFormat                                         format,
                                     VkImageTiling                                    tiling,
                                     const graphics::VulkanDevicePropertyFeatureInfo& physical_device_features_info);

    //! Describes how a multisampled image of a given format can be resolved to a single-sample image.
    enum class MultisampleResolveMethod
    {
        kUnsupported = 0,
        kTransfer,
        kRenderPass,
    };

    static MultisampleResolveMethod
    SelectResolveMethod(const VulkanInstanceTable&                        instance_table,
                        VkPhysicalDevice                                  physical_device,
                        VkFormat                                          format,
                        VkImageTiling                                     tiling,
                        const graphics::VulkanDevicePropertyFeatureInfo&  physical_device_features_info,
                        const graphics::VulkanDeviceVersionExtensionInfo& device_version_extension_info);

  private:
    struct StagingMemoryContext
    {
        VkDeviceMemory        memory                = VK_NULL_HANDLE;
        VkDeviceSize          size                  = 0;
        uint32_t              memory_type_index     = std::numeric_limits<uint32_t>::max();
        VkMemoryPropertyFlags memory_property_flags = VkMemoryPropertyFlags(0);
        void*                 mapped_ptr            = nullptr;
    };

    VkCommandBuffer CreateCommandBufferAndBegin(uint32_t queue_family_index);

    void ResetCommandBuffer(VkCommandBuffer command_buffer);

    VkResult BeginCommandBuffer(VkCommandBuffer command_buffer);

    VkResult AllocateStagingMemory(const VkMemoryRequirements& requirements, StagingMemoryContext& ctx);
    VkResult MapStagingMemory(StagingMemoryContext& ctx);
    void     UnmapStagingMemory(StagingMemoryContext& ctx);
    void     InvalidateStagingMemory(const StagingMemoryContext& ctx);

    void DestroyStagingBuffer();

    VkResult CreateStagingTensor(const VkTensorDescriptionARM* desc);
    void     DestroyStagingTensor();
    void     DestroyStagingTensorMemory();

    // A layer range keeps the barrier off the layers that the caller does not read.  The layers
    // of one image can hold different layouts, thus a barrier over all of them can name a layout
    // that a layer is not in, which makes the contents of that layer undefined.
    void TransitionImageToTransferOptimal(VkCommandBuffer    command_buffer,
                                          VkImage            image,
                                          VkImageLayout      current_layout,
                                          VkImageLayout      destination_layout,
                                          VkImageAspectFlags aspect,
                                          uint32_t           base_layer  = 0,
                                          uint32_t           layer_count = VK_REMAINING_ARRAY_LAYERS);

    void TransitionImageFromTransferOptimal(VkCommandBuffer    command_buffer,
                                            VkImage            image,
                                            VkImageLayout      old_layout,
                                            VkImageLayout      new_layout,
                                            VkImageAspectFlags aspect,
                                            uint32_t           base_layer  = 0,
                                            uint32_t           layer_count = VK_REMAINING_ARRAY_LAYERS);

    void CopyImageToBuffer(VkCommandBuffer              command_buffer,
                           VkImage                      image,
                           VkFormat                     format,
                           VkImageType                  type,
                           VkBuffer                     buffer,
                           VkDeviceSize                 buffer_offset,
                           const VkExtent3D&            extent,
                           uint32_t                     mip_levels,
                           uint32_t                     array_layers,
                           VkImageAspectFlags           aspect,
                           const std::vector<uint64_t>& sizes,
                           bool                         is_dump_resources,
                           uint32_t                     base_layer = 0);

    void CopyBuffer(VkCommandBuffer command_buffer,
                    VkBuffer        source_buffer,
                    VkBuffer        destination_buffer,
                    uint64_t        size,
                    uint64_t        src_offset,
                    uint64_t        dst_offset);

    VkResult TransferResolve(VkCommandBuffer   command_buffer,
                             VkImage           image,
                             VkFormat          format,
                             VkImageType       type,
                             VkImageTiling     tiling,
                             const VkExtent3D& extent,
                             uint32_t          array_layers,
                             VkImageLayout     current_layout,
                             VkImage*          resolve_image,
                             VkDeviceMemory*   resolve_memory);

    // The created image views are written to resolved_image_view and ms_image_view. They are referenced by
    // command_buffer and must outlive its execution; the caller owns and must destroy them after submission.
    VkResult RenderPassResolve(VkCommandBuffer       command_buffer,
                               VkImage               image,
                               VkFormat              format,
                               VkImageType           type,
                               VkImageTiling         tiling,
                               const VkExtent3D&     extent,
                               uint32_t              array_layers,
                               VkImageLayout         current_layout,
                               VkImageAspectFlagBits aspect,
                               VkImage*              resolved_image,
                               VkDeviceMemory*       resolved_image_memory,
                               VkImageView*          resolved_image_view,
                               VkImageView*          ms_image_view);

    VkQueue GetQueue(uint32_t queue_family_index, uint32_t queue_index);

    // The queue family that a buffer or a tensor is read on, given the queue families that the resource restricts
    // its access to (empty for no restriction). VK_QUEUE_FAMILY_IGNORED when there is none.
    uint32_t SelectBufferQueueFamily(std::span<const uint32_t> queue_family_indices) const;

    // Same for an image.
    uint32_t SelectImageQueueFamily(std::span<const uint32_t> queue_family_indices) const;

    VkResult SubmitCommandBuffer(VkCommandBuffer command_buffer, VkQueue queue);

    VkResult BlitImage(VkCommandBuffer             command_buffer,
                       VkImage                     image,
                       VkFormat                    format,
                       VkFormat                    dst_format,
                       VkImageType                 type,
                       VkImageTiling               tiling,
                       const VkExtent3D&           extent,
                       const VkExtent3D&           scaled_extent,
                       uint32_t                    mip_levels,
                       uint32_t                    array_layers,
                       VkImageAspectFlagBits       aspect,
                       const std::array<float, 2>& scale,
                       uint32_t                    src_base_layer,
                       VkImage&                    scaled_image,
                       VkDeviceMemory&             scaled_image_mem);

    void BlitHelper(VkCommandBuffer command_buffer, const blit_image_params_t& blit_image_params) const;

    struct StagingBufferContext
    {
        VkBuffer             buffer = VK_NULL_HANDLE;
        StagingMemoryContext mem;
    };

    struct StagingTensorContext
    {
        VkTensorARM          tensor = VK_NULL_HANDLE;
        StagingMemoryContext mem;
    };

    VkDevice                        device_;
    const VulkanInjectedDeviceCalls device_table_;
    VkPhysicalDevice                physical_device_;
    const VulkanInstanceTable&      instance_table_;

    // in case we don't have knowledge about memory-properties, we cannot query/allocate memory.
    std::optional<VkPhysicalDeviceMemoryProperties> memory_properties_;

    // Required to check available physical device features
    const graphics::VulkanDevicePropertyFeatureInfo& physical_device_features_info_;

    // Effective device version and enabled device extensions, for selecting core vs extension entry point flavors.
    const graphics::VulkanDeviceVersionExtensionInfo& device_version_extension_info_;

    // Optional external synchronization for the queues this class submits to. See QueueLockFn.
    QueueLockFn queue_lock_fn_;

    // Queue families enabled on the device and their capabilities.
    const graphics::VulkanQueueFamilyFlags& queue_family_flags_;

    // Queue families the commands of this class are submitted to by default, chosen from the families enabled on
    // the device. VK_QUEUE_FAMILY_IGNORED when the device has no suitable family. A resource that was created with
    // VK_SHARING_MODE_CONCURRENT without the default family is read on one of its own families instead, see
    // SelectBufferQueueFamily and SelectImageQueueFamily.
    //
    // Buffer and tensor reads only record copies, which a graphics, compute or transfer family can execute.
    uint32_t transfer_queue_family_index_{ VK_QUEUE_FAMILY_IGNORED };

    // Image reads use a graphics family, as resolves, blits and copies of depth/stencil aspects require one. When
    // none is enabled this falls back to a family that can only copy.
    uint32_t image_queue_family_index_{ VK_QUEUE_FAMILY_IGNORED };

    struct command_assets_t
    {
        VkCommandPool   command_pool   = VK_NULL_HANDLE;
        VkCommandBuffer command_buffer = VK_NULL_HANDLE;
    };

    // map queue-family index -> command-pool/buffer
    std::unordered_map<uint32_t, command_assets_t> command_asset_map_;
    StagingBufferContext                           staging_buffer_;
    StagingTensorContext                           staging_tensor_;

    PFN_vkSetDebugUtilsObjectNameEXT set_debug_utils_object_name_fn_ = nullptr;
};

void GetFormatAspects(VkFormat                            format,
                      std::vector<VkImageAspectFlagBits>* aspects,
                      bool*                               combined_depth_stencil = nullptr);

void AspectFlagsToFlagBits(VkImageAspectFlags aspect_mask, std::vector<VkImageAspectFlagBits>& aspects);

VkImageAspectFlags GetFormatAspects(VkFormat format);

VkFormat GetImageAspectFormat(VkFormat format, VkImageAspectFlagBits aspect);

bool FindMemoryTypeIndex(const VkPhysicalDeviceMemoryProperties& memory_properties,
                         uint32_t                                memory_type_bits,
                         VkMemoryPropertyFlags                   desired_flags,
                         uint32_t*                               found_index,
                         VkMemoryPropertyFlags*                  found_flags);

bool FindTensorStagingMemoryTypeIndex(const VkPhysicalDeviceMemoryProperties& memory_properties,
                                      uint32_t                                memory_type_bits,
                                      uint32_t*                               found_index,
                                      VkMemoryPropertyFlags*                  found_flags);

bool TensorFormatHasFeatures(const VkTensorFormatPropertiesARM& tensor_properties,
                             VkTensorTilingARM                  tiling,
                             VkFormatFeatureFlags2              required_features);

bool TensorFormatSupportsFeatures(const VulkanInstanceTable*    instance_table,
                                  VkPhysicalDevice              physical_device,
                                  const VkTensorDescriptionARM* description,
                                  VkFormatFeatureFlags2         required_features);

struct VkOffset3DComparator
{
    bool operator()(const VkOffset3D& l, const VkOffset3D& r) const
    {
        bool result = (l.x < r.x);

        if (l.x == r.x)
        {
            result = (l.y < r.y);

            if (l.y == r.y)
            {
                result = (l.z < r.z);
            }
        }

        return result;
    }
};

typedef std::map<VkOffset3D, VkSparseImageMemoryBind, gfxrecon::graphics::VkOffset3DComparator>
    VulkanOffset3DSparseImageMemoryBindMap;

struct VkImageSubresourceComparator
{
    bool operator()(const VkImageSubresource& l, const VkImageSubresource& r) const
    {
        bool result = (l.arrayLayer < r.arrayLayer);

        if (l.arrayLayer == r.arrayLayer)
        {
            result = (l.mipLevel < r.mipLevel);

            if (l.mipLevel == r.mipLevel)
            {
                result = (l.aspectMask < r.aspectMask);
            }
        }

        return result;
    }
};

typedef std::
    map<VkImageSubresource, VulkanOffset3DSparseImageMemoryBindMap, gfxrecon::graphics::VkImageSubresourceComparator>
        VulkanSubresourceSparseImageMemoryBindMap;

// Get the intersection of the new bind range and the existing bind range for sparse buffer or sparse image (opaque
// bind).
// If the intersection range exists, further get the remaining ranges for the existing bind range after removing
// the intersection range. For instance, if the new/existing bind range (offset, size)  are (196608, 327680) and (0,
// 655360) respectively, the old range (0, 655360) completely covers the new range (196608, 327680). The intersection
// range is (196608, 327680), and the remaining ranges for the existing bind are (0, 196608) and (524288, 131072). So
// for the return of the function, remaining_resource_offsets will be a std::vector of [0, 524288], and
// remaining_resource_sizes will be [196608, 131072].
//
bool GetIntersectForSparseMemoryBind(uint32_t               new_bind_resource_offset,
                                     uint32_t               new_bind_resource_size,
                                     uint32_t               existing_bind_resource_offset,
                                     uint32_t               existing_bind_resource_size,
                                     uint32_t&              intersection_resource_offset,
                                     uint32_t&              intersection_resource_size,
                                     std::vector<uint32_t>& remaining_resource_offsets,
                                     std::vector<uint32_t>& remaining_resource_sizes,
                                     bool&                  new_bind_range_include_existing_bind_tange,
                                     bool&                  existing_bind_range_include_new_bind_tange);

void UpdateSparseMemoryBindMap(std::map<VkDeviceSize, VkSparseMemoryBind>& sparse_memory_bind_map,
                               const VkSparseMemoryBind&                   new_sparse_memory_bind);

void GetIntersectForSparseImageMemoryBind(const VkSparseImageMemoryBind&        old_bind,
                                          const VkSparseImageMemoryBind&        new_bind,
                                          std::vector<VkSparseImageMemoryBind>& new_binds,
                                          std::vector<VkOffset3D>&              removed_binds);

void UpdateSparseImageMemoryBindMap(VulkanSubresourceSparseImageMemoryBindMap& sparse_image_memory_bind_map,
                                    const VkSparseImageMemoryBind&             new_bind);

bool GetImageTexelSize(VkFormat      format,
                       VkDeviceSize* texel_size,
                       bool*         is_texel_block_size,
                       uint16_t*     block_width_pointer,
                       uint16_t*     block_height_pointer);

bool GetTexelCoordinatesFromOffset(VkImageType                imageType,
                                   uint32_t                   arrayLayers,
                                   VkFormat                   format,
                                   const VkExtent3D&          extent,
                                   const VkSubresourceLayout& subresource_layout,
                                   VkDeviceSize               offset_to_subresource_data_start,
                                   bool*                      pointer_texel_rectangle_block_coordinates,
                                   uint32_t*                  pointer_x,
                                   uint32_t*                  pointer_y,
                                   uint32_t*                  pointer_z,
                                   uint32_t*                  pointer_layer,
                                   VkDeviceSize*              pointer_offset_in_texel_or_padding,
                                   bool*                      pointer_padding_location,
                                   VkDeviceSize*              pointer_current_row_left_size);

bool GetOffsetFromTexelCoordinates(VkImageType         imageType,
                                   uint32_t            arrayLayers,
                                   VkFormat            format,
                                   const VkExtent3D&   extent,
                                   VkSubresourceLayout subresource_layout,
                                   bool                compressed_texel_block_coordinates,
                                   uint32_t            x,
                                   uint32_t            y,
                                   uint32_t            z,
                                   uint32_t            layer,
                                   VkDeviceSize        offset_in_texel_or_padding,
                                   bool                padding_location,
                                   VkDeviceSize*       offset_to_subresource_data_start);

bool NextRowTexelCoordinates(VkImageType       imageType,
                             uint32_t          arrayLayers,
                             VkFormat          format,
                             const VkExtent3D& extent,
                             uint32_t&         y,
                             uint32_t&         z,
                             uint32_t&         layer);

/**
 * @brief Get the size requirements for a staging buffer to copy image data from a buffer
 * @see GetBufferSizeFromCopyImage(RegionCopy&, uint32_t, VkFormat) in `vulkan_resources_util.cpp`
 */
VkDeviceSize GetBufferSizeFromCopyImage(const VkMemoryToImageCopy& region, uint32_t array_layers, VkFormat format);

/**
 * @brief Get the size requirements for a staging buffer to copy image data to a buffer
 * @see GetBufferSizeFromCopyImage(RegionCopy&, uint32_t, VkFormat) in `vulkan_resources_util.cpp`
 */
VkDeviceSize GetBufferSizeFromCopyImage(const VkImageToMemoryCopy& region, uint32_t array_layers, VkFormat format);

/**
 * @brief Appends one image-to-image copy region per subresource range, covering the whole of its mip level.
 */
void BuildImageCopyRegions(VkFormat                                    format,
                           const VkExtent3D&                           extent,
                           const std::vector<VkImageSubresourceRange>& ranges,
                           std::vector<VkImageCopy>&                   regions);

GFXRECON_END_NAMESPACE(graphics)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif /* GFXRECON_GRAPHICS_VULKAN_RESOURCES_UTIL_H */
