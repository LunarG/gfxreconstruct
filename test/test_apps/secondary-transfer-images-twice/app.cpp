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

#include <secondary_transfer_images_twice_app.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(secondary_transfer_images_twice)

// Every image has this format, so a texel is four bytes everywhere
const VkFormat IMAGE_FORMAT    = VK_FORMAT_R8G8B8A8_UNORM;
const uint32_t BYTES_PER_TEXEL = 4;

// The texture the upload buffer is copied to. Its two mip levels are uploaded separately.
const uint32_t     TEXTURE_SIZE      = 16;
const uint32_t     TEXTURE_MIP_COUNT = 2;
const VkDeviceSize MIP_0_SIZE        = TEXTURE_SIZE * TEXTURE_SIZE * BYTES_PER_TEXEL;
const VkDeviceSize MIP_1_SIZE        = (TEXTURE_SIZE / 2) * (TEXTURE_SIZE / 2) * BYTES_PER_TEXEL;

// The upload buffer holds mip 0 followed by mip 1
const VkDeviceSize UPLOAD_SIZE = MIP_0_SIZE + MIP_1_SIZE;

// Mip 0 of the texture is blitted to the whole blit target, which is twice as big
const uint32_t     BLIT_TARGET_SIZE  = 2 * TEXTURE_SIZE;
const VkDeviceSize BLIT_TARGET_BYTES = BLIT_TARGET_SIZE * BLIT_TARGET_SIZE * BYTES_PER_TEXEL;

// The array image has the size of the texture. Mip 0 of the texture is copied to its layer 1, and mip 1 to a
// rectangle in the middle of its layer 0. The rest of layer 0 is never written.
const uint32_t ARRAY_LAYER_COUNT = 2;
const int32_t  RECTANGLE_OFFSET  = TEXTURE_SIZE / 4;

// The readback buffer holds layer 1 of the array image, then the rectangle of its layer 0, then the blit target
const VkDeviceSize READBACK_LAYER_OFFSET     = 0;
const VkDeviceSize READBACK_RECTANGLE_OFFSET = MIP_0_SIZE;
const VkDeviceSize READBACK_BLIT_OFFSET      = MIP_0_SIZE + MIP_1_SIZE;
const VkDeviceSize READBACK_SIZE             = MIP_0_SIZE + MIP_1_SIZE + BLIT_TARGET_BYTES;

// How many times the primary executes the secondary. The seed and the snapshot buffers hold one part per execution.
const uint32_t EXECUTION_COUNT = 2;

const int NUM_FRAMES = 2;
#define IS_RUNNING(frame_num) frame_num < NUM_FRAMES;

// The texel that is uploaded to a mip level of the texture for an execution of the secondary. Red and green are
// gradients that tell where the texel is, swapped in mip 1 so that the two levels differ, and blue tells the
// execution and the frame.
static void texel(const int frame_num, uint32_t execution, uint32_t mip, uint32_t x, uint32_t y, uint8_t* rgba)
{
    const uint32_t size       = TEXTURE_SIZE >> mip;
    const uint8_t  gradient_x = static_cast<uint8_t>(x * 255 / (size - 1));
    const uint8_t  gradient_y = static_cast<uint8_t>(y * 255 / (size - 1));

    rgba[0] = (mip == 0) ? gradient_x : gradient_y;
    rgba[1] = (mip == 0) ? gradient_y : gradient_x;
    rgba[2] = static_cast<uint8_t>((execution + 1) * 80 + frame_num * 8);
    rgba[3] = 255;
}

