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

#include <dump_resources_snapshot_app.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(dump_resources_snapshot)

const uint32_t     BUFFER_ELEMENT_COUNT = 64;
const VkDeviceSize BUFFER_SIZE          = BUFFER_ELEMENT_COUNT * sizeof(uint32_t);

const VkFormat IMAGE_FORMAT    = VK_FORMAT_R8G8B8A8_UNORM;
const uint32_t IMAGE_EXTENT    = 16;
const uint32_t IMAGE_MIP_COUNT = 2;

const int NUM_FRAMES = 2;
#define IS_RUNNING(frame_num) frame_num < NUM_FRAMES;

// What every element of a buffer holds once the given step of the given frame has written it
static uint32_t buffer_value(const int frame_num, uint32_t step)
{
    return (static_cast<uint32_t>(frame_num + 1) << 24) | (step << 16) | 0xABCD;
}

// What the image is cleared to. Every channel is a multiple of 1 / 255, so the bytes of the image are exact.
static VkClearColorValue clear_color(const int frame_num, uint32_t n)
{
    VkClearColorValue color = {};
    color.float32[0]        = static_cast<float>((frame_num + 1) * 16) / 255.0f;
    color.float32[1]        = static_cast<float>(n * 64) / 255.0f;
    color.float32[2]        = 0.0f;
    color.float32[3]        = 1.0f;
    return color;
}

// What the swapchain image of a frame is cleared to: red, green, blue, red, ... Every channel is 0 or 1, which is
// exact whatever the format of the swapchain is.
static VkClearColorValue swapchain_clear_color(const int frame_num)
{
    VkClearColorValue color      = {};
    color.float32[frame_num % 3] = 1.0f;
    color.float32[3]             = 1.0f;
    return color;
}

static VkImageSubresourceRange mip_range(uint32_t base_mip_level, uint32_t level_count)
{
    VkImageSubresourceRange range = {};
    range.aspectMask              = VK_IMAGE_ASPECT_COLOR_BIT;
    range.baseMipLevel            = base_mip_level;
    range.levelCount              = level_count;
    range.baseArrayLayer          = 0;
    range.layerCount              = 1;
    return range;
}

void App::configure_swapchain_builder(test::SwapchainBuilder& swapchain_builder, vkmock::TestConfig*)
{
    // The swapchain images are cleared with vkCmdClearColorImage
    swapchain_builder.add_image_usage_flags(VK_IMAGE_USAGE_TRANSFER_DST_BIT);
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
    create_buffer(BUFFER_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, false, &a_);
    create_buffer(BUFFER_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, false, &b_);
    create_buffer(2 * BUFFER_SIZE, VK_BUFFER_USAGE_TRANSFER_DST_BIT, true, &readback_);
}

