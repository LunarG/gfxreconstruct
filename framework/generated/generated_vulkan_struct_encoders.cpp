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

#include "generated/generated_vulkan_struct_encoders.h"

#include "encode/custom_vulkan_struct_encoders.h"
#include "encode/parameter_encoder.h"
#include "encode/struct_pointer_encoder.h"
#include "util/defines.h"

#include "vulkan/vulkan.h"
#include "vk_video/vulkan_video_codec_h264std.h"
#include "vk_video/vulkan_video_codec_h264std_decode.h"
#include "vk_video/vulkan_video_codec_h264std_encode.h"
#include "vk_video/vulkan_video_codec_h265std.h"
#include "vk_video/vulkan_video_codec_h265std_decode.h"
#include "vk_video/vulkan_video_codec_h265std_encode.h"
#include "vk_video/vulkan_video_codecs_common.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(encode)

void EncodeStruct(ParameterEncoder* encoder, const StdVideoH264SpsVuiFlags& value)
{
    encoder->EncodeUInt32Value(value.aspect_ratio_info_present_flag);
    encoder->EncodeUInt32Value(value.overscan_info_present_flag);
    encoder->EncodeUInt32Value(value.overscan_appropriate_flag);
    encoder->EncodeUInt32Value(value.video_signal_type_present_flag);
    encoder->EncodeUInt32Value(value.video_full_range_flag);
    encoder->EncodeUInt32Value(value.color_description_present_flag);
    encoder->EncodeUInt32Value(value.chroma_loc_info_present_flag);
    encoder->EncodeUInt32Value(value.timing_info_present_flag);
    encoder->EncodeUInt32Value(value.fixed_frame_rate_flag);
    encoder->EncodeUInt32Value(value.bitstream_restriction_flag);
    encoder->EncodeUInt32Value(value.nal_hrd_parameters_present_flag);
    encoder->EncodeUInt32Value(value.vcl_hrd_parameters_present_flag);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoH264HrdParameters& value)
{
    encoder->EncodeUInt8Value(value.cpb_cnt_minus1);
    encoder->EncodeUInt8Value(value.bit_rate_scale);
    encoder->EncodeUInt8Value(value.cpb_size_scale);
    encoder->EncodeUInt8Value(value.reserved1);
    encoder->EncodeUInt32Array(value.bit_rate_value_minus1, STD_VIDEO_H264_CPB_CNT_LIST_SIZE);
    encoder->EncodeUInt32Array(value.cpb_size_value_minus1, STD_VIDEO_H264_CPB_CNT_LIST_SIZE);
    encoder->EncodeUInt8Array(value.cbr_flag, STD_VIDEO_H264_CPB_CNT_LIST_SIZE);
    encoder->EncodeUInt32Value(value.initial_cpb_removal_delay_length_minus1);
    encoder->EncodeUInt32Value(value.cpb_removal_delay_length_minus1);
    encoder->EncodeUInt32Value(value.dpb_output_delay_length_minus1);
    encoder->EncodeUInt32Value(value.time_offset_length);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoH264SequenceParameterSetVui& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeEnumValue(value.aspect_ratio_idc);
    encoder->EncodeUInt16Value(value.sar_width);
    encoder->EncodeUInt16Value(value.sar_height);
    encoder->EncodeUInt8Value(value.video_format);
    encoder->EncodeUInt8Value(value.colour_primaries);
    encoder->EncodeUInt8Value(value.transfer_characteristics);
    encoder->EncodeUInt8Value(value.matrix_coefficients);
    encoder->EncodeUInt32Value(value.num_units_in_tick);
    encoder->EncodeUInt32Value(value.time_scale);
    encoder->EncodeUInt8Value(value.max_num_reorder_frames);
    encoder->EncodeUInt8Value(value.max_dec_frame_buffering);
    encoder->EncodeUInt8Value(value.chroma_sample_loc_type_top_field);
    encoder->EncodeUInt8Value(value.chroma_sample_loc_type_bottom_field);
    encoder->EncodeUInt32Value(value.reserved1);
    EncodeStructPtr(encoder, value.pHrdParameters);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoH264SpsFlags& value)
{
    encoder->EncodeUInt32Value(value.constraint_set0_flag);
    encoder->EncodeUInt32Value(value.constraint_set1_flag);
    encoder->EncodeUInt32Value(value.constraint_set2_flag);
    encoder->EncodeUInt32Value(value.constraint_set3_flag);
    encoder->EncodeUInt32Value(value.constraint_set4_flag);
    encoder->EncodeUInt32Value(value.constraint_set5_flag);
    encoder->EncodeUInt32Value(value.direct_8x8_inference_flag);
    encoder->EncodeUInt32Value(value.mb_adaptive_frame_field_flag);
    encoder->EncodeUInt32Value(value.frame_mbs_only_flag);
    encoder->EncodeUInt32Value(value.delta_pic_order_always_zero_flag);
    encoder->EncodeUInt32Value(value.separate_colour_plane_flag);
    encoder->EncodeUInt32Value(value.gaps_in_frame_num_value_allowed_flag);
    encoder->EncodeUInt32Value(value.qpprime_y_zero_transform_bypass_flag);
    encoder->EncodeUInt32Value(value.frame_cropping_flag);
    encoder->EncodeUInt32Value(value.seq_scaling_matrix_present_flag);
    encoder->EncodeUInt32Value(value.vui_parameters_present_flag);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoH264ScalingLists& value)
{
    encoder->EncodeUInt16Value(value.scaling_list_present_mask);
    encoder->EncodeUInt16Value(value.use_default_scaling_matrix_mask);
    encoder->EncodeUInt82DMatrix(value.ScalingList4x4, STD_VIDEO_H264_SCALING_LIST_4X4_NUM_LISTS, STD_VIDEO_H264_SCALING_LIST_4X4_NUM_ELEMENTS);
    encoder->EncodeUInt82DMatrix(value.ScalingList8x8, STD_VIDEO_H264_SCALING_LIST_8X8_NUM_LISTS, STD_VIDEO_H264_SCALING_LIST_8X8_NUM_ELEMENTS);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoH264SequenceParameterSet& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeEnumValue(value.profile_idc);
    encoder->EncodeEnumValue(value.level_idc);
    encoder->EncodeEnumValue(value.chroma_format_idc);
    encoder->EncodeUInt8Value(value.seq_parameter_set_id);
    encoder->EncodeUInt8Value(value.bit_depth_luma_minus8);
    encoder->EncodeUInt8Value(value.bit_depth_chroma_minus8);
    encoder->EncodeUInt8Value(value.log2_max_frame_num_minus4);
    encoder->EncodeEnumValue(value.pic_order_cnt_type);
    encoder->EncodeInt32Value(value.offset_for_non_ref_pic);
    encoder->EncodeInt32Value(value.offset_for_top_to_bottom_field);
    encoder->EncodeUInt8Value(value.log2_max_pic_order_cnt_lsb_minus4);
    encoder->EncodeUInt8Value(value.num_ref_frames_in_pic_order_cnt_cycle);
    encoder->EncodeUInt8Value(value.max_num_ref_frames);
    encoder->EncodeUInt8Value(value.reserved1);
    encoder->EncodeUInt32Value(value.pic_width_in_mbs_minus1);
    encoder->EncodeUInt32Value(value.pic_height_in_map_units_minus1);
    encoder->EncodeUInt32Value(value.frame_crop_left_offset);
    encoder->EncodeUInt32Value(value.frame_crop_right_offset);
    encoder->EncodeUInt32Value(value.frame_crop_top_offset);
    encoder->EncodeUInt32Value(value.frame_crop_bottom_offset);
    encoder->EncodeUInt32Value(value.reserved2);
    encoder->EncodeInt32Array(value.pOffsetForRefFrame, value.num_ref_frames_in_pic_order_cnt_cycle);
    EncodeStructPtr(encoder, value.pScalingLists);
    EncodeStructPtr(encoder, value.pSequenceParameterSetVui);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoH264PpsFlags& value)
{
    encoder->EncodeUInt32Value(value.transform_8x8_mode_flag);
    encoder->EncodeUInt32Value(value.redundant_pic_cnt_present_flag);
    encoder->EncodeUInt32Value(value.constrained_intra_pred_flag);
    encoder->EncodeUInt32Value(value.deblocking_filter_control_present_flag);
    encoder->EncodeUInt32Value(value.weighted_pred_flag);
    encoder->EncodeUInt32Value(value.bottom_field_pic_order_in_frame_present_flag);
    encoder->EncodeUInt32Value(value.entropy_coding_mode_flag);
    encoder->EncodeUInt32Value(value.pic_scaling_matrix_present_flag);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoH264PictureParameterSet& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.seq_parameter_set_id);
    encoder->EncodeUInt8Value(value.pic_parameter_set_id);
    encoder->EncodeUInt8Value(value.num_ref_idx_l0_default_active_minus1);
    encoder->EncodeUInt8Value(value.num_ref_idx_l1_default_active_minus1);
    encoder->EncodeEnumValue(value.weighted_bipred_idc);
    encoder->EncodeInt8Value(value.pic_init_qp_minus26);
    encoder->EncodeInt8Value(value.pic_init_qs_minus26);
    encoder->EncodeInt8Value(value.chroma_qp_index_offset);
    encoder->EncodeInt8Value(value.second_chroma_qp_index_offset);
    EncodeStructPtr(encoder, value.pScalingLists);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeH264PictureInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.field_pic_flag);
    encoder->EncodeUInt32Value(value.is_intra);
    encoder->EncodeUInt32Value(value.IdrPicFlag);
    encoder->EncodeUInt32Value(value.bottom_field_flag);
    encoder->EncodeUInt32Value(value.is_reference);
    encoder->EncodeUInt32Value(value.complementary_field_pair);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeH264PictureInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.seq_parameter_set_id);
    encoder->EncodeUInt8Value(value.pic_parameter_set_id);
    encoder->EncodeUInt8Value(value.reserved1);
    encoder->EncodeUInt8Value(value.reserved2);
    encoder->EncodeUInt16Value(value.frame_num);
    encoder->EncodeUInt16Value(value.idr_pic_id);
    encoder->EncodeInt32Array(value.PicOrderCnt, STD_VIDEO_DECODE_H264_FIELD_ORDER_COUNT_LIST_SIZE);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeH264ReferenceInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.top_field_flag);
    encoder->EncodeUInt32Value(value.bottom_field_flag);
    encoder->EncodeUInt32Value(value.used_for_long_term_reference);
    encoder->EncodeUInt32Value(value.is_non_existing);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeH264ReferenceInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt16Value(value.FrameNum);
    encoder->EncodeUInt16Value(value.reserved);
    encoder->EncodeInt32Array(value.PicOrderCnt, STD_VIDEO_DECODE_H264_FIELD_ORDER_COUNT_LIST_SIZE);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264WeightTableFlags& value)
{
    encoder->EncodeUInt32Value(value.luma_weight_l0_flag);
    encoder->EncodeUInt32Value(value.chroma_weight_l0_flag);
    encoder->EncodeUInt32Value(value.luma_weight_l1_flag);
    encoder->EncodeUInt32Value(value.chroma_weight_l1_flag);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264WeightTable& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.luma_log2_weight_denom);
    encoder->EncodeUInt8Value(value.chroma_log2_weight_denom);
    encoder->EncodeInt8Array(value.luma_weight_l0, STD_VIDEO_H264_MAX_NUM_LIST_REF);
    encoder->EncodeInt8Array(value.luma_offset_l0, STD_VIDEO_H264_MAX_NUM_LIST_REF);
    encoder->EncodeInt82DMatrix(value.chroma_weight_l0, STD_VIDEO_H264_MAX_NUM_LIST_REF, STD_VIDEO_H264_MAX_CHROMA_PLANES);
    encoder->EncodeInt82DMatrix(value.chroma_offset_l0, STD_VIDEO_H264_MAX_NUM_LIST_REF, STD_VIDEO_H264_MAX_CHROMA_PLANES);
    encoder->EncodeInt8Array(value.luma_weight_l1, STD_VIDEO_H264_MAX_NUM_LIST_REF);
    encoder->EncodeInt8Array(value.luma_offset_l1, STD_VIDEO_H264_MAX_NUM_LIST_REF);
    encoder->EncodeInt82DMatrix(value.chroma_weight_l1, STD_VIDEO_H264_MAX_NUM_LIST_REF, STD_VIDEO_H264_MAX_CHROMA_PLANES);
    encoder->EncodeInt82DMatrix(value.chroma_offset_l1, STD_VIDEO_H264_MAX_NUM_LIST_REF, STD_VIDEO_H264_MAX_CHROMA_PLANES);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264SliceHeaderFlags& value)
{
    encoder->EncodeUInt32Value(value.direct_spatial_mv_pred_flag);
    encoder->EncodeUInt32Value(value.num_ref_idx_active_override_flag);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264PictureInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.IdrPicFlag);
    encoder->EncodeUInt32Value(value.is_reference);
    encoder->EncodeUInt32Value(value.no_output_of_prior_pics_flag);
    encoder->EncodeUInt32Value(value.long_term_reference_flag);
    encoder->EncodeUInt32Value(value.adaptive_ref_pic_marking_mode_flag);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264ReferenceInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.used_for_long_term_reference);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264ReferenceListsInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.ref_pic_list_modification_flag_l0);
    encoder->EncodeUInt32Value(value.ref_pic_list_modification_flag_l1);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264RefListModEntry& value)
{
    encoder->EncodeEnumValue(value.modification_of_pic_nums_idc);
    encoder->EncodeUInt16Value(value.abs_diff_pic_num_minus1);
    encoder->EncodeUInt16Value(value.long_term_pic_num);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264RefPicMarkingEntry& value)
{
    encoder->EncodeEnumValue(value.memory_management_control_operation);
    encoder->EncodeUInt16Value(value.difference_of_pic_nums_minus1);
    encoder->EncodeUInt16Value(value.long_term_pic_num);
    encoder->EncodeUInt16Value(value.long_term_frame_idx);
    encoder->EncodeUInt16Value(value.max_long_term_frame_idx_plus1);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264ReferenceListsInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.num_ref_idx_l0_active_minus1);
    encoder->EncodeUInt8Value(value.num_ref_idx_l1_active_minus1);
    encoder->EncodeUInt8Array(value.RefPicList0, STD_VIDEO_H264_MAX_NUM_LIST_REF);
    encoder->EncodeUInt8Array(value.RefPicList1, STD_VIDEO_H264_MAX_NUM_LIST_REF);
    encoder->EncodeUInt8Value(value.refList0ModOpCount);
    encoder->EncodeUInt8Value(value.refList1ModOpCount);
    encoder->EncodeUInt8Value(value.refPicMarkingOpCount);
    encoder->EncodeUInt8Array(value.reserved1, 7);
    EncodeStructArray(encoder, value.pRefList0ModOperations, value.refList0ModOpCount);
    EncodeStructArray(encoder, value.pRefList1ModOperations, value.refList1ModOpCount);
    EncodeStructArray(encoder, value.pRefPicMarkingOperations, value.refPicMarkingOpCount);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264PictureInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.seq_parameter_set_id);
    encoder->EncodeUInt8Value(value.pic_parameter_set_id);
    encoder->EncodeUInt16Value(value.idr_pic_id);
    encoder->EncodeEnumValue(value.primary_pic_type);
    encoder->EncodeUInt32Value(value.frame_num);
    encoder->EncodeInt32Value(value.PicOrderCnt);
    encoder->EncodeUInt8Value(value.temporal_id);
    encoder->EncodeUInt8Array(value.reserved1, 3);
    EncodeStructPtr(encoder, value.pRefLists);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264ReferenceInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeEnumValue(value.primary_pic_type);
    encoder->EncodeUInt32Value(value.FrameNum);
    encoder->EncodeInt32Value(value.PicOrderCnt);
    encoder->EncodeUInt16Value(value.long_term_pic_num);
    encoder->EncodeUInt16Value(value.long_term_frame_idx);
    encoder->EncodeUInt8Value(value.temporal_id);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeH264SliceHeader& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt32Value(value.first_mb_in_slice);
    encoder->EncodeEnumValue(value.slice_type);
    encoder->EncodeInt8Value(value.slice_alpha_c0_offset_div2);
    encoder->EncodeInt8Value(value.slice_beta_offset_div2);
    encoder->EncodeInt8Value(value.slice_qp_delta);
    encoder->EncodeUInt8Value(value.reserved1);
    encoder->EncodeEnumValue(value.cabac_init_idc);
    encoder->EncodeEnumValue(value.disable_deblocking_filter_idc);
    EncodeStructPtr(encoder, value.pWeightTable);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoVP9ColorConfigFlags& value)
{
    encoder->EncodeUInt32Value(value.color_range);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoVP9ColorConfig& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.BitDepth);
    encoder->EncodeUInt8Value(value.subsampling_x);
    encoder->EncodeUInt8Value(value.subsampling_y);
    encoder->EncodeUInt8Value(value.reserved1);
    encoder->EncodeEnumValue(value.color_space);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoVP9LoopFilterFlags& value)
{
    encoder->EncodeUInt32Value(value.loop_filter_delta_enabled);
    encoder->EncodeUInt32Value(value.loop_filter_delta_update);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoVP9LoopFilter& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.loop_filter_level);
    encoder->EncodeUInt8Value(value.loop_filter_sharpness);
    encoder->EncodeUInt8Value(value.update_ref_delta);
    encoder->EncodeInt8Array(value.loop_filter_ref_deltas, STD_VIDEO_VP9_MAX_REF_FRAMES);
    encoder->EncodeUInt8Value(value.update_mode_delta);
    encoder->EncodeInt8Array(value.loop_filter_mode_deltas, STD_VIDEO_VP9_LOOP_FILTER_ADJUSTMENTS);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoVP9SegmentationFlags& value)
{
    encoder->EncodeUInt32Value(value.segmentation_update_map);
    encoder->EncodeUInt32Value(value.segmentation_temporal_update);
    encoder->EncodeUInt32Value(value.segmentation_update_data);
    encoder->EncodeUInt32Value(value.segmentation_abs_or_delta_update);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoVP9Segmentation& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Array(value.segmentation_tree_probs, STD_VIDEO_VP9_MAX_SEGMENTATION_TREE_PROBS);
    encoder->EncodeUInt8Array(value.segmentation_pred_prob, STD_VIDEO_VP9_MAX_SEGMENTATION_PRED_PROB);
    encoder->EncodeUInt8Array(value.FeatureEnabled, STD_VIDEO_VP9_MAX_SEGMENTS);
    encoder->EncodeInt162DMatrix(value.FeatureData, STD_VIDEO_VP9_MAX_SEGMENTS, STD_VIDEO_VP9_SEG_LVL_MAX);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeVP9PictureInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.error_resilient_mode);
    encoder->EncodeUInt32Value(value.intra_only);
    encoder->EncodeUInt32Value(value.allow_high_precision_mv);
    encoder->EncodeUInt32Value(value.refresh_frame_context);
    encoder->EncodeUInt32Value(value.frame_parallel_decoding_mode);
    encoder->EncodeUInt32Value(value.segmentation_enabled);
    encoder->EncodeUInt32Value(value.show_frame);
    encoder->EncodeUInt32Value(value.UsePrevFrameMvs);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeVP9PictureInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeEnumValue(value.profile);
    encoder->EncodeEnumValue(value.frame_type);
    encoder->EncodeUInt8Value(value.frame_context_idx);
    encoder->EncodeUInt8Value(value.reset_frame_context);
    encoder->EncodeUInt8Value(value.refresh_frame_flags);
    encoder->EncodeUInt8Value(value.ref_frame_sign_bias_mask);
    encoder->EncodeEnumValue(value.interpolation_filter);
    encoder->EncodeUInt8Value(value.base_q_idx);
    encoder->EncodeInt8Value(value.delta_q_y_dc);
    encoder->EncodeInt8Value(value.delta_q_uv_dc);
    encoder->EncodeInt8Value(value.delta_q_uv_ac);
    encoder->EncodeUInt8Value(value.tile_cols_log2);
    encoder->EncodeUInt8Value(value.tile_rows_log2);
    encoder->EncodeUInt16Array(value.reserved1, 3);
    EncodeStructPtr(encoder, value.pColorConfig);
    EncodeStructPtr(encoder, value.pLoopFilter);
    EncodeStructPtr(encoder, value.pSegmentation);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1ColorConfigFlags& value)
{
    encoder->EncodeUInt32Value(value.mono_chrome);
    encoder->EncodeUInt32Value(value.color_range);
    encoder->EncodeUInt32Value(value.separate_uv_delta_q);
    encoder->EncodeUInt32Value(value.color_description_present_flag);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1ColorConfig& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.BitDepth);
    encoder->EncodeUInt8Value(value.subsampling_x);
    encoder->EncodeUInt8Value(value.subsampling_y);
    encoder->EncodeUInt8Value(value.reserved1);
    encoder->EncodeEnumValue(value.color_primaries);
    encoder->EncodeEnumValue(value.transfer_characteristics);
    encoder->EncodeEnumValue(value.matrix_coefficients);
    encoder->EncodeEnumValue(value.chroma_sample_position);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1TimingInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.equal_picture_interval);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1TimingInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt32Value(value.num_units_in_display_tick);
    encoder->EncodeUInt32Value(value.time_scale);
    encoder->EncodeUInt32Value(value.num_ticks_per_picture_minus_1);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1SequenceHeaderFlags& value)
{
    encoder->EncodeUInt32Value(value.still_picture);
    encoder->EncodeUInt32Value(value.reduced_still_picture_header);
    encoder->EncodeUInt32Value(value.use_128x128_superblock);
    encoder->EncodeUInt32Value(value.enable_filter_intra);
    encoder->EncodeUInt32Value(value.enable_intra_edge_filter);
    encoder->EncodeUInt32Value(value.enable_interintra_compound);
    encoder->EncodeUInt32Value(value.enable_masked_compound);
    encoder->EncodeUInt32Value(value.enable_warped_motion);
    encoder->EncodeUInt32Value(value.enable_dual_filter);
    encoder->EncodeUInt32Value(value.enable_order_hint);
    encoder->EncodeUInt32Value(value.enable_jnt_comp);
    encoder->EncodeUInt32Value(value.enable_ref_frame_mvs);
    encoder->EncodeUInt32Value(value.frame_id_numbers_present_flag);
    encoder->EncodeUInt32Value(value.enable_superres);
    encoder->EncodeUInt32Value(value.enable_cdef);
    encoder->EncodeUInt32Value(value.enable_restoration);
    encoder->EncodeUInt32Value(value.film_grain_params_present);
    encoder->EncodeUInt32Value(value.timing_info_present_flag);
    encoder->EncodeUInt32Value(value.initial_display_delay_present_flag);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1SequenceHeader& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeEnumValue(value.seq_profile);
    encoder->EncodeUInt8Value(value.frame_width_bits_minus_1);
    encoder->EncodeUInt8Value(value.frame_height_bits_minus_1);
    encoder->EncodeUInt16Value(value.max_frame_width_minus_1);
    encoder->EncodeUInt16Value(value.max_frame_height_minus_1);
    encoder->EncodeUInt8Value(value.delta_frame_id_length_minus_2);
    encoder->EncodeUInt8Value(value.additional_frame_id_length_minus_1);
    encoder->EncodeUInt8Value(value.order_hint_bits_minus_1);
    encoder->EncodeUInt8Value(value.seq_force_integer_mv);
    encoder->EncodeUInt8Value(value.seq_force_screen_content_tools);
    encoder->EncodeUInt8Array(value.reserved1, 5);
    EncodeStructPtr(encoder, value.pColorConfig);
    EncodeStructPtr(encoder, value.pTimingInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1LoopFilterFlags& value)
{
    encoder->EncodeUInt32Value(value.loop_filter_delta_enabled);
    encoder->EncodeUInt32Value(value.loop_filter_delta_update);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1LoopFilter& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Array(value.loop_filter_level, STD_VIDEO_AV1_MAX_LOOP_FILTER_STRENGTHS);
    encoder->EncodeUInt8Value(value.loop_filter_sharpness);
    encoder->EncodeUInt8Value(value.update_ref_delta);
    encoder->EncodeInt8Array(value.loop_filter_ref_deltas, STD_VIDEO_AV1_TOTAL_REFS_PER_FRAME);
    encoder->EncodeUInt8Value(value.update_mode_delta);
    encoder->EncodeInt8Array(value.loop_filter_mode_deltas, STD_VIDEO_AV1_LOOP_FILTER_ADJUSTMENTS);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1QuantizationFlags& value)
{
    encoder->EncodeUInt32Value(value.using_qmatrix);
    encoder->EncodeUInt32Value(value.diff_uv_delta);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1Quantization& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.base_q_idx);
    encoder->EncodeInt8Value(value.DeltaQYDc);
    encoder->EncodeInt8Value(value.DeltaQUDc);
    encoder->EncodeInt8Value(value.DeltaQUAc);
    encoder->EncodeInt8Value(value.DeltaQVDc);
    encoder->EncodeInt8Value(value.DeltaQVAc);
    encoder->EncodeUInt8Value(value.qm_y);
    encoder->EncodeUInt8Value(value.qm_u);
    encoder->EncodeUInt8Value(value.qm_v);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1Segmentation& value)
{
    encoder->EncodeUInt8Array(value.FeatureEnabled, STD_VIDEO_AV1_MAX_SEGMENTS);
    encoder->EncodeInt162DMatrix(value.FeatureData, STD_VIDEO_AV1_MAX_SEGMENTS, STD_VIDEO_AV1_SEG_LVL_MAX);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1TileInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.uniform_tile_spacing_flag);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1TileInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.TileCols);
    encoder->EncodeUInt8Value(value.TileRows);
    encoder->EncodeUInt16Value(value.context_update_tile_id);
    encoder->EncodeUInt8Value(value.tile_size_bytes_minus_1);
    encoder->EncodeUInt8Array(value.reserved1, 7);
    encoder->EncodeUInt16Array(value.pMiColStarts, value.TileCols);
    encoder->EncodeUInt16Array(value.pMiRowStarts, value.TileRows);
    encoder->EncodeUInt16Array(value.pWidthInSbsMinus1, value.TileCols);
    encoder->EncodeUInt16Array(value.pHeightInSbsMinus1, value.TileRows);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1CDEF& value)
{
    encoder->EncodeUInt8Value(value.cdef_damping_minus_3);
    encoder->EncodeUInt8Value(value.cdef_bits);
    encoder->EncodeUInt8Array(value.cdef_y_pri_strength, STD_VIDEO_AV1_MAX_CDEF_FILTER_STRENGTHS);
    encoder->EncodeUInt8Array(value.cdef_y_sec_strength, STD_VIDEO_AV1_MAX_CDEF_FILTER_STRENGTHS);
    encoder->EncodeUInt8Array(value.cdef_uv_pri_strength, STD_VIDEO_AV1_MAX_CDEF_FILTER_STRENGTHS);
    encoder->EncodeUInt8Array(value.cdef_uv_sec_strength, STD_VIDEO_AV1_MAX_CDEF_FILTER_STRENGTHS);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1LoopRestoration& value)
{
    encoder->EncodeEnumArray(value.FrameRestorationType, STD_VIDEO_AV1_MAX_NUM_PLANES);
    encoder->EncodeUInt16Array(value.LoopRestorationSize, STD_VIDEO_AV1_MAX_NUM_PLANES);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1GlobalMotion& value)
{
    encoder->EncodeUInt8Array(value.GmType, STD_VIDEO_AV1_NUM_REF_FRAMES);
    encoder->EncodeInt322DMatrix(value.gm_params, STD_VIDEO_AV1_NUM_REF_FRAMES, STD_VIDEO_AV1_GLOBAL_MOTION_PARAMS);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1FilmGrainFlags& value)
{
    encoder->EncodeUInt32Value(value.chroma_scaling_from_luma);
    encoder->EncodeUInt32Value(value.overlap_flag);
    encoder->EncodeUInt32Value(value.clip_to_restricted_range);
    encoder->EncodeUInt32Value(value.update_grain);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoAV1FilmGrain& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.grain_scaling_minus_8);
    encoder->EncodeUInt8Value(value.ar_coeff_lag);
    encoder->EncodeUInt8Value(value.ar_coeff_shift_minus_6);
    encoder->EncodeUInt8Value(value.grain_scale_shift);
    encoder->EncodeUInt16Value(value.grain_seed);
    encoder->EncodeUInt8Value(value.film_grain_params_ref_idx);
    encoder->EncodeUInt8Value(value.num_y_points);
    encoder->EncodeUInt8Array(value.point_y_value, STD_VIDEO_AV1_MAX_NUM_Y_POINTS);
    encoder->EncodeUInt8Array(value.point_y_scaling, STD_VIDEO_AV1_MAX_NUM_Y_POINTS);
    encoder->EncodeUInt8Value(value.num_cb_points);
    encoder->EncodeUInt8Array(value.point_cb_value, STD_VIDEO_AV1_MAX_NUM_CB_POINTS);
    encoder->EncodeUInt8Array(value.point_cb_scaling, STD_VIDEO_AV1_MAX_NUM_CB_POINTS);
    encoder->EncodeUInt8Value(value.num_cr_points);
    encoder->EncodeUInt8Array(value.point_cr_value, STD_VIDEO_AV1_MAX_NUM_CR_POINTS);
    encoder->EncodeUInt8Array(value.point_cr_scaling, STD_VIDEO_AV1_MAX_NUM_CR_POINTS);
    encoder->EncodeInt8Array(value.ar_coeffs_y_plus_128, STD_VIDEO_AV1_MAX_NUM_POS_LUMA);
    encoder->EncodeInt8Array(value.ar_coeffs_cb_plus_128, STD_VIDEO_AV1_MAX_NUM_POS_CHROMA);
    encoder->EncodeInt8Array(value.ar_coeffs_cr_plus_128, STD_VIDEO_AV1_MAX_NUM_POS_CHROMA);
    encoder->EncodeUInt8Value(value.cb_mult);
    encoder->EncodeUInt8Value(value.cb_luma_mult);
    encoder->EncodeUInt16Value(value.cb_offset);
    encoder->EncodeUInt8Value(value.cr_mult);
    encoder->EncodeUInt8Value(value.cr_luma_mult);
    encoder->EncodeUInt16Value(value.cr_offset);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeAV1PictureInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.error_resilient_mode);
    encoder->EncodeUInt32Value(value.disable_cdf_update);
    encoder->EncodeUInt32Value(value.use_superres);
    encoder->EncodeUInt32Value(value.render_and_frame_size_different);
    encoder->EncodeUInt32Value(value.allow_screen_content_tools);
    encoder->EncodeUInt32Value(value.is_filter_switchable);
    encoder->EncodeUInt32Value(value.force_integer_mv);
    encoder->EncodeUInt32Value(value.frame_size_override_flag);
    encoder->EncodeUInt32Value(value.buffer_removal_time_present_flag);
    encoder->EncodeUInt32Value(value.allow_intrabc);
    encoder->EncodeUInt32Value(value.frame_refs_short_signaling);
    encoder->EncodeUInt32Value(value.allow_high_precision_mv);
    encoder->EncodeUInt32Value(value.is_motion_mode_switchable);
    encoder->EncodeUInt32Value(value.use_ref_frame_mvs);
    encoder->EncodeUInt32Value(value.disable_frame_end_update_cdf);
    encoder->EncodeUInt32Value(value.allow_warped_motion);
    encoder->EncodeUInt32Value(value.reduced_tx_set);
    encoder->EncodeUInt32Value(value.reference_select);
    encoder->EncodeUInt32Value(value.skip_mode_present);
    encoder->EncodeUInt32Value(value.delta_q_present);
    encoder->EncodeUInt32Value(value.delta_lf_present);
    encoder->EncodeUInt32Value(value.delta_lf_multi);
    encoder->EncodeUInt32Value(value.segmentation_enabled);
    encoder->EncodeUInt32Value(value.segmentation_update_map);
    encoder->EncodeUInt32Value(value.segmentation_temporal_update);
    encoder->EncodeUInt32Value(value.segmentation_update_data);
    encoder->EncodeUInt32Value(value.UsesLr);
    encoder->EncodeUInt32Value(value.usesChromaLr);
    encoder->EncodeUInt32Value(value.apply_grain);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeAV1PictureInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeEnumValue(value.frame_type);
    encoder->EncodeUInt32Value(value.current_frame_id);
    encoder->EncodeUInt8Value(value.OrderHint);
    encoder->EncodeUInt8Value(value.primary_ref_frame);
    encoder->EncodeUInt8Value(value.refresh_frame_flags);
    encoder->EncodeUInt8Value(value.reserved1);
    encoder->EncodeEnumValue(value.interpolation_filter);
    encoder->EncodeEnumValue(value.TxMode);
    encoder->EncodeUInt8Value(value.delta_q_res);
    encoder->EncodeUInt8Value(value.delta_lf_res);
    encoder->EncodeUInt8Array(value.SkipModeFrame, STD_VIDEO_AV1_SKIP_MODE_FRAMES);
    encoder->EncodeUInt8Value(value.coded_denom);
    encoder->EncodeUInt8Array(value.reserved2, 3);
    encoder->EncodeUInt8Array(value.OrderHints, STD_VIDEO_AV1_NUM_REF_FRAMES);
    encoder->EncodeUInt32Array(value.expectedFrameId, STD_VIDEO_AV1_NUM_REF_FRAMES);
    EncodeStructPtr(encoder, value.pTileInfo);
    EncodeStructPtr(encoder, value.pQuantization);
    EncodeStructPtr(encoder, value.pSegmentation);
    EncodeStructPtr(encoder, value.pLoopFilter);
    EncodeStructPtr(encoder, value.pCDEF);
    EncodeStructPtr(encoder, value.pLoopRestoration);
    EncodeStructPtr(encoder, value.pGlobalMotion);
    EncodeStructPtr(encoder, value.pFilmGrain);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeAV1ReferenceInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.disable_frame_end_update_cdf);
    encoder->EncodeUInt32Value(value.segmentation_enabled);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoDecodeAV1ReferenceInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt8Value(value.frame_type);
    encoder->EncodeUInt8Value(value.RefFrameSignBias);
    encoder->EncodeUInt8Value(value.OrderHint);
    encoder->EncodeUInt8Array(value.SavedOrderHints, STD_VIDEO_AV1_NUM_REF_FRAMES);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeAV1ExtensionHeader& value)
{
    encoder->EncodeUInt8Value(value.temporal_id);
    encoder->EncodeUInt8Value(value.spatial_id);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeAV1DecoderModelInfo& value)
{
    encoder->EncodeUInt8Value(value.buffer_delay_length_minus_1);
    encoder->EncodeUInt8Value(value.buffer_removal_time_length_minus_1);
    encoder->EncodeUInt8Value(value.frame_presentation_time_length_minus_1);
    encoder->EncodeUInt8Value(value.reserved1);
    encoder->EncodeUInt32Value(value.num_units_in_decoding_tick);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeAV1OperatingPointInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.decoder_model_present_for_this_op);
    encoder->EncodeUInt32Value(value.low_delay_mode_flag);
    encoder->EncodeUInt32Value(value.initial_display_delay_present_for_this_op);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeAV1OperatingPointInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt16Value(value.operating_point_idc);
    encoder->EncodeUInt8Value(value.seq_level_idx);
    encoder->EncodeUInt8Value(value.seq_tier);
    encoder->EncodeUInt32Value(value.decoder_buffer_delay);
    encoder->EncodeUInt32Value(value.encoder_buffer_delay);
    encoder->EncodeUInt8Value(value.initial_display_delay_minus_1);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeAV1PictureInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.error_resilient_mode);
    encoder->EncodeUInt32Value(value.disable_cdf_update);
    encoder->EncodeUInt32Value(value.use_superres);
    encoder->EncodeUInt32Value(value.render_and_frame_size_different);
    encoder->EncodeUInt32Value(value.allow_screen_content_tools);
    encoder->EncodeUInt32Value(value.is_filter_switchable);
    encoder->EncodeUInt32Value(value.force_integer_mv);
    encoder->EncodeUInt32Value(value.frame_size_override_flag);
    encoder->EncodeUInt32Value(value.buffer_removal_time_present_flag);
    encoder->EncodeUInt32Value(value.allow_intrabc);
    encoder->EncodeUInt32Value(value.frame_refs_short_signaling);
    encoder->EncodeUInt32Value(value.allow_high_precision_mv);
    encoder->EncodeUInt32Value(value.is_motion_mode_switchable);
    encoder->EncodeUInt32Value(value.use_ref_frame_mvs);
    encoder->EncodeUInt32Value(value.disable_frame_end_update_cdf);
    encoder->EncodeUInt32Value(value.allow_warped_motion);
    encoder->EncodeUInt32Value(value.reduced_tx_set);
    encoder->EncodeUInt32Value(value.skip_mode_present);
    encoder->EncodeUInt32Value(value.delta_q_present);
    encoder->EncodeUInt32Value(value.delta_lf_present);
    encoder->EncodeUInt32Value(value.delta_lf_multi);
    encoder->EncodeUInt32Value(value.segmentation_enabled);
    encoder->EncodeUInt32Value(value.segmentation_update_map);
    encoder->EncodeUInt32Value(value.segmentation_temporal_update);
    encoder->EncodeUInt32Value(value.segmentation_update_data);
    encoder->EncodeUInt32Value(value.UsesLr);
    encoder->EncodeUInt32Value(value.usesChromaLr);
    encoder->EncodeUInt32Value(value.show_frame);
    encoder->EncodeUInt32Value(value.showable_frame);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeAV1PictureInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeEnumValue(value.frame_type);
    encoder->EncodeUInt32Value(value.frame_presentation_time);
    encoder->EncodeUInt32Value(value.current_frame_id);
    encoder->EncodeUInt8Value(value.order_hint);
    encoder->EncodeUInt8Value(value.primary_ref_frame);
    encoder->EncodeUInt8Value(value.refresh_frame_flags);
    encoder->EncodeUInt8Value(value.coded_denom);
    encoder->EncodeUInt16Value(value.render_width_minus_1);
    encoder->EncodeUInt16Value(value.render_height_minus_1);
    encoder->EncodeEnumValue(value.interpolation_filter);
    encoder->EncodeEnumValue(value.TxMode);
    encoder->EncodeUInt8Value(value.delta_q_res);
    encoder->EncodeUInt8Value(value.delta_lf_res);
    encoder->EncodeUInt8Array(value.ref_order_hint, STD_VIDEO_AV1_NUM_REF_FRAMES);
    encoder->EncodeInt8Array(value.ref_frame_idx, STD_VIDEO_AV1_REFS_PER_FRAME);
    encoder->EncodeUInt8Array(value.reserved1, 3);
    encoder->EncodeUInt32Array(value.delta_frame_id_minus_1, STD_VIDEO_AV1_REFS_PER_FRAME);
    EncodeStructPtr(encoder, value.pTileInfo);
    EncodeStructPtr(encoder, value.pQuantization);
    EncodeStructPtr(encoder, value.pSegmentation);
    EncodeStructPtr(encoder, value.pLoopFilter);
    EncodeStructPtr(encoder, value.pCDEF);
    EncodeStructPtr(encoder, value.pLoopRestoration);
    EncodeStructPtr(encoder, value.pGlobalMotion);
    EncodeStructPtr(encoder, value.pExtensionHeader);
    encoder->EncodeUInt32Ptr(value.pBufferRemovalTimes);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeAV1ReferenceInfoFlags& value)
{
    encoder->EncodeUInt32Value(value.disable_frame_end_update_cdf);
    encoder->EncodeUInt32Value(value.segmentation_enabled);
    encoder->EncodeUInt32Value(value.reserved);
}

