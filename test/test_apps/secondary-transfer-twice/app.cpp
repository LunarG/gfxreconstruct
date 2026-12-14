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

#include <secondary_transfer_twice_app.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(secondary_transfer_twice)

// The buffers are divided in regions of this many uints. Every region of a transfer command of the secondary is one
// of them.
const uint32_t     REGION_ELEMENT_COUNT = 16;
const VkDeviceSize REGION_SIZE          = REGION_ELEMENT_COUNT * sizeof(uint32_t);

const uint32_t     SOURCE_REGION_COUNT  = 3;
const uint32_t     SOURCE_ELEMENT_COUNT = SOURCE_REGION_COUNT * REGION_ELEMENT_COUNT;
const VkDeviceSize SOURCE_SIZE          = SOURCE_REGION_COUNT * REGION_SIZE;

const uint32_t     DESTINATION_REGION_COUNT  = 4;
const uint32_t     DESTINATION_ELEMENT_COUNT = DESTINATION_REGION_COUNT * REGION_ELEMENT_COUNT;
const VkDeviceSize DESTINATION_SIZE          = DESTINATION_REGION_COUNT * REGION_SIZE;

// Which region of the source the secondary copies into each region of the destination. vkCmdCopyBuffer copies the
// source regions 0 and 1 and vkCmdCopyBuffer2KHR the source region 2. One destination region is never written, so
// it keeps the zeros it is initialized with.
const uint32_t NO_SOURCE_REGION                                     = UINT32_MAX;
const uint32_t DESTINATION_REGION_SOURCES[DESTINATION_REGION_COUNT] = { 0, NO_SOURCE_REGION, 1, 2 };

// How many times the primary executes the secondary. The seed and the snapshot buffers hold one part per execution.
const uint32_t EXECUTION_COUNT = 2;

const int NUM_FRAMES = 2;
#define IS_RUNNING(frame_num) frame_num < NUM_FRAMES;

// What the element of the source holds during an execution of the secondary
static uint32_t source_value(const int frame_num, uint32_t execution, uint32_t element)
{
    return ((execution + 1) << 24) | (static_cast<uint32_t>(frame_num + 1) << 16) | element;
}

void App::configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector, vkmock::TestConfig*)
{
    phys_device_selector.add_required_extension("VK_KHR_copy_commands2");
}

void App::create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer)
{
    VkBufferCreateInfo buffer_info = {};
    buffer_info.sType              = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_info.size               = size;
    buffer_info.usage              = usage;
    buffer_info.sharingMode        = VK_SHARING_MODE_EXCLUSIVE;
    VERIFY_VK_RESULT("failed to create buffer", init.disp.createBuffer(&buffer_info, nullptr, &buffer->buffer));

    VkMemoryRequirements memory_requirements;
    init.disp.getBufferMemoryRequirements(buffer->buffer, &memory_requirements);

    // Host coherent memory is always host visible as well
    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = memory_requirements.size;
    allocate_info.memoryTypeIndex =
        find_memory_type(memory_requirements.memoryTypeBits,
                         host_visible ? VK_MEMORY_PROPERTY_HOST_COHERENT_BIT : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    VERIFY_VK_RESULT("failed to allocate buffer memory",
                     init.disp.allocateMemory(&allocate_info, nullptr, &buffer->memory));

    VERIFY_VK_RESULT("failed to bind buffer memory", init.disp.bindBufferMemory(buffer->buffer, buffer->memory, 0));

    if (host_visible)
    {
        void* data = nullptr;
        VERIFY_VK_RESULT("failed to map buffer memory",
                         init.disp.mapMemory(buffer->memory, 0, VK_WHOLE_SIZE, 0, &data));
        buffer->mapped = static_cast<uint32_t*>(data);
        memset(buffer->mapped, 0, static_cast<size_t>(size));
    }
}

void App::destroy_buffer(Buffer* buffer)
{
    // Freeing the memory unmaps it
    init.disp.destroyBuffer(buffer->buffer, nullptr);
    init.disp.freeMemory(buffer->memory, nullptr);
    *buffer = Buffer();
}

void App::create_buffers()
{
    create_buffer(EXECUTION_COUNT * SOURCE_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, &seed_);
    create_buffer(SOURCE_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, false, &source_);
    create_buffer(
        DESTINATION_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, false, &destination_);
    create_buffer(EXECUTION_COUNT * DESTINATION_SIZE, VK_BUFFER_USAGE_TRANSFER_DST_BIT, true, &snapshot_);
}

void App::initialize_buffers()
{
    // One-time GPU-side initialization: what a transfer command of the first frame finds in its destination before
    // it runs is zeros, and so is the destination region that is never written.
    VkCommandBufferAllocateInfo allocate_info = {};
    allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandBufferCount          = 1;
    allocate_info.commandPool                 = command_pools_[0];
    VkCommandBuffer command_buffer;
    VERIFY_VK_RESULT("failed to allocate command buffer",
                     init.disp.allocateCommandBuffers(&allocate_info, &command_buffer));

    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    VERIFY_VK_RESULT("failed to begin command buffer", init.disp.beginCommandBuffer(command_buffer, &begin_info));

    init.disp.cmdFillBuffer(command_buffer, source_.buffer, 0, VK_WHOLE_SIZE, 0);
    init.disp.cmdFillBuffer(command_buffer, destination_.buffer, 0, VK_WHOLE_SIZE, 0);
    transfer_barrier(command_buffer);

    VERIFY_VK_RESULT("failed to end command buffer", init.disp.endCommandBuffer(command_buffer));

    VkSubmitInfo submit_info       = {};
    submit_info.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers    = &command_buffer;
    VERIFY_VK_RESULT("failed to submit queue", init.disp.queueSubmit(graphics_queue_, 1, &submit_info, VK_NULL_HANDLE));
    VERIFY_VK_RESULT("failed to wait for queue", init.disp.queueWaitIdle(graphics_queue_));

    init.disp.freeCommandBuffers(command_pools_[0], 1, &command_buffer);
}

void App::transfer_barrier(VkCommandBuffer command_buffer)
{
    // Orders every transfer command after the ones recorded before it, in both directions: a copy reads what the
    // previous one wrote, and the next write waits for the earlier read.
    VkMemoryBarrier barrier = {};
    barrier.sType           = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    barrier.srcAccessMask   = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask   = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 1,
                                 &barrier,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr);
}