void App::create_image()
{
    VkImageCreateInfo image_info = {};
    image_info.sType             = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_info.imageType         = VK_IMAGE_TYPE_2D;
    image_info.format            = IMAGE_FORMAT;
    image_info.extent            = { IMAGE_EXTENT, IMAGE_EXTENT, 1 };
    image_info.mipLevels         = IMAGE_MIP_COUNT;
    image_info.arrayLayers       = 1;
    image_info.samples           = VK_SAMPLE_COUNT_1_BIT;
    image_info.tiling            = VK_IMAGE_TILING_OPTIMAL;
    image_info.usage             = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                       VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    image_info.sharingMode   = VK_SHARING_MODE_EXCLUSIVE;
    image_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VERIFY_VK_RESULT("failed to create image", init.disp.createImage(&image_info, nullptr, &image_));

    VkMemoryRequirements memory_requirements;
    init.disp.getImageMemoryRequirements(image_, &memory_requirements);

    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = memory_requirements.size;
    allocate_info.memoryTypeIndex =
        find_memory_type(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    VERIFY_VK_RESULT("failed to allocate image memory",
                     init.disp.allocateMemory(&allocate_info, nullptr, &image_memory_));

    VERIFY_VK_RESULT("failed to bind image memory", init.disp.bindImageMemory(image_, image_memory_, 0));

    // The render pass only renders to the first mip level
    VkImageViewCreateInfo view_info = {};
    view_info.sType                 = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view_info.image                 = image_;
    view_info.viewType              = VK_IMAGE_VIEW_TYPE_2D;
    view_info.format                = IMAGE_FORMAT;
    view_info.subresourceRange      = mip_range(0, 1);
    VERIFY_VK_RESULT("failed to create image view", init.disp.createImageView(&view_info, nullptr, &attachment_view_));
}

void App::create_render_pass()
{
    // The render pass draws nothing. All it does is clear its attachment, which is what a snapshot taken after it
    // must show. The attachment comes in and goes out in the layout the primary left the whole image in.
    VkAttachmentDescription attachment = {};
    attachment.format                  = IMAGE_FORMAT;
    attachment.samples                 = VK_SAMPLE_COUNT_1_BIT;
    attachment.loadOp                  = VK_ATTACHMENT_LOAD_OP_CLEAR;
    attachment.storeOp                 = VK_ATTACHMENT_STORE_OP_STORE;
    attachment.stencilLoadOp           = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    attachment.stencilStoreOp          = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    attachment.initialLayout           = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    attachment.finalLayout             = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    VkAttachmentReference color_reference = {};
    color_reference.attachment            = 0;
    color_reference.layout                = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass = {};
    subpass.pipelineBindPoint    = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments    = &color_reference;

    VkRenderPassCreateInfo render_pass_info = {};
    render_pass_info.sType                  = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    render_pass_info.attachmentCount        = 1;
    render_pass_info.pAttachments           = &attachment;
    render_pass_info.subpassCount           = 1;
    render_pass_info.pSubpasses             = &subpass;
    VERIFY_VK_RESULT("failed to create render pass",
                     init.disp.createRenderPass(&render_pass_info, nullptr, &render_pass_));

    VkFramebufferCreateInfo framebuffer_info = {};
    framebuffer_info.sType                   = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebuffer_info.renderPass              = render_pass_;
    framebuffer_info.attachmentCount         = 1;
    framebuffer_info.pAttachments            = &attachment_view_;
    framebuffer_info.width                   = IMAGE_EXTENT;
    framebuffer_info.height                  = IMAGE_EXTENT;
    framebuffer_info.layers                  = 1;
    VERIFY_VK_RESULT("failed to create framebuffer",
                     init.disp.createFramebuffer(&framebuffer_info, nullptr, &framebuffer_));
}

void App::allocate_command_buffers()
{
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
    {
        VkCommandBufferAllocateInfo allocate_info = {};
        allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocate_info.commandBufferCount          = 1;
        allocate_info.commandPool                 = command_pools_[i];

        allocate_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        VERIFY_VK_RESULT("failed to allocate command buffer",
                         init.disp.allocateCommandBuffers(&allocate_info, &present_transitions_[i]));
        VERIFY_VK_RESULT("failed to allocate primary command buffer",
                         init.disp.allocateCommandBuffers(&allocate_info, &primaries_[i]));

        allocate_info.level = VK_COMMAND_BUFFER_LEVEL_SECONDARY;
        VERIFY_VK_RESULT("failed to allocate secondary command buffer",
                         init.disp.allocateCommandBuffers(&allocate_info, &secondaries_[i]));
    }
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

void App::record_present_transition(VkCommandBuffer command_buffer, VkImage swapchain_image, const int frame_num)
{
    // The test does not render to the swapchain: the acquired image is cleared, so that a snapshot finds something
    // it can be checked against in it, and goes to PRESENT_SRC so it can be presented.
    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    VERIFY_VK_RESULT("failed to begin command buffer", init.disp.beginCommandBuffer(command_buffer, &begin_info));

    const VkImageSubresourceRange whole_image = mip_range(0, 1);

    // T1
    VkImageMemoryBarrier image_barrier = {};
    image_barrier.sType                = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    image_barrier.image                = swapchain_image;
    image_barrier.oldLayout            = VK_IMAGE_LAYOUT_UNDEFINED;
    image_barrier.newLayout            = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    image_barrier.srcQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    image_barrier.dstQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    image_barrier.subresourceRange     = whole_image;
    image_barrier.srcAccessMask        = VK_ACCESS_NONE;
    image_barrier.dstAccessMask        = VK_ACCESS_TRANSFER_WRITE_BIT;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &image_barrier);

    // T2
    const VkClearColorValue color = swapchain_clear_color(frame_num);
    init.disp.cmdClearColorImage(
        command_buffer, swapchain_image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &color, 1, &whole_image);

    // T3
    image_barrier.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    image_barrier.newLayout     = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
    image_barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    image_barrier.dstAccessMask = VK_ACCESS_NONE;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &image_barrier);

    VERIFY_VK_RESULT("failed to end command buffer", init.disp.endCommandBuffer(command_buffer));
}