static VkAccessFlags layout_access(VkImageLayout layout)
{
    switch (layout)
    {
        case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:
            return VK_ACCESS_TRANSFER_READ_BIT;
        case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:
            return VK_ACCESS_TRANSFER_WRITE_BIT;
        default:
            return 0;
    }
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
        buffer->mapped = static_cast<uint8_t*>(data);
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

void App::create_image(uint32_t size, uint32_t mip_levels, uint32_t array_layers, Image* image)
{
    VkImageCreateInfo image_info = {};
    image_info.sType             = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_info.imageType         = VK_IMAGE_TYPE_2D;
    image_info.format            = IMAGE_FORMAT;
    image_info.extent            = { size, size, 1 };
    image_info.mipLevels         = mip_levels;
    image_info.arrayLayers       = array_layers;
    image_info.samples           = VK_SAMPLE_COUNT_1_BIT;
    image_info.tiling            = VK_IMAGE_TILING_OPTIMAL;
    image_info.usage             = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    image_info.sharingMode       = VK_SHARING_MODE_EXCLUSIVE;
    image_info.initialLayout     = VK_IMAGE_LAYOUT_UNDEFINED;
    VERIFY_VK_RESULT("failed to create image", init.disp.createImage(&image_info, nullptr, &image->image));

    VkMemoryRequirements memory_requirements;
    init.disp.getImageMemoryRequirements(image->image, &memory_requirements);

    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize       = memory_requirements.size;
    allocate_info.memoryTypeIndex =
        find_memory_type(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    VERIFY_VK_RESULT("failed to allocate image memory",
                     init.disp.allocateMemory(&allocate_info, nullptr, &image->memory));
    VERIFY_VK_RESULT("failed to bind image memory", init.disp.bindImageMemory(image->image, image->memory, 0));
}

void App::destroy_image(Image* image)
{
    init.disp.destroyImage(image->image, nullptr);
    init.disp.freeMemory(image->memory, nullptr);
    *image = Image();
}

void App::create_resources()
{
    create_buffer(EXECUTION_COUNT * UPLOAD_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, &seed_);
    create_buffer(UPLOAD_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, false, &upload_);
    create_buffer(
        READBACK_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, false, &readback_);
    create_buffer(EXECUTION_COUNT * READBACK_SIZE, VK_BUFFER_USAGE_TRANSFER_DST_BIT, true, &snapshot_);

    create_image(TEXTURE_SIZE, TEXTURE_MIP_COUNT, 1, &texture_);
    create_image(BLIT_TARGET_SIZE, 1, 1, &blit_target_);
    create_image(TEXTURE_SIZE, 1, ARRAY_LAYER_COUNT, &array_image_);
}

void App::initialize_resources()
{
    // One-time GPU-side initialization. Every image is cleared to opaque black and left in the layout the secondary
    // expects to find it in: the texture as a transfer source, the other two as transfer destinations. The device
    // local buffers are zeroed. So what a transfer command of the first frame finds in its destination before it
    // runs is known, and so is the part of the array image that is never written.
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

    const VkClearColorValue       black      = { { 0.0f, 0.0f, 0.0f, 1.0f } };
    const VkImageSubresourceRange everything = {
        VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS
    };
    for (VkImage image : { texture_.image, blit_target_.image, array_image_.image })
    {
        image_barrier(command_buffer, image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        init.disp.cmdClearColorImage(
            command_buffer, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &everything);
    }
    image_barrier(
        command_buffer, texture_.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

    init.disp.cmdFillBuffer(command_buffer, upload_.buffer, 0, VK_WHOLE_SIZE, 0);
    init.disp.cmdFillBuffer(command_buffer, readback_.buffer, 0, VK_WHOLE_SIZE, 0);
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

void App::image_barrier(VkCommandBuffer command_buffer,
                        VkImage         image,
                        VkImageLayout   old_layout,
                        VkImageLayout   new_layout)
{
    // Every image is only ever used by transfer commands, with all its mip levels and layers in the same layout
    VkImageMemoryBarrier barrier        = {};
    barrier.sType                       = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.srcAccessMask               = layout_access(old_layout);
    barrier.dstAccessMask               = layout_access(new_layout);
    barrier.oldLayout                   = old_layout;
    barrier.newLayout                   = new_layout;
    barrier.srcQueueFamilyIndex         = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex         = VK_QUEUE_FAMILY_IGNORED;
    barrier.image                       = image;
    barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    barrier.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
    barrier.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;
    init.disp.cmdPipelineBarrier(command_buffer,
                                 (old_layout == VK_IMAGE_LAYOUT_UNDEFINED) ? VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT
                                                                           : VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 0,
                                 0,
                                 nullptr,
                                 0,
                                 nullptr,
                                 1,
                                 &barrier);
}

void App::record_secondary(VkCommandBuffer secondary)
{
    // The secondary is executed EXECUTION_COUNT times by the primary, which is what SIMULTANEOUS_USE is required
    // for.
    VkCommandBufferInheritanceInfo inheritance_info = {};
    inheritance_info.sType                          = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;

    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags                    = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT;
    begin_info.pInheritanceInfo         = &inheritance_info;
    VkResult result                     = init.disp.beginCommandBuffer(secondary, &begin_info);
    VERIFY_VK_RESULT("failed to begin secondary command buffer", result);

    const VkImageSubresourceLayers texture_mip_0 = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 };
    const VkImageSubresourceLayers texture_mip_1 = { VK_IMAGE_ASPECT_COLOR_BIT, 1, 0, 1 };
    const VkImageSubresourceLayers array_layer_0 = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 };
    const VkImageSubresourceLayers array_layer_1 = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 1 };
    const VkImageSubresourceLayers blit_target   = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 };

    const VkExtent3D mip_0_extent       = { TEXTURE_SIZE, TEXTURE_SIZE, 1 };
    const VkExtent3D mip_1_extent       = { TEXTURE_SIZE / 2, TEXTURE_SIZE / 2, 1 };
    const VkExtent3D blit_target_extent = { BLIT_TARGET_SIZE, BLIT_TARGET_SIZE, 1 };
    const VkOffset3D rectangle_offset   = { RECTANGLE_OFFSET, RECTANGLE_OFFSET, 0 };

    // The upload buffer to the two mip levels of the texture
    image_barrier(
        secondary, texture_.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    {
        VkBufferImageCopy regions[2] = {};
        regions[0].bufferOffset      = 0;
        regions[0].imageSubresource  = texture_mip_0;
        regions[0].imageExtent       = mip_0_extent;
        regions[1].bufferOffset      = MIP_0_SIZE;
        regions[1].imageSubresource  = texture_mip_1;
        regions[1].imageExtent       = mip_1_extent;
        init.disp.cmdCopyBufferToImage(
            secondary, upload_.buffer, texture_.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 2, regions);
    }
    image_barrier(
        secondary, texture_.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

    // Mip 0 of the texture to the whole blit target. With the nearest filter and a scale of two every texel of the
    // texture ends up in four texels of the target, unchanged.
    {
        VkImageBlit blit    = {};
        blit.srcSubresource = texture_mip_0;
        blit.srcOffsets[1]  = { static_cast<int32_t>(TEXTURE_SIZE), static_cast<int32_t>(TEXTURE_SIZE), 1 };
        blit.dstSubresource = blit_target;
        blit.dstOffsets[1]  = { static_cast<int32_t>(BLIT_TARGET_SIZE), static_cast<int32_t>(BLIT_TARGET_SIZE), 1 };
        init.disp.cmdBlitImage(secondary,
                               texture_.image,
                               VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                               blit_target_.image,
                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                               1,
                               &blit,
                               VK_FILTER_NEAREST);
    }

    // Mip 0 of the texture to layer 1 of the array image, and mip 1 to a rectangle in the middle of layer 0
    {
        VkImageCopy regions[2]    = {};
        regions[0].srcSubresource = texture_mip_0;
        regions[0].dstSubresource = array_layer_1;
        regions[0].extent         = mip_0_extent;
        regions[1].srcSubresource = texture_mip_1;
        regions[1].dstSubresource = array_layer_0;
        regions[1].dstOffset      = rectangle_offset;
        regions[1].extent         = mip_1_extent;
        init.disp.cmdCopyImage(secondary,
                               texture_.image,
                               VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                               array_image_.image,
                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                               2,
                               regions);
    }

    // What was written to the array image and to the blit target, to the readback buffer
    image_barrier(
        secondary, array_image_.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    image_barrier(
        secondary, blit_target_.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    {
        VkBufferImageCopy regions[2] = {};
        regions[0].bufferOffset      = READBACK_LAYER_OFFSET;
        regions[0].imageSubresource  = array_layer_1;
        regions[0].imageExtent       = mip_0_extent;
        regions[1].bufferOffset      = READBACK_RECTANGLE_OFFSET;
        regions[1].imageSubresource  = array_layer_0;
        regions[1].imageOffset       = rectangle_offset;
        regions[1].imageExtent       = mip_1_extent;
        init.disp.cmdCopyImageToBuffer(
            secondary, array_image_.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, readback_.buffer, 2, regions);
    }
    {
        VkBufferImageCopy2KHR region = {};
        region.sType                 = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2_KHR;
        region.bufferOffset          = READBACK_BLIT_OFFSET;
        region.imageSubresource      = blit_target;
        region.imageExtent           = blit_target_extent;

        VkCopyImageToBufferInfo2KHR copy_info = {};
        copy_info.sType                       = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2_KHR;
        copy_info.srcImage                    = blit_target_.image;
        copy_info.srcImageLayout              = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        copy_info.dstBuffer                   = readback_.buffer;
        copy_info.regionCount                 = 1;
        copy_info.pRegions                    = &region;
        init.disp.cmdCopyImageToBuffer2KHR(secondary, &copy_info);
    }

    // Leave the images as they were found, for the next execution
    image_barrier(
        secondary, array_image_.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    image_barrier(
        secondary, blit_target_.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    result = init.disp.endCommandBuffer(secondary);
    VERIFY_VK_RESULT("failed to end secondary command buffer", result);
}

void App::record_primary(VkCommandBuffer primary, VkCommandBuffer secondary, uint32_t image_index)
{
    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType                    = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    VkResult result                     = init.disp.beginCommandBuffer(primary, &begin_info);
    VERIFY_VK_RESULT("failed to begin primary command buffer", result);

    // The test does not render: transition the acquired image straight to PRESENT_SRC so it can be presented.
    {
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
        init.disp.cmdPipelineBarrier(primary,
                                     VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                     VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                                     0,
                                     0,
                                     nullptr,
                                     0,
                                     nullptr,
                                     1,
                                     &image_barrier);
    }

    // Every execution of the secondary runs with its own part of the seed in the upload buffer, and the primary
    // keeps what it left in the readback buffer. Each one is a separate vkCmdExecuteCommands.
    for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
    {
        VkBufferCopy seed_region = {};
        seed_region.srcOffset    = execution * UPLOAD_SIZE;
        seed_region.dstOffset    = 0;
        seed_region.size         = UPLOAD_SIZE;
        init.disp.cmdCopyBuffer(primary, seed_.buffer, upload_.buffer, 1, &seed_region);
        transfer_barrier(primary);

        init.disp.cmdExecuteCommands(primary, 1, &secondary);
        transfer_barrier(primary);

        VkBufferCopy snapshot_region = {};
        snapshot_region.srcOffset    = 0;
        snapshot_region.dstOffset    = execution * READBACK_SIZE;
        snapshot_region.size         = READBACK_SIZE;
        init.disp.cmdCopyBuffer(primary, readback_.buffer, snapshot_.buffer, 1, &snapshot_region);
        transfer_barrier(primary);
    }

    result = init.disp.endCommandBuffer(primary);
    VERIFY_VK_RESULT("failed to end primary command buffer", result);
}

void App::write_seed(const int frame_num)
{
    for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
    {
        uint8_t* rgba = seed_.mapped + execution * UPLOAD_SIZE;
        for (uint32_t mip = 0; mip < TEXTURE_MIP_COUNT; ++mip)
        {
            const uint32_t size = TEXTURE_SIZE >> mip;
            for (uint32_t y = 0; y < size; ++y)
            {
                for (uint32_t x = 0; x < size; ++x, rgba += BYTES_PER_TEXEL)
                {
                    texel(frame_num, execution, mip, x, y, rgba);
                }
            }
        }
    }
}

void App::verify_snapshot(const int frame_num)
{
    std::vector<uint8_t> expected(static_cast<size_t>(READBACK_SIZE));

    for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
    {
        // Layer 1 of the array image is mip 0 of the texture
        uint8_t* rgba = expected.data() + READBACK_LAYER_OFFSET;
        for (uint32_t y = 0; y < TEXTURE_SIZE; ++y)
        {
            for (uint32_t x = 0; x < TEXTURE_SIZE; ++x, rgba += BYTES_PER_TEXEL)
            {
                texel(frame_num, execution, 0, x, y, rgba);
            }
        }

        // The rectangle of layer 0 of the array image is mip 1 of the texture
        rgba = expected.data() + READBACK_RECTANGLE_OFFSET;
        for (uint32_t y = 0; y < TEXTURE_SIZE / 2; ++y)
        {
            for (uint32_t x = 0; x < TEXTURE_SIZE / 2; ++x, rgba += BYTES_PER_TEXEL)
            {
                texel(frame_num, execution, 1, x, y, rgba);
            }
        }

        // The blit target is mip 0 of the texture with every texel doubled in both directions
        rgba = expected.data() + READBACK_BLIT_OFFSET;
        for (uint32_t y = 0; y < BLIT_TARGET_SIZE; ++y)
        {
            for (uint32_t x = 0; x < BLIT_TARGET_SIZE; ++x, rgba += BYTES_PER_TEXEL)
            {
                texel(frame_num, execution, 0, x / 2, y / 2, rgba);
            }
        }

        const uint8_t* snapshot = snapshot_.mapped + execution * READBACK_SIZE;
        for (size_t offset = 0; offset < expected.size(); ++offset)
        {
            if (snapshot[offset] != expected[offset])
            {
                char message[256];
                snprintf(message,
                         sizeof(message),
                         "frame %d, execution %u: byte %zu of the readback buffer is 0x%02x, expected 0x%02x",
                         frame_num,
                         execution,
                         offset,
                         snapshot[offset],
                         expected[offset]);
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

    write_seed(frame_num);
    memset(snapshot_.mapped, 0, static_cast<size_t>(EXECUTION_COUNT * READBACK_SIZE));

    init.disp.resetCommandPool(command_pools_[current_frame_], 0);
    VkCommandBufferAllocateInfo allocate_info = {};
    allocate_info.sType                       = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandBufferCount          = 1;
    allocate_info.commandPool                 = command_pools_[current_frame_];
    allocate_info.level                       = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    VkCommandBuffer primary;
    result = init.disp.allocateCommandBuffers(&allocate_info, &primary);
    VERIFY_VK_RESULT("failed to allocate primary command buffer", result);

    allocate_info.level = VK_COMMAND_BUFFER_LEVEL_SECONDARY;
    VkCommandBuffer secondary;
    result = init.disp.allocateCommandBuffers(&allocate_info, &secondary);
    VERIFY_VK_RESULT("failed to allocate secondary command buffer", result);

    record_secondary(secondary);
    record_primary(primary, secondary, image_index);

    VkSubmitInfo submitInfo = {};
    submitInfo.sType        = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkSemaphore          wait_semaphores[] = { sync_.available_semaphores[current_frame_] };
    VkPipelineStageFlags wait_stages[]     = { VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT };
    submitInfo.waitSemaphoreCount          = 1;
    submitInfo.pWaitSemaphores             = wait_semaphores;
    submitInfo.pWaitDstStageMask           = wait_stages;

    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers    = &primary;

    VkSemaphore signal_semaphores[] = { sync_.finished_semaphore[image_index] };
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores    = signal_semaphores;

    init.disp.resetFences(1, &sync_.in_flight_fences[current_frame_]);

    result = init.disp.queueSubmit(graphics_queue_, 1, &submitInfo, sync_.in_flight_fences[current_frame_]);
    VERIFY_VK_RESULT("failed to submit queue", result);

    // The primary must have finished before the host reads what it wrote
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
    destroy_image(&texture_);
    destroy_image(&blit_target_);
    destroy_image(&array_image_);

    destroy_buffer(&seed_);
    destroy_buffer(&upload_);
    destroy_buffer(&readback_);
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

    create_resources();
    initialize_resources();
}

GFXRECON_END_NAMESPACE(secondary_transfer_images_twice)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
