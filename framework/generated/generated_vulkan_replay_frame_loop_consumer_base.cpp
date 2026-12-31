/*
** Copyright (c) 2018-2023 Valve Corporation
** Copyright (c) 2018-2026 LunarG, Inc.
** Copyright (c) 2023 Advanced Micro Devices, Inc.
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

/*
** This file is generated from the Khronos Vulkan XML API Registry.
**
*/

#include "generated/generated_vulkan_replay_consumer.h"
#include "generated/generated_vulkan_replay_frame_loop_consumer_base.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)


void VulkanReplayFrameLoopConsumerBase::Process_vkCreateInstance(
    const ApiCallInfo&                          call_info,
    args::CreateInstance&                       args)
{
    if (OnCreate(args.pInstance))
    {
        VulkanReplayConsumer::Process_vkCreateInstance(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyInstance(
    const ApiCallInfo&                          call_info,
    args::DestroyInstance&                      args)
{
    if (OnDestroy(args.instance))
    {
        VulkanReplayConsumer::Process_vkDestroyInstance(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDevice(
    const ApiCallInfo&                          call_info,
    args::CreateDevice&                         args)
{
    if (OnCreate(args.pDevice))
    {
        VulkanReplayConsumer::Process_vkCreateDevice(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyDevice(
    const ApiCallInfo&                          call_info,
    args::DestroyDevice&                        args)
{
    if (OnDestroy(args.device))
    {
        VulkanReplayConsumer::Process_vkDestroyDevice(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkAllocateMemory(
    const ApiCallInfo&                          call_info,
    args::AllocateMemory&                       args)
{
    if (OnCreate(args.pMemory))
    {
        VulkanReplayConsumer::Process_vkAllocateMemory(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindBufferMemory(
    const ApiCallInfo&                          call_info,
    args::BindBufferMemory&                     args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindBufferMemory(call_info, args);
    }
    else
    {
        // We need to bind the memory if the object hasn't been bound
        // or if it's being bound to a different memory
        bool need_bind = !boundMemory.contains(args.buffer);
        if (!need_bind)
        {
            format::HandleId old_memory = boundMemory[args.buffer];
            need_bind = old_memory != args.memory;
        }

        if (need_bind)
        {
            VulkanReplayConsumer::Process_vkBindBufferMemory(call_info, args);
            boundMemory[args.buffer] = args.memory;
        }
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindImageMemory(
    const ApiCallInfo&                          call_info,
    args::BindImageMemory&                      args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindImageMemory(call_info, args);
    }
    else
    {
        // We need to bind the memory if the object hasn't been bound
        // or if it's being bound to a different memory
        bool need_bind = !boundMemory.contains(args.image);
        if (!need_bind)
        {
            format::HandleId old_memory = boundMemory[args.image];
            need_bind = old_memory != args.memory;
        }

        if (need_bind)
        {
            VulkanReplayConsumer::Process_vkBindImageMemory(call_info, args);
            boundMemory[args.image] = args.memory;
        }
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkQueueBindSparse(
    const ApiCallInfo&                          call_info,
    args::QueueBindSparse&                      args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkQueueBindSparse(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateFence(
    const ApiCallInfo&                          call_info,
    args::CreateFence&                          args)
{
    if (OnCreate(args.pFence))
    {
        VulkanReplayConsumer::Process_vkCreateFence(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyFence(
    const ApiCallInfo&                          call_info,
    args::DestroyFence&                         args)
{
    if (OnDestroy(args.fence))
    {
        VulkanReplayConsumer::Process_vkDestroyFence(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateSemaphore(
    const ApiCallInfo&                          call_info,
    args::CreateSemaphore&                      args)
{
    if (OnCreate(args.pSemaphore))
    {
        VulkanReplayConsumer::Process_vkCreateSemaphore(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroySemaphore(
    const ApiCallInfo&                          call_info,
    args::DestroySemaphore&                     args)
{
    if (OnDestroy(args.semaphore))
    {
        VulkanReplayConsumer::Process_vkDestroySemaphore(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateQueryPool(
    const ApiCallInfo&                          call_info,
    args::CreateQueryPool&                      args)
{
    if (OnCreate(args.pQueryPool))
    {
        VulkanReplayConsumer::Process_vkCreateQueryPool(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyQueryPool(
    const ApiCallInfo&                          call_info,
    args::DestroyQueryPool&                     args)
{
    if (OnDestroy(args.queryPool))
    {
        VulkanReplayConsumer::Process_vkDestroyQueryPool(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateBuffer(
    const ApiCallInfo&                          call_info,
    args::CreateBuffer&                         args)
{
    if (OnCreate(args.pBuffer))
    {
        VulkanReplayConsumer::Process_vkCreateBuffer(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyBuffer(
    const ApiCallInfo&                          call_info,
    args::DestroyBuffer&                        args)
{
    if (OnDestroy(args.buffer))
    {
        VulkanReplayConsumer::Process_vkDestroyBuffer(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateImage(
    const ApiCallInfo&                          call_info,
    args::CreateImage&                          args)
{
    if (OnCreate(args.pImage))
    {
        VulkanReplayConsumer::Process_vkCreateImage(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyImage(
    const ApiCallInfo&                          call_info,
    args::DestroyImage&                         args)
{
    if (OnDestroy(args.image))
    {
        VulkanReplayConsumer::Process_vkDestroyImage(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateImageView(
    const ApiCallInfo&                          call_info,
    args::CreateImageView&                      args)
{
    if (OnCreate(args.pView))
    {
        VulkanReplayConsumer::Process_vkCreateImageView(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyImageView(
    const ApiCallInfo&                          call_info,
    args::DestroyImageView&                     args)
{
    if (OnDestroy(args.imageView))
    {
        VulkanReplayConsumer::Process_vkDestroyImageView(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyCommandPool(
    const ApiCallInfo&                          call_info,
    args::DestroyCommandPool&                   args)
{
    if (OnDestroy(args.commandPool))
    {
        VulkanReplayConsumer::Process_vkDestroyCommandPool(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkAllocateCommandBuffers(
    const ApiCallInfo&                          call_info,
    args::AllocateCommandBuffers&               args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkAllocateCommandBuffers(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkFreeCommandBuffers(
    const ApiCallInfo&                          call_info,
    args::FreeCommandBuffers&                   args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkFreeCommandBuffers(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateEvent(
    const ApiCallInfo&                          call_info,
    args::CreateEvent&                          args)
{
    if (OnCreate(args.pEvent))
    {
        VulkanReplayConsumer::Process_vkCreateEvent(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyEvent(
    const ApiCallInfo&                          call_info,
    args::DestroyEvent&                         args)
{
    if (OnDestroy(args.event))
    {
        VulkanReplayConsumer::Process_vkDestroyEvent(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateBufferView(
    const ApiCallInfo&                          call_info,
    args::CreateBufferView&                     args)
{
    if (OnCreate(args.pView))
    {
        VulkanReplayConsumer::Process_vkCreateBufferView(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyBufferView(
    const ApiCallInfo&                          call_info,
    args::DestroyBufferView&                    args)
{
    if (OnDestroy(args.bufferView))
    {
        VulkanReplayConsumer::Process_vkDestroyBufferView(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateShaderModule(
    const ApiCallInfo&                          call_info,
    args::CreateShaderModule&                   args)
{
    if (OnCreate(args.pShaderModule))
    {
        VulkanReplayConsumer::Process_vkCreateShaderModule(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyShaderModule(
    const ApiCallInfo&                          call_info,
    args::DestroyShaderModule&                  args)
{
    if (OnDestroy(args.shaderModule))
    {
        VulkanReplayConsumer::Process_vkDestroyShaderModule(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreatePipelineCache(
    const ApiCallInfo&                          call_info,
    args::CreatePipelineCache&                  args)
{
    if (OnCreate(args.pPipelineCache))
    {
        VulkanReplayConsumer::Process_vkCreatePipelineCache(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyPipelineCache(
    const ApiCallInfo&                          call_info,
    args::DestroyPipelineCache&                 args)
{
    if (OnDestroy(args.pipelineCache))
    {
        VulkanReplayConsumer::Process_vkDestroyPipelineCache(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkMergePipelineCaches(
    const ApiCallInfo&                          call_info,
    args::MergePipelineCaches&                  args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkMergePipelineCaches(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateComputePipelines(
    const ApiCallInfo&                          call_info,
    args::CreateComputePipelines&               args)
{
    // Pass the call along unchanged if we are not looping.
    if (!getFrameLoopInfo().IsLooping())
    {
        VulkanReplayConsumer::Process_vkCreateComputePipelines(call_info, args);
        return;
    }

    format::HandleId* capture_ids = args.pPipelines.GetPointerMutable();

    const std::vector<uint32_t> to_create = lifetime_tracker_.OnAllocate(args.pPipelines.GetSpan()).indices;

    if (to_create.empty())
    {
        // Every handle in this batch already exists from an earlier loop iteration.
        return;
    }

    if (to_create.size() == args.createInfoCount)
    {
        // Nothing pre-exists; take the normal batched path.
        VulkanReplayConsumer::Process_vkCreateComputePipelines(call_info, args);
        return;
    }

    // Mixed case: some handles in this batch already exist, others do not.
    VkComputePipelineCreateInfo* raw_infos  = args.pCreateInfos.GetPointer();
    Decoded_VkComputePipelineCreateInfo* meta_infos = args.pCreateInfos.GetMetaStructPointer();

    const uint32_t original_count_value = args.createInfoCount;
    const size_t original_pCreateInfos_length = args.pCreateInfos.GetLength();
    const size_t original_pPipelines_length = args.pPipelines.GetLength();

    for (uint32_t i : to_create)
    {
        format::HandleId target_capture_id = capture_ids[i];

        // Move index i into slot 0 so Process_vkCreateComputePipelines/driver code (which
        // always starts at index 0) operates on the VkPipeline we actually want.
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
        // meta_infos[x].stage is a pointer to a separately-allocated Decoded_<Type>
        // with its own decoded_value pointer, set at decode time to
        // &raw_infos[<original index>].stage. Swapping the outer wrapper above
        // does not update this nested pointer, so it must be re-pointed here too, or
        // handle-mapping code will write the mapped handle into the wrong raw_infos
        // slot, leaving this slot's embedded field unset.
        meta_infos[0].stage->decoded_value = &raw_infos[0].stage;
        meta_infos[i].stage->decoded_value = &raw_infos[i].stage;
        std::swap(capture_ids[0], capture_ids[i]);

        // Restrict this call to a single create info/handle. Process_vkCreateComputePipelines()
        // and anything it calls may consult either args.createInfoCount or the
        // independently-tracked decoded length (GetLength()) of each
        // args.createInfoCount-sized array to determine how many entries to
        // process, so both must be overridden to make this call operate on
        // only slot 0. Each array's length is restored below so that the
        // full-length raw_infos/meta_infos/capture_ids arrays remain valid
        // for the swap-based indexing used on the next to_create entry.
        args.createInfoCount = 1;
        args.pCreateInfos.SetLength(1);
        args.pPipelines.SetLength(1);

        VulkanReplayConsumer::Process_vkCreateComputePipelines(call_info, args);

        args.createInfoCount = original_count_value;
        args.pCreateInfos.SetLength(original_pCreateInfos_length);
        args.pPipelines.SetLength(original_pPipelines_length);

        // args.pPipelines.SetHandleLength(), called internally by Process_vkCreateComputePipelines()
        // above, (re)allocates args.pPipelines's handle buffer to exactly args.createInfoCount = 1
        // elements on every call, so this pointer must be re-fetched here and only
        // index [0] may ever be read, so do not attempt to swap or index this array by
        // anything other than 0.
        VkPipeline out_handle = args.pPipelines.GetHandlePointer()[0];

        if (out_handle == VK_NULL_HANDLE)
        {
            GFXRECON_LOG_ERROR(
                "Frame loop: failed to create VkPipeline (capture id %" PRIu64 ") during loop repetition",
                target_capture_id);
        }

        // Restore original order before moving to the next index.
        std::swap(capture_ids[0], capture_ids[i]);
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
        meta_infos[0].stage->decoded_value = &raw_infos[0].stage;
        meta_infos[i].stage->decoded_value = &raw_infos[i].stage;
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyPipeline(
    const ApiCallInfo&                          call_info,
    args::DestroyPipeline&                      args)
{
    if (OnDestroy(args.pipeline))
    {
        VulkanReplayConsumer::Process_vkDestroyPipeline(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreatePipelineLayout(
    const ApiCallInfo&                          call_info,
    args::CreatePipelineLayout&                 args)
{
    if (OnCreate(args.pPipelineLayout))
    {
        VulkanReplayConsumer::Process_vkCreatePipelineLayout(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyPipelineLayout(
    const ApiCallInfo&                          call_info,
    args::DestroyPipelineLayout&                args)
{
    if (OnDestroy(args.pipelineLayout))
    {
        VulkanReplayConsumer::Process_vkDestroyPipelineLayout(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateSampler(
    const ApiCallInfo&                          call_info,
    args::CreateSampler&                        args)
{
    if (OnCreate(args.pSampler))
    {
        VulkanReplayConsumer::Process_vkCreateSampler(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroySampler(
    const ApiCallInfo&                          call_info,
    args::DestroySampler&                       args)
{
    if (OnDestroy(args.sampler))
    {
        VulkanReplayConsumer::Process_vkDestroySampler(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDescriptorSetLayout(
    const ApiCallInfo&                          call_info,
    args::CreateDescriptorSetLayout&            args)
{
    if (OnCreate(args.pSetLayout))
    {
        VulkanReplayConsumer::Process_vkCreateDescriptorSetLayout(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyDescriptorSetLayout(
    const ApiCallInfo&                          call_info,
    args::DestroyDescriptorSetLayout&           args)
{
    if (OnDestroy(args.descriptorSetLayout))
    {
        VulkanReplayConsumer::Process_vkDestroyDescriptorSetLayout(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDescriptorPool(
    const ApiCallInfo&                          call_info,
    args::CreateDescriptorPool&                 args)
{
    if (OnCreate(args.pDescriptorPool))
    {
        VulkanReplayConsumer::Process_vkCreateDescriptorPool(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateGraphicsPipelines(
    const ApiCallInfo&                          call_info,
    args::CreateGraphicsPipelines&              args)
{
    // Pass the call along unchanged if we are not looping.
    if (!getFrameLoopInfo().IsLooping())
    {
        VulkanReplayConsumer::Process_vkCreateGraphicsPipelines(call_info, args);
        return;
    }

    format::HandleId* capture_ids = args.pPipelines.GetPointerMutable();

    const std::vector<uint32_t> to_create = lifetime_tracker_.OnAllocate(args.pPipelines.GetSpan()).indices;

    if (to_create.empty())
    {
        // Every handle in this batch already exists from an earlier loop iteration.
        return;
    }

    if (to_create.size() == args.createInfoCount)
    {
        // Nothing pre-exists; take the normal batched path.
        VulkanReplayConsumer::Process_vkCreateGraphicsPipelines(call_info, args);
        return;
    }

    // Mixed case: some handles in this batch already exist, others do not.
    VkGraphicsPipelineCreateInfo* raw_infos  = args.pCreateInfos.GetPointer();
    Decoded_VkGraphicsPipelineCreateInfo* meta_infos = args.pCreateInfos.GetMetaStructPointer();

    const uint32_t original_count_value = args.createInfoCount;
    const size_t original_pCreateInfos_length = args.pCreateInfos.GetLength();
    const size_t original_pPipelines_length = args.pPipelines.GetLength();

    for (uint32_t i : to_create)
    {
        format::HandleId target_capture_id = capture_ids[i];

        // Move index i into slot 0 so Process_vkCreateGraphicsPipelines/driver code (which
        // always starts at index 0) operates on the VkPipeline we actually want.
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
        std::swap(capture_ids[0], capture_ids[i]);

        // Restrict this call to a single create info/handle. Process_vkCreateGraphicsPipelines()
        // and anything it calls may consult either args.createInfoCount or the
        // independently-tracked decoded length (GetLength()) of each
        // args.createInfoCount-sized array to determine how many entries to
        // process, so both must be overridden to make this call operate on
        // only slot 0. Each array's length is restored below so that the
        // full-length raw_infos/meta_infos/capture_ids arrays remain valid
        // for the swap-based indexing used on the next to_create entry.
        args.createInfoCount = 1;
        args.pCreateInfos.SetLength(1);
        args.pPipelines.SetLength(1);

        VulkanReplayConsumer::Process_vkCreateGraphicsPipelines(call_info, args);

        args.createInfoCount = original_count_value;
        args.pCreateInfos.SetLength(original_pCreateInfos_length);
        args.pPipelines.SetLength(original_pPipelines_length);

        // args.pPipelines.SetHandleLength(), called internally by Process_vkCreateGraphicsPipelines()
        // above, (re)allocates args.pPipelines's handle buffer to exactly args.createInfoCount = 1
        // elements on every call, so this pointer must be re-fetched here and only
        // index [0] may ever be read, so do not attempt to swap or index this array by
        // anything other than 0.
        VkPipeline out_handle = args.pPipelines.GetHandlePointer()[0];

        if (out_handle == VK_NULL_HANDLE)
        {
            GFXRECON_LOG_ERROR(
                "Frame loop: failed to create VkPipeline (capture id %" PRIu64 ") during loop repetition",
                target_capture_id);
        }

        // Restore original order before moving to the next index.
        std::swap(capture_ids[0], capture_ids[i]);
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateFramebuffer(
    const ApiCallInfo&                          call_info,
    args::CreateFramebuffer&                    args)
{
    if (OnCreate(args.pFramebuffer))
    {
        VulkanReplayConsumer::Process_vkCreateFramebuffer(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyFramebuffer(
    const ApiCallInfo&                          call_info,
    args::DestroyFramebuffer&                   args)
{
    if (OnDestroy(args.framebuffer))
    {
        VulkanReplayConsumer::Process_vkDestroyFramebuffer(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateRenderPass(
    const ApiCallInfo&                          call_info,
    args::CreateRenderPass&                     args)
{
    if (OnCreate(args.pRenderPass))
    {
        VulkanReplayConsumer::Process_vkCreateRenderPass(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyRenderPass(
    const ApiCallInfo&                          call_info,
    args::DestroyRenderPass&                    args)
{
    if (OnDestroy(args.renderPass))
    {
        VulkanReplayConsumer::Process_vkDestroyRenderPass(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindBufferMemory2(
    const ApiCallInfo&                          call_info,
    args::BindBufferMemory2&                    args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindBufferMemory2(call_info, args);
    }
    else
    {
        VkBindBufferMemoryInfo* raw_infos = args.pBindInfos.GetPointer();
        Decoded_VkBindBufferMemoryInfo* meta_ptr = args.pBindInfos.GetMetaStructPointer();
        uint32_t original_count = args.bindInfoCount;
        for (uint32_t i = 0; i < args.bindInfoCount;)
        {
            const Decoded_VkBindBufferMemoryInfo& meta = meta_ptr[i];
            // We need to bind the memory if the object hasn't been bound
            // or if it's being bound to a different memory
            bool need_bind = !boundMemory.contains(meta.buffer);
            if (!need_bind)
            {
                format::HandleId old_memory = boundMemory[meta.buffer];
                need_bind = old_memory != meta.memory;
            }

            if (!need_bind)
            {
                // If this object doesn't need to be bound,
                // delete it from the list,
                raw_infos[i] = raw_infos[args.bindInfoCount - 1];
                meta_ptr[i] = meta_ptr[args.bindInfoCount - 1];
                meta_ptr[i].decoded_value = &raw_infos[i];
                args.bindInfoCount -= 1;
            }
            else
            {
                boundMemory[meta.buffer] = meta.memory;
                i += 1;
            }
        }
        args.pBindInfos.SetLength(args.bindInfoCount);
        if (args.bindInfoCount > 0)
        {
            VulkanReplayConsumer::Process_vkBindBufferMemory2(call_info, args);
        }
        args.bindInfoCount = original_count;
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindImageMemory2(
    const ApiCallInfo&                          call_info,
    args::BindImageMemory2&                     args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindImageMemory2(call_info, args);
    }
    else
    {
        VkBindImageMemoryInfo* raw_infos = args.pBindInfos.GetPointer();
        Decoded_VkBindImageMemoryInfo* meta_ptr = args.pBindInfos.GetMetaStructPointer();
        uint32_t original_count = args.bindInfoCount;
        for (uint32_t i = 0; i < args.bindInfoCount;)
        {
            const Decoded_VkBindImageMemoryInfo& meta = meta_ptr[i];
            // We need to bind the memory if the object hasn't been bound
            // or if it's being bound to a different memory
            bool need_bind = !boundMemory.contains(meta.image);
            if (!need_bind)
            {
                format::HandleId old_memory = boundMemory[meta.image];
                need_bind = old_memory != meta.memory;
            }

            if (!need_bind)
            {
                // If this object doesn't need to be bound,
                // delete it from the list,
                raw_infos[i] = raw_infos[args.bindInfoCount - 1];
                meta_ptr[i] = meta_ptr[args.bindInfoCount - 1];
                meta_ptr[i].decoded_value = &raw_infos[i];
                args.bindInfoCount -= 1;
            }
            else
            {
                boundMemory[meta.image] = meta.memory;
                i += 1;
            }
        }
        args.pBindInfos.SetLength(args.bindInfoCount);
        if (args.bindInfoCount > 0)
        {
            VulkanReplayConsumer::Process_vkBindImageMemory2(call_info, args);
        }
        args.bindInfoCount = original_count;
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDescriptorUpdateTemplate(
    const ApiCallInfo&                          call_info,
    args::CreateDescriptorUpdateTemplate&       args)
{
    if (OnCreate(args.pDescriptorUpdateTemplate))
    {
        VulkanReplayConsumer::Process_vkCreateDescriptorUpdateTemplate(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyDescriptorUpdateTemplate(
    const ApiCallInfo&                          call_info,
    args::DestroyDescriptorUpdateTemplate&      args)
{
    if (OnDestroy(args.descriptorUpdateTemplate))
    {
        VulkanReplayConsumer::Process_vkDestroyDescriptorUpdateTemplate(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateSamplerYcbcrConversion(
    const ApiCallInfo&                          call_info,
    args::CreateSamplerYcbcrConversion&         args)
{
    if (OnCreate(args.pYcbcrConversion))
    {
        VulkanReplayConsumer::Process_vkCreateSamplerYcbcrConversion(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroySamplerYcbcrConversion(
    const ApiCallInfo&                          call_info,
    args::DestroySamplerYcbcrConversion&        args)
{
    if (OnDestroy(args.ycbcrConversion))
    {
        VulkanReplayConsumer::Process_vkDestroySamplerYcbcrConversion(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateRenderPass2(
    const ApiCallInfo&                          call_info,
    args::CreateRenderPass2&                    args)
{
    if (OnCreate(args.pRenderPass))
    {
        VulkanReplayConsumer::Process_vkCreateRenderPass2(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreatePrivateDataSlot(
    const ApiCallInfo&                          call_info,
    args::CreatePrivateDataSlot&                args)
{
    if (OnCreate(args.pPrivateDataSlot))
    {
        VulkanReplayConsumer::Process_vkCreatePrivateDataSlot(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyPrivateDataSlot(
    const ApiCallInfo&                          call_info,
    args::DestroyPrivateDataSlot&               args)
{
    if (OnDestroy(args.privateDataSlot))
    {
        VulkanReplayConsumer::Process_vkDestroyPrivateDataSlot(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkMapMemory2(
    const ApiCallInfo&                          call_info,
    args::MapMemory2&                           args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkMapMemory2(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkUnmapMemory2(
    const ApiCallInfo&                          call_info,
    args::UnmapMemory2&                         args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkUnmapMemory2(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkTransitionImageLayout(
    const ApiCallInfo&                          call_info,
    args::TransitionImageLayout&                args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkTransitionImageLayout(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroySurfaceKHR(
    const ApiCallInfo&                          call_info,
    args::DestroySurfaceKHR&                    args)
{
    if (OnDestroy(args.surface))
    {
        VulkanReplayConsumer::Process_vkDestroySurfaceKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateSwapchainKHR(
    const ApiCallInfo&                          call_info,
    args::CreateSwapchainKHR&                   args)
{
    if (OnCreate(args.pSwapchain))
    {
        VulkanReplayConsumer::Process_vkCreateSwapchainKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroySwapchainKHR(
    const ApiCallInfo&                          call_info,
    args::DestroySwapchainKHR&                  args)
{
    if (OnDestroy(args.swapchain))
    {
        VulkanReplayConsumer::Process_vkDestroySwapchainKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDisplayModeKHR(
    const ApiCallInfo&                          call_info,
    args::CreateDisplayModeKHR&                 args)
{
    if (OnCreate(args.pMode))
    {
        VulkanReplayConsumer::Process_vkCreateDisplayModeKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDisplayPlaneSurfaceKHR(
    const ApiCallInfo&                          call_info,
    args::CreateDisplayPlaneSurfaceKHR&         args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateDisplayPlaneSurfaceKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateSharedSwapchainsKHR(
    const ApiCallInfo&                          call_info,
    args::CreateSharedSwapchainsKHR&            args)
{
    // Pass the call along unchanged if we are not looping.
    if (!getFrameLoopInfo().IsLooping())
    {
        VulkanReplayConsumer::Process_vkCreateSharedSwapchainsKHR(call_info, args);
        return;
    }

    format::HandleId* capture_ids = args.pSwapchains.GetPointerMutable();

    const std::vector<uint32_t> to_create = lifetime_tracker_.OnAllocate(args.pSwapchains.GetSpan()).indices;

    if (to_create.empty())
    {
        // Every handle in this batch already exists from an earlier loop iteration.
        return;
    }

    if (to_create.size() == args.swapchainCount)
    {
        // Nothing pre-exists; take the normal batched path.
        VulkanReplayConsumer::Process_vkCreateSharedSwapchainsKHR(call_info, args);
        return;
    }

    // Mixed case: some handles in this batch already exist, others do not.
    VkSwapchainCreateInfoKHR* raw_infos  = args.pCreateInfos.GetPointer();
    Decoded_VkSwapchainCreateInfoKHR* meta_infos = args.pCreateInfos.GetMetaStructPointer();

    const uint32_t original_count_value = args.swapchainCount;
    const size_t original_pCreateInfos_length = args.pCreateInfos.GetLength();
    const size_t original_pSwapchains_length = args.pSwapchains.GetLength();

    for (uint32_t i : to_create)
    {
        format::HandleId target_capture_id = capture_ids[i];

        // Move index i into slot 0 so Process_vkCreateSharedSwapchainsKHR/driver code (which
        // always starts at index 0) operates on the VkSwapchainKHR we actually want.
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
        std::swap(capture_ids[0], capture_ids[i]);

        // Restrict this call to a single create info/handle. Process_vkCreateSharedSwapchainsKHR()
        // and anything it calls may consult either args.swapchainCount or the
        // independently-tracked decoded length (GetLength()) of each
        // args.swapchainCount-sized array to determine how many entries to
        // process, so both must be overridden to make this call operate on
        // only slot 0. Each array's length is restored below so that the
        // full-length raw_infos/meta_infos/capture_ids arrays remain valid
        // for the swap-based indexing used on the next to_create entry.
        args.swapchainCount = 1;
        args.pCreateInfos.SetLength(1);
        args.pSwapchains.SetLength(1);

        VulkanReplayConsumer::Process_vkCreateSharedSwapchainsKHR(call_info, args);

        args.swapchainCount = original_count_value;
        args.pCreateInfos.SetLength(original_pCreateInfos_length);
        args.pSwapchains.SetLength(original_pSwapchains_length);

        // args.pSwapchains.SetHandleLength(), called internally by Process_vkCreateSharedSwapchainsKHR()
        // above, (re)allocates args.pSwapchains's handle buffer to exactly args.swapchainCount = 1
        // elements on every call, so this pointer must be re-fetched here and only
        // index [0] may ever be read, so do not attempt to swap or index this array by
        // anything other than 0.
        VkSwapchainKHR out_handle = args.pSwapchains.GetHandlePointer()[0];

        if (out_handle == VK_NULL_HANDLE)
        {
            GFXRECON_LOG_ERROR(
                "Frame loop: failed to create VkSwapchainKHR (capture id %" PRIu64 ") during loop repetition",
                target_capture_id);
        }

        // Restore original order before moving to the next index.
        std::swap(capture_ids[0], capture_ids[i]);
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateXlibSurfaceKHR(
    const ApiCallInfo&                          call_info,
    args::CreateXlibSurfaceKHR&                 args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateXlibSurfaceKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateXcbSurfaceKHR(
    const ApiCallInfo&                          call_info,
    args::CreateXcbSurfaceKHR&                  args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateXcbSurfaceKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateWaylandSurfaceKHR(
    const ApiCallInfo&                          call_info,
    args::CreateWaylandSurfaceKHR&              args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateWaylandSurfaceKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateAndroidSurfaceKHR(
    const ApiCallInfo&                          call_info,
    args::CreateAndroidSurfaceKHR&              args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateAndroidSurfaceKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateWin32SurfaceKHR(
    const ApiCallInfo&                          call_info,
    args::CreateWin32SurfaceKHR&                args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateWin32SurfaceKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateVideoSessionKHR(
    const ApiCallInfo&                          call_info,
    args::CreateVideoSessionKHR&                args)
{
    if (OnCreate(args.pVideoSession))
    {
        VulkanReplayConsumer::Process_vkCreateVideoSessionKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyVideoSessionKHR(
    const ApiCallInfo&                          call_info,
    args::DestroyVideoSessionKHR&               args)
{
    if (OnDestroy(args.videoSession))
    {
        VulkanReplayConsumer::Process_vkDestroyVideoSessionKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindVideoSessionMemoryKHR(
    const ApiCallInfo&                          call_info,
    args::BindVideoSessionMemoryKHR&            args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkBindVideoSessionMemoryKHR(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateVideoSessionParametersKHR(
    const ApiCallInfo&                          call_info,
    args::CreateVideoSessionParametersKHR&      args)
{
    if (OnCreate(args.pVideoSessionParameters))
    {
        VulkanReplayConsumer::Process_vkCreateVideoSessionParametersKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyVideoSessionParametersKHR(
    const ApiCallInfo&                          call_info,
    args::DestroyVideoSessionParametersKHR&     args)
{
    if (OnDestroy(args.videoSessionParameters))
    {
        VulkanReplayConsumer::Process_vkDestroyVideoSessionParametersKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkImportSemaphoreFdKHR(
    const ApiCallInfo&                          call_info,
    args::ImportSemaphoreFdKHR&                 args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkImportSemaphoreFdKHR(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDescriptorUpdateTemplateKHR(
    const ApiCallInfo&                          call_info,
    args::CreateDescriptorUpdateTemplateKHR&    args)
{
    if (OnCreate(args.pDescriptorUpdateTemplate))
    {
        VulkanReplayConsumer::Process_vkCreateDescriptorUpdateTemplateKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyDescriptorUpdateTemplateKHR(
    const ApiCallInfo&                          call_info,
    args::DestroyDescriptorUpdateTemplateKHR&   args)
{
    if (OnDestroy(args.descriptorUpdateTemplate))
    {
        VulkanReplayConsumer::Process_vkDestroyDescriptorUpdateTemplateKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateRenderPass2KHR(
    const ApiCallInfo&                          call_info,
    args::CreateRenderPass2KHR&                 args)
{
    if (OnCreate(args.pRenderPass))
    {
        VulkanReplayConsumer::Process_vkCreateRenderPass2KHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkImportFenceFdKHR(
    const ApiCallInfo&                          call_info,
    args::ImportFenceFdKHR&                     args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkImportFenceFdKHR(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateSamplerYcbcrConversionKHR(
    const ApiCallInfo&                          call_info,
    args::CreateSamplerYcbcrConversionKHR&      args)
{
    if (OnCreate(args.pYcbcrConversion))
    {
        VulkanReplayConsumer::Process_vkCreateSamplerYcbcrConversionKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroySamplerYcbcrConversionKHR(
    const ApiCallInfo&                          call_info,
    args::DestroySamplerYcbcrConversionKHR&     args)
{
    if (OnDestroy(args.ycbcrConversion))
    {
        VulkanReplayConsumer::Process_vkDestroySamplerYcbcrConversionKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindBufferMemory2KHR(
    const ApiCallInfo&                          call_info,
    args::BindBufferMemory2KHR&                 args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindBufferMemory2KHR(call_info, args);
    }
    else
    {
        VkBindBufferMemoryInfo* raw_infos = args.pBindInfos.GetPointer();
        Decoded_VkBindBufferMemoryInfo* meta_ptr = args.pBindInfos.GetMetaStructPointer();
        uint32_t original_count = args.bindInfoCount;
        for (uint32_t i = 0; i < args.bindInfoCount;)
        {
            const Decoded_VkBindBufferMemoryInfo& meta = meta_ptr[i];
            // We need to bind the memory if the object hasn't been bound
            // or if it's being bound to a different memory
            bool need_bind = !boundMemory.contains(meta.buffer);
            if (!need_bind)
            {
                format::HandleId old_memory = boundMemory[meta.buffer];
                need_bind = old_memory != meta.memory;
            }

            if (!need_bind)
            {
                // If this object doesn't need to be bound,
                // delete it from the list,
                raw_infos[i] = raw_infos[args.bindInfoCount - 1];
                meta_ptr[i] = meta_ptr[args.bindInfoCount - 1];
                meta_ptr[i].decoded_value = &raw_infos[i];
                args.bindInfoCount -= 1;
            }
            else
            {
                boundMemory[meta.buffer] = meta.memory;
                i += 1;
            }
        }
        args.pBindInfos.SetLength(args.bindInfoCount);
        if (args.bindInfoCount > 0)
        {
            VulkanReplayConsumer::Process_vkBindBufferMemory2KHR(call_info, args);
        }
        args.bindInfoCount = original_count;
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindImageMemory2KHR(
    const ApiCallInfo&                          call_info,
    args::BindImageMemory2KHR&                  args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindImageMemory2KHR(call_info, args);
    }
    else
    {
        VkBindImageMemoryInfo* raw_infos = args.pBindInfos.GetPointer();
        Decoded_VkBindImageMemoryInfo* meta_ptr = args.pBindInfos.GetMetaStructPointer();
        uint32_t original_count = args.bindInfoCount;
        for (uint32_t i = 0; i < args.bindInfoCount;)
        {
            const Decoded_VkBindImageMemoryInfo& meta = meta_ptr[i];
            // We need to bind the memory if the object hasn't been bound
            // or if it's being bound to a different memory
            bool need_bind = !boundMemory.contains(meta.image);
            if (!need_bind)
            {
                format::HandleId old_memory = boundMemory[meta.image];
                need_bind = old_memory != meta.memory;
            }

            if (!need_bind)
            {
                // If this object doesn't need to be bound,
                // delete it from the list,
                raw_infos[i] = raw_infos[args.bindInfoCount - 1];
                meta_ptr[i] = meta_ptr[args.bindInfoCount - 1];
                meta_ptr[i].decoded_value = &raw_infos[i];
                args.bindInfoCount -= 1;
            }
            else
            {
                boundMemory[meta.image] = meta.memory;
                i += 1;
            }
        }
        args.pBindInfos.SetLength(args.bindInfoCount);
        if (args.bindInfoCount > 0)
        {
            VulkanReplayConsumer::Process_vkBindImageMemory2KHR(call_info, args);
        }
        args.bindInfoCount = original_count;
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDeferredOperationKHR(
    const ApiCallInfo&                          call_info,
    args::CreateDeferredOperationKHR&           args)
{
    if (OnCreate(args.pDeferredOperation))
    {
        VulkanReplayConsumer::Process_vkCreateDeferredOperationKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyDeferredOperationKHR(
    const ApiCallInfo&                          call_info,
    args::DestroyDeferredOperationKHR&          args)
{
    if (OnDestroy(args.operation))
    {
        VulkanReplayConsumer::Process_vkDestroyDeferredOperationKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkMapMemory2KHR(
    const ApiCallInfo&                          call_info,
    args::MapMemory2KHR&                        args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkMapMemory2KHR(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkUnmapMemory2KHR(
    const ApiCallInfo&                          call_info,
    args::UnmapMemory2KHR&                      args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkUnmapMemory2KHR(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateAccelerationStructure2KHR(
    const ApiCallInfo&                          call_info,
    args::CreateAccelerationStructure2KHR&      args)
{
    if (OnCreate(args.pAccelerationStructure))
    {
        VulkanReplayConsumer::Process_vkCreateAccelerationStructure2KHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreatePipelineBinariesKHR(
    const ApiCallInfo&                          call_info,
    args::CreatePipelineBinariesKHR&            args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkCreatePipelineBinariesKHR(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyPipelineBinaryKHR(
    const ApiCallInfo&                          call_info,
    args::DestroyPipelineBinaryKHR&             args)
{
    if (OnDestroy(args.pipelineBinary))
    {
        VulkanReplayConsumer::Process_vkDestroyPipelineBinaryKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkReleaseCapturedPipelineDataKHR(
    const ApiCallInfo&                          call_info,
    args::ReleaseCapturedPipelineDataKHR&       args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkReleaseCapturedPipelineDataKHR(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkReleaseSwapchainImagesKHR(
    const ApiCallInfo&                          call_info,
    args::ReleaseSwapchainImagesKHR&            args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkReleaseSwapchainImagesKHR(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDebugReportCallbackEXT(
    const ApiCallInfo&                          call_info,
    args::CreateDebugReportCallbackEXT&         args)
{
    if (OnCreate(args.pCallback))
    {
        VulkanReplayConsumer::Process_vkCreateDebugReportCallbackEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyDebugReportCallbackEXT(
    const ApiCallInfo&                          call_info,
    args::DestroyDebugReportCallbackEXT&        args)
{
    if (OnDestroy(args.callback))
    {
        VulkanReplayConsumer::Process_vkDestroyDebugReportCallbackEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateStreamDescriptorSurfaceGGP(
    const ApiCallInfo&                          call_info,
    args::CreateStreamDescriptorSurfaceGGP&     args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateStreamDescriptorSurfaceGGP(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateViSurfaceNN(
    const ApiCallInfo&                          call_info,
    args::CreateViSurfaceNN&                    args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateViSurfaceNN(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkReleaseDisplayEXT(
    const ApiCallInfo&                          call_info,
    args::ReleaseDisplayEXT&                    args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkReleaseDisplayEXT(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkRegisterDeviceEventEXT(
    const ApiCallInfo&                          call_info,
    args::RegisterDeviceEventEXT&               args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkRegisterDeviceEventEXT(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkRegisterDisplayEventEXT(
    const ApiCallInfo&                          call_info,
    args::RegisterDisplayEventEXT&              args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkRegisterDisplayEventEXT(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateIOSSurfaceMVK(
    const ApiCallInfo&                          call_info,
    args::CreateIOSSurfaceMVK&                  args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateIOSSurfaceMVK(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateMacOSSurfaceMVK(
    const ApiCallInfo&                          call_info,
    args::CreateMacOSSurfaceMVK&                args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateMacOSSurfaceMVK(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDebugUtilsMessengerEXT(
    const ApiCallInfo&                          call_info,
    args::CreateDebugUtilsMessengerEXT&         args)
{
    if (OnCreate(args.pMessenger))
    {
        VulkanReplayConsumer::Process_vkCreateDebugUtilsMessengerEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyDebugUtilsMessengerEXT(
    const ApiCallInfo&                          call_info,
    args::DestroyDebugUtilsMessengerEXT&        args)
{
    if (OnDestroy(args.messenger))
    {
        VulkanReplayConsumer::Process_vkDestroyDebugUtilsMessengerEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateValidationCacheEXT(
    const ApiCallInfo&                          call_info,
    args::CreateValidationCacheEXT&             args)
{
    if (OnCreate(args.pValidationCache))
    {
        VulkanReplayConsumer::Process_vkCreateValidationCacheEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyValidationCacheEXT(
    const ApiCallInfo&                          call_info,
    args::DestroyValidationCacheEXT&            args)
{
    if (OnDestroy(args.validationCache))
    {
        VulkanReplayConsumer::Process_vkDestroyValidationCacheEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateAccelerationStructureNV(
    const ApiCallInfo&                          call_info,
    args::CreateAccelerationStructureNV&        args)
{
    if (OnCreate(args.pAccelerationStructure))
    {
        VulkanReplayConsumer::Process_vkCreateAccelerationStructureNV(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyAccelerationStructureNV(
    const ApiCallInfo&                          call_info,
    args::DestroyAccelerationStructureNV&       args)
{
    if (OnDestroy(args.accelerationStructure))
    {
        VulkanReplayConsumer::Process_vkDestroyAccelerationStructureNV(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindAccelerationStructureMemoryNV(
    const ApiCallInfo&                          call_info,
    args::BindAccelerationStructureMemoryNV&    args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindAccelerationStructureMemoryNV(call_info, args);
    }
    else
    {
        VkBindAccelerationStructureMemoryInfoNV* raw_infos = args.pBindInfos.GetPointer();
        Decoded_VkBindAccelerationStructureMemoryInfoNV* meta_ptr = args.pBindInfos.GetMetaStructPointer();
        uint32_t original_count = args.bindInfoCount;
        for (uint32_t i = 0; i < args.bindInfoCount;)
        {
            const Decoded_VkBindAccelerationStructureMemoryInfoNV& meta = meta_ptr[i];
            // We need to bind the memory if the object hasn't been bound
            // or if it's being bound to a different memory
            bool need_bind = !boundMemory.contains(meta.accelerationStructure);
            if (!need_bind)
            {
                format::HandleId old_memory = boundMemory[meta.accelerationStructure];
                need_bind = old_memory != meta.memory;
            }

            if (!need_bind)
            {
                // If this object doesn't need to be bound,
                // delete it from the list,
                raw_infos[i] = raw_infos[args.bindInfoCount - 1];
                meta_ptr[i] = meta_ptr[args.bindInfoCount - 1];
                meta_ptr[i].decoded_value = &raw_infos[i];
                args.bindInfoCount -= 1;
            }
            else
            {
                boundMemory[meta.accelerationStructure] = meta.memory;
                i += 1;
            }
        }
        args.pBindInfos.SetLength(args.bindInfoCount);
        if (args.bindInfoCount > 0)
        {
            VulkanReplayConsumer::Process_vkBindAccelerationStructureMemoryNV(call_info, args);
        }
        args.bindInfoCount = original_count;
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateRayTracingPipelinesNV(
    const ApiCallInfo&                          call_info,
    args::CreateRayTracingPipelinesNV&          args)
{
    // Pass the call along unchanged if we are not looping.
    if (!getFrameLoopInfo().IsLooping())
    {
        VulkanReplayConsumer::Process_vkCreateRayTracingPipelinesNV(call_info, args);
        return;
    }

    format::HandleId* capture_ids = args.pPipelines.GetPointerMutable();

    const std::vector<uint32_t> to_create = lifetime_tracker_.OnAllocate(args.pPipelines.GetSpan()).indices;

    if (to_create.empty())
    {
        // Every handle in this batch already exists from an earlier loop iteration.
        return;
    }

    if (to_create.size() == args.createInfoCount)
    {
        // Nothing pre-exists; take the normal batched path.
        VulkanReplayConsumer::Process_vkCreateRayTracingPipelinesNV(call_info, args);
        return;
    }

    // Mixed case: some handles in this batch already exist, others do not.
    VkRayTracingPipelineCreateInfoNV* raw_infos  = args.pCreateInfos.GetPointer();
    Decoded_VkRayTracingPipelineCreateInfoNV* meta_infos = args.pCreateInfos.GetMetaStructPointer();

    const uint32_t original_count_value = args.createInfoCount;
    const size_t original_pCreateInfos_length = args.pCreateInfos.GetLength();
    const size_t original_pPipelines_length = args.pPipelines.GetLength();

    for (uint32_t i : to_create)
    {
        format::HandleId target_capture_id = capture_ids[i];

        // Move index i into slot 0 so Process_vkCreateRayTracingPipelinesNV/driver code (which
        // always starts at index 0) operates on the VkPipeline we actually want.
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
        std::swap(capture_ids[0], capture_ids[i]);

        // Restrict this call to a single create info/handle. Process_vkCreateRayTracingPipelinesNV()
        // and anything it calls may consult either args.createInfoCount or the
        // independently-tracked decoded length (GetLength()) of each
        // args.createInfoCount-sized array to determine how many entries to
        // process, so both must be overridden to make this call operate on
        // only slot 0. Each array's length is restored below so that the
        // full-length raw_infos/meta_infos/capture_ids arrays remain valid
        // for the swap-based indexing used on the next to_create entry.
        args.createInfoCount = 1;
        args.pCreateInfos.SetLength(1);
        args.pPipelines.SetLength(1);

        VulkanReplayConsumer::Process_vkCreateRayTracingPipelinesNV(call_info, args);

        args.createInfoCount = original_count_value;
        args.pCreateInfos.SetLength(original_pCreateInfos_length);
        args.pPipelines.SetLength(original_pPipelines_length);

        // args.pPipelines.SetHandleLength(), called internally by Process_vkCreateRayTracingPipelinesNV()
        // above, (re)allocates args.pPipelines's handle buffer to exactly args.createInfoCount = 1
        // elements on every call, so this pointer must be re-fetched here and only
        // index [0] may ever be read, so do not attempt to swap or index this array by
        // anything other than 0.
        VkPipeline out_handle = args.pPipelines.GetHandlePointer()[0];

        if (out_handle == VK_NULL_HANDLE)
        {
            GFXRECON_LOG_ERROR(
                "Frame loop: failed to create VkPipeline (capture id %" PRIu64 ") during loop repetition",
                target_capture_id);
        }

        // Restore original order before moving to the next index.
        std::swap(capture_ids[0], capture_ids[i]);
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkReleasePerformanceConfigurationINTEL(
    const ApiCallInfo&                          call_info,
    args::ReleasePerformanceConfigurationINTEL& args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkReleasePerformanceConfigurationINTEL(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateImagePipeSurfaceFUCHSIA(
    const ApiCallInfo&                          call_info,
    args::CreateImagePipeSurfaceFUCHSIA&        args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateImagePipeSurfaceFUCHSIA(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateMetalSurfaceEXT(
    const ApiCallInfo&                          call_info,
    args::CreateMetalSurfaceEXT&                args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateMetalSurfaceEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkReleaseFullScreenExclusiveModeEXT(
    const ApiCallInfo&                          call_info,
    args::ReleaseFullScreenExclusiveModeEXT&    args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkReleaseFullScreenExclusiveModeEXT(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateHeadlessSurfaceEXT(
    const ApiCallInfo&                          call_info,
    args::CreateHeadlessSurfaceEXT&             args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateHeadlessSurfaceEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkReleaseSwapchainImagesEXT(
    const ApiCallInfo&                          call_info,
    args::ReleaseSwapchainImagesEXT&            args)
{
    // Not fully implemented yet.
    // Return if looping and we are not executing the last iteration.
    if (getFrameLoopInfo().IsLooping() && !getFrameLoopInfo().IsFinalIteration())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkReleaseSwapchainImagesEXT(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateIndirectCommandsLayoutNV(
    const ApiCallInfo&                          call_info,
    args::CreateIndirectCommandsLayoutNV&       args)
{
    if (OnCreate(args.pIndirectCommandsLayout))
    {
        VulkanReplayConsumer::Process_vkCreateIndirectCommandsLayoutNV(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyIndirectCommandsLayoutNV(
    const ApiCallInfo&                          call_info,
    args::DestroyIndirectCommandsLayoutNV&      args)
{
    if (OnDestroy(args.indirectCommandsLayout))
    {
        VulkanReplayConsumer::Process_vkDestroyIndirectCommandsLayoutNV(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreatePrivateDataSlotEXT(
    const ApiCallInfo&                          call_info,
    args::CreatePrivateDataSlotEXT&             args)
{
    if (OnCreate(args.pPrivateDataSlot))
    {
        VulkanReplayConsumer::Process_vkCreatePrivateDataSlotEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyPrivateDataSlotEXT(
    const ApiCallInfo&                          call_info,
    args::DestroyPrivateDataSlotEXT&            args)
{
    if (OnDestroy(args.privateDataSlot))
    {
        VulkanReplayConsumer::Process_vkDestroyPrivateDataSlotEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDirectFBSurfaceEXT(
    const ApiCallInfo&                          call_info,
    args::CreateDirectFBSurfaceEXT&             args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateDirectFBSurfaceEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateScreenSurfaceQNX(
    const ApiCallInfo&                          call_info,
    args::CreateScreenSurfaceQNX&               args)
{
    if (OnCreate(args.pSurface))
    {
        VulkanReplayConsumer::Process_vkCreateScreenSurfaceQNX(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateMicromapEXT(
    const ApiCallInfo&                          call_info,
    args::CreateMicromapEXT&                    args)
{
    if (OnCreate(args.pMicromap))
    {
        VulkanReplayConsumer::Process_vkCreateMicromapEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyMicromapEXT(
    const ApiCallInfo&                          call_info,
    args::DestroyMicromapEXT&                   args)
{
    if (OnDestroy(args.micromap))
    {
        VulkanReplayConsumer::Process_vkDestroyMicromapEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateTensorARM(
    const ApiCallInfo&                          call_info,
    args::CreateTensorARM&                      args)
{
    if (OnCreate(args.pTensor))
    {
        VulkanReplayConsumer::Process_vkCreateTensorARM(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyTensorARM(
    const ApiCallInfo&                          call_info,
    args::DestroyTensorARM&                     args)
{
    if (OnDestroy(args.tensor))
    {
        VulkanReplayConsumer::Process_vkDestroyTensorARM(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateTensorViewARM(
    const ApiCallInfo&                          call_info,
    args::CreateTensorViewARM&                  args)
{
    if (OnCreate(args.pView))
    {
        VulkanReplayConsumer::Process_vkCreateTensorViewARM(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyTensorViewARM(
    const ApiCallInfo&                          call_info,
    args::DestroyTensorViewARM&                 args)
{
    if (OnDestroy(args.tensorView))
    {
        VulkanReplayConsumer::Process_vkDestroyTensorViewARM(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindTensorMemoryARM(
    const ApiCallInfo&                          call_info,
    args::BindTensorMemoryARM&                  args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindTensorMemoryARM(call_info, args);
    }
    else
    {
        VkBindTensorMemoryInfoARM* raw_infos = args.pBindInfos.GetPointer();
        Decoded_VkBindTensorMemoryInfoARM* meta_ptr = args.pBindInfos.GetMetaStructPointer();
        uint32_t original_count = args.bindInfoCount;
        for (uint32_t i = 0; i < args.bindInfoCount;)
        {
            const Decoded_VkBindTensorMemoryInfoARM& meta = meta_ptr[i];
            // We need to bind the memory if the object hasn't been bound
            // or if it's being bound to a different memory
            bool need_bind = !boundMemory.contains(meta.tensor);
            if (!need_bind)
            {
                format::HandleId old_memory = boundMemory[meta.tensor];
                need_bind = old_memory != meta.memory;
            }

            if (!need_bind)
            {
                // If this object doesn't need to be bound,
                // delete it from the list,
                raw_infos[i] = raw_infos[args.bindInfoCount - 1];
                meta_ptr[i] = meta_ptr[args.bindInfoCount - 1];
                meta_ptr[i].decoded_value = &raw_infos[i];
                args.bindInfoCount -= 1;
            }
            else
            {
                boundMemory[meta.tensor] = meta.memory;
                i += 1;
            }
        }
        args.pBindInfos.SetLength(args.bindInfoCount);
        if (args.bindInfoCount > 0)
        {
            VulkanReplayConsumer::Process_vkBindTensorMemoryARM(call_info, args);
        }
        args.bindInfoCount = original_count;
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateOpticalFlowSessionNV(
    const ApiCallInfo&                          call_info,
    args::CreateOpticalFlowSessionNV&           args)
{
    if (OnCreate(args.pSession))
    {
        VulkanReplayConsumer::Process_vkCreateOpticalFlowSessionNV(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyOpticalFlowSessionNV(
    const ApiCallInfo&                          call_info,
    args::DestroyOpticalFlowSessionNV&          args)
{
    if (OnDestroy(args.session))
    {
        VulkanReplayConsumer::Process_vkDestroyOpticalFlowSessionNV(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindOpticalFlowSessionImageNV(
    const ApiCallInfo&                          call_info,
    args::BindOpticalFlowSessionImageNV&        args)
{
    // Not fully implemented yet.
    // Return if not the first time through loop
    if (getFrameLoopInfo().IsRepetition())
    {
        return;
    }
    VulkanReplayConsumer::Process_vkBindOpticalFlowSessionImageNV(call_info, args);
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateShadersEXT(
    const ApiCallInfo&                          call_info,
    args::CreateShadersEXT&                     args)
{
    // Pass the call along unchanged if we are not looping.
    if (!getFrameLoopInfo().IsLooping())
    {
        VulkanReplayConsumer::Process_vkCreateShadersEXT(call_info, args);
        return;
    }

    format::HandleId* capture_ids = args.pShaders.GetPointerMutable();

    const std::vector<uint32_t> to_create = lifetime_tracker_.OnAllocate(args.pShaders.GetSpan()).indices;

    if (to_create.empty())
    {
        // Every handle in this batch already exists from an earlier loop iteration.
        return;
    }

    if (to_create.size() == args.createInfoCount)
    {
        // Nothing pre-exists; take the normal batched path.
        VulkanReplayConsumer::Process_vkCreateShadersEXT(call_info, args);
        return;
    }

    // Mixed case: some handles in this batch already exist, others do not.
    VkShaderCreateInfoEXT* raw_infos  = args.pCreateInfos.GetPointer();
    Decoded_VkShaderCreateInfoEXT* meta_infos = args.pCreateInfos.GetMetaStructPointer();

    const uint32_t original_count_value = args.createInfoCount;
    const size_t original_pCreateInfos_length = args.pCreateInfos.GetLength();
    const size_t original_pShaders_length = args.pShaders.GetLength();

    for (uint32_t i : to_create)
    {
        format::HandleId target_capture_id = capture_ids[i];

        // Move index i into slot 0 so Process_vkCreateShadersEXT/driver code (which
        // always starts at index 0) operates on the VkShaderEXT we actually want.
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
        std::swap(capture_ids[0], capture_ids[i]);

        // Restrict this call to a single create info/handle. Process_vkCreateShadersEXT()
        // and anything it calls may consult either args.createInfoCount or the
        // independently-tracked decoded length (GetLength()) of each
        // args.createInfoCount-sized array to determine how many entries to
        // process, so both must be overridden to make this call operate on
        // only slot 0. Each array's length is restored below so that the
        // full-length raw_infos/meta_infos/capture_ids arrays remain valid
        // for the swap-based indexing used on the next to_create entry.
        args.createInfoCount = 1;
        args.pCreateInfos.SetLength(1);
        args.pShaders.SetLength(1);

        VulkanReplayConsumer::Process_vkCreateShadersEXT(call_info, args);

        args.createInfoCount = original_count_value;
        args.pCreateInfos.SetLength(original_pCreateInfos_length);
        args.pShaders.SetLength(original_pShaders_length);

        // args.pShaders.SetHandleLength(), called internally by Process_vkCreateShadersEXT()
        // above, (re)allocates args.pShaders's handle buffer to exactly args.createInfoCount = 1
        // elements on every call, so this pointer must be re-fetched here and only
        // index [0] may ever be read, so do not attempt to swap or index this array by
        // anything other than 0.
        VkShaderEXT out_handle = args.pShaders.GetHandlePointer()[0];

        if (out_handle == VK_NULL_HANDLE)
        {
            GFXRECON_LOG_ERROR(
                "Frame loop: failed to create VkShaderEXT (capture id %" PRIu64 ") during loop repetition",
                target_capture_id);
        }

        // Restore original order before moving to the next index.
        std::swap(capture_ids[0], capture_ids[i]);
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyShaderEXT(
    const ApiCallInfo&                          call_info,
    args::DestroyShaderEXT&                     args)
{
    if (OnDestroy(args.shader))
    {
        VulkanReplayConsumer::Process_vkDestroyShaderEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDataGraphPipelinesARM(
    const ApiCallInfo&                          call_info,
    args::CreateDataGraphPipelinesARM&          args)
{
    // Pass the call along unchanged if we are not looping.
    if (!getFrameLoopInfo().IsLooping())
    {
        VulkanReplayConsumer::Process_vkCreateDataGraphPipelinesARM(call_info, args);
        return;
    }

    format::HandleId* capture_ids = args.pPipelines.GetPointerMutable();

    const std::vector<uint32_t> to_create = lifetime_tracker_.OnAllocate(args.pPipelines.GetSpan()).indices;

    if (to_create.empty())
    {
        // Every handle in this batch already exists from an earlier loop iteration.
        return;
    }

    if (to_create.size() == args.createInfoCount)
    {
        // Nothing pre-exists; take the normal batched path.
        VulkanReplayConsumer::Process_vkCreateDataGraphPipelinesARM(call_info, args);
        return;
    }

    // Mixed case: some handles in this batch already exist, others do not.
    VkDataGraphPipelineCreateInfoARM* raw_infos  = args.pCreateInfos.GetPointer();
    Decoded_VkDataGraphPipelineCreateInfoARM* meta_infos = args.pCreateInfos.GetMetaStructPointer();

    const uint32_t original_count_value = args.createInfoCount;
    const size_t original_pCreateInfos_length = args.pCreateInfos.GetLength();
    const size_t original_pPipelines_length = args.pPipelines.GetLength();

    for (uint32_t i : to_create)
    {
        format::HandleId target_capture_id = capture_ids[i];

        // Move index i into slot 0 so Process_vkCreateDataGraphPipelinesARM/driver code (which
        // always starts at index 0) operates on the VkPipeline we actually want.
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
        std::swap(capture_ids[0], capture_ids[i]);

        // Restrict this call to a single create info/handle. Process_vkCreateDataGraphPipelinesARM()
        // and anything it calls may consult either args.createInfoCount or the
        // independently-tracked decoded length (GetLength()) of each
        // args.createInfoCount-sized array to determine how many entries to
        // process, so both must be overridden to make this call operate on
        // only slot 0. Each array's length is restored below so that the
        // full-length raw_infos/meta_infos/capture_ids arrays remain valid
        // for the swap-based indexing used on the next to_create entry.
        args.createInfoCount = 1;
        args.pCreateInfos.SetLength(1);
        args.pPipelines.SetLength(1);

        VulkanReplayConsumer::Process_vkCreateDataGraphPipelinesARM(call_info, args);

        args.createInfoCount = original_count_value;
        args.pCreateInfos.SetLength(original_pCreateInfos_length);
        args.pPipelines.SetLength(original_pPipelines_length);

        // args.pPipelines.SetHandleLength(), called internally by Process_vkCreateDataGraphPipelinesARM()
        // above, (re)allocates args.pPipelines's handle buffer to exactly args.createInfoCount = 1
        // elements on every call, so this pointer must be re-fetched here and only
        // index [0] may ever be read, so do not attempt to swap or index this array by
        // anything other than 0.
        VkPipeline out_handle = args.pPipelines.GetHandlePointer()[0];

        if (out_handle == VK_NULL_HANDLE)
        {
            GFXRECON_LOG_ERROR(
                "Frame loop: failed to create VkPipeline (capture id %" PRIu64 ") during loop repetition",
                target_capture_id);
        }

        // Restore original order before moving to the next index.
        std::swap(capture_ids[0], capture_ids[i]);
        std::swap(raw_infos[0], raw_infos[i]);
        std::swap(meta_infos[0], meta_infos[i]);
        meta_infos[0].decoded_value = &raw_infos[0];
        meta_infos[i].decoded_value = &raw_infos[i];
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateDataGraphPipelineSessionARM(
    const ApiCallInfo&                          call_info,
    args::CreateDataGraphPipelineSessionARM&    args)
{
    if (OnCreate(args.pSession))
    {
        VulkanReplayConsumer::Process_vkCreateDataGraphPipelineSessionARM(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkBindDataGraphPipelineSessionMemoryARM(
    const ApiCallInfo&                          call_info,
    args::BindDataGraphPipelineSessionMemoryARM& args)
{
    if (!getFrameLoopInfo().IsLooping())
    {
        // Pass through if not looping
        VulkanReplayConsumer::Process_vkBindDataGraphPipelineSessionMemoryARM(call_info, args);
    }
    else
    {
        VkBindDataGraphPipelineSessionMemoryInfoARM* raw_infos = args.pBindInfos.GetPointer();
        Decoded_VkBindDataGraphPipelineSessionMemoryInfoARM* meta_ptr = args.pBindInfos.GetMetaStructPointer();
        uint32_t original_count = args.bindInfoCount;
        for (uint32_t i = 0; i < args.bindInfoCount;)
        {
            const Decoded_VkBindDataGraphPipelineSessionMemoryInfoARM& meta = meta_ptr[i];
            // We need to bind the memory if the object hasn't been bound
            // or if it's being bound to a different memory
            bool need_bind = !boundMemory.contains(meta.session);
            if (!need_bind)
            {
                format::HandleId old_memory = boundMemory[meta.session];
                need_bind = old_memory != meta.memory;
            }

            if (!need_bind)
            {
                // If this object doesn't need to be bound,
                // delete it from the list,
                raw_infos[i] = raw_infos[args.bindInfoCount - 1];
                meta_ptr[i] = meta_ptr[args.bindInfoCount - 1];
                meta_ptr[i].decoded_value = &raw_infos[i];
                args.bindInfoCount -= 1;
            }
            else
            {
                boundMemory[meta.session] = meta.memory;
                i += 1;
            }
        }
        args.pBindInfos.SetLength(args.bindInfoCount);
        if (args.bindInfoCount > 0)
        {
            VulkanReplayConsumer::Process_vkBindDataGraphPipelineSessionMemoryARM(call_info, args);
        }
        args.bindInfoCount = original_count;
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyDataGraphPipelineSessionARM(
    const ApiCallInfo&                          call_info,
    args::DestroyDataGraphPipelineSessionARM&   args)
{
    if (OnDestroy(args.session))
    {
        VulkanReplayConsumer::Process_vkDestroyDataGraphPipelineSessionARM(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateIndirectCommandsLayoutEXT(
    const ApiCallInfo&                          call_info,
    args::CreateIndirectCommandsLayoutEXT&      args)
{
    if (OnCreate(args.pIndirectCommandsLayout))
    {
        VulkanReplayConsumer::Process_vkCreateIndirectCommandsLayoutEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyIndirectCommandsLayoutEXT(
    const ApiCallInfo&                          call_info,
    args::DestroyIndirectCommandsLayoutEXT&     args)
{
    if (OnDestroy(args.indirectCommandsLayout))
    {
        VulkanReplayConsumer::Process_vkDestroyIndirectCommandsLayoutEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateIndirectExecutionSetEXT(
    const ApiCallInfo&                          call_info,
    args::CreateIndirectExecutionSetEXT&        args)
{
    if (OnCreate(args.pIndirectExecutionSet))
    {
        VulkanReplayConsumer::Process_vkCreateIndirectExecutionSetEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyIndirectExecutionSetEXT(
    const ApiCallInfo&                          call_info,
    args::DestroyIndirectExecutionSetEXT&       args)
{
    if (OnDestroy(args.indirectExecutionSet))
    {
        VulkanReplayConsumer::Process_vkDestroyIndirectExecutionSetEXT(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkCreateAccelerationStructureKHR(
    const ApiCallInfo&                          call_info,
    args::CreateAccelerationStructureKHR&       args)
{
    if (OnCreate(args.pAccelerationStructure))
    {
        VulkanReplayConsumer::Process_vkCreateAccelerationStructureKHR(call_info, args);
    }
}

void VulkanReplayFrameLoopConsumerBase::Process_vkDestroyAccelerationStructureKHR(
    const ApiCallInfo&                          call_info,
    args::DestroyAccelerationStructureKHR&      args)
{
    if (OnDestroy(args.accelerationStructure))
    {
        VulkanReplayConsumer::Process_vkDestroyAccelerationStructureKHR(call_info, args);
    }
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