void EncodeStruct(ParameterEncoder* encoder, const StdVideoEncodeAV1ReferenceInfo& value)
{
    EncodeStruct(encoder, value.flags);
    encoder->EncodeUInt32Value(value.RefFrameId);
    encoder->EncodeEnumValue(value.frame_type);
    encoder->EncodeUInt8Value(value.OrderHint);
    encoder->EncodeUInt8Array(value.reserved1, 3);
    EncodeStructPtr(encoder, value.pExtensionHeader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExtent2D& value)
{
    encoder->EncodeUInt32Value(value.width);
    encoder->EncodeUInt32Value(value.height);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExtent3D& value)
{
    encoder->EncodeUInt32Value(value.width);
    encoder->EncodeUInt32Value(value.height);
    encoder->EncodeUInt32Value(value.depth);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOffset2D& value)
{
    encoder->EncodeInt32Value(value.x);
    encoder->EncodeInt32Value(value.y);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOffset3D& value)
{
    encoder->EncodeInt32Value(value.x);
    encoder->EncodeInt32Value(value.y);
    encoder->EncodeInt32Value(value.z);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRect2D& value)
{
    EncodeStruct(encoder, value.offset);
    EncodeStruct(encoder, value.extent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAllocationCallbacks& value)
{
    encoder->EncodeVoidPtr(value.pUserData);
    encoder->EncodeFunctionPtr(value.pfnAllocation);
    encoder->EncodeFunctionPtr(value.pfnReallocation);
    encoder->EncodeFunctionPtr(value.pfnFree);
    encoder->EncodeFunctionPtr(value.pfnInternalAllocation);
    encoder->EncodeFunctionPtr(value.pfnInternalFree);
}

void EncodeStruct(ParameterEncoder* encoder, const VkApplicationInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeString(value.pApplicationName);
    encoder->EncodeUInt32Value(value.applicationVersion);
    encoder->EncodeString(value.pEngineName);
    encoder->EncodeUInt32Value(value.engineVersion);
    encoder->EncodeUInt32Value(value.apiVersion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFormatProperties& value)
{
    encoder->EncodeFlagsValue(value.linearTilingFeatures);
    encoder->EncodeFlagsValue(value.optimalTilingFeatures);
    encoder->EncodeFlagsValue(value.bufferFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageFormatProperties& value)
{
    EncodeStruct(encoder, value.maxExtent);
    encoder->EncodeUInt32Value(value.maxMipLevels);
    encoder->EncodeUInt32Value(value.maxArrayLayers);
    encoder->EncodeFlagsValue(value.sampleCounts);
    encoder->EncodeUInt64Value(value.maxResourceSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkInstanceCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    EncodeStructPtr(encoder, value.pApplicationInfo);
    encoder->EncodeUInt32Value(value.enabledLayerCount);
    encoder->EncodeStringArray(value.ppEnabledLayerNames, value.enabledLayerCount);
    encoder->EncodeUInt32Value(value.enabledExtensionCount);
    encoder->EncodeStringArray(value.ppEnabledExtensionNames, value.enabledExtensionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryHeap& value)
{
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryType& value)
{
    encoder->EncodeFlagsValue(value.propertyFlags);
    encoder->EncodeUInt32Value(value.heapIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFeatures& value)
{
    encoder->EncodeUInt32Value(value.robustBufferAccess);
    encoder->EncodeUInt32Value(value.fullDrawIndexUint32);
    encoder->EncodeUInt32Value(value.imageCubeArray);
    encoder->EncodeUInt32Value(value.independentBlend);
    encoder->EncodeUInt32Value(value.geometryShader);
    encoder->EncodeUInt32Value(value.tessellationShader);
    encoder->EncodeUInt32Value(value.sampleRateShading);
    encoder->EncodeUInt32Value(value.dualSrcBlend);
    encoder->EncodeUInt32Value(value.logicOp);
    encoder->EncodeUInt32Value(value.multiDrawIndirect);
    encoder->EncodeUInt32Value(value.drawIndirectFirstInstance);
    encoder->EncodeUInt32Value(value.depthClamp);
    encoder->EncodeUInt32Value(value.depthBiasClamp);
    encoder->EncodeUInt32Value(value.fillModeNonSolid);
    encoder->EncodeUInt32Value(value.depthBounds);
    encoder->EncodeUInt32Value(value.wideLines);
    encoder->EncodeUInt32Value(value.largePoints);
    encoder->EncodeUInt32Value(value.alphaToOne);
    encoder->EncodeUInt32Value(value.multiViewport);
    encoder->EncodeUInt32Value(value.samplerAnisotropy);
    encoder->EncodeUInt32Value(value.textureCompressionETC2);
    encoder->EncodeUInt32Value(value.textureCompressionASTC_LDR);
    encoder->EncodeUInt32Value(value.textureCompressionBC);
    encoder->EncodeUInt32Value(value.occlusionQueryPrecise);
    encoder->EncodeUInt32Value(value.pipelineStatisticsQuery);
    encoder->EncodeUInt32Value(value.vertexPipelineStoresAndAtomics);
    encoder->EncodeUInt32Value(value.fragmentStoresAndAtomics);
    encoder->EncodeUInt32Value(value.shaderTessellationAndGeometryPointSize);
    encoder->EncodeUInt32Value(value.shaderImageGatherExtended);
    encoder->EncodeUInt32Value(value.shaderStorageImageExtendedFormats);
    encoder->EncodeUInt32Value(value.shaderStorageImageMultisample);
    encoder->EncodeUInt32Value(value.shaderStorageImageReadWithoutFormat);
    encoder->EncodeUInt32Value(value.shaderStorageImageWriteWithoutFormat);
    encoder->EncodeUInt32Value(value.shaderUniformBufferArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderSampledImageArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageBufferArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageImageArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderClipDistance);
    encoder->EncodeUInt32Value(value.shaderCullDistance);
    encoder->EncodeUInt32Value(value.shaderFloat64);
    encoder->EncodeUInt32Value(value.shaderInt64);
    encoder->EncodeUInt32Value(value.shaderInt16);
    encoder->EncodeUInt32Value(value.shaderResourceResidency);
    encoder->EncodeUInt32Value(value.shaderResourceMinLod);
    encoder->EncodeUInt32Value(value.sparseBinding);
    encoder->EncodeUInt32Value(value.sparseResidencyBuffer);
    encoder->EncodeUInt32Value(value.sparseResidencyImage2D);
    encoder->EncodeUInt32Value(value.sparseResidencyImage3D);
    encoder->EncodeUInt32Value(value.sparseResidency2Samples);
    encoder->EncodeUInt32Value(value.sparseResidency4Samples);
    encoder->EncodeUInt32Value(value.sparseResidency8Samples);
    encoder->EncodeUInt32Value(value.sparseResidency16Samples);
    encoder->EncodeUInt32Value(value.sparseResidencyAliased);
    encoder->EncodeUInt32Value(value.variableMultisampleRate);
    encoder->EncodeUInt32Value(value.inheritedQueries);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLimits& value)
{
    encoder->EncodeUInt32Value(value.maxImageDimension1D);
    encoder->EncodeUInt32Value(value.maxImageDimension2D);
    encoder->EncodeUInt32Value(value.maxImageDimension3D);
    encoder->EncodeUInt32Value(value.maxImageDimensionCube);
    encoder->EncodeUInt32Value(value.maxImageArrayLayers);
    encoder->EncodeUInt32Value(value.maxTexelBufferElements);
    encoder->EncodeUInt32Value(value.maxUniformBufferRange);
    encoder->EncodeUInt32Value(value.maxStorageBufferRange);
    encoder->EncodeUInt32Value(value.maxPushConstantsSize);
    encoder->EncodeUInt32Value(value.maxMemoryAllocationCount);
    encoder->EncodeUInt32Value(value.maxSamplerAllocationCount);
    encoder->EncodeUInt64Value(value.bufferImageGranularity);
    encoder->EncodeUInt64Value(value.sparseAddressSpaceSize);
    encoder->EncodeUInt32Value(value.maxBoundDescriptorSets);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorSamplers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUniformBuffers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorStorageBuffers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorSampledImages);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorStorageImages);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorInputAttachments);
    encoder->EncodeUInt32Value(value.maxPerStageResources);
    encoder->EncodeUInt32Value(value.maxDescriptorSetSamplers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUniformBuffers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUniformBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetStorageBuffers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetStorageBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetSampledImages);
    encoder->EncodeUInt32Value(value.maxDescriptorSetStorageImages);
    encoder->EncodeUInt32Value(value.maxDescriptorSetInputAttachments);
    encoder->EncodeUInt32Value(value.maxVertexInputAttributes);
    encoder->EncodeUInt32Value(value.maxVertexInputBindings);
    encoder->EncodeUInt32Value(value.maxVertexInputAttributeOffset);
    encoder->EncodeUInt32Value(value.maxVertexInputBindingStride);
    encoder->EncodeUInt32Value(value.maxVertexOutputComponents);
    encoder->EncodeUInt32Value(value.maxTessellationGenerationLevel);
    encoder->EncodeUInt32Value(value.maxTessellationPatchSize);
    encoder->EncodeUInt32Value(value.maxTessellationControlPerVertexInputComponents);
    encoder->EncodeUInt32Value(value.maxTessellationControlPerVertexOutputComponents);
    encoder->EncodeUInt32Value(value.maxTessellationControlPerPatchOutputComponents);
    encoder->EncodeUInt32Value(value.maxTessellationControlTotalOutputComponents);
    encoder->EncodeUInt32Value(value.maxTessellationEvaluationInputComponents);
    encoder->EncodeUInt32Value(value.maxTessellationEvaluationOutputComponents);
    encoder->EncodeUInt32Value(value.maxGeometryShaderInvocations);
    encoder->EncodeUInt32Value(value.maxGeometryInputComponents);
    encoder->EncodeUInt32Value(value.maxGeometryOutputComponents);
    encoder->EncodeUInt32Value(value.maxGeometryOutputVertices);
    encoder->EncodeUInt32Value(value.maxGeometryTotalOutputComponents);
    encoder->EncodeUInt32Value(value.maxFragmentInputComponents);
    encoder->EncodeUInt32Value(value.maxFragmentOutputAttachments);
    encoder->EncodeUInt32Value(value.maxFragmentDualSrcAttachments);
    encoder->EncodeUInt32Value(value.maxFragmentCombinedOutputResources);
    encoder->EncodeUInt32Value(value.maxComputeSharedMemorySize);
    encoder->EncodeUInt32Array(value.maxComputeWorkGroupCount, 3);
    encoder->EncodeUInt32Value(value.maxComputeWorkGroupInvocations);
    encoder->EncodeUInt32Array(value.maxComputeWorkGroupSize, 3);
    encoder->EncodeUInt32Value(value.subPixelPrecisionBits);
    encoder->EncodeUInt32Value(value.subTexelPrecisionBits);
    encoder->EncodeUInt32Value(value.mipmapPrecisionBits);
    encoder->EncodeUInt32Value(value.maxDrawIndexedIndexValue);
    encoder->EncodeUInt32Value(value.maxDrawIndirectCount);
    encoder->EncodeFloatValue(value.maxSamplerLodBias);
    encoder->EncodeFloatValue(value.maxSamplerAnisotropy);
    encoder->EncodeUInt32Value(value.maxViewports);
    encoder->EncodeUInt32Array(value.maxViewportDimensions, 2);
    encoder->EncodeFloatArray(value.viewportBoundsRange, 2);
    encoder->EncodeUInt32Value(value.viewportSubPixelBits);
    encoder->EncodeSizeTValue(value.minMemoryMapAlignment);
    encoder->EncodeUInt64Value(value.minTexelBufferOffsetAlignment);
    encoder->EncodeUInt64Value(value.minUniformBufferOffsetAlignment);
    encoder->EncodeUInt64Value(value.minStorageBufferOffsetAlignment);
    encoder->EncodeInt32Value(value.minTexelOffset);
    encoder->EncodeUInt32Value(value.maxTexelOffset);
    encoder->EncodeInt32Value(value.minTexelGatherOffset);
    encoder->EncodeUInt32Value(value.maxTexelGatherOffset);
    encoder->EncodeFloatValue(value.minInterpolationOffset);
    encoder->EncodeFloatValue(value.maxInterpolationOffset);
    encoder->EncodeUInt32Value(value.subPixelInterpolationOffsetBits);
    encoder->EncodeUInt32Value(value.maxFramebufferWidth);
    encoder->EncodeUInt32Value(value.maxFramebufferHeight);
    encoder->EncodeUInt32Value(value.maxFramebufferLayers);
    encoder->EncodeFlagsValue(value.framebufferColorSampleCounts);
    encoder->EncodeFlagsValue(value.framebufferDepthSampleCounts);
    encoder->EncodeFlagsValue(value.framebufferStencilSampleCounts);
    encoder->EncodeFlagsValue(value.framebufferNoAttachmentsSampleCounts);
    encoder->EncodeUInt32Value(value.maxColorAttachments);
    encoder->EncodeFlagsValue(value.sampledImageColorSampleCounts);
    encoder->EncodeFlagsValue(value.sampledImageIntegerSampleCounts);
    encoder->EncodeFlagsValue(value.sampledImageDepthSampleCounts);
    encoder->EncodeFlagsValue(value.sampledImageStencilSampleCounts);
    encoder->EncodeFlagsValue(value.storageImageSampleCounts);
    encoder->EncodeUInt32Value(value.maxSampleMaskWords);
    encoder->EncodeUInt32Value(value.timestampComputeAndGraphics);
    encoder->EncodeFloatValue(value.timestampPeriod);
    encoder->EncodeUInt32Value(value.maxClipDistances);
    encoder->EncodeUInt32Value(value.maxCullDistances);
    encoder->EncodeUInt32Value(value.maxCombinedClipAndCullDistances);
    encoder->EncodeUInt32Value(value.discreteQueuePriorities);
    encoder->EncodeFloatArray(value.pointSizeRange, 2);
    encoder->EncodeFloatArray(value.lineWidthRange, 2);
    encoder->EncodeFloatValue(value.pointSizeGranularity);
    encoder->EncodeFloatValue(value.lineWidthGranularity);
    encoder->EncodeUInt32Value(value.strictLines);
    encoder->EncodeUInt32Value(value.standardSampleLocations);
    encoder->EncodeUInt64Value(value.optimalBufferCopyOffsetAlignment);
    encoder->EncodeUInt64Value(value.optimalBufferCopyRowPitchAlignment);
    encoder->EncodeUInt64Value(value.nonCoherentAtomSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMemoryProperties& value)
{
    encoder->EncodeUInt32Value(value.memoryTypeCount);
    const size_t memoryTypes_count = ParameterEncoder::ClampStaticArrayLength(value.memoryTypeCount, VK_MAX_MEMORY_TYPES, "VkPhysicalDeviceMemoryProperties::memoryTypes");
    EncodeStructArray(encoder, value.memoryTypes, memoryTypes_count);
    encoder->EncodeUInt32Value(value.memoryHeapCount);
    const size_t memoryHeaps_count = ParameterEncoder::ClampStaticArrayLength(value.memoryHeapCount, VK_MAX_MEMORY_HEAPS, "VkPhysicalDeviceMemoryProperties::memoryHeaps");
    EncodeStructArray(encoder, value.memoryHeaps, memoryHeaps_count);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSparseProperties& value)
{
    encoder->EncodeUInt32Value(value.residencyStandard2DBlockShape);
    encoder->EncodeUInt32Value(value.residencyStandard2DMultisampleBlockShape);
    encoder->EncodeUInt32Value(value.residencyStandard3DBlockShape);
    encoder->EncodeUInt32Value(value.residencyAlignedMipSize);
    encoder->EncodeUInt32Value(value.residencyNonResidentStrict);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceProperties& value)
{
    encoder->EncodeUInt32Value(value.apiVersion);
    encoder->EncodeUInt32Value(value.driverVersion);
    encoder->EncodeUInt32Value(value.vendorID);
    encoder->EncodeUInt32Value(value.deviceID);
    encoder->EncodeEnumValue(value.deviceType);
    encoder->EncodeString(value.deviceName);
    encoder->EncodeUInt8Array(value.pipelineCacheUUID, VK_UUID_SIZE);
    EncodeStruct(encoder, value.limits);
    EncodeStruct(encoder, value.sparseProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyProperties& value)
{
    encoder->EncodeFlagsValue(value.queueFlags);
    encoder->EncodeUInt32Value(value.queueCount);
    encoder->EncodeUInt32Value(value.timestampValidBits);
    EncodeStruct(encoder, value.minImageTransferGranularity);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceQueueCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.queueFamilyIndex);
    encoder->EncodeUInt32Value(value.queueCount);
    encoder->EncodeFloatArray(value.pQueuePriorities, value.queueCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.queueCreateInfoCount);
    EncodeStructArray(encoder, value.pQueueCreateInfos, value.queueCreateInfoCount);
    encoder->EncodeUInt32Value(value.enabledLayerCount);
    encoder->EncodeStringArray(value.ppEnabledLayerNames, value.enabledLayerCount);
    encoder->EncodeUInt32Value(value.enabledExtensionCount);
    encoder->EncodeStringArray(value.ppEnabledExtensionNames, value.enabledExtensionCount);
    EncodeStructPtr(encoder, value.pEnabledFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExtensionProperties& value)
{
    encoder->EncodeString(value.extensionName);
    encoder->EncodeUInt32Value(value.specVersion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkLayerProperties& value)
{
    encoder->EncodeString(value.layerName);
    encoder->EncodeUInt32Value(value.specVersion);
    encoder->EncodeUInt32Value(value.implementationVersion);
    encoder->EncodeString(value.description);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubmitInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.waitSemaphoreCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::SemaphoreWrapper>(value.pWaitSemaphores, value.waitSemaphoreCount);
    encoder->EncodeFlagsArray(value.pWaitDstStageMask, value.waitSemaphoreCount);
    encoder->EncodeUInt32Value(value.commandBufferCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::CommandBufferWrapper>(value.pCommandBuffers, value.commandBufferCount);
    encoder->EncodeUInt32Value(value.signalSemaphoreCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::SemaphoreWrapper>(value.pSignalSemaphores, value.signalSemaphoreCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMappedMemoryRange& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryAllocateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.allocationSize);
    encoder->EncodeUInt32Value(value.memoryTypeIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryRequirements& value)
{
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeUInt64Value(value.alignment);
    encoder->EncodeUInt32Value(value.memoryTypeBits);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageSubresource& value)
{
    encoder->EncodeFlagsValue(value.aspectMask);
    encoder->EncodeUInt32Value(value.mipLevel);
    encoder->EncodeUInt32Value(value.arrayLayer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseImageFormatProperties& value)
{
    encoder->EncodeFlagsValue(value.aspectMask);
    EncodeStruct(encoder, value.imageGranularity);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseImageMemoryBind& value)
{
    EncodeStruct(encoder, value.subresource);
    EncodeStruct(encoder, value.offset);
    EncodeStruct(encoder, value.extent);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.memoryOffset);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseImageMemoryBindInfo& value)
{
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    encoder->EncodeUInt32Value(value.bindCount);
    EncodeStructArray(encoder, value.pBinds, value.bindCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseImageMemoryRequirements& value)
{
    EncodeStruct(encoder, value.formatProperties);
    encoder->EncodeUInt32Value(value.imageMipTailFirstLod);
    encoder->EncodeUInt64Value(value.imageMipTailSize);
    encoder->EncodeUInt64Value(value.imageMipTailOffset);
    encoder->EncodeUInt64Value(value.imageMipTailStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseMemoryBind& value)
{
    encoder->EncodeUInt64Value(value.resourceOffset);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.memoryOffset);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseBufferMemoryBindInfo& value)
{
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeUInt32Value(value.bindCount);
    EncodeStructArray(encoder, value.pBinds, value.bindCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseImageOpaqueMemoryBindInfo& value)
{
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    encoder->EncodeUInt32Value(value.bindCount);
    EncodeStructArray(encoder, value.pBinds, value.bindCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindSparseInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.waitSemaphoreCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::SemaphoreWrapper>(value.pWaitSemaphores, value.waitSemaphoreCount);
    encoder->EncodeUInt32Value(value.bufferBindCount);
    EncodeStructArray(encoder, value.pBufferBinds, value.bufferBindCount);
    encoder->EncodeUInt32Value(value.imageOpaqueBindCount);
    EncodeStructArray(encoder, value.pImageOpaqueBinds, value.imageOpaqueBindCount);
    encoder->EncodeUInt32Value(value.imageBindCount);
    EncodeStructArray(encoder, value.pImageBinds, value.imageBindCount);
    encoder->EncodeUInt32Value(value.signalSemaphoreCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::SemaphoreWrapper>(value.pSignalSemaphores, value.signalSemaphoreCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFenceCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSemaphoreCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueryPoolCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.queryType);
    encoder->EncodeUInt32Value(value.queryCount);
    encoder->EncodeFlagsValue(value.pipelineStatistics);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeFlagsValue(value.usage);
    encoder->EncodeEnumValue(value.sharingMode);
    encoder->EncodeUInt32Value(value.queueFamilyIndexCount);
    encoder->EncodeUInt32Array(value.pQueueFamilyIndices, value.queueFamilyIndexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.imageType);
    encoder->EncodeEnumValue(value.format);
    EncodeStruct(encoder, value.extent);
    encoder->EncodeUInt32Value(value.mipLevels);
    encoder->EncodeUInt32Value(value.arrayLayers);
    encoder->EncodeEnumValue(value.samples);
    encoder->EncodeEnumValue(value.tiling);
    encoder->EncodeFlagsValue(value.usage);
    encoder->EncodeEnumValue(value.sharingMode);
    encoder->EncodeUInt32Value(value.queueFamilyIndexCount);
    encoder->EncodeUInt32Array(value.pQueueFamilyIndices, value.queueFamilyIndexCount);
    encoder->EncodeEnumValue(value.initialLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubresourceLayout& value)
{
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeUInt64Value(value.rowPitch);
    encoder->EncodeUInt64Value(value.arrayPitch);
    encoder->EncodeUInt64Value(value.depthPitch);
}

void EncodeStruct(ParameterEncoder* encoder, const VkComponentMapping& value)
{
    encoder->EncodeEnumValue(value.r);
    encoder->EncodeEnumValue(value.g);
    encoder->EncodeEnumValue(value.b);
    encoder->EncodeEnumValue(value.a);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageSubresourceRange& value)
{
    encoder->EncodeFlagsValue(value.aspectMask);
    encoder->EncodeUInt32Value(value.baseMipLevel);
    encoder->EncodeUInt32Value(value.levelCount);
    encoder->EncodeUInt32Value(value.baseArrayLayer);
    encoder->EncodeUInt32Value(value.layerCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    encoder->EncodeEnumValue(value.viewType);
    encoder->EncodeEnumValue(value.format);
    EncodeStruct(encoder, value.components);
    EncodeStruct(encoder, value.subresourceRange);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandPoolCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.queueFamilyIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferAllocateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::CommandPoolWrapper>(value.commandPool);
    encoder->EncodeEnumValue(value.level);
    encoder->EncodeUInt32Value(value.commandBufferCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferInheritanceInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::RenderPassWrapper>(value.renderPass);
    encoder->EncodeUInt32Value(value.subpass);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::FramebufferWrapper>(value.framebuffer);
    encoder->EncodeUInt32Value(value.occlusionQueryEnable);
    encoder->EncodeFlagsValue(value.queryFlags);
    encoder->EncodeFlagsValue(value.pipelineStatistics);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferBeginInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    EncodeStructPtr(encoder, value.pInheritanceInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferCopy& value)
{
    encoder->EncodeUInt64Value(value.srcOffset);
    encoder->EncodeUInt64Value(value.dstOffset);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageSubresourceLayers& value)
{
    encoder->EncodeFlagsValue(value.aspectMask);
    encoder->EncodeUInt32Value(value.mipLevel);
    encoder->EncodeUInt32Value(value.baseArrayLayer);
    encoder->EncodeUInt32Value(value.layerCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferImageCopy& value)
{
    encoder->EncodeUInt64Value(value.bufferOffset);
    encoder->EncodeUInt32Value(value.bufferRowLength);
    encoder->EncodeUInt32Value(value.bufferImageHeight);
    EncodeStruct(encoder, value.imageSubresource);
    EncodeStruct(encoder, value.imageOffset);
    EncodeStruct(encoder, value.imageExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageCopy& value)
{
    EncodeStruct(encoder, value.srcSubresource);
    EncodeStruct(encoder, value.srcOffset);
    EncodeStruct(encoder, value.dstSubresource);
    EncodeStruct(encoder, value.dstOffset);
    EncodeStruct(encoder, value.extent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferMemoryBarrier& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.srcAccessMask);
    encoder->EncodeFlagsValue(value.dstAccessMask);
    encoder->EncodeUInt32Value(value.srcQueueFamilyIndex);
    encoder->EncodeUInt32Value(value.dstQueueFamilyIndex);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageMemoryBarrier& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.srcAccessMask);
    encoder->EncodeFlagsValue(value.dstAccessMask);
    encoder->EncodeEnumValue(value.oldLayout);
    encoder->EncodeEnumValue(value.newLayout);
    encoder->EncodeUInt32Value(value.srcQueueFamilyIndex);
    encoder->EncodeUInt32Value(value.dstQueueFamilyIndex);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    EncodeStruct(encoder, value.subresourceRange);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryBarrier& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.srcAccessMask);
    encoder->EncodeFlagsValue(value.dstAccessMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDispatchIndirectCommand& value)
{
    encoder->EncodeUInt32Value(value.x);
    encoder->EncodeUInt32Value(value.y);
    encoder->EncodeUInt32Value(value.z);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCacheHeaderVersionOne& value)
{
    encoder->EncodeUInt32Value(value.headerSize);
    encoder->EncodeEnumValue(value.headerVersion);
    encoder->EncodeUInt32Value(value.vendorID);
    encoder->EncodeUInt32Value(value.deviceID);
    encoder->EncodeUInt8Array(value.pipelineCacheUUID, VK_UUID_SIZE);
}

void EncodeStruct(ParameterEncoder* encoder, const VkEventCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferViewCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.range);
}

void EncodeStruct(ParameterEncoder* encoder, const VkShaderModuleCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeSizeTValue(value.codeSize);
    encoder->EncodeUInt32Array(value.pCode, value.codeSize / 4);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCacheCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeSizeTValue(value.initialDataSize);
    encoder->EncodeVoidArray(value.pInitialData, value.initialDataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSpecializationMapEntry& value)
{
    encoder->EncodeUInt32Value(value.constantID);
    encoder->EncodeUInt32Value(value.offset);
    encoder->EncodeSizeTValue(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSpecializationInfo& value)
{
    encoder->EncodeUInt32Value(value.mapEntryCount);
    EncodeStructArray(encoder, value.pMapEntries, value.mapEntryCount);
    encoder->EncodeSizeTValue(value.dataSize);
    encoder->EncodeVoidArray(value.pData, value.dataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineShaderStageCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.stage);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ShaderModuleWrapper>(value.module);
    encoder->EncodeString(value.pName);
    EncodeStructPtr(encoder, value.pSpecializationInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkComputePipelineCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    EncodeStruct(encoder, value.stage);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.basePipelineHandle);
    encoder->EncodeInt32Value(value.basePipelineIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPushConstantRange& value)
{
    encoder->EncodeFlagsValue(value.stageFlags);
    encoder->EncodeUInt32Value(value.offset);
    encoder->EncodeUInt32Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineLayoutCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.setLayoutCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DescriptorSetLayoutWrapper>(value.pSetLayouts, value.setLayoutCount);
    encoder->EncodeUInt32Value(value.pushConstantRangeCount);
    EncodeStructArray(encoder, value.pPushConstantRanges, value.pushConstantRangeCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.magFilter);
    encoder->EncodeEnumValue(value.minFilter);
    encoder->EncodeEnumValue(value.mipmapMode);
    encoder->EncodeEnumValue(value.addressModeU);
    encoder->EncodeEnumValue(value.addressModeV);
    encoder->EncodeEnumValue(value.addressModeW);
    encoder->EncodeFloatValue(value.mipLodBias);
    encoder->EncodeUInt32Value(value.anisotropyEnable);
    encoder->EncodeFloatValue(value.maxAnisotropy);
    encoder->EncodeUInt32Value(value.compareEnable);
    encoder->EncodeEnumValue(value.compareOp);
    encoder->EncodeFloatValue(value.minLod);
    encoder->EncodeFloatValue(value.maxLod);
    encoder->EncodeEnumValue(value.borderColor);
    encoder->EncodeUInt32Value(value.unnormalizedCoordinates);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyDescriptorSet& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DescriptorSetWrapper>(value.srcSet);
    encoder->EncodeUInt32Value(value.srcBinding);
    encoder->EncodeUInt32Value(value.srcArrayElement);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DescriptorSetWrapper>(value.dstSet);
    encoder->EncodeUInt32Value(value.dstBinding);
    encoder->EncodeUInt32Value(value.dstArrayElement);
    encoder->EncodeUInt32Value(value.descriptorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorBufferInfo& value)
{
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.range);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorPoolSize& value)
{
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt32Value(value.descriptorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorPoolCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.maxSets);
    encoder->EncodeUInt32Value(value.poolSizeCount);
    EncodeStructArray(encoder, value.pPoolSizes, value.poolSizeCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetAllocateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DescriptorPoolWrapper>(value.descriptorPool);
    encoder->EncodeUInt32Value(value.descriptorSetCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DescriptorSetLayoutWrapper>(value.pSetLayouts, value.descriptorSetCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetLayoutBinding& value)
{
    encoder->EncodeUInt32Value(value.binding);
    encoder->EncodeEnumValue(value.descriptorType);
    encoder->EncodeUInt32Value(value.descriptorCount);
    encoder->EncodeFlagsValue(value.stageFlags);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::SamplerWrapper>(value.pImmutableSamplers, value.descriptorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetLayoutCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.bindingCount);
    EncodeStructArray(encoder, value.pBindings, value.bindingCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrawIndexedIndirectCommand& value)
{
    encoder->EncodeUInt32Value(value.indexCount);
    encoder->EncodeUInt32Value(value.instanceCount);
    encoder->EncodeUInt32Value(value.firstIndex);
    encoder->EncodeInt32Value(value.vertexOffset);
    encoder->EncodeUInt32Value(value.firstInstance);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrawIndirectCommand& value)
{
    encoder->EncodeUInt32Value(value.vertexCount);
    encoder->EncodeUInt32Value(value.instanceCount);
    encoder->EncodeUInt32Value(value.firstVertex);
    encoder->EncodeUInt32Value(value.firstInstance);
}

void EncodeStruct(ParameterEncoder* encoder, const VkStencilOpState& value)
{
    encoder->EncodeEnumValue(value.failOp);
    encoder->EncodeEnumValue(value.passOp);
    encoder->EncodeEnumValue(value.depthFailOp);
    encoder->EncodeEnumValue(value.compareOp);
    encoder->EncodeUInt32Value(value.compareMask);
    encoder->EncodeUInt32Value(value.writeMask);
    encoder->EncodeUInt32Value(value.reference);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVertexInputAttributeDescription& value)
{
    encoder->EncodeUInt32Value(value.location);
    encoder->EncodeUInt32Value(value.binding);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeUInt32Value(value.offset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVertexInputBindingDescription& value)
{
    encoder->EncodeUInt32Value(value.binding);
    encoder->EncodeUInt32Value(value.stride);
    encoder->EncodeEnumValue(value.inputRate);
}

void EncodeStruct(ParameterEncoder* encoder, const VkViewport& value)
{
    encoder->EncodeFloatValue(value.x);
    encoder->EncodeFloatValue(value.y);
    encoder->EncodeFloatValue(value.width);
    encoder->EncodeFloatValue(value.height);
    encoder->EncodeFloatValue(value.minDepth);
    encoder->EncodeFloatValue(value.maxDepth);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineColorBlendAttachmentState& value)
{
    encoder->EncodeUInt32Value(value.blendEnable);
    encoder->EncodeEnumValue(value.srcColorBlendFactor);
    encoder->EncodeEnumValue(value.dstColorBlendFactor);
    encoder->EncodeEnumValue(value.colorBlendOp);
    encoder->EncodeEnumValue(value.srcAlphaBlendFactor);
    encoder->EncodeEnumValue(value.dstAlphaBlendFactor);
    encoder->EncodeEnumValue(value.alphaBlendOp);
    encoder->EncodeFlagsValue(value.colorWriteMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineColorBlendStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.logicOpEnable);
    encoder->EncodeEnumValue(value.logicOp);
    encoder->EncodeUInt32Value(value.attachmentCount);
    EncodeStructArray(encoder, value.pAttachments, value.attachmentCount);
    encoder->EncodeFloatArray(value.blendConstants, 4);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineDepthStencilStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.depthTestEnable);
    encoder->EncodeUInt32Value(value.depthWriteEnable);
    encoder->EncodeEnumValue(value.depthCompareOp);
    encoder->EncodeUInt32Value(value.depthBoundsTestEnable);
    encoder->EncodeUInt32Value(value.stencilTestEnable);
    EncodeStruct(encoder, value.front);
    EncodeStruct(encoder, value.back);
    encoder->EncodeFloatValue(value.minDepthBounds);
    encoder->EncodeFloatValue(value.maxDepthBounds);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineDynamicStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.dynamicStateCount);
    encoder->EncodeEnumArray(value.pDynamicStates, value.dynamicStateCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineInputAssemblyStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.topology);
    encoder->EncodeUInt32Value(value.primitiveRestartEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineMultisampleStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.rasterizationSamples);
    encoder->EncodeUInt32Value(value.sampleShadingEnable);
    encoder->EncodeFloatValue(value.minSampleShading);
    encoder->EncodeUInt32Array(value.pSampleMask, (value.rasterizationSamples + 31) / 32);
    encoder->EncodeUInt32Value(value.alphaToCoverageEnable);
    encoder->EncodeUInt32Value(value.alphaToOneEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRasterizationStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.depthClampEnable);
    encoder->EncodeUInt32Value(value.rasterizerDiscardEnable);
    encoder->EncodeEnumValue(value.polygonMode);
    encoder->EncodeFlagsValue(value.cullMode);
    encoder->EncodeEnumValue(value.frontFace);
    encoder->EncodeUInt32Value(value.depthBiasEnable);
    encoder->EncodeFloatValue(value.depthBiasConstantFactor);
    encoder->EncodeFloatValue(value.depthBiasClamp);
    encoder->EncodeFloatValue(value.depthBiasSlopeFactor);
    encoder->EncodeFloatValue(value.lineWidth);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineTessellationStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.patchControlPoints);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineVertexInputStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.vertexBindingDescriptionCount);
    EncodeStructArray(encoder, value.pVertexBindingDescriptions, value.vertexBindingDescriptionCount);
    encoder->EncodeUInt32Value(value.vertexAttributeDescriptionCount);
    EncodeStructArray(encoder, value.pVertexAttributeDescriptions, value.vertexAttributeDescriptionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineViewportStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.viewportCount);
    EncodeStructArray(encoder, value.pViewports, value.viewportCount);
    encoder->EncodeUInt32Value(value.scissorCount);
    EncodeStructArray(encoder, value.pScissors, value.scissorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGraphicsPipelineCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.stageCount);
    EncodeStructArray(encoder, value.pStages, value.stageCount);
    EncodeStructPtr(encoder, value.pVertexInputState);
    EncodeStructPtr(encoder, value.pInputAssemblyState);
    EncodeStructPtr(encoder, value.pTessellationState);
    EncodeStructPtr(encoder, value.pViewportState);
    EncodeStructPtr(encoder, value.pRasterizationState);
    EncodeStructPtr(encoder, value.pMultisampleState);
    EncodeStructPtr(encoder, value.pDepthStencilState);
    EncodeStructPtr(encoder, value.pColorBlendState);
    EncodeStructPtr(encoder, value.pDynamicState);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::RenderPassWrapper>(value.renderPass);
    encoder->EncodeUInt32Value(value.subpass);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.basePipelineHandle);
    encoder->EncodeInt32Value(value.basePipelineIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentDescription& value)
{
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeEnumValue(value.samples);
    encoder->EncodeEnumValue(value.loadOp);
    encoder->EncodeEnumValue(value.storeOp);
    encoder->EncodeEnumValue(value.stencilLoadOp);
    encoder->EncodeEnumValue(value.stencilStoreOp);
    encoder->EncodeEnumValue(value.initialLayout);
    encoder->EncodeEnumValue(value.finalLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentReference& value)
{
    encoder->EncodeUInt32Value(value.attachment);
    encoder->EncodeEnumValue(value.layout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFramebufferCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::RenderPassWrapper>(value.renderPass);
    encoder->EncodeUInt32Value(value.attachmentCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::ImageViewWrapper>(value.pAttachments, value.attachmentCount);
    encoder->EncodeUInt32Value(value.width);
    encoder->EncodeUInt32Value(value.height);
    encoder->EncodeUInt32Value(value.layers);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassDependency& value)
{
    encoder->EncodeUInt32Value(value.srcSubpass);
    encoder->EncodeUInt32Value(value.dstSubpass);
    encoder->EncodeFlagsValue(value.srcStageMask);
    encoder->EncodeFlagsValue(value.dstStageMask);
    encoder->EncodeFlagsValue(value.srcAccessMask);
    encoder->EncodeFlagsValue(value.dstAccessMask);
    encoder->EncodeFlagsValue(value.dependencyFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassDescription& value)
{
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.pipelineBindPoint);
    encoder->EncodeUInt32Value(value.inputAttachmentCount);
    EncodeStructArray(encoder, value.pInputAttachments, value.inputAttachmentCount);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    EncodeStructArray(encoder, value.pColorAttachments, value.colorAttachmentCount);
    EncodeStructArray(encoder, value.pResolveAttachments, value.colorAttachmentCount);
    EncodeStructPtr(encoder, value.pDepthStencilAttachment);
    encoder->EncodeUInt32Value(value.preserveAttachmentCount);
    encoder->EncodeUInt32Array(value.pPreserveAttachments, value.preserveAttachmentCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.attachmentCount);
    EncodeStructArray(encoder, value.pAttachments, value.attachmentCount);
    encoder->EncodeUInt32Value(value.subpassCount);
    EncodeStructArray(encoder, value.pSubpasses, value.subpassCount);
    encoder->EncodeUInt32Value(value.dependencyCount);
    EncodeStructArray(encoder, value.pDependencies, value.dependencyCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkClearDepthStencilValue& value)
{
    encoder->EncodeFloatValue(value.depth);
    encoder->EncodeUInt32Value(value.stencil);
}

void EncodeStruct(ParameterEncoder* encoder, const VkClearRect& value)
{
    EncodeStruct(encoder, value.rect);
    encoder->EncodeUInt32Value(value.baseArrayLayer);
    encoder->EncodeUInt32Value(value.layerCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkClearAttachment& value)
{
    encoder->EncodeFlagsValue(value.aspectMask);
    encoder->EncodeUInt32Value(value.colorAttachment);
    EncodeStruct(encoder, value.clearValue);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageBlit& value)
{
    EncodeStruct(encoder, value.srcSubresource);
    EncodeStructArray(encoder, value.srcOffsets, 2);
    EncodeStruct(encoder, value.dstSubresource);
    EncodeStructArray(encoder, value.dstOffsets, 2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageResolve& value)
{
    EncodeStruct(encoder, value.srcSubresource);
    EncodeStruct(encoder, value.srcOffset);
    EncodeStruct(encoder, value.dstSubresource);
    EncodeStruct(encoder, value.dstOffset);
    EncodeStruct(encoder, value.extent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassBeginInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::RenderPassWrapper>(value.renderPass);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::FramebufferWrapper>(value.framebuffer);
    EncodeStruct(encoder, value.renderArea);
    encoder->EncodeUInt32Value(value.clearValueCount);
    EncodeStructArray(encoder, value.pClearValues, value.clearValueCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindBufferMemoryInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.memoryOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindImageMemoryInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.memoryOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryDedicatedRequirements& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.prefersDedicatedAllocation);
    encoder->EncodeUInt32Value(value.requiresDedicatedAllocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryDedicatedAllocateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryAllocateFlagsInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.deviceMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceGroupCommandBufferBeginInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceGroupSubmitInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.waitSemaphoreCount);
    encoder->EncodeUInt32Array(value.pWaitSemaphoreDeviceIndices, value.waitSemaphoreCount);
    encoder->EncodeUInt32Value(value.commandBufferCount);
    encoder->EncodeUInt32Array(value.pCommandBufferDeviceMasks, value.commandBufferCount);
    encoder->EncodeUInt32Value(value.signalSemaphoreCount);
    encoder->EncodeUInt32Array(value.pSignalSemaphoreDeviceIndices, value.signalSemaphoreCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceGroupBindSparseInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.resourceDeviceIndex);
    encoder->EncodeUInt32Value(value.memoryDeviceIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindBufferMemoryDeviceGroupInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceIndexCount);
    encoder->EncodeUInt32Array(value.pDeviceIndices, value.deviceIndexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindImageMemoryDeviceGroupInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceIndexCount);
    encoder->EncodeUInt32Array(value.pDeviceIndices, value.deviceIndexCount);
    encoder->EncodeUInt32Value(value.splitInstanceBindRegionCount);
    EncodeStructArray(encoder, value.pSplitInstanceBindRegions, value.splitInstanceBindRegionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceGroupProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.physicalDeviceCount);
    const size_t physicalDevices_count = ParameterEncoder::ClampStaticArrayLength(value.physicalDeviceCount, VK_MAX_DEVICE_GROUP_SIZE, "VkPhysicalDeviceGroupProperties::physicalDevices");
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::PhysicalDeviceWrapper>(value.physicalDevices, physicalDevices_count);
    encoder->EncodeUInt32Value(value.subsetAllocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceGroupDeviceCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.physicalDeviceCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::PhysicalDeviceWrapper>(value.pPhysicalDevices, value.physicalDeviceCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferMemoryRequirementsInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageMemoryRequirementsInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageSparseMemoryRequirementsInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryRequirements2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.memoryRequirements);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseImageMemoryRequirements2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.memoryRequirements);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFeatures2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.features);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceProperties2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.properties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFormatProperties2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.formatProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageFormatProperties2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.imageFormatProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageFormatInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeEnumValue(value.tiling);
    encoder->EncodeFlagsValue(value.usage);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyProperties2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.queueFamilyProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMemoryProperties2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.memoryProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSparseImageFormatProperties2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.properties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSparseImageFormatInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeEnumValue(value.samples);
    encoder->EncodeFlagsValue(value.usage);
    encoder->EncodeEnumValue(value.tiling);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewUsageCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.usage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceProtectedMemoryFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.protectedMemory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceProtectedMemoryProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.protectedNoFault);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceQueueInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.queueFamilyIndex);
    encoder->EncodeUInt32Value(value.queueIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkProtectedSubmitInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.protectedSubmit);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindImagePlaneMemoryInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.planeAspect);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImagePlaneMemoryRequirementsInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.planeAspect);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalMemoryProperties& value)
{
    encoder->EncodeFlagsValue(value.externalMemoryFeatures);
    encoder->EncodeFlagsValue(value.exportFromImportedHandleTypes);
    encoder->EncodeFlagsValue(value.compatibleHandleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalImageFormatInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalImageFormatProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.externalMemoryProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalBufferInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeFlagsValue(value.usage);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalBufferProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.externalMemoryProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceIDProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt8Array(value.deviceUUID, VK_UUID_SIZE);
    encoder->EncodeUInt8Array(value.driverUUID, VK_UUID_SIZE);
    encoder->EncodeUInt8Array(value.deviceLUID, VK_LUID_SIZE);
    encoder->EncodeUInt32Value(value.deviceNodeMask);
    encoder->EncodeUInt32Value(value.deviceLUIDValid);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalMemoryImageCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalMemoryBufferCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExportMemoryAllocateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalFenceInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalFenceProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.exportFromImportedHandleTypes);
    encoder->EncodeFlagsValue(value.compatibleHandleTypes);
    encoder->EncodeFlagsValue(value.externalFenceFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExportFenceCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExportSemaphoreCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalSemaphoreInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalSemaphoreProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.exportFromImportedHandleTypes);
    encoder->EncodeFlagsValue(value.compatibleHandleTypes);
    encoder->EncodeFlagsValue(value.externalSemaphoreFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSubgroupProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.subgroupSize);
    encoder->EncodeFlagsValue(value.supportedStages);
    encoder->EncodeFlagsValue(value.supportedOperations);
    encoder->EncodeUInt32Value(value.quadOperationsInAllStages);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevice16BitStorageFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.storageBuffer16BitAccess);
    encoder->EncodeUInt32Value(value.uniformAndStorageBuffer16BitAccess);
    encoder->EncodeUInt32Value(value.storagePushConstant16);
    encoder->EncodeUInt32Value(value.storageInputOutput16);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVariablePointersFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.variablePointersStorageBuffer);
    encoder->EncodeUInt32Value(value.variablePointers);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorUpdateTemplateEntry& value)
{
    encoder->EncodeUInt32Value(value.dstBinding);
    encoder->EncodeUInt32Value(value.dstArrayElement);
    encoder->EncodeUInt32Value(value.descriptorCount);
    encoder->EncodeEnumValue(value.descriptorType);
    encoder->EncodeSizeTValue(value.offset);
    encoder->EncodeSizeTValue(value.stride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorUpdateTemplateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.descriptorUpdateEntryCount);
    EncodeStructArray(encoder, value.pDescriptorUpdateEntries, value.descriptorUpdateEntryCount);
    encoder->EncodeEnumValue(value.templateType);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DescriptorSetLayoutWrapper>(value.descriptorSetLayout);
    encoder->EncodeEnumValue(value.pipelineBindPoint);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.pipelineLayout);
    encoder->EncodeUInt32Value(value.set);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance3Properties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxPerSetDescriptors);
    encoder->EncodeUInt64Value(value.maxMemoryAllocationSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetLayoutSupport& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.supported);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerYcbcrConversionCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeEnumValue(value.ycbcrModel);
    encoder->EncodeEnumValue(value.ycbcrRange);
    EncodeStruct(encoder, value.components);
    encoder->EncodeEnumValue(value.xChromaOffset);
    encoder->EncodeEnumValue(value.yChromaOffset);
    encoder->EncodeEnumValue(value.chromaFilter);
    encoder->EncodeUInt32Value(value.forceExplicitReconstruction);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerYcbcrConversionInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SamplerYcbcrConversionWrapper>(value.conversion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSamplerYcbcrConversionFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.samplerYcbcrConversion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerYcbcrConversionImageFormatProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.combinedImageSamplerDescriptorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceGroupRenderPassBeginInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceMask);
    encoder->EncodeUInt32Value(value.deviceRenderAreaCount);
    EncodeStructArray(encoder, value.pDeviceRenderAreas, value.deviceRenderAreaCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePointClippingProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.pointClippingBehavior);
}

void EncodeStruct(ParameterEncoder* encoder, const VkInputAttachmentAspectReference& value)
{
    encoder->EncodeUInt32Value(value.subpass);
    encoder->EncodeUInt32Value(value.inputAttachmentIndex);
    encoder->EncodeFlagsValue(value.aspectMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassInputAttachmentAspectCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.aspectReferenceCount);
    EncodeStructArray(encoder, value.pAspectReferences, value.aspectReferenceCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineTessellationDomainOriginStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.domainOrigin);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassMultiviewCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.subpassCount);
    encoder->EncodeUInt32Array(value.pViewMasks, value.subpassCount);
    encoder->EncodeUInt32Value(value.dependencyCount);
    encoder->EncodeInt32Array(value.pViewOffsets, value.dependencyCount);
    encoder->EncodeUInt32Value(value.correlationMaskCount);
    encoder->EncodeUInt32Array(value.pCorrelationMasks, value.correlationMaskCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultiviewFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multiview);
    encoder->EncodeUInt32Value(value.multiviewGeometryShader);
    encoder->EncodeUInt32Value(value.multiviewTessellationShader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultiviewProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxMultiviewViewCount);
    encoder->EncodeUInt32Value(value.maxMultiviewInstanceIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderDrawParametersFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderDrawParameters);
}

void EncodeStruct(ParameterEncoder* encoder, const VkConformanceVersion& value)
{
    encoder->EncodeUInt8Value(value.major);
    encoder->EncodeUInt8Value(value.minor);
    encoder->EncodeUInt8Value(value.subminor);
    encoder->EncodeUInt8Value(value.patch);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDriverProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.driverID);
    encoder->EncodeString(value.driverName);
    encoder->EncodeString(value.driverInfo);
    EncodeStruct(encoder, value.conformanceVersion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkan11Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.storageBuffer16BitAccess);
    encoder->EncodeUInt32Value(value.uniformAndStorageBuffer16BitAccess);
    encoder->EncodeUInt32Value(value.storagePushConstant16);
    encoder->EncodeUInt32Value(value.storageInputOutput16);
    encoder->EncodeUInt32Value(value.multiview);
    encoder->EncodeUInt32Value(value.multiviewGeometryShader);
    encoder->EncodeUInt32Value(value.multiviewTessellationShader);
    encoder->EncodeUInt32Value(value.variablePointersStorageBuffer);
    encoder->EncodeUInt32Value(value.variablePointers);
    encoder->EncodeUInt32Value(value.protectedMemory);
    encoder->EncodeUInt32Value(value.samplerYcbcrConversion);
    encoder->EncodeUInt32Value(value.shaderDrawParameters);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkan11Properties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt8Array(value.deviceUUID, VK_UUID_SIZE);
    encoder->EncodeUInt8Array(value.driverUUID, VK_UUID_SIZE);
    encoder->EncodeUInt8Array(value.deviceLUID, VK_LUID_SIZE);
    encoder->EncodeUInt32Value(value.deviceNodeMask);
    encoder->EncodeUInt32Value(value.deviceLUIDValid);
    encoder->EncodeUInt32Value(value.subgroupSize);
    encoder->EncodeFlagsValue(value.subgroupSupportedStages);
    encoder->EncodeFlagsValue(value.subgroupSupportedOperations);
    encoder->EncodeUInt32Value(value.subgroupQuadOperationsInAllStages);
    encoder->EncodeEnumValue(value.pointClippingBehavior);
    encoder->EncodeUInt32Value(value.maxMultiviewViewCount);
    encoder->EncodeUInt32Value(value.maxMultiviewInstanceIndex);
    encoder->EncodeUInt32Value(value.protectedNoFault);
    encoder->EncodeUInt32Value(value.maxPerSetDescriptors);
    encoder->EncodeUInt64Value(value.maxMemoryAllocationSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkan12Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.samplerMirrorClampToEdge);
    encoder->EncodeUInt32Value(value.drawIndirectCount);
    encoder->EncodeUInt32Value(value.storageBuffer8BitAccess);
    encoder->EncodeUInt32Value(value.uniformAndStorageBuffer8BitAccess);
    encoder->EncodeUInt32Value(value.storagePushConstant8);
    encoder->EncodeUInt32Value(value.shaderBufferInt64Atomics);
    encoder->EncodeUInt32Value(value.shaderSharedInt64Atomics);
    encoder->EncodeUInt32Value(value.shaderFloat16);
    encoder->EncodeUInt32Value(value.shaderInt8);
    encoder->EncodeUInt32Value(value.descriptorIndexing);
    encoder->EncodeUInt32Value(value.shaderInputAttachmentArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderUniformTexelBufferArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageTexelBufferArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderUniformBufferArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderSampledImageArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageBufferArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageImageArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderInputAttachmentArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderUniformTexelBufferArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageTexelBufferArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.descriptorBindingUniformBufferUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingSampledImageUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingStorageImageUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingStorageBufferUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingUniformTexelBufferUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingStorageTexelBufferUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingUpdateUnusedWhilePending);
    encoder->EncodeUInt32Value(value.descriptorBindingPartiallyBound);
    encoder->EncodeUInt32Value(value.descriptorBindingVariableDescriptorCount);
    encoder->EncodeUInt32Value(value.runtimeDescriptorArray);
    encoder->EncodeUInt32Value(value.samplerFilterMinmax);
    encoder->EncodeUInt32Value(value.scalarBlockLayout);
    encoder->EncodeUInt32Value(value.imagelessFramebuffer);
    encoder->EncodeUInt32Value(value.uniformBufferStandardLayout);
    encoder->EncodeUInt32Value(value.shaderSubgroupExtendedTypes);
    encoder->EncodeUInt32Value(value.separateDepthStencilLayouts);
    encoder->EncodeUInt32Value(value.hostQueryReset);
    encoder->EncodeUInt32Value(value.timelineSemaphore);
    encoder->EncodeUInt32Value(value.bufferDeviceAddress);
    encoder->EncodeUInt32Value(value.bufferDeviceAddressCaptureReplay);
    encoder->EncodeUInt32Value(value.bufferDeviceAddressMultiDevice);
    encoder->EncodeUInt32Value(value.vulkanMemoryModel);
    encoder->EncodeUInt32Value(value.vulkanMemoryModelDeviceScope);
    encoder->EncodeUInt32Value(value.vulkanMemoryModelAvailabilityVisibilityChains);
    encoder->EncodeUInt32Value(value.shaderOutputViewportIndex);
    encoder->EncodeUInt32Value(value.shaderOutputLayer);
    encoder->EncodeUInt32Value(value.subgroupBroadcastDynamicId);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkan12Properties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.driverID);
    encoder->EncodeString(value.driverName);
    encoder->EncodeString(value.driverInfo);
    EncodeStruct(encoder, value.conformanceVersion);
    encoder->EncodeEnumValue(value.denormBehaviorIndependence);
    encoder->EncodeEnumValue(value.roundingModeIndependence);
    encoder->EncodeUInt32Value(value.shaderSignedZeroInfNanPreserveFloat16);
    encoder->EncodeUInt32Value(value.shaderSignedZeroInfNanPreserveFloat32);
    encoder->EncodeUInt32Value(value.shaderSignedZeroInfNanPreserveFloat64);
    encoder->EncodeUInt32Value(value.shaderDenormPreserveFloat16);
    encoder->EncodeUInt32Value(value.shaderDenormPreserveFloat32);
    encoder->EncodeUInt32Value(value.shaderDenormPreserveFloat64);
    encoder->EncodeUInt32Value(value.shaderDenormFlushToZeroFloat16);
    encoder->EncodeUInt32Value(value.shaderDenormFlushToZeroFloat32);
    encoder->EncodeUInt32Value(value.shaderDenormFlushToZeroFloat64);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTEFloat16);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTEFloat32);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTEFloat64);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTZFloat16);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTZFloat32);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTZFloat64);
    encoder->EncodeUInt32Value(value.maxUpdateAfterBindDescriptorsInAllPools);
    encoder->EncodeUInt32Value(value.shaderUniformBufferArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.shaderSampledImageArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.shaderStorageBufferArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.shaderStorageImageArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.shaderInputAttachmentArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.robustBufferAccessUpdateAfterBind);
    encoder->EncodeUInt32Value(value.quadDivergentImplicitLod);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindSamplers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindUniformBuffers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindStorageBuffers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindSampledImages);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindStorageImages);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindInputAttachments);
    encoder->EncodeUInt32Value(value.maxPerStageUpdateAfterBindResources);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindSamplers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindUniformBuffers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindUniformBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindStorageBuffers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindStorageBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindSampledImages);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindStorageImages);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindInputAttachments);
    encoder->EncodeFlagsValue(value.supportedDepthResolveModes);
    encoder->EncodeFlagsValue(value.supportedStencilResolveModes);
    encoder->EncodeUInt32Value(value.independentResolveNone);
    encoder->EncodeUInt32Value(value.independentResolve);
    encoder->EncodeUInt32Value(value.filterMinmaxSingleComponentFormats);
    encoder->EncodeUInt32Value(value.filterMinmaxImageComponentMapping);
    encoder->EncodeUInt64Value(value.maxTimelineSemaphoreValueDifference);
    encoder->EncodeFlagsValue(value.framebufferIntegerColorSampleCounts);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageFormatListCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.viewFormatCount);
    encoder->EncodeEnumArray(value.pViewFormats, value.viewFormatCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkanMemoryModelFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.vulkanMemoryModel);
    encoder->EncodeUInt32Value(value.vulkanMemoryModelDeviceScope);
    encoder->EncodeUInt32Value(value.vulkanMemoryModelAvailabilityVisibilityChains);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceHostQueryResetFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hostQueryReset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTimelineSemaphoreFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.timelineSemaphore);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTimelineSemaphoreProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.maxTimelineSemaphoreValueDifference);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSemaphoreTypeCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.semaphoreType);
    encoder->EncodeUInt64Value(value.initialValue);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTimelineSemaphoreSubmitInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.waitSemaphoreValueCount);
    encoder->EncodeUInt64Array(value.pWaitSemaphoreValues, value.waitSemaphoreValueCount);
    encoder->EncodeUInt32Value(value.signalSemaphoreValueCount);
    encoder->EncodeUInt64Array(value.pSignalSemaphoreValues, value.signalSemaphoreValueCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSemaphoreWaitInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.semaphoreCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::SemaphoreWrapper>(value.pSemaphores, value.semaphoreCount);
    encoder->EncodeUInt64Array(value.pValues, value.semaphoreCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSemaphoreSignalInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeUInt64Value(value.value);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceBufferDeviceAddressFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.bufferDeviceAddress);
    encoder->EncodeUInt32Value(value.bufferDeviceAddressCaptureReplay);
    encoder->EncodeUInt32Value(value.bufferDeviceAddressMultiDevice);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferDeviceAddressInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferOpaqueCaptureAddressCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.opaqueCaptureAddress);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryOpaqueCaptureAddressAllocateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.opaqueCaptureAddress);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceMemoryOpaqueCaptureAddressInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevice8BitStorageFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.storageBuffer8BitAccess);
    encoder->EncodeUInt32Value(value.uniformAndStorageBuffer8BitAccess);
    encoder->EncodeUInt32Value(value.storagePushConstant8);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderAtomicInt64Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderBufferInt64Atomics);
    encoder->EncodeUInt32Value(value.shaderSharedInt64Atomics);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderFloat16Int8Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderFloat16);
    encoder->EncodeUInt32Value(value.shaderInt8);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFloatControlsProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.denormBehaviorIndependence);
    encoder->EncodeEnumValue(value.roundingModeIndependence);
    encoder->EncodeUInt32Value(value.shaderSignedZeroInfNanPreserveFloat16);
    encoder->EncodeUInt32Value(value.shaderSignedZeroInfNanPreserveFloat32);
    encoder->EncodeUInt32Value(value.shaderSignedZeroInfNanPreserveFloat64);
    encoder->EncodeUInt32Value(value.shaderDenormPreserveFloat16);
    encoder->EncodeUInt32Value(value.shaderDenormPreserveFloat32);
    encoder->EncodeUInt32Value(value.shaderDenormPreserveFloat64);
    encoder->EncodeUInt32Value(value.shaderDenormFlushToZeroFloat16);
    encoder->EncodeUInt32Value(value.shaderDenormFlushToZeroFloat32);
    encoder->EncodeUInt32Value(value.shaderDenormFlushToZeroFloat64);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTEFloat16);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTEFloat32);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTEFloat64);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTZFloat16);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTZFloat32);
    encoder->EncodeUInt32Value(value.shaderRoundingModeRTZFloat64);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetLayoutBindingFlagsCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.bindingCount);
    encoder->EncodeFlagsArray(value.pBindingFlags, value.bindingCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorIndexingFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderInputAttachmentArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderUniformTexelBufferArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageTexelBufferArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderUniformBufferArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderSampledImageArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageBufferArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageImageArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderInputAttachmentArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderUniformTexelBufferArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageTexelBufferArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.descriptorBindingUniformBufferUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingSampledImageUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingStorageImageUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingStorageBufferUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingUniformTexelBufferUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingStorageTexelBufferUpdateAfterBind);
    encoder->EncodeUInt32Value(value.descriptorBindingUpdateUnusedWhilePending);
    encoder->EncodeUInt32Value(value.descriptorBindingPartiallyBound);
    encoder->EncodeUInt32Value(value.descriptorBindingVariableDescriptorCount);
    encoder->EncodeUInt32Value(value.runtimeDescriptorArray);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorIndexingProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxUpdateAfterBindDescriptorsInAllPools);
    encoder->EncodeUInt32Value(value.shaderUniformBufferArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.shaderSampledImageArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.shaderStorageBufferArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.shaderStorageImageArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.shaderInputAttachmentArrayNonUniformIndexingNative);
    encoder->EncodeUInt32Value(value.robustBufferAccessUpdateAfterBind);
    encoder->EncodeUInt32Value(value.quadDivergentImplicitLod);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindSamplers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindUniformBuffers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindStorageBuffers);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindSampledImages);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindStorageImages);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindInputAttachments);
    encoder->EncodeUInt32Value(value.maxPerStageUpdateAfterBindResources);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindSamplers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindUniformBuffers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindUniformBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindStorageBuffers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindStorageBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindSampledImages);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindStorageImages);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindInputAttachments);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetVariableDescriptorCountAllocateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.descriptorSetCount);
    encoder->EncodeUInt32Array(value.pDescriptorCounts, value.descriptorSetCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetVariableDescriptorCountLayoutSupport& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxVariableDescriptorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceScalarBlockLayoutFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.scalarBlockLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerReductionModeCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.reductionMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSamplerFilterMinmaxProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.filterMinmaxSingleComponentFormats);
    encoder->EncodeUInt32Value(value.filterMinmaxImageComponentMapping);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceUniformBufferStandardLayoutFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.uniformBufferStandardLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderSubgroupExtendedTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentDescription2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeEnumValue(value.samples);
    encoder->EncodeEnumValue(value.loadOp);
    encoder->EncodeEnumValue(value.storeOp);
    encoder->EncodeEnumValue(value.stencilLoadOp);
    encoder->EncodeEnumValue(value.stencilStoreOp);
    encoder->EncodeEnumValue(value.initialLayout);
    encoder->EncodeEnumValue(value.finalLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentReference2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.attachment);
    encoder->EncodeEnumValue(value.layout);
    encoder->EncodeFlagsValue(value.aspectMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassDescription2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.pipelineBindPoint);
    encoder->EncodeUInt32Value(value.viewMask);
    encoder->EncodeUInt32Value(value.inputAttachmentCount);
    EncodeStructArray(encoder, value.pInputAttachments, value.inputAttachmentCount);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    EncodeStructArray(encoder, value.pColorAttachments, value.colorAttachmentCount);
    EncodeStructArray(encoder, value.pResolveAttachments, value.colorAttachmentCount);
    EncodeStructPtr(encoder, value.pDepthStencilAttachment);
    encoder->EncodeUInt32Value(value.preserveAttachmentCount);
    encoder->EncodeUInt32Array(value.pPreserveAttachments, value.preserveAttachmentCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassDependency2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.srcSubpass);
    encoder->EncodeUInt32Value(value.dstSubpass);
    encoder->EncodeFlagsValue(value.srcStageMask);
    encoder->EncodeFlagsValue(value.dstStageMask);
    encoder->EncodeFlagsValue(value.srcAccessMask);
    encoder->EncodeFlagsValue(value.dstAccessMask);
    encoder->EncodeFlagsValue(value.dependencyFlags);
    encoder->EncodeInt32Value(value.viewOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassBeginInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.contents);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassEndInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassCreateInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.attachmentCount);
    EncodeStructArray(encoder, value.pAttachments, value.attachmentCount);
    encoder->EncodeUInt32Value(value.subpassCount);
    EncodeStructArray(encoder, value.pSubpasses, value.subpassCount);
    encoder->EncodeUInt32Value(value.dependencyCount);
    EncodeStructArray(encoder, value.pDependencies, value.dependencyCount);
    encoder->EncodeUInt32Value(value.correlatedViewMaskCount);
    encoder->EncodeUInt32Array(value.pCorrelatedViewMasks, value.correlatedViewMaskCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassDescriptionDepthStencilResolve& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.depthResolveMode);
    encoder->EncodeEnumValue(value.stencilResolveMode);
    EncodeStructPtr(encoder, value.pDepthStencilResolveAttachment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDepthStencilResolveProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.supportedDepthResolveModes);
    encoder->EncodeFlagsValue(value.supportedStencilResolveModes);
    encoder->EncodeUInt32Value(value.independentResolveNone);
    encoder->EncodeUInt32Value(value.independentResolve);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageStencilUsageCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.stencilUsage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImagelessFramebufferFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.imagelessFramebuffer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFramebufferAttachmentImageInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeFlagsValue(value.usage);
    encoder->EncodeUInt32Value(value.width);
    encoder->EncodeUInt32Value(value.height);
    encoder->EncodeUInt32Value(value.layerCount);
    encoder->EncodeUInt32Value(value.viewFormatCount);
    encoder->EncodeEnumArray(value.pViewFormats, value.viewFormatCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassAttachmentBeginInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.attachmentCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::ImageViewWrapper>(value.pAttachments, value.attachmentCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFramebufferAttachmentsCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.attachmentImageInfoCount);
    EncodeStructArray(encoder, value.pAttachmentImageInfos, value.attachmentImageInfoCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.separateDepthStencilLayouts);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentReferenceStencilLayout& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stencilLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentDescriptionStencilLayout& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stencilInitialLayout);
    encoder->EncodeEnumValue(value.stencilFinalLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkan13Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.robustImageAccess);
    encoder->EncodeUInt32Value(value.inlineUniformBlock);
    encoder->EncodeUInt32Value(value.descriptorBindingInlineUniformBlockUpdateAfterBind);
    encoder->EncodeUInt32Value(value.pipelineCreationCacheControl);
    encoder->EncodeUInt32Value(value.privateData);
    encoder->EncodeUInt32Value(value.shaderDemoteToHelperInvocation);
    encoder->EncodeUInt32Value(value.shaderTerminateInvocation);
    encoder->EncodeUInt32Value(value.subgroupSizeControl);
    encoder->EncodeUInt32Value(value.computeFullSubgroups);
    encoder->EncodeUInt32Value(value.synchronization2);
    encoder->EncodeUInt32Value(value.textureCompressionASTC_HDR);
    encoder->EncodeUInt32Value(value.shaderZeroInitializeWorkgroupMemory);
    encoder->EncodeUInt32Value(value.dynamicRendering);
    encoder->EncodeUInt32Value(value.shaderIntegerDotProduct);
    encoder->EncodeUInt32Value(value.maintenance4);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkan13Properties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.minSubgroupSize);
    encoder->EncodeUInt32Value(value.maxSubgroupSize);
    encoder->EncodeUInt32Value(value.maxComputeWorkgroupSubgroups);
    encoder->EncodeFlagsValue(value.requiredSubgroupSizeStages);
    encoder->EncodeUInt32Value(value.maxInlineUniformBlockSize);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorInlineUniformBlocks);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindInlineUniformBlocks);
    encoder->EncodeUInt32Value(value.maxDescriptorSetInlineUniformBlocks);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindInlineUniformBlocks);
    encoder->EncodeUInt32Value(value.maxInlineUniformTotalSize);
    encoder->EncodeUInt32Value(value.integerDotProduct8BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct8BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct8BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct4x8BitPackedUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct4x8BitPackedSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct4x8BitPackedMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct16BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct16BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct16BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct32BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct32BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct32BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct64BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct64BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct64BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating8BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating8BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating8BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating4x8BitPackedUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating4x8BitPackedSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating4x8BitPackedMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating16BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating16BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating16BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating32BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating32BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating32BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating64BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating64BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating64BitMixedSignednessAccelerated);
    encoder->EncodeUInt64Value(value.storageTexelBufferOffsetAlignmentBytes);
    encoder->EncodeUInt32Value(value.storageTexelBufferOffsetSingleTexelAlignment);
    encoder->EncodeUInt64Value(value.uniformTexelBufferOffsetAlignmentBytes);
    encoder->EncodeUInt32Value(value.uniformTexelBufferOffsetSingleTexelAlignment);
    encoder->EncodeUInt64Value(value.maxBufferSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceToolProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeString(value.name);
    encoder->EncodeString(value.version);
    encoder->EncodeFlagsValue(value.purposes);
    encoder->EncodeString(value.description);
    encoder->EncodeString(value.layer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePrivateDataFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.privateData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDevicePrivateDataCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.privateDataSlotRequestCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPrivateDataSlotCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryBarrier2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.srcStageMask);
    encoder->EncodeFlags64Value(value.srcAccessMask);
    encoder->EncodeFlags64Value(value.dstStageMask);
    encoder->EncodeFlags64Value(value.dstAccessMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferMemoryBarrier2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.srcStageMask);
    encoder->EncodeFlags64Value(value.srcAccessMask);
    encoder->EncodeFlags64Value(value.dstStageMask);
    encoder->EncodeFlags64Value(value.dstAccessMask);
    encoder->EncodeUInt32Value(value.srcQueueFamilyIndex);
    encoder->EncodeUInt32Value(value.dstQueueFamilyIndex);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageMemoryBarrier2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.srcStageMask);
    encoder->EncodeFlags64Value(value.srcAccessMask);
    encoder->EncodeFlags64Value(value.dstStageMask);
    encoder->EncodeFlags64Value(value.dstAccessMask);
    encoder->EncodeEnumValue(value.oldLayout);
    encoder->EncodeEnumValue(value.newLayout);
    encoder->EncodeUInt32Value(value.srcQueueFamilyIndex);
    encoder->EncodeUInt32Value(value.dstQueueFamilyIndex);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    EncodeStruct(encoder, value.subresourceRange);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDependencyInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.dependencyFlags);
    encoder->EncodeUInt32Value(value.memoryBarrierCount);
    EncodeStructArray(encoder, value.pMemoryBarriers, value.memoryBarrierCount);
    encoder->EncodeUInt32Value(value.bufferMemoryBarrierCount);
    EncodeStructArray(encoder, value.pBufferMemoryBarriers, value.bufferMemoryBarrierCount);
    encoder->EncodeUInt32Value(value.imageMemoryBarrierCount);
    EncodeStructArray(encoder, value.pImageMemoryBarriers, value.imageMemoryBarrierCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSemaphoreSubmitInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeUInt64Value(value.value);
    encoder->EncodeFlags64Value(value.stageMask);
    encoder->EncodeUInt32Value(value.deviceIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferSubmitInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::CommandBufferWrapper>(value.commandBuffer);
    encoder->EncodeUInt32Value(value.deviceMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubmitInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.waitSemaphoreInfoCount);
    EncodeStructArray(encoder, value.pWaitSemaphoreInfos, value.waitSemaphoreInfoCount);
    encoder->EncodeUInt32Value(value.commandBufferInfoCount);
    EncodeStructArray(encoder, value.pCommandBufferInfos, value.commandBufferInfoCount);
    encoder->EncodeUInt32Value(value.signalSemaphoreInfoCount);
    EncodeStructArray(encoder, value.pSignalSemaphoreInfos, value.signalSemaphoreInfoCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSynchronization2Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.synchronization2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferCopy2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.srcOffset);
    encoder->EncodeUInt64Value(value.dstOffset);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyBufferInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.srcBuffer);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.dstBuffer);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageCopy2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.srcSubresource);
    EncodeStruct(encoder, value.srcOffset);
    EncodeStruct(encoder, value.dstSubresource);
    EncodeStruct(encoder, value.dstOffset);
    EncodeStruct(encoder, value.extent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyImageInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.srcImage);
    encoder->EncodeEnumValue(value.srcImageLayout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.dstImage);
    encoder->EncodeEnumValue(value.dstImageLayout);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferImageCopy2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.bufferOffset);
    encoder->EncodeUInt32Value(value.bufferRowLength);
    encoder->EncodeUInt32Value(value.bufferImageHeight);
    EncodeStruct(encoder, value.imageSubresource);
    EncodeStruct(encoder, value.imageOffset);
    EncodeStruct(encoder, value.imageExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyBufferToImageInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.srcBuffer);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.dstImage);
    encoder->EncodeEnumValue(value.dstImageLayout);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyImageToBufferInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.srcImage);
    encoder->EncodeEnumValue(value.srcImageLayout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.dstBuffer);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTextureCompressionASTCHDRFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.textureCompressionASTC_HDR);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFormatProperties3& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.linearTilingFeatures);
    encoder->EncodeFlags64Value(value.optimalTilingFeatures);
    encoder->EncodeFlags64Value(value.bufferFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance4Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance4);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance4Properties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.maxBufferSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceBufferMemoryRequirements& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pCreateInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceImageMemoryRequirements& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pCreateInfo);
    encoder->EncodeEnumValue(value.planeAspect);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCreationFeedback& value)
{
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.duration);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCreationFeedbackCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pPipelineCreationFeedback);
    encoder->EncodeUInt32Value(value.pipelineStageCreationFeedbackCount);
    EncodeStructArray(encoder, value.pPipelineStageCreationFeedbacks, value.pipelineStageCreationFeedbackCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderTerminateInvocationFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderTerminateInvocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderDemoteToHelperInvocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineCreationCacheControlFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineCreationCacheControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderZeroInitializeWorkgroupMemory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageRobustnessFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.robustImageAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSubgroupSizeControlFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.subgroupSizeControl);
    encoder->EncodeUInt32Value(value.computeFullSubgroups);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSubgroupSizeControlProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.minSubgroupSize);
    encoder->EncodeUInt32Value(value.maxSubgroupSize);
    encoder->EncodeUInt32Value(value.maxComputeWorkgroupSubgroups);
    encoder->EncodeFlagsValue(value.requiredSubgroupSizeStages);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineShaderStageRequiredSubgroupSizeCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.requiredSubgroupSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceInlineUniformBlockFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.inlineUniformBlock);
    encoder->EncodeUInt32Value(value.descriptorBindingInlineUniformBlockUpdateAfterBind);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceInlineUniformBlockProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxInlineUniformBlockSize);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorInlineUniformBlocks);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindInlineUniformBlocks);
    encoder->EncodeUInt32Value(value.maxDescriptorSetInlineUniformBlocks);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindInlineUniformBlocks);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWriteDescriptorSetInlineUniformBlock& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dataSize);
    encoder->EncodeVoidArray(value.pData, value.dataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorPoolInlineUniformBlockCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxInlineUniformBlockBindings);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderIntegerDotProductFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderIntegerDotProduct);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderIntegerDotProductProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.integerDotProduct8BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct8BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct8BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct4x8BitPackedUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct4x8BitPackedSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct4x8BitPackedMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct16BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct16BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct16BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct32BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct32BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct32BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct64BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct64BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProduct64BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating8BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating8BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating8BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating4x8BitPackedUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating4x8BitPackedSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating4x8BitPackedMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating16BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating16BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating16BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating32BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating32BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating32BitMixedSignednessAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating64BitUnsignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating64BitSignedAccelerated);
    encoder->EncodeUInt32Value(value.integerDotProductAccumulatingSaturating64BitMixedSignednessAccelerated);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTexelBufferAlignmentProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.storageTexelBufferOffsetAlignmentBytes);
    encoder->EncodeUInt32Value(value.storageTexelBufferOffsetSingleTexelAlignment);
    encoder->EncodeUInt64Value(value.uniformTexelBufferOffsetAlignmentBytes);
    encoder->EncodeUInt32Value(value.uniformTexelBufferOffsetSingleTexelAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageBlit2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.srcSubresource);
    EncodeStructArray(encoder, value.srcOffsets, 2);
    EncodeStruct(encoder, value.dstSubresource);
    EncodeStructArray(encoder, value.dstOffsets, 2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBlitImageInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.srcImage);
    encoder->EncodeEnumValue(value.srcImageLayout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.dstImage);
    encoder->EncodeEnumValue(value.dstImageLayout);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
    encoder->EncodeEnumValue(value.filter);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageResolve2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.srcSubresource);
    EncodeStruct(encoder, value.srcOffset);
    EncodeStruct(encoder, value.dstSubresource);
    EncodeStruct(encoder, value.dstOffset);
    EncodeStruct(encoder, value.extent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkResolveImageInfo2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.srcImage);
    encoder->EncodeEnumValue(value.srcImageLayout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.dstImage);
    encoder->EncodeEnumValue(value.dstImageLayout);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingAttachmentInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageViewWrapper>(value.imageView);
    encoder->EncodeEnumValue(value.imageLayout);
    encoder->EncodeEnumValue(value.resolveMode);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageViewWrapper>(value.resolveImageView);
    encoder->EncodeEnumValue(value.resolveImageLayout);
    encoder->EncodeEnumValue(value.loadOp);
    encoder->EncodeEnumValue(value.storeOp);
    EncodeStruct(encoder, value.clearValue);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    EncodeStruct(encoder, value.renderArea);
    encoder->EncodeUInt32Value(value.layerCount);
    encoder->EncodeUInt32Value(value.viewMask);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    EncodeStructArray(encoder, value.pColorAttachments, value.colorAttachmentCount);
    EncodeStructPtr(encoder, value.pDepthAttachment);
    EncodeStructPtr(encoder, value.pStencilAttachment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRenderingCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.viewMask);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    encoder->EncodeEnumArray(value.pColorAttachmentFormats, value.colorAttachmentCount);
    encoder->EncodeEnumValue(value.depthAttachmentFormat);
    encoder->EncodeEnumValue(value.stencilAttachmentFormat);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDynamicRenderingFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dynamicRendering);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferInheritanceRenderingInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.viewMask);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    encoder->EncodeEnumArray(value.pColorAttachmentFormats, value.colorAttachmentCount);
    encoder->EncodeEnumValue(value.depthAttachmentFormat);
    encoder->EncodeEnumValue(value.stencilAttachmentFormat);
    encoder->EncodeEnumValue(value.rasterizationSamples);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkan14Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.globalPriorityQuery);
    encoder->EncodeUInt32Value(value.shaderSubgroupRotate);
    encoder->EncodeUInt32Value(value.shaderSubgroupRotateClustered);
    encoder->EncodeUInt32Value(value.shaderFloatControls2);
    encoder->EncodeUInt32Value(value.shaderExpectAssume);
    encoder->EncodeUInt32Value(value.rectangularLines);
    encoder->EncodeUInt32Value(value.bresenhamLines);
    encoder->EncodeUInt32Value(value.smoothLines);
    encoder->EncodeUInt32Value(value.stippledRectangularLines);
    encoder->EncodeUInt32Value(value.stippledBresenhamLines);
    encoder->EncodeUInt32Value(value.stippledSmoothLines);
    encoder->EncodeUInt32Value(value.vertexAttributeInstanceRateDivisor);
    encoder->EncodeUInt32Value(value.vertexAttributeInstanceRateZeroDivisor);
    encoder->EncodeUInt32Value(value.indexTypeUint8);
    encoder->EncodeUInt32Value(value.dynamicRenderingLocalRead);
    encoder->EncodeUInt32Value(value.maintenance5);
    encoder->EncodeUInt32Value(value.maintenance6);
    encoder->EncodeUInt32Value(value.pipelineProtectedAccess);
    encoder->EncodeUInt32Value(value.pipelineRobustness);
    encoder->EncodeUInt32Value(value.hostImageCopy);
    encoder->EncodeUInt32Value(value.pushDescriptor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVulkan14Properties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.lineSubPixelPrecisionBits);
    encoder->EncodeUInt32Value(value.maxVertexAttribDivisor);
    encoder->EncodeUInt32Value(value.supportsNonZeroFirstInstance);
    encoder->EncodeUInt32Value(value.maxPushDescriptors);
    encoder->EncodeUInt32Value(value.dynamicRenderingLocalReadDepthStencilAttachments);
    encoder->EncodeUInt32Value(value.dynamicRenderingLocalReadMultisampledAttachments);
    encoder->EncodeUInt32Value(value.earlyFragmentMultisampleCoverageAfterSampleCounting);
    encoder->EncodeUInt32Value(value.earlyFragmentSampleMaskTestBeforeSampleCounting);
    encoder->EncodeUInt32Value(value.depthStencilSwizzleOneSupport);
    encoder->EncodeUInt32Value(value.polygonModePointSize);
    encoder->EncodeUInt32Value(value.nonStrictSinglePixelWideLinesUseParallelogram);
    encoder->EncodeUInt32Value(value.nonStrictWideLinesUseParallelogram);
    encoder->EncodeUInt32Value(value.blockTexelViewCompatibleMultipleLayers);
    encoder->EncodeUInt32Value(value.maxCombinedImageSamplerDescriptorCount);
    encoder->EncodeUInt32Value(value.fragmentShadingRateClampCombinerInputs);
    encoder->EncodeEnumValue(value.defaultRobustnessStorageBuffers);
    encoder->EncodeEnumValue(value.defaultRobustnessUniformBuffers);
    encoder->EncodeEnumValue(value.defaultRobustnessVertexInputs);
    encoder->EncodeEnumValue(value.defaultRobustnessImages);
    encoder->EncodeUInt32Value(value.copySrcLayoutCount);
    encoder->EncodeEnumArray(value.pCopySrcLayouts, value.copySrcLayoutCount);
    encoder->EncodeUInt32Value(value.copyDstLayoutCount);
    encoder->EncodeEnumArray(value.pCopyDstLayouts, value.copyDstLayoutCount);
    encoder->EncodeUInt8Array(value.optimalTilingLayoutUUID, VK_UUID_SIZE);
    encoder->EncodeUInt32Value(value.identicalMemoryTypeRequirements);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceQueueGlobalPriorityCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.globalPriority);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceGlobalPriorityQueryFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.globalPriorityQuery);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyGlobalPriorityProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.priorityCount);
    const size_t priorities_count = ParameterEncoder::ClampStaticArrayLength(value.priorityCount, VK_MAX_GLOBAL_PRIORITY_SIZE, "VkQueueFamilyGlobalPriorityProperties::priorities");
    encoder->EncodeEnumArray(value.priorities, priorities_count);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceIndexTypeUint8Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.indexTypeUint8);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryMapInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryUnmapInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance5Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance5);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance5Properties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.earlyFragmentMultisampleCoverageAfterSampleCounting);
    encoder->EncodeUInt32Value(value.earlyFragmentSampleMaskTestBeforeSampleCounting);
    encoder->EncodeUInt32Value(value.depthStencilSwizzleOneSupport);
    encoder->EncodeUInt32Value(value.polygonModePointSize);
    encoder->EncodeUInt32Value(value.nonStrictSinglePixelWideLinesUseParallelogram);
    encoder->EncodeUInt32Value(value.nonStrictWideLinesUseParallelogram);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubresourceLayout2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.subresourceLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageSubresource2& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.imageSubresource);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceImageSubresourceInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pCreateInfo);
    EncodeStructPtr(encoder, value.pSubresource);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferUsageFlags2CreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.usage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance6Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance6);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance6Properties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.blockTexelViewCompatibleMultipleLayers);
    encoder->EncodeUInt32Value(value.maxCombinedImageSamplerDescriptorCount);
    encoder->EncodeUInt32Value(value.fragmentShadingRateClampCombinerInputs);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindMemoryStatus& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumPtr(value.pResult);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceHostImageCopyFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hostImageCopy);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceHostImageCopyProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.copySrcLayoutCount);
    encoder->EncodeEnumArray(value.pCopySrcLayouts, value.copySrcLayoutCount);
    encoder->EncodeUInt32Value(value.copyDstLayoutCount);
    encoder->EncodeEnumArray(value.pCopyDstLayouts, value.copyDstLayoutCount);
    encoder->EncodeUInt8Array(value.optimalTilingLayoutUUID, VK_UUID_SIZE);
    encoder->EncodeUInt32Value(value.identicalMemoryTypeRequirements);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyImageToImageInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.srcImage);
    encoder->EncodeEnumValue(value.srcImageLayout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.dstImage);
    encoder->EncodeEnumValue(value.dstImageLayout);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkHostImageLayoutTransitionInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    encoder->EncodeEnumValue(value.oldLayout);
    encoder->EncodeEnumValue(value.newLayout);
    EncodeStruct(encoder, value.subresourceRange);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubresourceHostMemcpySize& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkHostImageCopyDevicePerformanceQuery& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.optimalDeviceAccess);
    encoder->EncodeUInt32Value(value.identicalMemoryLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderSubgroupRotateFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderSubgroupRotate);
    encoder->EncodeUInt32Value(value.shaderSubgroupRotateClustered);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderFloatControls2Features& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderFloatControls2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderExpectAssumeFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderExpectAssume);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCreateFlags2CreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePushDescriptorProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxPushDescriptors);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindDescriptorSetsInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.stageFlags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeUInt32Value(value.firstSet);
    encoder->EncodeUInt32Value(value.descriptorSetCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DescriptorSetWrapper>(value.pDescriptorSets, value.descriptorSetCount);
    encoder->EncodeUInt32Value(value.dynamicOffsetCount);
    encoder->EncodeUInt32Array(value.pDynamicOffsets, value.dynamicOffsetCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPushConstantsInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeFlagsValue(value.stageFlags);
    encoder->EncodeUInt32Value(value.offset);
    encoder->EncodeUInt32Value(value.size);
    encoder->EncodeVoidArray(value.pValues, value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPushDescriptorSetInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.stageFlags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeUInt32Value(value.set);
    encoder->EncodeUInt32Value(value.descriptorWriteCount);
    EncodeStructArray(encoder, value.pDescriptorWrites, value.descriptorWriteCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineProtectedAccessFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineProtectedAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineRobustnessFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineRobustness);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineRobustnessProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.defaultRobustnessStorageBuffers);
    encoder->EncodeEnumValue(value.defaultRobustnessUniformBuffers);
    encoder->EncodeEnumValue(value.defaultRobustnessVertexInputs);
    encoder->EncodeEnumValue(value.defaultRobustnessImages);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRobustnessCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.storageBuffers);
    encoder->EncodeEnumValue(value.uniformBuffers);
    encoder->EncodeEnumValue(value.vertexInputs);
    encoder->EncodeEnumValue(value.images);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLineRasterizationFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rectangularLines);
    encoder->EncodeUInt32Value(value.bresenhamLines);
    encoder->EncodeUInt32Value(value.smoothLines);
    encoder->EncodeUInt32Value(value.stippledRectangularLines);
    encoder->EncodeUInt32Value(value.stippledBresenhamLines);
    encoder->EncodeUInt32Value(value.stippledSmoothLines);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLineRasterizationProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.lineSubPixelPrecisionBits);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRasterizationLineStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.lineRasterizationMode);
    encoder->EncodeUInt32Value(value.stippledLineEnable);
    encoder->EncodeUInt32Value(value.lineStippleFactor);
    encoder->EncodeUInt16Value(value.lineStipplePattern);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVertexAttributeDivisorProperties& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxVertexAttribDivisor);
    encoder->EncodeUInt32Value(value.supportsNonZeroFirstInstance);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVertexInputBindingDivisorDescription& value)
{
    encoder->EncodeUInt32Value(value.binding);
    encoder->EncodeUInt32Value(value.divisor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineVertexInputDivisorStateCreateInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.vertexBindingDivisorCount);
    EncodeStructArray(encoder, value.pVertexBindingDivisors, value.vertexBindingDivisorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVertexAttributeDivisorFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.vertexAttributeInstanceRateDivisor);
    encoder->EncodeUInt32Value(value.vertexAttributeInstanceRateZeroDivisor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingAreaInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.viewMask);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    encoder->EncodeEnumArray(value.pColorAttachmentFormats, value.colorAttachmentCount);
    encoder->EncodeEnumValue(value.depthAttachmentFormat);
    encoder->EncodeEnumValue(value.stencilAttachmentFormat);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDynamicRenderingLocalReadFeatures& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dynamicRenderingLocalRead);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingAttachmentLocationInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    encoder->EncodeUInt32Array(value.pColorAttachmentLocations, value.colorAttachmentCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingInputAttachmentIndexInfo& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    encoder->EncodeUInt32Array(value.pColorAttachmentInputIndices, value.colorAttachmentCount);
    encoder->EncodeUInt32Ptr(value.pDepthInputAttachmentIndex);
    encoder->EncodeUInt32Ptr(value.pStencilInputAttachmentIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceCapabilitiesKHR& value)
{
    encoder->EncodeUInt32Value(value.minImageCount);
    encoder->EncodeUInt32Value(value.maxImageCount);
    EncodeStruct(encoder, value.currentExtent);
    EncodeStruct(encoder, value.minImageExtent);
    EncodeStruct(encoder, value.maxImageExtent);
    encoder->EncodeUInt32Value(value.maxImageArrayLayers);
    encoder->EncodeFlagsValue(value.supportedTransforms);
    encoder->EncodeEnumValue(value.currentTransform);
    encoder->EncodeFlagsValue(value.supportedCompositeAlpha);
    encoder->EncodeFlagsValue(value.supportedUsageFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceFormatKHR& value)
{
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeEnumValue(value.colorSpace);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SurfaceKHRWrapper>(value.surface);
    encoder->EncodeUInt32Value(value.minImageCount);
    encoder->EncodeEnumValue(value.imageFormat);
    encoder->EncodeEnumValue(value.imageColorSpace);
    EncodeStruct(encoder, value.imageExtent);
    encoder->EncodeUInt32Value(value.imageArrayLayers);
    encoder->EncodeFlagsValue(value.imageUsage);
    encoder->EncodeEnumValue(value.imageSharingMode);
    encoder->EncodeUInt32Value(value.queueFamilyIndexCount);
    encoder->EncodeUInt32Array(value.pQueueFamilyIndices, value.queueFamilyIndexCount);
    encoder->EncodeEnumValue(value.preTransform);
    encoder->EncodeEnumValue(value.compositeAlpha);
    encoder->EncodeEnumValue(value.presentMode);
    encoder->EncodeUInt32Value(value.clipped);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SwapchainKHRWrapper>(value.oldSwapchain);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.waitSemaphoreCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::SemaphoreWrapper>(value.pWaitSemaphores, value.waitSemaphoreCount);
    encoder->EncodeUInt32Value(value.swapchainCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::SwapchainKHRWrapper>(value.pSwapchains, value.swapchainCount);
    encoder->EncodeUInt32Array(value.pImageIndices, value.swapchainCount);
    encoder->EncodeEnumArray(value.pResults, value.swapchainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageSwapchainCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SwapchainKHRWrapper>(value.swapchain);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindImageMemorySwapchainInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SwapchainKHRWrapper>(value.swapchain);
    encoder->EncodeUInt32Value(value.imageIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAcquireNextImageInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SwapchainKHRWrapper>(value.swapchain);
    encoder->EncodeUInt64Value(value.timeout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::FenceWrapper>(value.fence);
    encoder->EncodeUInt32Value(value.deviceMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceGroupPresentCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Array(value.presentMask, VK_MAX_DEVICE_GROUP_SIZE);
    encoder->EncodeFlagsValue(value.modes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceGroupPresentInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainCount);
    encoder->EncodeUInt32Array(value.pDeviceMasks, value.swapchainCount);
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceGroupSwapchainCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.modes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayModeParametersKHR& value)
{
    EncodeStruct(encoder, value.visibleRegion);
    encoder->EncodeUInt32Value(value.refreshRate);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayModeCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    EncodeStruct(encoder, value.parameters);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayModePropertiesKHR& value)
{
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DisplayModeKHRWrapper>(value.displayMode);
    EncodeStruct(encoder, value.parameters);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayPlaneCapabilitiesKHR& value)
{
    encoder->EncodeFlagsValue(value.supportedAlpha);
    EncodeStruct(encoder, value.minSrcPosition);
    EncodeStruct(encoder, value.maxSrcPosition);
    EncodeStruct(encoder, value.minSrcExtent);
    EncodeStruct(encoder, value.maxSrcExtent);
    EncodeStruct(encoder, value.minDstPosition);
    EncodeStruct(encoder, value.maxDstPosition);
    EncodeStruct(encoder, value.minDstExtent);
    EncodeStruct(encoder, value.maxDstExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayPlanePropertiesKHR& value)
{
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DisplayKHRWrapper>(value.currentDisplay);
    encoder->EncodeUInt32Value(value.currentStackIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayPropertiesKHR& value)
{
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DisplayKHRWrapper>(value.display);
    encoder->EncodeString(value.displayName);
    EncodeStruct(encoder, value.physicalDimensions);
    EncodeStruct(encoder, value.physicalResolution);
    encoder->EncodeFlagsValue(value.supportedTransforms);
    encoder->EncodeUInt32Value(value.planeReorderPossible);
    encoder->EncodeUInt32Value(value.persistentContent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplaySurfaceCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DisplayModeKHRWrapper>(value.displayMode);
    encoder->EncodeUInt32Value(value.planeIndex);
    encoder->EncodeUInt32Value(value.planeStackIndex);
    encoder->EncodeEnumValue(value.transform);
    encoder->EncodeFloatValue(value.globalAlpha);
    encoder->EncodeEnumValue(value.alphaMode);
    EncodeStruct(encoder, value.imageExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayPresentInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.srcRect);
    EncodeStruct(encoder, value.dstRect);
    encoder->EncodeUInt32Value(value.persistent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkXlibSurfaceCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.dpy);
    encoder->EncodeSizeTValue(value.window);
}

void EncodeStruct(ParameterEncoder* encoder, const VkXcbSurfaceCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.connection);
    encoder->EncodeUInt32Value(value.window);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWaylandSurfaceCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.display);
    encoder->EncodeVoidPtr(value.surface);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAndroidSurfaceCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.window);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWin32SurfaceCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.hinstance);
    encoder->EncodeVoidPtr(value.hwnd);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyQueryResultStatusPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.queryResultStatusSupport);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyVideoPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.videoCodecOperations);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoProfileInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.videoCodecOperation);
    encoder->EncodeFlagsValue(value.chromaSubsampling);
    encoder->EncodeFlagsValue(value.lumaBitDepth);
    encoder->EncodeFlagsValue(value.chromaBitDepth);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoProfileListInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.profileCount);
    EncodeStructArray(encoder, value.pProfiles, value.profileCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.minBitstreamBufferOffsetAlignment);
    encoder->EncodeUInt64Value(value.minBitstreamBufferSizeAlignment);
    EncodeStruct(encoder, value.pictureAccessGranularity);
    EncodeStruct(encoder, value.minCodedExtent);
    EncodeStruct(encoder, value.maxCodedExtent);
    encoder->EncodeUInt32Value(value.maxDpbSlots);
    encoder->EncodeUInt32Value(value.maxActiveReferencePictures);
    EncodeStruct(encoder, value.stdHeaderVersion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoFormatInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.imageUsage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoFormatPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
    EncodeStruct(encoder, value.componentMapping);
    encoder->EncodeFlagsValue(value.imageCreateFlags);
    encoder->EncodeEnumValue(value.imageType);
    encoder->EncodeEnumValue(value.imageTiling);
    encoder->EncodeFlagsValue(value.imageUsageFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoPictureResourceInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.codedOffset);
    EncodeStruct(encoder, value.codedExtent);
    encoder->EncodeUInt32Value(value.baseArrayLayer);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageViewWrapper>(value.imageViewBinding);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoReferenceSlotInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeInt32Value(value.slotIndex);
    EncodeStructPtr(encoder, value.pPictureResource);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoSessionMemoryRequirementsKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryBindIndex);
    EncodeStruct(encoder, value.memoryRequirements);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindVideoSessionMemoryInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryBindIndex);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.memoryOffset);
    encoder->EncodeUInt64Value(value.memorySize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoSessionCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.queueFamilyIndex);
    encoder->EncodeFlagsValue(value.flags);
    EncodeStructPtr(encoder, value.pVideoProfile);
    encoder->EncodeEnumValue(value.pictureFormat);
    EncodeStruct(encoder, value.maxCodedExtent);
    encoder->EncodeEnumValue(value.referencePictureFormat);
    encoder->EncodeUInt32Value(value.maxDpbSlots);
    encoder->EncodeUInt32Value(value.maxActiveReferencePictures);
    EncodeStructPtr(encoder, value.pStdHeaderVersion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoSessionParametersCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::VideoSessionParametersKHRWrapper>(value.videoSessionParametersTemplate);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::VideoSessionKHRWrapper>(value.videoSession);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoSessionParametersUpdateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.updateSequenceCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoBeginCodingInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::VideoSessionKHRWrapper>(value.videoSession);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::VideoSessionParametersKHRWrapper>(value.videoSessionParameters);
    encoder->EncodeUInt32Value(value.referenceSlotCount);
    EncodeStructArray(encoder, value.pReferenceSlots, value.referenceSlotCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEndCodingInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoCodingControlInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeUsageInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.videoUsageHints);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.srcBuffer);
    encoder->EncodeUInt64Value(value.srcBufferOffset);
    encoder->EncodeUInt64Value(value.srcBufferRange);
    EncodeStruct(encoder, value.dstPictureResource);
    EncodeStructPtr(encoder, value.pSetupReferenceSlot);
    encoder->EncodeUInt32Value(value.referenceSlotCount);
    EncodeStructArray(encoder, value.pReferenceSlots, value.referenceSlotCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264CapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.maxLevelIdc);
    encoder->EncodeUInt32Value(value.maxSliceCount);
    encoder->EncodeUInt32Value(value.maxPPictureL0ReferenceCount);
    encoder->EncodeUInt32Value(value.maxBPictureL0ReferenceCount);
    encoder->EncodeUInt32Value(value.maxL1ReferenceCount);
    encoder->EncodeUInt32Value(value.maxTemporalLayerCount);
    encoder->EncodeUInt32Value(value.expectDyadicTemporalLayerPattern);
    encoder->EncodeInt32Value(value.minQp);
    encoder->EncodeInt32Value(value.maxQp);
    encoder->EncodeUInt32Value(value.prefersGopRemainingFrames);
    encoder->EncodeUInt32Value(value.requiresGopRemainingFrames);
    encoder->EncodeFlagsValue(value.stdSyntaxFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264QpKHR& value)
{
    encoder->EncodeInt32Value(value.qpI);
    encoder->EncodeInt32Value(value.qpP);
    encoder->EncodeInt32Value(value.qpB);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264QualityLevelPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.preferredRateControlFlags);
    encoder->EncodeUInt32Value(value.preferredGopFrameCount);
    encoder->EncodeUInt32Value(value.preferredIdrPeriod);
    encoder->EncodeUInt32Value(value.preferredConsecutiveBFrameCount);
    encoder->EncodeUInt32Value(value.preferredTemporalLayerCount);
    EncodeStruct(encoder, value.preferredConstantQp);
    encoder->EncodeUInt32Value(value.preferredMaxL0ReferenceCount);
    encoder->EncodeUInt32Value(value.preferredMaxL1ReferenceCount);
    encoder->EncodeUInt32Value(value.preferredStdEntropyCodingModeFlag);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264SessionCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.useMaxLevelIdc);
    encoder->EncodeEnumValue(value.maxLevelIdc);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264SessionParametersAddInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.stdSPSCount);
    EncodeStructArray(encoder, value.pStdSPSs, value.stdSPSCount);
    encoder->EncodeUInt32Value(value.stdPPSCount);
    EncodeStructArray(encoder, value.pStdPPSs, value.stdPPSCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264SessionParametersCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxStdSPSCount);
    encoder->EncodeUInt32Value(value.maxStdPPSCount);
    EncodeStructPtr(encoder, value.pParametersAddInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264SessionParametersGetInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.writeStdSPS);
    encoder->EncodeUInt32Value(value.writeStdPPS);
    encoder->EncodeUInt32Value(value.stdSPSId);
    encoder->EncodeUInt32Value(value.stdPPSId);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264SessionParametersFeedbackInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hasStdSPSOverrides);
    encoder->EncodeUInt32Value(value.hasStdPPSOverrides);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264NaluSliceInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeInt32Value(value.constantQp);
    EncodeStructPtr(encoder, value.pStdSliceHeader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264PictureInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.naluSliceEntryCount);
    EncodeStructArray(encoder, value.pNaluSliceEntries, value.naluSliceEntryCount);
    EncodeStructPtr(encoder, value.pStdPictureInfo);
    encoder->EncodeUInt32Value(value.generatePrefixNalu);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264DpbSlotInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdReferenceInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264ProfileInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stdProfileIdc);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264RateControlInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.gopFrameCount);
    encoder->EncodeUInt32Value(value.idrPeriod);
    encoder->EncodeUInt32Value(value.consecutiveBFrameCount);
    encoder->EncodeUInt32Value(value.temporalLayerCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264FrameSizeKHR& value)
{
    encoder->EncodeUInt32Value(value.frameISize);
    encoder->EncodeUInt32Value(value.framePSize);
    encoder->EncodeUInt32Value(value.frameBSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264RateControlLayerInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.useMinQp);
    EncodeStruct(encoder, value.minQp);
    encoder->EncodeUInt32Value(value.useMaxQp);
    EncodeStruct(encoder, value.maxQp);
    encoder->EncodeUInt32Value(value.useMaxFrameSize);
    EncodeStruct(encoder, value.maxFrameSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264GopRemainingFrameInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.useGopRemainingFrames);
    encoder->EncodeUInt32Value(value.gopRemainingI);
    encoder->EncodeUInt32Value(value.gopRemainingP);
    encoder->EncodeUInt32Value(value.gopRemainingB);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeH264ProfileInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stdProfileIdc);
    encoder->EncodeEnumValue(value.pictureLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeH264CapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.maxLevelIdc);
    EncodeStruct(encoder, value.fieldOffsetGranularity);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeH264SessionParametersAddInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.stdSPSCount);
    EncodeStructArray(encoder, value.pStdSPSs, value.stdSPSCount);
    encoder->EncodeUInt32Value(value.stdPPSCount);
    EncodeStructArray(encoder, value.pStdPPSs, value.stdPPSCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeH264SessionParametersCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxStdSPSCount);
    encoder->EncodeUInt32Value(value.maxStdPPSCount);
    EncodeStructPtr(encoder, value.pParametersAddInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeH264PictureInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdPictureInfo);
    encoder->EncodeUInt32Value(value.sliceCount);
    encoder->EncodeUInt32Array(value.pSliceOffsets, value.sliceCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeH264DpbSlotInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdReferenceInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportMemoryWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeVoidPtr(value.handle);
    encoder->EncodeWString(value.name);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExportMemoryWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pAttributes);
    encoder->EncodeUInt32Value(value.dwAccess);
    encoder->EncodeWString(value.name);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryWin32HandlePropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryTypeBits);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryGetWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportMemoryFdInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeInt32Value(value.fd);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryFdPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryTypeBits);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryGetFdInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWin32KeyedMutexAcquireReleaseInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.acquireCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DeviceMemoryWrapper>(value.pAcquireSyncs, value.acquireCount);
    encoder->EncodeUInt64Array(value.pAcquireKeys, value.acquireCount);
    encoder->EncodeUInt32Array(value.pAcquireTimeouts, value.acquireCount);
    encoder->EncodeUInt32Value(value.releaseCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DeviceMemoryWrapper>(value.pReleaseSyncs, value.releaseCount);
    encoder->EncodeUInt64Array(value.pReleaseKeys, value.releaseCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportSemaphoreWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeVoidPtr(value.handle);
    encoder->EncodeWString(value.name);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExportSemaphoreWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pAttributes);
    encoder->EncodeUInt32Value(value.dwAccess);
    encoder->EncodeWString(value.name);
}

