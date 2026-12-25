/*
** Copyright (c) 2018-2020 Valve Corporation
** Copyright (c) 2018-2020 LunarG, Inc.
** Copyright (c) 2026 Arm Limited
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

#ifndef GFXRECON_DECODE_VULKAN_DECODER_BASE_H
#define GFXRECON_DECODE_VULKAN_DECODER_BASE_H

#include "decode/api_decoder.h"
#include "format/api_call_id.h"
#include "format/format.h"
#include "format/platform_types.h"
#include "generated/generated_vulkan_consumer.h"
#include "generated/generated_vulkan_command_decoders.h"
#include "util/defines.h"
#include "decoder_util.h"

#include "vulkan/vulkan.h"

#include <algorithm>
#include <vector>
#include <unordered_map>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

class VulkanDecoderBase : public ApiDecoder
{
  public:
    VulkanDecoderBase() {}

    virtual ~VulkanDecoderBase() override {}

    void AddConsumer(VulkanConsumer* consumer) { consumers_.push_back(consumer); }

    void RemoveConsumer(VulkanConsumer* consumer)
    {
        consumers_.erase(std::remove(consumers_.begin(), consumers_.end(), consumer));
    }

    virtual void WaitIdle() override;

    virtual void StartLooping() override;

    virtual bool IsComplete(uint64_t block_index) override
    {
        return decode::IsComplete<VulkanConsumer*>(consumers_, block_index);
    }

    virtual bool SupportsApiCall(format::ApiCallId call_id) override
    {
        return (format::GetApiCallFamily(call_id) == format::ApiFamilyId::ApiFamily_Vulkan);
    }

    virtual bool SupportsMetaDataId(format::MetaDataId meta_data_id) override
    {
        // For backwards compatibility, an encoded API of ApiFamily_None indicates the Vulkan API.
        format::ApiFamilyId api = format::GetMetaDataApi(meta_data_id);
        return (api == format::ApiFamilyId::ApiFamily_None) || (api == format::ApiFamilyId::ApiFamily_Vulkan);
    }

    virtual void DecodeFunctionCall(format::ApiCallId  call_id,
                                    const ApiCallInfo& call_options,
                                    const uint8_t*     parameter_buffer,
                                    size_t             buffer_size) override;

    virtual void DispatchStateBeginMarker(uint64_t frame_number) override;

    virtual void DispatchStateEndMarker(uint64_t frame_number) override;

    virtual void DispatchFrameEndMarker(uint64_t frame_number) override;

    virtual void DispatchDisplayMessageCommand(format::ThreadId thread_id, const std::string& message) override;

    virtual void DispatchFillMemoryCommand(
        format::ThreadId thread_id, uint64_t memory_id, uint64_t offset, uint64_t size, const uint8_t* data) override;

    virtual void
    DispatchFillMemoryResourceValueCommand(const format::FillMemoryResourceValueCommandHeader& command_header,
                                           const uint8_t*                                      data) override;

    virtual void DispatchResizeWindowCommand(format::ThreadId thread_id,
                                             format::HandleId surface_id,
                                             uint32_t         width,
                                             uint32_t         height) override;

    virtual void DispatchResizeWindowCommand2(format::ThreadId thread_id,
                                              format::HandleId surface_id,
                                              uint32_t         width,
                                              uint32_t         height,
                                              uint32_t         pre_transform) override;

    virtual void
    DispatchCreateHardwareBufferCommand(format::ThreadId                                    thread_id,
                                        format::HandleId                                    device_id,
                                        format::HandleId                                    memory_id,
                                        uint64_t                                            buffer_id,
                                        uint32_t                                            format,
                                        uint32_t                                            width,
                                        uint32_t                                            height,
                                        uint32_t                                            stride,
                                        uint64_t                                            usage,
                                        uint32_t                                            layers,
                                        const std::vector<format::HardwareBufferPlaneInfo>& plane_info) override;

    virtual void DispatchDestroyHardwareBufferCommand(format::ThreadId thread_id, uint64_t buffer_id) override;

    virtual void DispatchCreateHeapAllocationCommand(format::ThreadId thread_id,
                                                     uint64_t         allocation_id,
                                                     uint64_t         allocation_size) override;

    virtual void DispatchSetDevicePropertiesCommand(format::ThreadId   thread_id,
                                                    format::HandleId   physical_device_id,
                                                    uint32_t           api_version,
                                                    uint32_t           driver_version,
                                                    uint32_t           vendor_id,
                                                    uint32_t           device_id,
                                                    uint32_t           device_type,
                                                    const uint8_t      pipeline_cache_uuid[format::kUuidSize],
                                                    const std::string& device_name) override;

    virtual void
    DispatchSetDeviceMemoryPropertiesCommand(format::ThreadId                             thread_id,
                                             format::HandleId                             physical_device_id,
                                             const std::vector<format::DeviceMemoryType>& memory_types,
                                             const std::vector<format::DeviceMemoryHeap>& memory_heaps) override;

    virtual void DispatchSetOpaqueAddressCommand(format::ThreadId thread_id,
                                                 format::HandleId device_id,
                                                 format::HandleId object_id,
                                                 uint64_t         address) override;

    void DispatchSetOpaqueDescriptorDataCommand(format::ThreadId thread_id,
                                                format::HandleId device_id,
                                                format::HandleId object_id,
                                                uint32_t         data_size,
                                                const uint8_t*   data) override;

    virtual void DispatchSetRayTracingShaderGroupHandlesCommand(format::ThreadId thread_id,
                                                                format::HandleId device_id,
                                                                format::HandleId pipeline_id,
                                                                size_t           data_size,
                                                                const uint8_t*   data) override;

    virtual void
    DispatchSetSwapchainImageStateCommand(format::ThreadId                                    thread_id,
                                          format::HandleId                                    device_id,
                                          format::HandleId                                    swapchain_id,
                                          uint32_t                                            last_presented_image,
                                          const std::vector<format::SwapchainImageStateInfo>& image_state) override;

    virtual void DispatchBeginResourceInitCommand(format::ThreadId thread_id,
                                                  format::HandleId device_id,
                                                  uint64_t         max_resource_size,
                                                  uint64_t         max_copy_size) override;

    virtual void DispatchEndResourceInitCommand(format::ThreadId thread_id, format::HandleId device_id) override;

    virtual void DispatchInitBufferCommand(format::ThreadId thread_id,
                                           format::HandleId device_id,
                                           format::HandleId buffer_id,
                                           uint64_t         data_size,
                                           const uint8_t*   data) override;

    void DispatchInitTensorCommand(format::ThreadId thread_id,
                                   format::HandleId device_id,
                                   format::HandleId tensor_id,
                                   uint64_t         data_size,
                                   const uint8_t*   data) override;

    virtual void DispatchInitImageCommand(format::ThreadId             thread_id,
                                          format::HandleId             device_id,
                                          format::HandleId             image_id,
                                          uint64_t                     data_size,
                                          uint32_t                     aspect,
                                          uint32_t                     layout,
                                          const std::vector<uint64_t>& level_sizes,
                                          const uint8_t*               data) override;

    virtual void DispatchInitSubresourceCommand(const format::InitSubresourceCommandHeader& command_header,
                                                const uint8_t*                              data) override;

    virtual void DispatchSetTlasToBlasDependencyCommand(format::HandleId                     tlas,
                                                        const std::vector<format::HandleId>& blases) override;

    virtual void DispatchExeFileInfo(format::ThreadId thread_id, const format::ExeFileInfoBlock& info) override;

    virtual void DispatchCaptureStartQueueSubmitIndexCommand(format::ThreadId thread_id,
                                                             uint64_t         queue_submit_index) override;

    virtual void DispatchSetEnvironmentVariablesCommand(const format::SetEnvironmentVariablesCommand& header,
                                                        const char* env_string) override;

    virtual void SetCurrentBlockIndex(uint64_t block_index) override;

    virtual void SetCurrentFrameNumber(uint64_t frame_number) override;

    void DispatchVulkanAccelerationStructuresBuildMetaCommand(const uint8_t* parameter_buffer,
                                                              size_t         buffer_size) override;

    void DispatchVulkanAccelerationStructuresCopyMetaCommand(const uint8_t* parameter_buffer,
                                                             size_t         buffer_size) override;

    void DispatchVulkanAccelerationStructuresWritePropertiesMetaCommand(const uint8_t* parameter_buffer,
                                                                        size_t         buffer_size) override;

    void DispatchResourceAliasingGroupsCommand(const uint8_t* parameter_buffer, size_t buffer_size) override;

    virtual void DispatchExecuteBlocksFromFile(format::ThreadId   thread_id,
                                               uint32_t           n_blocks,
                                               int64_t            offset,
                                               const std::string& filename) override;

  protected:
    const std::vector<VulkanConsumer*>& GetConsumers() const { return consumers_; }

    // Decodes one command and delivers it to each Consumer, in order, and returns the bytes read. Command is the
    // command API element, passed as a tag. Creates the command's Decoded_ wrapper, binding::DecodedTypeOf_t<Command>,
    // and its Arguments on the stack; calls Decode for the wrapper; calls Emit; calls Epilog.
    // NOTE: MUST be called between DecodeAllocator::Begin() and End(): the decoders the wrapper holds allocate from it.
    // Defined in decode/vulkan_decode_command_impl.h.
    template <typename Command>
    size_t DecodeCommand(Command, const ApiCallInfo& call_info, const uint8_t* parameter_buffer, size_t buffer_size);

  private:
    // Copies the simple parameters into wrapper.args with CopyDecodedValueToArgs, then calls
    // Process(wrapper.call_info, wrapper.args) on each Consumer. Defined in decode/vulkan_decode_command_impl.h.
    template <typename Wrapper>
    void Emit(Wrapper& wrapper);

    // Epilog is the step after the Consumers have processed a command. It does nothing for a command with no
    // overload below.
    template <typename Wrapper>
    void Epilog(Wrapper&)
    {}

    // Keeps the decoders of a create call that a deferred operation completes: the pipelines are created when the
    // operation is joined, after this call's wrapper is destroyed. Stops DecodeAllocator from clearing at End() until
    // the join.
    void Epilog(Decoded_vkCreateRayTracingPipelinesKHR& wrapper);

    // Releases the decoders the create call kept for the operation, and lets DecodeAllocator clear at End() again.
    void Epilog(Decoded_vkDeferredOperationJoinKHR& wrapper);

  private:
    std::vector<VulkanConsumer*> consumers_;

    struct DeferredOperationFunctionCallData
    {
        StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoKHR> pCreateInfos;
        StructPointerDecoder<Decoded_VkAllocationCallbacks>             pAllocator;
        HandlePointerDecoder<VkPipeline>                                pPipelines;
    };
    std::unordered_map<format::HandleId, DeferredOperationFunctionCallData> record_deferred_operation_function_call;
};

// Decodes the parameters of one command into its wrapper and returns the bytes read. DecodeCommand calls the
// overload for the wrapper, and calls the field walk for a wrapper with none. These commands have no Schema; each
// overload decodes into wrapper->args, as dev's decoder did, and their CopyDecodedValueToArgs below fills
// decoded_value from it.

// Reads the three handles, then pData with DescriptorUpdateTemplateDecoder.
size_t Decode(const uint8_t* buffer, size_t buffer_size, Decoded_vkUpdateDescriptorSetWithTemplate* wrapper);
size_t Decode(const uint8_t* buffer, size_t buffer_size, Decoded_vkUpdateDescriptorSetWithTemplateKHR* wrapper);

// Reads the three handles and set, then pData with DescriptorUpdateTemplateDecoder.
size_t Decode(const uint8_t* buffer, size_t buffer_size, Decoded_vkCmdPushDescriptorSetWithTemplate* wrapper);
size_t Decode(const uint8_t* buffer, size_t buffer_size, Decoded_vkCmdPushDescriptorSetWithTemplateKHR* wrapper);

// Reads the two parameters, then the template data, into the pData of the Decoded_VkPushDescriptorSetWithTemplateInfo
// that pPushDescriptorSetWithTemplateInfo decodes: the capture holds that data after the parameters.
size_t Decode(const uint8_t* buffer, size_t buffer_size, Decoded_vkCmdPushDescriptorSetWithTemplate2* wrapper);
size_t Decode(const uint8_t* buffer, size_t buffer_size, Decoded_vkCmdPushDescriptorSetWithTemplate2KHR* wrapper);

// The CopyDecodedValueToArgs of these commands, which Emit calls before the Consumers run. In these custom decodes the
// values are recorded in args at the moment, so the copy runs in reverse: it fills *wrapper.decoded_value from
// wrapper.args, as the walk fills it for a command with a Schema, a handle as null and a pointer as the decoder's
// data, and returns wrapper.args.
// NOTE: wrapper.decoded_value MUST point at the wrapper's struct_type.
args::UpdateDescriptorSetWithTemplate&    CopyDecodedValueToArgs(Decoded_vkUpdateDescriptorSetWithTemplate& wrapper);
args::UpdateDescriptorSetWithTemplateKHR& CopyDecodedValueToArgs(Decoded_vkUpdateDescriptorSetWithTemplateKHR& wrapper);
args::CmdPushDescriptorSetWithTemplate&   CopyDecodedValueToArgs(Decoded_vkCmdPushDescriptorSetWithTemplate& wrapper);
args::CmdPushDescriptorSetWithTemplateKHR&
                                         CopyDecodedValueToArgs(Decoded_vkCmdPushDescriptorSetWithTemplateKHR& wrapper);
args::CmdPushDescriptorSetWithTemplate2& CopyDecodedValueToArgs(Decoded_vkCmdPushDescriptorSetWithTemplate2& wrapper);
args::CmdPushDescriptorSetWithTemplate2KHR&
CopyDecodedValueToArgs(Decoded_vkCmdPushDescriptorSetWithTemplate2KHR& wrapper);

// Decodes a VkBaseOutStructure* parameter (vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM
// pProperties): the structure it points at is selected by its sType, which DecodeBaseHeader reads and
// Decoded_VkBaseOutStructure::AllocateAppropriate allocates for. The field walk calls Decode on the stored
// StructPointerDecoder, so the selection is this specialization and the walk needs no branch for it.
// NOTE: MUST be declared before the walk is instantiated for such a parameter; it is, through this header.
template <>
size_t StructPointerDecoder<Decoded_VkBaseOutStructure>::Decode(const uint8_t* buffer, size_t buffer_size);

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_DECODER_BASE_H
