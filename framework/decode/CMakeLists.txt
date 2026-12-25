###############################################################################
# Copyright (c) 2018-2026 LunarG, Inc.
# Copyright (c) 2019-2026 Advanced Micro Devices, Inc.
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

add_library(gfxrecon_decode STATIC "")

target_sources(gfxrecon_decode
               PRIVATE
                    ${CMAKE_CURRENT_LIST_DIR}/annotation_handler.h
                    ${CMAKE_CURRENT_LIST_DIR}/api_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/api_payload.h
                    ${CMAKE_CURRENT_LIST_DIR}/async_processor.h
                    ${CMAKE_CURRENT_LIST_DIR}/async_processor.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/block_allocator.h
                    ${CMAKE_CURRENT_LIST_DIR}/block_allocator.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/block_batch.h
                    ${CMAKE_CURRENT_LIST_DIR}/block_batch.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/block_buffer.h
                    ${CMAKE_CURRENT_LIST_DIR}/block_buffer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/block_parser.h
                    ${CMAKE_CURRENT_LIST_DIR}/block_parser.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/common_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/common_handle_mapping_util.h
                    ${CMAKE_CURRENT_LIST_DIR}/common_object_info_table.h
                    ${CMAKE_CURRENT_LIST_DIR}/common_struct_handle_mappers.h
                    ${CMAKE_CURRENT_LIST_DIR}/common_object_info_table.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/copy_shaders.h
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/custom_openxr_struct_decoders.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/custom_openxr_struct_decoders.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/custom_openxr_struct_decoders_forward.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/custom_openxr_struct_handle_mappers.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/custom_openxr_struct_handle_mappers.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/custom_openxr_struct_to_json.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/custom_openxr_struct_to_json.cpp>
                    ${CMAKE_CURRENT_LIST_DIR}/custom_vulkan_struct_decoders.h
                    ${CMAKE_CURRENT_LIST_DIR}/custom_vulkan_struct_decoders.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/custom_vulkan_struct_decoders_forward.h
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/custom_dx12_struct_decoders.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/custom_dx12_struct_decoders_forward.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/custom_dx12_struct_decoders.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/custom_dx12_struct_object_mappers.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/custom_dx12_struct_object_mappers.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/custom_dx12_replay_commands.h>
                    ${CMAKE_CURRENT_LIST_DIR}/custom_vulkan_struct_handle_mappers.h
                    ${CMAKE_CURRENT_LIST_DIR}/custom_vulkan_struct_handle_mappers.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/custom_vulkan_struct_to_json.h
                    ${CMAKE_CURRENT_LIST_DIR}/custom_vulkan_struct_to_json.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/descriptor_update_template_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/descriptor_update_template_decoder.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/decode_allocator.h
                    ${CMAKE_CURRENT_LIST_DIR}/decode_allocator.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/decode_api_detection.h
                    ${CMAKE_CURRENT_LIST_DIR}/decode_api_detection.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/frame_loop_lifetime_tracker.h
                    ${CMAKE_CURRENT_LIST_DIR}/frame_loop_lifetime_tracker.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/info_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/info_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/info_decoder.cpp
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx_replay_options.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_optimize_options.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_object_info.h>
                    ${CMAKE_CURRENT_LIST_DIR}/block_processor.h
                    ${CMAKE_CURRENT_LIST_DIR}/block_processor.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/file_processor.h
                    ${CMAKE_CURRENT_LIST_DIR}/file_processor.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/file_processor_types.h
                    ${CMAKE_CURRENT_LIST_DIR}/file_processor_visitors.h
                    ${CMAKE_CURRENT_LIST_DIR}/frame_boundary_tracker.h
                    ${CMAKE_CURRENT_LIST_DIR}/frame_boundary_tracker.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/preload_file_processor.h
                    ${CMAKE_CURRENT_LIST_DIR}/preload_file_processor.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/file_transformer.h
                    ${CMAKE_CURRENT_LIST_DIR}/file_transformer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/handle_pointer_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/json_writer.h
                    ${CMAKE_CURRENT_LIST_DIR}/json_writer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/decode_json_util.h
                    ${CMAKE_CURRENT_LIST_DIR}/decode_json_util.cpp
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_consumer_base.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_decoder_base.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_decoder_base.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_detection_consumer.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_enum_util.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_feature_util.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_feature_util.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_handle_mapping_util.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_handle_mapping_util.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_json_consumer_base.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_json_consumer_base.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_next_node.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_next_typed_node.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_object_info.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_object_info_table_base.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_replay_common_state.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_replay_session_state.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_replay_session_state.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_replay_swapchain_state.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_replay_swapchain_state.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_replay_consumer_base.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_replay_consumer_base.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_replay_options.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_resource_tracking_consumer.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_resource_tracking_consumer.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_stats_consumer.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_tracked_object_info.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_tracked_object_info_table.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_tracked_object_info.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${CMAKE_CURRENT_LIST_DIR}/openxr_tracked_object_info_table.cpp>
                    ${CMAKE_CURRENT_LIST_DIR}/parsed_block.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/parsed_block.h
                    ${CMAKE_CURRENT_LIST_DIR}/pointer_decoder_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/pointer_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/portability.h
                    ${CMAKE_CURRENT_LIST_DIR}/portability.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/referenced_resource_table.h
                    ${CMAKE_CURRENT_LIST_DIR}/referenced_resource_table.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/referenced_object_table.h
                    ${CMAKE_CURRENT_LIST_DIR}/referenced_object_table.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/replay_options.h
                    ${CMAKE_CURRENT_LIST_DIR}/resource_util.h
                    ${CMAKE_CURRENT_LIST_DIR}/resource_util.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/screenshot_controller.h
                    ${CMAKE_CURRENT_LIST_DIR}/screenshot_controller.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_screenshot_handler.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_screenshot_handler.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/screenshot_handler_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/screenshot_handler_base.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_screenshot_json.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_screenshot_json.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/screenshot_result.h
                    ${CMAKE_CURRENT_LIST_DIR}/string_array_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/string_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/struct_pointer_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/swapchain_image_tracker.h
                    ${CMAKE_CURRENT_LIST_DIR}/value_decoder.h
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_consumer_base.h>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_consumer_base.cpp>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_loader_generator.h>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_loader_generator.cpp>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_structs.h>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_structs.cpp>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_utilities.h>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_utilities.cpp>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_util_datapack.h>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/vulkan_cpp_util_datapack.cpp>
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_consumer_stage_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_pnext_node.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_pnext_typed_node.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_stats_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/stat_decoder_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/stat_decoder_base.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/stat_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/stat_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_detection_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/decoder_util.h
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_acceleration_structure_builder.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_acceleration_structure_builder.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_stats_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_detection_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_decoder_base.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_decoder_base.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_consumer_base.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_replay_consumer_base.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_replay_consumer_base.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_resource_value_tracker.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_resource_value_tracker.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_experimental_resource_value_tracker.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_experimental_resource_value_tracker.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_rv_translator.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_rv_translator.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_cpu_rv_translator.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_cpu_rv_translator.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_gpu_rv_translator.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_gpu_rv_translator.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_json_consumer_base.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_json_consumer_base.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_object_mapping_util.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_object_mapping_util.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_enum_util.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_object_scanning_consumer_base.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_object_scanning_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_object_scanning_consumer.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_referenced_resource_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_referenced_resource_consumer.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_descriptor_map.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_descriptor_map.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_tracking_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_tracking_consumer.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_tracked_object_info_table.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_pre_process_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_dump_resources.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${CMAKE_CURRENT_LIST_DIR}/dx12_dump_resources.cpp>
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_decoder_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_decoder_base.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_default_allocator.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_default_allocator.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_address_replacer.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_address_replacer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_address_replacer_shaders.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_device_address_tracker.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_device_address_tracker.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_descriptor_utils.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_descriptor_utils.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_captured_swapchain.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_captured_swapchain.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_frame_warm_up.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_frame_warm_up.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_json_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_json_consumer_base.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_frame_loop_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_frame_loop_consumer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/marker_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/marker_json_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/metadata_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/metadata_json_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_enum_util.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_handle_mapping_util.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_object_cleanup_util.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_object_cleanup_util.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_object_info.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_object_info_table.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_object_info_table_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_realign_allocator.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_realign_allocator.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_rebind_allocator.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_rebind_allocator.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_referenced_resource_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_referenced_resource_consumer_base.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_referenced_block_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_referenced_block_consumer_base.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_remap_allocator.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_remap_allocator.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_command_buffer_util.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_command_buffer_util.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_aliasing_group_layout.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_aliasing_group_layout.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_resource_aliasing_groups.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_resource_aliasing_groups.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_consumer_base.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_device_context.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_options.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_request.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_pre_process_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_common.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_common.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_as.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_as.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_windows.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_windows.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_draw_calls.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_draw_calls.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_compute_ray_tracing.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_compute_ray_tracing.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_delegate.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_delegate.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_delegate_dumped_resources.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_transfer.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_transfer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_snapshot.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_snapshot.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_json.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_replay_dump_resources_json.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_resource_allocator.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_resource_allocator.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_resource_initializer.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_resource_initializer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_resource_tracking_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_resource_tracking_consumer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_submit_info_helper.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_submit_info_helper.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_submit_job.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_submit_job.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_swapchain.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_swapchain.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_swapchain_format.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_state_recording_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_temporary_objects.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_temporary_objects.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_tracked_object_info.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_tracked_object_info_table.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_tracked_object_info.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_tracked_object_info_table.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_virtual_swapchain.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_virtual_swapchain.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_offscreen_swapchain.h
                    ${CMAKE_CURRENT_LIST_DIR}/vulkan_offscreen_swapchain.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/window.h
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_consumer.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_decoder.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_decoder.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_enum_to_json.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_enum_to_json.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_json_consumer.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_json_consumer.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_object_info_table.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_replay_consumer.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_replay_consumer.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_struct_decoders.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_struct_decoders.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_struct_decoders_forward.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_struct_handle_mappers.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_struct_handle_mappers.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_struct_next_decoder.cpp>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_struct_to_json.h>
                    $<$<BOOL:${OPENXR_SUPPORT_ENABLED}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_openxr_struct_to_json.cpp>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_cpp_consumer.h>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_cpp_consumer.cpp>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_cpp_structs.h>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_cpp_structs.cpp>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_cpp_consumer_extension.h>
                    $<$<BOOL:${GFXRECON_TOCPP_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_cpp_consumer_extension.cpp>
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_consumer.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_consumer_stage.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_decoder_args.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_decoder.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_decoder.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_enum_to_json.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_enum_to_json.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_json_consumer.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_json_consumer.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_pnext_struct_decoder.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_referenced_resource_consumer.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_referenced_resource_consumer.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_referenced_block_consumer.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_referenced_block_consumer.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_replay_consumer.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_replay_consumer.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_replay_frame_loop_consumer_base.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_replay_frame_loop_consumer_base.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_replay_dump_resources.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_replay_dump_resources.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_struct_decoders_forward.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_struct_decoders.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_struct_decoders.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_handle_mapping_util.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_struct_handle_mappers.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_struct_handle_mappers.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_struct_to_json.h
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_struct_to_json.cpp
                    ${GFXRECON_SOURCE_DIR}/framework/generated/generated_vulkan_object_info_table_base2.h
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_decoder.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_decoder.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_struct_decoders_forward.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_struct_decoders.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_struct_decoders.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_replay_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_replay_consumer.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_json_consumer.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_json_consumer.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_enum_to_string.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_enum_to_string.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_struct_object_mappers.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_struct_object_mappers.cpp>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_call_id_to_string.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_enum_to_json.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_struct_decoders_to_json.h>
                    $<$<BOOL:${D3D12_SUPPORT}>:${GFXRECON_SOURCE_DIR}/framework/generated/generated_dx12_struct_decoders_to_json.cpp>
)

if (${GFXRECON_AGS_SUPPORT_FINAL})
target_sources(gfxrecon_decode
               PRIVATE
                    ${CMAKE_CURRENT_LIST_DIR}/custom_ags_decoder.h
                    ${CMAKE_CURRENT_LIST_DIR}/custom_ags_decoder.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/custom_ags_struct_decoders.h
                    ${CMAKE_CURRENT_LIST_DIR}/custom_ags_struct_decoders.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/custom_ags_consumer_base.h
                    ${CMAKE_CURRENT_LIST_DIR}/custom_ags_replay_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/custom_ags_replay_consumer.cpp
                    ${CMAKE_CURRENT_LIST_DIR}/ags_detection_consumer.h
                    ${CMAKE_CURRENT_LIST_DIR}/ags_gpu_cmd_wrapper.h
                    ${CMAKE_CURRENT_LIST_DIR}/ags_gpu_cmd_wrapper.cpp
               )
endif()

if (MSVC)
    # gfxrecon_decode exceeds the default number of sections during compilation, use this flag to increase the limit
    target_compile_options(gfxrecon_decode PRIVATE /bigobj)
endif()

# Compile the GPU RV translator's compute shaders into embedded DXIL at build time with the DXC SDK's dxc.exe. Without
# dxc.exe the shaders are not built and Dx12GpuResourceValueTranslator::IsAvailable returns false.
if (D3D12_SUPPORT AND DXC_EXE_PATH)
    set(GPU_RV_SHADER_DIR ${CMAKE_CURRENT_BINARY_DIR}/gpu_rv_shaders)
    file(MAKE_DIRECTORY ${GPU_RV_SHADER_DIR})
    set(GPU_RV_HLSL ${CMAKE_CURRENT_LIST_DIR}/dx12_gpu_rv_translator.hlsl)
    set(GPU_RV_TLAS_HEADER ${GPU_RV_SHADER_DIR}/dx12_gpu_rv_tlas_cs.h)
    set(GPU_RV_RECORDS_HEADER ${GPU_RV_SHADER_DIR}/dx12_gpu_rv_records_cs.h)
    set(GPU_RV_INDIRECT_HEADER ${GPU_RV_SHADER_DIR}/dx12_gpu_rv_indirect_cs.h)
    set(GPU_RV_POINTERS_HEADER ${GPU_RV_SHADER_DIR}/dx12_gpu_rv_pointers_cs.h)
    add_custom_command(OUTPUT ${GPU_RV_TLAS_HEADER}
                       COMMAND ${DXC_EXE_PATH} -nologo -T cs_6_0 -E main_tlas -O3 -Fh ${GPU_RV_TLAS_HEADER}
                               -Vn g_dx12_gpu_rv_tlas_cs ${GPU_RV_HLSL}
                       DEPENDS ${GPU_RV_HLSL}
                       COMMENT "Compiling the GPU RV translator TLAS shader"
                       VERBATIM)
    add_custom_command(OUTPUT ${GPU_RV_RECORDS_HEADER}
                       COMMAND ${DXC_EXE_PATH} -nologo -T cs_6_0 -E main_records -O3 -Fh ${GPU_RV_RECORDS_HEADER}
                               -Vn g_dx12_gpu_rv_records_cs ${GPU_RV_HLSL}
                       DEPENDS ${GPU_RV_HLSL}
                       COMMENT "Compiling the GPU RV translator shader record shader"
                       VERBATIM)
    add_custom_command(OUTPUT ${GPU_RV_INDIRECT_HEADER}
                       COMMAND ${DXC_EXE_PATH} -nologo -T cs_6_0 -E main_indirect -O3 -Fh ${GPU_RV_INDIRECT_HEADER}
                               -Vn g_dx12_gpu_rv_indirect_cs ${GPU_RV_HLSL}
                       DEPENDS ${GPU_RV_HLSL}
                       COMMENT "Compiling the GPU RV translator indirect argument shader"
                       VERBATIM)
    add_custom_command(OUTPUT ${GPU_RV_POINTERS_HEADER}
                       COMMAND ${DXC_EXE_PATH} -nologo -T cs_6_0 -E main_pointers -O3 -Fh ${GPU_RV_POINTERS_HEADER}
                               -Vn g_dx12_gpu_rv_pointers_cs ${GPU_RV_HLSL}
                       DEPENDS ${GPU_RV_HLSL}
                       COMMENT "Compiling the GPU RV translator instance desc pointer shader"
                       VERBATIM)
    target_sources(gfxrecon_decode PRIVATE ${GPU_RV_TLAS_HEADER} ${GPU_RV_RECORDS_HEADER}
                                            ${GPU_RV_INDIRECT_HEADER} ${GPU_RV_POINTERS_HEADER})
    target_include_directories(gfxrecon_decode PRIVATE ${GPU_RV_SHADER_DIR})
    target_compile_definitions(gfxrecon_decode PRIVATE GFXRECON_GPU_RV_TRANSLATION)
    message(STATUS "GPU RV translator shaders: ${DXC_EXE_PATH}")
elseif (D3D12_SUPPORT)
    message(STATUS "GPU RV translator shaders: dxc.exe not found, shaders not built")
endif()

if (TARGET ZLIB::ZLIB)
    target_compile_definitions(gfxrecon_decode
                               PUBLIC
                                   GFXRECON_ENABLE_PNG_SCREENSHOT)
endif()

if (WIN32)
    if (CMAKE_SIZEOF_VOID_P EQUAL 8)
        target_include_directories(gfxrecon_decode
                               PUBLIC
                                   ${CMAKE_BINARY_DIR}
                                   ${GFXRECON_SOURCE_DIR}/framework
                                   ${GFXRECON_SOURCE_DIR}/external
                                   ${GFXRECON_SOURCE_DIR}/external/precompiled/win64/include/
                                   $<$<BOOL:${D3D12_SUPPORT}>:${D3D12_INCLUDE_DIRECTORIES}>)
    else()
        target_include_directories(gfxrecon_decode
                               PUBLIC
                                   ${CMAKE_BINARY_DIR}
                                   ${GFXRECON_SOURCE_DIR}/framework
                                   ${GFXRECON_SOURCE_DIR}/external
                                   ${GFXRECON_SOURCE_DIR}/external/precompiled/win32/include/
                                   $<$<BOOL:${D3D12_SUPPORT}>:${D3D12_INCLUDE_DIRECTORIES}>)
    endif()
elseif(APPLE)
    target_include_directories(gfxrecon_decode
                           PRIVATE
                               ${CMAKE_BINARY_DIR}
                           PUBLIC
                               ${CMAKE_BINARY_DIR}
                               ${GFXRECON_SOURCE_DIR}/framework
                               ${GFXRECON_SOURCE_DIR}/external
                               $<$<BOOL:${D3D12_SUPPORT}>:${D3D12_INCLUDE_DIRECTORIES}>)
elseif(ANDROID)
    target_include_directories(gfxrecon_decode
                           PUBLIC
                               ${CMAKE_BINARY_DIR}
                               ${GFXRECON_SOURCE_DIR}/framework
                               ${GFXRECON_SOURCE_DIR}/external)
else()
    target_include_directories(gfxrecon_decode
                           PRIVATE
                               ${CMAKE_BINARY_DIR}
                           PUBLIC
                               ${CMAKE_BINARY_DIR}
                               ${GFXRECON_SOURCE_DIR}/framework
                               ${GFXRECON_SOURCE_DIR}/external
                               $<$<BOOL:${D3D12_SUPPORT}>:${D3D12_INCLUDE_DIRECTORIES}>)
endif()

target_link_libraries(gfxrecon_decode
                        gfxrecon_graphics
                        gfxrecon_format
                        gfxrecon_util
                        project_version
                        $<$<BOOL:${ANDROID}>:gfxrecon_replay_event_plugin_loader>
                        vulkan_registry
                        vulkan_memory_allocator
                        $<$<AND:$<BOOL:${OPENXR_SUPPORT_ENABLED}>,$<NOT:$<BOOL:${ANDROID}>>>:OpenXR>
                        platform_specific
                        nlohmann_json::nlohmann_json
                        $<$<AND:$<BOOL:${OPENXR_SUPPORT_ENABLED}>,$<NOT:$<BOOL:${ANDROID}>>>:OpenXR::openxr_loader>
                        $<$<BOOL:${D3D12_SUPPORT}>:dxguid.lib>)

common_build_directives(gfxrecon_decode)

if (${RUN_TESTS})
    add_executable(gfxrecon_decode_test "")
    target_sources(gfxrecon_decode_test PRIVATE
            ${CMAKE_CURRENT_LIST_DIR}/test/main.cpp
            ${CMAKE_CURRENT_LIST_DIR}/test/test_file_transformer.cpp
            ${CMAKE_CURRENT_LIST_DIR}/test/test_vulkan_command_buffer_util.cpp
            ${CMAKE_CURRENT_LIST_DIR}/test/test_vulkan_consumer_stage.cpp
            ${CMAKE_CURRENT_LIST_DIR}/test/test_vulkan_consumer_stage_corpus.cpp
            ${CMAKE_CURRENT_LIST_DIR}/test/test_vulkan_rebind_allocator.cpp
            ${CMAKE_CURRENT_LIST_DIR}/../../tools/platform_debug_helper.cpp)
    target_link_libraries(gfxrecon_decode_test PRIVATE gfxrecon_decode)
    target_compile_definitions(gfxrecon_decode_test PRIVATE
            GFXRECON_KNOWN_GOOD_DIR="${GFXRECON_SOURCE_DIR}/test/known_good")
    if (MSVC)
        # The test source exceeds the default number of sections during compilation, use this flag to increase the limit
        target_compile_options(gfxrecon_decode_test PRIVATE /bigobj)

        # Force inclusion of "gfxrecon_disable_popup_result" variable in linking.
        # On 32-bit windows, MSVC prefixes symbols with "_" but on 64-bit windows it doesn't.
        if(CMAKE_SIZEOF_VOID_P EQUAL 4)
            target_link_options(gfxrecon_decode_test PUBLIC "LINKER:/Include:_gfxrecon_disable_popup_result")
        else()
            target_link_options(gfxrecon_decode_test PUBLIC "LINKER:/Include:gfxrecon_disable_popup_result")
        endif()
    endif()
    common_build_directives(gfxrecon_decode_test)
    common_test_directives(gfxrecon_decode_test)
endif()