void EncodeStruct(ParameterEncoder* encoder, const VkD3D12FenceSubmitInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.waitSemaphoreValuesCount);
    encoder->EncodeUInt64Array(value.pWaitSemaphoreValues, value.waitSemaphoreValuesCount);
    encoder->EncodeUInt32Value(value.signalSemaphoreValuesCount);
    encoder->EncodeUInt64Array(value.pSignalSemaphoreValues, value.signalSemaphoreValuesCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSemaphoreGetWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportSemaphoreFdInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeInt32Value(value.fd);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSemaphoreGetFdInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRectLayerKHR& value)
{
    EncodeStruct(encoder, value.offset);
    EncodeStruct(encoder, value.extent);
    encoder->EncodeUInt32Value(value.layer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentRegionKHR& value)
{
    encoder->EncodeUInt32Value(value.rectangleCount);
    EncodeStructArray(encoder, value.pRectangles, value.rectangleCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentRegionsKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainCount);
    EncodeStructArray(encoder, value.pRegions, value.swapchainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSharedPresentSurfaceCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.sharedPresentSupportedUsageFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportFenceWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::FenceWrapper>(value.fence);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeVoidPtr(value.handle);
    encoder->EncodeWString(value.name);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExportFenceWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pAttributes);
    encoder->EncodeUInt32Value(value.dwAccess);
    encoder->EncodeWString(value.name);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFenceGetWin32HandleInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::FenceWrapper>(value.fence);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportFenceFdInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::FenceWrapper>(value.fence);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeInt32Value(value.fd);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFenceGetFdInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::FenceWrapper>(value.fence);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePerformanceQueryFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.performanceCounterQueryPools);
    encoder->EncodeUInt32Value(value.performanceCounterMultipleQueryPools);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePerformanceQueryPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.allowCommandBufferQueryCopies);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceCounterKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.unit);
    encoder->EncodeEnumValue(value.scope);
    encoder->EncodeEnumValue(value.storage);
    encoder->EncodeUInt8Array(value.uuid, VK_UUID_SIZE);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceCounterDescriptionKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeString(value.name);
    encoder->EncodeString(value.category);
    encoder->EncodeString(value.description);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueryPoolPerformanceCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.queueFamilyIndex);
    encoder->EncodeUInt32Value(value.counterIndexCount);
    encoder->EncodeUInt32Array(value.pCounterIndices, value.counterIndexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAcquireProfilingLockInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.timeout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceQuerySubmitInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.counterPassIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSurfaceInfo2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SurfaceKHRWrapper>(value.surface);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceCapabilities2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.surfaceCapabilities);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceFormat2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.surfaceFormat);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayProperties2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.displayProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayPlaneProperties2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.displayPlaneProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayModeProperties2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.displayModeProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayPlaneInfo2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DisplayModeKHRWrapper>(value.mode);
    encoder->EncodeUInt32Value(value.planeIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayPlaneCapabilities2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.capabilities);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderBfloat16FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderBFloat16Type);
    encoder->EncodeUInt32Value(value.shaderBFloat16DotProduct);
    encoder->EncodeUInt32Value(value.shaderBFloat16CooperativeMatrix);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePortabilitySubsetFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.constantAlphaColorBlendFactors);
    encoder->EncodeUInt32Value(value.events);
    encoder->EncodeUInt32Value(value.imageViewFormatReinterpretation);
    encoder->EncodeUInt32Value(value.imageViewFormatSwizzle);
    encoder->EncodeUInt32Value(value.imageView2DOn3DImage);
    encoder->EncodeUInt32Value(value.multisampleArrayImage);
    encoder->EncodeUInt32Value(value.mutableComparisonSamplers);
    encoder->EncodeUInt32Value(value.pointPolygons);
    encoder->EncodeUInt32Value(value.samplerMipLodBias);
    encoder->EncodeUInt32Value(value.separateStencilMaskRef);
    encoder->EncodeUInt32Value(value.shaderSampleRateInterpolationFunctions);
    encoder->EncodeUInt32Value(value.tessellationIsolines);
    encoder->EncodeUInt32Value(value.tessellationPointMode);
    encoder->EncodeUInt32Value(value.triangleFans);
    encoder->EncodeUInt32Value(value.vertexAttributeAccessBeyondStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePortabilitySubsetPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.minVertexInputBindingStrideAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderClockFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderSubgroupClock);
    encoder->EncodeUInt32Value(value.shaderDeviceClock);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFragmentShadingRateAttachmentInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pFragmentShadingRateAttachment);
    EncodeStruct(encoder, value.shadingRateAttachmentTexelSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineFragmentShadingRateStateCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.fragmentSize);
    encoder->EncodeEnumArray(value.combinerOps, 2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentShadingRateFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineFragmentShadingRate);
    encoder->EncodeUInt32Value(value.primitiveFragmentShadingRate);
    encoder->EncodeUInt32Value(value.attachmentFragmentShadingRate);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentShadingRatePropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.minFragmentShadingRateAttachmentTexelSize);
    EncodeStruct(encoder, value.maxFragmentShadingRateAttachmentTexelSize);
    encoder->EncodeUInt32Value(value.maxFragmentShadingRateAttachmentTexelSizeAspectRatio);
    encoder->EncodeUInt32Value(value.primitiveFragmentShadingRateWithMultipleViewports);
    encoder->EncodeUInt32Value(value.layeredShadingRateAttachments);
    encoder->EncodeUInt32Value(value.fragmentShadingRateNonTrivialCombinerOps);
    EncodeStruct(encoder, value.maxFragmentSize);
    encoder->EncodeUInt32Value(value.maxFragmentSizeAspectRatio);
    encoder->EncodeUInt32Value(value.maxFragmentShadingRateCoverageSamples);
    encoder->EncodeEnumValue(value.maxFragmentShadingRateRasterizationSamples);
    encoder->EncodeUInt32Value(value.fragmentShadingRateWithShaderDepthStencilWrites);
    encoder->EncodeUInt32Value(value.fragmentShadingRateWithSampleMask);
    encoder->EncodeUInt32Value(value.fragmentShadingRateWithShaderSampleMask);
    encoder->EncodeUInt32Value(value.fragmentShadingRateWithConservativeRasterization);
    encoder->EncodeUInt32Value(value.fragmentShadingRateWithFragmentShaderInterlock);
    encoder->EncodeUInt32Value(value.fragmentShadingRateWithCustomSampleLocations);
    encoder->EncodeUInt32Value(value.fragmentShadingRateStrictMultiplyCombiner);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentShadingRateKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.sampleCounts);
    EncodeStruct(encoder, value.fragmentSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingFragmentShadingRateAttachmentInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageViewWrapper>(value.imageView);
    encoder->EncodeEnumValue(value.imageLayout);
    EncodeStruct(encoder, value.shadingRateAttachmentTexelSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderConstantDataFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderConstantData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderAbortFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderAbort);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceFaultShaderAbortMessageInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.messageDataSize);
    encoder->EncodeVoidArray(value.pMessageData, value.messageDataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderAbortPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.maxShaderAbortMessageSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderQuadControlFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderQuadControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceProtectedCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.supportsProtected);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePresentWaitFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentWait);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineExecutableInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineExecutablePropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.stages);
    encoder->EncodeString(value.name);
    encoder->EncodeString(value.description);
    encoder->EncodeUInt32Value(value.subgroupSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineExecutableInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
    encoder->EncodeUInt32Value(value.executableIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineExecutableStatisticKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeString(value.name);
    encoder->EncodeString(value.description);
    encoder->EncodeEnumValue(value.format);
    EncodeStruct(encoder, value.value);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineExecutableInternalRepresentationKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeString(value.name);
    encoder->EncodeString(value.description);
    encoder->EncodeUInt32Value(value.isText);
    encoder->EncodeSizeTValue(value.dataSize);
    encoder->EncodeVoidArray(value.pData, value.dataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineLibraryCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.libraryCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::PipelineWrapper>(value.pLibraries, value.libraryCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentIdKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainCount);
    encoder->EncodeUInt64Array(value.pPresentIds, value.swapchainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePresentIdFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentId);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.dstBuffer);
    encoder->EncodeUInt64Value(value.dstBufferOffset);
    encoder->EncodeUInt64Value(value.dstBufferRange);
    EncodeStruct(encoder, value.srcPictureResource);
    EncodeStructPtr(encoder, value.pSetupReferenceSlot);
    encoder->EncodeUInt32Value(value.referenceSlotCount);
    EncodeStructArray(encoder, value.pReferenceSlots, value.referenceSlotCount);
    encoder->EncodeUInt32Value(value.precedingExternallyEncodedBytes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeFlagsValue(value.rateControlModes);
    encoder->EncodeUInt32Value(value.maxRateControlLayers);
    encoder->EncodeUInt64Value(value.maxBitrate);
    encoder->EncodeUInt32Value(value.maxQualityLevels);
    EncodeStruct(encoder, value.encodeInputPictureGranularity);
    encoder->EncodeFlagsValue(value.supportedEncodeFeedbackFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueryPoolVideoEncodeFeedbackCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.encodeFeedbackFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeUsageInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.videoUsageHints);
    encoder->EncodeFlagsValue(value.videoContentHints);
    encoder->EncodeEnumValue(value.tuningMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeRateControlLayerInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.averageBitrate);
    encoder->EncodeUInt64Value(value.maxBitrate);
    encoder->EncodeUInt32Value(value.frameRateNumerator);
    encoder->EncodeUInt32Value(value.frameRateDenominator);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeRateControlInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.rateControlMode);
    encoder->EncodeUInt32Value(value.layerCount);
    EncodeStructArray(encoder, value.pLayers, value.layerCount);
    encoder->EncodeUInt32Value(value.virtualBufferSizeInMs);
    encoder->EncodeUInt32Value(value.initialVirtualBufferSizeInMs);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pVideoProfile);
    encoder->EncodeUInt32Value(value.qualityLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeQualityLevelPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.preferredRateControlMode);
    encoder->EncodeUInt32Value(value.preferredRateControlLayerCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeQualityLevelInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.qualityLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeSessionParametersGetInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::VideoSessionParametersKHRWrapper>(value.videoSessionParameters);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeSessionParametersFeedbackInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hasOverrides);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceAddressRangeKHR& value)
{
    encoder->EncodeUInt64Value(value.address);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkStridedDeviceAddressRangeKHR& value)
{
    encoder->EncodeUInt64Value(value.address);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeUInt64Value(value.stride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceMemoryCopyKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.srcRange);
    encoder->EncodeFlagsValue(value.srcFlags);
    EncodeStruct(encoder, value.dstRange);
    encoder->EncodeFlagsValue(value.dstFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyDeviceMemoryInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceMemoryImageCopyKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
    encoder->EncodeUInt32Value(value.addressRowLength);
    encoder->EncodeUInt32Value(value.addressImageHeight);
    EncodeStruct(encoder, value.imageSubresource);
    encoder->EncodeEnumValue(value.imageLayout);
    EncodeStruct(encoder, value.imageOffset);
    EncodeStruct(encoder, value.imageExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyDeviceMemoryImageInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryRangeBarrierKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.srcStageMask);
    encoder->EncodeFlags64Value(value.srcAccessMask);
    encoder->EncodeFlags64Value(value.dstStageMask);
    encoder->EncodeFlags64Value(value.dstAccessMask);
    encoder->EncodeUInt32Value(value.srcQueueFamilyIndex);
    encoder->EncodeUInt32Value(value.dstQueueFamilyIndex);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryRangeBarriersInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryRangeBarrierCount);
    EncodeStructArray(encoder, value.pMemoryRangeBarriers, value.memoryRangeBarrierCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceAddressCommands);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindIndexBuffer3InfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
    encoder->EncodeEnumValue(value.indexType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindVertexBuffer3InfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.setStride);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrawIndirect2InfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
    encoder->EncodeUInt32Value(value.drawCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrawIndirectCount2InfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
    EncodeStruct(encoder, value.countAddressRange);
    encoder->EncodeFlagsValue(value.countAddressFlags);
    encoder->EncodeUInt32Value(value.maxDrawCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDispatchIndirect2InfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkConditionalRenderingBeginInfo2EXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindTransformFeedbackBuffer2InfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryMarkerInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.stage);
    EncodeStruct(encoder, value.dstRange);
    encoder->EncodeFlagsValue(value.dstFlags);
    encoder->EncodeUInt32Value(value.marker);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureCreateInfo2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.createFlags);
    EncodeStruct(encoder, value.addressRange);
    encoder->EncodeFlagsValue(value.addressFlags);
    encoder->EncodeEnumValue(value.type);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fragmentShaderBarycentric);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.triStripVertexOrderIndependentOfProvokingVertex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderSubgroupUniformControlFlow);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.workgroupMemoryExplicitLayout);
    encoder->EncodeUInt32Value(value.workgroupMemoryExplicitLayoutScalarBlockLayout);
    encoder->EncodeUInt32Value(value.workgroupMemoryExplicitLayout8BitAccess);
    encoder->EncodeUInt32Value(value.workgroupMemoryExplicitLayout16BitAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rayTracingMaintenance1);
    encoder->EncodeUInt32Value(value.rayTracingPipelineTraceRaysIndirect2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTraceRaysIndirectCommand2KHR& value)
{
    encoder->EncodeUInt64Value(value.raygenShaderRecordAddress);
    encoder->EncodeUInt64Value(value.raygenShaderRecordSize);
    encoder->EncodeUInt64Value(value.missShaderBindingTableAddress);
    encoder->EncodeUInt64Value(value.missShaderBindingTableSize);
    encoder->EncodeUInt64Value(value.missShaderBindingTableStride);
    encoder->EncodeUInt64Value(value.hitShaderBindingTableAddress);
    encoder->EncodeUInt64Value(value.hitShaderBindingTableSize);
    encoder->EncodeUInt64Value(value.hitShaderBindingTableStride);
    encoder->EncodeUInt64Value(value.callableShaderBindingTableAddress);
    encoder->EncodeUInt64Value(value.callableShaderBindingTableSize);
    encoder->EncodeUInt64Value(value.callableShaderBindingTableStride);
    encoder->EncodeUInt32Value(value.width);
    encoder->EncodeUInt32Value(value.height);
    encoder->EncodeUInt32Value(value.depth);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderUntypedPointersFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderUntypedPointers);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderMaximalReconvergence);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceCapabilitiesPresentId2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentId2Supported);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentId2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainCount);
    encoder->EncodeUInt64Array(value.pPresentIds, value.swapchainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePresentId2FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentId2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceCapabilitiesPresentWait2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentWait2Supported);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePresentWait2FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentWait2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentWait2InfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.presentId);
    encoder->EncodeUInt64Value(value.timeout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rayTracingPositionFetch);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineBinaryFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineBinaries);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineBinaryPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineBinaryInternalCache);
    encoder->EncodeUInt32Value(value.pipelineBinaryInternalCacheControl);
    encoder->EncodeUInt32Value(value.pipelineBinaryPrefersInternalCache);
    encoder->EncodeUInt32Value(value.pipelineBinaryPrecompiledInternalCache);
    encoder->EncodeUInt32Value(value.pipelineBinaryCompressedData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDevicePipelineBinaryInternalCacheControlKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.disableInternalCache);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineBinaryKeyKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.keySize);
    const size_t key_count = ParameterEncoder::ClampStaticArrayLength(value.keySize, VK_MAX_PIPELINE_BINARY_KEY_SIZE_KHR, "VkPipelineBinaryKeyKHR::key");
    encoder->EncodeUInt8Array(value.key, key_count);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineBinaryDataKHR& value)
{
    encoder->EncodeSizeTValue(value.dataSize);
    encoder->EncodeVoidArray(value.pData, value.dataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineBinaryKeysAndDataKHR& value)
{
    encoder->EncodeUInt32Value(value.binaryCount);
    EncodeStructArray(encoder, value.pPipelineBinaryKeys, value.binaryCount);
    EncodeStructArray(encoder, value.pPipelineBinaryData, value.binaryCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineBinaryCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pKeysAndDataInfo);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
    EncodeStructPtr(encoder, value.pPipelineCreateInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineBinaryInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.binaryCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::PipelineBinaryKHRWrapper>(value.pPipelineBinaries, value.binaryCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkReleaseCapturedPipelineDataInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineBinaryDataInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineBinaryKHRWrapper>(value.pipelineBinary);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineBinaryHandlesInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineBinaryCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::PipelineBinaryKHRWrapper>(value.pPipelineBinaries, value.pipelineBinaryCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfacePresentModeKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.presentMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfacePresentScalingCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.supportedPresentScaling);
    encoder->EncodeFlagsValue(value.supportedPresentGravityX);
    encoder->EncodeFlagsValue(value.supportedPresentGravityY);
    EncodeStruct(encoder, value.minScaledImageExtent);
    EncodeStruct(encoder, value.maxScaledImageExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfacePresentModeCompatibilityKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentModeCount);
    encoder->EncodeEnumArray(value.pPresentModes, value.presentModeCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainMaintenance1);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainPresentFenceInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::FenceWrapper>(value.pFences, value.swapchainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainPresentModesCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentModeCount);
    encoder->EncodeEnumArray(value.pPresentModes, value.presentModeCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainPresentModeInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainCount);
    encoder->EncodeEnumArray(value.pPresentModes, value.swapchainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainPresentScalingCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.scalingBehavior);
    encoder->EncodeFlagsValue(value.presentGravityX);
    encoder->EncodeFlagsValue(value.presentGravityY);
}

void EncodeStruct(ParameterEncoder* encoder, const VkReleaseSwapchainImagesInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SwapchainKHRWrapper>(value.swapchain);
    encoder->EncodeUInt32Value(value.imageIndexCount);
    encoder->EncodeUInt32Array(value.pImageIndices, value.imageIndexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.internallySynchronizedQueues);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCooperativeMatrixPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.MSize);
    encoder->EncodeUInt32Value(value.NSize);
    encoder->EncodeUInt32Value(value.KSize);
    encoder->EncodeEnumValue(value.AType);
    encoder->EncodeEnumValue(value.BType);
    encoder->EncodeEnumValue(value.CType);
    encoder->EncodeEnumValue(value.ResultType);
    encoder->EncodeUInt32Value(value.saturatingAccumulation);
    encoder->EncodeEnumValue(value.scope);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeMatrix);
    encoder->EncodeUInt32Value(value.cooperativeMatrixRobustBufferAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.cooperativeMatrixSupportedStages);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.computeDerivativeGroupQuads);
    encoder->EncodeUInt32Value(value.computeDerivativeGroupLinear);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.meshAndTaskShaderDerivatives);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeAV1ProfileInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stdProfile);
    encoder->EncodeUInt32Value(value.filmGrainSupport);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeAV1CapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.maxLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeAV1SessionParametersCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdSequenceHeader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeAV1PictureInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdPictureInfo);
    encoder->EncodeInt32Array(value.referenceNameSlotIndices, VK_MAX_VIDEO_AV1_REFERENCES_PER_FRAME_KHR);
    encoder->EncodeUInt32Value(value.frameHeaderOffset);
    encoder->EncodeUInt32Value(value.tileCount);
    encoder->EncodeUInt32Array(value.pTileOffsets, value.tileCount);
    encoder->EncodeUInt32Array(value.pTileSizes, value.tileCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeAV1DpbSlotInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdReferenceInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoEncodeAV1FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.videoEncodeAV1);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1CapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.maxLevel);
    EncodeStruct(encoder, value.codedPictureAlignment);
    EncodeStruct(encoder, value.maxTiles);
    EncodeStruct(encoder, value.minTileSize);
    EncodeStruct(encoder, value.maxTileSize);
    encoder->EncodeFlagsValue(value.superblockSizes);
    encoder->EncodeUInt32Value(value.maxSingleReferenceCount);
    encoder->EncodeUInt32Value(value.singleReferenceNameMask);
    encoder->EncodeUInt32Value(value.maxUnidirectionalCompoundReferenceCount);
    encoder->EncodeUInt32Value(value.maxUnidirectionalCompoundGroup1ReferenceCount);
    encoder->EncodeUInt32Value(value.unidirectionalCompoundReferenceNameMask);
    encoder->EncodeUInt32Value(value.maxBidirectionalCompoundReferenceCount);
    encoder->EncodeUInt32Value(value.maxBidirectionalCompoundGroup1ReferenceCount);
    encoder->EncodeUInt32Value(value.maxBidirectionalCompoundGroup2ReferenceCount);
    encoder->EncodeUInt32Value(value.bidirectionalCompoundReferenceNameMask);
    encoder->EncodeUInt32Value(value.maxTemporalLayerCount);
    encoder->EncodeUInt32Value(value.maxSpatialLayerCount);
    encoder->EncodeUInt32Value(value.maxOperatingPoints);
    encoder->EncodeUInt32Value(value.minQIndex);
    encoder->EncodeUInt32Value(value.maxQIndex);
    encoder->EncodeUInt32Value(value.prefersGopRemainingFrames);
    encoder->EncodeUInt32Value(value.requiresGopRemainingFrames);
    encoder->EncodeFlagsValue(value.stdSyntaxFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1QIndexKHR& value)
{
    encoder->EncodeUInt32Value(value.intraQIndex);
    encoder->EncodeUInt32Value(value.predictiveQIndex);
    encoder->EncodeUInt32Value(value.bipredictiveQIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1QualityLevelPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.preferredRateControlFlags);
    encoder->EncodeUInt32Value(value.preferredGopFrameCount);
    encoder->EncodeUInt32Value(value.preferredKeyFramePeriod);
    encoder->EncodeUInt32Value(value.preferredConsecutiveBipredictiveFrameCount);
    encoder->EncodeUInt32Value(value.preferredTemporalLayerCount);
    EncodeStruct(encoder, value.preferredConstantQIndex);
    encoder->EncodeUInt32Value(value.preferredMaxSingleReferenceCount);
    encoder->EncodeUInt32Value(value.preferredSingleReferenceNameMask);
    encoder->EncodeUInt32Value(value.preferredMaxUnidirectionalCompoundReferenceCount);
    encoder->EncodeUInt32Value(value.preferredMaxUnidirectionalCompoundGroup1ReferenceCount);
    encoder->EncodeUInt32Value(value.preferredUnidirectionalCompoundReferenceNameMask);
    encoder->EncodeUInt32Value(value.preferredMaxBidirectionalCompoundReferenceCount);
    encoder->EncodeUInt32Value(value.preferredMaxBidirectionalCompoundGroup1ReferenceCount);
    encoder->EncodeUInt32Value(value.preferredMaxBidirectionalCompoundGroup2ReferenceCount);
    encoder->EncodeUInt32Value(value.preferredBidirectionalCompoundReferenceNameMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1SessionCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.useMaxLevel);
    encoder->EncodeEnumValue(value.maxLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1SessionParametersCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdSequenceHeader);
    EncodeStructPtr(encoder, value.pStdDecoderModelInfo);
    encoder->EncodeUInt32Value(value.stdOperatingPointCount);
    EncodeStructArray(encoder, value.pStdOperatingPoints, value.stdOperatingPointCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1PictureInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.predictionMode);
    encoder->EncodeEnumValue(value.rateControlGroup);
    encoder->EncodeUInt32Value(value.constantQIndex);
    EncodeStructPtr(encoder, value.pStdPictureInfo);
    encoder->EncodeInt32Array(value.referenceNameSlotIndices, VK_MAX_VIDEO_AV1_REFERENCES_PER_FRAME_KHR);
    encoder->EncodeUInt32Value(value.primaryReferenceCdfOnly);
    encoder->EncodeUInt32Value(value.generateObuExtensionHeader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1DpbSlotInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdReferenceInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1ProfileInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stdProfile);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1FrameSizeKHR& value)
{
    encoder->EncodeUInt32Value(value.intraFrameSize);
    encoder->EncodeUInt32Value(value.predictiveFrameSize);
    encoder->EncodeUInt32Value(value.bipredictiveFrameSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1GopRemainingFrameInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.useGopRemainingFrames);
    encoder->EncodeUInt32Value(value.gopRemainingIntra);
    encoder->EncodeUInt32Value(value.gopRemainingPredictive);
    encoder->EncodeUInt32Value(value.gopRemainingBipredictive);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1RateControlInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.gopFrameCount);
    encoder->EncodeUInt32Value(value.keyFramePeriod);
    encoder->EncodeUInt32Value(value.consecutiveBipredictiveFrameCount);
    encoder->EncodeUInt32Value(value.temporalLayerCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1RateControlLayerInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.useMinQIndex);
    EncodeStruct(encoder, value.minQIndex);
    encoder->EncodeUInt32Value(value.useMaxQIndex);
    EncodeStruct(encoder, value.maxQIndex);
    encoder->EncodeUInt32Value(value.useMaxFrameSize);
    EncodeStruct(encoder, value.maxFrameSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoDecodeVP9FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.videoDecodeVP9);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeVP9ProfileInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stdProfile);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeVP9CapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.maxLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoDecodeVP9PictureInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pStdPictureInfo);
    encoder->EncodeInt32Array(value.referenceNameSlotIndices, VK_MAX_VIDEO_VP9_REFERENCES_PER_FRAME_KHR);
    encoder->EncodeUInt32Value(value.uncompressedHeaderOffset);
    encoder->EncodeUInt32Value(value.compressedHeaderOffset);
    encoder->EncodeUInt32Value(value.tilesOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoMaintenance1FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.videoMaintenance1);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoInlineQueryInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::QueryPoolWrapper>(value.queryPool);
    encoder->EncodeUInt32Value(value.firstQuery);
    encoder->EncodeUInt32Value(value.queryCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.unifiedImageLayouts);
    encoder->EncodeUInt32Value(value.unifiedImageLayoutsVideo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentFeedbackLoopInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.feedbackLoopEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCalibratedTimestampInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.timeDomain);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSetDescriptorBufferOffsetsInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.stageFlags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeUInt32Value(value.firstSet);
    encoder->EncodeUInt32Value(value.setCount);
    encoder->EncodeUInt32Array(value.pBufferIndices, value.setCount);
    encoder->EncodeUInt64Array(value.pOffsets, value.setCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindDescriptorBufferEmbeddedSamplersInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.stageFlags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeUInt32Value(value.set);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyMemoryIndirectCommandKHR& value)
{
    encoder->EncodeUInt64Value(value.srcAddress);
    encoder->EncodeUInt64Value(value.dstAddress);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyMemoryIndirectInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.srcCopyFlags);
    encoder->EncodeFlagsValue(value.dstCopyFlags);
    encoder->EncodeUInt32Value(value.copyCount);
    EncodeStruct(encoder, value.copyAddressRange);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyMemoryToImageIndirectCommandKHR& value)
{
    encoder->EncodeUInt64Value(value.srcAddress);
    encoder->EncodeUInt32Value(value.bufferRowLength);
    encoder->EncodeUInt32Value(value.bufferImageHeight);
    EncodeStruct(encoder, value.imageSubresource);
    EncodeStruct(encoder, value.imageOffset);
    EncodeStruct(encoder, value.imageExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyMemoryToImageIndirectInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.srcCopyFlags);
    encoder->EncodeUInt32Value(value.copyCount);
    EncodeStruct(encoder, value.copyAddressRange);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.dstImage);
    encoder->EncodeEnumValue(value.dstImageLayout);
    EncodeStructArray(encoder, value.pImageSubresources, value.copyCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.indirectMemoryCopy);
    encoder->EncodeUInt32Value(value.indirectMemoryToImageCopy);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.supportedQueues);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeIntraRefreshCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.intraRefreshModes);
    encoder->EncodeUInt32Value(value.maxIntraRefreshCycleDuration);
    encoder->EncodeUInt32Value(value.maxIntraRefreshActiveReferencePictures);
    encoder->EncodeUInt32Value(value.partitionIndependentIntraRefreshRegions);
    encoder->EncodeUInt32Value(value.nonRectangularIntraRefreshRegions);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeSessionIntraRefreshCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.intraRefreshMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeIntraRefreshInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.intraRefreshCycleDuration);
    encoder->EncodeUInt32Value(value.intraRefreshIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoReferenceIntraRefreshInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dirtyIntraRefreshRegions);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.videoEncodeIntraRefresh);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeQuantizationMapCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.maxQuantizationMapExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoFormatQuantizationMapPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.quantizationMapTexelSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeQuantizationMapInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageViewWrapper>(value.quantizationMap);
    EncodeStruct(encoder, value.quantizationMapExtent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.quantizationMapTexelSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.videoEncodeQuantizationMap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH264QuantizationMapCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeInt32Value(value.minQpDelta);
    encoder->EncodeInt32Value(value.maxQpDelta);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeH265QuantizationMapCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeInt32Value(value.minQpDelta);
    encoder->EncodeInt32Value(value.maxQpDelta);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoFormatH265QuantizationMapPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.compatibleCtbSizes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeAV1QuantizationMapCapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeInt32Value(value.minQIndexDelta);
    encoder->EncodeInt32Value(value.maxQIndexDelta);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoFormatAV1QuantizationMapPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.compatibleSuperblockSizes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderRelaxedExtendedInstruction);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance7FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance7);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance7PropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.robustFragmentShadingRateAttachmentAccess);
    encoder->EncodeUInt32Value(value.separateDepthStencilAttachmentAccess);
    encoder->EncodeUInt32Value(value.maxDescriptorSetTotalUniformBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetTotalStorageBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetTotalBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindTotalUniformBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindTotalStorageBuffersDynamic);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindTotalBuffersDynamic);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLayeredApiPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.vendorID);
    encoder->EncodeUInt32Value(value.deviceID);
    encoder->EncodeEnumValue(value.layeredAPI);
    encoder->EncodeString(value.deviceName);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLayeredApiPropertiesListKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.layeredApiCount);
    EncodeStructArray(encoder, value.pLayeredApis, value.layeredApiCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLayeredApiVulkanPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.properties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFaultFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceFault);
    encoder->EncodeUInt32Value(value.deviceFaultVendorBinary);
    encoder->EncodeUInt32Value(value.deviceFaultReportMasked);
    encoder->EncodeUInt32Value(value.deviceFaultDeviceLostOnMasked);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFaultPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxDeviceFaultCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceFaultAddressInfoKHR& value)
{
    encoder->EncodeEnumValue(value.addressType);
    encoder->EncodeUInt64Value(value.reportedAddress);
    encoder->EncodeUInt64Value(value.addressPrecision);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceFaultVendorInfoKHR& value)
{
    encoder->EncodeString(value.description);
    encoder->EncodeUInt64Value(value.vendorFaultCode);
    encoder->EncodeUInt64Value(value.vendorFaultData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceFaultInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.groupId);
    encoder->EncodeString(value.description);
    EncodeStruct(encoder, value.faultAddressInfo);
    EncodeStruct(encoder, value.instructionAddressInfo);
    EncodeStruct(encoder, value.vendorInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceFaultDebugInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.vendorBinarySize);
    encoder->EncodeVoidArray(value.pVendorBinaryData, value.vendorBinarySize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceFaultVendorBinaryHeaderVersionOneKHR& value)
{
    encoder->EncodeUInt32Value(value.headerSize);
    encoder->EncodeEnumValue(value.headerVersion);
    encoder->EncodeUInt32Value(value.vendorID);
    encoder->EncodeUInt32Value(value.deviceID);
    encoder->EncodeUInt32Value(value.driverVersion);
    encoder->EncodeUInt8Array(value.pipelineCacheUUID, VK_UUID_SIZE);
    encoder->EncodeUInt32Value(value.applicationNameOffset);
    encoder->EncodeUInt32Value(value.applicationVersion);
    encoder->EncodeUInt32Value(value.engineNameOffset);
    encoder->EncodeUInt32Value(value.engineVersion);
    encoder->EncodeUInt32Value(value.apiVersion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryBarrierAccessFlags3KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.srcAccessMask3);
    encoder->EncodeFlags64Value(value.dstAccessMask3);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance8FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance8);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderFmaFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderFmaFloat16);
    encoder->EncodeUInt32Value(value.shaderFmaFloat32);
    encoder->EncodeUInt32Value(value.shaderFmaFloat64);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance9FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance9);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance9PropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.image2DViewOf3DSparse);
    encoder->EncodeEnumValue(value.defaultVertexAttributeValue);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyOwnershipTransferPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.optimalImageTransferToQueueFamilies);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.videoEncodeFeedback2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeFeedback2CapabilitiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxPerPartitionFeedbackEntries);
    encoder->EncodeFlagsValue(value.supportedPerPartitionEncodeFeedbackFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxPerPartitionFeedbackEntries);
    encoder->EncodeFlagsValue(value.perPartitionEncodeFeedbackFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDepthClampZeroOneFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.depthClampZeroOne);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRobustness2FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.robustBufferAccess2);
    encoder->EncodeUInt32Value(value.robustImageAccess2);
    encoder->EncodeUInt32Value(value.nullDescriptor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRobustness2PropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.robustStorageBufferAccessSizeAlignment);
    encoder->EncodeUInt64Value(value.robustUniformBufferAccessSizeAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentModeFifoLatestReady);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMicromapUsageKHR& value)
{
    encoder->EncodeUInt32Value(value.count);
    encoder->EncodeUInt32Value(value.subdivisionLevel);
    encoder->EncodeEnumValue(value.format);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureGeometryMicromapDataKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.usageCountsCount);
    EncodeStructArray(encoder, value.pUsageCounts, value.usageCountsCount);
    EncodeStructArray2D(encoder, value.ppUsageCounts, value.usageCountsCount, 1);
    encoder->EncodeUInt64Value(value.data);
    encoder->EncodeUInt64Value(value.triangleArray);
    encoder->EncodeUInt64Value(value.triangleArrayStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceOpacityMicromapFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.micromap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceOpacityMicromapPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxOpacity2StateSubdivisionLevel);
    encoder->EncodeUInt32Value(value.maxOpacity4StateSubdivisionLevel);
    encoder->EncodeUInt32Value(value.maxOpacityLossy4StateSubdivisionLevel);
    encoder->EncodeUInt64Value(value.maxMicromapTriangles);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMicromapTriangleKHR& value)
{
    encoder->EncodeUInt32Value(value.dataOffset);
    encoder->EncodeUInt16Value(value.subdivisionLevel);
    encoder->EncodeUInt16Value(value.format);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureTrianglesOpacityMicromapKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.indexType);
    encoder->EncodeUInt64Value(value.indexBuffer);
    encoder->EncodeUInt64Value(value.indexStride);
    encoder->EncodeUInt32Value(value.baseTriangle);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.micromap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance10FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance10);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance10PropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rgba4OpaqueBlackSwizzled);
    encoder->EncodeUInt32Value(value.resolveSrgbFormatAppliesTransferFunction);
    encoder->EncodeUInt32Value(value.resolveSrgbFormatSupportsTransferFunctionControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingEndInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingAttachmentFlagsInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkResolveImageModeInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.resolveMode);
    encoder->EncodeEnumValue(value.stencilResolveMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineLibraryGroupHandles);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance11FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance11);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.optimalImageTransferGranularity);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFormatProperties4KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.linearTilingFeatures);
    encoder->EncodeFlags64Value(value.optimalTilingFeatures);
    encoder->EncodeFlags64Value(value.bufferFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageUsageFlags2CreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.usage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageCreateFlags2CreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewUsage2CreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.usage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExtendedFlagsFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.extendedFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageStencilUsage2CreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.stencilUsage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSharedPresentSurfaceCapabilities2KHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.sharedPresentSupportedUsageFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance12FeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maintenance12);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMaintenance12PropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxInputAttachmentIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugReportCallbackCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeFunctionPtr(value.pfnCallback);
    encoder->EncodeVoidPtr(value.pUserData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRasterizationStateRasterizationOrderAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.rasterizationOrder);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugMarkerObjectNameInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.objectType);
    encoder->EncodeUInt64Value(vulkan_wrappers::GetWrappedId(value.object, value.objectType));
    encoder->EncodeString(value.pObjectName);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugMarkerObjectTagInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.objectType);
    encoder->EncodeUInt64Value(vulkan_wrappers::GetWrappedId(value.object, value.objectType));
    encoder->EncodeUInt64Value(value.tagName);
    encoder->EncodeSizeTValue(value.tagSize);
    encoder->EncodeVoidArray(value.pTag, value.tagSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugMarkerMarkerInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeString(value.pMarkerName);
    encoder->EncodeFloatArray(value.color, 4);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDedicatedAllocationImageCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dedicatedAllocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDedicatedAllocationBufferCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dedicatedAllocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDedicatedAllocationMemoryAllocateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTransformFeedbackFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.transformFeedback);
    encoder->EncodeUInt32Value(value.geometryStreams);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTransformFeedbackPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxTransformFeedbackStreams);
    encoder->EncodeUInt32Value(value.maxTransformFeedbackBuffers);
    encoder->EncodeUInt64Value(value.maxTransformFeedbackBufferSize);
    encoder->EncodeUInt32Value(value.maxTransformFeedbackStreamDataSize);
    encoder->EncodeUInt32Value(value.maxTransformFeedbackBufferDataSize);
    encoder->EncodeUInt32Value(value.maxTransformFeedbackBufferDataStride);
    encoder->EncodeUInt32Value(value.transformFeedbackQueries);
    encoder->EncodeUInt32Value(value.transformFeedbackStreamsLinesTriangles);
    encoder->EncodeUInt32Value(value.transformFeedbackRasterizationStreamSelect);
    encoder->EncodeUInt32Value(value.transformFeedbackDraw);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRasterizationStateStreamCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.rasterizationStream);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewHandleInfoNVX& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageViewWrapper>(value.imageView);
    encoder->EncodeEnumValue(value.descriptorType);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SamplerWrapper>(value.sampler);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewAddressPropertiesNVX& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.deviceAddress);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTextureLODGatherFormatPropertiesAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.supportsTextureGatherLODBiasAMD);
}