void App::record_secondary()
{
    VkCommandBufferAllocateInfo allocate_info = {};
    allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandBufferCount          = 1;
    allocate_info.commandPool                 = recorded_once_pool_;
    allocate_info.level                       = VK_COMMAND_BUFFER_LEVEL_SECONDARY;
    VkResult result                           = init.disp.allocateCommandBuffers(&allocate_info, &secondary_);
    VERIFY_VK_RESULT("failed to allocate secondary command buffer", result);

    // The secondary is executed EXECUTION_COUNT times by the primary, which is what SIMULTANEOUS_USE is required
    // for.
    VkCommandBufferInheritanceInfo inheritance_info = {};
    inheritance_info.sType                          = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;

    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT;
    begin_info.pInheritanceInfo         = &inheritance_info;
    result                              = init.disp.beginCommandBuffer(secondary_, &begin_info);
    VERIFY_VK_RESULT("failed to begin secondary command buffer", result);

    // Source regions 0 and 1 to destination regions 0 and 2: one command with two regions that are not adjacent in
    // the destination.
    VkBufferCopy regions[2] = {};
    regions[0].srcOffset    = 0;
    regions[0].dstOffset    = 0;
    regions[0].size         = REGION_SIZE;
    regions[1].srcOffset    = REGION_SIZE;
    regions[1].dstOffset    = 2 * REGION_SIZE;
    regions[1].size         = REGION_SIZE;
    init.disp.cmdCopyBuffer(secondary_, source_.buffer, destination_.buffer, 2, regions);

    // Source region 2 to destination region 3. The two commands write different parts of the destination, so
    // nothing has to order them.
    VkBufferCopy2KHR region = {};
    region.sType            = VK_STRUCTURE_TYPE_BUFFER_COPY_2_KHR;
    region.srcOffset        = 2 * REGION_SIZE;
    region.dstOffset        = 3 * REGION_SIZE;
    region.size             = REGION_SIZE;

    VkCopyBufferInfo2KHR copy_info = {};
    copy_info.sType                = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2_KHR;
    copy_info.srcBuffer            = source_.buffer;
    copy_info.dstBuffer            = destination_.buffer;
    copy_info.regionCount          = 1;
    copy_info.pRegions             = &region;
    init.disp.cmdCopyBuffer2KHR(secondary_, &copy_info);

    result = init.disp.endCommandBuffer(secondary_);
    VERIFY_VK_RESULT("failed to end secondary command buffer", result);
}