void App::record_secondary(VkCommandBuffer command_buffer, const int frame_num)
{
    // Executed outside of any render pass
    VkCommandBufferInheritanceInfo inheritance_info = {};
    inheritance_info.sType                          = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;

    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    begin_info.pInheritanceInfo         = &inheritance_info;
    VERIFY_VK_RESULT("failed to begin secondary command buffer",
                     init.disp.beginCommandBuffer(command_buffer, &begin_info));

    // S1
    init.disp.cmdFillBuffer(command_buffer, b_.buffer, 0, VK_WHOLE_SIZE, buffer_value(frame_num, 3));

    // S2
    transfer_barrier(command_buffer);

    // S3
    init.disp.cmdFillBuffer(command_buffer, a_.buffer, 0, VK_WHOLE_SIZE, buffer_value(frame_num, 4));

    VERIFY_VK_RESULT("failed to end secondary command buffer", init.disp.endCommandBuffer(command_buffer));
}

void App::record_primary(VkCommandBuffer command_buffer, VkCommandBuffer secondary, const int frame_num)
{
    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    VERIFY_VK_RESULT("failed to begin primary command buffer",
                     init.disp.beginCommandBuffer(command_buffer, &begin_info));

    // P1
    init.disp.cmdFillBuffer(command_buffer, a_.buffer, 0, VK_WHOLE_SIZE, buffer_value(frame_num, 1));

    // P2
    transfer_barrier(command_buffer);

    // P3
    VkBufferCopy whole_buffer = {};
    whole_buffer.srcOffset    = 0;
    whole_buffer.dstOffset    = 0;
    whole_buffer.size         = BUFFER_SIZE;
    init.disp.cmdCopyBuffer(command_buffer, a_.buffer, b_.buffer, 1, &whole_buffer);

    // P4
    transfer_barrier(command_buffer);

    // P5
    init.disp.cmdFillBuffer(command_buffer, a_.buffer, 0, VK_WHOLE_SIZE, buffer_value(frame_num, 2));

    // P6: what the image held is not needed any more
    VkImageMemoryBarrier image_barriers[2] = {};
    for (VkImageMemoryBarrier& image_barrier : image_barriers)
    {
        image_barrier.sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        image_barrier.image               = image_;
        image_barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        image_barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    }

    image_barriers[0].oldLayout        = VK_IMAGE_LAYOUT_UNDEFINED;
    image_barriers[0].newLayout        = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    image_barriers[0].srcAccessMask    = VK_ACCESS_NONE;
    image_barriers[0].dstAccessMask    = VK_ACCESS_TRANSFER_WRITE_BIT;
    image_barriers[0].subresourceRange = mip_range(0, IMAGE_MIP_COUNT);
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 image_barriers);

    // P7, P8
    for (uint32_t mip = 0; mip < IMAGE_MIP_COUNT; ++mip)
    {
        const VkClearColorValue       color = clear_color(frame_num, mip + 1);
        const VkImageSubresourceRange range = mip_range(mip, 1);
        init.disp.cmdClearColorImage(command_buffer, image_, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &color, 1, &range);
    }

    // P9: from here until P10 the two mip levels are in different layouts
    image_barriers[0].oldLayout        = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    image_barriers[0].newLayout        = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    image_barriers[0].srcAccessMask    = VK_ACCESS_TRANSFER_WRITE_BIT;
    image_barriers[0].dstAccessMask    = VK_ACCESS_TRANSFER_READ_BIT;
    image_barriers[0].subresourceRange = mip_range(0, 1);
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 image_barriers);

    // P10: the whole image in one layout again. The memory barrier orders the transfer commands of the secondary
    // after the ones above.
    image_barriers[0].oldLayout        = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    image_barriers[0].newLayout        = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    image_barriers[0].srcAccessMask    = VK_ACCESS_TRANSFER_READ_BIT;
    image_barriers[0].dstAccessMask    = VK_ACCESS_SHADER_READ_BIT;
    image_barriers[0].subresourceRange = mip_range(0, 1);
    image_barriers[1].oldLayout        = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    image_barriers[1].newLayout        = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    image_barriers[1].srcAccessMask    = VK_ACCESS_TRANSFER_WRITE_BIT;
    image_barriers[1].dstAccessMask    = VK_ACCESS_SHADER_READ_BIT;
    image_barriers[1].subresourceRange = mip_range(1, 1);

    VkMemoryBarrier memory_barrier = {};
    memory_barrier.sType           = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    memory_barrier.srcAccessMask   = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
    memory_barrier.dstAccessMask   = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                                 0,
                                 1,
                                 &memory_barrier,
                                 0,
                                 nullptr,
                                 2,
                                 image_barriers);

    // P11
    init.disp.cmdExecuteCommands(command_buffer, 1, &secondary);

    // P12
    transfer_barrier(command_buffer);

    // P13
    VkClearValue clear_value = {};
    clear_value.color        = clear_color(frame_num, 3);

    VkRenderPassBeginInfo render_pass_begin    = {};
    render_pass_begin.sType                    = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    render_pass_begin.renderPass               = render_pass_;
    render_pass_begin.framebuffer              = framebuffer_;
    render_pass_begin.renderArea.extent.width  = IMAGE_EXTENT;
    render_pass_begin.renderArea.extent.height = IMAGE_EXTENT;
    render_pass_begin.clearValueCount          = 1;
    render_pass_begin.pClearValues             = &clear_value;
    init.disp.cmdBeginRenderPass(command_buffer, &render_pass_begin, VK_SUBPASS_CONTENTS_INLINE);

    // P14: any command will do. What matters is that it is inside the render pass instance.
    VkViewport viewport = {};
    viewport.width      = static_cast<float>(IMAGE_EXTENT);
    viewport.height     = static_cast<float>(IMAGE_EXTENT);
    viewport.maxDepth   = 1.0f;
    init.disp.cmdSetViewport(command_buffer, 0, 1, &viewport);

    // P15
    init.disp.cmdEndRenderPass(command_buffer);

    // P16, P17: for the host to check
    init.disp.cmdCopyBuffer(command_buffer, a_.buffer, readback_.buffer, 1, &whole_buffer);

    whole_buffer.dstOffset = BUFFER_SIZE;
    init.disp.cmdCopyBuffer(command_buffer, b_.buffer, readback_.buffer, 1, &whole_buffer);

    VERIFY_VK_RESULT("failed to end primary command buffer", init.disp.endCommandBuffer(command_buffer));
}