void EncodeStruct(ParameterEncoder* encoder, const VkShaderResourceUsageAMD& value)
{
    encoder->EncodeUInt32Value(value.numUsedVgprs);
    encoder->EncodeUInt32Value(value.numUsedSgprs);
    encoder->EncodeUInt32Value(value.ldsSizePerLocalWorkGroup);
    encoder->EncodeSizeTValue(value.ldsUsageSizeInBytes);
    encoder->EncodeSizeTValue(value.scratchMemUsageInBytes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkShaderStatisticsInfoAMD& value)
{
    encoder->EncodeFlagsValue(value.shaderStageMask);
    EncodeStruct(encoder, value.resourceUsage);
    encoder->EncodeUInt32Value(value.numPhysicalVgprs);
    encoder->EncodeUInt32Value(value.numPhysicalSgprs);
    encoder->EncodeUInt32Value(value.numAvailableVgprs);
    encoder->EncodeUInt32Value(value.numAvailableSgprs);
    encoder->EncodeUInt32Array(value.computeWorkGroupSize, 3);
}

void EncodeStruct(ParameterEncoder* encoder, const VkStreamDescriptorSurfaceCreateInfoGGP& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.streamDescriptor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCornerSampledImageFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cornerSampledImage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalImageFormatPropertiesNV& value)
{
    EncodeStruct(encoder, value.imageFormatProperties);
    encoder->EncodeFlagsValue(value.externalMemoryFeatures);
    encoder->EncodeFlagsValue(value.exportFromImportedHandleTypes);
    encoder->EncodeFlagsValue(value.compatibleHandleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalMemoryImageCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExportMemoryAllocateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportMemoryWin32HandleInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleType);
    encoder->EncodeVoidPtr(value.handle);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExportMemoryWin32HandleInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pAttributes);
    encoder->EncodeUInt32Value(value.dwAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWin32KeyedMutexAcquireReleaseInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.acquireCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DeviceMemoryWrapper>(value.pAcquireSyncs, value.acquireCount);
    encoder->EncodeUInt64Array(value.pAcquireKeys, value.acquireCount);
    encoder->EncodeUInt32Array(value.pAcquireTimeoutMilliseconds, value.acquireCount);
    encoder->EncodeUInt32Value(value.releaseCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DeviceMemoryWrapper>(value.pReleaseSyncs, value.releaseCount);
    encoder->EncodeUInt64Array(value.pReleaseKeys, value.releaseCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkValidationFlagsEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.disabledValidationCheckCount);
    encoder->EncodeEnumArray(value.pDisabledValidationChecks, value.disabledValidationCheckCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkViSurfaceCreateInfoNN& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.window);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewASTCDecodeModeEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.decodeMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceASTCDecodeFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.decodeModeSharedExponent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkConditionalRenderingBeginInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceConditionalRenderingFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.conditionalRendering);
    encoder->EncodeUInt32Value(value.inheritedConditionalRendering);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferInheritanceConditionalRenderingInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.conditionalRenderingEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkViewportWScalingNV& value)
{
    encoder->EncodeFloatValue(value.xcoeff);
    encoder->EncodeFloatValue(value.ycoeff);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineViewportWScalingStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.viewportWScalingEnable);
    encoder->EncodeUInt32Value(value.viewportCount);
    EncodeStructArray(encoder, value.pViewportWScalings, value.viewportCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceCapabilities2EXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.minImageCount);
    encoder->EncodeUInt32Value(value.maxImageCount);
    EncodeStruct(encoder, value.currentExtent);
    EncodeStruct(encoder, value.minImageExtent);
    EncodeStruct(encoder, value.maxImageExtent);
    encoder->EncodeUInt32Value(value.maxImageArrayLayers);
    encoder->EncodeFlagsValue(value.supportedTransforms);
    encoder->EncodeEnumValue(value.currentTransform);
    encoder->EncodeFlagsValue(value.supportedCompositeAlpha);
    encoder->EncodeFlagsValue(value.supportedUsageFlags);
    encoder->EncodeFlagsValue(value.supportedSurfaceCounters);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayPowerInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.powerState);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceEventInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.deviceEvent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayEventInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.displayEvent);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainCounterCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.surfaceCounters);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRefreshCycleDurationGOOGLE& value)
{
    encoder->EncodeUInt64Value(value.refreshDuration);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPastPresentationTimingGOOGLE& value)
{
    encoder->EncodeUInt32Value(value.presentID);
    encoder->EncodeUInt64Value(value.desiredPresentTime);
    encoder->EncodeUInt64Value(value.actualPresentTime);
    encoder->EncodeUInt64Value(value.earliestPresentTime);
    encoder->EncodeUInt64Value(value.presentMargin);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentTimeGOOGLE& value)
{
    encoder->EncodeUInt32Value(value.presentID);
    encoder->EncodeUInt64Value(value.desiredPresentTime);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentTimesInfoGOOGLE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainCount);
    EncodeStructArray(encoder, value.pTimes, value.swapchainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.perViewPositionAllComponents);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMultiviewPerViewAttributesInfoNVX& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.perViewAttributes);
    encoder->EncodeUInt32Value(value.perViewAttributesPositionXOnly);
}