void App::record_primary()
{
    VkCommandBufferAllocateInfo allocate_info = {};
    allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandBufferCount          = 1;
    allocate_info.commandPool                 = recorded_once_pool_;
    allocate_info.level                       = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    VkResult result                           = init.disp.allocateCommandBuffers(&allocate_info, &primary_);
    VERIFY_VK_RESULT("failed to allocate primary command buffer", result);

    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    result                              = init.disp.beginCommandBuffer(primary_, &begin_info);
    VERIFY_VK_RESULT("failed to begin primary command buffer", result);

    // Every execution of the secondary runs with its own part of the seed in the source, and the primary keeps what
    // it left in the destination. Each one is a separate vkCmdExecuteCommands.
    for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
    {
        VkBufferCopy seed_region = {};
        seed_region.srcOffset    = execution * SOURCE_SIZE;
        seed_region.dstOffset    = 0;
        seed_region.size         = SOURCE_SIZE;
        init.disp.cmdCopyBuffer(primary_, seed_.buffer, source_.buffer, 1, &seed_region);
        transfer_barrier(primary_);

        init.disp.cmdExecuteCommands(primary_, 1, &secondary_);
        transfer_barrier(primary_);

        VkBufferCopy snapshot_region = {};
        snapshot_region.srcOffset    = 0;
        snapshot_region.dstOffset    = execution * DESTINATION_SIZE;
        snapshot_region.size         = DESTINATION_SIZE;
        init.disp.cmdCopyBuffer(primary_, destination_.buffer, snapshot_.buffer, 1, &snapshot_region);
        transfer_barrier(primary_);
    }

    result = init.disp.endCommandBuffer(primary_);
    VERIFY_VK_RESULT("failed to end primary command buffer", result);
}

void App::write_seed(const int frame_num)
{
    for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
    {
        for (uint32_t element = 0; element < SOURCE_ELEMENT_COUNT; ++element)
        {
            seed_.mapped[execution * SOURCE_ELEMENT_COUNT + element] = source_value(frame_num, execution, element);
        }
    }
}

void App::verify_snapshot(const int frame_num)
{
    for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
    {
        for (uint32_t element = 0; element < DESTINATION_ELEMENT_COUNT; ++element)
        {
            const uint32_t source_region = DESTINATION_REGION_SOURCES[element / REGION_ELEMENT_COUNT];
            const uint32_t expected =
                (source_region == NO_SOURCE_REGION)
                    ? 0
                    : source_value(
                          frame_num, execution, source_region * REGION_ELEMENT_COUNT + element % REGION_ELEMENT_COUNT);

            const uint32_t value = snapshot_.mapped[execution * DESTINATION_ELEMENT_COUNT + element];
            if (value != expected)
            {
                char message[256];
                snprintf(message,
                         sizeof(message),
                         "frame %d, execution %u: destination element %u holds 0x%08x, expected 0x%08x",
                         frame_num,
                         execution,
                         element,
                         value,
                         expected);
                throw std::runtime_error(message);
            }
        }
    }
}

