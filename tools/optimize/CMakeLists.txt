###############################################################################
# Copyright (c) 2026 LunarG, Inc.
# Copyright (c) 2022-2023 Advanced Micro Devices, Inc.
# All rights reserved
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to
# deal in the Software without restriction, including without limitation the
# rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
# sell copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
# FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
# IN THE SOFTWARE.
#
# Author: LunarG Team
# Author: AMD Developer Tools Team
# Description: CMake script for framework util target
###############################################################################

add_executable(gfxrecon-optimize "")

target_sources(gfxrecon-optimize
               PRIVATE
                   ${CMAKE_CURRENT_LIST_DIR}/main.cpp
                   ${CMAKE_CURRENT_LIST_DIR}/optimize_feature.h
                   ${CMAKE_CURRENT_LIST_DIR}/optimize_vulkan_feature.h
                   ${CMAKE_CURRENT_LIST_DIR}/optimize_vulkan_feature.cpp
                   ${CMAKE_CURRENT_LIST_DIR}/file_optimizer.h
                   ${CMAKE_CURRENT_LIST_DIR}/file_optimizer.cpp
                   ${CMAKE_CURRENT_LIST_DIR}/call_modifier_base.h
                   ${CMAKE_CURRENT_LIST_DIR}/vulkan_modifier_base.h
                   ${CMAKE_CURRENT_LIST_DIR}/vulkan_file_optimizer.h
                   ${CMAKE_CURRENT_LIST_DIR}/vulkan_file_optimizer.cpp
                   ${CMAKE_CURRENT_LIST_DIR}/vulkan_aliasing_groups.h
                   ${CMAKE_CURRENT_LIST_DIR}/vulkan_aliasing_groups.cpp
                   $<$<BOOL:${GFXRECON_ENABLE_VULKAN}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_aliasing_group_modifier.h>
                   $<$<BOOL:${GFXRECON_ENABLE_VULKAN}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_aliasing_group_modifier.cpp>
                   $<$<BOOL:${GFXRECON_ENABLE_VULKAN}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_unused_descriptor_set_modifier.h>
                   $<$<BOOL:${GFXRECON_ENABLE_VULKAN}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_unused_descriptor_set_modifier.cpp>
                   $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/optimize_dx12_feature.h>
                   $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/optimize_dx12_feature.cpp>
                   $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_file_optimizer.h>
                   $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_file_optimizer.cpp>
                   $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_optimize_util.h>
                   $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_optimize_util.cpp>
                   $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_resource_value_tracking_consumer.h>
                   $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_resource_value_tracking_consumer.cpp>
                   ${CMAKE_CURRENT_LIST_DIR}/../platform_debug_helper.cpp
                   $<$<BOOL:WIN32>:${PROJECT_SOURCE_DIR}/version.rc>
                   $<$<BOOL:WIN32>:${GFXRECON_WIN_MANIFEST}>
              )

if (MSVC)
    # Force inclusion of "gfxrecon_disable_popup_result" variable in linking.
    # On 32-bit windows, MSVC prefixes symbols with "_" but on 64-bit windows it doesn't.
    if(CMAKE_SIZEOF_VOID_P EQUAL 4)
      target_link_options(gfxrecon-optimize PUBLIC "LINKER:/Include:_gfxrecon_disable_popup_result")
    else()
      target_link_options(gfxrecon-optimize PUBLIC "LINKER:/Include:gfxrecon_disable_popup_result")
    endif()
endif()

target_include_directories(gfxrecon-optimize PUBLIC ${CMAKE_BINARY_DIR} ${CMAKE_CURRENT_LIST_DIR}/..)

target_link_libraries(gfxrecon-optimize
                          gfxrecon_application
                          gfxrecon_decode
                          gfxrecon_encode
                          gfxrecon_graphics
                          gfxrecon_format
                          platform_specific
                          project_version
                          $<$<BOOL:${D3D12_SUPPORT}>:d3d12.lib>
                          $<$<BOOL:${D3D12_SUPPORT}>:dxgi.lib>
                          $<$<BOOL:${DXC_FOUND}>:${DXC_LIBRARY_PATH}>)

common_build_directives(gfxrecon-optimize)

if (${RUN_TESTS})
    add_executable(gfxrecon_optimize_test "")
    target_sources(gfxrecon_optimize_test PRIVATE
            ${CMAKE_CURRENT_LIST_DIR}/test/main.cpp
            ${CMAKE_CURRENT_LIST_DIR}/test/test_vulkan_file_optimizer.cpp
            ${CMAKE_CURRENT_LIST_DIR}/file_optimizer.cpp
            ${CMAKE_CURRENT_LIST_DIR}/vulkan_aliasing_groups.cpp
            ${CMAKE_CURRENT_LIST_DIR}/vulkan_file_optimizer.cpp
            ${CMAKE_CURRENT_LIST_DIR}/../platform_debug_helper.cpp)
    target_include_directories(gfxrecon_optimize_test PRIVATE ${CMAKE_CURRENT_LIST_DIR})
    target_link_libraries(gfxrecon_optimize_test
                          PRIVATE
                              gfxrecon_decode
                              gfxrecon_encode
                              gfxrecon_format
                              gfxrecon_util
                              platform_specific)
    if (MSVC)
        # Force inclusion of "gfxrecon_disable_popup_result" variable in linking.
        # On 32-bit windows, MSVC prefixes symbols with "_" but on 64-bit windows it doesn't.
        if(CMAKE_SIZEOF_VOID_P EQUAL 4)
            target_link_options(gfxrecon_optimize_test PUBLIC "LINKER:/Include:_gfxrecon_disable_popup_result")
        else()
            target_link_options(gfxrecon_optimize_test PUBLIC "LINKER:/Include:gfxrecon_disable_popup_result")
        endif()
    endif()
    common_build_directives(gfxrecon_optimize_test)
    common_test_directives(gfxrecon_optimize_test)
endif()

include(${PROJECT_SOURCE_DIR}/cmake/AgilitySDK.cmake)
include(${PROJECT_SOURCE_DIR}/cmake/InstallDXC.cmake)

install(TARGETS gfxrecon-optimize RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