void EncodeStruct(ParameterEncoder* encoder, const VkViewportSwizzleNV& value)
{
    encoder->EncodeEnumValue(value.x);
    encoder->EncodeEnumValue(value.y);
    encoder->EncodeEnumValue(value.z);
    encoder->EncodeEnumValue(value.w);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineViewportSwizzleStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.viewportCount);
    EncodeStructArray(encoder, value.pViewportSwizzles, value.viewportCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDiscardRectanglePropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxDiscardRectangles);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineDiscardRectangleStateCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.discardRectangleMode);
    encoder->EncodeUInt32Value(value.discardRectangleCount);
    EncodeStructArray(encoder, value.pDiscardRectangles, value.discardRectangleCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceConservativeRasterizationPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFloatValue(value.primitiveOverestimationSize);
    encoder->EncodeFloatValue(value.maxExtraPrimitiveOverestimationSize);
    encoder->EncodeFloatValue(value.extraPrimitiveOverestimationSizeGranularity);
    encoder->EncodeUInt32Value(value.primitiveUnderestimation);
    encoder->EncodeUInt32Value(value.conservativePointAndLineRasterization);
    encoder->EncodeUInt32Value(value.degenerateTrianglesRasterized);
    encoder->EncodeUInt32Value(value.degenerateLinesRasterized);
    encoder->EncodeUInt32Value(value.fullyCoveredFragmentShaderInputVariable);
    encoder->EncodeUInt32Value(value.conservativeRasterizationPostDepthCoverage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRasterizationConservativeStateCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.conservativeRasterizationMode);
    encoder->EncodeFloatValue(value.extraPrimitiveOverestimationSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDepthClipEnableFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.depthClipEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRasterizationDepthClipStateCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.depthClipEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkXYColorEXT& value)
{
    encoder->EncodeFloatValue(value.x);
    encoder->EncodeFloatValue(value.y);
}

void EncodeStruct(ParameterEncoder* encoder, const VkHdrMetadataEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.displayPrimaryRed);
    EncodeStruct(encoder, value.displayPrimaryGreen);
    EncodeStruct(encoder, value.displayPrimaryBlue);
    EncodeStruct(encoder, value.whitePoint);
    encoder->EncodeFloatValue(value.maxLuminance);
    encoder->EncodeFloatValue(value.minLuminance);
    encoder->EncodeFloatValue(value.maxContentLightLevel);
    encoder->EncodeFloatValue(value.maxFrameAverageLightLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.relaxedLineRasterization);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIOSSurfaceCreateInfoMVK& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.pView);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMacOSSurfaceCreateInfoMVK& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.pView);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugUtilsLabelEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeString(value.pLabelName);
    encoder->EncodeFloatArray(value.color, 4);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugUtilsObjectNameInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.objectType);
    encoder->EncodeUInt64Value(vulkan_wrappers::GetWrappedId(value.objectHandle, value.objectType));
    encoder->EncodeString(value.pObjectName);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugUtilsMessengerCallbackDataEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeString(value.pMessageIdName);
    encoder->EncodeInt32Value(value.messageIdNumber);
    encoder->EncodeString(value.pMessage);
    encoder->EncodeUInt32Value(value.queueLabelCount);
    EncodeStructArray(encoder, value.pQueueLabels, value.queueLabelCount);
    encoder->EncodeUInt32Value(value.cmdBufLabelCount);
    EncodeStructArray(encoder, value.pCmdBufLabels, value.cmdBufLabelCount);
    encoder->EncodeUInt32Value(value.objectCount);
    EncodeStructArray(encoder, value.pObjects, value.objectCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugUtilsMessengerCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeFlagsValue(value.messageSeverity);
    encoder->EncodeFlagsValue(value.messageType);
    encoder->EncodeFunctionPtr(value.pfnUserCallback);
    encoder->EncodeVoidPtr(value.pUserData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDebugUtilsObjectTagInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.objectType);
    encoder->EncodeUInt64Value(vulkan_wrappers::GetWrappedId(value.objectHandle, value.objectType));
    encoder->EncodeUInt64Value(value.tagName);
    encoder->EncodeSizeTValue(value.tagSize);
    encoder->EncodeVoidArray(value.pTag, value.tagSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAndroidHardwareBufferUsageANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.androidHardwareBufferUsage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAndroidHardwareBufferPropertiesANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.allocationSize);
    encoder->EncodeUInt32Value(value.memoryTypeBits);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAndroidHardwareBufferFormatPropertiesANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeUInt64Value(value.externalFormat);
    encoder->EncodeFlagsValue(value.formatFeatures);
    EncodeStruct(encoder, value.samplerYcbcrConversionComponents);
    encoder->EncodeEnumValue(value.suggestedYcbcrModel);
    encoder->EncodeEnumValue(value.suggestedYcbcrRange);
    encoder->EncodeEnumValue(value.suggestedXChromaOffset);
    encoder->EncodeEnumValue(value.suggestedYChromaOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportAndroidHardwareBufferInfoANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVoidPtr(value.buffer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryGetAndroidHardwareBufferInfoANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalFormatANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.externalFormat);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAndroidHardwareBufferFormatProperties2ANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeUInt64Value(value.externalFormat);
    encoder->EncodeFlags64Value(value.formatFeatures);
    EncodeStruct(encoder, value.samplerYcbcrConversionComponents);
    encoder->EncodeEnumValue(value.suggestedYcbcrModel);
    encoder->EncodeEnumValue(value.suggestedYcbcrRange);
    encoder->EncodeEnumValue(value.suggestedXChromaOffset);
    encoder->EncodeEnumValue(value.suggestedYChromaOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGpaPerfBlockPropertiesAMD& value)
{
    encoder->EncodeEnumValue(value.blockType);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.instanceCount);
    encoder->EncodeUInt32Value(value.maxEventID);
    encoder->EncodeUInt32Value(value.maxGlobalOnlyCounters);
    encoder->EncodeUInt32Value(value.maxGlobalSharedCounters);
    encoder->EncodeUInt32Value(value.maxStreamingCounters);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceGpaFeaturesAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.perfCounters);
    encoder->EncodeUInt32Value(value.streamingPerfCounters);
    encoder->EncodeUInt32Value(value.sqThreadTracing);
    encoder->EncodeUInt32Value(value.clockModes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceGpaPropertiesAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.maxSqttSeBufferSize);
    encoder->EncodeUInt32Value(value.shaderEngineCount);
    encoder->EncodeUInt32Value(value.perfBlockCount);
    EncodeStructArray(encoder, value.pPerfBlocks, value.perfBlockCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceGpaProperties2AMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.revisionId);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGpaPerfCounterAMD& value)
{
    encoder->EncodeEnumValue(value.blockType);
    encoder->EncodeUInt32Value(value.blockInstance);
    encoder->EncodeUInt32Value(value.eventID);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGpaSampleBeginInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.sampleType);
    encoder->EncodeUInt32Value(value.sampleInternalOperations);
    encoder->EncodeUInt32Value(value.cacheFlushOnCounterCollection);
    encoder->EncodeUInt32Value(value.sqShaderMaskEnable);
    encoder->EncodeFlagsValue(value.sqShaderMask);
    encoder->EncodeUInt32Value(value.perfCounterCount);
    EncodeStructArray(encoder, value.pPerfCounters, value.perfCounterCount);
    encoder->EncodeUInt32Value(value.streamingPerfTraceSampleInterval);
    encoder->EncodeUInt64Value(value.perfCounterDeviceMemoryLimit);
    encoder->EncodeUInt32Value(value.sqThreadTraceEnable);
    encoder->EncodeUInt32Value(value.sqThreadTraceSuppressInstructionTokens);
    encoder->EncodeUInt64Value(value.sqThreadTraceDeviceMemoryLimit);
    encoder->EncodeFlagsValue(value.timingPreSample);
    encoder->EncodeFlagsValue(value.timingPostSample);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGpaDeviceClockModeInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.clockMode);
    encoder->EncodeFloatValue(value.memoryClockRatioToPeak);
    encoder->EncodeFloatValue(value.engineClockRatioToPeak);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGpaDeviceGetClockInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFloatValue(value.memoryClockRatioToPeak);
    encoder->EncodeFloatValue(value.engineClockRatioToPeak);
    encoder->EncodeUInt32Value(value.memoryClockFrequency);
    encoder->EncodeUInt32Value(value.engineClockFrequency);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGpaSessionCreateInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::GpaSessionAMDWrapper>(value.secondaryCopySource);
}

