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

#include <secondary_as_rebuild_twice_app.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(secondary_as_rebuild_twice)

// The geometry of the bottom level acceleration structure is one triangle: three vertices of three floats each
const uint32_t     VERTEX_COUNT     = 3;
const VkDeviceSize VERTEX_STRIDE    = 3 * sizeof(float);
const VkDeviceSize VERTEX_DATA_SIZE = VERTEX_COUNT * VERTEX_STRIDE;

// The flags of a build must be the ones its acceleration structure was sized with
const VkBuildAccelerationStructureFlagsKHR BUILD_FLAGS = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;

// How many times the primary executes the secondary. The seed buffer holds one triangle per execution.
const uint32_t EXECUTION_COUNT = 2;

const int NUM_FRAMES = 2;
#define IS_RUNNING(frame_num) frame_num < NUM_FRAMES;

void App::configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig* test_config)
{
    // Buffer device addresses are core in Vulkan 1.2
    instance_builder.require_api_version(1, 2, 0);
    TestAppBase::configure_instance_builder(instance_builder, test_config);
}

void App::configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector, vkmock::TestConfig*)
{
    phys_device_selector.set_minimum_version(1, 2);
    phys_device_selector.add_required_extension("VK_KHR_deferred_host_operations");
    phys_device_selector.add_required_extension("VK_KHR_acceleration_structure");

    VkPhysicalDeviceVulkan12Features features_12 = {};
    features_12.bufferDeviceAddress              = VK_TRUE;
    phys_device_selector.set_required_features_12(features_12);

    VkPhysicalDeviceAccelerationStructureFeaturesKHR acceleration_structure_features = {};
    acceleration_structure_features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR;
    acceleration_structure_features.accelerationStructure = VK_TRUE;
    phys_device_selector.add_required_extension_features(acceleration_structure_features);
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

    // The memory of a buffer whose address is queried must be allocated for it
    VkMemoryAllocateFlagsInfo flags_info = {};
    flags_info.sType                     = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO;
    flags_info.flags                     = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;

    // Host coherent memory is always host visible as well
    VkMemoryAllocateInfo allocate_info = {};
    allocate_info.sType                = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.pNext                = (usage & VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT) ? &flags_info : nullptr;
    allocate_info.allocationSize       = memory_requirements.size;
    allocate_info.memoryTypeIndex =
        find_memory_type(memory_requirements.memoryTypeBits,
                         host_visible ? VK_MEMORY_PROPERTY_HOST_COHERENT_BIT : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    VERIFY_VK_RESULT("failed to allocate buffer memory",
                     init.disp.allocateMemory(&allocate_info, nullptr, &buffer->memory));

    VERIFY_VK_RESULT("failed to bind buffer memory", init.disp.bindBufferMemory(buffer->buffer, buffer->memory, 0));

    if (host_visible)
    {
        VERIFY_VK_RESULT("failed to map buffer memory",
                         init.disp.mapMemory(buffer->memory, 0, VK_WHOLE_SIZE, 0, &buffer->mapped));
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

VkDeviceAddress App::get_buffer_address(VkBuffer buffer)
{
    VkBufferDeviceAddressInfo address_info = {};
    address_info.sType                     = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
    address_info.buffer                    = buffer;
    return init.disp.getBufferDeviceAddress(&address_info);
}

void App::fill_blas_geometry(VkAccelerationStructureGeometryKHR* geometry)
{
    *geometry              = {};
    geometry->sType        = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
    geometry->geometryType = VK_GEOMETRY_TYPE_TRIANGLES_KHR;
    geometry->flags        = VK_GEOMETRY_OPAQUE_BIT_KHR;

    VkAccelerationStructureGeometryTrianglesDataKHR& triangles = geometry->geometry.triangles;
    triangles.sType                    = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR;
    triangles.vertexFormat             = VK_FORMAT_R32G32B32_SFLOAT;
    triangles.vertexData.deviceAddress = vertex_buffer_address_;
    triangles.vertexStride             = VERTEX_STRIDE;
    triangles.maxVertex                = VERTEX_COUNT - 1;
    triangles.indexType                = VK_INDEX_TYPE_NONE_KHR;
}

void App::fill_tlas_geometry(VkAccelerationStructureGeometryKHR* geometry)
{
    *geometry              = {};
    geometry->sType        = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
    geometry->geometryType = VK_GEOMETRY_TYPE_INSTANCES_KHR;
    geometry->flags        = VK_GEOMETRY_OPAQUE_BIT_KHR;

    VkAccelerationStructureGeometryInstancesDataKHR& instances = geometry->geometry.instances;
    instances.sType              = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR;
    instances.arrayOfPointers    = VK_FALSE;
    instances.data.deviceAddress = instance_buffer_address_;
}

void App::create_acceleration_structure(VkAccelerationStructureTypeKHR            type,
                                        const VkAccelerationStructureGeometryKHR& geometry,
                                        AccelerationStructure*                    acceleration_structure,
                                        VkDeviceSize*                             scratch_size)
{
    // Every acceleration structure of the test has one geometry with one primitive: a triangle or an instance
    VkAccelerationStructureBuildGeometryInfoKHR build_info = {};
    build_info.sType         = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
    build_info.type          = type;
    build_info.flags         = BUILD_FLAGS;
    build_info.mode          = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
    build_info.geometryCount = 1;
    build_info.pGeometries   = &geometry;

    const uint32_t primitive_count = 1;

    VkAccelerationStructureBuildSizesInfoKHR sizes = {};
    sizes.sType                                    = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;
    init.disp.getAccelerationStructureBuildSizesKHR(
        VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &build_info, &primitive_count, &sizes);

    create_buffer(sizes.accelerationStructureSize,
                  VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                  false,
                  &acceleration_structure->storage);

    VkAccelerationStructureCreateInfoKHR create_info = {};
    create_info.sType                                = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR;
    create_info.buffer                               = acceleration_structure->storage.buffer;
    create_info.size                                 = sizes.accelerationStructureSize;
    create_info.type                                 = type;
    VERIFY_VK_RESULT("failed to create acceleration structure",
                     init.disp.createAccelerationStructureKHR(&create_info, nullptr, &acceleration_structure->handle));

    *scratch_size = sizes.buildScratchSize;
}

void App::destroy_acceleration_structure(AccelerationStructure* acceleration_structure)
{
    init.disp.destroyAccelerationStructureKHR(acceleration_structure->handle, nullptr);
    destroy_buffer(&acceleration_structure->storage);
    acceleration_structure->handle = VK_NULL_HANDLE;
}

void App::create_scratch(VkDeviceSize size, Scratch* scratch)
{
    VkPhysicalDeviceAccelerationStructurePropertiesKHR acceleration_structure_properties = {};
    acceleration_structure_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR;

    VkPhysicalDeviceProperties2 properties = {};
    properties.sType                       = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
    properties.pNext                       = &acceleration_structure_properties;
    init.inst_disp.getPhysicalDeviceProperties2(init.physical_device, &properties);

    // The address a build is given for its scratch data must be aligned. The buffer has room to round its own up.
    const VkDeviceSize alignment = acceleration_structure_properties.minAccelerationStructureScratchOffsetAlignment;
    create_buffer(size + alignment,
                  VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                  false,
                  &scratch->buffer);

    const VkDeviceAddress address = get_buffer_address(scratch->buffer.buffer);
    scratch->address              = (address + alignment - 1) / alignment * alignment;
}

void App::create_resources()
{
    create_buffer(EXECUTION_COUNT * VERTEX_DATA_SIZE, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, &seed_);

    create_buffer(VERTEX_DATA_SIZE,
                  VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR |
                      VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                  false,
                  &vertex_buffer_);
    vertex_buffer_address_ = get_buffer_address(vertex_buffer_.buffer);

    // The bottom level acceleration structure and the one it is cloned to, which needs the same size
    VkAccelerationStructureGeometryKHR geometry;
    fill_blas_geometry(&geometry);

    VkDeviceSize scratch_size = 0;
    create_acceleration_structure(VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR, geometry, &blas_, &scratch_size);
    create_acceleration_structure(
        VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR, geometry, &blas_copy_, &scratch_size);
    create_scratch(scratch_size, &blas_scratch_);

    // The top level acceleration structure has one instance of the bottom level one. An instance refers to its
    // acceleration structure by address, which does not change when that is rebuilt, so the instance is written
    // once, here.
    create_buffer(sizeof(VkAccelerationStructureInstanceKHR),
                  VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR |
                      VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                  true,
                  &instance_buffer_);
    instance_buffer_address_ = get_buffer_address(instance_buffer_.buffer);

    VkAccelerationStructureDeviceAddressInfoKHR blas_address_info = {};
    blas_address_info.sType                 = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR;
    blas_address_info.accelerationStructure = blas_.handle;

    VkAccelerationStructureInstanceKHR instance = {};
    instance.transform.matrix[0][0]             = 1.0f;
    instance.transform.matrix[1][1]             = 1.0f;
    instance.transform.matrix[2][2]             = 1.0f;
    instance.mask                               = 0xff;
    instance.flags                              = VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR;
    instance.accelerationStructureReference = init.disp.getAccelerationStructureDeviceAddressKHR(&blas_address_info);
    memcpy(instance_buffer_.mapped, &instance, sizeof(instance));

    fill_tlas_geometry(&geometry);
    create_acceleration_structure(VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR, geometry, &tlas_, &scratch_size);
    create_scratch(scratch_size, &tlas_scratch_);
}

void App::initialize_vertex_buffer()
{
    // One-time GPU-side initialization, so that what the first copy to the vertex buffer finds in it is known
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

    init.disp.cmdFillBuffer(command_buffer, vertex_buffer_.buffer, 0, VK_WHOLE_SIZE, 0);
    barrier(command_buffer);

    VERIFY_VK_RESULT("failed to end command buffer", init.disp.endCommandBuffer(command_buffer));

    VkSubmitInfo submit_info       = {};
    submit_info.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers    = &command_buffer;
    VERIFY_VK_RESULT("failed to submit queue", init.disp.queueSubmit(graphics_queue_, 1, &submit_info, VK_NULL_HANDLE));
    VERIFY_VK_RESULT("failed to wait for queue", init.disp.queueWaitIdle(graphics_queue_));

    init.disp.freeCommandBuffers(command_pools_[0], 1, &command_buffer);
}

void App::barrier(VkCommandBuffer command_buffer)
{
    // Orders every command of the test after the ones recorded before it. They are all transfer commands or
    // acceleration structure builds and copies: a build reads its vertex or instance buffer as a shader would, and
    // reads and writes acceleration structures.
    const VkAccessFlags access = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT |
                                 VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR |
                                 VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
    const VkPipelineStageFlags stages =
        VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;

    VkMemoryBarrier memory_barrier = {};
    memory_barrier.sType           = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    memory_barrier.srcAccessMask   = access;
    memory_barrier.dstAccessMask   = access;
    init.disp.cmdPipelineBarrier(command_buffer, stages, stages, 0, 1, &memory_barrier, 0, nullptr, 0, nullptr);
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

    // A build from scratch of the bottom level acceleration structure, from whatever the vertex buffer holds when
    // the secondary is executed
    VkAccelerationStructureGeometryKHR geometry;
    fill_blas_geometry(&geometry);

    VkAccelerationStructureBuildGeometryInfoKHR build_info = {};
    build_info.sType                     = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
    build_info.type                      = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
    build_info.flags                     = BUILD_FLAGS;
    build_info.mode                      = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
    build_info.dstAccelerationStructure  = blas_.handle;
    build_info.geometryCount             = 1;
    build_info.pGeometries               = &geometry;
    build_info.scratchData.deviceAddress = blas_scratch_.address;

    VkAccelerationStructureBuildRangeInfoKHR range = {};
    range.primitiveCount                           = 1;

    const VkAccelerationStructureBuildRangeInfoKHR* ranges = &range;
    init.disp.cmdBuildAccelerationStructuresKHR(secondary, 1, &build_info, &ranges);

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

    // Every execution of the secondary rebuilds the bottom level acceleration structure from its own triangle of the
    // seed. Each one is a separate vkCmdExecuteCommands.
    for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
    {
        VkBufferCopy seed_region = {};
        seed_region.srcOffset    = execution * VERTEX_DATA_SIZE;
        seed_region.dstOffset    = 0;
        seed_region.size         = VERTEX_DATA_SIZE;
        init.disp.cmdCopyBuffer(primary, seed_.buffer, vertex_buffer_.buffer, 1, &seed_region);
        barrier(primary);

        init.disp.cmdExecuteCommands(primary, 1, &secondary);
        barrier(primary);

        // Between the two builds, keep a clone of what the first one built
        if (execution == 0)
        {
            VkCopyAccelerationStructureInfoKHR copy_info = {};
            copy_info.sType                              = VK_STRUCTURE_TYPE_COPY_ACCELERATION_STRUCTURE_INFO_KHR;
            copy_info.src                                = blas_.handle;
            copy_info.dst                                = blas_copy_.handle;
            copy_info.mode                               = VK_COPY_ACCELERATION_STRUCTURE_MODE_CLONE_KHR;
            init.disp.cmdCopyAccelerationStructureKHR(primary, &copy_info);
            barrier(primary);
        }
    }

    // The top level acceleration structure, over what the second build left in the bottom level one
    {
        VkAccelerationStructureGeometryKHR geometry;
        fill_tlas_geometry(&geometry);

        VkAccelerationStructureBuildGeometryInfoKHR build_info = {};
        build_info.sType                     = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
        build_info.type                      = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
        build_info.flags                     = BUILD_FLAGS;
        build_info.mode                      = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
        build_info.dstAccelerationStructure  = tlas_.handle;
        build_info.geometryCount             = 1;
        build_info.pGeometries               = &geometry;
        build_info.scratchData.deviceAddress = tlas_scratch_.address;

        VkAccelerationStructureBuildRangeInfoKHR range = {};
        range.primitiveCount                           = 1;

        const VkAccelerationStructureBuildRangeInfoKHR* ranges = &range;
        init.disp.cmdBuildAccelerationStructuresKHR(primary, 1, &build_info, &ranges);
    }

    result = init.disp.endCommandBuffer(primary);
    VERIFY_VK_RESULT("failed to end primary command buffer", result);
}

void App::write_seed(const int frame_num)
{
    // The triangle of an execution sits in the plane z = execution, at x = frame, both counted from one
    float* vertices = static_cast<float*>(seed_.mapped);
    for (uint32_t execution = 0; execution < EXECUTION_COUNT; ++execution)
    {
        const float x = static_cast<float>(frame_num + 1);
        const float z = static_cast<float>(execution + 1);

        const float triangle[VERTEX_COUNT][3] = { { x, 0.0f, z }, { x + 1.0f, 0.0f, z }, { x, 1.0f, z } };
        memcpy(vertices + execution * VERTEX_COUNT * 3, triangle, sizeof(triangle));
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

    // The primary must have finished before the host writes the seed of the next frame
    result = init.disp.waitForFences(1, &sync_.in_flight_fences[current_frame_], VK_TRUE, UINT64_MAX);
    VERIFY_VK_RESULT("failed to wait for the submission", result);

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
    destroy_acceleration_structure(&tlas_);
    destroy_acceleration_structure(&blas_copy_);
    destroy_acceleration_structure(&blas_);

    destroy_buffer(&tlas_scratch_.buffer);
    destroy_buffer(&blas_scratch_.buffer);
    destroy_buffer(&instance_buffer_);
    destroy_buffer(&vertex_buffer_);
    destroy_buffer(&seed_);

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
    initialize_vertex_buffer();
}

GFXRECON_END_NAMESPACE(secondary_as_rebuild_twice)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)