void App::verify_readback(const int frame_num)
{
    // The secondary is the last one to write both buffers
    const uint32_t expected[2] = { buffer_value(frame_num, 4), buffer_value(frame_num, 3) };

    for (uint32_t buffer = 0; buffer < 2; ++buffer)
    {
        for (uint32_t element = 0; element < BUFFER_ELEMENT_COUNT; ++element)
        {
            const uint32_t value = readback_.mapped[buffer * BUFFER_ELEMENT_COUNT + element];
            if (value != expected[buffer])
            {
                char message[256];
                snprintf(message,
                         sizeof(message),
                         "frame %d: element %u of buffer %c holds 0x%08x, expected 0x%08x",
                         frame_num,
                         element,
                         buffer == 0 ? 'a' : 'b',
                         value,
                         expected[buffer]);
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

    memset(readback_.mapped, 0, static_cast<size_t>(2 * BUFFER_SIZE));

    // Everything is recorded again every frame: what the commands write depends on the frame
    init.disp.resetCommandPool(command_pools_[current_frame_], 0);

    const VkCommandBuffer present_transition = present_transitions_[current_frame_];
    const VkCommandBuffer secondary          = secondaries_[current_frame_];
    const VkCommandBuffer primary            = primaries_[current_frame_];

    record_present_transition(present_transition, init.swapchain_images[image_index], frame_num);
    record_secondary(secondary, frame_num);
    record_primary(primary, secondary, frame_num);

    VkSubmitInfo submitInfo = {};
    submitInfo.sType        = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkSemaphore          wait_semaphores[] = { sync_.available_semaphores[current_frame_] };
    VkPipelineStageFlags wait_stages[]     = { VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT };
    submitInfo.waitSemaphoreCount          = 1;
    submitInfo.pWaitSemaphores             = wait_semaphores;
    submitInfo.pWaitDstStageMask           = wait_stages;

    // The primary is not the first command buffer of the submission
    VkCommandBuffer command_buffers[] = { present_transition, primary };
    submitInfo.commandBufferCount     = 2;
    submitInfo.pCommandBuffers        = command_buffers;

    VkSemaphore signal_semaphores[] = { sync_.finished_semaphore[image_index] };
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores    = signal_semaphores;

    init.disp.resetFences(1, &sync_.in_flight_fences[current_frame_]);

    result = init.disp.queueSubmit(graphics_queue_, 1, &submitInfo, sync_.in_flight_fences[current_frame_]);
    VERIFY_VK_RESULT("failed to submit queue", result);

    // The primary must have finished before the host reads what it wrote. This is also the block a snapshot that
    // is not taken inside a command buffer is requested after.
    result = init.disp.waitForFences(1, &sync_.in_flight_fences[current_frame_], VK_TRUE, UINT64_MAX);
    VERIFY_VK_RESULT("failed to wait for the submission", result);
    verify_readback(frame_num);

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
    init.disp.destroyFramebuffer(framebuffer_, nullptr);
    init.disp.destroyRenderPass(render_pass_, nullptr);
    init.disp.destroyImageView(attachment_view_, nullptr);
    init.disp.destroyImage(image_, nullptr);
    init.disp.freeMemory(image_memory_, nullptr);

    destroy_buffer(&a_);
    destroy_buffer(&b_);
    destroy_buffer(&readback_);

    for (size_t i = 0; i < sync_.finished_semaphore.size(); ++i)
    {
        init.disp.destroySemaphore(sync_.finished_semaphore[i], nullptr);
    }
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        init.disp.destroySemaphore(sync_.available_semaphores[i], nullptr);
        init.disp.destroyFence(sync_.in_flight_fences[i], nullptr);
    }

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

    sync_ = test::create_sync_objects(init.swapchain, init.disp, MAX_FRAMES_IN_FLIGHT);

    create_buffers();
    create_image();
    create_render_pass();
    allocate_command_buffers();
}

GFXRECON_END_NAMESPACE(dump_resources_snapshot)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