void EncodeStruct(ParameterEncoder* encoder, const VkHostAddressRangeEXT& value)
{
    encoder->EncodeVoidArray(value.address, value.size);
    encoder->EncodeSizeTValue(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkHostAddressRangeConstEXT& value)
{
    encoder->EncodeVoidArray(value.address, value.size);
    encoder->EncodeSizeTValue(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTexelBufferDescriptorInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
    EncodeStruct(encoder, value.addressRange);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageDescriptorInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pView);
    encoder->EncodeEnumValue(value.layout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorViewCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorARMWrapper>(value.tensor);
    encoder->EncodeEnumValue(value.format);
}

void EncodeStruct(ParameterEncoder* encoder, const VkResourceDescriptorInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    switch (value.type)
    {
        case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
        case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
        case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
        case VK_DESCRIPTOR_TYPE_BLOCK_MATCH_IMAGE_QCOM:
        case VK_DESCRIPTOR_TYPE_SAMPLE_WEIGHT_IMAGE_QCOM:
        {
            EncodeStructPtr(encoder, value.data.pImage);
            break;
        }
        case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
        case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
        {
            EncodeStructPtr(encoder, value.data.pTexelBuffer);
            break;
        }
        case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
        case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
        case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
        case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_NV:
        case VK_DESCRIPTOR_TYPE_PARTITIONED_ACCELERATION_STRUCTURE_NV:
        {
            EncodeStructPtr(encoder, value.data.pAddressRange);
            break;
        }
        case VK_DESCRIPTOR_TYPE_TENSOR_ARM:
        {
            EncodeStructPtr(encoder, value.data.pTensorARM);
            break;
        }
        default:
            break;
    }
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindHeapInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.heapRange);
    encoder->EncodeUInt64Value(value.reservedRangeOffset);
    encoder->EncodeUInt64Value(value.reservedRangeSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPushDataInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.offset);
    EncodeStruct(encoder, value.data);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorMappingSourceConstantOffsetEXT& value)
{
    encoder->EncodeUInt32Value(value.heapOffset);
    encoder->EncodeUInt32Value(value.heapArrayStride);
    EncodeStructPtr(encoder, value.pEmbeddedSampler);
    encoder->EncodeUInt32Value(value.samplerHeapOffset);
    encoder->EncodeUInt32Value(value.samplerHeapArrayStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorMappingSourcePushIndexEXT& value)
{
    encoder->EncodeUInt32Value(value.heapOffset);
    encoder->EncodeUInt32Value(value.pushOffset);
    encoder->EncodeUInt32Value(value.heapIndexStride);
    encoder->EncodeUInt32Value(value.heapArrayStride);
    EncodeStructPtr(encoder, value.pEmbeddedSampler);
    encoder->EncodeUInt32Value(value.useCombinedImageSamplerIndex);
    encoder->EncodeUInt32Value(value.samplerHeapOffset);
    encoder->EncodeUInt32Value(value.samplerPushOffset);
    encoder->EncodeUInt32Value(value.samplerHeapIndexStride);
    encoder->EncodeUInt32Value(value.samplerHeapArrayStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorMappingSourceIndirectIndexEXT& value)
{
    encoder->EncodeUInt32Value(value.heapOffset);
    encoder->EncodeUInt32Value(value.pushOffset);
    encoder->EncodeUInt32Value(value.addressOffset);
    encoder->EncodeUInt32Value(value.heapIndexStride);
    encoder->EncodeUInt32Value(value.heapArrayStride);
    EncodeStructPtr(encoder, value.pEmbeddedSampler);
    encoder->EncodeUInt32Value(value.useCombinedImageSamplerIndex);
    encoder->EncodeUInt32Value(value.samplerHeapOffset);
    encoder->EncodeUInt32Value(value.samplerPushOffset);
    encoder->EncodeUInt32Value(value.samplerAddressOffset);
    encoder->EncodeUInt32Value(value.samplerHeapIndexStride);
    encoder->EncodeUInt32Value(value.samplerHeapArrayStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorMappingSourceHeapDataEXT& value)
{
    encoder->EncodeUInt32Value(value.heapOffset);
    encoder->EncodeUInt32Value(value.pushOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorMappingSourceIndirectAddressEXT& value)
{
    encoder->EncodeUInt32Value(value.pushOffset);
    encoder->EncodeUInt32Value(value.addressOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorMappingSourceShaderRecordIndexEXT& value)
{
    encoder->EncodeUInt32Value(value.heapOffset);
    encoder->EncodeUInt32Value(value.shaderRecordOffset);
    encoder->EncodeUInt32Value(value.heapIndexStride);
    encoder->EncodeUInt32Value(value.heapArrayStride);
    EncodeStructPtr(encoder, value.pEmbeddedSampler);
    encoder->EncodeUInt32Value(value.useCombinedImageSamplerIndex);
    encoder->EncodeUInt32Value(value.samplerHeapOffset);
    encoder->EncodeUInt32Value(value.samplerShaderRecordOffset);
    encoder->EncodeUInt32Value(value.samplerHeapIndexStride);
    encoder->EncodeUInt32Value(value.samplerHeapArrayStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorMappingSourceIndirectIndexArrayEXT& value)
{
    encoder->EncodeUInt32Value(value.heapOffset);
    encoder->EncodeUInt32Value(value.pushOffset);
    encoder->EncodeUInt32Value(value.addressOffset);
    encoder->EncodeUInt32Value(value.heapIndexStride);
    EncodeStructPtr(encoder, value.pEmbeddedSampler);
    encoder->EncodeUInt32Value(value.useCombinedImageSamplerIndex);
    encoder->EncodeUInt32Value(value.samplerHeapOffset);
    encoder->EncodeUInt32Value(value.samplerPushOffset);
    encoder->EncodeUInt32Value(value.samplerAddressOffset);
    encoder->EncodeUInt32Value(value.samplerHeapIndexStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetAndBindingMappingEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.descriptorSet);
    encoder->EncodeUInt32Value(value.firstBinding);
    encoder->EncodeUInt32Value(value.bindingCount);
    encoder->EncodeFlagsValue(value.resourceMask);
    encoder->EncodeEnumValue(value.source);
    switch (value.source)
    {
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_CONSTANT_OFFSET_EXT:
        {
            EncodeStruct(encoder, value.sourceData.constantOffset);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_PUSH_INDEX_EXT:
        {
            EncodeStruct(encoder, value.sourceData.pushIndex);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_INDIRECT_INDEX_EXT:
        {
            EncodeStruct(encoder, value.sourceData.indirectIndex);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_INDIRECT_INDEX_ARRAY_EXT:
        {
            EncodeStruct(encoder, value.sourceData.indirectIndexArray);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_RESOURCE_HEAP_DATA_EXT:
        {
            EncodeStruct(encoder, value.sourceData.heapData);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_DATA_EXT:
        {
            encoder->EncodeUInt32Value(value.sourceData.pushDataOffset);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_ADDRESS_EXT:
        {
            encoder->EncodeUInt32Value(value.sourceData.pushAddressOffset);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_INDIRECT_ADDRESS_EXT:
        {
            EncodeStruct(encoder, value.sourceData.indirectAddress);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_SHADER_RECORD_INDEX_EXT:
        {
            EncodeStruct(encoder, value.sourceData.shaderRecordIndex);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_SHADER_RECORD_DATA_EXT:
        {
            encoder->EncodeUInt32Value(value.sourceData.shaderRecordDataOffset);
            break;
        }
        case VK_DESCRIPTOR_MAPPING_SOURCE_SHADER_RECORD_ADDRESS_EXT:
        {
            encoder->EncodeUInt32Value(value.sourceData.shaderRecordAddressOffset);
            break;
        }
        default:
            break;
    }
}

void EncodeStruct(ParameterEncoder* encoder, const VkShaderDescriptorSetAndBindingMappingInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.mappingCount);
    EncodeStructArray(encoder, value.pMappings, value.mappingCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOpaqueCaptureDataCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorHeapFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.descriptorHeap);
    encoder->EncodeUInt32Value(value.descriptorHeapCaptureReplay);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorHeapPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.samplerHeapAlignment);
    encoder->EncodeUInt64Value(value.resourceHeapAlignment);
    encoder->EncodeUInt64Value(value.maxSamplerHeapSize);
    encoder->EncodeUInt64Value(value.maxResourceHeapSize);
    encoder->EncodeUInt64Value(value.minSamplerHeapReservedRange);
    encoder->EncodeUInt64Value(value.minSamplerHeapReservedRangeWithEmbedded);
    encoder->EncodeUInt64Value(value.minResourceHeapReservedRange);
    encoder->EncodeUInt64Value(value.samplerDescriptorSize);
    encoder->EncodeUInt64Value(value.imageDescriptorSize);
    encoder->EncodeUInt64Value(value.bufferDescriptorSize);
    encoder->EncodeUInt64Value(value.samplerDescriptorAlignment);
    encoder->EncodeUInt64Value(value.imageDescriptorAlignment);
    encoder->EncodeUInt64Value(value.bufferDescriptorAlignment);
    encoder->EncodeUInt64Value(value.maxPushDataSize);
    encoder->EncodeSizeTValue(value.imageCaptureReplayOpaqueDataSize);
    encoder->EncodeUInt32Value(value.maxDescriptorHeapEmbeddedSamplers);
    encoder->EncodeUInt32Value(value.samplerYcbcrConversionCount);
    encoder->EncodeUInt32Value(value.sparseDescriptorHeaps);
    encoder->EncodeUInt32Value(value.protectedDescriptorHeaps);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferInheritanceDescriptorHeapInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pSamplerHeapBindInfo);
    EncodeStructPtr(encoder, value.pResourceHeapBindInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerCustomBorderColorIndexCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.index);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerCustomBorderColorCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.customBorderColor);
    encoder->EncodeEnumValue(value.format);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsLayoutPushDataTokenNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pushDataOffset);
    encoder->EncodeUInt32Value(value.pushDataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubsampledImageFormatPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.subsampledImageDescriptorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorHeapTensorPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.tensorDescriptorSize);
    encoder->EncodeUInt64Value(value.tensorDescriptorAlignment);
    encoder->EncodeSizeTValue(value.tensorCaptureReplayOpaqueDataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentSampleCountInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    encoder->EncodeEnumArray(value.pColorAttachmentSamples, value.colorAttachmentCount);
    encoder->EncodeEnumValue(value.depthStencilAttachmentSamples);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSampleLocationEXT& value)
{
    encoder->EncodeFloatValue(value.x);
    encoder->EncodeFloatValue(value.y);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSampleLocationsInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.sampleLocationsPerPixel);
    EncodeStruct(encoder, value.sampleLocationGridSize);
    encoder->EncodeUInt32Value(value.sampleLocationsCount);
    EncodeStructArray(encoder, value.pSampleLocations, value.sampleLocationsCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAttachmentSampleLocationsEXT& value)
{
    encoder->EncodeUInt32Value(value.attachmentIndex);
    EncodeStruct(encoder, value.sampleLocationsInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassSampleLocationsEXT& value)
{
    encoder->EncodeUInt32Value(value.subpassIndex);
    EncodeStruct(encoder, value.sampleLocationsInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassSampleLocationsBeginInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.attachmentInitialSampleLocationsCount);
    EncodeStructArray(encoder, value.pAttachmentInitialSampleLocations, value.attachmentInitialSampleLocationsCount);
    encoder->EncodeUInt32Value(value.postSubpassSampleLocationsCount);
    EncodeStructArray(encoder, value.pPostSubpassSampleLocations, value.postSubpassSampleLocationsCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineSampleLocationsStateCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.sampleLocationsEnable);
    EncodeStruct(encoder, value.sampleLocationsInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSampleLocationsPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.sampleLocationSampleCounts);
    EncodeStruct(encoder, value.maxSampleLocationGridSize);
    encoder->EncodeFloatArray(value.sampleLocationCoordinateRange, 2);
    encoder->EncodeUInt32Value(value.sampleLocationSubPixelBits);
    encoder->EncodeUInt32Value(value.variableSampleLocations);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMultisamplePropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.maxSampleLocationGridSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.advancedBlendCoherentOperations);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.advancedBlendMaxColorAttachments);
    encoder->EncodeUInt32Value(value.advancedBlendIndependentBlend);
    encoder->EncodeUInt32Value(value.advancedBlendNonPremultipliedSrcColor);
    encoder->EncodeUInt32Value(value.advancedBlendNonPremultipliedDstColor);
    encoder->EncodeUInt32Value(value.advancedBlendCorrelatedOverlap);
    encoder->EncodeUInt32Value(value.advancedBlendAllOperations);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineColorBlendAdvancedStateCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.srcPremultiplied);
    encoder->EncodeUInt32Value(value.dstPremultiplied);
    encoder->EncodeEnumValue(value.blendOverlap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCoverageToColorStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.coverageToColorEnable);
    encoder->EncodeUInt32Value(value.coverageToColorLocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCoverageModulationStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.coverageModulationMode);
    encoder->EncodeUInt32Value(value.coverageModulationTableEnable);
    encoder->EncodeUInt32Value(value.coverageModulationTableCount);
    encoder->EncodeFloatArray(value.pCoverageModulationTable, value.coverageModulationTableCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderSMBuiltinsPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderSMCount);
    encoder->EncodeUInt32Value(value.shaderWarpsPerSM);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderSMBuiltinsFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderSMBuiltins);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrmFormatModifierPropertiesEXT& value)
{
    encoder->EncodeUInt64Value(value.drmFormatModifier);
    encoder->EncodeUInt32Value(value.drmFormatModifierPlaneCount);
    encoder->EncodeFlagsValue(value.drmFormatModifierTilingFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrmFormatModifierPropertiesListEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.drmFormatModifierCount);
    EncodeStructArray(encoder, value.pDrmFormatModifierProperties, value.drmFormatModifierCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageDrmFormatModifierInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.drmFormatModifier);
    encoder->EncodeEnumValue(value.sharingMode);
    encoder->EncodeUInt32Value(value.queueFamilyIndexCount);
    encoder->EncodeUInt32Array(value.pQueueFamilyIndices, value.queueFamilyIndexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageDrmFormatModifierListCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.drmFormatModifierCount);
    encoder->EncodeUInt64Array(value.pDrmFormatModifiers, value.drmFormatModifierCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageDrmFormatModifierExplicitCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.drmFormatModifier);
    encoder->EncodeUInt32Value(value.drmFormatModifierPlaneCount);
    EncodeStructArray(encoder, value.pPlaneLayouts, value.drmFormatModifierPlaneCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageDrmFormatModifierPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.drmFormatModifier);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrmFormatModifierProperties2EXT& value)
{
    encoder->EncodeUInt64Value(value.drmFormatModifier);
    encoder->EncodeUInt32Value(value.drmFormatModifierPlaneCount);
    encoder->EncodeFlags64Value(value.drmFormatModifierTilingFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrmFormatModifierPropertiesList2EXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.drmFormatModifierCount);
    EncodeStructArray(encoder, value.pDrmFormatModifierProperties, value.drmFormatModifierCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkValidationCacheCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeSizeTValue(value.initialDataSize);
    encoder->EncodeVoidArray(value.pInitialData, value.initialDataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkShaderModuleValidationCacheCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ValidationCacheEXTWrapper>(value.validationCache);
}

void EncodeStruct(ParameterEncoder* encoder, const VkShadingRatePaletteNV& value)
{
    encoder->EncodeUInt32Value(value.shadingRatePaletteEntryCount);
    encoder->EncodeEnumArray(value.pShadingRatePaletteEntries, value.shadingRatePaletteEntryCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineViewportShadingRateImageStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shadingRateImageEnable);
    encoder->EncodeUInt32Value(value.viewportCount);
    EncodeStructArray(encoder, value.pShadingRatePalettes, value.viewportCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShadingRateImageFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shadingRateImage);
    encoder->EncodeUInt32Value(value.shadingRateCoarseSampleOrder);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShadingRateImagePropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.shadingRateTexelSize);
    encoder->EncodeUInt32Value(value.shadingRatePaletteSize);
    encoder->EncodeUInt32Value(value.shadingRateMaxCoarseSamples);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCoarseSampleLocationNV& value)
{
    encoder->EncodeUInt32Value(value.pixelX);
    encoder->EncodeUInt32Value(value.pixelY);
    encoder->EncodeUInt32Value(value.sample);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCoarseSampleOrderCustomNV& value)
{
    encoder->EncodeEnumValue(value.shadingRate);
    encoder->EncodeUInt32Value(value.sampleCount);
    encoder->EncodeUInt32Value(value.sampleLocationCount);
    EncodeStructArray(encoder, value.pSampleLocations, value.sampleLocationCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineViewportCoarseSampleOrderStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.sampleOrderType);
    encoder->EncodeUInt32Value(value.customSampleOrderCount);
    EncodeStructArray(encoder, value.pCustomSampleOrders, value.customSampleOrderCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRayTracingShaderGroupCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt32Value(value.generalShader);
    encoder->EncodeUInt32Value(value.closestHitShader);
    encoder->EncodeUInt32Value(value.anyHitShader);
    encoder->EncodeUInt32Value(value.intersectionShader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRayTracingPipelineCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.stageCount);
    EncodeStructArray(encoder, value.pStages, value.stageCount);
    encoder->EncodeUInt32Value(value.groupCount);
    EncodeStructArray(encoder, value.pGroups, value.groupCount);
    encoder->EncodeUInt32Value(value.maxRecursionDepth);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.basePipelineHandle);
    encoder->EncodeInt32Value(value.basePipelineIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeometryTrianglesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.vertexData);
    encoder->EncodeUInt64Value(value.vertexOffset);
    encoder->EncodeUInt32Value(value.vertexCount);
    encoder->EncodeUInt64Value(value.vertexStride);
    encoder->EncodeEnumValue(value.vertexFormat);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.indexData);
    encoder->EncodeUInt64Value(value.indexOffset);
    encoder->EncodeUInt32Value(value.indexCount);
    encoder->EncodeEnumValue(value.indexType);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.transformData);
    encoder->EncodeUInt64Value(value.transformOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeometryAABBNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.aabbData);
    encoder->EncodeUInt32Value(value.numAABBs);
    encoder->EncodeUInt32Value(value.stride);
    encoder->EncodeUInt64Value(value.offset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeometryDataNV& value)
{
    EncodeStruct(encoder, value.triangles);
    EncodeStruct(encoder, value.aabbs);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeometryNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.geometryType);
    EncodeStruct(encoder, value.geometry);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.instanceCount);
    encoder->EncodeUInt32Value(value.geometryCount);
    EncodeStructArray(encoder, value.pGeometries, value.geometryCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.compactedSize);
    EncodeStruct(encoder, value.info);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindAccelerationStructureMemoryInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureNVWrapper>(value.accelerationStructure);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.memoryOffset);
    encoder->EncodeUInt32Value(value.deviceIndexCount);
    encoder->EncodeUInt32Array(value.pDeviceIndices, value.deviceIndexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWriteDescriptorSetAccelerationStructureNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.accelerationStructureCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::AccelerationStructureNVWrapper>(value.pAccelerationStructures, value.accelerationStructureCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureMemoryRequirementsInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureNVWrapper>(value.accelerationStructure);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderGroupHandleSize);
    encoder->EncodeUInt32Value(value.maxRecursionDepth);
    encoder->EncodeUInt32Value(value.maxShaderGroupStride);
    encoder->EncodeUInt32Value(value.shaderGroupBaseAlignment);
    encoder->EncodeUInt64Value(value.maxGeometryCount);
    encoder->EncodeUInt64Value(value.maxInstanceCount);
    encoder->EncodeUInt64Value(value.maxTriangleCount);
    encoder->EncodeUInt32Value(value.maxDescriptorSetAccelerationStructures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTransformMatrixKHR& value)
{
    encoder->EncodeFloat2DMatrix(value.matrix, 3, 4);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAabbPositionsKHR& value)
{
    encoder->EncodeFloatValue(value.minX);
    encoder->EncodeFloatValue(value.minY);
    encoder->EncodeFloatValue(value.minZ);
    encoder->EncodeFloatValue(value.maxX);
    encoder->EncodeFloatValue(value.maxY);
    encoder->EncodeFloatValue(value.maxZ);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureInstanceKHR& value)
{
    EncodeStruct(encoder, value.transform);
    encoder->EncodeUInt32Value(value.instanceCustomIndex);
    encoder->EncodeUInt32Value(value.mask);
    encoder->EncodeUInt32Value(value.instanceShaderBindingTableRecordOffset);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.accelerationStructureReference);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.representativeFragmentTest);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRepresentativeFragmentTestStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.representativeFragmentTestEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageViewImageFormatInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.imageViewType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFilterCubicImageViewImageFormatPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.filterCubic);
    encoder->EncodeUInt32Value(value.filterCubicMinmax);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeMatrixConversion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.elapsedTimerQuery);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportMemoryHostPointerInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeVoidPtr(value.pHostPointer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryHostPointerPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryTypeBits);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalMemoryHostPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.minImportedHostPointerAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCompilerControlCreateInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.compilerControlFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderCorePropertiesAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderEngineCount);
    encoder->EncodeUInt32Value(value.shaderArraysPerEngineCount);
    encoder->EncodeUInt32Value(value.computeUnitsPerShaderArray);
    encoder->EncodeUInt32Value(value.simdPerComputeUnit);
    encoder->EncodeUInt32Value(value.wavefrontsPerSimd);
    encoder->EncodeUInt32Value(value.wavefrontSize);
    encoder->EncodeUInt32Value(value.sgprsPerSimd);
    encoder->EncodeUInt32Value(value.minSgprAllocation);
    encoder->EncodeUInt32Value(value.maxSgprAllocation);
    encoder->EncodeUInt32Value(value.sgprAllocationGranularity);
    encoder->EncodeUInt32Value(value.vgprsPerSimd);
    encoder->EncodeUInt32Value(value.minVgprAllocation);
    encoder->EncodeUInt32Value(value.maxVgprAllocation);
    encoder->EncodeUInt32Value(value.vgprAllocationGranularity);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceMemoryOverallocationCreateInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.overallocationBehavior);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxVertexAttribDivisor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentFrameTokenGGP& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.frameToken);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMeshShaderFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.taskShader);
    encoder->EncodeUInt32Value(value.meshShader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMeshShaderPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxDrawMeshTasksCount);
    encoder->EncodeUInt32Value(value.maxTaskWorkGroupInvocations);
    encoder->EncodeUInt32Array(value.maxTaskWorkGroupSize, 3);
    encoder->EncodeUInt32Value(value.maxTaskTotalMemorySize);
    encoder->EncodeUInt32Value(value.maxTaskOutputCount);
    encoder->EncodeUInt32Value(value.maxMeshWorkGroupInvocations);
    encoder->EncodeUInt32Array(value.maxMeshWorkGroupSize, 3);
    encoder->EncodeUInt32Value(value.maxMeshTotalMemorySize);
    encoder->EncodeUInt32Value(value.maxMeshOutputVertices);
    encoder->EncodeUInt32Value(value.maxMeshOutputPrimitives);
    encoder->EncodeUInt32Value(value.maxMeshMultiviewViewCount);
    encoder->EncodeUInt32Value(value.meshOutputPerVertexGranularity);
    encoder->EncodeUInt32Value(value.meshOutputPerPrimitiveGranularity);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrawMeshTasksIndirectCommandNV& value)
{
    encoder->EncodeUInt32Value(value.taskCount);
    encoder->EncodeUInt32Value(value.firstTask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderImageFootprintFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.imageFootprint);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineViewportExclusiveScissorStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.exclusiveScissorCount);
    EncodeStructArray(encoder, value.pExclusiveScissors, value.exclusiveScissorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExclusiveScissorFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.exclusiveScissor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyCheckpointPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.checkpointExecutionStageMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCheckpointDataNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stage);
    encoder->EncodeVoidPtr(value.pCheckpointMarker);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyCheckpointProperties2NV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.checkpointExecutionStageMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCheckpointData2NV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.stage);
    encoder->EncodeVoidPtr(value.pCheckpointMarker);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePresentTimingFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentTiming);
    encoder->EncodeUInt32Value(value.presentAtAbsoluteTime);
    encoder->EncodeUInt32Value(value.presentAtRelativeTime);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentTimingSurfaceCapabilitiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentTimingSupported);
    encoder->EncodeUInt32Value(value.presentAtAbsoluteTimeSupported);
    encoder->EncodeUInt32Value(value.presentAtRelativeTimeSupported);
    encoder->EncodeFlagsValue(value.presentStageQueries);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainCalibratedTimestampInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SwapchainKHRWrapper>(value.swapchain);
    encoder->EncodeFlagsValue(value.presentStage);
    encoder->EncodeUInt64Value(value.timeDomainId);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainTimingPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.refreshDuration);
    encoder->EncodeUInt64Value(value.refreshInterval);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainTimeDomainPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.timeDomainCount);
    encoder->EncodeEnumArray(value.pTimeDomains, value.timeDomainCount);
    encoder->EncodeUInt64Array(value.pTimeDomainIds, value.timeDomainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPastPresentationTimingInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SwapchainKHRWrapper>(value.swapchain);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentStageTimeEXT& value)
{
    encoder->EncodeFlagsValue(value.stage);
    encoder->EncodeUInt64Value(value.time);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPastPresentationTimingEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.presentId);
    encoder->EncodeUInt64Value(value.targetTime);
    encoder->EncodeUInt32Value(value.presentStageCount);
    EncodeStructArray(encoder, value.pPresentStages, value.presentStageCount);
    encoder->EncodeEnumValue(value.timeDomain);
    encoder->EncodeUInt64Value(value.timeDomainId);
    encoder->EncodeUInt32Value(value.reportComplete);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPastPresentationTimingPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.timingPropertiesCounter);
    encoder->EncodeUInt64Value(value.timeDomainsCounter);
    encoder->EncodeUInt32Value(value.presentationTimingCount);
    EncodeStructArray(encoder, value.pPresentationTimings, value.presentationTimingCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentTimingInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.targetTime);
    encoder->EncodeUInt64Value(value.timeDomainId);
    encoder->EncodeFlagsValue(value.presentStageQueries);
    encoder->EncodeFlagsValue(value.targetTimeDomainPresentStage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPresentTimingsInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.swapchainCount);
    EncodeStructArray(encoder, value.pTimingInfos, value.swapchainCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderIntegerFunctions2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkInitializePerformanceApiInfoINTEL& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVoidPtr(value.pUserData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueryPoolPerformanceQueryCreateInfoINTEL& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.performanceCountersSampling);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceMarkerInfoINTEL& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.marker);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceStreamMarkerInfoINTEL& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.marker);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceOverrideInfoINTEL& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt32Value(value.enable);
    encoder->EncodeUInt64Value(value.parameter);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceConfigurationAcquireInfoINTEL& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePCIBusInfoPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pciDomain);
    encoder->EncodeUInt32Value(value.pciBus);
    encoder->EncodeUInt32Value(value.pciDevice);
    encoder->EncodeUInt32Value(value.pciFunction);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayNativeHdrSurfaceCapabilitiesAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.localDimmingSupport);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainDisplayNativeHdrCreateInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.localDimmingEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImagePipeSurfaceCreateInfoFUCHSIA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.imagePipeHandle);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMetalSurfaceCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.pLayer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentDensityMapFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fragmentDensityMap);
    encoder->EncodeUInt32Value(value.fragmentDensityMapDynamic);
    encoder->EncodeUInt32Value(value.fragmentDensityMapNonSubsampledImages);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentDensityMapPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.minFragmentDensityTexelSize);
    EncodeStruct(encoder, value.maxFragmentDensityTexelSize);
    encoder->EncodeUInt32Value(value.fragmentDensityInvocations);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassFragmentDensityMapCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.fragmentDensityMapAttachment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderingFragmentDensityMapAttachmentInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageViewWrapper>(value.imageView);
    encoder->EncodeEnumValue(value.imageLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderCoreProperties2AMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.shaderCoreFeatures);
    encoder->EncodeUInt32Value(value.activeComputeUnitCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCoherentMemoryFeaturesAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceCoherentMemory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderImageInt64Atomics);
    encoder->EncodeUInt32Value(value.sparseImageInt64Atomics);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMemoryBudgetPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Array(value.heapBudget, VK_MAX_MEMORY_HEAPS);
    encoder->EncodeUInt64Array(value.heapUsage, VK_MAX_MEMORY_HEAPS);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMemoryPriorityFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryPriority);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryPriorityAllocateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFloatValue(value.priority);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dedicatedAllocationImageAliasing);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceBufferDeviceAddressFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.bufferDeviceAddress);
    encoder->EncodeUInt32Value(value.bufferDeviceAddressCaptureReplay);
    encoder->EncodeUInt32Value(value.bufferDeviceAddressMultiDevice);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferDeviceAddressCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.deviceAddress);
}

