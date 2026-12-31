/*
** Copyright (c) 2020 LunarG, Inc.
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

#ifndef GFXRECON_DECODE_VULKAN_REBIND_ALLOCATOR_H
#define GFXRECON_DECODE_VULKAN_REBIND_ALLOCATOR_H

#include "decode/vulkan_resource_allocator.h"
#include "generated/generated_vulkan_dispatch_table.h"
#include "util/defines.h"

#include "vk_mem_alloc.h"

#include <cstdlib>
#include <limits>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <unordered_map>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

class VulkanRebindAllocator : public VulkanResourceAllocator
{
  public:
    VulkanRebindAllocator();

    ~VulkanRebindAllocator() override = default;

    virtual VkResult Initialize(const VulkanPhysicalDeviceInfo*      physical_device_info,
                                VkDevice                             device,
                                const VkDeviceCreateInfo&            device_create_info,
                                const std::vector<std::string>&      enabled_device_extensions,
                                const graphics::VulkanInstanceTable& instance_table,
                                const graphics::VulkanDeviceTable*   device_table) override;

    virtual void Destroy() override;

    virtual VkResult CreateBuffer(const VkBufferCreateInfo*    create_info,
                                  const VkAllocationCallbacks* allocation_callbacks,
                                  format::HandleId             capture_id,
                                  VkBuffer*                    buffer,
                                  ResourceData*                allocator_data) override;

    virtual void DestroyBuffer(VkBuffer                     buffer,
                               const VkAllocationCallbacks* allocation_callbacks,
                               ResourceData                 allocator_data) override;

    virtual VkResult CreateImage(const VkImageCreateInfo*     create_info,
                                 const VkAllocationCallbacks* allocation_callbacks,
                                 format::HandleId             capture_id,
                                 VkImage*                     image,
                                 ResourceData*                allocator_data) override;

    virtual void DestroyImage(VkImage                      image,
                              const VkAllocationCallbacks* allocation_callbacks,
                              ResourceData                 allocator_data) override;

    virtual VkResult CreateVideoSession(const VkVideoSessionCreateInfoKHR* create_info,
                                        const VkAllocationCallbacks*       allocation_callbacks,
                                        format::HandleId                   capture_id,
                                        VkVideoSessionKHR*                 session,
                                        ResourceData*                      allocator_data) override;

    virtual void DestroyVideoSession(VkVideoSessionKHR            session,
                                     const VkAllocationCallbacks* allocation_callbacks,
                                     ResourceData                 allocator_data) override;

    virtual void GetBufferMemoryRequirements(VkBuffer              buffer,
                                             VkMemoryRequirements* memory_requirements,
                                             ResourceData          allocator_data) override;

    virtual void GetBufferMemoryRequirements2(const VkBufferMemoryRequirementsInfo2* info,
                                              VkMemoryRequirements2*                 memory_requirements,
                                              ResourceData                           allocator_data) override;

    virtual void GetImageSubresourceLayout(VkImage                    image,
                                           const VkImageSubresource*  subresource,
                                           VkSubresourceLayout*       layout,
                                           const VkSubresourceLayout* original_layout,
                                           ResourceData               allocator_data) override;

    virtual void GetImageMemoryRequirements(VkImage               image,
                                            VkMemoryRequirements* memory_requirements,
                                            ResourceData          allocator_data) override;

    virtual void GetImageMemoryRequirements2(const VkImageMemoryRequirementsInfo2* info,
                                             VkMemoryRequirements2*                memory_requirements,
                                             ResourceData                          allocator_data) override;

    virtual VkResult GetVideoSessionMemoryRequirementsKHR(VkVideoSessionKHR video_session,
                                                          uint32_t*         memory_requirements_count,
                                                          VkVideoSessionMemoryRequirementsKHR* memory_requirements,
                                                          ResourceData                         allocator_data) override;

    virtual VkResult AllocateMemory(const VkMemoryAllocateInfo*  allocate_info,
                                    const VkAllocationCallbacks* allocation_callbacks,
                                    format::HandleId             capture_id,
                                    VkDeviceMemory*              memory,
                                    MemoryData*                  allocator_data) override;

    virtual void FreeMemory(VkDeviceMemory               memory,
                            const VkAllocationCallbacks* allocation_callbacks,
                            MemoryData                   allocator_data) override;

    virtual void GetDeviceMemoryCommitment(VkDeviceMemory memory,
                                           VkDeviceSize*  committed_memory_in_bytes,
                                           MemoryData     allocator_data) override;

    virtual VkResult BindBufferMemory(VkBuffer               buffer,
                                      VkDeviceMemory         memory,
                                      VkDeviceSize           memory_offset,
                                      ResourceData           allocator_buffer_data,
                                      MemoryData             allocator_memory_data,
                                      VkMemoryPropertyFlags* bind_memory_properties) override
    {
        return BindBufferMemory(buffer,
                                memory,
                                memory_offset,
                                allocator_buffer_data,
                                allocator_memory_data,
                                bind_memory_properties,
                                capture_memory_properties_);
    }

    virtual VkResult BindBufferMemory2(uint32_t                      bind_info_count,
                                       const VkBindBufferMemoryInfo* bind_infos,
                                       const ResourceData*           allocator_buffer_datas,
                                       const MemoryData*             allocator_memory_datas,
                                       VkMemoryPropertyFlags*        bind_memory_properties) override;

    virtual VkResult BindImageMemory(VkImage                image,
                                     VkDeviceMemory         memory,
                                     VkDeviceSize           memory_offset,
                                     ResourceData           allocator_image_data,
                                     MemoryData             allocator_memory_data,
                                     VkMemoryPropertyFlags* bind_memory_properties) override
    {
        return BindImageMemory(image,
                               memory,
                               memory_offset,
                               allocator_image_data,
                               allocator_memory_data,
                               bind_memory_properties,
                               capture_memory_properties_);
    }

    virtual VkResult BindImageMemory2(uint32_t                     bind_info_count,
                                      const VkBindImageMemoryInfo* bind_infos,
                                      const ResourceData*          allocator_image_datas,
                                      const MemoryData*            allocator_memory_datas,
                                      VkMemoryPropertyFlags*       bind_memory_properties) override;

    virtual VkResult BindVideoSessionMemory(VkVideoSessionKHR                      video_session,
                                            uint32_t                               bind_info_count,
                                            const VkBindVideoSessionMemoryInfoKHR* bind_infos,
                                            const ResourceData                     allocator_session_data,
                                            const MemoryData*                      allocator_memory_datas,
                                            VkMemoryPropertyFlags*                 bind_memory_properties) override;

    virtual VkResult MapMemory(VkDeviceMemory   memory,
                               VkDeviceSize     offset,
                               VkDeviceSize     size,
                               VkMemoryMapFlags flags,
                               void**           data,
                               MemoryData       allocator_data) override;

    virtual VkResult
    MapMemory2(const VkMemoryMapInfo* memory_map_info, void** data, MemoryData allocator_data) override;

    virtual void UnmapMemory(VkDeviceMemory memory, MemoryData allocator_data) override;

    virtual VkResult UnmapMemory2(const VkMemoryUnmapInfo* memory_unmap_info, MemoryData allocator_data) override;

    virtual VkResult FlushMappedMemoryRanges(uint32_t                   memory_range_count,
                                             const VkMappedMemoryRange* memory_ranges,
                                             const MemoryData*          allocator_datas) override;

    virtual VkResult InvalidateMappedMemoryRanges(uint32_t                   memory_range_count,
                                                  const VkMappedMemoryRange* memory_ranges,
                                                  const MemoryData*          allocator_datas) override;

    virtual VkResult SetDebugUtilsObjectNameEXT(VkDevice                       device,
                                                VkDebugUtilsObjectNameInfoEXT* name_info,
                                                uintptr_t                      allocator_data) override;

    virtual VkResult SetDebugUtilsObjectTagEXT(VkDevice                      device,
                                               VkDebugUtilsObjectTagInfoEXT* tag_info,
                                               uintptr_t                     allocator_data) override;

    virtual VkResult
    WriteMappedMemoryRange(MemoryData allocator_data, uint64_t offset, uint64_t size, const uint8_t* data) override;

    virtual void ReportAllocateMemoryIncompatibility(const VkMemoryAllocateInfo* allocate_info) override;

    virtual void ReportBindBufferIncompatibility(VkBuffer     buffer,
                                                 ResourceData allocator_resource_data,
                                                 MemoryData   allocator_memory_data) override;

    virtual void ReportBindBuffer2Incompatibility(uint32_t                      bind_info_count,
                                                  const VkBindBufferMemoryInfo* bind_infos,
                                                  const ResourceData*           allocator_resource_datas,
                                                  const MemoryData*             allocator_memory_datas) override;

    virtual void ReportBindImageIncompatibility(VkImage      image,
                                                ResourceData allocator_resource_data,
                                                MemoryData   allocator_memory_data) override;

    virtual void ReportBindImage2Incompatibility(uint32_t                     bind_info_count,
                                                 const VkBindImageMemoryInfo* bind_infos,
                                                 const ResourceData*          allocator_resource_datas,
                                                 const MemoryData*            allocator_memory_datas) override;

    virtual void ReportBindVideoSessionIncompatibility(VkVideoSessionKHR                      video_session,
                                                       uint32_t                               bind_info_count,
                                                       const VkBindVideoSessionMemoryInfoKHR* bind_infos,
                                                       const ResourceData                     allocator_resource_data,
                                                       const MemoryData* allocator_memory_datas) override;

    virtual void
    ReportBindAccelerationStructureMemoryNVIncompatibility(uint32_t bind_info_count,
                                                           const VkBindAccelerationStructureMemoryInfoNV* bind_infos,
                                                           const ResourceData* allocator_acc_datas,
                                                           const MemoryData*   allocator_memory_datas) override;

    virtual void ReportQueueBindSparseIncompatibility(VkQueue                 queue,
                                                      uint32_t                bind_info_count,
                                                      const VkBindSparseInfo* bind_infos,
                                                      VkFence                 fence,
                                                      const ResourceData*     allocator_buf_datas,
                                                      const MemoryData*       allocator_buf_mem_datas,
                                                      const ResourceData*     allocator_img_op_datas,
                                                      const MemoryData*       allocator_img_op_mem_datas,
                                                      const ResourceData*     allocator_img_datas,
                                                      const MemoryData*       allocator_img_mem_datas) override;

    // The *Direct entry points are non-virtual dispatchers on VulkanResourceAllocator that open the injected-commands
    // scope and delegate to the virtual methods of this class.  The bind hooks are overridden because rebind's direct
    // binds use the replay memory properties, unlike the replayed binds, which translate from the capture properties.
  protected:
    virtual VkResult BindBufferMemoryDirectImpl(VkBuffer               buffer,
                                                VkDeviceMemory         memory,
                                                VkDeviceSize           memory_offset,
                                                ResourceData           allocator_buffer_data,
                                                MemoryData             allocator_memory_data,
                                                VkMemoryPropertyFlags* bind_memory_properties) override
    {
        return BindBufferMemory(buffer,
                                memory,
                                memory_offset,
                                allocator_buffer_data,
                                allocator_memory_data,
                                bind_memory_properties,
                                replay_memory_properties_);
    }

    virtual VkResult BindImageMemoryDirectImpl(VkImage                image,
                                               VkDeviceMemory         memory,
                                               VkDeviceSize           memory_offset,
                                               ResourceData           allocator_image_data,
                                               MemoryData             allocator_memory_data,
                                               VkMemoryPropertyFlags* bind_memory_properties) override
    {
        return BindImageMemory(image,
                               memory,
                               memory_offset,
                               allocator_image_data,
                               allocator_memory_data,
                               bind_memory_properties,
                               replay_memory_properties_);
    }

    virtual VkResult MapResourceMemoryDirectImpl(VkDeviceSize     size,
                                                 VkMemoryMapFlags flags,
                                                 void**           data,
                                                 ResourceData     allocator_data) override;

    virtual void UnmapResourceMemoryDirectImpl(ResourceData) override {}

  public:
    virtual bool SupportsOpaqueDeviceAddresses() override { return false; }
    virtual bool SupportBindVideoSessionMemory() override { return true; }

    virtual void SetResourceAliasingGroups(const std::vector<AliasingGroup>& groups) override;

    virtual VkResult CreateDataGraphPipelineSession(const VkDataGraphPipelineSessionCreateInfoARM* create_info,
                                                    const VkAllocationCallbacks*                   allocation_callbacks,
                                                    format::HandleId                               capture_id,
                                                    VkDataGraphPipelineSessionARM* data_graph_pipeline_session,
                                                    ResourceData*                  allocator_data) override;

    virtual void DestroyDataGraphPipelineSession(VkDataGraphPipelineSessionARM data_graph_pipeline_session,
                                                 const VkAllocationCallbacks*  allocation_callbacks,
                                                 ResourceData                  allocator_data) override;

    virtual VkResult CreateTensor(const VkTensorCreateInfoARM* create_info,
                                  const VkAllocationCallbacks* allocation_callbacks,
                                  format::HandleId             capture_id,
                                  VkTensorARM*                 tensor,
                                  ResourceData*                allocator_data) override;

    virtual void DestroyTensor(VkTensorARM                  tensor,
                               const VkAllocationCallbacks* allocation_callbacks,
                               ResourceData                 allocator_data) override;

    virtual void GetTensorMemoryRequirementsARM(VkTensorMemoryRequirementsInfoARM* tensor_memory_requirements,
                                                VkMemoryRequirements2*             memory_requirements,
                                                ResourceData                       allocator_data) override;

    virtual VkResult BindDataGraphPipelineSessionMemory(uint32_t bind_info_count,
                                                        const VkBindDataGraphPipelineSessionMemoryInfoARM* bind_infos,
                                                        const ResourceData*    allocator_session_datas,
                                                        const MemoryData*      allocator_memory_datas,
                                                        VkMemoryPropertyFlags* bind_memory_properties) override;

    virtual VkResult BindTensorMemory(uint32_t                         bind_info_count,
                                      const VkBindTensorMemoryInfoARM* bind_infos,
                                      const ResourceData*              allocator_tensor_datas,
                                      const MemoryData*                allocator_memory_datas,
                                      VkMemoryPropertyFlags*           bind_memory_properties) override;

    virtual void SetDeviceMemoryPriority(VkDeviceMemory memory, float priority, MemoryData allocator_data) override;

    virtual VkResult GetMemoryRemoteAddressNV(const VkMemoryGetRemoteAddressInfoNV* memory_get_remote_address_info,
                                              VkRemoteAddressNV*                    address,
                                              MemoryData                            allocator_data) override;

    virtual VkResult CreateAccelerationStructureNV(const VkAccelerationStructureCreateInfoNV* create_info,
                                                   const VkAllocationCallbacks*               allocation_callbacks,
                                                   format::HandleId                           capture_id,
                                                   VkAccelerationStructureNV*                 acc_str,
                                                   ResourceData*                              allocator_data) override;

    virtual void DestroyAccelerationStructureNV(VkAccelerationStructureNV    acc_str,
                                                const VkAllocationCallbacks* allocation_callbacks,
                                                ResourceData                 allocator_data) override;

    virtual void
    GetAccelerationStructureMemoryRequirementsNV(const VkAccelerationStructureMemoryRequirementsInfoNV* info,
                                                 VkMemoryRequirements2KHR* memory_requirements,
                                                 ResourceData              allocator_data) override;

    virtual VkResult BindAccelerationStructureMemoryNV(uint32_t                                       bind_info_count,
                                                       const VkBindAccelerationStructureMemoryInfoNV* bind_infos,
                                                       const ResourceData*    allocator_acc_datas,
                                                       const MemoryData*      allocator_memory_datas,
                                                       VkMemoryPropertyFlags* bind_memory_properties) override;

    virtual VkResult GetMemoryFd(const VkMemoryGetFdInfoKHR* get_fd_info, int* pFd, MemoryData allocator_data) override;

    virtual VkResult QueueBindSparse(VkQueue                 queue,
                                     uint32_t                bind_info_count,
                                     const VkBindSparseInfo* bind_infos,
                                     VkFence                 fence,
                                     ResourceData*           allocator_buf_datas,
                                     const MemoryData*       allocator_buf_mem_datas,
                                     VkMemoryPropertyFlags*  bind_buf_mem_properties,
                                     ResourceData*           allocator_img_op_datas,
                                     const MemoryData*       allocator_img_op_mem_datas,
                                     VkMemoryPropertyFlags*  bind_img_op_mem_properties,
                                     ResourceData*           allocator_img_datas,
                                     const MemoryData*       allocator_img_mem_datas,
                                     VkMemoryPropertyFlags*  bind_img_mem_properties) override;

    virtual uint64_t GetDeviceMemoryOpaqueCaptureAddress(const VkDeviceMemoryOpaqueCaptureAddressInfo* info,
                                                         MemoryData allocator_data) override;

    void ClearStagingResources() override;

  private:
    // VMA hook to clean our internal state (mutexes) when VMA clears blocks of memory
    friend VKAPI_ATTR void VKAPI_CALL
    OnVmaFreeDeviceMemory(VmaAllocator, uint32_t, VkDeviceMemory, VkDeviceSize, void*);

    struct MemoryAllocInfo;

    struct FreeDeleter
    {
        void operator()(uint8_t* ptr) const { std::free(ptr); }
    };
    using ShadowBuffer = std::unique_ptr<uint8_t[], FreeDeleter>;

    // Zero-filled buffer that only commits the pages that get written.
    static ShadowBuffer AllocateShadowBuffer(size_t size);

    struct SubresourceLayouts
    {
        VkImageSubresource  subresource{};
        VkSubresourceLayout original{};
        VkSubresourceLayout rebind{};
    };

    enum MemoryInfoType
    {
        kBasic,           // single: buffer, image
        kSparse,          // array: buffer, image
        kVideoSession,    // array: video_session
        kDataGraphSession // array: data_graph_pipeline_session
    };

    // Create a new allocation for a binding memory case.
    struct VmaMemoryInfo
    {
        MemoryAllocInfo*     memory_info{ nullptr };
        VkMemoryRequirements capture_mem_req{};
        VkMemoryRequirements replay_mem_req{};

        // If requires_dedicated_allocation or prefers_dedicated_allocation is true, the object should have an its own
        // memory, not shared.
        bool requires_dedicated_allocation = false;
        bool prefers_dedicated_allocation  = false;

        VmaAllocationCreateInfo alc_create_info{};
        VkDeviceSize            offset_from_original_device_memory{ 0 };
        uint64_t                reference_count{ 0 };

        VmaAllocation     allocation{ VK_NULL_HANDLE };
        VmaAllocationInfo allocation_info{};

        bool  is_host_visible{ false };
        void* mapped_pointer{ nullptr };

        uint64_t last_write_id{ 0 }; // Last mapped memory write that a buffer copied to this allocation.

        [[nodiscard]] bool is_compatible(VkDeviceSize                   offset,
                                         const VkMemoryRequirements&    capture_req,
                                         const VkMemoryRequirements&    replay_req,
                                         const VmaAllocationCreateInfo& create_info) const
        {
            // If capture_req.size is 0, it means the memory requirement is not recorded in the capture file.
            // It didn't call vkGetImageMemoryRequirements or vkGetBufferMemoryRequirements before, like swapchain
            // images. We can't be sure it's compatible.
            if (capture_req.size == 0)
            {
                return false;
            }

            // memory offset and size is in the range. mem_req and create_info are the same.
            if ((offset >= offset_from_original_device_memory) &&
                ((offset + capture_req.size) <= (offset_from_original_device_memory + capture_mem_req.size)) &&
                ((offset + replay_req.size) <= (offset_from_original_device_memory + replay_mem_req.size)) &&
                (replay_req.alignment == replay_mem_req.alignment) &&
                (replay_req.memoryTypeBits == replay_mem_req.memoryTypeBits) &&
                (create_info.flags == alc_create_info.flags) && (create_info.usage == alc_create_info.usage) &&
                (create_info.requiredFlags == alc_create_info.requiredFlags) &&
                (create_info.preferredFlags == alc_create_info.preferredFlags) &&
                (create_info.memoryTypeBits == alc_create_info.memoryTypeBits) &&
                (create_info.pool == alc_create_info.pool) && (create_info.priority == alc_create_info.priority) &&
                !requires_dedicated_allocation && !prefers_dedicated_allocation)
            {
                // GetRebindOffsetFromOriginalDeviceMemory
                auto offset_from_device_memory = offset - offset_from_original_device_memory + allocation_info.offset;
                // memoryOffset is must be an integer multiple of the VkMemoryRequirements::alignment
                if (offset_from_device_memory % replay_req.alignment == 0)
                {
                    return true;
                }
            }
            return false;
        }
    };

    struct ResourceAllocInfo
    {
        MemoryInfoType                    memory_info_type;
        std::vector<VmaMemoryInfo*>       bound_memory_infos; // VideoSession and sparse could be multiple bindings.
        std::vector<VkMemoryRequirements> capture_mem_reqs{};

        // Capture handle id of the resource, matching the ids a resource aliasing groups block uses.
        format::HandleId capture_id{ format::kNullHandleId };

        VkObjectType  object_type{ VK_OBJECT_TYPE_UNKNOWN };
        VkFlags       usage{ 0 };
        VkImageTiling tiling{};
        uint32_t      height{ 0 };
        bool          uses_extensions{ false };
        VkFormat      format{ VK_FORMAT_UNDEFINED };

        // Captured VkBufferCreateInfo::size. Always present in the stream (unlike the memory
        // requirement size, which is 0 when vkGetBufferMemoryRequirements was never captured), so it
        // provides a captured-space byte-extent for aliasing-overlap detection. 0 for non-buffers.
        VkDeviceSize create_size{ 0 };

        std::string          debug_utils_name;
        std::vector<uint8_t> debug_utils_tag;
        uint64_t             debug_utils_tag_name;

        // Image layouts for performing mapped memory writes to linear images with different capture/replay memory
        // alignments.
        std::vector<SubresourceLayouts> layouts;
    };

    // One resource bound to a captured VkDeviceMemory at a captured offset. Tracked per memory so a
    // later bind can detect aliasing (its captured range overlapping an earlier one) and share the
    // earlier resource's allocation instead of repacking into a separate one.
    struct BoundResourceRange
    {
        uint64_t       object_handle{ 0 };
        VkDeviceSize   offset{ 0 };             // captured memoryOffset
        VkDeviceSize   footprint{ 0 };          // captured byte-extent (capture_req.size, else create_size)
        VmaMemoryInfo* vma_mem_info{ nullptr }; // allocation this resource landed in
        VkDeviceSize   replay_size{ 0 };        // replay byte-extent (replay_req.size) inside that allocation
    };

    struct MemoryAllocInfo
    {
        format::HandleId                                 capture_id{ format::kNullHandleId };
        VkDeviceSize                                     allocation_size{ 0 };
        uint32_t                                         original_index{ std::numeric_limits<uint32_t>::max() };
        std::vector<BoundResourceRange>                  bound_ranges;
        bool                                             is_mapped{ false };
        VkDeviceSize                                     mapped_offset{ 0 };
        AHardwareBuffer*                                 ahb{ nullptr };
        VkDeviceMemory                                   ahb_memory{ VK_NULL_HANDLE };
        VkExternalMemoryHandleTypeFlagBits               import_fd_handle_type{}; // Non-zero if the memory is imported.
        VmaMemoryInfo*                                   imported_mem_info{ nullptr };
        VkBuffer                                         import_dedicated_buffer{ VK_NULL_HANDLE };
        VkImage                                          import_dedicated_image{ VK_NULL_HANDLE };
        ShadowBuffer                                     original_content;
        std::unordered_map<uint64_t, ResourceAllocInfo*> original_objects; // Key is object handle.

        std::vector<std::unique_ptr<VmaMemoryInfo>> vma_mem_infos;

        std::string          debug_utils_name;
        std::vector<uint8_t> debug_utils_tag;
        uint64_t             debug_utils_tag_name;
        bool                 is_free{ false };
    };

    // One aliasing group from a resource aliasing groups meta-data block, plus the shared allocation
    // it is placed in. The allocation is created at the first bind of any of its members.
    struct AliasingGroupInfo
    {
        format::HandleId                                          memory_id{ format::kNullHandleId };
        uint32_t                                                  group_id{ 0 };
        std::unordered_map<format::HandleId, AliasingGroupMember> members;

        VkDeviceSize base_offset{ 0 }; // min captured bind offset over the members
        VkDeviceSize union_size{ 0 };  // extent the shared allocation needs, in replay bytes
        VkDeviceSize alignment{ 0 };   // max replay alignment over the members
        uint32_t     memory_type_bits{ 0 };

        VmaMemoryInfo* allocation{ nullptr };
        bool           abandoned{ false }; // setup failed: every member takes the per-resource path
    };

    // The group a resource belongs to, or null. Keyed by the resource's capture handle id.
    AliasingGroupInfo* FindAliasingGroup(const ResourceAllocInfo& resource_alloc_info,
                                         const MemoryAllocInfo&   memory_alloc_info);

    // The shared allocation a grouped resource binds into, creating it on the group's first bind, or
    // null when the group or this member cannot be honoured and the per-resource path must run.
    VmaMemoryInfo* FindAliasingGroupMemoryInfo(const ResourceAllocInfo&    resource_alloc_info,
                                               MemoryAllocInfo&            memory_alloc_info,
                                               VkDeviceSize                memory_offset,
                                               VkDeviceSize                footprint,
                                               const VkMemoryRequirements& replay_req,
                                               bool                        requires_dedicated_allocation,
                                               bool                        prefers_dedicated_allocation,
                                               VmaMemoryUsage              usage);

    struct StagingResources
    {
        VkCommandBuffer    cmd_buffer;
        VkBuffer           staging_buf;
        VkSemaphore        staging_semaphore;
        VmaAllocation      staging_alloc;
        ResourceAllocInfo* resource_alloc_info;
        size_t             dst_offset;
        VkFence            staging_fence;
    };

    void WriteBoundResource(ResourceAllocInfo* resource_alloc_info,
                            VmaMemoryInfo*     bound_memory_info,
                            VkDeviceSize       src_offset,
                            VkDeviceSize       dst_offset,
                            VkDeviceSize       data_size,
                            const uint8_t*     data);

    void WriteBoundResourceStaging(ResourceAllocInfo* resource_alloc_info,
                                   VmaMemoryInfo*     bound_memory_info,
                                   size_t             src_offset,
                                   size_t             dst_offset,
                                   size_t             data_size,
                                   const uint8_t*     data);

    void WriteBoundResourceDirect(ResourceAllocInfo* resource_alloc_info,
                                  VmaMemoryInfo*     bound_memory_info,
                                  size_t             src_offset,
                                  size_t             dst_offset,
                                  size_t             data_size,
                                  const uint8_t*     data);

    // Identify sub-ranges of resources that overlap with a memory region from their original memory binding.  If the
    // resource overlapped with the original range, the src_offset is the offset from the start of the original
    // resource, the dst_offset is the offset from the start of the new resource allocation, and the data_size is the
    // region of the resource that overlaps with the original memory region.
    bool TranslateMemoryRange(const VmaMemoryInfo* bound_memory_info,
                              VkDeviceSize         oiriginal_start,
                              VkDeviceSize         original_end,
                              VkDeviceSize*        src_offset,
                              VkDeviceSize*        dst_offset,
                              VkDeviceSize*        data_size);

    void UpdateBoundResource(ResourceAllocInfo* resource_alloc_info,
                             VmaMemoryInfo*     bound_memory_info,
                             VkDeviceSize       write_start,
                             VkDeviceSize       write_end,
                             const uint8_t*     data);

    VkResult UpdateMappedMemoryRange(VmaMemoryInfo* bound_memory_info,
                                     VkDeviceSize   oiriginal_start,
                                     VkDeviceSize   original_end,
                                     VkResult (*update_func)(VmaAllocator, VmaAllocation, VkDeviceSize, VkDeviceSize));

    VkResult UpdateMappedMemoryRanges(uint32_t                   memory_range_count,
                                      const VkMappedMemoryRange* memory_ranges,
                                      const MemoryData*          allocator_datas,
                                      VkResult (*update_func)(VmaAllocator, VmaAllocation, VkDeviceSize, VkDeviceSize));

    VmaMemoryUsage GetBufferMemoryUsage(VkBufferUsageFlags          buffer_usage,
                                        VkMemoryPropertyFlags       capture_properties,
                                        const VkMemoryRequirements& replay_requirements);

    VmaMemoryUsage GetImageMemoryUsage(VkImageUsageFlags           image_usage,
                                       VkImageTiling               tiling,
                                       VkMemoryPropertyFlags       capture_properties,
                                       const VkMemoryRequirements& replay_requirements);

    VmaMemoryUsage GetVideoSessionMemoryUsage(VkMemoryPropertyFlags       capture_properties,
                                              const VkMemoryRequirements& replay_requirements);

    VmaMemoryUsage AdjustMemoryUsage(VmaMemoryUsage desired_usage, const VkMemoryRequirements& replay_requirements);

    void ReportBindIncompatibility(const ResourceData* allocator_resource_datas, uint32_t resource_count);

    VkResult BindBufferMemory(VkBuffer                                buffer,
                              VkDeviceMemory                          memory,
                              VkDeviceSize                            memory_offset,
                              ResourceData                            allocator_buffer_data,
                              MemoryData                              allocator_memory_data,
                              VkMemoryPropertyFlags*                  bind_memory_properties,
                              const VkPhysicalDeviceMemoryProperties& device_memory_properties);

    VkResult AllocateAHBMemory(MemoryAllocInfo* memory_alloc_info, const VkImage image);

    VkResult BindImageMemory(VkImage                                 image,
                             VkDeviceMemory                          memory,
                             VkDeviceSize                            memory_offset,
                             ResourceData                            allocator_image_data,
                             MemoryData                              allocator_memory_data,
                             VkMemoryPropertyFlags*                  bind_memory_properties,
                             const VkPhysicalDeviceMemoryProperties& device_memory_properties);

    void SetBindingDebugUtilsNameAndTag(const MemoryAllocInfo*   memory_alloc_info,
                                        const ResourceAllocInfo* resource_alloc_info,
                                        VkDeviceMemory           device_memory,
                                        uint64_t                 resource_handle);

    VkResult AllocateMemoryForBuffer(VkBuffer                                buffer,
                                     VkDeviceSize                            memory_offset,
                                     const VkPhysicalDeviceMemoryProperties& device_memory_properties,
                                     ResourceAllocInfo&                      resource_alloc_info,
                                     MemoryAllocInfo&                        memory_alloc_info,
                                     VmaMemoryInfo**                         vma_mem_info);

    VkResult AllocateMemoryForImage(VkImage                                 image,
                                    VkDeviceSize                            memory_offset,
                                    const VkPhysicalDeviceMemoryProperties& device_memory_properties,
                                    ResourceAllocInfo&                      resource_alloc_info,
                                    MemoryAllocInfo&                        memory_alloc_info,
                                    VmaMemoryInfo**                         vma_mem_info);

    VmaMemoryUsage GetTensorMemoryUsage(VkTensorUsageFlagsARM       tensor_usage,
                                        VkMemoryPropertyFlags       capture_properties,
                                        const VkMemoryRequirements& replay_requirements);

    VkResult AllocateMemoryForTensor(VkTensorARM                             tensor,
                                     VkDeviceSize                            memory_offset,
                                     const VkPhysicalDeviceMemoryProperties& device_memory_properties,
                                     ResourceAllocInfo&                      resource_alloc_info,
                                     MemoryAllocInfo&                        memory_alloc_info,
                                     VmaMemoryInfo**                         vma_mem_info);

    VkResult InitializeDataGraphPipelineSessionMemory(VkDataGraphPipelineSessionARM session,
                                                      ResourceAllocInfo*            resource_alloc_info);

    // Aliasing detection: if the resource's captured range [memory_offset, memory_offset+footprint)
    // overlaps a resource already bound to this memory, the two alias. Returns that existing resource's
    // VmaMemoryInfo so the newcomer binds into the same allocation at its captured relative offset;
    // the existing GetRebindOffsetFromVMA math then places it. Returns nullptr when there is no
    // overlap (use the per-resource path) or when the alias cannot be reproduced (warns).
    VmaMemoryInfo* FindAliasedMemoryInfo(const MemoryAllocInfo&      memory_alloc_info,
                                         VkDeviceSize                memory_offset,
                                         VkDeviceSize                footprint,
                                         const VkMemoryRequirements& replay_req,
                                         bool                        requires_dedicated_allocation,
                                         bool                        prefers_dedicated_allocation,
                                         VkObjectType                object_type);

    // True if placing a resource at [local, local + replay_size) inside an allocation would overlap
    // a resource already bound there that it does not alias in the capture. Replay sizes differ from
    // captured ones, so a join can collide with a resource the application kept separate.
    // Also true if an image or tensor that grows at replay would cover more of a buffer it aliases.
    // warn: log why the share is refused.
    bool OverlapsUnaliasedResource(const MemoryAllocInfo& memory_alloc_info,
                                   const VmaMemoryInfo*   allocation,
                                   VkDeviceSize           memory_offset,
                                   VkDeviceSize           footprint,
                                   VkDeviceSize           local,
                                   VkDeviceSize           replay_size,
                                   VkObjectType           object_type,
                                   bool                   warn) const;

    // Drop an object's entries from bound_ranges (on destroy or after a failed bind), so later
    // binds do not test overlap against a resource that is not actually bound.
    void RemoveBoundRange(MemoryAllocInfo& memory_alloc_info, uint64_t object_handle);

    // If it's bind by vma function, like vmaBindBufferMemory2, vmaBindBufferImage2, get the offset from it.
    VkDeviceSize GetRebindOffsetFromVMA(VkDeviceSize original_offset, const VmaMemoryInfo& vma_mem_info);

    // If it bind by vk function, like vkBindVideoSessionMemory, vkQueueBindSparse, get the offset from it.
    VkDeviceSize GetRebindOffsetFromOriginalDeviceMemory(VkDeviceSize         original_offset,
                                                         const VmaMemoryInfo& vma_mem_info);

    VkResult VmaAllocateMemory(MemoryAllocInfo&            memory_alloc_info,
                               VkDeviceSize                original_offset,
                               const VkMemoryRequirements& capture_mem_req,
                               const VkMemoryRequirements& replay_mem_req,
                               bool                        requires_dedicated_allocation,
                               bool                        prefers_dedicated_allocation,
                               VkBuffer                    dedicated_buffer,
                               VkImage                     dedicated_image,
                               VmaMemoryUsage              usage,
                               const ResourceAllocInfo&    resource_alloc_info,
                               VmaMemoryInfo**             vma_mem_info);

    // Creates the payload of imported external memory on the replay device and imports it. The memory type is chosen
    // from replay_req and create_info like other rebind allocations, and the import uses the same type and size as the
    // exported payload.
    VkResult AllocateImportedMemory(MemoryAllocInfo&               memory_alloc_info,
                                    VkDeviceSize                   memory_offset,
                                    const VkMemoryRequirements&    capture_req,
                                    const VkMemoryRequirements&    replay_req,
                                    const VmaAllocationCreateInfo& create_info,
                                    const ResourceAllocInfo&       resource_alloc_info,
                                    VmaMemoryInfo**                vma_mem_info);

    // Finds an allocation this resource can reuse at its captured offset. Skips blocks VMA made dedicated, and blocks
    // where the resource would overlap a bound resource it does not alias in the capture (footprint 0: not checked).
    bool FindVmaMemoryInfo(MemoryAllocInfo&               memory_alloc_info,
                           VkDeviceSize                   original_offset,
                           const VkMemoryRequirements&    capture_mem_req,
                           const VkMemoryRequirements&    replay_mem_req,
                           bool                           requires_dedicated_allocation,
                           bool                           prefers_dedicated_allocation,
                           const VmaAllocationCreateInfo& alc_create_info,
                           VkDeviceSize                   footprint,
                           VkObjectType                   object_type,
                           VmaMemoryInfo**                vma_mem_info) const;

    void RemoveVmaMemoryInfo(ResourceAllocInfo& resource_alloc_info, uint64_t object_handle);

    void UpdateAllocInfo(ResourceAllocInfo&     resource_alloc_info,
                         uint64_t               object_handle,
                         MemoryInfoType         memory_info_type,
                         MemoryAllocInfo&       memory_alloc_info,
                         VmaMemoryInfo&         vma_mem_info,
                         VkMemoryPropertyFlags& bind_memory_property);

    template <typename T, typename S>
    void RebindSparseMemory(const T&                     original_memory_bind,
                            T&                           modified_memory_bind,
                            ResourceAllocInfo*           res_alloc_info,
                            MemoryAllocInfo*             mem_alloc_info,
                            S&                           vma_mem_blocks,
                            std::vector<VmaMemoryInfo*>& vma_memory_infos,
                            VkBuffer                     buffer,
                            VkImage                      image,
                            const std::string&           type_string,
                            VkDeviceSize                 alloc_size);

    // returns a mutex associated with the given VkDeviceMemory block, creating one if needed.
    // used to replicate the synchronization previously provided by VmaDeviceMemoryBlock::m_MapAndBindMutex,
    // which became private in VMA 3.3.0.
    std::mutex& GetOrCreateBlockMutex(VkDeviceMemory device_memory);

    VmaAllocator                     allocator_;
    VmaVulkanFunctions               vma_functions_;
    VkPhysicalDeviceType             capture_device_type_;
    VkPhysicalDeviceMemoryProperties capture_memory_properties_;
    VkCommandPool                    cmd_pool_      = VK_NULL_HANDLE;
    VkQueue                          staging_queue_ = VK_NULL_HANDLE;
    uint32_t                         staging_queue_family_{};
    uint64_t                         mapped_write_id_{ 0 }; // Counts the calls to WriteMappedMemoryRange.

    //! define a general minimum alignment for buffers
    uint32_t min_buffer_alignment_ = 128;

    std::vector<StagingResources> staging_resources_{};

    // external per-block mutexes replacing VmaDeviceMemoryBlock::m_MapAndBindMutex (now private in VMA 3.3.0).
    // use VkDeviceMemory-handles as key to cover all allocations sharing the same block.
    std::mutex                                                      block_mutexes_guard_;
    std::unordered_map<VkDeviceMemory, std::unique_ptr<std::mutex>> block_mutexes_;

    // Aliasing groups from the capture's resource aliasing groups meta-data blocks, by capture memory
    // id then group id, plus the group each grouped resource belongs to, by capture handle id.
    std::unordered_map<format::HandleId, std::unordered_map<uint32_t, AliasingGroupInfo>> aliasing_groups_;
    std::unordered_map<format::HandleId, AliasingGroupInfo*>                              resource_aliasing_groups_;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_REBIND_ALLOCATOR_H
