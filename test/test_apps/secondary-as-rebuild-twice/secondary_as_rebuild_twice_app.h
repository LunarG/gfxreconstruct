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

#ifndef GFXRECON_TESTAPP_SECONDARY_AS_REBUILD_TWICE_H
#define GFXRECON_TESTAPP_SECONDARY_AS_REBUILD_TWICE_H

#include <test_app_base.h>

#include <application/application.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(secondary_as_rebuild_twice)

const size_t MAX_FRAMES_IN_FLIGHT = 2;

/**
 * A secondary command buffer that builds a bottom level acceleration structure is executed twice by the same
 * primary, through two vkCmdExecuteCommands, with different vertices in the vertex buffer each time. So the same
 * acceleration structure is rebuilt again and again, twice per frame, always from different geometry:
 *
 *   secondary:  vkCmdBuildAccelerationStructuresKHR   vertex buffer -> BLAS
 *
 *   primary:    vkCmdCopyBuffer                       seed[first half]  -> vertex buffer
 *               vkCmdExecuteCommands(secondary)
 *               vkCmdCopyAccelerationStructureKHR     BLAS -> BLAS copy   (clone)
 *               vkCmdCopyBuffer                       seed[second half] -> vertex buffer
 *               vkCmdExecuteCommands(secondary)
 *               vkCmdBuildAccelerationStructuresKHR   one instance of the BLAS -> TLAS
 *
 * Both command buffers are recorded every frame. The host writes the seed buffer before every submission: the single
 * triangle of the geometry is (f, 0, e), (f + 1, 0, e), (f, 1, e), where f is the number of the frame and e the
 * number of the execution, both counted from one. Nothing traces rays against the acceleration structures and the
 * host has no way to read them, so unlike the other "twice" apps this one does not check its own results.
 *
 * This is the --dump-resources scenario where the destination of a dumped build already holds a previous build: what
 * is dumped before the command must be the acceleration structure with the input buffers of that previous build,
 * and what is dumped after it the same acceleration structure with the input buffers of the new one.
 */
class App : public test::TestAppBase
{
    struct Buffer
    {
        VkBuffer       buffer = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
        void*          mapped = nullptr; // Only for the host visible buffers, mapped until cleanup
    };

    struct AccelerationStructure
    {
        VkAccelerationStructureKHR handle = VK_NULL_HANDLE;
        Buffer                     storage;
    };

    // What a build writes its temporary data to. The address is aligned as the implementation requires.
    struct Scratch
    {
        Buffer          buffer;
        VkDeviceAddress address = 0;
    };

    VkQueue graphics_queue_;
    VkQueue present_queue_;

    VkCommandPool command_pools_[MAX_FRAMES_IN_FLIGHT];

    size_t current_frame_ = 0;

    test::Sync sync_;

    // Written by the host before every submission: the vertices of the triangle for each execution
    Buffer seed_;

    // The geometry the secondary builds the bottom level acceleration structure from
    Buffer          vertex_buffer_;
    VkDeviceAddress vertex_buffer_address_ = 0;

    AccelerationStructure blas_;
    AccelerationStructure blas_copy_;
    Scratch               blas_scratch_;

    // A single instance of the bottom level acceleration structure, written once
    Buffer          instance_buffer_;
    VkDeviceAddress instance_buffer_address_ = 0;

    AccelerationStructure tlas_;
    Scratch               tlas_scratch_;

    void            create_buffer(VkDeviceSize size, VkBufferUsageFlags usage, bool host_visible, Buffer* buffer);
    void            destroy_buffer(Buffer* buffer);
    VkDeviceAddress get_buffer_address(VkBuffer buffer);
    void            fill_blas_geometry(VkAccelerationStructureGeometryKHR* geometry);
    void            fill_tlas_geometry(VkAccelerationStructureGeometryKHR* geometry);
    void            create_acceleration_structure(VkAccelerationStructureTypeKHR            type,
                                                  const VkAccelerationStructureGeometryKHR& geometry,
                                                  AccelerationStructure*                    acceleration_structure,
                                                  VkDeviceSize*                             scratch_size);
    void            destroy_acceleration_structure(AccelerationStructure* acceleration_structure);
    void            create_scratch(VkDeviceSize size, Scratch* scratch);
    void            create_resources();
    void            initialize_vertex_buffer();
    void            barrier(VkCommandBuffer command_buffer);
    void            record_secondary(VkCommandBuffer secondary);
    void            record_primary(VkCommandBuffer primary, VkCommandBuffer secondary, uint32_t image_index);
    void            write_seed(const int frame_num);
    void            cleanup() override;
    bool            frame(const int frame_num) override;
    void            setup() override;
    void configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig* test_config) override;
    void configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector,
                                            vkmock::TestConfig*) override;
};

GFXRECON_END_NAMESPACE(secondary_as_rebuild_twice)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_SECONDARY_AS_REBUILD_TWICE_H