void EncodeStruct(ParameterEncoder* encoder, const VkValidationFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.enabledValidationFeatureCount);
    encoder->EncodeEnumArray(value.pEnabledValidationFeatures, value.enabledValidationFeatureCount);
    encoder->EncodeUInt32Value(value.disabledValidationFeatureCount);
    encoder->EncodeEnumArray(value.pDisabledValidationFeatures, value.disabledValidationFeatureCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCooperativeMatrixPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.MSize);
    encoder->EncodeUInt32Value(value.NSize);
    encoder->EncodeUInt32Value(value.KSize);
    encoder->EncodeEnumValue(value.AType);
    encoder->EncodeEnumValue(value.BType);
    encoder->EncodeEnumValue(value.CType);
    encoder->EncodeEnumValue(value.DType);
    encoder->EncodeEnumValue(value.scope);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeMatrix);
    encoder->EncodeUInt32Value(value.cooperativeMatrixRobustBufferAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.cooperativeMatrixSupportedStages);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCoverageReductionModeFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.coverageReductionMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCoverageReductionStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.coverageReductionMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFramebufferMixedSamplesCombinationNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.coverageReductionMode);
    encoder->EncodeEnumValue(value.rasterizationSamples);
    encoder->EncodeFlagsValue(value.depthStencilSamples);
    encoder->EncodeFlagsValue(value.colorSamples);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fragmentShaderSampleInterlock);
    encoder->EncodeUInt32Value(value.fragmentShaderPixelInterlock);
    encoder->EncodeUInt32Value(value.fragmentShaderShadingRateInterlock);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceYcbcrImageArraysFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.ycbcrImageArrays);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceProvokingVertexFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.provokingVertexLast);
    encoder->EncodeUInt32Value(value.transformFeedbackPreservesProvokingVertex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceProvokingVertexPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.provokingVertexModePerPipeline);
    encoder->EncodeUInt32Value(value.transformFeedbackPreservesTriangleFanProvokingVertex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineRasterizationProvokingVertexStateCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.provokingVertexMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceFullScreenExclusiveInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.fullScreenExclusive);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceCapabilitiesFullScreenExclusiveEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fullScreenExclusiveSupported);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceFullScreenExclusiveWin32InfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVoidPtr(value.hmonitor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkHeadlessSurfaceCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderAtomicFloatFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderBufferFloat32Atomics);
    encoder->EncodeUInt32Value(value.shaderBufferFloat32AtomicAdd);
    encoder->EncodeUInt32Value(value.shaderBufferFloat64Atomics);
    encoder->EncodeUInt32Value(value.shaderBufferFloat64AtomicAdd);
    encoder->EncodeUInt32Value(value.shaderSharedFloat32Atomics);
    encoder->EncodeUInt32Value(value.shaderSharedFloat32AtomicAdd);
    encoder->EncodeUInt32Value(value.shaderSharedFloat64Atomics);
    encoder->EncodeUInt32Value(value.shaderSharedFloat64AtomicAdd);
    encoder->EncodeUInt32Value(value.shaderImageFloat32Atomics);
    encoder->EncodeUInt32Value(value.shaderImageFloat32AtomicAdd);
    encoder->EncodeUInt32Value(value.sparseImageFloat32Atomics);
    encoder->EncodeUInt32Value(value.sparseImageFloat32AtomicAdd);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExtendedDynamicStateFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.extendedDynamicState);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMapMemoryPlacedFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryMapPlaced);
    encoder->EncodeUInt32Value(value.memoryMapRangePlaced);
    encoder->EncodeUInt32Value(value.memoryUnmapReserve);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMapMemoryPlacedPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.minPlacedMemoryMapAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryMapPlacedInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVoidPtr(value.pPlacedAddress);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderBufferFloat16Atomics);
    encoder->EncodeUInt32Value(value.shaderBufferFloat16AtomicAdd);
    encoder->EncodeUInt32Value(value.shaderBufferFloat16AtomicMinMax);
    encoder->EncodeUInt32Value(value.shaderBufferFloat32AtomicMinMax);
    encoder->EncodeUInt32Value(value.shaderBufferFloat64AtomicMinMax);
    encoder->EncodeUInt32Value(value.shaderSharedFloat16Atomics);
    encoder->EncodeUInt32Value(value.shaderSharedFloat16AtomicAdd);
    encoder->EncodeUInt32Value(value.shaderSharedFloat16AtomicMinMax);
    encoder->EncodeUInt32Value(value.shaderSharedFloat32AtomicMinMax);
    encoder->EncodeUInt32Value(value.shaderSharedFloat64AtomicMinMax);
    encoder->EncodeUInt32Value(value.shaderImageFloat32AtomicMinMax);
    encoder->EncodeUInt32Value(value.sparseImageFloat32AtomicMinMax);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxGraphicsShaderGroupCount);
    encoder->EncodeUInt32Value(value.maxIndirectSequenceCount);
    encoder->EncodeUInt32Value(value.maxIndirectCommandsTokenCount);
    encoder->EncodeUInt32Value(value.maxIndirectCommandsStreamCount);
    encoder->EncodeUInt32Value(value.maxIndirectCommandsTokenOffset);
    encoder->EncodeUInt32Value(value.maxIndirectCommandsStreamStride);
    encoder->EncodeUInt32Value(value.minSequencesCountBufferOffsetAlignment);
    encoder->EncodeUInt32Value(value.minSequencesIndexBufferOffsetAlignment);
    encoder->EncodeUInt32Value(value.minIndirectCommandsBufferOffsetAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceGeneratedCommands);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGraphicsShaderGroupCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.stageCount);
    EncodeStructArray(encoder, value.pStages, value.stageCount);
    EncodeStructPtr(encoder, value.pVertexInputState);
    EncodeStructPtr(encoder, value.pTessellationState);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGraphicsPipelineShaderGroupsCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.groupCount);
    EncodeStructArray(encoder, value.pGroups, value.groupCount);
    encoder->EncodeUInt32Value(value.pipelineCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::PipelineWrapper>(value.pPipelines, value.pipelineCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindShaderGroupIndirectCommandNV& value)
{
    encoder->EncodeUInt32Value(value.groupIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindIndexBufferIndirectCommandNV& value)
{
    encoder->EncodeUInt64Value(value.bufferAddress);
    encoder->EncodeUInt32Value(value.size);
    encoder->EncodeEnumValue(value.indexType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindVertexBufferIndirectCommandNV& value)
{
    encoder->EncodeUInt64Value(value.bufferAddress);
    encoder->EncodeUInt32Value(value.size);
    encoder->EncodeUInt32Value(value.stride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSetStateFlagsIndirectCommandNV& value)
{
    encoder->EncodeUInt32Value(value.data);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsStreamNV& value)
{
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeUInt64Value(value.offset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsLayoutTokenNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.tokenType);
    encoder->EncodeUInt32Value(value.stream);
    encoder->EncodeUInt32Value(value.offset);
    encoder->EncodeUInt32Value(value.vertexBindingUnit);
    encoder->EncodeUInt32Value(value.vertexDynamicStride);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.pushconstantPipelineLayout);
    encoder->EncodeFlagsValue(value.pushconstantShaderStageFlags);
    encoder->EncodeUInt32Value(value.pushconstantOffset);
    encoder->EncodeUInt32Value(value.pushconstantSize);
    encoder->EncodeFlagsValue(value.indirectStateFlags);
    encoder->EncodeUInt32Value(value.indexTypeCount);
    encoder->EncodeEnumArray(value.pIndexTypes, value.indexTypeCount);
    encoder->EncodeUInt32Array(value.pIndexTypeValues, value.indexTypeCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsLayoutCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.pipelineBindPoint);
    encoder->EncodeUInt32Value(value.tokenCount);
    EncodeStructArray(encoder, value.pTokens, value.tokenCount);
    encoder->EncodeUInt32Value(value.streamCount);
    encoder->EncodeUInt32Array(value.pStreamStrides, value.streamCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeneratedCommandsInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.pipelineBindPoint);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::IndirectCommandsLayoutNVWrapper>(value.indirectCommandsLayout);
    encoder->EncodeUInt32Value(value.streamCount);
    EncodeStructArray(encoder, value.pStreams, value.streamCount);
    encoder->EncodeUInt32Value(value.sequencesCount);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.preprocessBuffer);
    encoder->EncodeUInt64Value(value.preprocessOffset);
    encoder->EncodeUInt64Value(value.preprocessSize);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.sequencesCountBuffer);
    encoder->EncodeUInt64Value(value.sequencesCountOffset);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.sequencesIndexBuffer);
    encoder->EncodeUInt64Value(value.sequencesIndexOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeneratedCommandsMemoryRequirementsInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.pipelineBindPoint);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::IndirectCommandsLayoutNVWrapper>(value.indirectCommandsLayout);
    encoder->EncodeUInt32Value(value.maxSequencesCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceInheritedViewportScissorFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.inheritedViewportScissor2D);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferInheritanceViewportScissorInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.viewportScissor2D);
    encoder->EncodeUInt32Value(value.viewportDepthCount);
    EncodeStructPtr(encoder, value.pViewportDepths);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.texelBufferAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassTransformBeginInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.transform);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCommandBufferInheritanceRenderPassTransformInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.transform);
    EncodeStruct(encoder, value.renderArea);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDepthBiasControlFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.depthBiasControl);
    encoder->EncodeUInt32Value(value.leastRepresentableValueForceUnormRepresentation);
    encoder->EncodeUInt32Value(value.floatRepresentation);
    encoder->EncodeUInt32Value(value.depthBiasExact);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDepthBiasInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFloatValue(value.depthBiasConstantFactor);
    encoder->EncodeFloatValue(value.depthBiasClamp);
    encoder->EncodeFloatValue(value.depthBiasSlopeFactor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDepthBiasRepresentationInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.depthBiasRepresentation);
    encoder->EncodeUInt32Value(value.depthBiasExact);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDeviceMemoryReportFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceMemoryReport);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceMemoryReportCallbackDataEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt64Value(value.memoryObjectId);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeEnumValue(value.objectType);
    encoder->EncodeUInt64Value(vulkan_wrappers::GetWrappedId(value.objectHandle, value.objectType));
    encoder->EncodeUInt32Value(value.heapIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceDeviceMemoryReportCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeFunctionPtr(value.pfnUserCallback);
    encoder->EncodeVoidPtr(value.pUserData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCustomBorderColorPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxCustomBorderColorSamplers);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCustomBorderColorFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.customBorderColors);
    encoder->EncodeUInt32Value(value.customBorderColorWithoutFormat);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.textureCompressionASTC_3D);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePresentBarrierFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentBarrier);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceCapabilitiesPresentBarrierNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentBarrierSupported);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainPresentBarrierCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentBarrierEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDiagnosticsConfigFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.diagnosticsConfig);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceDiagnosticsConfigCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerfHintInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt32Value(value.scale);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceQueuePerfHintFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.queuePerfHint);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceQueuePerfHintPropertiesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.supportedQueues);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageProcessing3FeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.imageGatherLinear);
    encoder->EncodeUInt32Value(value.imageGatherExtendedModes);
    encoder->EncodeUInt32Value(value.blockMatchExtendedClampToEdge);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderMultipleWaitQueues);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxShaderWaitQueues);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderSplitBarrierFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderSplitBarrier);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderSplitBarrierPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.splitBarrierReservedSharedMemory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTileShadingFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.tileShading);
    encoder->EncodeUInt32Value(value.tileShadingFragmentStage);
    encoder->EncodeUInt32Value(value.tileShadingColorAttachments);
    encoder->EncodeUInt32Value(value.tileShadingDepthAttachments);
    encoder->EncodeUInt32Value(value.tileShadingStencilAttachments);
    encoder->EncodeUInt32Value(value.tileShadingInputAttachments);
    encoder->EncodeUInt32Value(value.tileShadingSampledAttachments);
    encoder->EncodeUInt32Value(value.tileShadingPerTileDraw);
    encoder->EncodeUInt32Value(value.tileShadingPerTileDispatch);
    encoder->EncodeUInt32Value(value.tileShadingDispatchTile);
    encoder->EncodeUInt32Value(value.tileShadingApron);
    encoder->EncodeUInt32Value(value.tileShadingAnisotropicApron);
    encoder->EncodeUInt32Value(value.tileShadingAtomicOps);
    encoder->EncodeUInt32Value(value.tileShadingImageProcessing);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTileShadingPropertiesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxApronSize);
    encoder->EncodeUInt32Value(value.preferNonCoherent);
    EncodeStruct(encoder, value.tileGranularity);
    EncodeStruct(encoder, value.maxTileShadingRate);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassTileShadingCreateInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    EncodeStruct(encoder, value.tileApronSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerTileBeginInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerTileEndInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDispatchTileInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorBufferPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.combinedImageSamplerDescriptorSingleArray);
    encoder->EncodeUInt32Value(value.bufferlessPushDescriptors);
    encoder->EncodeUInt32Value(value.allowSamplerImageViewPostSubmitCreation);
    encoder->EncodeUInt64Value(value.descriptorBufferOffsetAlignment);
    encoder->EncodeUInt32Value(value.maxDescriptorBufferBindings);
    encoder->EncodeUInt32Value(value.maxResourceDescriptorBufferBindings);
    encoder->EncodeUInt32Value(value.maxSamplerDescriptorBufferBindings);
    encoder->EncodeUInt32Value(value.maxEmbeddedImmutableSamplerBindings);
    encoder->EncodeUInt32Value(value.maxEmbeddedImmutableSamplers);
    encoder->EncodeSizeTValue(value.bufferCaptureReplayDescriptorDataSize);
    encoder->EncodeSizeTValue(value.imageCaptureReplayDescriptorDataSize);
    encoder->EncodeSizeTValue(value.imageViewCaptureReplayDescriptorDataSize);
    encoder->EncodeSizeTValue(value.samplerCaptureReplayDescriptorDataSize);
    encoder->EncodeSizeTValue(value.accelerationStructureCaptureReplayDescriptorDataSize);
    encoder->EncodeSizeTValue(value.samplerDescriptorSize);
    encoder->EncodeSizeTValue(value.combinedImageSamplerDescriptorSize);
    encoder->EncodeSizeTValue(value.sampledImageDescriptorSize);
    encoder->EncodeSizeTValue(value.storageImageDescriptorSize);
    encoder->EncodeSizeTValue(value.uniformTexelBufferDescriptorSize);
    encoder->EncodeSizeTValue(value.robustUniformTexelBufferDescriptorSize);
    encoder->EncodeSizeTValue(value.storageTexelBufferDescriptorSize);
    encoder->EncodeSizeTValue(value.robustStorageTexelBufferDescriptorSize);
    encoder->EncodeSizeTValue(value.uniformBufferDescriptorSize);
    encoder->EncodeSizeTValue(value.robustUniformBufferDescriptorSize);
    encoder->EncodeSizeTValue(value.storageBufferDescriptorSize);
    encoder->EncodeSizeTValue(value.robustStorageBufferDescriptorSize);
    encoder->EncodeSizeTValue(value.inputAttachmentDescriptorSize);
    encoder->EncodeSizeTValue(value.accelerationStructureDescriptorSize);
    encoder->EncodeUInt64Value(value.maxSamplerDescriptorBufferRange);
    encoder->EncodeUInt64Value(value.maxResourceDescriptorBufferRange);
    encoder->EncodeUInt64Value(value.samplerDescriptorBufferAddressSpaceSize);
    encoder->EncodeUInt64Value(value.resourceDescriptorBufferAddressSpaceSize);
    encoder->EncodeUInt64Value(value.descriptorBufferAddressSpaceSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorBufferFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.descriptorBuffer);
    encoder->EncodeUInt32Value(value.descriptorBufferCaptureReplay);
    encoder->EncodeUInt32Value(value.descriptorBufferImageLayoutIgnored);
    encoder->EncodeUInt32Value(value.descriptorBufferPushDescriptors);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorAddressInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.address);
    encoder->EncodeUInt64Value(value.range);
    encoder->EncodeEnumValue(value.format);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorBufferBindingInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.address);
    encoder->EncodeFlagsValue(value.usage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorBufferBindingPushDescriptorBufferHandleEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferCaptureDescriptorDataInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageCaptureDescriptorDataInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageWrapper>(value.image);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewCaptureDescriptorDataInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ImageViewWrapper>(value.imageView);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerCaptureDescriptorDataInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SamplerWrapper>(value.sampler);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOpaqueCaptureDescriptorDataCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVoidPtr(value.opaqueCaptureDescriptorData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureCaptureDescriptorDataInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.accelerationStructure);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureNVWrapper>(value.accelerationStructureNV);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeSizeTValue(value.combinedImageSamplerDensityMapDescriptorSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.graphicsPipelineLibrary);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.graphicsPipelineLibraryFastLinking);
    encoder->EncodeUInt32Value(value.graphicsPipelineLibraryIndependentInterpolationDecoration);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGraphicsPipelineLibraryCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderEarlyAndLateFragmentTests);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fragmentShadingRateEnums);
    encoder->EncodeUInt32Value(value.supersampleFragmentShadingRates);
    encoder->EncodeUInt32Value(value.noInvocationFragmentShadingRates);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.maxFragmentShadingRateInvocationCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineFragmentShadingRateEnumStateCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.shadingRateType);
    encoder->EncodeEnumValue(value.shadingRate);
    encoder->EncodeEnumArray(value.combinerOps, 2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureGeometryMotionTrianglesDataNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.vertexData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureMotionInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxInstances);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureMatrixMotionInstanceNV& value)
{
    EncodeStruct(encoder, value.transformT0);
    EncodeStruct(encoder, value.transformT1);
    encoder->EncodeUInt32Value(value.instanceCustomIndex);
    encoder->EncodeUInt32Value(value.mask);
    encoder->EncodeUInt32Value(value.instanceShaderBindingTableRecordOffset);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.accelerationStructureReference);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSRTDataNV& value)
{
    encoder->EncodeFloatValue(value.sx);
    encoder->EncodeFloatValue(value.a);
    encoder->EncodeFloatValue(value.b);
    encoder->EncodeFloatValue(value.pvx);
    encoder->EncodeFloatValue(value.sy);
    encoder->EncodeFloatValue(value.c);
    encoder->EncodeFloatValue(value.pvy);
    encoder->EncodeFloatValue(value.sz);
    encoder->EncodeFloatValue(value.pvz);
    encoder->EncodeFloatValue(value.qx);
    encoder->EncodeFloatValue(value.qy);
    encoder->EncodeFloatValue(value.qz);
    encoder->EncodeFloatValue(value.qw);
    encoder->EncodeFloatValue(value.tx);
    encoder->EncodeFloatValue(value.ty);
    encoder->EncodeFloatValue(value.tz);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureSRTMotionInstanceNV& value)
{
    EncodeStruct(encoder, value.transformT0);
    EncodeStruct(encoder, value.transformT1);
    encoder->EncodeUInt32Value(value.instanceCustomIndex);
    encoder->EncodeUInt32Value(value.mask);
    encoder->EncodeUInt32Value(value.instanceShaderBindingTableRecordOffset);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.accelerationStructureReference);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureMotionInstanceNV& value)
{
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeFlagsValue(value.flags);
    switch (value.type)
    {
        case VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_STATIC_NV:
        {
            EncodeStruct(encoder, value.data.staticInstance);
            break;
        }
        case VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_MATRIX_MOTION_NV:
        {
            EncodeStruct(encoder, value.data.matrixMotionInstance);
            break;
        }
        case VK_ACCELERATION_STRUCTURE_MOTION_INSTANCE_TYPE_SRT_MOTION_NV:
        {
            EncodeStruct(encoder, value.data.srtMotionInstance);
            break;
        }
        default:
            break;
    }
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingMotionBlurFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rayTracingMotionBlur);
    encoder->EncodeUInt32Value(value.rayTracingMotionBlurPipelineTraceRaysIndirect);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.ycbcr2plane444Formats);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentDensityMap2FeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fragmentDensityMapDeferred);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentDensityMap2PropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.subsampledLoads);
    encoder->EncodeUInt32Value(value.subsampledCoarseReconstructionEarlyAccess);
    encoder->EncodeUInt32Value(value.maxSubsampledArrayLayers);
    encoder->EncodeUInt32Value(value.maxDescriptorSetSubsampledSamplers);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyCommandTransformInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.transform);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageCompressionControlFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.imageCompressionControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageCompressionControlEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.compressionControlPlaneCount);
    encoder->EncodeFlagsArray(value.pFixedRateFlags, value.compressionControlPlaneCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageCompressionPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.imageCompressionFlags);
    encoder->EncodeFlagsValue(value.imageCompressionFixedRateFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.attachmentFeedbackLoopLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevice4444FormatsFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.formatA4R4G4B4);
    encoder->EncodeUInt32Value(value.formatA4B4G4R4);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFaultFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceFault);
    encoder->EncodeUInt32Value(value.deviceFaultVendorBinary);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceFaultCountsEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.addressInfoCount);
    encoder->EncodeUInt32Value(value.vendorInfoCount);
    encoder->EncodeUInt64Value(value.vendorBinarySize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceFaultInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeString(value.description);
    EncodeStructPtr(encoder, value.pAddressInfos);
    EncodeStructPtr(encoder, value.pVendorInfos);
    encoder->EncodeVoidPtr(value.pVendorBinaryData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rasterizationOrderColorAttachmentAccess);
    encoder->EncodeUInt32Value(value.rasterizationOrderDepthAttachmentAccess);
    encoder->EncodeUInt32Value(value.rasterizationOrderStencilAttachmentAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.formatRgba10x6WithoutYCbCrSampler);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDirectFBSurfaceCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.dfb);
    encoder->EncodeVoidPtr(value.surface);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.mutableDescriptorType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMutableDescriptorTypeListEXT& value)
{
    encoder->EncodeUInt32Value(value.descriptorTypeCount);
    encoder->EncodeEnumArray(value.pDescriptorTypes, value.descriptorTypeCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMutableDescriptorTypeCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.mutableDescriptorTypeListCount);
    EncodeStructArray(encoder, value.pMutableDescriptorTypeLists, value.mutableDescriptorTypeListCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.vertexInputDynamicState);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVertexInputBindingDescription2EXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.binding);
    encoder->EncodeUInt32Value(value.stride);
    encoder->EncodeEnumValue(value.inputRate);
    encoder->EncodeUInt32Value(value.divisor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVertexInputAttributeDescription2EXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.location);
    encoder->EncodeUInt32Value(value.binding);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeUInt32Value(value.offset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDrmPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hasPrimary);
    encoder->EncodeUInt32Value(value.hasRender);
    encoder->EncodeInt64Value(value.primaryMajor);
    encoder->EncodeInt64Value(value.primaryMinor);
    encoder->EncodeInt64Value(value.renderMajor);
    encoder->EncodeInt64Value(value.renderMinor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceAddressBindingReportFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.reportAddressBinding);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceAddressBindingCallbackDataEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.baseAddress);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeEnumValue(value.bindingType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDepthClipControlFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.depthClipControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineViewportDepthClipControlCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.negativeOneToOne);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.primitiveTopologyListRestart);
    encoder->EncodeUInt32Value(value.primitiveTopologyPatchListRestart);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportMemoryZirconHandleInfoFUCHSIA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeUInt32Value(value.handle);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryZirconHandlePropertiesFUCHSIA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryTypeBits);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryGetZirconHandleInfoFUCHSIA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportSemaphoreZirconHandleInfoFUCHSIA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeUInt32Value(value.zirconHandle);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSemaphoreGetZirconHandleInfoFUCHSIA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.semaphore);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceInvocationMaskFeaturesHUAWEI& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.invocationMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryGetRemoteAddressInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalMemoryRDMAFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.externalMemoryRDMA);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFrameBoundaryFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.frameBoundary);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFrameBoundaryEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt64Value(value.frameID);
    encoder->EncodeUInt32Value(value.imageCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::ImageWrapper>(value.pImages, value.imageCount);
    encoder->EncodeUInt32Value(value.bufferCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::BufferWrapper>(value.pBuffers, value.bufferCount);
    encoder->EncodeUInt64Value(value.tagName);
    encoder->EncodeSizeTValue(value.tagSize);
    encoder->EncodeVoidArray(value.pTag, value.tagSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multisampledRenderToSingleSampled);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSubpassResolvePerformanceQueryEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.optimal);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMultisampledRenderToSingleSampledInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multisampledRenderToSingleSampledEnable);
    encoder->EncodeEnumValue(value.rasterizationSamples);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExtendedDynamicState2FeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.extendedDynamicState2);
    encoder->EncodeUInt32Value(value.extendedDynamicState2LogicOp);
    encoder->EncodeUInt32Value(value.extendedDynamicState2PatchControlPoints);
}

void EncodeStruct(ParameterEncoder* encoder, const VkScreenSurfaceCreateInfoQNX& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeVoidPtr(value.context);
    encoder->EncodeVoidPtr(value.window);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceColorWriteEnableFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.colorWriteEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineColorWriteCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.attachmentCount);
    encoder->EncodeUInt32Array(value.pColorWriteEnables, value.attachmentCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.primitivesGeneratedQuery);
    encoder->EncodeUInt32Value(value.primitivesGeneratedQueryWithRasterizerDiscard);
    encoder->EncodeUInt32Value(value.primitivesGeneratedQueryWithNonZeroStreams);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.videoEncodeRgbConversion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeRgbConversionCapabilitiesVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.rgbModels);
    encoder->EncodeFlagsValue(value.rgbRanges);
    encoder->EncodeFlagsValue(value.xChromaOffsets);
    encoder->EncodeFlagsValue(value.yChromaOffsets);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeProfileRgbConversionInfoVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.performEncodeRgbConversion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkVideoEncodeSessionRgbConversionCreateInfoVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.rgbModel);
    encoder->EncodeEnumValue(value.rgbRange);
    encoder->EncodeEnumValue(value.xChromaOffset);
    encoder->EncodeEnumValue(value.yChromaOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageViewMinLodFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.minLod);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewMinLodCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFloatValue(value.minLod);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultiDrawFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multiDraw);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultiDrawPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxMultiDrawCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMultiDrawInfoEXT& value)
{
    encoder->EncodeUInt32Value(value.firstVertex);
    encoder->EncodeUInt32Value(value.vertexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMultiDrawIndexedInfoEXT& value)
{
    encoder->EncodeUInt32Value(value.firstIndex);
    encoder->EncodeUInt32Value(value.indexCount);
    encoder->EncodeInt32Value(value.vertexOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImage2DViewOf3DFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.image2DViewOf3D);
    encoder->EncodeUInt32Value(value.sampler2DViewOf3D);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderTileImageFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderTileImageColorReadAccess);
    encoder->EncodeUInt32Value(value.shaderTileImageDepthReadAccess);
    encoder->EncodeUInt32Value(value.shaderTileImageStencilReadAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderTileImagePropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderTileImageCoherentReadAccelerated);
    encoder->EncodeUInt32Value(value.shaderTileImageReadSampleFromPixelRateInvocation);
    encoder->EncodeUInt32Value(value.shaderTileImageReadFromHelperInvocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMicromapUsageEXT& value)
{
    encoder->EncodeUInt32Value(value.count);
    encoder->EncodeUInt32Value(value.subdivisionLevel);
    encoder->EncodeUInt32Value(value.format);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMicromapBuildInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.mode);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::MicromapEXTWrapper>(value.dstMicromap);
    encoder->EncodeUInt32Value(value.usageCountsCount);
    EncodeStructArray(encoder, value.pUsageCounts, value.usageCountsCount);
    EncodeStructArray2D(encoder, value.ppUsageCounts, value.usageCountsCount, 1);
    EncodeStruct(encoder, value.data);
    EncodeStruct(encoder, value.scratchData);
    EncodeStruct(encoder, value.triangleArray);
    encoder->EncodeUInt64Value(value.triangleArrayStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMicromapCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.createFlags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt64Value(value.deviceAddress);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceOpacityMicromapFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.micromap);
    encoder->EncodeUInt32Value(value.micromapCaptureReplay);
    encoder->EncodeUInt32Value(value.micromapHostCommands);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceOpacityMicromapPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxOpacity2StateSubdivisionLevel);
    encoder->EncodeUInt32Value(value.maxOpacity4StateSubdivisionLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMicromapVersionInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt8Array(value.pVersionData, 2*VK_UUID_SIZE);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyMicromapToMemoryInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::MicromapEXTWrapper>(value.src);
    EncodeStruct(encoder, value.dst);
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyMemoryToMicromapInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.src);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::MicromapEXTWrapper>(value.dst);
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyMicromapInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::MicromapEXTWrapper>(value.src);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::MicromapEXTWrapper>(value.dst);
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMicromapBuildSizesInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.micromapSize);
    encoder->EncodeUInt64Value(value.buildScratchSize);
    encoder->EncodeUInt32Value(value.discardable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureTrianglesOpacityMicromapEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.indexType);
    EncodeStruct(encoder, value.indexBuffer);
    encoder->EncodeUInt64Value(value.indexStride);
    encoder->EncodeUInt32Value(value.baseTriangle);
    encoder->EncodeUInt32Value(value.usageCountsCount);
    EncodeStructArray(encoder, value.pUsageCounts, value.usageCountsCount);
    EncodeStructArray2D(encoder, value.ppUsageCounts, value.usageCountsCount, 1);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::MicromapEXTWrapper>(value.micromap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDisplacementMicromapFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.displacementMicromap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDisplacementMicromapPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxDisplacementMicromapSubdivisionLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureTrianglesDisplacementMicromapNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.displacementBiasAndScaleFormat);
    encoder->EncodeEnumValue(value.displacementVectorFormat);
    EncodeStruct(encoder, value.displacementBiasAndScaleBuffer);
    encoder->EncodeUInt64Value(value.displacementBiasAndScaleStride);
    EncodeStruct(encoder, value.displacementVectorBuffer);
    encoder->EncodeUInt64Value(value.displacementVectorStride);
    EncodeStruct(encoder, value.displacedMicromapPrimitiveFlags);
    encoder->EncodeUInt64Value(value.displacedMicromapPrimitiveFlagsStride);
    encoder->EncodeEnumValue(value.indexType);
    EncodeStruct(encoder, value.indexBuffer);
    encoder->EncodeUInt64Value(value.indexStride);
    encoder->EncodeUInt32Value(value.baseTriangle);
    encoder->EncodeUInt32Value(value.usageCountsCount);
    EncodeStructArray(encoder, value.pUsageCounts, value.usageCountsCount);
    EncodeStructArray2D(encoder, value.ppUsageCounts, value.usageCountsCount, 1);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::MicromapEXTWrapper>(value.micromap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.clustercullingShader);
    encoder->EncodeUInt32Value(value.multiviewClusterCullingShader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Array(value.maxWorkGroupCount, 3);
    encoder->EncodeUInt32Array(value.maxWorkGroupSize, 3);
    encoder->EncodeUInt32Value(value.maxOutputClusterCount);
    encoder->EncodeUInt64Value(value.indirectBufferOffsetAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.clusterShadingRate);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceBorderColorSwizzleFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.borderColorSwizzle);
    encoder->EncodeUInt32Value(value.borderColorSwizzleFromImage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerBorderColorComponentMappingCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.components);
    encoder->EncodeUInt32Value(value.srgb);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pageableDeviceLocalMemory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderCorePropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pixelRate);
    encoder->EncodeUInt32Value(value.texelRate);
    encoder->EncodeUInt32Value(value.fmaRate);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceQueueShaderCoreControlCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderCoreCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSchedulingControlsFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.schedulingControls);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSchedulingControlsPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.schedulingControlsFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDispatchParametersARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.workGroupBatchSize);
    encoder->EncodeUInt32Value(value.maxQueuedWorkGroupBatches);
    encoder->EncodeUInt32Value(value.maxWarpsPerShaderCore);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.schedulingControlsMaxWarpsCount);
    encoder->EncodeUInt32Value(value.schedulingControlsMaxQueuedBatchesCount);
    encoder->EncodeUInt32Value(value.schedulingControlsMaxWorkGroupBatchSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.imageSlicedViewOf3D);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewSlicedCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.sliceOffset);
    encoder->EncodeUInt32Value(value.sliceCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.descriptorSetHostMapping);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetBindingReferenceVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DescriptorSetLayoutWrapper>(value.descriptorSetLayout);
    encoder->EncodeUInt32Value(value.binding);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorSetLayoutHostMappingInfoVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeSizeTValue(value.descriptorOffset);
    encoder->EncodeUInt32Value(value.descriptorSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.nonSeamlessCubeMap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRenderPassStripedFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.renderPassStriped);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRenderPassStripedPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.renderPassStripeGranularity);
    encoder->EncodeUInt32Value(value.maxRenderPassStripes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassStripeInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.stripeArea);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassStripeBeginInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.stripeInfoCount);
    EncodeStructArray(encoder, value.pStripeInfos, value.stripeInfoCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassStripeSubmitInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.stripeSemaphoreInfoCount);
    EncodeStructArray(encoder, value.pStripeSemaphoreInfos, value.stripeSemaphoreInfoCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fragmentDensityMapOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.fragmentDensityOffsetGranularity);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassFragmentDensityMapOffsetEndInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fragmentDensityOffsetCount);
    EncodeStructArray(encoder, value.pFragmentDensityOffsets, value.fragmentDensityOffsetCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceGeneratedCompute);
    encoder->EncodeUInt32Value(value.deviceGeneratedComputePipelines);
    encoder->EncodeUInt32Value(value.deviceGeneratedComputeCaptureReplay);
}

void EncodeStruct(ParameterEncoder* encoder, const VkComputePipelineIndirectBufferInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.deviceAddress);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeUInt64Value(value.pipelineDeviceAddressCaptureReplay);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineIndirectDeviceAddressInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.pipelineBindPoint);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindPipelineIndirectCommandNV& value)
{
    encoder->EncodeUInt64Value(value.pipelineAddress);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.spheres);
    encoder->EncodeUInt32Value(value.linearSweptSpheres);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureGeometryLinearSweptSpheresDataNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.vertexFormat);
    EncodeStruct(encoder, value.vertexData);
    encoder->EncodeUInt64Value(value.vertexStride);
    encoder->EncodeEnumValue(value.radiusFormat);
    EncodeStruct(encoder, value.radiusData);
    encoder->EncodeUInt64Value(value.radiusStride);
    encoder->EncodeEnumValue(value.indexType);
    EncodeStruct(encoder, value.indexData);
    encoder->EncodeUInt64Value(value.indexStride);
    encoder->EncodeEnumValue(value.indexingMode);
    encoder->EncodeEnumValue(value.endCapsMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureGeometrySpheresDataNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.vertexFormat);
    EncodeStruct(encoder, value.vertexData);
    encoder->EncodeUInt64Value(value.vertexStride);
    encoder->EncodeEnumValue(value.radiusFormat);
    EncodeStruct(encoder, value.radiusData);
    encoder->EncodeUInt64Value(value.radiusStride);
    encoder->EncodeEnumValue(value.indexType);
    EncodeStruct(encoder, value.indexData);
    encoder->EncodeUInt64Value(value.indexStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLinearColorAttachmentFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.linearColorAttachment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.imageCompressionControlSwapchain);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageViewSampleWeightCreateInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.filterCenter);
    EncodeStruct(encoder, value.filterSize);
    encoder->EncodeUInt32Value(value.numPhases);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageProcessingFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.textureSampleWeighted);
    encoder->EncodeUInt32Value(value.textureBoxFilter);
    encoder->EncodeUInt32Value(value.textureBlockMatch);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageProcessingPropertiesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxWeightFilterPhases);
    EncodeStruct(encoder, value.maxWeightFilterDimension);
    EncodeStruct(encoder, value.maxBlockMatchRegion);
    EncodeStruct(encoder, value.maxBoxFilterBlockSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceNestedCommandBufferFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.nestedCommandBuffer);
    encoder->EncodeUInt32Value(value.nestedCommandBufferRendering);
    encoder->EncodeUInt32Value(value.nestedCommandBufferSimultaneousUse);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceNestedCommandBufferPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxCommandBufferNestingLevel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalMemoryAcquireUnmodifiedEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.acquireUnmodifiedMemory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExtendedDynamicState3FeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.extendedDynamicState3TessellationDomainOrigin);
    encoder->EncodeUInt32Value(value.extendedDynamicState3DepthClampEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3PolygonMode);
    encoder->EncodeUInt32Value(value.extendedDynamicState3RasterizationSamples);
    encoder->EncodeUInt32Value(value.extendedDynamicState3SampleMask);
    encoder->EncodeUInt32Value(value.extendedDynamicState3AlphaToCoverageEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3AlphaToOneEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3LogicOpEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ColorBlendEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ColorBlendEquation);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ColorWriteMask);
    encoder->EncodeUInt32Value(value.extendedDynamicState3RasterizationStream);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ConservativeRasterizationMode);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ExtraPrimitiveOverestimationSize);
    encoder->EncodeUInt32Value(value.extendedDynamicState3DepthClipEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3SampleLocationsEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ColorBlendAdvanced);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ProvokingVertexMode);
    encoder->EncodeUInt32Value(value.extendedDynamicState3LineRasterizationMode);
    encoder->EncodeUInt32Value(value.extendedDynamicState3LineStippleEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3DepthClipNegativeOneToOne);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ViewportWScalingEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ViewportSwizzle);
    encoder->EncodeUInt32Value(value.extendedDynamicState3CoverageToColorEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3CoverageToColorLocation);
    encoder->EncodeUInt32Value(value.extendedDynamicState3CoverageModulationMode);
    encoder->EncodeUInt32Value(value.extendedDynamicState3CoverageModulationTableEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3CoverageModulationTable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3CoverageReductionMode);
    encoder->EncodeUInt32Value(value.extendedDynamicState3RepresentativeFragmentTestEnable);
    encoder->EncodeUInt32Value(value.extendedDynamicState3ShadingRateImageEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExtendedDynamicState3PropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dynamicPrimitiveTopologyUnrestricted);
}

void EncodeStruct(ParameterEncoder* encoder, const VkColorBlendEquationEXT& value)
{
    encoder->EncodeEnumValue(value.srcColorBlendFactor);
    encoder->EncodeEnumValue(value.dstColorBlendFactor);
    encoder->EncodeEnumValue(value.colorBlendOp);
    encoder->EncodeEnumValue(value.srcAlphaBlendFactor);
    encoder->EncodeEnumValue(value.dstAlphaBlendFactor);
    encoder->EncodeEnumValue(value.alphaBlendOp);
}

void EncodeStruct(ParameterEncoder* encoder, const VkColorBlendAdvancedEXT& value)
{
    encoder->EncodeEnumValue(value.advancedBlendOp);
    encoder->EncodeUInt32Value(value.srcPremultiplied);
    encoder->EncodeUInt32Value(value.dstPremultiplied);
    encoder->EncodeEnumValue(value.blendOverlap);
    encoder->EncodeUInt32Value(value.clampResults);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.subpassMergeFeedback);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassCreationControlEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.disallowMerging);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassCreationFeedbackInfoEXT& value)
{
    encoder->EncodeUInt32Value(value.postMergeSubpassCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassCreationFeedbackCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pRenderPassFeedback);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassSubpassFeedbackInfoEXT& value)
{
    encoder->EncodeEnumValue(value.subpassMergeStatus);
    encoder->EncodeString(value.description);
    encoder->EncodeUInt32Value(value.postMergeIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassSubpassFeedbackCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pSubpassFeedback);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDirectDriverLoadingInfoLUNARG& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeFunctionPtr(value.pfnGetInstanceProcAddr);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDirectDriverLoadingListLUNARG& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.mode);
    encoder->EncodeUInt32Value(value.driverCount);
    EncodeStructArray(encoder, value.pDrivers, value.driverCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorDescriptionARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.tiling);
    encoder->EncodeEnumValue(value.format);
    encoder->EncodeUInt32Value(value.dimensionCount);
    encoder->EncodeInt64Array(value.pDimensions, value.dimensionCount);
    encoder->EncodeInt64Array(value.pStrides, value.dimensionCount);
    encoder->EncodeFlags64Value(value.usage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.flags);
    EncodeStructPtr(encoder, value.pDescription);
    encoder->EncodeEnumValue(value.sharingMode);
    encoder->EncodeUInt32Value(value.queueFamilyIndexCount);
    encoder->EncodeUInt32Array(value.pQueueFamilyIndices, value.queueFamilyIndexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorMemoryRequirementsInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorARMWrapper>(value.tensor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindTensorMemoryInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorARMWrapper>(value.tensor);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.memoryOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWriteDescriptorSetTensorARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.tensorViewCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::TensorViewARMWrapper>(value.pTensorViews, value.tensorViewCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorFormatPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.optimalTilingTensorFeatures);
    encoder->EncodeFlags64Value(value.linearTilingTensorFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTensorPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxTensorDimensionCount);
    encoder->EncodeUInt64Value(value.maxTensorElements);
    encoder->EncodeUInt64Value(value.maxPerDimensionTensorElements);
    encoder->EncodeInt64Value(value.maxTensorStride);
    encoder->EncodeUInt64Value(value.maxTensorSize);
    encoder->EncodeUInt32Value(value.maxTensorShaderAccessArrayLength);
    encoder->EncodeUInt32Value(value.maxTensorShaderAccessSize);
    encoder->EncodeUInt32Value(value.maxDescriptorSetStorageTensors);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorSetStorageTensors);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindStorageTensors);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindStorageTensors);
    encoder->EncodeUInt32Value(value.shaderStorageTensorArrayNonUniformIndexingNative);
    encoder->EncodeFlagsValue(value.shaderTensorSupportedStages);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorMemoryBarrierARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.srcStageMask);
    encoder->EncodeFlags64Value(value.srcAccessMask);
    encoder->EncodeFlags64Value(value.dstStageMask);
    encoder->EncodeFlags64Value(value.dstAccessMask);
    encoder->EncodeUInt32Value(value.srcQueueFamilyIndex);
    encoder->EncodeUInt32Value(value.dstQueueFamilyIndex);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorARMWrapper>(value.tensor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorDependencyInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.tensorMemoryBarrierCount);
    EncodeStructArray(encoder, value.pTensorMemoryBarriers, value.tensorMemoryBarrierCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTensorFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.tensorNonPacked);
    encoder->EncodeUInt32Value(value.shaderTensorAccess);
    encoder->EncodeUInt32Value(value.shaderStorageTensorArrayDynamicIndexing);
    encoder->EncodeUInt32Value(value.shaderStorageTensorArrayNonUniformIndexing);
    encoder->EncodeUInt32Value(value.descriptorBindingStorageTensorUpdateAfterBind);
    encoder->EncodeUInt32Value(value.tensors);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDeviceTensorMemoryRequirementsARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pCreateInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorCopyARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dimensionCount);
    encoder->EncodeUInt64Array(value.pSrcOffset, value.dimensionCount);
    encoder->EncodeUInt64Array(value.pDstOffset, value.dimensionCount);
    encoder->EncodeUInt64Array(value.pExtent, value.dimensionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyTensorInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorARMWrapper>(value.srcTensor);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorARMWrapper>(value.dstTensor);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryDedicatedAllocateInfoTensorARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorARMWrapper>(value.tensor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalTensorInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.flags);
    EncodeStructPtr(encoder, value.pDescription);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalTensorPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.externalMemoryProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkExternalMemoryTensorCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.handleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorBufferTensorFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.descriptorBufferTensorDescriptors);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorBufferTensorPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeSizeTValue(value.tensorCaptureReplayDescriptorDataSize);
    encoder->EncodeSizeTValue(value.tensorViewCaptureReplayDescriptorDataSize);
    encoder->EncodeSizeTValue(value.tensorDescriptorSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDescriptorGetTensorInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorViewARMWrapper>(value.tensorView);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorCaptureDescriptorDataInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorARMWrapper>(value.tensor);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorViewCaptureDescriptorDataInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::TensorViewARMWrapper>(value.tensorView);
}

void EncodeStruct(ParameterEncoder* encoder, const VkFrameBoundaryTensorsARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.tensorCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::TensorARMWrapper>(value.pTensors, value.tensorCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderModuleIdentifier);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt8Array(value.shaderModuleIdentifierAlgorithmUUID, VK_UUID_SIZE);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineShaderStageModuleIdentifierCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.identifierSize);
    encoder->EncodeUInt8Array(value.pIdentifier, value.identifierSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkShaderModuleIdentifierEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.identifierSize);
    const size_t identifier_count = ParameterEncoder::ClampStaticArrayLength(value.identifierSize, VK_MAX_SHADER_MODULE_IDENTIFIER_SIZE_EXT, "VkShaderModuleIdentifierEXT::identifier");
    encoder->EncodeUInt8Array(value.identifier, identifier_count);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceOpticalFlowFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.opticalFlow);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceOpticalFlowPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.supportedOutputGridSizes);
    encoder->EncodeFlagsValue(value.supportedHintGridSizes);
    encoder->EncodeUInt32Value(value.hintSupported);
    encoder->EncodeUInt32Value(value.costSupported);
    encoder->EncodeUInt32Value(value.bidirectionalFlowSupported);
    encoder->EncodeUInt32Value(value.globalFlowSupported);
    encoder->EncodeUInt32Value(value.minWidth);
    encoder->EncodeUInt32Value(value.minHeight);
    encoder->EncodeUInt32Value(value.maxWidth);
    encoder->EncodeUInt32Value(value.maxHeight);
    encoder->EncodeUInt32Value(value.maxNumRegionsOfInterest);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOpticalFlowImageFormatInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.usage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOpticalFlowImageFormatPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOpticalFlowSessionCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.width);
    encoder->EncodeUInt32Value(value.height);
    encoder->EncodeEnumValue(value.imageFormat);
    encoder->EncodeEnumValue(value.flowVectorFormat);
    encoder->EncodeEnumValue(value.costFormat);
    encoder->EncodeFlagsValue(value.outputGridSize);
    encoder->EncodeFlagsValue(value.hintGridSize);
    encoder->EncodeEnumValue(value.performanceLevel);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOpticalFlowSessionCreatePrivateDataInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.id);
    encoder->EncodeUInt32Value(value.size);
    encoder->EncodeVoidPtr(value.pPrivateData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOpticalFlowExecuteInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLegacyDitheringFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.legacyDithering);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalFormatResolveFeaturesANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.externalFormatResolve);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalFormatResolvePropertiesANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.nullColorAttachmentWithExternalFormatResolve);
    encoder->EncodeEnumValue(value.externalFormatResolveChromaOffsetX);
    encoder->EncodeEnumValue(value.externalFormatResolveChromaOffsetY);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAndroidHardwareBufferFormatResolvePropertiesANDROID& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.colorAttachmentFormat);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceAntiLagFeaturesAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.antiLag);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAntiLagPresentationInfoAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stage);
    encoder->EncodeUInt64Value(value.frameIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAntiLagDataAMD& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.mode);
    encoder->EncodeUInt32Value(value.maxFPS);
    EncodeStructPtr(encoder, value.pPresentationInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderObjectFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderObject);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderObjectPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt8Array(value.shaderBinaryUUID, VK_UUID_SIZE);
    encoder->EncodeUInt32Value(value.shaderBinaryVersion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkShaderCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.stage);
    encoder->EncodeFlagsValue(value.nextStage);
    encoder->EncodeEnumValue(value.codeType);
    encoder->EncodeSizeTValue(value.codeSize);
    encoder->EncodeVoidArray(value.pCode, value.codeSize);
    encoder->EncodeString(value.pName);
    encoder->EncodeUInt32Value(value.setLayoutCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DescriptorSetLayoutWrapper>(value.pSetLayouts, value.setLayoutCount);
    encoder->EncodeUInt32Value(value.pushConstantRangeCount);
    EncodeStructArray(encoder, value.pPushConstantRanges, value.pushConstantRangeCount);
    EncodeStructPtr(encoder, value.pSpecializationInfo);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDepthClampRangeEXT& value)
{
    encoder->EncodeFloatValue(value.minDepthClamp);
    encoder->EncodeFloatValue(value.maxDepthClamp);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTilePropertiesFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.tileProperties);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTilePropertiesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.tileSize);
    EncodeStruct(encoder, value.apronSize);
    EncodeStruct(encoder, value.origin);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceAmigoProfilingFeaturesSEC& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.amigoProfiling);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAmigoProfilingSubmitInfoSEC& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.firstDrawTimestamp);
    encoder->EncodeUInt64Value(value.swapBufferTimestamp);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multiviewPerViewViewports);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.rayTracingInvocationReorderReorderingHint);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rayTracingInvocationReorder);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeVectorPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.cooperativeVectorSupportedStages);
    encoder->EncodeUInt32Value(value.cooperativeVectorTrainingFloat16Accumulation);
    encoder->EncodeUInt32Value(value.cooperativeVectorTrainingFloat32Accumulation);
    encoder->EncodeUInt32Value(value.maxCooperativeVectorComponents);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeVectorFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeVector);
    encoder->EncodeUInt32Value(value.cooperativeVectorTraining);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCooperativeVectorPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.inputType);
    encoder->EncodeEnumValue(value.inputInterpretation);
    encoder->EncodeEnumValue(value.matrixInterpretation);
    encoder->EncodeEnumValue(value.biasInterpretation);
    encoder->EncodeEnumValue(value.resultType);
    encoder->EncodeUInt32Value(value.transpose);
}