bool App::frame(const int frame_num)
{
    init.disp.waitForFences(1, &sync_.in_flight_fences[current_frame_], VK_TRUE, UINT64_MAX);

    uint32_t image_index = 0;
    VkResult result      = init.disp.acquireNextImageKHR(
        init.swapchain, UINT64_MAX, sync_.available_semaphores[current_frame_], VK_NULL_HANDLE, &image_index);

    if (result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        recreate_swapchain(true);
        return IS_RUNNING(frame_num);
    }
    else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
    {
        throw test::vulkan_exception("failed to acquire next image", result);
    }

    if (sync_.image_in_flight[image_index] != VK_NULL_HANDLE)
    {
        init.disp.waitForFences(1, &sync_.image_in_flight[image_index], VK_TRUE, UINT64_MAX);
    }
    sync_.image_in_flight[image_index] = sync_.in_flight_fences[current_frame_];

    // The only things that change from one submission of the primary to the next
    write_seed(frame_num);
    memset(snapshot_.mapped, 0, static_cast<size_t>(EXECUTION_COUNT * DESTINATION_SIZE));

    // The test does not render: a command buffer of the frame's own transitions the acquired image straight to
    // PRESENT_SRC so it can be presented. The primary cannot do it, because it is recorded once and the image
    // changes from frame to frame.
    init.disp.resetCommandPool(command_pools_[current_frame_], 0);
    VkCommandBufferAllocateInfo allocate_info = {};
    allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandBufferCount          = 1;
    allocate_info.commandPool                 = command_pools_[current_frame_];
    allocate_info.level                       = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    VkCommandBuffer present_transition;
    result = init.disp.allocateCommandBuffers(&allocate_info, &present_transition);
    VERIFY_VK_RESULT("failed to allocate command buffer", result);

    {
        VkCommandBufferBeginInfo begin_info = {};
        begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        begin_info.flags                    = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        result                              = init.disp.beginCommandBuffer(present_transition, &begin_info);
        VERIFY_VK_RESULT("failed to begin command buffer", result);

        VkImageMemoryBarrier image_barrier        = {};
        image_barrier.sType                       = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        image_barrier.image                       = init.swapchain_images[image_index];
        image_barrier.oldLayout                   = VK_IMAGE_LAYOUT_UNDEFINED;
        image_barrier.newLayout                   = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        image_barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        image_barrier.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;
        image_barrier.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
        image_barrier.srcAccessMask               = VK_ACCESS_NONE;
        image_barrier.dstAccessMask               = VK_ACCESS_NONE;
        init.disp.cmdPipelineBarrier(present_transition,
                                     VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                     VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                                     0,
                                     0,
                                     nullptr,
                                     0,
                                     nullptr,
                                     1,
                                     &image_barrier);

        result = init.disp.endCommandBuffer(present_transition);
        VERIFY_VK_RESULT("failed to end command buffer", result);
    }

    VkSubmitInfo submitInfo = {};
    submitInfo.sType        = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkSemaphore          wait_semaphores[] = { sync_.available_semaphores[current_frame_] };
    VkPipelineStageFlags wait_stages[]     = { VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT };
    submitInfo.waitSemaphoreCount          = 1;
    submitInfo.pWaitSemaphores             = wait_semaphores;
    submitInfo.pWaitDstStageMask           = wait_stages;

    VkCommandBuffer command_buffers[] = { present_transition, primary_ };
    submitInfo.commandBufferCount     = 2;
    submitInfo.pCommandBuffers        = command_buffers;

    VkSemaphore signal_semaphores[] = { sync_.finished_semaphore[image_index] };
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores    = signal_semaphores;

    init.disp.resetFences(1, &sync_.in_flight_fences[current_frame_]);

    result = init.disp.queueSubmit(graphics_queue_, 1, &submitInfo, sync_.in_flight_fences[current_frame_]);
    VERIFY_VK_RESULT("failed to submit queue", result);

    // The primary must have finished before the host reads what it wrote, and before it is submitted again
    result = init.disp.waitForFences(1, &sync_.in_flight_fences[current_frame_], VK_TRUE, UINT64_MAX);
    VERIFY_VK_RESULT("failed to wait for the submission", result);
    verify_snapshot(frame_num);

    VkPresentInfoKHR present_info = {};
    present_info.sType            = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

    present_info.waitSemaphoreCount = 1;
    present_info.pWaitSemaphores    = signal_semaphores;

    VkSwapchainKHR swapChains[] = { init.swapchain };
    present_info.swapchainCount = 1;
    present_info.pSwapchains    = swapChains;

    present_info.pImageIndices = &image_index;

    result = init.disp.queuePresentKHR(present_queue_, &present_info);
    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
    {
        recreate_swapchain(true);
        return frame_num >= NUM_FRAMES;
    }
    VERIFY_VK_RESULT("failed to present queue", result);

    current_frame_ = (current_frame_ + 1) % MAX_FRAMES_IN_FLIGHT;

    return IS_RUNNING(frame_num);
}

void App::cleanup()
{
    destroy_buffer(&seed_);
    destroy_buffer(&source_);
    destroy_buffer(&destination_);
    destroy_buffer(&snapshot_);

    for (size_t i = 0; i < sync_.finished_semaphore.size(); ++i)
    {
        init.disp.destroySemaphore(sync_.finished_semaphore[i], nullptr);
    }
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        init.disp.destroySemaphore(sync_.available_semaphores[i], nullptr);
        init.disp.destroyFence(sync_.in_flight_fences[i], nullptr);
    }

    init.disp.destroyCommandPool(recorded_once_pool_, nullptr);
    for (auto command_pool : command_pools_)
    {
        init.disp.destroyCommandPool(command_pool, nullptr);
    }
}

void App::setup()
{
    auto graphics_queue = init.device.get_queue(test::QueueType::graphics);
    if (!graphics_queue.has_value())
        throw std::runtime_error("could not get graphics queue");
    graphics_queue_ = *graphics_queue;

    auto present_queue = init.device.get_queue(test::QueueType::present);
    if (!present_queue.has_value())
        throw std::runtime_error("could not get present queue");
    present_queue_ = *present_queue;

    auto queue_family_index = init.device.get_queue_index(test::QueueType::graphics);
    if (!queue_family_index)
        throw std::runtime_error("could not find graphics queue");
    for (auto& command_pool : command_pools_)
    {
        command_pool = test::create_command_pool(init.disp, *queue_family_index);
    }
    recorded_once_pool_ = test::create_command_pool(init.disp, *queue_family_index);

    sync_ = test::create_sync_objects(init.swapchain, init.disp, MAX_FRAMES_IN_FLIGHT);

    create_buffers();
    initialize_buffers();
    record_secondary();
    record_primary();
}

GFXRECON_END_NAMESPACE(secondary_transfer_twice)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