void EncodeStruct(ParameterEncoder* encoder, const VkConvertCooperativeVectorMatrixInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeSizeTValue(value.srcSize);
    EncodeStruct(encoder, value.srcData);
    encoder->EncodeSizeTPtr(value.pDstSize);
    EncodeStruct(encoder, value.dstData);
    encoder->EncodeEnumValue(value.srcComponentType);
    encoder->EncodeEnumValue(value.dstComponentType);
    encoder->EncodeUInt32Value(value.numRows);
    encoder->EncodeUInt32Value(value.numColumns);
    encoder->EncodeEnumValue(value.srcLayout);
    encoder->EncodeSizeTValue(value.srcStride);
    encoder->EncodeEnumValue(value.dstLayout);
    encoder->EncodeSizeTValue(value.dstStride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.extendedSparseAddressSpace);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.extendedSparseAddressSpaceSize);
    encoder->EncodeFlagsValue(value.extendedSparseImageUsageFlags);
    encoder->EncodeFlagsValue(value.extendedSparseBufferUsageFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.legacyVertexAttributes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.nativeUnalignedPerformance);
}

void EncodeStruct(ParameterEncoder* encoder, const VkLayerSettingsCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.settingCount);
    EncodeStructArray(encoder, value.pSettings, value.settingCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderCoreBuiltins);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.shaderCoreMask);
    encoder->EncodeUInt32Value(value.shaderCoreCount);
    encoder->EncodeUInt32Value(value.shaderWarpsPerCore);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dynamicRenderingUnusedAttachments);
}

void EncodeStruct(ParameterEncoder* encoder, const VkLatencySleepModeInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.lowLatencyMode);
    encoder->EncodeUInt32Value(value.lowLatencyBoost);
    encoder->EncodeUInt32Value(value.minimumIntervalUs);
}

void EncodeStruct(ParameterEncoder* encoder, const VkLatencySleepInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::SemaphoreWrapper>(value.signalSemaphore);
    encoder->EncodeUInt64Value(value.value);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSetLatencyMarkerInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.presentID);
    encoder->EncodeEnumValue(value.marker);
}

void EncodeStruct(ParameterEncoder* encoder, const VkLatencyTimingsFrameReportNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.presentID);
    encoder->EncodeUInt64Value(value.inputSampleTimeUs);
    encoder->EncodeUInt64Value(value.simStartTimeUs);
    encoder->EncodeUInt64Value(value.simEndTimeUs);
    encoder->EncodeUInt64Value(value.renderSubmitStartTimeUs);
    encoder->EncodeUInt64Value(value.renderSubmitEndTimeUs);
    encoder->EncodeUInt64Value(value.presentStartTimeUs);
    encoder->EncodeUInt64Value(value.presentEndTimeUs);
    encoder->EncodeUInt64Value(value.driverStartTimeUs);
    encoder->EncodeUInt64Value(value.driverEndTimeUs);
    encoder->EncodeUInt64Value(value.osRenderQueueStartTimeUs);
    encoder->EncodeUInt64Value(value.osRenderQueueEndTimeUs);
    encoder->EncodeUInt64Value(value.gpuRenderStartTimeUs);
    encoder->EncodeUInt64Value(value.gpuRenderEndTimeUs);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGetLatencyMarkerInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.timingCount);
    EncodeStructArray(encoder, value.pTimings, value.timingCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkLatencySubmissionPresentIdNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.presentID);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainLatencyCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.latencyModeEnable);
}

void EncodeStruct(ParameterEncoder* encoder, const VkOutOfBandQueueTypeInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.queueType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkLatencySurfaceCapabilitiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentModeCount);
    encoder->EncodeEnumArray(value.pPresentModes, value.presentModeCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDataGraphFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dataGraph);
    encoder->EncodeUInt32Value(value.dataGraphUpdateAfterBind);
    encoder->EncodeUInt32Value(value.dataGraphSpecializationConstants);
    encoder->EncodeUInt32Value(value.dataGraphDescriptorBuffer);
    encoder->EncodeUInt32Value(value.dataGraphShaderModule);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineResourceInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.descriptorSet);
    encoder->EncodeUInt32Value(value.binding);
    encoder->EncodeUInt32Value(value.arrayElement);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineCompilerControlCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeString(value.pVendorOptions);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeUInt32Value(value.resourceInfoCount);
    EncodeStructArray(encoder, value.pResourceInfos, value.resourceInfoCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineShaderModuleCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ShaderModuleWrapper>(value.module);
    encoder->EncodeString(value.pName);
    EncodeStructPtr(encoder, value.pSpecializationInfo);
    encoder->EncodeUInt32Value(value.constantCount);
    EncodeStructArray(encoder, value.pConstants, value.constantCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineSessionCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.flags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.dataGraphPipeline);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineSessionBindPointRequirementsInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DataGraphPipelineSessionARMWrapper>(value.session);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineSessionBindPointRequirementARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.bindPoint);
    encoder->EncodeEnumValue(value.bindPointType);
    encoder->EncodeUInt32Value(value.numObjects);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineSessionMemoryRequirementsInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DataGraphPipelineSessionARMWrapper>(value.session);
    encoder->EncodeEnumValue(value.bindPoint);
    encoder->EncodeUInt32Value(value.objectIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindDataGraphPipelineSessionMemoryInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DataGraphPipelineSessionARMWrapper>(value.session);
    encoder->EncodeEnumValue(value.bindPoint);
    encoder->EncodeUInt32Value(value.objectIndex);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeUInt64Value(value.memoryOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.dataGraphPipeline);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelinePropertyQueryResultARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.property);
    encoder->EncodeUInt32Value(value.isText);
    encoder->EncodeSizeTValue(value.dataSize);
    encoder->EncodeVoidArray(value.pData, value.dataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineIdentifierCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.identifierSize);
    encoder->EncodeUInt8Array(value.pIdentifier, value.identifierSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineDispatchInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDataGraphProcessingEngineARM& value)
{
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt32Value(value.isForeign);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDataGraphOperationSupportARM& value)
{
    encoder->EncodeEnumValue(value.operationType);
    encoder->EncodeString(value.name);
    encoder->EncodeUInt32Value(value.version);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyDataGraphPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.engine);
    EncodeStruct(encoder, value.operation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphProcessingEngineCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.processingEngineCount);
    EncodeStructArray(encoder, value.pProcessingEngines, value.processingEngineCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.queueFamilyIndex);
    encoder->EncodeEnumValue(value.engineType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyDataGraphProcessingEnginePropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.foreignSemaphoreHandleTypes);
    encoder->EncodeFlagsValue(value.foreignMemoryHandleTypes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dimension);
    encoder->EncodeUInt32Value(value.zeroCount);
    encoder->EncodeUInt32Value(value.groupSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multiviewPerViewRenderAreas);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.perViewRenderAreaCount);
    EncodeStructArray(encoder, value.pPerViewRenderAreas, value.perViewRenderAreaCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePerStageDescriptorSetFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.perStageDescriptorSet);
    encoder->EncodeUInt32Value(value.dynamicPipelineLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageProcessing2FeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.textureBlockMatch2);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageProcessing2PropertiesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.maxBlockMatchWindow);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerBlockMatchWindowCreateInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStruct(encoder, value.windowExtent);
    encoder->EncodeEnumValue(value.windowCompareMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCubicWeightsFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.selectableCubicWeights);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerCubicWeightsCreateInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.cubicWeights);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBlitImageCubicWeightsInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.cubicWeights);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceYcbcrDegammaFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.ycbcrDegamma);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.enableYDegamma);
    encoder->EncodeUInt32Value(value.enableCbCrDegamma);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCubicClampFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cubicRangeClamp);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.attachmentFeedbackLoopDynamicState);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceLayeredDriverPropertiesMSFT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.underlyingAPI);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.descriptorPoolOverallocation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTileMemoryHeapFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.tileMemoryHeap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceTileMemoryHeapPropertiesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.queueSubmitBoundary);
    encoder->EncodeUInt32Value(value.tileBufferTransfers);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTileMemoryRequirementsQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeUInt64Value(value.alignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTileMemoryBindInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTileMemorySizeInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDecompressMemoryRegionEXT& value)
{
    encoder->EncodeUInt64Value(value.srcAddress);
    encoder->EncodeUInt64Value(value.dstAddress);
    encoder->EncodeUInt64Value(value.compressedSize);
    encoder->EncodeUInt64Value(value.decompressedSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDecompressMemoryInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.decompressionMethod);
    encoder->EncodeUInt32Value(value.regionCount);
    EncodeStructArray(encoder, value.pRegions, value.regionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMemoryDecompressionFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryDecompression);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMemoryDecompressionPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.decompressionMethods);
    encoder->EncodeUInt64Value(value.maxDecompressionIndirectCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplaySurfaceStereoCreateInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.stereoType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDisplayModeStereoPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hdmi3DSupported);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRawAccessChainsFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderRawAccessChains);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCommandBufferInheritanceFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.commandBufferInheritance);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderFloat16VectorAtomics);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderReplicatedComposites);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorRollingBackingCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Array(value.wraps, VK_MAX_TENSOR_CREATE_INFO_ROLLING_BACKING_WRAP_COUNT_ARM);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTensorExplicitTilingFormatPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlags64Value(value.brick16TilingTensorFeatures);
    encoder->EncodeFlags64Value(value.brick8TilingTensorFeatures);
    encoder->EncodeFlags64Value(value.brick4TilingTensorFeatures);
    encoder->EncodeFlags64Value(value.blockUTilingTensorFeatures);
    encoder->EncodeFlags64Value(value.blockU64kTilingTensorFeatures);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderFloat8FeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderFloat8);
    encoder->EncodeUInt32Value(value.shaderFloat8CooperativeMatrix);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingValidationFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rayTracingValidation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.partitionedAccelerationStructure);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxPartitionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPartitionedAccelerationStructureFlagsNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.enablePartitionTranslation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkStridedDeviceAddressNV& value)
{
    encoder->EncodeUInt64Value(value.startAddress);
    encoder->EncodeUInt64Value(value.strideInBytes);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBuildPartitionedAccelerationStructureIndirectCommandNV& value)
{
    encoder->EncodeEnumValue(value.opType);
    encoder->EncodeUInt32Value(value.argCount);
    EncodeStruct(encoder, value.argData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPartitionedAccelerationStructureWriteInstanceDataNV& value)
{
    EncodeStruct(encoder, value.transform);
    encoder->EncodeFloatArray(value.explicitAABB, 6);
    encoder->EncodeUInt32Value(value.instanceID);
    encoder->EncodeUInt32Value(value.instanceMask);
    encoder->EncodeUInt32Value(value.instanceContributionToHitGroupIndex);
    encoder->EncodeFlagsValue(value.instanceFlags);
    encoder->EncodeUInt32Value(value.instanceIndex);
    encoder->EncodeUInt32Value(value.partitionIndex);
    encoder->EncodeUInt64Value(value.accelerationStructure);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPartitionedAccelerationStructureUpdateInstanceDataNV& value)
{
    encoder->EncodeUInt32Value(value.instanceIndex);
    encoder->EncodeUInt32Value(value.instanceContributionToHitGroupIndex);
    encoder->EncodeUInt64Value(value.accelerationStructure);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPartitionedAccelerationStructureWritePartitionTranslationDataNV& value)
{
    encoder->EncodeUInt32Value(value.partitionIndex);
    encoder->EncodeFloatArray(value.partitionTranslation, 3);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWriteDescriptorSetPartitionedAccelerationStructureNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.accelerationStructureCount);
    encoder->EncodeUInt64Array(value.pAccelerationStructures, value.accelerationStructureCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPartitionedAccelerationStructureInstancesInputNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.instanceCount);
    encoder->EncodeUInt32Value(value.maxInstancePerPartitionCount);
    encoder->EncodeUInt32Value(value.partitionCount);
    encoder->EncodeUInt32Value(value.maxInstanceInGlobalPartitionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBuildPartitionedAccelerationStructureInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.input);
    encoder->EncodeUInt64Value(value.srcAccelerationStructureData);
    encoder->EncodeUInt64Value(value.dstAccelerationStructureData);
    encoder->EncodeUInt64Value(value.scratchData);
    encoder->EncodeUInt64Value(value.srcInfos);
    encoder->EncodeUInt64Value(value.srcInfosCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureBuildSizesInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.accelerationStructureSize);
    encoder->EncodeUInt64Value(value.updateScratchSize);
    encoder->EncodeUInt64Value(value.buildScratchSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceGeneratedCommands);
    encoder->EncodeUInt32Value(value.dynamicGeneratedPipelineLayout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxIndirectPipelineCount);
    encoder->EncodeUInt32Value(value.maxIndirectShaderObjectCount);
    encoder->EncodeUInt32Value(value.maxIndirectSequenceCount);
    encoder->EncodeUInt32Value(value.maxIndirectCommandsTokenCount);
    encoder->EncodeUInt32Value(value.maxIndirectCommandsTokenOffset);
    encoder->EncodeUInt32Value(value.maxIndirectCommandsIndirectStride);
    encoder->EncodeFlagsValue(value.supportedIndirectCommandsInputModes);
    encoder->EncodeFlagsValue(value.supportedIndirectCommandsShaderStages);
    encoder->EncodeFlagsValue(value.supportedIndirectCommandsShaderStagesPipelineBinding);
    encoder->EncodeFlagsValue(value.supportedIndirectCommandsShaderStagesShaderBinding);
    encoder->EncodeUInt32Value(value.deviceGeneratedCommandsTransformFeedback);
    encoder->EncodeUInt32Value(value.deviceGeneratedCommandsMultiDrawIndirectCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeneratedCommandsMemoryRequirementsInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::IndirectExecutionSetEXTWrapper>(value.indirectExecutionSet);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::IndirectCommandsLayoutEXTWrapper>(value.indirectCommandsLayout);
    encoder->EncodeUInt32Value(value.maxSequenceCount);
    encoder->EncodeUInt32Value(value.maxDrawCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectExecutionSetPipelineInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.initialPipeline);
    encoder->EncodeUInt32Value(value.maxPipelineCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectExecutionSetShaderLayoutInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.setLayoutCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::DescriptorSetLayoutWrapper>(value.pSetLayouts, value.setLayoutCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectExecutionSetShaderInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::ShaderEXTWrapper>(value.pInitialShaders, value.shaderCount);
    EncodeStructArray(encoder, value.pSetLayoutInfos, value.shaderCount);
    encoder->EncodeUInt32Value(value.maxShaderCount);
    encoder->EncodeUInt32Value(value.pushConstantRangeCount);
    EncodeStructArray(encoder, value.pPushConstantRanges, value.pushConstantRangeCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectExecutionSetCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    switch (value.type)
    {
        case VK_INDIRECT_EXECUTION_SET_INFO_TYPE_PIPELINES_EXT:
        {
            EncodeStructPtr(encoder, value.info.pPipelineInfo);
            break;
        }
        case VK_INDIRECT_EXECUTION_SET_INFO_TYPE_SHADER_OBJECTS_EXT:
        {
            EncodeStructPtr(encoder, value.info.pShaderInfo);
            break;
        }
        default:
            break;
    }
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeneratedCommandsInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.shaderStages);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::IndirectExecutionSetEXTWrapper>(value.indirectExecutionSet);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::IndirectCommandsLayoutEXTWrapper>(value.indirectCommandsLayout);
    encoder->EncodeUInt64Value(value.indirectAddress);
    encoder->EncodeUInt64Value(value.indirectAddressSize);
    encoder->EncodeUInt64Value(value.preprocessAddress);
    encoder->EncodeUInt64Value(value.preprocessSize);
    encoder->EncodeUInt32Value(value.maxSequenceCount);
    encoder->EncodeUInt64Value(value.sequenceCountAddress);
    encoder->EncodeUInt32Value(value.maxDrawCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWriteIndirectExecutionSetPipelineEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.index);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsPushConstantTokenEXT& value)
{
    EncodeStruct(encoder, value.updateRange);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsVertexBufferTokenEXT& value)
{
    encoder->EncodeUInt32Value(value.vertexBindingUnit);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsIndexBufferTokenEXT& value)
{
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsExecutionSetTokenEXT& value)
{
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeFlagsValue(value.shaderStages);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsLayoutTokenEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    switch (value.type)
    {
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_CONSTANT_EXT:
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_SEQUENCE_INDEX_EXT:
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_DATA_EXT:
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_DATA_SEQUENCE_INDEX_EXT:
        {
            EncodeStructPtr(encoder, value.data.pPushConstant);
            break;
        }
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_VERTEX_BUFFER_EXT:
        {
            EncodeStructPtr(encoder, value.data.pVertexBuffer);
            break;
        }
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_INDEX_BUFFER_EXT:
        {
            EncodeStructPtr(encoder, value.data.pIndexBuffer);
            break;
        }
        case VK_INDIRECT_COMMANDS_TOKEN_TYPE_EXECUTION_SET_EXT:
        {
            EncodeStructPtr(encoder, value.data.pExecutionSet);
            break;
        }
        default:
            break;
    }
    encoder->EncodeUInt32Value(value.offset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkIndirectCommandsLayoutCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeFlagsValue(value.shaderStages);
    encoder->EncodeUInt32Value(value.indirectStride);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.pipelineLayout);
    encoder->EncodeUInt32Value(value.tokenCount);
    EncodeStructArray(encoder, value.pTokens, value.tokenCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrawIndirectCountIndirectCommandEXT& value)
{
    encoder->EncodeUInt64Value(value.bufferAddress);
    encoder->EncodeUInt32Value(value.stride);
    encoder->EncodeUInt32Value(value.commandCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindVertexBufferIndirectCommandEXT& value)
{
    encoder->EncodeUInt64Value(value.bufferAddress);
    encoder->EncodeUInt32Value(value.size);
    encoder->EncodeUInt32Value(value.stride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBindIndexBufferIndirectCommandEXT& value)
{
    encoder->EncodeUInt64Value(value.bufferAddress);
    encoder->EncodeUInt32Value(value.size);
    encoder->EncodeEnumValue(value.indexType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeneratedCommandsPipelineInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.pipeline);
}

void EncodeStruct(ParameterEncoder* encoder, const VkGeneratedCommandsShaderInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::ShaderEXTWrapper>(value.pShaders, value.shaderCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWriteIndirectExecutionSetShaderEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.index);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::ShaderEXTWrapper>(value.shader);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageAlignmentControlFeaturesMESA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.imageAlignmentControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageAlignmentControlPropertiesMESA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.supportedImageAlignmentMask);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageAlignmentControlCreateInfoMESA& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maximumRequestedAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPushConstantBankInfoNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.bank);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePushConstantBankFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pushConstantBank);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePushConstantBankPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxGraphicsPushConstantBanks);
    encoder->EncodeUInt32Value(value.maxComputePushConstantBanks);
    encoder->EncodeUInt32Value(value.maxGraphicsPushDataBanks);
    encoder->EncodeUInt32Value(value.maxComputePushDataBanks);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.rayTracingInvocationReorderReorderingHint);
    encoder->EncodeUInt32Value(value.maxShaderBindingTableRecordIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rayTracingInvocationReorder);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDepthClampControlFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.depthClampControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineViewportDepthClampControlCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.depthClampMode);
    EncodeStructPtr(encoder, value.pDepthClampRange);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceHdrVividFeaturesHUAWEI& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hdrVivid);
}

void EncodeStruct(ParameterEncoder* encoder, const VkHdrVividDynamicMetadataHUAWEI& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeSizeTValue(value.dynamicMetadataSize);
    encoder->EncodeVoidArray(value.pDynamicMetadata, value.dynamicMetadataSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCooperativeMatrixFlexibleDimensionsPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.MGranularity);
    encoder->EncodeUInt32Value(value.NGranularity);
    encoder->EncodeUInt32Value(value.KGranularity);
    encoder->EncodeEnumValue(value.AType);
    encoder->EncodeEnumValue(value.BType);
    encoder->EncodeEnumValue(value.CType);
    encoder->EncodeEnumValue(value.ResultType);
    encoder->EncodeUInt32Value(value.saturatingAccumulation);
    encoder->EncodeEnumValue(value.scope);
    encoder->EncodeUInt32Value(value.workgroupInvocations);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrix2FeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeMatrixWorkgroupScope);
    encoder->EncodeUInt32Value(value.cooperativeMatrixFlexibleDimensions);
    encoder->EncodeUInt32Value(value.cooperativeMatrixReductions);
    encoder->EncodeUInt32Value(value.cooperativeMatrixConversions);
    encoder->EncodeUInt32Value(value.cooperativeMatrixPerElementOperations);
    encoder->EncodeUInt32Value(value.cooperativeMatrixTensorAddressing);
    encoder->EncodeUInt32Value(value.cooperativeMatrixBlockLoads);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrix2PropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeMatrixWorkgroupScopeMaxWorkgroupSize);
    encoder->EncodeUInt32Value(value.cooperativeMatrixFlexibleDimensionsMaxDimension);
    encoder->EncodeUInt32Value(value.cooperativeMatrixWorkgroupScopeReservedSharedMemory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineOpacityMicromapFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineOpacityMicromap);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImportMemoryMetalHandleInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.handleType);
    encoder->EncodeVoidPtr(value.handle);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryMetalHandlePropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.memoryTypeBits);
}

void EncodeStruct(ParameterEncoder* encoder, const VkMemoryGetMetalHandleInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::DeviceMemoryWrapper>(value.memory);
    encoder->EncodeEnumValue(value.handleType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePerformanceCountersByRegionFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.performanceCountersByRegion);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePerformanceCountersByRegionPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxPerRegionPerformanceCounters);
    EncodeStruct(encoder, value.performanceCounterRegionSize);
    encoder->EncodeUInt32Value(value.rowStrideAlignment);
    encoder->EncodeUInt32Value(value.regionAlignment);
    encoder->EncodeUInt32Value(value.identityTransformOrder);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceCounterARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.counterID);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPerformanceCounterDescriptionARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeString(value.name);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRenderPassPerformanceCountersByRegionBeginInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.counterAddressCount);
    encoder->EncodeUInt64Array(value.pCounterAddresses, value.counterAddressCount);
    encoder->EncodeUInt32Value(value.serializeRegions);
    encoder->EncodeUInt32Value(value.counterIndexCount);
    encoder->EncodeUInt32Array(value.pCounterIndices, value.counterIndexCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.vertexAttributeRobustness);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFormatPackFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.formatPack);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.fragmentDensityMapLayered);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxFragmentDensityMapLayers);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineFragmentDensityMapLayeredCreateInfoVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxFragmentDensityMapLayers);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSetPresentConfigNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.numFramesPerBatch);
    encoder->EncodeUInt32Value(value.presentConfigFeedback);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePresentMeteringFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.presentMetering);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multisampledRenderToSwapchain);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSwapchainFlagsSurfaceCapabilitiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.swapchainSupportedFlags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.zeroInitializeDeviceMemory);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShader64BitIndexingFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shader64BitIndexing);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCustomResolveFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.customResolve);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBeginCustomResolveInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCustomResolveCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.customResolve);
    encoder->EncodeUInt32Value(value.colorAttachmentCount);
    encoder->EncodeEnumArray(value.pColorAttachmentFormats, value.colorAttachmentCount);
    encoder->EncodeEnumValue(value.depthAttachmentFormat);
    encoder->EncodeEnumValue(value.stencilAttachmentFormat);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPipelineCacheHeaderVersionDataGraphQCOM& value)
{
    encoder->EncodeUInt32Value(value.headerSize);
    encoder->EncodeEnumValue(value.headerVersion);
    encoder->EncodeEnumValue(value.cacheType);
    encoder->EncodeUInt32Value(value.cacheVersion);
    encoder->EncodeUInt32Array(value.toolchainVersion, VK_DATA_GRAPH_MODEL_TOOLCHAIN_VERSION_LENGTH_QCOM);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineBuiltinModelCreateInfoQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    EncodeStructPtr(encoder, value.pOperation);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDataGraphModelFeaturesQCOM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dataGraphModel);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dataGraphOpticalFlow);
}

void EncodeStruct(ParameterEncoder* encoder, const VkQueueFamilyDataGraphOpticalFlowPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.supportedOutputGridSizes);
    encoder->EncodeFlagsValue(value.supportedHintGridSizes);
    encoder->EncodeUInt32Value(value.hintSupported);
    encoder->EncodeUInt32Value(value.costSupported);
    encoder->EncodeUInt32Value(value.minWidth);
    encoder->EncodeUInt32Value(value.minHeight);
    encoder->EncodeUInt32Value(value.maxWidth);
    encoder->EncodeUInt32Value(value.maxHeight);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineOpticalFlowCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.width);
    encoder->EncodeUInt32Value(value.height);
    encoder->EncodeEnumValue(value.imageFormat);
    encoder->EncodeEnumValue(value.flowVectorFormat);
    encoder->EncodeEnumValue(value.costFormat);
    encoder->EncodeFlagsValue(value.outputGridSize);
    encoder->EncodeFlagsValue(value.hintGridSize);
    encoder->EncodeEnumValue(value.performanceLevel);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphOpticalFlowImageFormatPropertiesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.format);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphOpticalFlowImageFormatInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.usage);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineOpticalFlowDispatchInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.meanFlowL1NormHint);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineResourceInfoImageLayoutARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.layout);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineSingleNodeConnectionARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.set);
    encoder->EncodeUInt32Value(value.binding);
    encoder->EncodeEnumValue(value.connection);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineSingleNodeCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.nodeType);
    encoder->EncodeUInt32Value(value.connectionCount);
    EncodeStructArray(encoder, value.pConnections, value.connectionCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderLongVectorFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.longVector);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderLongVectorPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxVectorComponents);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.pipelineCacheIncrementalMode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderUniformBufferUnsizedArray);
}

void EncodeStruct(ParameterEncoder* encoder, const VkComputeOccupancyPriorityParametersNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeFloatValue(value.occupancyPriority);
    encoder->EncodeFloatValue(value.occupancyThrottling);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.computeOccupancyPriority);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMultiLevelAccelerationStructureFeaturesAMDX& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multiLevelAccelerationStructure);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCooperativeMatrixProperties2EXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.MGranularity);
    encoder->EncodeUInt32Value(value.NGranularity);
    encoder->EncodeUInt32Value(value.KGranularity);
    encoder->EncodeEnumValue(value.AType);
    encoder->EncodeEnumValue(value.BType);
    encoder->EncodeEnumValue(value.CType);
    encoder->EncodeEnumValue(value.ResultType);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixInfo2EXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.scope);
    encoder->EncodeUInt32Value(value.invocations);
    encoder->EncodeUInt32Value(value.subgroupSize);
    encoder->EncodeFlagsValue(value.flags);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeMatrixProperties2);
    encoder->EncodeUInt32Value(value.cooperativeMatrixReductions);
    encoder->EncodeUInt32Value(value.cooperativeMatrixConversions);
    encoder->EncodeUInt32Value(value.cooperativeMatrixPerElementOperations);
    encoder->EncodeUInt32Value(value.cooperativeMatrixGetCoordinate);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderSubgroupPartitioned);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeMatrixArmLayouts);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderFloat4);
    encoder->EncodeUInt32Value(value.shaderFloat6);
    encoder->EncodeUInt32Value(value.shaderFloat8UnsignedE8M0);
    encoder->EncodeUInt32Value(value.shaderMXInt8);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderMixedFloatDotProductFloat16AccFloat32);
    encoder->EncodeUInt32Value(value.shaderMixedFloatDotProductFloat16AccFloat16);
    encoder->EncodeUInt32Value(value.shaderMixedFloatDotProductBFloat16Acc);
    encoder->EncodeUInt32Value(value.shaderMixedFloatDotProductFloat8AccFloat32);
}

void EncodeStruct(ParameterEncoder* encoder, const VkThrottleHintSubmitInfoSEC& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.throttleHint);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceThrottleHintFeaturesSEC& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.throttleHint);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.dataGraphNeuralAcceleratorStatistics);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineNeuralStatisticsCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.allowNeuralStatistics);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.externalSemaphoreDrmSyncobj);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.primitiveRestartIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.vertexAddressBindingUnrestricted);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceImageTilingControlFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.imageTilingControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkImageTilingControlCreateInfoEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.tilingControl);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeMatrixDecodeVector);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceCooperativeVectorFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.cooperativeVector);
    encoder->EncodeUInt32Value(value.cooperativeVectorTraining);
    encoder->EncodeUInt32Value(value.cooperativeVectorRobustBufferAccess);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderEarlyAndLateFragmentTests);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDevicePrivateDataBaseHandleFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.privateDataBaseHandle);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceInfoPropertiesINTEL& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.deviceIpVersionArch);
    encoder->EncodeUInt32Value(value.deviceIpVersionRelease);
    encoder->EncodeUInt32Value(value.deviceIpVersionRevision);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.bufferDeviceAddressAllocationAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxBufferDeviceAddressAllocationAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkBufferDeviceAddressAlignmentAllocateInfoVALVE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.alignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.ycbcrImageMipmaps);
}

void EncodeStruct(ParameterEncoder* encoder, const VkYcbcrImageMipmapsImageFormatPropertiesNV& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.multiLevelViews);
    encoder->EncodeUInt32Value(value.multiLevelYcbcrConversion);
    encoder->EncodeUInt32Value(value.preciseLevelDimensions);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hdrSmpteSt209450);
}

void EncodeStruct(ParameterEncoder* encoder, const VkHdrSmpteSt209450GOOGLE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeSizeTValue(value.metadataSize);
    encoder->EncodeVoidArray(value.pMetadata, value.metadataSize);
    encoder->EncodeEnumValue(value.powerPreference);
}

void EncodeStruct(ParameterEncoder* encoder, const VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.hdrSmpteSt209450Supported);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureBuildRangeInfoKHR& value)
{
    encoder->EncodeUInt32Value(value.primitiveCount);
    encoder->EncodeUInt32Value(value.primitiveOffset);
    encoder->EncodeUInt32Value(value.firstVertex);
    encoder->EncodeUInt32Value(value.transformOffset);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureGeometryTrianglesDataKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeEnumValue(value.vertexFormat);
    EncodeStruct(encoder, value.vertexData);
    encoder->EncodeUInt64Value(value.vertexStride);
    encoder->EncodeUInt32Value(value.maxVertex);
    encoder->EncodeEnumValue(value.indexType);
    EncodeStruct(encoder, value.indexData);
    EncodeStruct(encoder, value.transformData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureGeometryAabbsDataKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.data);
    encoder->EncodeUInt64Value(value.stride);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureGeometryInstancesDataKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.arrayOfPointers);
    EncodeStruct(encoder, value.data);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureBuildGeometryInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeEnumValue(value.mode);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.srcAccelerationStructure);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.dstAccelerationStructure);
    encoder->EncodeUInt32Value(value.geometryCount);
    EncodeStructArray(encoder, value.pGeometries, value.geometryCount);
    EncodeStructArray2D(encoder, value.ppGeometries, value.geometryCount, 1);
    EncodeStruct(encoder, value.scratchData);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.createFlags);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::BufferWrapper>(value.buffer);
    encoder->EncodeUInt64Value(value.offset);
    encoder->EncodeUInt64Value(value.size);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt64Value(value.deviceAddress);
}

void EncodeStruct(ParameterEncoder* encoder, const VkWriteDescriptorSetAccelerationStructureKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.accelerationStructureCount);
    encoder->EncodeVulkanHandleArray<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.pAccelerationStructures, value.accelerationStructureCount);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceAccelerationStructureFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.accelerationStructure);
    encoder->EncodeUInt32Value(value.accelerationStructureCaptureReplay);
    encoder->EncodeUInt32Value(value.accelerationStructureIndirectBuild);
    encoder->EncodeUInt32Value(value.accelerationStructureHostCommands);
    encoder->EncodeUInt32Value(value.descriptorBindingAccelerationStructureUpdateAfterBind);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceAccelerationStructurePropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt64Value(value.maxGeometryCount);
    encoder->EncodeUInt64Value(value.maxInstanceCount);
    encoder->EncodeUInt64Value(value.maxPrimitiveCount);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorAccelerationStructures);
    encoder->EncodeUInt32Value(value.maxPerStageDescriptorUpdateAfterBindAccelerationStructures);
    encoder->EncodeUInt32Value(value.maxDescriptorSetAccelerationStructures);
    encoder->EncodeUInt32Value(value.maxDescriptorSetUpdateAfterBindAccelerationStructures);
    encoder->EncodeUInt32Value(value.minAccelerationStructureScratchOffsetAlignment);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureDeviceAddressInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.accelerationStructure);
}

void EncodeStruct(ParameterEncoder* encoder, const VkAccelerationStructureVersionInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt8Array(value.pVersionData, 2*VK_UUID_SIZE);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyAccelerationStructureToMemoryInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.src);
    EncodeStruct(encoder, value.dst);
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyMemoryToAccelerationStructureInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    EncodeStruct(encoder, value.src);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.dst);
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkCopyAccelerationStructureInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.src);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::AccelerationStructureKHRWrapper>(value.dst);
    encoder->EncodeEnumValue(value.mode);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRayTracingShaderGroupCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeEnumValue(value.type);
    encoder->EncodeUInt32Value(value.generalShader);
    encoder->EncodeUInt32Value(value.closestHitShader);
    encoder->EncodeUInt32Value(value.anyHitShader);
    encoder->EncodeUInt32Value(value.intersectionShader);
    encoder->EncodeVoidPtr(value.pShaderGroupCaptureReplayHandle);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRayTracingPipelineInterfaceCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStructIfValid(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxPipelineRayPayloadSize);
    encoder->EncodeUInt32Value(value.maxPipelineRayHitAttributeSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkRayTracingPipelineCreateInfoKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeFlagsValue(value.flags);
    encoder->EncodeUInt32Value(value.stageCount);
    EncodeStructArray(encoder, value.pStages, value.stageCount);
    encoder->EncodeUInt32Value(value.groupCount);
    EncodeStructArray(encoder, value.pGroups, value.groupCount);
    encoder->EncodeUInt32Value(value.maxPipelineRayRecursionDepth);
    EncodeStructPtr(encoder, value.pLibraryInfo);
    EncodeStructPtr(encoder, value.pLibraryInterface);
    EncodeStructPtr(encoder, value.pDynamicState);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineLayoutWrapper>(value.layout);
    encoder->EncodeVulkanHandleValue<vulkan_wrappers::PipelineWrapper>(value.basePipelineHandle);
    encoder->EncodeInt32Value(value.basePipelineIndex);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingPipelineFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rayTracingPipeline);
    encoder->EncodeUInt32Value(value.rayTracingPipelineShaderGroupHandleCaptureReplay);
    encoder->EncodeUInt32Value(value.rayTracingPipelineShaderGroupHandleCaptureReplayMixed);
    encoder->EncodeUInt32Value(value.rayTracingPipelineTraceRaysIndirect);
    encoder->EncodeUInt32Value(value.rayTraversalPrimitiveCulling);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayTracingPipelinePropertiesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.shaderGroupHandleSize);
    encoder->EncodeUInt32Value(value.maxRayRecursionDepth);
    encoder->EncodeUInt32Value(value.maxShaderGroupStride);
    encoder->EncodeUInt32Value(value.shaderGroupBaseAlignment);
    encoder->EncodeUInt32Value(value.shaderGroupHandleCaptureReplaySize);
    encoder->EncodeUInt32Value(value.maxRayDispatchInvocationCount);
    encoder->EncodeUInt32Value(value.shaderGroupHandleAlignment);
    encoder->EncodeUInt32Value(value.maxRayHitAttributeSize);
}

void EncodeStruct(ParameterEncoder* encoder, const VkStridedDeviceAddressRegionKHR& value)
{
    encoder->EncodeUInt64Value(value.deviceAddress);
    encoder->EncodeUInt64Value(value.stride);
    encoder->EncodeUInt64Value(value.size);
}

void EncodeStruct(ParameterEncoder* encoder, const VkTraceRaysIndirectCommandKHR& value)
{
    encoder->EncodeUInt32Value(value.width);
    encoder->EncodeUInt32Value(value.height);
    encoder->EncodeUInt32Value(value.depth);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceRayQueryFeaturesKHR& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.rayQuery);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMeshShaderFeaturesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.taskShader);
    encoder->EncodeUInt32Value(value.meshShader);
    encoder->EncodeUInt32Value(value.multiviewMeshShader);
    encoder->EncodeUInt32Value(value.primitiveFragmentShadingRateMeshShader);
    encoder->EncodeUInt32Value(value.meshShaderQueries);
}

void EncodeStruct(ParameterEncoder* encoder, const VkPhysicalDeviceMeshShaderPropertiesEXT& value)
{
    encoder->EncodeEnumValue(value.sType);
    EncodePNextStruct(encoder, value.pNext);
    encoder->EncodeUInt32Value(value.maxTaskWorkGroupTotalCount);
    encoder->EncodeUInt32Array(value.maxTaskWorkGroupCount, 3);
    encoder->EncodeUInt32Value(value.maxTaskWorkGroupInvocations);
    encoder->EncodeUInt32Array(value.maxTaskWorkGroupSize, 3);
    encoder->EncodeUInt32Value(value.maxTaskPayloadSize);
    encoder->EncodeUInt32Value(value.maxTaskSharedMemorySize);
    encoder->EncodeUInt32Value(value.maxTaskPayloadAndSharedMemorySize);
    encoder->EncodeUInt32Value(value.maxMeshWorkGroupTotalCount);
    encoder->EncodeUInt32Array(value.maxMeshWorkGroupCount, 3);
    encoder->EncodeUInt32Value(value.maxMeshWorkGroupInvocations);
    encoder->EncodeUInt32Array(value.maxMeshWorkGroupSize, 3);
    encoder->EncodeUInt32Value(value.maxMeshSharedMemorySize);
    encoder->EncodeUInt32Value(value.maxMeshPayloadAndSharedMemorySize);
    encoder->EncodeUInt32Value(value.maxMeshOutputMemorySize);
    encoder->EncodeUInt32Value(value.maxMeshPayloadAndOutputMemorySize);
    encoder->EncodeUInt32Value(value.maxMeshOutputComponents);
    encoder->EncodeUInt32Value(value.maxMeshOutputVertices);
    encoder->EncodeUInt32Value(value.maxMeshOutputPrimitives);
    encoder->EncodeUInt32Value(value.maxMeshOutputLayers);
    encoder->EncodeUInt32Value(value.maxMeshMultiviewViewCount);
    encoder->EncodeUInt32Value(value.meshOutputPerVertexGranularity);
    encoder->EncodeUInt32Value(value.meshOutputPerPrimitiveGranularity);
    encoder->EncodeUInt32Value(value.maxPreferredTaskWorkGroupInvocations);
    encoder->EncodeUInt32Value(value.maxPreferredMeshWorkGroupInvocations);
    encoder->EncodeUInt32Value(value.prefersLocalInvocationVertexOutput);
    encoder->EncodeUInt32Value(value.prefersLocalInvocationPrimitiveOutput);
    encoder->EncodeUInt32Value(value.prefersCompactVertexOutput);
    encoder->EncodeUInt32Value(value.prefersCompactPrimitiveOutput);
}

void EncodeStruct(ParameterEncoder* encoder, const VkDrawMeshTasksIndirectCommandEXT& value)
{
    encoder->EncodeUInt32Value(value.groupCountX);
    encoder->EncodeUInt32Value(value.groupCountY);
    encoder->EncodeUInt32Value(value.groupCountZ);
}

GFXRECON_END_NAMESPACE(encode)
GFXRECON_END_NAMESPACE(gfxrecon)
