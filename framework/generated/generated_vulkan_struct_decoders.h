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

#ifndef  GFXRECON_GENERATED_VULKAN_STRUCT_DECODERS_H
#define  GFXRECON_GENERATED_VULKAN_STRUCT_DECODERS_H

#include "decode/custom_vulkan_struct_decoders_forward.h"
#include "decode/handle_pointer_decoder.h"
#include "decode/pointer_decoder.h"
#include "decode/string_array_decoder.h"
#include "decode/string_decoder.h"
#include "decode/struct_pointer_decoder.h"
#include "decode/vulkan_decode_struct.h"
#include "decode/vulkan_pnext_node.h"
#include "format/format.h"
#include "format/platform_types.h"
#include "generated/generated_vulkan_schema_types.h"
#include "util/defines.h"
#include "util/logging.h"

#include "vulkan/vulkan.h"
#include "vk_video/vulkan_video_codec_h264std.h"
#include "vk_video/vulkan_video_codec_h264std_decode.h"
#include "vk_video/vulkan_video_codec_h264std_encode.h"
#include "vk_video/vulkan_video_codec_h265std.h"
#include "vk_video/vulkan_video_codec_h265std_decode.h"
#include "vk_video/vulkan_video_codec_h265std_encode.h"
#include "vk_video/vulkan_video_codecs_common.h"

#include <memory>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

struct Decoded_StdVideoH264SpsVuiFlags
{
    using struct_type = StdVideoH264SpsVuiFlags;
    using api_element = schema::vulkan::api_elements::StdVideoH264SpsVuiFlags;

    StdVideoH264SpsVuiFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoH264HrdParameters
{
    using struct_type = StdVideoH264HrdParameters;
    using api_element = schema::vulkan::api_elements::StdVideoH264HrdParameters;

    StdVideoH264HrdParameters* decoded_value{ nullptr };

    PointerDecoder<uint32_t> bit_rate_value_minus1;
    PointerDecoder<uint32_t> cpb_size_value_minus1;
    PointerDecoder<uint8_t> cbr_flag;
};

struct Decoded_StdVideoH264SequenceParameterSetVui
{
    using struct_type = StdVideoH264SequenceParameterSetVui;
    using api_element = schema::vulkan::api_elements::StdVideoH264SequenceParameterSetVui;

    StdVideoH264SequenceParameterSetVui* decoded_value{ nullptr };

    Decoded_StdVideoH264SpsVuiFlags* flags{ nullptr };
    StructPointerDecoder<Decoded_StdVideoH264HrdParameters>* pHrdParameters{ nullptr };
};

struct Decoded_StdVideoH264SpsFlags
{
    using struct_type = StdVideoH264SpsFlags;
    using api_element = schema::vulkan::api_elements::StdVideoH264SpsFlags;

    StdVideoH264SpsFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoH264ScalingLists
{
    using struct_type = StdVideoH264ScalingLists;
    using api_element = schema::vulkan::api_elements::StdVideoH264ScalingLists;

    StdVideoH264ScalingLists* decoded_value{ nullptr };

    PointerDecoder<uint8_t> ScalingList4x4;
    PointerDecoder<uint8_t> ScalingList8x8;
};

struct Decoded_StdVideoH264SequenceParameterSet
{
    using struct_type = StdVideoH264SequenceParameterSet;
    using api_element = schema::vulkan::api_elements::StdVideoH264SequenceParameterSet;

    StdVideoH264SequenceParameterSet* decoded_value{ nullptr };

    Decoded_StdVideoH264SpsFlags* flags{ nullptr };
    PointerDecoder<int32_t> pOffsetForRefFrame;
    StructPointerDecoder<Decoded_StdVideoH264ScalingLists>* pScalingLists{ nullptr };
    StructPointerDecoder<Decoded_StdVideoH264SequenceParameterSetVui>* pSequenceParameterSetVui{ nullptr };
};

struct Decoded_StdVideoH264PpsFlags
{
    using struct_type = StdVideoH264PpsFlags;
    using api_element = schema::vulkan::api_elements::StdVideoH264PpsFlags;

    StdVideoH264PpsFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoH264PictureParameterSet
{
    using struct_type = StdVideoH264PictureParameterSet;
    using api_element = schema::vulkan::api_elements::StdVideoH264PictureParameterSet;

    StdVideoH264PictureParameterSet* decoded_value{ nullptr };

    Decoded_StdVideoH264PpsFlags* flags{ nullptr };
    StructPointerDecoder<Decoded_StdVideoH264ScalingLists>* pScalingLists{ nullptr };
};

struct Decoded_StdVideoDecodeH264PictureInfoFlags
{
    using struct_type = StdVideoDecodeH264PictureInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeH264PictureInfoFlags;

    StdVideoDecodeH264PictureInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoDecodeH264PictureInfo
{
    using struct_type = StdVideoDecodeH264PictureInfo;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeH264PictureInfo;

    StdVideoDecodeH264PictureInfo* decoded_value{ nullptr };

    Decoded_StdVideoDecodeH264PictureInfoFlags* flags{ nullptr };
    PointerDecoder<int32_t> PicOrderCnt;
};

struct Decoded_StdVideoDecodeH264ReferenceInfoFlags
{
    using struct_type = StdVideoDecodeH264ReferenceInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeH264ReferenceInfoFlags;

    StdVideoDecodeH264ReferenceInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoDecodeH264ReferenceInfo
{
    using struct_type = StdVideoDecodeH264ReferenceInfo;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeH264ReferenceInfo;

    StdVideoDecodeH264ReferenceInfo* decoded_value{ nullptr };

    Decoded_StdVideoDecodeH264ReferenceInfoFlags* flags{ nullptr };
    PointerDecoder<int32_t> PicOrderCnt;
};

struct Decoded_StdVideoEncodeH264WeightTableFlags
{
    using struct_type = StdVideoEncodeH264WeightTableFlags;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264WeightTableFlags;

    StdVideoEncodeH264WeightTableFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeH264WeightTable
{
    using struct_type = StdVideoEncodeH264WeightTable;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264WeightTable;

    StdVideoEncodeH264WeightTable* decoded_value{ nullptr };

    Decoded_StdVideoEncodeH264WeightTableFlags* flags{ nullptr };
    PointerDecoder<int8_t> luma_weight_l0;
    PointerDecoder<int8_t> luma_offset_l0;
    PointerDecoder<int8_t> chroma_weight_l0;
    PointerDecoder<int8_t> chroma_offset_l0;
    PointerDecoder<int8_t> luma_weight_l1;
    PointerDecoder<int8_t> luma_offset_l1;
    PointerDecoder<int8_t> chroma_weight_l1;
    PointerDecoder<int8_t> chroma_offset_l1;
};

struct Decoded_StdVideoEncodeH264SliceHeaderFlags
{
    using struct_type = StdVideoEncodeH264SliceHeaderFlags;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264SliceHeaderFlags;

    StdVideoEncodeH264SliceHeaderFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeH264PictureInfoFlags
{
    using struct_type = StdVideoEncodeH264PictureInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264PictureInfoFlags;

    StdVideoEncodeH264PictureInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeH264ReferenceInfoFlags
{
    using struct_type = StdVideoEncodeH264ReferenceInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264ReferenceInfoFlags;

    StdVideoEncodeH264ReferenceInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeH264ReferenceListsInfoFlags
{
    using struct_type = StdVideoEncodeH264ReferenceListsInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264ReferenceListsInfoFlags;

    StdVideoEncodeH264ReferenceListsInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeH264RefListModEntry
{
    using struct_type = StdVideoEncodeH264RefListModEntry;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264RefListModEntry;

    StdVideoEncodeH264RefListModEntry* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeH264RefPicMarkingEntry
{
    using struct_type = StdVideoEncodeH264RefPicMarkingEntry;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264RefPicMarkingEntry;

    StdVideoEncodeH264RefPicMarkingEntry* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeH264ReferenceListsInfo
{
    using struct_type = StdVideoEncodeH264ReferenceListsInfo;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264ReferenceListsInfo;

    StdVideoEncodeH264ReferenceListsInfo* decoded_value{ nullptr };

    Decoded_StdVideoEncodeH264ReferenceListsInfoFlags* flags{ nullptr };
    PointerDecoder<uint8_t> RefPicList0;
    PointerDecoder<uint8_t> RefPicList1;
    PointerDecoder<uint8_t> reserved1;
    StructPointerDecoder<Decoded_StdVideoEncodeH264RefListModEntry>* pRefList0ModOperations{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeH264RefListModEntry>* pRefList1ModOperations{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeH264RefPicMarkingEntry>* pRefPicMarkingOperations{ nullptr };
};

struct Decoded_StdVideoEncodeH264PictureInfo
{
    using struct_type = StdVideoEncodeH264PictureInfo;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264PictureInfo;

    StdVideoEncodeH264PictureInfo* decoded_value{ nullptr };

    Decoded_StdVideoEncodeH264PictureInfoFlags* flags{ nullptr };
    PointerDecoder<uint8_t> reserved1;
    StructPointerDecoder<Decoded_StdVideoEncodeH264ReferenceListsInfo>* pRefLists{ nullptr };
};

struct Decoded_StdVideoEncodeH264ReferenceInfo
{
    using struct_type = StdVideoEncodeH264ReferenceInfo;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264ReferenceInfo;

    StdVideoEncodeH264ReferenceInfo* decoded_value{ nullptr };

    Decoded_StdVideoEncodeH264ReferenceInfoFlags* flags{ nullptr };
};

struct Decoded_StdVideoEncodeH264SliceHeader
{
    using struct_type = StdVideoEncodeH264SliceHeader;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeH264SliceHeader;

    StdVideoEncodeH264SliceHeader* decoded_value{ nullptr };

    Decoded_StdVideoEncodeH264SliceHeaderFlags* flags{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeH264WeightTable>* pWeightTable{ nullptr };
};

struct Decoded_StdVideoVP9ColorConfigFlags
{
    using struct_type = StdVideoVP9ColorConfigFlags;
    using api_element = schema::vulkan::api_elements::StdVideoVP9ColorConfigFlags;

    StdVideoVP9ColorConfigFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoVP9ColorConfig
{
    using struct_type = StdVideoVP9ColorConfig;
    using api_element = schema::vulkan::api_elements::StdVideoVP9ColorConfig;

    StdVideoVP9ColorConfig* decoded_value{ nullptr };

    Decoded_StdVideoVP9ColorConfigFlags* flags{ nullptr };
};

struct Decoded_StdVideoVP9LoopFilterFlags
{
    using struct_type = StdVideoVP9LoopFilterFlags;
    using api_element = schema::vulkan::api_elements::StdVideoVP9LoopFilterFlags;

    StdVideoVP9LoopFilterFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoVP9LoopFilter
{
    using struct_type = StdVideoVP9LoopFilter;
    using api_element = schema::vulkan::api_elements::StdVideoVP9LoopFilter;

    StdVideoVP9LoopFilter* decoded_value{ nullptr };

    Decoded_StdVideoVP9LoopFilterFlags* flags{ nullptr };
    PointerDecoder<int8_t> loop_filter_ref_deltas;
    PointerDecoder<int8_t> loop_filter_mode_deltas;
};

struct Decoded_StdVideoVP9SegmentationFlags
{
    using struct_type = StdVideoVP9SegmentationFlags;
    using api_element = schema::vulkan::api_elements::StdVideoVP9SegmentationFlags;

    StdVideoVP9SegmentationFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoVP9Segmentation
{
    using struct_type = StdVideoVP9Segmentation;
    using api_element = schema::vulkan::api_elements::StdVideoVP9Segmentation;

    StdVideoVP9Segmentation* decoded_value{ nullptr };

    Decoded_StdVideoVP9SegmentationFlags* flags{ nullptr };
    PointerDecoder<uint8_t> segmentation_tree_probs;
    PointerDecoder<uint8_t> segmentation_pred_prob;
    PointerDecoder<uint8_t> FeatureEnabled;
    PointerDecoder<int16_t> FeatureData;
};

struct Decoded_StdVideoDecodeVP9PictureInfoFlags
{
    using struct_type = StdVideoDecodeVP9PictureInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeVP9PictureInfoFlags;

    StdVideoDecodeVP9PictureInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoDecodeVP9PictureInfo
{
    using struct_type = StdVideoDecodeVP9PictureInfo;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeVP9PictureInfo;

    StdVideoDecodeVP9PictureInfo* decoded_value{ nullptr };

    Decoded_StdVideoDecodeVP9PictureInfoFlags* flags{ nullptr };
    PointerDecoder<uint16_t> reserved1;
    StructPointerDecoder<Decoded_StdVideoVP9ColorConfig>* pColorConfig{ nullptr };
    StructPointerDecoder<Decoded_StdVideoVP9LoopFilter>* pLoopFilter{ nullptr };
    StructPointerDecoder<Decoded_StdVideoVP9Segmentation>* pSegmentation{ nullptr };
};

struct Decoded_StdVideoAV1ColorConfigFlags
{
    using struct_type = StdVideoAV1ColorConfigFlags;
    using api_element = schema::vulkan::api_elements::StdVideoAV1ColorConfigFlags;

    StdVideoAV1ColorConfigFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoAV1ColorConfig
{
    using struct_type = StdVideoAV1ColorConfig;
    using api_element = schema::vulkan::api_elements::StdVideoAV1ColorConfig;

    StdVideoAV1ColorConfig* decoded_value{ nullptr };

    Decoded_StdVideoAV1ColorConfigFlags* flags{ nullptr };
};

struct Decoded_StdVideoAV1TimingInfoFlags
{
    using struct_type = StdVideoAV1TimingInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoAV1TimingInfoFlags;

    StdVideoAV1TimingInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoAV1TimingInfo
{
    using struct_type = StdVideoAV1TimingInfo;
    using api_element = schema::vulkan::api_elements::StdVideoAV1TimingInfo;

    StdVideoAV1TimingInfo* decoded_value{ nullptr };

    Decoded_StdVideoAV1TimingInfoFlags* flags{ nullptr };
};

struct Decoded_StdVideoAV1SequenceHeaderFlags
{
    using struct_type = StdVideoAV1SequenceHeaderFlags;
    using api_element = schema::vulkan::api_elements::StdVideoAV1SequenceHeaderFlags;

    StdVideoAV1SequenceHeaderFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoAV1SequenceHeader
{
    using struct_type = StdVideoAV1SequenceHeader;
    using api_element = schema::vulkan::api_elements::StdVideoAV1SequenceHeader;

    StdVideoAV1SequenceHeader* decoded_value{ nullptr };

    Decoded_StdVideoAV1SequenceHeaderFlags* flags{ nullptr };
    PointerDecoder<uint8_t> reserved1;
    StructPointerDecoder<Decoded_StdVideoAV1ColorConfig>* pColorConfig{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1TimingInfo>* pTimingInfo{ nullptr };
};

struct Decoded_StdVideoAV1LoopFilterFlags
{
    using struct_type = StdVideoAV1LoopFilterFlags;
    using api_element = schema::vulkan::api_elements::StdVideoAV1LoopFilterFlags;

    StdVideoAV1LoopFilterFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoAV1LoopFilter
{
    using struct_type = StdVideoAV1LoopFilter;
    using api_element = schema::vulkan::api_elements::StdVideoAV1LoopFilter;

    StdVideoAV1LoopFilter* decoded_value{ nullptr };

    Decoded_StdVideoAV1LoopFilterFlags* flags{ nullptr };
    PointerDecoder<uint8_t> loop_filter_level;
    PointerDecoder<int8_t> loop_filter_ref_deltas;
    PointerDecoder<int8_t> loop_filter_mode_deltas;
};

struct Decoded_StdVideoAV1QuantizationFlags
{
    using struct_type = StdVideoAV1QuantizationFlags;
    using api_element = schema::vulkan::api_elements::StdVideoAV1QuantizationFlags;

    StdVideoAV1QuantizationFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoAV1Quantization
{
    using struct_type = StdVideoAV1Quantization;
    using api_element = schema::vulkan::api_elements::StdVideoAV1Quantization;

    StdVideoAV1Quantization* decoded_value{ nullptr };

    Decoded_StdVideoAV1QuantizationFlags* flags{ nullptr };
};

struct Decoded_StdVideoAV1Segmentation
{
    using struct_type = StdVideoAV1Segmentation;
    using api_element = schema::vulkan::api_elements::StdVideoAV1Segmentation;

    StdVideoAV1Segmentation* decoded_value{ nullptr };

    PointerDecoder<uint8_t> FeatureEnabled;
    PointerDecoder<int16_t> FeatureData;
};

struct Decoded_StdVideoAV1TileInfoFlags
{
    using struct_type = StdVideoAV1TileInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoAV1TileInfoFlags;

    StdVideoAV1TileInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoAV1TileInfo
{
    using struct_type = StdVideoAV1TileInfo;
    using api_element = schema::vulkan::api_elements::StdVideoAV1TileInfo;

    StdVideoAV1TileInfo* decoded_value{ nullptr };

    Decoded_StdVideoAV1TileInfoFlags* flags{ nullptr };
    PointerDecoder<uint8_t> reserved1;
    PointerDecoder<uint16_t> pMiColStarts;
    PointerDecoder<uint16_t> pMiRowStarts;
    PointerDecoder<uint16_t> pWidthInSbsMinus1;
    PointerDecoder<uint16_t> pHeightInSbsMinus1;
};

struct Decoded_StdVideoAV1CDEF
{
    using struct_type = StdVideoAV1CDEF;
    using api_element = schema::vulkan::api_elements::StdVideoAV1CDEF;

    StdVideoAV1CDEF* decoded_value{ nullptr };

    PointerDecoder<uint8_t> cdef_y_pri_strength;
    PointerDecoder<uint8_t> cdef_y_sec_strength;
    PointerDecoder<uint8_t> cdef_uv_pri_strength;
    PointerDecoder<uint8_t> cdef_uv_sec_strength;
};

struct Decoded_StdVideoAV1LoopRestoration
{
    using struct_type = StdVideoAV1LoopRestoration;
    using api_element = schema::vulkan::api_elements::StdVideoAV1LoopRestoration;

    StdVideoAV1LoopRestoration* decoded_value{ nullptr };

    PointerDecoder<StdVideoAV1FrameRestorationType> FrameRestorationType;
    PointerDecoder<uint16_t> LoopRestorationSize;
};

struct Decoded_StdVideoAV1GlobalMotion
{
    using struct_type = StdVideoAV1GlobalMotion;
    using api_element = schema::vulkan::api_elements::StdVideoAV1GlobalMotion;

    StdVideoAV1GlobalMotion* decoded_value{ nullptr };

    PointerDecoder<uint8_t> GmType;
    PointerDecoder<int32_t> gm_params;
};

struct Decoded_StdVideoAV1FilmGrainFlags
{
    using struct_type = StdVideoAV1FilmGrainFlags;
    using api_element = schema::vulkan::api_elements::StdVideoAV1FilmGrainFlags;

    StdVideoAV1FilmGrainFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoAV1FilmGrain
{
    using struct_type = StdVideoAV1FilmGrain;
    using api_element = schema::vulkan::api_elements::StdVideoAV1FilmGrain;

    StdVideoAV1FilmGrain* decoded_value{ nullptr };

    Decoded_StdVideoAV1FilmGrainFlags* flags{ nullptr };
    PointerDecoder<uint8_t> point_y_value;
    PointerDecoder<uint8_t> point_y_scaling;
    PointerDecoder<uint8_t> point_cb_value;
    PointerDecoder<uint8_t> point_cb_scaling;
    PointerDecoder<uint8_t> point_cr_value;
    PointerDecoder<uint8_t> point_cr_scaling;
    PointerDecoder<int8_t> ar_coeffs_y_plus_128;
    PointerDecoder<int8_t> ar_coeffs_cb_plus_128;
    PointerDecoder<int8_t> ar_coeffs_cr_plus_128;
};

struct Decoded_StdVideoDecodeAV1PictureInfoFlags
{
    using struct_type = StdVideoDecodeAV1PictureInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeAV1PictureInfoFlags;

    StdVideoDecodeAV1PictureInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoDecodeAV1PictureInfo
{
    using struct_type = StdVideoDecodeAV1PictureInfo;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeAV1PictureInfo;

    StdVideoDecodeAV1PictureInfo* decoded_value{ nullptr };

    Decoded_StdVideoDecodeAV1PictureInfoFlags* flags{ nullptr };
    PointerDecoder<uint8_t> SkipModeFrame;
    PointerDecoder<uint8_t> reserved2;
    PointerDecoder<uint8_t> OrderHints;
    PointerDecoder<uint32_t> expectedFrameId;
    StructPointerDecoder<Decoded_StdVideoAV1TileInfo>* pTileInfo{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1Quantization>* pQuantization{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1Segmentation>* pSegmentation{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1LoopFilter>* pLoopFilter{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1CDEF>* pCDEF{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1LoopRestoration>* pLoopRestoration{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1GlobalMotion>* pGlobalMotion{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1FilmGrain>* pFilmGrain{ nullptr };
};

struct Decoded_StdVideoDecodeAV1ReferenceInfoFlags
{
    using struct_type = StdVideoDecodeAV1ReferenceInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeAV1ReferenceInfoFlags;

    StdVideoDecodeAV1ReferenceInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoDecodeAV1ReferenceInfo
{
    using struct_type = StdVideoDecodeAV1ReferenceInfo;
    using api_element = schema::vulkan::api_elements::StdVideoDecodeAV1ReferenceInfo;

    StdVideoDecodeAV1ReferenceInfo* decoded_value{ nullptr };

    Decoded_StdVideoDecodeAV1ReferenceInfoFlags* flags{ nullptr };
    PointerDecoder<uint8_t> SavedOrderHints;
};

struct Decoded_StdVideoEncodeAV1ExtensionHeader
{
    using struct_type = StdVideoEncodeAV1ExtensionHeader;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeAV1ExtensionHeader;

    StdVideoEncodeAV1ExtensionHeader* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeAV1DecoderModelInfo
{
    using struct_type = StdVideoEncodeAV1DecoderModelInfo;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeAV1DecoderModelInfo;

    StdVideoEncodeAV1DecoderModelInfo* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeAV1OperatingPointInfoFlags
{
    using struct_type = StdVideoEncodeAV1OperatingPointInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeAV1OperatingPointInfoFlags;

    StdVideoEncodeAV1OperatingPointInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeAV1OperatingPointInfo
{
    using struct_type = StdVideoEncodeAV1OperatingPointInfo;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeAV1OperatingPointInfo;

    StdVideoEncodeAV1OperatingPointInfo* decoded_value{ nullptr };

    Decoded_StdVideoEncodeAV1OperatingPointInfoFlags* flags{ nullptr };
};

struct Decoded_StdVideoEncodeAV1PictureInfoFlags
{
    using struct_type = StdVideoEncodeAV1PictureInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeAV1PictureInfoFlags;

    StdVideoEncodeAV1PictureInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeAV1PictureInfo
{
    using struct_type = StdVideoEncodeAV1PictureInfo;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeAV1PictureInfo;

    StdVideoEncodeAV1PictureInfo* decoded_value{ nullptr };

    Decoded_StdVideoEncodeAV1PictureInfoFlags* flags{ nullptr };
    PointerDecoder<uint8_t> ref_order_hint;
    PointerDecoder<int8_t> ref_frame_idx;
    PointerDecoder<uint8_t> reserved1;
    PointerDecoder<uint32_t> delta_frame_id_minus_1;
    StructPointerDecoder<Decoded_StdVideoAV1TileInfo>* pTileInfo{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1Quantization>* pQuantization{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1Segmentation>* pSegmentation{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1LoopFilter>* pLoopFilter{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1CDEF>* pCDEF{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1LoopRestoration>* pLoopRestoration{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1GlobalMotion>* pGlobalMotion{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeAV1ExtensionHeader>* pExtensionHeader{ nullptr };
    PointerDecoder<uint32_t> pBufferRemovalTimes;
};

struct Decoded_StdVideoEncodeAV1ReferenceInfoFlags
{
    using struct_type = StdVideoEncodeAV1ReferenceInfoFlags;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeAV1ReferenceInfoFlags;

    StdVideoEncodeAV1ReferenceInfoFlags* decoded_value{ nullptr };
};

struct Decoded_StdVideoEncodeAV1ReferenceInfo
{
    using struct_type = StdVideoEncodeAV1ReferenceInfo;
    using api_element = schema::vulkan::api_elements::StdVideoEncodeAV1ReferenceInfo;

    StdVideoEncodeAV1ReferenceInfo* decoded_value{ nullptr };

    Decoded_StdVideoEncodeAV1ReferenceInfoFlags* flags{ nullptr };
    PointerDecoder<uint8_t> reserved1;
    StructPointerDecoder<Decoded_StdVideoEncodeAV1ExtensionHeader>* pExtensionHeader{ nullptr };
};

struct Decoded_VkExtent2D
{
    using struct_type = VkExtent2D;
    using api_element = schema::vulkan::api_elements::VkExtent2D;

    VkExtent2D* decoded_value{ nullptr };
};

struct Decoded_VkExtent3D
{
    using struct_type = VkExtent3D;
    using api_element = schema::vulkan::api_elements::VkExtent3D;

    VkExtent3D* decoded_value{ nullptr };
};

struct Decoded_VkOffset2D
{
    using struct_type = VkOffset2D;
    using api_element = schema::vulkan::api_elements::VkOffset2D;

    VkOffset2D* decoded_value{ nullptr };
};

struct Decoded_VkOffset3D
{
    using struct_type = VkOffset3D;
    using api_element = schema::vulkan::api_elements::VkOffset3D;

    VkOffset3D* decoded_value{ nullptr };
};

struct Decoded_VkRect2D
{
    using struct_type = VkRect2D;
    using api_element = schema::vulkan::api_elements::VkRect2D;

    VkRect2D* decoded_value{ nullptr };

    Decoded_VkOffset2D* offset{ nullptr };
    Decoded_VkExtent2D* extent{ nullptr };
};

struct Decoded_VkAllocationCallbacks
{
    using struct_type = VkAllocationCallbacks;
    using api_element = schema::vulkan::api_elements::VkAllocationCallbacks;

    VkAllocationCallbacks* decoded_value{ nullptr };

    uint64_t pUserData{ 0 };
    uint64_t pfnAllocation{ 0 };
    uint64_t pfnReallocation{ 0 };
    uint64_t pfnFree{ 0 };
    uint64_t pfnInternalAllocation{ 0 };
    uint64_t pfnInternalFree{ 0 };
};

struct Decoded_VkApplicationInfo
{
    using struct_type = VkApplicationInfo;
    using api_element = schema::vulkan::api_elements::VkApplicationInfo;

    VkApplicationInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder pApplicationName;
    StringDecoder pEngineName;
};

struct Decoded_VkFormatProperties
{
    using struct_type = VkFormatProperties;
    using api_element = schema::vulkan::api_elements::VkFormatProperties;

    VkFormatProperties* decoded_value{ nullptr };
};

struct Decoded_VkImageFormatProperties
{
    using struct_type = VkImageFormatProperties;
    using api_element = schema::vulkan::api_elements::VkImageFormatProperties;

    VkImageFormatProperties* decoded_value{ nullptr };

    Decoded_VkExtent3D* maxExtent{ nullptr };
};

struct Decoded_VkInstanceCreateInfo
{
    using struct_type = VkInstanceCreateInfo;
    using api_element = schema::vulkan::api_elements::VkInstanceCreateInfo;

    VkInstanceCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkApplicationInfo>* pApplicationInfo{ nullptr };
    StringArrayDecoder ppEnabledLayerNames;
    StringArrayDecoder ppEnabledExtensionNames;
};

struct Decoded_VkMemoryHeap
{
    using struct_type = VkMemoryHeap;
    using api_element = schema::vulkan::api_elements::VkMemoryHeap;

    VkMemoryHeap* decoded_value{ nullptr };
};

struct Decoded_VkMemoryType
{
    using struct_type = VkMemoryType;
    using api_element = schema::vulkan::api_elements::VkMemoryType;

    VkMemoryType* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceFeatures
{
    using struct_type = VkPhysicalDeviceFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFeatures;

    VkPhysicalDeviceFeatures* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceLimits
{
    using struct_type = VkPhysicalDeviceLimits;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLimits;

    VkPhysicalDeviceLimits* decoded_value{ nullptr };

    PointerDecoder<uint32_t> maxComputeWorkGroupCount;
    PointerDecoder<uint32_t> maxComputeWorkGroupSize;
    PointerDecoder<uint32_t> maxViewportDimensions;
    PointerDecoder<float> viewportBoundsRange;
    PointerDecoder<float> pointSizeRange;
    PointerDecoder<float> lineWidthRange;
};

struct Decoded_VkPhysicalDeviceMemoryProperties
{
    using struct_type = VkPhysicalDeviceMemoryProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMemoryProperties;

    VkPhysicalDeviceMemoryProperties* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkMemoryType>* memoryTypes{ nullptr };
    StructPointerDecoder<Decoded_VkMemoryHeap>* memoryHeaps{ nullptr };
};

struct Decoded_VkPhysicalDeviceSparseProperties
{
    using struct_type = VkPhysicalDeviceSparseProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSparseProperties;

    VkPhysicalDeviceSparseProperties* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceProperties
{
    using struct_type = VkPhysicalDeviceProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceProperties;

    VkPhysicalDeviceProperties* decoded_value{ nullptr };

    StringDecoder deviceName;
    PointerDecoder<uint8_t> pipelineCacheUUID;
    Decoded_VkPhysicalDeviceLimits* limits{ nullptr };
    Decoded_VkPhysicalDeviceSparseProperties* sparseProperties{ nullptr };
};

struct Decoded_VkQueueFamilyProperties
{
    using struct_type = VkQueueFamilyProperties;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyProperties;

    VkQueueFamilyProperties* decoded_value{ nullptr };

    Decoded_VkExtent3D* minImageTransferGranularity{ nullptr };
};

struct Decoded_VkDeviceQueueCreateInfo
{
    using struct_type = VkDeviceQueueCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceQueueCreateInfo;

    VkDeviceQueueCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<float> pQueuePriorities;
};

struct Decoded_VkDeviceCreateInfo
{
    using struct_type = VkDeviceCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceCreateInfo;

    VkDeviceCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDeviceQueueCreateInfo>* pQueueCreateInfos{ nullptr };
    StringArrayDecoder ppEnabledLayerNames;
    StringArrayDecoder ppEnabledExtensionNames;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures>* pEnabledFeatures{ nullptr };
};

struct Decoded_VkExtensionProperties
{
    using struct_type = VkExtensionProperties;
    using api_element = schema::vulkan::api_elements::VkExtensionProperties;

    VkExtensionProperties* decoded_value{ nullptr };

    StringDecoder extensionName;
};

struct Decoded_VkLayerProperties
{
    using struct_type = VkLayerProperties;
    using api_element = schema::vulkan::api_elements::VkLayerProperties;

    VkLayerProperties* decoded_value{ nullptr };

    StringDecoder layerName;
    StringDecoder description;
};

struct Decoded_VkSubmitInfo
{
    using struct_type = VkSubmitInfo;
    using api_element = schema::vulkan::api_elements::VkSubmitInfo;

    VkSubmitInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkSemaphore> pWaitSemaphores;
    PointerDecoder<VkPipelineStageFlags> pWaitDstStageMask;
    HandlePointerDecoder<VkCommandBuffer> pCommandBuffers;
    HandlePointerDecoder<VkSemaphore> pSignalSemaphores;
};

struct Decoded_VkMappedMemoryRange
{
    using struct_type = VkMappedMemoryRange;
    using api_element = schema::vulkan::api_elements::VkMappedMemoryRange;

    VkMappedMemoryRange* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkMemoryAllocateInfo
{
    using struct_type = VkMemoryAllocateInfo;
    using api_element = schema::vulkan::api_elements::VkMemoryAllocateInfo;

    VkMemoryAllocateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryRequirements
{
    using struct_type = VkMemoryRequirements;
    using api_element = schema::vulkan::api_elements::VkMemoryRequirements;

    VkMemoryRequirements* decoded_value{ nullptr };
};

struct Decoded_VkImageSubresource
{
    using struct_type = VkImageSubresource;
    using api_element = schema::vulkan::api_elements::VkImageSubresource;

    VkImageSubresource* decoded_value{ nullptr };
};

struct Decoded_VkSparseImageFormatProperties
{
    using struct_type = VkSparseImageFormatProperties;
    using api_element = schema::vulkan::api_elements::VkSparseImageFormatProperties;

    VkSparseImageFormatProperties* decoded_value{ nullptr };

    Decoded_VkExtent3D* imageGranularity{ nullptr };
};

struct Decoded_VkSparseImageMemoryBind
{
    using struct_type = VkSparseImageMemoryBind;
    using api_element = schema::vulkan::api_elements::VkSparseImageMemoryBind;

    VkSparseImageMemoryBind* decoded_value{ nullptr };

    Decoded_VkImageSubresource* subresource{ nullptr };
    Decoded_VkOffset3D* offset{ nullptr };
    Decoded_VkExtent3D* extent{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkSparseImageMemoryBindInfo
{
    using struct_type = VkSparseImageMemoryBindInfo;
    using api_element = schema::vulkan::api_elements::VkSparseImageMemoryBindInfo;

    VkSparseImageMemoryBindInfo* decoded_value{ nullptr };

    format::HandleId image{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkSparseImageMemoryBind>* pBinds{ nullptr };
};

struct Decoded_VkSparseImageMemoryRequirements
{
    using struct_type = VkSparseImageMemoryRequirements;
    using api_element = schema::vulkan::api_elements::VkSparseImageMemoryRequirements;

    VkSparseImageMemoryRequirements* decoded_value{ nullptr };

    Decoded_VkSparseImageFormatProperties* formatProperties{ nullptr };
};

struct Decoded_VkSparseMemoryBind
{
    using struct_type = VkSparseMemoryBind;
    using api_element = schema::vulkan::api_elements::VkSparseMemoryBind;

    VkSparseMemoryBind* decoded_value{ nullptr };

    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkSparseBufferMemoryBindInfo
{
    using struct_type = VkSparseBufferMemoryBindInfo;
    using api_element = schema::vulkan::api_elements::VkSparseBufferMemoryBindInfo;

    VkSparseBufferMemoryBindInfo* decoded_value{ nullptr };

    format::HandleId buffer{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkSparseMemoryBind>* pBinds{ nullptr };
};

struct Decoded_VkSparseImageOpaqueMemoryBindInfo
{
    using struct_type = VkSparseImageOpaqueMemoryBindInfo;
    using api_element = schema::vulkan::api_elements::VkSparseImageOpaqueMemoryBindInfo;

    VkSparseImageOpaqueMemoryBindInfo* decoded_value{ nullptr };

    format::HandleId image{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkSparseMemoryBind>* pBinds{ nullptr };
};

struct Decoded_VkBindSparseInfo
{
    using struct_type = VkBindSparseInfo;
    using api_element = schema::vulkan::api_elements::VkBindSparseInfo;

    VkBindSparseInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkSemaphore> pWaitSemaphores;
    StructPointerDecoder<Decoded_VkSparseBufferMemoryBindInfo>* pBufferBinds{ nullptr };
    StructPointerDecoder<Decoded_VkSparseImageOpaqueMemoryBindInfo>* pImageOpaqueBinds{ nullptr };
    StructPointerDecoder<Decoded_VkSparseImageMemoryBindInfo>* pImageBinds{ nullptr };
    HandlePointerDecoder<VkSemaphore> pSignalSemaphores;
};

struct Decoded_VkFenceCreateInfo
{
    using struct_type = VkFenceCreateInfo;
    using api_element = schema::vulkan::api_elements::VkFenceCreateInfo;

    VkFenceCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSemaphoreCreateInfo
{
    using struct_type = VkSemaphoreCreateInfo;
    using api_element = schema::vulkan::api_elements::VkSemaphoreCreateInfo;

    VkSemaphoreCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueryPoolCreateInfo
{
    using struct_type = VkQueryPoolCreateInfo;
    using api_element = schema::vulkan::api_elements::VkQueryPoolCreateInfo;

    VkQueryPoolCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBufferCreateInfo
{
    using struct_type = VkBufferCreateInfo;
    using api_element = schema::vulkan::api_elements::VkBufferCreateInfo;

    VkBufferCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pQueueFamilyIndices;
};

struct Decoded_VkImageCreateInfo
{
    using struct_type = VkImageCreateInfo;
    using api_element = schema::vulkan::api_elements::VkImageCreateInfo;

    VkImageCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent3D* extent{ nullptr };
    PointerDecoder<uint32_t> pQueueFamilyIndices;
};

struct Decoded_VkSubresourceLayout
{
    using struct_type = VkSubresourceLayout;
    using api_element = schema::vulkan::api_elements::VkSubresourceLayout;

    VkSubresourceLayout* decoded_value{ nullptr };
};

struct Decoded_VkComponentMapping
{
    using struct_type = VkComponentMapping;
    using api_element = schema::vulkan::api_elements::VkComponentMapping;

    VkComponentMapping* decoded_value{ nullptr };
};

struct Decoded_VkImageSubresourceRange
{
    using struct_type = VkImageSubresourceRange;
    using api_element = schema::vulkan::api_elements::VkImageSubresourceRange;

    VkImageSubresourceRange* decoded_value{ nullptr };
};

struct Decoded_VkImageViewCreateInfo
{
    using struct_type = VkImageViewCreateInfo;
    using api_element = schema::vulkan::api_elements::VkImageViewCreateInfo;

    VkImageViewCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
    Decoded_VkComponentMapping* components{ nullptr };
    Decoded_VkImageSubresourceRange* subresourceRange{ nullptr };
};

struct Decoded_VkCommandPoolCreateInfo
{
    using struct_type = VkCommandPoolCreateInfo;
    using api_element = schema::vulkan::api_elements::VkCommandPoolCreateInfo;

    VkCommandPoolCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCommandBufferAllocateInfo
{
    using struct_type = VkCommandBufferAllocateInfo;
    using api_element = schema::vulkan::api_elements::VkCommandBufferAllocateInfo;

    VkCommandBufferAllocateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId commandPool{ format::kNullHandleId };
};

struct Decoded_VkCommandBufferInheritanceInfo
{
    using struct_type = VkCommandBufferInheritanceInfo;
    using api_element = schema::vulkan::api_elements::VkCommandBufferInheritanceInfo;

    VkCommandBufferInheritanceInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId renderPass{ format::kNullHandleId };
    format::HandleId framebuffer{ format::kNullHandleId };
};

struct Decoded_VkCommandBufferBeginInfo
{
    using struct_type = VkCommandBufferBeginInfo;
    using api_element = schema::vulkan::api_elements::VkCommandBufferBeginInfo;

    VkCommandBufferBeginInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkCommandBufferInheritanceInfo>* pInheritanceInfo{ nullptr };
};

struct Decoded_VkBufferCopy
{
    using struct_type = VkBufferCopy;
    using api_element = schema::vulkan::api_elements::VkBufferCopy;

    VkBufferCopy* decoded_value{ nullptr };
};

struct Decoded_VkImageSubresourceLayers
{
    using struct_type = VkImageSubresourceLayers;
    using api_element = schema::vulkan::api_elements::VkImageSubresourceLayers;

    VkImageSubresourceLayers* decoded_value{ nullptr };
};

struct Decoded_VkBufferImageCopy
{
    using struct_type = VkBufferImageCopy;
    using api_element = schema::vulkan::api_elements::VkBufferImageCopy;

    VkBufferImageCopy* decoded_value{ nullptr };

    Decoded_VkImageSubresourceLayers* imageSubresource{ nullptr };
    Decoded_VkOffset3D* imageOffset{ nullptr };
    Decoded_VkExtent3D* imageExtent{ nullptr };
};

struct Decoded_VkImageCopy
{
    using struct_type = VkImageCopy;
    using api_element = schema::vulkan::api_elements::VkImageCopy;

    VkImageCopy* decoded_value{ nullptr };

    Decoded_VkImageSubresourceLayers* srcSubresource{ nullptr };
    Decoded_VkOffset3D* srcOffset{ nullptr };
    Decoded_VkImageSubresourceLayers* dstSubresource{ nullptr };
    Decoded_VkOffset3D* dstOffset{ nullptr };
    Decoded_VkExtent3D* extent{ nullptr };
};

struct Decoded_VkBufferMemoryBarrier
{
    using struct_type = VkBufferMemoryBarrier;
    using api_element = schema::vulkan::api_elements::VkBufferMemoryBarrier;

    VkBufferMemoryBarrier* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkImageMemoryBarrier
{
    using struct_type = VkImageMemoryBarrier;
    using api_element = schema::vulkan::api_elements::VkImageMemoryBarrier;

    VkImageMemoryBarrier* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
    Decoded_VkImageSubresourceRange* subresourceRange{ nullptr };
};

struct Decoded_VkMemoryBarrier
{
    using struct_type = VkMemoryBarrier;
    using api_element = schema::vulkan::api_elements::VkMemoryBarrier;

    VkMemoryBarrier* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDispatchIndirectCommand
{
    using struct_type = VkDispatchIndirectCommand;
    using api_element = schema::vulkan::api_elements::VkDispatchIndirectCommand;

    VkDispatchIndirectCommand* decoded_value{ nullptr };
};

struct Decoded_VkPipelineCacheHeaderVersionOne
{
    using struct_type = VkPipelineCacheHeaderVersionOne;
    using api_element = schema::vulkan::api_elements::VkPipelineCacheHeaderVersionOne;

    VkPipelineCacheHeaderVersionOne* decoded_value{ nullptr };

    PointerDecoder<uint8_t> pipelineCacheUUID;
};

struct Decoded_VkEventCreateInfo
{
    using struct_type = VkEventCreateInfo;
    using api_element = schema::vulkan::api_elements::VkEventCreateInfo;

    VkEventCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBufferViewCreateInfo
{
    using struct_type = VkBufferViewCreateInfo;
    using api_element = schema::vulkan::api_elements::VkBufferViewCreateInfo;

    VkBufferViewCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkShaderModuleCreateInfo
{
    using struct_type = VkShaderModuleCreateInfo;
    using api_element = schema::vulkan::api_elements::VkShaderModuleCreateInfo;

    VkShaderModuleCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pCode;
};

struct Decoded_VkPipelineCacheCreateInfo
{
    using struct_type = VkPipelineCacheCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineCacheCreateInfo;

    VkPipelineCacheCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pInitialData;
};

struct Decoded_VkSpecializationMapEntry
{
    using struct_type = VkSpecializationMapEntry;
    using api_element = schema::vulkan::api_elements::VkSpecializationMapEntry;

    VkSpecializationMapEntry* decoded_value{ nullptr };
};

struct Decoded_VkSpecializationInfo
{
    using struct_type = VkSpecializationInfo;
    using api_element = schema::vulkan::api_elements::VkSpecializationInfo;

    VkSpecializationInfo* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkSpecializationMapEntry>* pMapEntries{ nullptr };
    PointerDecoder<uint8_t> pData;
};

struct Decoded_VkPipelineShaderStageCreateInfo
{
    using struct_type = VkPipelineShaderStageCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineShaderStageCreateInfo;

    VkPipelineShaderStageCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId module{ format::kNullHandleId };
    StringDecoder pName;
    StructPointerDecoder<Decoded_VkSpecializationInfo>* pSpecializationInfo{ nullptr };
};

struct Decoded_VkComputePipelineCreateInfo
{
    using struct_type = VkComputePipelineCreateInfo;
    using api_element = schema::vulkan::api_elements::VkComputePipelineCreateInfo;

    VkComputePipelineCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkPipelineShaderStageCreateInfo* stage{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    format::HandleId basePipelineHandle{ format::kNullHandleId };
};

struct Decoded_VkPushConstantRange
{
    using struct_type = VkPushConstantRange;
    using api_element = schema::vulkan::api_elements::VkPushConstantRange;

    VkPushConstantRange* decoded_value{ nullptr };
};

struct Decoded_VkPipelineLayoutCreateInfo
{
    using struct_type = VkPipelineLayoutCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineLayoutCreateInfo;

    VkPipelineLayoutCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkDescriptorSetLayout> pSetLayouts;
    StructPointerDecoder<Decoded_VkPushConstantRange>* pPushConstantRanges{ nullptr };
};

struct Decoded_VkSamplerCreateInfo
{
    using struct_type = VkSamplerCreateInfo;
    using api_element = schema::vulkan::api_elements::VkSamplerCreateInfo;

    VkSamplerCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCopyDescriptorSet
{
    using struct_type = VkCopyDescriptorSet;
    using api_element = schema::vulkan::api_elements::VkCopyDescriptorSet;

    VkCopyDescriptorSet* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcSet{ format::kNullHandleId };
    format::HandleId dstSet{ format::kNullHandleId };
};

struct Decoded_VkDescriptorBufferInfo
{
    using struct_type = VkDescriptorBufferInfo;
    using api_element = schema::vulkan::api_elements::VkDescriptorBufferInfo;

    VkDescriptorBufferInfo* decoded_value{ nullptr };

    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkDescriptorPoolSize
{
    using struct_type = VkDescriptorPoolSize;
    using api_element = schema::vulkan::api_elements::VkDescriptorPoolSize;

    VkDescriptorPoolSize* decoded_value{ nullptr };
};

struct Decoded_VkDescriptorPoolCreateInfo
{
    using struct_type = VkDescriptorPoolCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDescriptorPoolCreateInfo;

    VkDescriptorPoolCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDescriptorPoolSize>* pPoolSizes{ nullptr };
};

struct Decoded_VkDescriptorSetAllocateInfo
{
    using struct_type = VkDescriptorSetAllocateInfo;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetAllocateInfo;

    VkDescriptorSetAllocateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId descriptorPool{ format::kNullHandleId };
    HandlePointerDecoder<VkDescriptorSetLayout> pSetLayouts;
};

struct Decoded_VkDescriptorSetLayoutBinding
{
    using struct_type = VkDescriptorSetLayoutBinding;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetLayoutBinding;

    VkDescriptorSetLayoutBinding* decoded_value{ nullptr };

    HandlePointerDecoder<VkSampler> pImmutableSamplers;
};

struct Decoded_VkDescriptorSetLayoutCreateInfo
{
    using struct_type = VkDescriptorSetLayoutCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetLayoutCreateInfo;

    VkDescriptorSetLayoutCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutBinding>* pBindings{ nullptr };
};

struct Decoded_VkDrawIndexedIndirectCommand
{
    using struct_type = VkDrawIndexedIndirectCommand;
    using api_element = schema::vulkan::api_elements::VkDrawIndexedIndirectCommand;

    VkDrawIndexedIndirectCommand* decoded_value{ nullptr };
};

struct Decoded_VkDrawIndirectCommand
{
    using struct_type = VkDrawIndirectCommand;
    using api_element = schema::vulkan::api_elements::VkDrawIndirectCommand;

    VkDrawIndirectCommand* decoded_value{ nullptr };
};

struct Decoded_VkStencilOpState
{
    using struct_type = VkStencilOpState;
    using api_element = schema::vulkan::api_elements::VkStencilOpState;

    VkStencilOpState* decoded_value{ nullptr };
};

struct Decoded_VkVertexInputAttributeDescription
{
    using struct_type = VkVertexInputAttributeDescription;
    using api_element = schema::vulkan::api_elements::VkVertexInputAttributeDescription;

    VkVertexInputAttributeDescription* decoded_value{ nullptr };
};

struct Decoded_VkVertexInputBindingDescription
{
    using struct_type = VkVertexInputBindingDescription;
    using api_element = schema::vulkan::api_elements::VkVertexInputBindingDescription;

    VkVertexInputBindingDescription* decoded_value{ nullptr };
};

struct Decoded_VkViewport
{
    using struct_type = VkViewport;
    using api_element = schema::vulkan::api_elements::VkViewport;

    VkViewport* decoded_value{ nullptr };
};

struct Decoded_VkPipelineColorBlendAttachmentState
{
    using struct_type = VkPipelineColorBlendAttachmentState;
    using api_element = schema::vulkan::api_elements::VkPipelineColorBlendAttachmentState;

    VkPipelineColorBlendAttachmentState* decoded_value{ nullptr };
};

struct Decoded_VkPipelineColorBlendStateCreateInfo
{
    using struct_type = VkPipelineColorBlendStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineColorBlendStateCreateInfo;

    VkPipelineColorBlendStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineColorBlendAttachmentState>* pAttachments{ nullptr };
    PointerDecoder<float> blendConstants;
};

struct Decoded_VkPipelineDepthStencilStateCreateInfo
{
    using struct_type = VkPipelineDepthStencilStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineDepthStencilStateCreateInfo;

    VkPipelineDepthStencilStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkStencilOpState* front{ nullptr };
    Decoded_VkStencilOpState* back{ nullptr };
};

struct Decoded_VkPipelineDynamicStateCreateInfo
{
    using struct_type = VkPipelineDynamicStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineDynamicStateCreateInfo;

    VkPipelineDynamicStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkDynamicState> pDynamicStates;
};

struct Decoded_VkPipelineInputAssemblyStateCreateInfo
{
    using struct_type = VkPipelineInputAssemblyStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineInputAssemblyStateCreateInfo;

    VkPipelineInputAssemblyStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineMultisampleStateCreateInfo
{
    using struct_type = VkPipelineMultisampleStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineMultisampleStateCreateInfo;

    VkPipelineMultisampleStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkSampleMask> pSampleMask;
};

struct Decoded_VkPipelineRasterizationStateCreateInfo
{
    using struct_type = VkPipelineRasterizationStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineRasterizationStateCreateInfo;

    VkPipelineRasterizationStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineTessellationStateCreateInfo
{
    using struct_type = VkPipelineTessellationStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineTessellationStateCreateInfo;

    VkPipelineTessellationStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineVertexInputStateCreateInfo
{
    using struct_type = VkPipelineVertexInputStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineVertexInputStateCreateInfo;

    VkPipelineVertexInputStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVertexInputBindingDescription>* pVertexBindingDescriptions{ nullptr };
    StructPointerDecoder<Decoded_VkVertexInputAttributeDescription>* pVertexAttributeDescriptions{ nullptr };
};

struct Decoded_VkPipelineViewportStateCreateInfo
{
    using struct_type = VkPipelineViewportStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineViewportStateCreateInfo;

    VkPipelineViewportStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkViewport>* pViewports{ nullptr };
    StructPointerDecoder<Decoded_VkRect2D>* pScissors{ nullptr };
};

struct Decoded_VkGraphicsPipelineCreateInfo
{
    using struct_type = VkGraphicsPipelineCreateInfo;
    using api_element = schema::vulkan::api_elements::VkGraphicsPipelineCreateInfo;

    VkGraphicsPipelineCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineShaderStageCreateInfo>* pStages{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineVertexInputStateCreateInfo>* pVertexInputState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineInputAssemblyStateCreateInfo>* pInputAssemblyState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineTessellationStateCreateInfo>* pTessellationState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineViewportStateCreateInfo>* pViewportState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineRasterizationStateCreateInfo>* pRasterizationState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineMultisampleStateCreateInfo>* pMultisampleState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineDepthStencilStateCreateInfo>* pDepthStencilState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineColorBlendStateCreateInfo>* pColorBlendState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineDynamicStateCreateInfo>* pDynamicState{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    format::HandleId renderPass{ format::kNullHandleId };
    format::HandleId basePipelineHandle{ format::kNullHandleId };
};

struct Decoded_VkAttachmentDescription
{
    using struct_type = VkAttachmentDescription;
    using api_element = schema::vulkan::api_elements::VkAttachmentDescription;

    VkAttachmentDescription* decoded_value{ nullptr };
};

struct Decoded_VkAttachmentReference
{
    using struct_type = VkAttachmentReference;
    using api_element = schema::vulkan::api_elements::VkAttachmentReference;

    VkAttachmentReference* decoded_value{ nullptr };
};

struct Decoded_VkFramebufferCreateInfo
{
    using struct_type = VkFramebufferCreateInfo;
    using api_element = schema::vulkan::api_elements::VkFramebufferCreateInfo;

    VkFramebufferCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId renderPass{ format::kNullHandleId };
    HandlePointerDecoder<VkImageView> pAttachments;
};

struct Decoded_VkSubpassDependency
{
    using struct_type = VkSubpassDependency;
    using api_element = schema::vulkan::api_elements::VkSubpassDependency;

    VkSubpassDependency* decoded_value{ nullptr };
};

struct Decoded_VkSubpassDescription
{
    using struct_type = VkSubpassDescription;
    using api_element = schema::vulkan::api_elements::VkSubpassDescription;

    VkSubpassDescription* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkAttachmentReference>* pInputAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference>* pColorAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference>* pResolveAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference>* pDepthStencilAttachment{ nullptr };
    PointerDecoder<uint32_t> pPreserveAttachments;
};

struct Decoded_VkRenderPassCreateInfo
{
    using struct_type = VkRenderPassCreateInfo;
    using api_element = schema::vulkan::api_elements::VkRenderPassCreateInfo;

    VkRenderPassCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentDescription>* pAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkSubpassDescription>* pSubpasses{ nullptr };
    StructPointerDecoder<Decoded_VkSubpassDependency>* pDependencies{ nullptr };
};

struct Decoded_VkClearDepthStencilValue
{
    using struct_type = VkClearDepthStencilValue;
    using api_element = schema::vulkan::api_elements::VkClearDepthStencilValue;

    VkClearDepthStencilValue* decoded_value{ nullptr };
};

struct Decoded_VkClearRect
{
    using struct_type = VkClearRect;
    using api_element = schema::vulkan::api_elements::VkClearRect;

    VkClearRect* decoded_value{ nullptr };

    Decoded_VkRect2D* rect{ nullptr };
};

struct Decoded_VkClearAttachment
{
    using struct_type = VkClearAttachment;
    using api_element = schema::vulkan::api_elements::VkClearAttachment;

    VkClearAttachment* decoded_value{ nullptr };

    Decoded_VkClearValue* clearValue{ nullptr };
};

struct Decoded_VkImageBlit
{
    using struct_type = VkImageBlit;
    using api_element = schema::vulkan::api_elements::VkImageBlit;

    VkImageBlit* decoded_value{ nullptr };

    Decoded_VkImageSubresourceLayers* srcSubresource{ nullptr };
    StructPointerDecoder<Decoded_VkOffset3D>* srcOffsets{ nullptr };
    Decoded_VkImageSubresourceLayers* dstSubresource{ nullptr };
    StructPointerDecoder<Decoded_VkOffset3D>* dstOffsets{ nullptr };
};

struct Decoded_VkImageResolve
{
    using struct_type = VkImageResolve;
    using api_element = schema::vulkan::api_elements::VkImageResolve;

    VkImageResolve* decoded_value{ nullptr };

    Decoded_VkImageSubresourceLayers* srcSubresource{ nullptr };
    Decoded_VkOffset3D* srcOffset{ nullptr };
    Decoded_VkImageSubresourceLayers* dstSubresource{ nullptr };
    Decoded_VkOffset3D* dstOffset{ nullptr };
    Decoded_VkExtent3D* extent{ nullptr };
};

struct Decoded_VkRenderPassBeginInfo
{
    using struct_type = VkRenderPassBeginInfo;
    using api_element = schema::vulkan::api_elements::VkRenderPassBeginInfo;

    VkRenderPassBeginInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId renderPass{ format::kNullHandleId };
    format::HandleId framebuffer{ format::kNullHandleId };
    Decoded_VkRect2D* renderArea{ nullptr };
    StructPointerDecoder<Decoded_VkClearValue>* pClearValues{ nullptr };
};

struct Decoded_VkBindBufferMemoryInfo
{
    using struct_type = VkBindBufferMemoryInfo;
    using api_element = schema::vulkan::api_elements::VkBindBufferMemoryInfo;

    VkBindBufferMemoryInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkBindImageMemoryInfo
{
    using struct_type = VkBindImageMemoryInfo;
    using api_element = schema::vulkan::api_elements::VkBindImageMemoryInfo;

    VkBindImageMemoryInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkMemoryDedicatedRequirements
{
    using struct_type = VkMemoryDedicatedRequirements;
    using api_element = schema::vulkan::api_elements::VkMemoryDedicatedRequirements;

    VkMemoryDedicatedRequirements* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryDedicatedAllocateInfo
{
    using struct_type = VkMemoryDedicatedAllocateInfo;
    using api_element = schema::vulkan::api_elements::VkMemoryDedicatedAllocateInfo;

    VkMemoryDedicatedAllocateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkMemoryAllocateFlagsInfo
{
    using struct_type = VkMemoryAllocateFlagsInfo;
    using api_element = schema::vulkan::api_elements::VkMemoryAllocateFlagsInfo;

    VkMemoryAllocateFlagsInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceGroupCommandBufferBeginInfo
{
    using struct_type = VkDeviceGroupCommandBufferBeginInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceGroupCommandBufferBeginInfo;

    VkDeviceGroupCommandBufferBeginInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceGroupSubmitInfo
{
    using struct_type = VkDeviceGroupSubmitInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceGroupSubmitInfo;

    VkDeviceGroupSubmitInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pWaitSemaphoreDeviceIndices;
    PointerDecoder<uint32_t> pCommandBufferDeviceMasks;
    PointerDecoder<uint32_t> pSignalSemaphoreDeviceIndices;
};

struct Decoded_VkDeviceGroupBindSparseInfo
{
    using struct_type = VkDeviceGroupBindSparseInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceGroupBindSparseInfo;

    VkDeviceGroupBindSparseInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBindBufferMemoryDeviceGroupInfo
{
    using struct_type = VkBindBufferMemoryDeviceGroupInfo;
    using api_element = schema::vulkan::api_elements::VkBindBufferMemoryDeviceGroupInfo;

    VkBindBufferMemoryDeviceGroupInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pDeviceIndices;
};

struct Decoded_VkBindImageMemoryDeviceGroupInfo
{
    using struct_type = VkBindImageMemoryDeviceGroupInfo;
    using api_element = schema::vulkan::api_elements::VkBindImageMemoryDeviceGroupInfo;

    VkBindImageMemoryDeviceGroupInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pDeviceIndices;
    StructPointerDecoder<Decoded_VkRect2D>* pSplitInstanceBindRegions{ nullptr };
};

struct Decoded_VkPhysicalDeviceGroupProperties
{
    using struct_type = VkPhysicalDeviceGroupProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceGroupProperties;

    VkPhysicalDeviceGroupProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkPhysicalDevice> physicalDevices;
};

struct Decoded_VkDeviceGroupDeviceCreateInfo
{
    using struct_type = VkDeviceGroupDeviceCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceGroupDeviceCreateInfo;

    VkDeviceGroupDeviceCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkPhysicalDevice> pPhysicalDevices;
};

struct Decoded_VkBufferMemoryRequirementsInfo2
{
    using struct_type = VkBufferMemoryRequirementsInfo2;
    using api_element = schema::vulkan::api_elements::VkBufferMemoryRequirementsInfo2;

    VkBufferMemoryRequirementsInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkImageMemoryRequirementsInfo2
{
    using struct_type = VkImageMemoryRequirementsInfo2;
    using api_element = schema::vulkan::api_elements::VkImageMemoryRequirementsInfo2;

    VkImageMemoryRequirementsInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
};

struct Decoded_VkImageSparseMemoryRequirementsInfo2
{
    using struct_type = VkImageSparseMemoryRequirementsInfo2;
    using api_element = schema::vulkan::api_elements::VkImageSparseMemoryRequirementsInfo2;

    VkImageSparseMemoryRequirementsInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
};

struct Decoded_VkMemoryRequirements2
{
    using struct_type = VkMemoryRequirements2;
    using api_element = schema::vulkan::api_elements::VkMemoryRequirements2;

    VkMemoryRequirements2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkMemoryRequirements* memoryRequirements{ nullptr };
};

struct Decoded_VkSparseImageMemoryRequirements2
{
    using struct_type = VkSparseImageMemoryRequirements2;
    using api_element = schema::vulkan::api_elements::VkSparseImageMemoryRequirements2;

    VkSparseImageMemoryRequirements2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkSparseImageMemoryRequirements* memoryRequirements{ nullptr };
};

struct Decoded_VkPhysicalDeviceFeatures2
{
    using struct_type = VkPhysicalDeviceFeatures2;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFeatures2;

    VkPhysicalDeviceFeatures2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkPhysicalDeviceFeatures* features{ nullptr };
};

struct Decoded_VkPhysicalDeviceProperties2
{
    using struct_type = VkPhysicalDeviceProperties2;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceProperties2;

    VkPhysicalDeviceProperties2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkPhysicalDeviceProperties* properties{ nullptr };
};

struct Decoded_VkFormatProperties2
{
    using struct_type = VkFormatProperties2;
    using api_element = schema::vulkan::api_elements::VkFormatProperties2;

    VkFormatProperties2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkFormatProperties* formatProperties{ nullptr };
};

struct Decoded_VkImageFormatProperties2
{
    using struct_type = VkImageFormatProperties2;
    using api_element = schema::vulkan::api_elements::VkImageFormatProperties2;

    VkImageFormatProperties2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkImageFormatProperties* imageFormatProperties{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageFormatInfo2
{
    using struct_type = VkPhysicalDeviceImageFormatInfo2;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageFormatInfo2;

    VkPhysicalDeviceImageFormatInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueueFamilyProperties2
{
    using struct_type = VkQueueFamilyProperties2;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyProperties2;

    VkQueueFamilyProperties2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkQueueFamilyProperties* queueFamilyProperties{ nullptr };
};

struct Decoded_VkPhysicalDeviceMemoryProperties2
{
    using struct_type = VkPhysicalDeviceMemoryProperties2;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMemoryProperties2;

    VkPhysicalDeviceMemoryProperties2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkPhysicalDeviceMemoryProperties* memoryProperties{ nullptr };
};

struct Decoded_VkSparseImageFormatProperties2
{
    using struct_type = VkSparseImageFormatProperties2;
    using api_element = schema::vulkan::api_elements::VkSparseImageFormatProperties2;

    VkSparseImageFormatProperties2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkSparseImageFormatProperties* properties{ nullptr };
};

struct Decoded_VkPhysicalDeviceSparseImageFormatInfo2
{
    using struct_type = VkPhysicalDeviceSparseImageFormatInfo2;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSparseImageFormatInfo2;

    VkPhysicalDeviceSparseImageFormatInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageViewUsageCreateInfo
{
    using struct_type = VkImageViewUsageCreateInfo;
    using api_element = schema::vulkan::api_elements::VkImageViewUsageCreateInfo;

    VkImageViewUsageCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceProtectedMemoryFeatures
{
    using struct_type = VkPhysicalDeviceProtectedMemoryFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceProtectedMemoryFeatures;

    VkPhysicalDeviceProtectedMemoryFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceProtectedMemoryProperties
{
    using struct_type = VkPhysicalDeviceProtectedMemoryProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceProtectedMemoryProperties;

    VkPhysicalDeviceProtectedMemoryProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceQueueInfo2
{
    using struct_type = VkDeviceQueueInfo2;
    using api_element = schema::vulkan::api_elements::VkDeviceQueueInfo2;

    VkDeviceQueueInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkProtectedSubmitInfo
{
    using struct_type = VkProtectedSubmitInfo;
    using api_element = schema::vulkan::api_elements::VkProtectedSubmitInfo;

    VkProtectedSubmitInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBindImagePlaneMemoryInfo
{
    using struct_type = VkBindImagePlaneMemoryInfo;
    using api_element = schema::vulkan::api_elements::VkBindImagePlaneMemoryInfo;

    VkBindImagePlaneMemoryInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImagePlaneMemoryRequirementsInfo
{
    using struct_type = VkImagePlaneMemoryRequirementsInfo;
    using api_element = schema::vulkan::api_elements::VkImagePlaneMemoryRequirementsInfo;

    VkImagePlaneMemoryRequirementsInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExternalMemoryProperties
{
    using struct_type = VkExternalMemoryProperties;
    using api_element = schema::vulkan::api_elements::VkExternalMemoryProperties;

    VkExternalMemoryProperties* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceExternalImageFormatInfo
{
    using struct_type = VkPhysicalDeviceExternalImageFormatInfo;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalImageFormatInfo;

    VkPhysicalDeviceExternalImageFormatInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExternalImageFormatProperties
{
    using struct_type = VkExternalImageFormatProperties;
    using api_element = schema::vulkan::api_elements::VkExternalImageFormatProperties;

    VkExternalImageFormatProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExternalMemoryProperties* externalMemoryProperties{ nullptr };
};

struct Decoded_VkPhysicalDeviceExternalBufferInfo
{
    using struct_type = VkPhysicalDeviceExternalBufferInfo;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalBufferInfo;

    VkPhysicalDeviceExternalBufferInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExternalBufferProperties
{
    using struct_type = VkExternalBufferProperties;
    using api_element = schema::vulkan::api_elements::VkExternalBufferProperties;

    VkExternalBufferProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExternalMemoryProperties* externalMemoryProperties{ nullptr };
};

struct Decoded_VkPhysicalDeviceIDProperties
{
    using struct_type = VkPhysicalDeviceIDProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceIDProperties;

    VkPhysicalDeviceIDProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> deviceUUID;
    PointerDecoder<uint8_t> driverUUID;
    PointerDecoder<uint8_t> deviceLUID;
};

struct Decoded_VkExternalMemoryImageCreateInfo
{
    using struct_type = VkExternalMemoryImageCreateInfo;
    using api_element = schema::vulkan::api_elements::VkExternalMemoryImageCreateInfo;

    VkExternalMemoryImageCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExternalMemoryBufferCreateInfo
{
    using struct_type = VkExternalMemoryBufferCreateInfo;
    using api_element = schema::vulkan::api_elements::VkExternalMemoryBufferCreateInfo;

    VkExternalMemoryBufferCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExportMemoryAllocateInfo
{
    using struct_type = VkExportMemoryAllocateInfo;
    using api_element = schema::vulkan::api_elements::VkExportMemoryAllocateInfo;

    VkExportMemoryAllocateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExternalFenceInfo
{
    using struct_type = VkPhysicalDeviceExternalFenceInfo;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalFenceInfo;

    VkPhysicalDeviceExternalFenceInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExternalFenceProperties
{
    using struct_type = VkExternalFenceProperties;
    using api_element = schema::vulkan::api_elements::VkExternalFenceProperties;

    VkExternalFenceProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExportFenceCreateInfo
{
    using struct_type = VkExportFenceCreateInfo;
    using api_element = schema::vulkan::api_elements::VkExportFenceCreateInfo;

    VkExportFenceCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExportSemaphoreCreateInfo
{
    using struct_type = VkExportSemaphoreCreateInfo;
    using api_element = schema::vulkan::api_elements::VkExportSemaphoreCreateInfo;

    VkExportSemaphoreCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExternalSemaphoreInfo
{
    using struct_type = VkPhysicalDeviceExternalSemaphoreInfo;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalSemaphoreInfo;

    VkPhysicalDeviceExternalSemaphoreInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExternalSemaphoreProperties
{
    using struct_type = VkExternalSemaphoreProperties;
    using api_element = schema::vulkan::api_elements::VkExternalSemaphoreProperties;

    VkExternalSemaphoreProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceSubgroupProperties
{
    using struct_type = VkPhysicalDeviceSubgroupProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSubgroupProperties;

    VkPhysicalDeviceSubgroupProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevice16BitStorageFeatures
{
    using struct_type = VkPhysicalDevice16BitStorageFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevice16BitStorageFeatures;

    VkPhysicalDevice16BitStorageFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVariablePointersFeatures
{
    using struct_type = VkPhysicalDeviceVariablePointersFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVariablePointersFeatures;

    VkPhysicalDeviceVariablePointersFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorUpdateTemplateEntry
{
    using struct_type = VkDescriptorUpdateTemplateEntry;
    using api_element = schema::vulkan::api_elements::VkDescriptorUpdateTemplateEntry;

    VkDescriptorUpdateTemplateEntry* decoded_value{ nullptr };
};

struct Decoded_VkDescriptorUpdateTemplateCreateInfo
{
    using struct_type = VkDescriptorUpdateTemplateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDescriptorUpdateTemplateCreateInfo;

    VkDescriptorUpdateTemplateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateEntry>* pDescriptorUpdateEntries{ nullptr };
    format::HandleId descriptorSetLayout{ format::kNullHandleId };
    format::HandleId pipelineLayout{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceMaintenance3Properties
{
    using struct_type = VkPhysicalDeviceMaintenance3Properties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance3Properties;

    VkPhysicalDeviceMaintenance3Properties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorSetLayoutSupport
{
    using struct_type = VkDescriptorSetLayoutSupport;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetLayoutSupport;

    VkDescriptorSetLayoutSupport* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSamplerYcbcrConversionCreateInfo
{
    using struct_type = VkSamplerYcbcrConversionCreateInfo;
    using api_element = schema::vulkan::api_elements::VkSamplerYcbcrConversionCreateInfo;

    VkSamplerYcbcrConversionCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkComponentMapping* components{ nullptr };
};

struct Decoded_VkSamplerYcbcrConversionInfo
{
    using struct_type = VkSamplerYcbcrConversionInfo;
    using api_element = schema::vulkan::api_elements::VkSamplerYcbcrConversionInfo;

    VkSamplerYcbcrConversionInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId conversion{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceSamplerYcbcrConversionFeatures
{
    using struct_type = VkPhysicalDeviceSamplerYcbcrConversionFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSamplerYcbcrConversionFeatures;

    VkPhysicalDeviceSamplerYcbcrConversionFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSamplerYcbcrConversionImageFormatProperties
{
    using struct_type = VkSamplerYcbcrConversionImageFormatProperties;
    using api_element = schema::vulkan::api_elements::VkSamplerYcbcrConversionImageFormatProperties;

    VkSamplerYcbcrConversionImageFormatProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceGroupRenderPassBeginInfo
{
    using struct_type = VkDeviceGroupRenderPassBeginInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceGroupRenderPassBeginInfo;

    VkDeviceGroupRenderPassBeginInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkRect2D>* pDeviceRenderAreas{ nullptr };
};

struct Decoded_VkPhysicalDevicePointClippingProperties
{
    using struct_type = VkPhysicalDevicePointClippingProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePointClippingProperties;

    VkPhysicalDevicePointClippingProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkInputAttachmentAspectReference
{
    using struct_type = VkInputAttachmentAspectReference;
    using api_element = schema::vulkan::api_elements::VkInputAttachmentAspectReference;

    VkInputAttachmentAspectReference* decoded_value{ nullptr };
};

struct Decoded_VkRenderPassInputAttachmentAspectCreateInfo
{
    using struct_type = VkRenderPassInputAttachmentAspectCreateInfo;
    using api_element = schema::vulkan::api_elements::VkRenderPassInputAttachmentAspectCreateInfo;

    VkRenderPassInputAttachmentAspectCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkInputAttachmentAspectReference>* pAspectReferences{ nullptr };
};

struct Decoded_VkPipelineTessellationDomainOriginStateCreateInfo
{
    using struct_type = VkPipelineTessellationDomainOriginStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineTessellationDomainOriginStateCreateInfo;

    VkPipelineTessellationDomainOriginStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderPassMultiviewCreateInfo
{
    using struct_type = VkRenderPassMultiviewCreateInfo;
    using api_element = schema::vulkan::api_elements::VkRenderPassMultiviewCreateInfo;

    VkRenderPassMultiviewCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pViewMasks;
    PointerDecoder<int32_t> pViewOffsets;
    PointerDecoder<uint32_t> pCorrelationMasks;
};

struct Decoded_VkPhysicalDeviceMultiviewFeatures
{
    using struct_type = VkPhysicalDeviceMultiviewFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultiviewFeatures;

    VkPhysicalDeviceMultiviewFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMultiviewProperties
{
    using struct_type = VkPhysicalDeviceMultiviewProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultiviewProperties;

    VkPhysicalDeviceMultiviewProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderDrawParametersFeatures
{
    using struct_type = VkPhysicalDeviceShaderDrawParametersFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderDrawParametersFeatures;

    VkPhysicalDeviceShaderDrawParametersFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkConformanceVersion
{
    using struct_type = VkConformanceVersion;
    using api_element = schema::vulkan::api_elements::VkConformanceVersion;

    VkConformanceVersion* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceDriverProperties
{
    using struct_type = VkPhysicalDeviceDriverProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDriverProperties;

    VkPhysicalDeviceDriverProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder driverName;
    StringDecoder driverInfo;
    Decoded_VkConformanceVersion* conformanceVersion{ nullptr };
};

struct Decoded_VkPhysicalDeviceVulkan11Features
{
    using struct_type = VkPhysicalDeviceVulkan11Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkan11Features;

    VkPhysicalDeviceVulkan11Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVulkan11Properties
{
    using struct_type = VkPhysicalDeviceVulkan11Properties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkan11Properties;

    VkPhysicalDeviceVulkan11Properties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> deviceUUID;
    PointerDecoder<uint8_t> driverUUID;
    PointerDecoder<uint8_t> deviceLUID;
};

struct Decoded_VkPhysicalDeviceVulkan12Features
{
    using struct_type = VkPhysicalDeviceVulkan12Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkan12Features;

    VkPhysicalDeviceVulkan12Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVulkan12Properties
{
    using struct_type = VkPhysicalDeviceVulkan12Properties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkan12Properties;

    VkPhysicalDeviceVulkan12Properties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder driverName;
    StringDecoder driverInfo;
    Decoded_VkConformanceVersion* conformanceVersion{ nullptr };
};

struct Decoded_VkImageFormatListCreateInfo
{
    using struct_type = VkImageFormatListCreateInfo;
    using api_element = schema::vulkan::api_elements::VkImageFormatListCreateInfo;

    VkImageFormatListCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkFormat> pViewFormats;
};

struct Decoded_VkPhysicalDeviceVulkanMemoryModelFeatures
{
    using struct_type = VkPhysicalDeviceVulkanMemoryModelFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkanMemoryModelFeatures;

    VkPhysicalDeviceVulkanMemoryModelFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceHostQueryResetFeatures
{
    using struct_type = VkPhysicalDeviceHostQueryResetFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceHostQueryResetFeatures;

    VkPhysicalDeviceHostQueryResetFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTimelineSemaphoreFeatures
{
    using struct_type = VkPhysicalDeviceTimelineSemaphoreFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTimelineSemaphoreFeatures;

    VkPhysicalDeviceTimelineSemaphoreFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTimelineSemaphoreProperties
{
    using struct_type = VkPhysicalDeviceTimelineSemaphoreProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTimelineSemaphoreProperties;

    VkPhysicalDeviceTimelineSemaphoreProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSemaphoreTypeCreateInfo
{
    using struct_type = VkSemaphoreTypeCreateInfo;
    using api_element = schema::vulkan::api_elements::VkSemaphoreTypeCreateInfo;

    VkSemaphoreTypeCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTimelineSemaphoreSubmitInfo
{
    using struct_type = VkTimelineSemaphoreSubmitInfo;
    using api_element = schema::vulkan::api_elements::VkTimelineSemaphoreSubmitInfo;

    VkTimelineSemaphoreSubmitInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint64_t> pWaitSemaphoreValues;
    PointerDecoder<uint64_t> pSignalSemaphoreValues;
};

struct Decoded_VkSemaphoreWaitInfo
{
    using struct_type = VkSemaphoreWaitInfo;
    using api_element = schema::vulkan::api_elements::VkSemaphoreWaitInfo;

    VkSemaphoreWaitInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkSemaphore> pSemaphores;
    PointerDecoder<uint64_t> pValues;
};

struct Decoded_VkSemaphoreSignalInfo
{
    using struct_type = VkSemaphoreSignalInfo;
    using api_element = schema::vulkan::api_elements::VkSemaphoreSignalInfo;

    VkSemaphoreSignalInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId semaphore{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceBufferDeviceAddressFeatures
{
    using struct_type = VkPhysicalDeviceBufferDeviceAddressFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceBufferDeviceAddressFeatures;

    VkPhysicalDeviceBufferDeviceAddressFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBufferDeviceAddressInfo
{
    using struct_type = VkBufferDeviceAddressInfo;
    using api_element = schema::vulkan::api_elements::VkBufferDeviceAddressInfo;

    VkBufferDeviceAddressInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkBufferOpaqueCaptureAddressCreateInfo
{
    using struct_type = VkBufferOpaqueCaptureAddressCreateInfo;
    using api_element = schema::vulkan::api_elements::VkBufferOpaqueCaptureAddressCreateInfo;

    VkBufferOpaqueCaptureAddressCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryOpaqueCaptureAddressAllocateInfo
{
    using struct_type = VkMemoryOpaqueCaptureAddressAllocateInfo;
    using api_element = schema::vulkan::api_elements::VkMemoryOpaqueCaptureAddressAllocateInfo;

    VkMemoryOpaqueCaptureAddressAllocateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo
{
    using struct_type = VkDeviceMemoryOpaqueCaptureAddressInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceMemoryOpaqueCaptureAddressInfo;

    VkDeviceMemoryOpaqueCaptureAddressInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDevice8BitStorageFeatures
{
    using struct_type = VkPhysicalDevice8BitStorageFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevice8BitStorageFeatures;

    VkPhysicalDevice8BitStorageFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderAtomicInt64Features
{
    using struct_type = VkPhysicalDeviceShaderAtomicInt64Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderAtomicInt64Features;

    VkPhysicalDeviceShaderAtomicInt64Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderFloat16Int8Features
{
    using struct_type = VkPhysicalDeviceShaderFloat16Int8Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderFloat16Int8Features;

    VkPhysicalDeviceShaderFloat16Int8Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFloatControlsProperties
{
    using struct_type = VkPhysicalDeviceFloatControlsProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFloatControlsProperties;

    VkPhysicalDeviceFloatControlsProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorSetLayoutBindingFlagsCreateInfo
{
    using struct_type = VkDescriptorSetLayoutBindingFlagsCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetLayoutBindingFlagsCreateInfo;

    VkDescriptorSetLayoutBindingFlagsCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkDescriptorBindingFlags> pBindingFlags;
};

struct Decoded_VkPhysicalDeviceDescriptorIndexingFeatures
{
    using struct_type = VkPhysicalDeviceDescriptorIndexingFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorIndexingFeatures;

    VkPhysicalDeviceDescriptorIndexingFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorIndexingProperties
{
    using struct_type = VkPhysicalDeviceDescriptorIndexingProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorIndexingProperties;

    VkPhysicalDeviceDescriptorIndexingProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorSetVariableDescriptorCountAllocateInfo
{
    using struct_type = VkDescriptorSetVariableDescriptorCountAllocateInfo;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetVariableDescriptorCountAllocateInfo;

    VkDescriptorSetVariableDescriptorCountAllocateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pDescriptorCounts;
};

struct Decoded_VkDescriptorSetVariableDescriptorCountLayoutSupport
{
    using struct_type = VkDescriptorSetVariableDescriptorCountLayoutSupport;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetVariableDescriptorCountLayoutSupport;

    VkDescriptorSetVariableDescriptorCountLayoutSupport* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceScalarBlockLayoutFeatures
{
    using struct_type = VkPhysicalDeviceScalarBlockLayoutFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceScalarBlockLayoutFeatures;

    VkPhysicalDeviceScalarBlockLayoutFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSamplerReductionModeCreateInfo
{
    using struct_type = VkSamplerReductionModeCreateInfo;
    using api_element = schema::vulkan::api_elements::VkSamplerReductionModeCreateInfo;

    VkSamplerReductionModeCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceSamplerFilterMinmaxProperties
{
    using struct_type = VkPhysicalDeviceSamplerFilterMinmaxProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSamplerFilterMinmaxProperties;

    VkPhysicalDeviceSamplerFilterMinmaxProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceUniformBufferStandardLayoutFeatures
{
    using struct_type = VkPhysicalDeviceUniformBufferStandardLayoutFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceUniformBufferStandardLayoutFeatures;

    VkPhysicalDeviceUniformBufferStandardLayoutFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures
{
    using struct_type = VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures;

    VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAttachmentDescription2
{
    using struct_type = VkAttachmentDescription2;
    using api_element = schema::vulkan::api_elements::VkAttachmentDescription2;

    VkAttachmentDescription2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAttachmentReference2
{
    using struct_type = VkAttachmentReference2;
    using api_element = schema::vulkan::api_elements::VkAttachmentReference2;

    VkAttachmentReference2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSubpassDescription2
{
    using struct_type = VkSubpassDescription2;
    using api_element = schema::vulkan::api_elements::VkSubpassDescription2;

    VkSubpassDescription2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference2>* pInputAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference2>* pColorAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference2>* pResolveAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference2>* pDepthStencilAttachment{ nullptr };
    PointerDecoder<uint32_t> pPreserveAttachments;
};

struct Decoded_VkSubpassDependency2
{
    using struct_type = VkSubpassDependency2;
    using api_element = schema::vulkan::api_elements::VkSubpassDependency2;

    VkSubpassDependency2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSubpassBeginInfo
{
    using struct_type = VkSubpassBeginInfo;
    using api_element = schema::vulkan::api_elements::VkSubpassBeginInfo;

    VkSubpassBeginInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSubpassEndInfo
{
    using struct_type = VkSubpassEndInfo;
    using api_element = schema::vulkan::api_elements::VkSubpassEndInfo;

    VkSubpassEndInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderPassCreateInfo2
{
    using struct_type = VkRenderPassCreateInfo2;
    using api_element = schema::vulkan::api_elements::VkRenderPassCreateInfo2;

    VkRenderPassCreateInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentDescription2>* pAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkSubpassDescription2>* pSubpasses{ nullptr };
    StructPointerDecoder<Decoded_VkSubpassDependency2>* pDependencies{ nullptr };
    PointerDecoder<uint32_t> pCorrelatedViewMasks;
};

struct Decoded_VkSubpassDescriptionDepthStencilResolve
{
    using struct_type = VkSubpassDescriptionDepthStencilResolve;
    using api_element = schema::vulkan::api_elements::VkSubpassDescriptionDepthStencilResolve;

    VkSubpassDescriptionDepthStencilResolve* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference2>* pDepthStencilResolveAttachment{ nullptr };
};

struct Decoded_VkPhysicalDeviceDepthStencilResolveProperties
{
    using struct_type = VkPhysicalDeviceDepthStencilResolveProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDepthStencilResolveProperties;

    VkPhysicalDeviceDepthStencilResolveProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageStencilUsageCreateInfo
{
    using struct_type = VkImageStencilUsageCreateInfo;
    using api_element = schema::vulkan::api_elements::VkImageStencilUsageCreateInfo;

    VkImageStencilUsageCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImagelessFramebufferFeatures
{
    using struct_type = VkPhysicalDeviceImagelessFramebufferFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImagelessFramebufferFeatures;

    VkPhysicalDeviceImagelessFramebufferFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkFramebufferAttachmentImageInfo
{
    using struct_type = VkFramebufferAttachmentImageInfo;
    using api_element = schema::vulkan::api_elements::VkFramebufferAttachmentImageInfo;

    VkFramebufferAttachmentImageInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkFormat> pViewFormats;
};

struct Decoded_VkRenderPassAttachmentBeginInfo
{
    using struct_type = VkRenderPassAttachmentBeginInfo;
    using api_element = schema::vulkan::api_elements::VkRenderPassAttachmentBeginInfo;

    VkRenderPassAttachmentBeginInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkImageView> pAttachments;
};

struct Decoded_VkFramebufferAttachmentsCreateInfo
{
    using struct_type = VkFramebufferAttachmentsCreateInfo;
    using api_element = schema::vulkan::api_elements::VkFramebufferAttachmentsCreateInfo;

    VkFramebufferAttachmentsCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkFramebufferAttachmentImageInfo>* pAttachmentImageInfos{ nullptr };
};

struct Decoded_VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures
{
    using struct_type = VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures;

    VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAttachmentReferenceStencilLayout
{
    using struct_type = VkAttachmentReferenceStencilLayout;
    using api_element = schema::vulkan::api_elements::VkAttachmentReferenceStencilLayout;

    VkAttachmentReferenceStencilLayout* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAttachmentDescriptionStencilLayout
{
    using struct_type = VkAttachmentDescriptionStencilLayout;
    using api_element = schema::vulkan::api_elements::VkAttachmentDescriptionStencilLayout;

    VkAttachmentDescriptionStencilLayout* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVulkan13Features
{
    using struct_type = VkPhysicalDeviceVulkan13Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkan13Features;

    VkPhysicalDeviceVulkan13Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVulkan13Properties
{
    using struct_type = VkPhysicalDeviceVulkan13Properties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkan13Properties;

    VkPhysicalDeviceVulkan13Properties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceToolProperties
{
    using struct_type = VkPhysicalDeviceToolProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceToolProperties;

    VkPhysicalDeviceToolProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder name;
    StringDecoder version;
    StringDecoder description;
    StringDecoder layer;
};

struct Decoded_VkPhysicalDevicePrivateDataFeatures
{
    using struct_type = VkPhysicalDevicePrivateDataFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePrivateDataFeatures;

    VkPhysicalDevicePrivateDataFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDevicePrivateDataCreateInfo
{
    using struct_type = VkDevicePrivateDataCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDevicePrivateDataCreateInfo;

    VkDevicePrivateDataCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPrivateDataSlotCreateInfo
{
    using struct_type = VkPrivateDataSlotCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPrivateDataSlotCreateInfo;

    VkPrivateDataSlotCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryBarrier2
{
    using struct_type = VkMemoryBarrier2;
    using api_element = schema::vulkan::api_elements::VkMemoryBarrier2;

    VkMemoryBarrier2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBufferMemoryBarrier2
{
    using struct_type = VkBufferMemoryBarrier2;
    using api_element = schema::vulkan::api_elements::VkBufferMemoryBarrier2;

    VkBufferMemoryBarrier2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkImageMemoryBarrier2
{
    using struct_type = VkImageMemoryBarrier2;
    using api_element = schema::vulkan::api_elements::VkImageMemoryBarrier2;

    VkImageMemoryBarrier2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
    Decoded_VkImageSubresourceRange* subresourceRange{ nullptr };
};

struct Decoded_VkDependencyInfo
{
    using struct_type = VkDependencyInfo;
    using api_element = schema::vulkan::api_elements::VkDependencyInfo;

    VkDependencyInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkMemoryBarrier2>* pMemoryBarriers{ nullptr };
    StructPointerDecoder<Decoded_VkBufferMemoryBarrier2>* pBufferMemoryBarriers{ nullptr };
    StructPointerDecoder<Decoded_VkImageMemoryBarrier2>* pImageMemoryBarriers{ nullptr };
};

struct Decoded_VkSemaphoreSubmitInfo
{
    using struct_type = VkSemaphoreSubmitInfo;
    using api_element = schema::vulkan::api_elements::VkSemaphoreSubmitInfo;

    VkSemaphoreSubmitInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId semaphore{ format::kNullHandleId };
};

struct Decoded_VkCommandBufferSubmitInfo
{
    using struct_type = VkCommandBufferSubmitInfo;
    using api_element = schema::vulkan::api_elements::VkCommandBufferSubmitInfo;

    VkCommandBufferSubmitInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId commandBuffer{ format::kNullHandleId };
};

struct Decoded_VkSubmitInfo2
{
    using struct_type = VkSubmitInfo2;
    using api_element = schema::vulkan::api_elements::VkSubmitInfo2;

    VkSubmitInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* pWaitSemaphoreInfos{ nullptr };
    StructPointerDecoder<Decoded_VkCommandBufferSubmitInfo>* pCommandBufferInfos{ nullptr };
    StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* pSignalSemaphoreInfos{ nullptr };
};

struct Decoded_VkPhysicalDeviceSynchronization2Features
{
    using struct_type = VkPhysicalDeviceSynchronization2Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSynchronization2Features;

    VkPhysicalDeviceSynchronization2Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBufferCopy2
{
    using struct_type = VkBufferCopy2;
    using api_element = schema::vulkan::api_elements::VkBufferCopy2;

    VkBufferCopy2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCopyBufferInfo2
{
    using struct_type = VkCopyBufferInfo2;
    using api_element = schema::vulkan::api_elements::VkCopyBufferInfo2;

    VkCopyBufferInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcBuffer{ format::kNullHandleId };
    format::HandleId dstBuffer{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkBufferCopy2>* pRegions{ nullptr };
};

struct Decoded_VkImageCopy2
{
    using struct_type = VkImageCopy2;
    using api_element = schema::vulkan::api_elements::VkImageCopy2;

    VkImageCopy2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkImageSubresourceLayers* srcSubresource{ nullptr };
    Decoded_VkOffset3D* srcOffset{ nullptr };
    Decoded_VkImageSubresourceLayers* dstSubresource{ nullptr };
    Decoded_VkOffset3D* dstOffset{ nullptr };
    Decoded_VkExtent3D* extent{ nullptr };
};

struct Decoded_VkCopyImageInfo2
{
    using struct_type = VkCopyImageInfo2;
    using api_element = schema::vulkan::api_elements::VkCopyImageInfo2;

    VkCopyImageInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcImage{ format::kNullHandleId };
    format::HandleId dstImage{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkImageCopy2>* pRegions{ nullptr };
};

struct Decoded_VkBufferImageCopy2
{
    using struct_type = VkBufferImageCopy2;
    using api_element = schema::vulkan::api_elements::VkBufferImageCopy2;

    VkBufferImageCopy2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkImageSubresourceLayers* imageSubresource{ nullptr };
    Decoded_VkOffset3D* imageOffset{ nullptr };
    Decoded_VkExtent3D* imageExtent{ nullptr };
};

struct Decoded_VkCopyBufferToImageInfo2
{
    using struct_type = VkCopyBufferToImageInfo2;
    using api_element = schema::vulkan::api_elements::VkCopyBufferToImageInfo2;

    VkCopyBufferToImageInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcBuffer{ format::kNullHandleId };
    format::HandleId dstImage{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkBufferImageCopy2>* pRegions{ nullptr };
};

struct Decoded_VkCopyImageToBufferInfo2
{
    using struct_type = VkCopyImageToBufferInfo2;
    using api_element = schema::vulkan::api_elements::VkCopyImageToBufferInfo2;

    VkCopyImageToBufferInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcImage{ format::kNullHandleId };
    format::HandleId dstBuffer{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkBufferImageCopy2>* pRegions{ nullptr };
};

struct Decoded_VkPhysicalDeviceTextureCompressionASTCHDRFeatures
{
    using struct_type = VkPhysicalDeviceTextureCompressionASTCHDRFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTextureCompressionASTCHDRFeatures;

    VkPhysicalDeviceTextureCompressionASTCHDRFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkFormatProperties3
{
    using struct_type = VkFormatProperties3;
    using api_element = schema::vulkan::api_elements::VkFormatProperties3;

    VkFormatProperties3* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance4Features
{
    using struct_type = VkPhysicalDeviceMaintenance4Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance4Features;

    VkPhysicalDeviceMaintenance4Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance4Properties
{
    using struct_type = VkPhysicalDeviceMaintenance4Properties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance4Properties;

    VkPhysicalDeviceMaintenance4Properties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceBufferMemoryRequirements
{
    using struct_type = VkDeviceBufferMemoryRequirements;
    using api_element = schema::vulkan::api_elements::VkDeviceBufferMemoryRequirements;

    VkDeviceBufferMemoryRequirements* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkBufferCreateInfo>* pCreateInfo{ nullptr };
};

struct Decoded_VkDeviceImageMemoryRequirements
{
    using struct_type = VkDeviceImageMemoryRequirements;
    using api_element = schema::vulkan::api_elements::VkDeviceImageMemoryRequirements;

    VkDeviceImageMemoryRequirements* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkImageCreateInfo>* pCreateInfo{ nullptr };
};

struct Decoded_VkPipelineCreationFeedback
{
    using struct_type = VkPipelineCreationFeedback;
    using api_element = schema::vulkan::api_elements::VkPipelineCreationFeedback;

    VkPipelineCreationFeedback* decoded_value{ nullptr };
};

struct Decoded_VkPipelineCreationFeedbackCreateInfo
{
    using struct_type = VkPipelineCreationFeedbackCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineCreationFeedbackCreateInfo;

    VkPipelineCreationFeedbackCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineCreationFeedback>* pPipelineCreationFeedback{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineCreationFeedback>* pPipelineStageCreationFeedbacks{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderTerminateInvocationFeatures
{
    using struct_type = VkPhysicalDeviceShaderTerminateInvocationFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderTerminateInvocationFeatures;

    VkPhysicalDeviceShaderTerminateInvocationFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures
{
    using struct_type = VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures;

    VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineCreationCacheControlFeatures
{
    using struct_type = VkPhysicalDevicePipelineCreationCacheControlFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineCreationCacheControlFeatures;

    VkPhysicalDevicePipelineCreationCacheControlFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures
{
    using struct_type = VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures;

    VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageRobustnessFeatures
{
    using struct_type = VkPhysicalDeviceImageRobustnessFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageRobustnessFeatures;

    VkPhysicalDeviceImageRobustnessFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceSubgroupSizeControlFeatures
{
    using struct_type = VkPhysicalDeviceSubgroupSizeControlFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSubgroupSizeControlFeatures;

    VkPhysicalDeviceSubgroupSizeControlFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceSubgroupSizeControlProperties
{
    using struct_type = VkPhysicalDeviceSubgroupSizeControlProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSubgroupSizeControlProperties;

    VkPhysicalDeviceSubgroupSizeControlProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineShaderStageRequiredSubgroupSizeCreateInfo
{
    using struct_type = VkPipelineShaderStageRequiredSubgroupSizeCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineShaderStageRequiredSubgroupSizeCreateInfo;

    VkPipelineShaderStageRequiredSubgroupSizeCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceInlineUniformBlockFeatures
{
    using struct_type = VkPhysicalDeviceInlineUniformBlockFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceInlineUniformBlockFeatures;

    VkPhysicalDeviceInlineUniformBlockFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceInlineUniformBlockProperties
{
    using struct_type = VkPhysicalDeviceInlineUniformBlockProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceInlineUniformBlockProperties;

    VkPhysicalDeviceInlineUniformBlockProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkWriteDescriptorSetInlineUniformBlock
{
    using struct_type = VkWriteDescriptorSetInlineUniformBlock;
    using api_element = schema::vulkan::api_elements::VkWriteDescriptorSetInlineUniformBlock;

    VkWriteDescriptorSetInlineUniformBlock* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pData;
};

struct Decoded_VkDescriptorPoolInlineUniformBlockCreateInfo
{
    using struct_type = VkDescriptorPoolInlineUniformBlockCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDescriptorPoolInlineUniformBlockCreateInfo;

    VkDescriptorPoolInlineUniformBlockCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderIntegerDotProductFeatures
{
    using struct_type = VkPhysicalDeviceShaderIntegerDotProductFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderIntegerDotProductFeatures;

    VkPhysicalDeviceShaderIntegerDotProductFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderIntegerDotProductProperties
{
    using struct_type = VkPhysicalDeviceShaderIntegerDotProductProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderIntegerDotProductProperties;

    VkPhysicalDeviceShaderIntegerDotProductProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTexelBufferAlignmentProperties
{
    using struct_type = VkPhysicalDeviceTexelBufferAlignmentProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTexelBufferAlignmentProperties;

    VkPhysicalDeviceTexelBufferAlignmentProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageBlit2
{
    using struct_type = VkImageBlit2;
    using api_element = schema::vulkan::api_elements::VkImageBlit2;

    VkImageBlit2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkImageSubresourceLayers* srcSubresource{ nullptr };
    StructPointerDecoder<Decoded_VkOffset3D>* srcOffsets{ nullptr };
    Decoded_VkImageSubresourceLayers* dstSubresource{ nullptr };
    StructPointerDecoder<Decoded_VkOffset3D>* dstOffsets{ nullptr };
};

struct Decoded_VkBlitImageInfo2
{
    using struct_type = VkBlitImageInfo2;
    using api_element = schema::vulkan::api_elements::VkBlitImageInfo2;

    VkBlitImageInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcImage{ format::kNullHandleId };
    format::HandleId dstImage{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkImageBlit2>* pRegions{ nullptr };
};

struct Decoded_VkImageResolve2
{
    using struct_type = VkImageResolve2;
    using api_element = schema::vulkan::api_elements::VkImageResolve2;

    VkImageResolve2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkImageSubresourceLayers* srcSubresource{ nullptr };
    Decoded_VkOffset3D* srcOffset{ nullptr };
    Decoded_VkImageSubresourceLayers* dstSubresource{ nullptr };
    Decoded_VkOffset3D* dstOffset{ nullptr };
    Decoded_VkExtent3D* extent{ nullptr };
};

struct Decoded_VkResolveImageInfo2
{
    using struct_type = VkResolveImageInfo2;
    using api_element = schema::vulkan::api_elements::VkResolveImageInfo2;

    VkResolveImageInfo2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcImage{ format::kNullHandleId };
    format::HandleId dstImage{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkImageResolve2>* pRegions{ nullptr };
};

struct Decoded_VkRenderingAttachmentInfo
{
    using struct_type = VkRenderingAttachmentInfo;
    using api_element = schema::vulkan::api_elements::VkRenderingAttachmentInfo;

    VkRenderingAttachmentInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId imageView{ format::kNullHandleId };
    format::HandleId resolveImageView{ format::kNullHandleId };
    Decoded_VkClearValue* clearValue{ nullptr };
};

struct Decoded_VkRenderingInfo
{
    using struct_type = VkRenderingInfo;
    using api_element = schema::vulkan::api_elements::VkRenderingInfo;

    VkRenderingInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkRect2D* renderArea{ nullptr };
    StructPointerDecoder<Decoded_VkRenderingAttachmentInfo>* pColorAttachments{ nullptr };
    StructPointerDecoder<Decoded_VkRenderingAttachmentInfo>* pDepthAttachment{ nullptr };
    StructPointerDecoder<Decoded_VkRenderingAttachmentInfo>* pStencilAttachment{ nullptr };
};

struct Decoded_VkPipelineRenderingCreateInfo
{
    using struct_type = VkPipelineRenderingCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineRenderingCreateInfo;

    VkPipelineRenderingCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkFormat> pColorAttachmentFormats;
};

struct Decoded_VkPhysicalDeviceDynamicRenderingFeatures
{
    using struct_type = VkPhysicalDeviceDynamicRenderingFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDynamicRenderingFeatures;

    VkPhysicalDeviceDynamicRenderingFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCommandBufferInheritanceRenderingInfo
{
    using struct_type = VkCommandBufferInheritanceRenderingInfo;
    using api_element = schema::vulkan::api_elements::VkCommandBufferInheritanceRenderingInfo;

    VkCommandBufferInheritanceRenderingInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkFormat> pColorAttachmentFormats;
};

struct Decoded_VkPhysicalDeviceVulkan14Features
{
    using struct_type = VkPhysicalDeviceVulkan14Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkan14Features;

    VkPhysicalDeviceVulkan14Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVulkan14Properties
{
    using struct_type = VkPhysicalDeviceVulkan14Properties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVulkan14Properties;

    VkPhysicalDeviceVulkan14Properties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkImageLayout> pCopySrcLayouts;
    PointerDecoder<VkImageLayout> pCopyDstLayouts;
    PointerDecoder<uint8_t> optimalTilingLayoutUUID;
};

struct Decoded_VkDeviceQueueGlobalPriorityCreateInfo
{
    using struct_type = VkDeviceQueueGlobalPriorityCreateInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceQueueGlobalPriorityCreateInfo;

    VkDeviceQueueGlobalPriorityCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceGlobalPriorityQueryFeatures
{
    using struct_type = VkPhysicalDeviceGlobalPriorityQueryFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceGlobalPriorityQueryFeatures;

    VkPhysicalDeviceGlobalPriorityQueryFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueueFamilyGlobalPriorityProperties
{
    using struct_type = VkQueueFamilyGlobalPriorityProperties;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyGlobalPriorityProperties;

    VkQueueFamilyGlobalPriorityProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkQueueGlobalPriority> priorities;
};

struct Decoded_VkPhysicalDeviceIndexTypeUint8Features
{
    using struct_type = VkPhysicalDeviceIndexTypeUint8Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceIndexTypeUint8Features;

    VkPhysicalDeviceIndexTypeUint8Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryMapInfo
{
    using struct_type = VkMemoryMapInfo;
    using api_element = schema::vulkan::api_elements::VkMemoryMapInfo;

    VkMemoryMapInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkMemoryUnmapInfo
{
    using struct_type = VkMemoryUnmapInfo;
    using api_element = schema::vulkan::api_elements::VkMemoryUnmapInfo;

    VkMemoryUnmapInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceMaintenance5Features
{
    using struct_type = VkPhysicalDeviceMaintenance5Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance5Features;

    VkPhysicalDeviceMaintenance5Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance5Properties
{
    using struct_type = VkPhysicalDeviceMaintenance5Properties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance5Properties;

    VkPhysicalDeviceMaintenance5Properties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSubresourceLayout2
{
    using struct_type = VkSubresourceLayout2;
    using api_element = schema::vulkan::api_elements::VkSubresourceLayout2;

    VkSubresourceLayout2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkSubresourceLayout* subresourceLayout{ nullptr };
};

struct Decoded_VkImageSubresource2
{
    using struct_type = VkImageSubresource2;
    using api_element = schema::vulkan::api_elements::VkImageSubresource2;

    VkImageSubresource2* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkImageSubresource* imageSubresource{ nullptr };
};

struct Decoded_VkDeviceImageSubresourceInfo
{
    using struct_type = VkDeviceImageSubresourceInfo;
    using api_element = schema::vulkan::api_elements::VkDeviceImageSubresourceInfo;

    VkDeviceImageSubresourceInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkImageCreateInfo>* pCreateInfo{ nullptr };
    StructPointerDecoder<Decoded_VkImageSubresource2>* pSubresource{ nullptr };
};

struct Decoded_VkBufferUsageFlags2CreateInfo
{
    using struct_type = VkBufferUsageFlags2CreateInfo;
    using api_element = schema::vulkan::api_elements::VkBufferUsageFlags2CreateInfo;

    VkBufferUsageFlags2CreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance6Features
{
    using struct_type = VkPhysicalDeviceMaintenance6Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance6Features;

    VkPhysicalDeviceMaintenance6Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance6Properties
{
    using struct_type = VkPhysicalDeviceMaintenance6Properties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance6Properties;

    VkPhysicalDeviceMaintenance6Properties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBindMemoryStatus
{
    using struct_type = VkBindMemoryStatus;
    using api_element = schema::vulkan::api_elements::VkBindMemoryStatus;

    VkBindMemoryStatus* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkResult> pResult;
};

struct Decoded_VkPhysicalDeviceHostImageCopyFeatures
{
    using struct_type = VkPhysicalDeviceHostImageCopyFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceHostImageCopyFeatures;

    VkPhysicalDeviceHostImageCopyFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceHostImageCopyProperties
{
    using struct_type = VkPhysicalDeviceHostImageCopyProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceHostImageCopyProperties;

    VkPhysicalDeviceHostImageCopyProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkImageLayout> pCopySrcLayouts;
    PointerDecoder<VkImageLayout> pCopyDstLayouts;
    PointerDecoder<uint8_t> optimalTilingLayoutUUID;
};

struct Decoded_VkCopyImageToImageInfo
{
    using struct_type = VkCopyImageToImageInfo;
    using api_element = schema::vulkan::api_elements::VkCopyImageToImageInfo;

    VkCopyImageToImageInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcImage{ format::kNullHandleId };
    format::HandleId dstImage{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkImageCopy2>* pRegions{ nullptr };
};

struct Decoded_VkHostImageLayoutTransitionInfo
{
    using struct_type = VkHostImageLayoutTransitionInfo;
    using api_element = schema::vulkan::api_elements::VkHostImageLayoutTransitionInfo;

    VkHostImageLayoutTransitionInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
    Decoded_VkImageSubresourceRange* subresourceRange{ nullptr };
};

struct Decoded_VkSubresourceHostMemcpySize
{
    using struct_type = VkSubresourceHostMemcpySize;
    using api_element = schema::vulkan::api_elements::VkSubresourceHostMemcpySize;

    VkSubresourceHostMemcpySize* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkHostImageCopyDevicePerformanceQuery
{
    using struct_type = VkHostImageCopyDevicePerformanceQuery;
    using api_element = schema::vulkan::api_elements::VkHostImageCopyDevicePerformanceQuery;

    VkHostImageCopyDevicePerformanceQuery* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderSubgroupRotateFeatures
{
    using struct_type = VkPhysicalDeviceShaderSubgroupRotateFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderSubgroupRotateFeatures;

    VkPhysicalDeviceShaderSubgroupRotateFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderFloatControls2Features
{
    using struct_type = VkPhysicalDeviceShaderFloatControls2Features;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderFloatControls2Features;

    VkPhysicalDeviceShaderFloatControls2Features* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderExpectAssumeFeatures
{
    using struct_type = VkPhysicalDeviceShaderExpectAssumeFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderExpectAssumeFeatures;

    VkPhysicalDeviceShaderExpectAssumeFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineCreateFlags2CreateInfo
{
    using struct_type = VkPipelineCreateFlags2CreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineCreateFlags2CreateInfo;

    VkPipelineCreateFlags2CreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePushDescriptorProperties
{
    using struct_type = VkPhysicalDevicePushDescriptorProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePushDescriptorProperties;

    VkPhysicalDevicePushDescriptorProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBindDescriptorSetsInfo
{
    using struct_type = VkBindDescriptorSetsInfo;
    using api_element = schema::vulkan::api_elements::VkBindDescriptorSetsInfo;

    VkBindDescriptorSetsInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    HandlePointerDecoder<VkDescriptorSet> pDescriptorSets;
    PointerDecoder<uint32_t> pDynamicOffsets;
};

struct Decoded_VkPushConstantsInfo
{
    using struct_type = VkPushConstantsInfo;
    using api_element = schema::vulkan::api_elements::VkPushConstantsInfo;

    VkPushConstantsInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    PointerDecoder<uint8_t> pValues;
};

struct Decoded_VkPushDescriptorSetInfo
{
    using struct_type = VkPushDescriptorSetInfo;
    using api_element = schema::vulkan::api_elements::VkPushDescriptorSetInfo;

    VkPushDescriptorSetInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkWriteDescriptorSet>* pDescriptorWrites{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineProtectedAccessFeatures
{
    using struct_type = VkPhysicalDevicePipelineProtectedAccessFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineProtectedAccessFeatures;

    VkPhysicalDevicePipelineProtectedAccessFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineRobustnessFeatures
{
    using struct_type = VkPhysicalDevicePipelineRobustnessFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineRobustnessFeatures;

    VkPhysicalDevicePipelineRobustnessFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineRobustnessProperties
{
    using struct_type = VkPhysicalDevicePipelineRobustnessProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineRobustnessProperties;

    VkPhysicalDevicePipelineRobustnessProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineRobustnessCreateInfo
{
    using struct_type = VkPipelineRobustnessCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineRobustnessCreateInfo;

    VkPipelineRobustnessCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceLineRasterizationFeatures
{
    using struct_type = VkPhysicalDeviceLineRasterizationFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLineRasterizationFeatures;

    VkPhysicalDeviceLineRasterizationFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceLineRasterizationProperties
{
    using struct_type = VkPhysicalDeviceLineRasterizationProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLineRasterizationProperties;

    VkPhysicalDeviceLineRasterizationProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineRasterizationLineStateCreateInfo
{
    using struct_type = VkPipelineRasterizationLineStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineRasterizationLineStateCreateInfo;

    VkPipelineRasterizationLineStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVertexAttributeDivisorProperties
{
    using struct_type = VkPhysicalDeviceVertexAttributeDivisorProperties;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVertexAttributeDivisorProperties;

    VkPhysicalDeviceVertexAttributeDivisorProperties* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVertexInputBindingDivisorDescription
{
    using struct_type = VkVertexInputBindingDivisorDescription;
    using api_element = schema::vulkan::api_elements::VkVertexInputBindingDivisorDescription;

    VkVertexInputBindingDivisorDescription* decoded_value{ nullptr };
};

struct Decoded_VkPipelineVertexInputDivisorStateCreateInfo
{
    using struct_type = VkPipelineVertexInputDivisorStateCreateInfo;
    using api_element = schema::vulkan::api_elements::VkPipelineVertexInputDivisorStateCreateInfo;

    VkPipelineVertexInputDivisorStateCreateInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVertexInputBindingDivisorDescription>* pVertexBindingDivisors{ nullptr };
};

struct Decoded_VkPhysicalDeviceVertexAttributeDivisorFeatures
{
    using struct_type = VkPhysicalDeviceVertexAttributeDivisorFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVertexAttributeDivisorFeatures;

    VkPhysicalDeviceVertexAttributeDivisorFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderingAreaInfo
{
    using struct_type = VkRenderingAreaInfo;
    using api_element = schema::vulkan::api_elements::VkRenderingAreaInfo;

    VkRenderingAreaInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkFormat> pColorAttachmentFormats;
};

struct Decoded_VkPhysicalDeviceDynamicRenderingLocalReadFeatures
{
    using struct_type = VkPhysicalDeviceDynamicRenderingLocalReadFeatures;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDynamicRenderingLocalReadFeatures;

    VkPhysicalDeviceDynamicRenderingLocalReadFeatures* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderingAttachmentLocationInfo
{
    using struct_type = VkRenderingAttachmentLocationInfo;
    using api_element = schema::vulkan::api_elements::VkRenderingAttachmentLocationInfo;

    VkRenderingAttachmentLocationInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pColorAttachmentLocations;
};

struct Decoded_VkRenderingInputAttachmentIndexInfo
{
    using struct_type = VkRenderingInputAttachmentIndexInfo;
    using api_element = schema::vulkan::api_elements::VkRenderingInputAttachmentIndexInfo;

    VkRenderingInputAttachmentIndexInfo* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pColorAttachmentInputIndices;
    PointerDecoder<uint32_t> pDepthInputAttachmentIndex;
    PointerDecoder<uint32_t> pStencilInputAttachmentIndex;
};

struct Decoded_VkSurfaceCapabilitiesKHR
{
    using struct_type = VkSurfaceCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkSurfaceCapabilitiesKHR;

    VkSurfaceCapabilitiesKHR* decoded_value{ nullptr };

    Decoded_VkExtent2D* currentExtent{ nullptr };
    Decoded_VkExtent2D* minImageExtent{ nullptr };
    Decoded_VkExtent2D* maxImageExtent{ nullptr };
};

struct Decoded_VkSurfaceFormatKHR
{
    using struct_type = VkSurfaceFormatKHR;
    using api_element = schema::vulkan::api_elements::VkSurfaceFormatKHR;

    VkSurfaceFormatKHR* decoded_value{ nullptr };
};

struct Decoded_VkSwapchainCreateInfoKHR
{
    using struct_type = VkSwapchainCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkSwapchainCreateInfoKHR;

    VkSwapchainCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId surface{ format::kNullHandleId };
    Decoded_VkExtent2D* imageExtent{ nullptr };
    PointerDecoder<uint32_t> pQueueFamilyIndices;
    format::HandleId oldSwapchain{ format::kNullHandleId };
};

struct Decoded_VkPresentInfoKHR
{
    using struct_type = VkPresentInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPresentInfoKHR;

    VkPresentInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkSemaphore> pWaitSemaphores;
    HandlePointerDecoder<VkSwapchainKHR> pSwapchains;
    PointerDecoder<uint32_t> pImageIndices;
    PointerDecoder<VkResult> pResults;
};

struct Decoded_VkImageSwapchainCreateInfoKHR
{
    using struct_type = VkImageSwapchainCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImageSwapchainCreateInfoKHR;

    VkImageSwapchainCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId swapchain{ format::kNullHandleId };
};

struct Decoded_VkBindImageMemorySwapchainInfoKHR
{
    using struct_type = VkBindImageMemorySwapchainInfoKHR;
    using api_element = schema::vulkan::api_elements::VkBindImageMemorySwapchainInfoKHR;

    VkBindImageMemorySwapchainInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId swapchain{ format::kNullHandleId };
};

struct Decoded_VkAcquireNextImageInfoKHR
{
    using struct_type = VkAcquireNextImageInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAcquireNextImageInfoKHR;

    VkAcquireNextImageInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId swapchain{ format::kNullHandleId };
    format::HandleId semaphore{ format::kNullHandleId };
    format::HandleId fence{ format::kNullHandleId };
};

struct Decoded_VkDeviceGroupPresentCapabilitiesKHR
{
    using struct_type = VkDeviceGroupPresentCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceGroupPresentCapabilitiesKHR;

    VkDeviceGroupPresentCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> presentMask;
};

struct Decoded_VkDeviceGroupPresentInfoKHR
{
    using struct_type = VkDeviceGroupPresentInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceGroupPresentInfoKHR;

    VkDeviceGroupPresentInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pDeviceMasks;
};

struct Decoded_VkDeviceGroupSwapchainCreateInfoKHR
{
    using struct_type = VkDeviceGroupSwapchainCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceGroupSwapchainCreateInfoKHR;

    VkDeviceGroupSwapchainCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDisplayModeParametersKHR
{
    using struct_type = VkDisplayModeParametersKHR;
    using api_element = schema::vulkan::api_elements::VkDisplayModeParametersKHR;

    VkDisplayModeParametersKHR* decoded_value{ nullptr };

    Decoded_VkExtent2D* visibleRegion{ nullptr };
};

struct Decoded_VkDisplayModeCreateInfoKHR
{
    using struct_type = VkDisplayModeCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDisplayModeCreateInfoKHR;

    VkDisplayModeCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDisplayModeParametersKHR* parameters{ nullptr };
};

struct Decoded_VkDisplayModePropertiesKHR
{
    using struct_type = VkDisplayModePropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkDisplayModePropertiesKHR;

    VkDisplayModePropertiesKHR* decoded_value{ nullptr };

    format::HandleId displayMode{ format::kNullHandleId };
    Decoded_VkDisplayModeParametersKHR* parameters{ nullptr };
};

struct Decoded_VkDisplayPlaneCapabilitiesKHR
{
    using struct_type = VkDisplayPlaneCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkDisplayPlaneCapabilitiesKHR;

    VkDisplayPlaneCapabilitiesKHR* decoded_value{ nullptr };

    Decoded_VkOffset2D* minSrcPosition{ nullptr };
    Decoded_VkOffset2D* maxSrcPosition{ nullptr };
    Decoded_VkExtent2D* minSrcExtent{ nullptr };
    Decoded_VkExtent2D* maxSrcExtent{ nullptr };
    Decoded_VkOffset2D* minDstPosition{ nullptr };
    Decoded_VkOffset2D* maxDstPosition{ nullptr };
    Decoded_VkExtent2D* minDstExtent{ nullptr };
    Decoded_VkExtent2D* maxDstExtent{ nullptr };
};

struct Decoded_VkDisplayPlanePropertiesKHR
{
    using struct_type = VkDisplayPlanePropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkDisplayPlanePropertiesKHR;

    VkDisplayPlanePropertiesKHR* decoded_value{ nullptr };

    format::HandleId currentDisplay{ format::kNullHandleId };
};

struct Decoded_VkDisplayPropertiesKHR
{
    using struct_type = VkDisplayPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkDisplayPropertiesKHR;

    VkDisplayPropertiesKHR* decoded_value{ nullptr };

    format::HandleId display{ format::kNullHandleId };
    StringDecoder displayName;
    Decoded_VkExtent2D* physicalDimensions{ nullptr };
    Decoded_VkExtent2D* physicalResolution{ nullptr };
};

struct Decoded_VkDisplaySurfaceCreateInfoKHR
{
    using struct_type = VkDisplaySurfaceCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDisplaySurfaceCreateInfoKHR;

    VkDisplaySurfaceCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId displayMode{ format::kNullHandleId };
    Decoded_VkExtent2D* imageExtent{ nullptr };
};

struct Decoded_VkDisplayPresentInfoKHR
{
    using struct_type = VkDisplayPresentInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDisplayPresentInfoKHR;

    VkDisplayPresentInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkRect2D* srcRect{ nullptr };
    Decoded_VkRect2D* dstRect{ nullptr };
};

struct Decoded_VkXlibSurfaceCreateInfoKHR
{
    using struct_type = VkXlibSurfaceCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkXlibSurfaceCreateInfoKHR;

    VkXlibSurfaceCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t dpy{ 0 };
};

struct Decoded_VkXcbSurfaceCreateInfoKHR
{
    using struct_type = VkXcbSurfaceCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkXcbSurfaceCreateInfoKHR;

    VkXcbSurfaceCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t connection{ 0 };
};

struct Decoded_VkWaylandSurfaceCreateInfoKHR
{
    using struct_type = VkWaylandSurfaceCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkWaylandSurfaceCreateInfoKHR;

    VkWaylandSurfaceCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t display{ 0 };
    uint64_t surface{ 0 };
};

struct Decoded_VkAndroidSurfaceCreateInfoKHR
{
    using struct_type = VkAndroidSurfaceCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAndroidSurfaceCreateInfoKHR;

    VkAndroidSurfaceCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t window{ 0 };
};

struct Decoded_VkWin32SurfaceCreateInfoKHR
{
    using struct_type = VkWin32SurfaceCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkWin32SurfaceCreateInfoKHR;

    VkWin32SurfaceCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t hinstance{ 0 };
    uint64_t hwnd{ 0 };
};

struct Decoded_VkQueueFamilyQueryResultStatusPropertiesKHR
{
    using struct_type = VkQueueFamilyQueryResultStatusPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyQueryResultStatusPropertiesKHR;

    VkQueueFamilyQueryResultStatusPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueueFamilyVideoPropertiesKHR
{
    using struct_type = VkQueueFamilyVideoPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyVideoPropertiesKHR;

    VkQueueFamilyVideoPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoProfileInfoKHR
{
    using struct_type = VkVideoProfileInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoProfileInfoKHR;

    VkVideoProfileInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoProfileListInfoKHR
{
    using struct_type = VkVideoProfileListInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoProfileListInfoKHR;

    VkVideoProfileListInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVideoProfileInfoKHR>* pProfiles{ nullptr };
};

struct Decoded_VkVideoCapabilitiesKHR
{
    using struct_type = VkVideoCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoCapabilitiesKHR;

    VkVideoCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* pictureAccessGranularity{ nullptr };
    Decoded_VkExtent2D* minCodedExtent{ nullptr };
    Decoded_VkExtent2D* maxCodedExtent{ nullptr };
    Decoded_VkExtensionProperties* stdHeaderVersion{ nullptr };
};

struct Decoded_VkPhysicalDeviceVideoFormatInfoKHR
{
    using struct_type = VkPhysicalDeviceVideoFormatInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoFormatInfoKHR;

    VkPhysicalDeviceVideoFormatInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoFormatPropertiesKHR
{
    using struct_type = VkVideoFormatPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoFormatPropertiesKHR;

    VkVideoFormatPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkComponentMapping* componentMapping{ nullptr };
};

struct Decoded_VkVideoPictureResourceInfoKHR
{
    using struct_type = VkVideoPictureResourceInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoPictureResourceInfoKHR;

    VkVideoPictureResourceInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkOffset2D* codedOffset{ nullptr };
    Decoded_VkExtent2D* codedExtent{ nullptr };
    format::HandleId imageViewBinding{ format::kNullHandleId };
};

struct Decoded_VkVideoReferenceSlotInfoKHR
{
    using struct_type = VkVideoReferenceSlotInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoReferenceSlotInfoKHR;

    VkVideoReferenceSlotInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVideoPictureResourceInfoKHR>* pPictureResource{ nullptr };
};

struct Decoded_VkVideoSessionMemoryRequirementsKHR
{
    using struct_type = VkVideoSessionMemoryRequirementsKHR;
    using api_element = schema::vulkan::api_elements::VkVideoSessionMemoryRequirementsKHR;

    VkVideoSessionMemoryRequirementsKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkMemoryRequirements* memoryRequirements{ nullptr };
};

struct Decoded_VkBindVideoSessionMemoryInfoKHR
{
    using struct_type = VkBindVideoSessionMemoryInfoKHR;
    using api_element = schema::vulkan::api_elements::VkBindVideoSessionMemoryInfoKHR;

    VkBindVideoSessionMemoryInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkVideoSessionCreateInfoKHR
{
    using struct_type = VkVideoSessionCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoSessionCreateInfoKHR;

    VkVideoSessionCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVideoProfileInfoKHR>* pVideoProfile{ nullptr };
    Decoded_VkExtent2D* maxCodedExtent{ nullptr };
    StructPointerDecoder<Decoded_VkExtensionProperties>* pStdHeaderVersion{ nullptr };
};

struct Decoded_VkVideoSessionParametersCreateInfoKHR
{
    using struct_type = VkVideoSessionParametersCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoSessionParametersCreateInfoKHR;

    VkVideoSessionParametersCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId videoSessionParametersTemplate{ format::kNullHandleId };
    format::HandleId videoSession{ format::kNullHandleId };
};

struct Decoded_VkVideoSessionParametersUpdateInfoKHR
{
    using struct_type = VkVideoSessionParametersUpdateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoSessionParametersUpdateInfoKHR;

    VkVideoSessionParametersUpdateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoBeginCodingInfoKHR
{
    using struct_type = VkVideoBeginCodingInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoBeginCodingInfoKHR;

    VkVideoBeginCodingInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId videoSession{ format::kNullHandleId };
    format::HandleId videoSessionParameters{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkVideoReferenceSlotInfoKHR>* pReferenceSlots{ nullptr };
};

struct Decoded_VkVideoEndCodingInfoKHR
{
    using struct_type = VkVideoEndCodingInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEndCodingInfoKHR;

    VkVideoEndCodingInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoCodingControlInfoKHR
{
    using struct_type = VkVideoCodingControlInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoCodingControlInfoKHR;

    VkVideoCodingControlInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeCapabilitiesKHR
{
    using struct_type = VkVideoDecodeCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeCapabilitiesKHR;

    VkVideoDecodeCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeUsageInfoKHR
{
    using struct_type = VkVideoDecodeUsageInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeUsageInfoKHR;

    VkVideoDecodeUsageInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeInfoKHR
{
    using struct_type = VkVideoDecodeInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeInfoKHR;

    VkVideoDecodeInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcBuffer{ format::kNullHandleId };
    Decoded_VkVideoPictureResourceInfoKHR* dstPictureResource{ nullptr };
    StructPointerDecoder<Decoded_VkVideoReferenceSlotInfoKHR>* pSetupReferenceSlot{ nullptr };
    StructPointerDecoder<Decoded_VkVideoReferenceSlotInfoKHR>* pReferenceSlots{ nullptr };
};

struct Decoded_VkVideoEncodeH264CapabilitiesKHR
{
    using struct_type = VkVideoEncodeH264CapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264CapabilitiesKHR;

    VkVideoEncodeH264CapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeH264QpKHR
{
    using struct_type = VkVideoEncodeH264QpKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264QpKHR;

    VkVideoEncodeH264QpKHR* decoded_value{ nullptr };
};

struct Decoded_VkVideoEncodeH264QualityLevelPropertiesKHR
{
    using struct_type = VkVideoEncodeH264QualityLevelPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264QualityLevelPropertiesKHR;

    VkVideoEncodeH264QualityLevelPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkVideoEncodeH264QpKHR* preferredConstantQp{ nullptr };
};

struct Decoded_VkVideoEncodeH264SessionCreateInfoKHR
{
    using struct_type = VkVideoEncodeH264SessionCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264SessionCreateInfoKHR;

    VkVideoEncodeH264SessionCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeH264SessionParametersAddInfoKHR
{
    using struct_type = VkVideoEncodeH264SessionParametersAddInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264SessionParametersAddInfoKHR;

    VkVideoEncodeH264SessionParametersAddInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoH264SequenceParameterSet>* pStdSPSs{ nullptr };
    StructPointerDecoder<Decoded_StdVideoH264PictureParameterSet>* pStdPPSs{ nullptr };
};

struct Decoded_VkVideoEncodeH264SessionParametersCreateInfoKHR
{
    using struct_type = VkVideoEncodeH264SessionParametersCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264SessionParametersCreateInfoKHR;

    VkVideoEncodeH264SessionParametersCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVideoEncodeH264SessionParametersAddInfoKHR>* pParametersAddInfo{ nullptr };
};

struct Decoded_VkVideoEncodeH264SessionParametersGetInfoKHR
{
    using struct_type = VkVideoEncodeH264SessionParametersGetInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264SessionParametersGetInfoKHR;

    VkVideoEncodeH264SessionParametersGetInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeH264SessionParametersFeedbackInfoKHR
{
    using struct_type = VkVideoEncodeH264SessionParametersFeedbackInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264SessionParametersFeedbackInfoKHR;

    VkVideoEncodeH264SessionParametersFeedbackInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeH264NaluSliceInfoKHR
{
    using struct_type = VkVideoEncodeH264NaluSliceInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264NaluSliceInfoKHR;

    VkVideoEncodeH264NaluSliceInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeH264SliceHeader>* pStdSliceHeader{ nullptr };
};

struct Decoded_VkVideoEncodeH264PictureInfoKHR
{
    using struct_type = VkVideoEncodeH264PictureInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264PictureInfoKHR;

    VkVideoEncodeH264PictureInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVideoEncodeH264NaluSliceInfoKHR>* pNaluSliceEntries{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeH264PictureInfo>* pStdPictureInfo{ nullptr };
};

struct Decoded_VkVideoEncodeH264DpbSlotInfoKHR
{
    using struct_type = VkVideoEncodeH264DpbSlotInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264DpbSlotInfoKHR;

    VkVideoEncodeH264DpbSlotInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeH264ReferenceInfo>* pStdReferenceInfo{ nullptr };
};

struct Decoded_VkVideoEncodeH264ProfileInfoKHR
{
    using struct_type = VkVideoEncodeH264ProfileInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264ProfileInfoKHR;

    VkVideoEncodeH264ProfileInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeH264RateControlInfoKHR
{
    using struct_type = VkVideoEncodeH264RateControlInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264RateControlInfoKHR;

    VkVideoEncodeH264RateControlInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeH264FrameSizeKHR
{
    using struct_type = VkVideoEncodeH264FrameSizeKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264FrameSizeKHR;

    VkVideoEncodeH264FrameSizeKHR* decoded_value{ nullptr };
};

struct Decoded_VkVideoEncodeH264RateControlLayerInfoKHR
{
    using struct_type = VkVideoEncodeH264RateControlLayerInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264RateControlLayerInfoKHR;

    VkVideoEncodeH264RateControlLayerInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkVideoEncodeH264QpKHR* minQp{ nullptr };
    Decoded_VkVideoEncodeH264QpKHR* maxQp{ nullptr };
    Decoded_VkVideoEncodeH264FrameSizeKHR* maxFrameSize{ nullptr };
};

struct Decoded_VkVideoEncodeH264GopRemainingFrameInfoKHR
{
    using struct_type = VkVideoEncodeH264GopRemainingFrameInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264GopRemainingFrameInfoKHR;

    VkVideoEncodeH264GopRemainingFrameInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeH264ProfileInfoKHR
{
    using struct_type = VkVideoDecodeH264ProfileInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeH264ProfileInfoKHR;

    VkVideoDecodeH264ProfileInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeH264CapabilitiesKHR
{
    using struct_type = VkVideoDecodeH264CapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeH264CapabilitiesKHR;

    VkVideoDecodeH264CapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkOffset2D* fieldOffsetGranularity{ nullptr };
};

struct Decoded_VkVideoDecodeH264SessionParametersAddInfoKHR
{
    using struct_type = VkVideoDecodeH264SessionParametersAddInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeH264SessionParametersAddInfoKHR;

    VkVideoDecodeH264SessionParametersAddInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoH264SequenceParameterSet>* pStdSPSs{ nullptr };
    StructPointerDecoder<Decoded_StdVideoH264PictureParameterSet>* pStdPPSs{ nullptr };
};

struct Decoded_VkVideoDecodeH264SessionParametersCreateInfoKHR
{
    using struct_type = VkVideoDecodeH264SessionParametersCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeH264SessionParametersCreateInfoKHR;

    VkVideoDecodeH264SessionParametersCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVideoDecodeH264SessionParametersAddInfoKHR>* pParametersAddInfo{ nullptr };
};

struct Decoded_VkVideoDecodeH264PictureInfoKHR
{
    using struct_type = VkVideoDecodeH264PictureInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeH264PictureInfoKHR;

    VkVideoDecodeH264PictureInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoDecodeH264PictureInfo>* pStdPictureInfo{ nullptr };
    PointerDecoder<uint32_t> pSliceOffsets;
};

struct Decoded_VkVideoDecodeH264DpbSlotInfoKHR
{
    using struct_type = VkVideoDecodeH264DpbSlotInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeH264DpbSlotInfoKHR;

    VkVideoDecodeH264DpbSlotInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoDecodeH264ReferenceInfo>* pStdReferenceInfo{ nullptr };
};

struct Decoded_VkImportMemoryWin32HandleInfoKHR
{
    using struct_type = VkImportMemoryWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImportMemoryWin32HandleInfoKHR;

    VkImportMemoryWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t handle{ 0 };
    WStringDecoder name;
};

struct Decoded_VkExportMemoryWin32HandleInfoKHR
{
    using struct_type = VkExportMemoryWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkExportMemoryWin32HandleInfoKHR;

    VkExportMemoryWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_SECURITY_ATTRIBUTES>* pAttributes{ nullptr };
    WStringDecoder name;
};

struct Decoded_VkMemoryWin32HandlePropertiesKHR
{
    using struct_type = VkMemoryWin32HandlePropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkMemoryWin32HandlePropertiesKHR;

    VkMemoryWin32HandlePropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryGetWin32HandleInfoKHR
{
    using struct_type = VkMemoryGetWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkMemoryGetWin32HandleInfoKHR;

    VkMemoryGetWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkImportMemoryFdInfoKHR
{
    using struct_type = VkImportMemoryFdInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImportMemoryFdInfoKHR;

    VkImportMemoryFdInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryFdPropertiesKHR
{
    using struct_type = VkMemoryFdPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkMemoryFdPropertiesKHR;

    VkMemoryFdPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryGetFdInfoKHR
{
    using struct_type = VkMemoryGetFdInfoKHR;
    using api_element = schema::vulkan::api_elements::VkMemoryGetFdInfoKHR;

    VkMemoryGetFdInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkWin32KeyedMutexAcquireReleaseInfoKHR
{
    using struct_type = VkWin32KeyedMutexAcquireReleaseInfoKHR;
    using api_element = schema::vulkan::api_elements::VkWin32KeyedMutexAcquireReleaseInfoKHR;

    VkWin32KeyedMutexAcquireReleaseInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkDeviceMemory> pAcquireSyncs;
    PointerDecoder<uint64_t> pAcquireKeys;
    PointerDecoder<uint32_t> pAcquireTimeouts;
    HandlePointerDecoder<VkDeviceMemory> pReleaseSyncs;
    PointerDecoder<uint64_t> pReleaseKeys;
};

struct Decoded_VkImportSemaphoreWin32HandleInfoKHR
{
    using struct_type = VkImportSemaphoreWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImportSemaphoreWin32HandleInfoKHR;

    VkImportSemaphoreWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId semaphore{ format::kNullHandleId };
    uint64_t handle{ 0 };
    WStringDecoder name;
};

struct Decoded_VkExportSemaphoreWin32HandleInfoKHR
{
    using struct_type = VkExportSemaphoreWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkExportSemaphoreWin32HandleInfoKHR;

    VkExportSemaphoreWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_SECURITY_ATTRIBUTES>* pAttributes{ nullptr };
    WStringDecoder name;
};

struct Decoded_VkD3D12FenceSubmitInfoKHR
{
    using struct_type = VkD3D12FenceSubmitInfoKHR;
    using api_element = schema::vulkan::api_elements::VkD3D12FenceSubmitInfoKHR;

    VkD3D12FenceSubmitInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint64_t> pWaitSemaphoreValues;
    PointerDecoder<uint64_t> pSignalSemaphoreValues;
};

struct Decoded_VkSemaphoreGetWin32HandleInfoKHR
{
    using struct_type = VkSemaphoreGetWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkSemaphoreGetWin32HandleInfoKHR;

    VkSemaphoreGetWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId semaphore{ format::kNullHandleId };
};

struct Decoded_VkImportSemaphoreFdInfoKHR
{
    using struct_type = VkImportSemaphoreFdInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImportSemaphoreFdInfoKHR;

    VkImportSemaphoreFdInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId semaphore{ format::kNullHandleId };
};

struct Decoded_VkSemaphoreGetFdInfoKHR
{
    using struct_type = VkSemaphoreGetFdInfoKHR;
    using api_element = schema::vulkan::api_elements::VkSemaphoreGetFdInfoKHR;

    VkSemaphoreGetFdInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId semaphore{ format::kNullHandleId };
};

struct Decoded_VkRectLayerKHR
{
    using struct_type = VkRectLayerKHR;
    using api_element = schema::vulkan::api_elements::VkRectLayerKHR;

    VkRectLayerKHR* decoded_value{ nullptr };

    Decoded_VkOffset2D* offset{ nullptr };
    Decoded_VkExtent2D* extent{ nullptr };
};

struct Decoded_VkPresentRegionKHR
{
    using struct_type = VkPresentRegionKHR;
    using api_element = schema::vulkan::api_elements::VkPresentRegionKHR;

    VkPresentRegionKHR* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkRectLayerKHR>* pRectangles{ nullptr };
};

struct Decoded_VkPresentRegionsKHR
{
    using struct_type = VkPresentRegionsKHR;
    using api_element = schema::vulkan::api_elements::VkPresentRegionsKHR;

    VkPresentRegionsKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPresentRegionKHR>* pRegions{ nullptr };
};

struct Decoded_VkSharedPresentSurfaceCapabilitiesKHR
{
    using struct_type = VkSharedPresentSurfaceCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkSharedPresentSurfaceCapabilitiesKHR;

    VkSharedPresentSurfaceCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImportFenceWin32HandleInfoKHR
{
    using struct_type = VkImportFenceWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImportFenceWin32HandleInfoKHR;

    VkImportFenceWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId fence{ format::kNullHandleId };
    uint64_t handle{ 0 };
    WStringDecoder name;
};

struct Decoded_VkExportFenceWin32HandleInfoKHR
{
    using struct_type = VkExportFenceWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkExportFenceWin32HandleInfoKHR;

    VkExportFenceWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_SECURITY_ATTRIBUTES>* pAttributes{ nullptr };
    WStringDecoder name;
};

struct Decoded_VkFenceGetWin32HandleInfoKHR
{
    using struct_type = VkFenceGetWin32HandleInfoKHR;
    using api_element = schema::vulkan::api_elements::VkFenceGetWin32HandleInfoKHR;

    VkFenceGetWin32HandleInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId fence{ format::kNullHandleId };
};

struct Decoded_VkImportFenceFdInfoKHR
{
    using struct_type = VkImportFenceFdInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImportFenceFdInfoKHR;

    VkImportFenceFdInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId fence{ format::kNullHandleId };
};

struct Decoded_VkFenceGetFdInfoKHR
{
    using struct_type = VkFenceGetFdInfoKHR;
    using api_element = schema::vulkan::api_elements::VkFenceGetFdInfoKHR;

    VkFenceGetFdInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId fence{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDevicePerformanceQueryFeaturesKHR
{
    using struct_type = VkPhysicalDevicePerformanceQueryFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePerformanceQueryFeaturesKHR;

    VkPhysicalDevicePerformanceQueryFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePerformanceQueryPropertiesKHR
{
    using struct_type = VkPhysicalDevicePerformanceQueryPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePerformanceQueryPropertiesKHR;

    VkPhysicalDevicePerformanceQueryPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerformanceCounterKHR
{
    using struct_type = VkPerformanceCounterKHR;
    using api_element = schema::vulkan::api_elements::VkPerformanceCounterKHR;

    VkPerformanceCounterKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> uuid;
};

struct Decoded_VkPerformanceCounterDescriptionKHR
{
    using struct_type = VkPerformanceCounterDescriptionKHR;
    using api_element = schema::vulkan::api_elements::VkPerformanceCounterDescriptionKHR;

    VkPerformanceCounterDescriptionKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder name;
    StringDecoder category;
    StringDecoder description;
};

struct Decoded_VkQueryPoolPerformanceCreateInfoKHR
{
    using struct_type = VkQueryPoolPerformanceCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkQueryPoolPerformanceCreateInfoKHR;

    VkQueryPoolPerformanceCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pCounterIndices;
};

struct Decoded_VkAcquireProfilingLockInfoKHR
{
    using struct_type = VkAcquireProfilingLockInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAcquireProfilingLockInfoKHR;

    VkAcquireProfilingLockInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerformanceQuerySubmitInfoKHR
{
    using struct_type = VkPerformanceQuerySubmitInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPerformanceQuerySubmitInfoKHR;

    VkPerformanceQuerySubmitInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceSurfaceInfo2KHR
{
    using struct_type = VkPhysicalDeviceSurfaceInfo2KHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSurfaceInfo2KHR;

    VkPhysicalDeviceSurfaceInfo2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId surface{ format::kNullHandleId };
};

struct Decoded_VkSurfaceCapabilities2KHR
{
    using struct_type = VkSurfaceCapabilities2KHR;
    using api_element = schema::vulkan::api_elements::VkSurfaceCapabilities2KHR;

    VkSurfaceCapabilities2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkSurfaceCapabilitiesKHR* surfaceCapabilities{ nullptr };
};

struct Decoded_VkSurfaceFormat2KHR
{
    using struct_type = VkSurfaceFormat2KHR;
    using api_element = schema::vulkan::api_elements::VkSurfaceFormat2KHR;

    VkSurfaceFormat2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkSurfaceFormatKHR* surfaceFormat{ nullptr };
};

struct Decoded_VkDisplayProperties2KHR
{
    using struct_type = VkDisplayProperties2KHR;
    using api_element = schema::vulkan::api_elements::VkDisplayProperties2KHR;

    VkDisplayProperties2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDisplayPropertiesKHR* displayProperties{ nullptr };
};

struct Decoded_VkDisplayPlaneProperties2KHR
{
    using struct_type = VkDisplayPlaneProperties2KHR;
    using api_element = schema::vulkan::api_elements::VkDisplayPlaneProperties2KHR;

    VkDisplayPlaneProperties2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDisplayPlanePropertiesKHR* displayPlaneProperties{ nullptr };
};

struct Decoded_VkDisplayModeProperties2KHR
{
    using struct_type = VkDisplayModeProperties2KHR;
    using api_element = schema::vulkan::api_elements::VkDisplayModeProperties2KHR;

    VkDisplayModeProperties2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDisplayModePropertiesKHR* displayModeProperties{ nullptr };
};

struct Decoded_VkDisplayPlaneInfo2KHR
{
    using struct_type = VkDisplayPlaneInfo2KHR;
    using api_element = schema::vulkan::api_elements::VkDisplayPlaneInfo2KHR;

    VkDisplayPlaneInfo2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId mode{ format::kNullHandleId };
};

struct Decoded_VkDisplayPlaneCapabilities2KHR
{
    using struct_type = VkDisplayPlaneCapabilities2KHR;
    using api_element = schema::vulkan::api_elements::VkDisplayPlaneCapabilities2KHR;

    VkDisplayPlaneCapabilities2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDisplayPlaneCapabilitiesKHR* capabilities{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderBfloat16FeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderBfloat16FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderBfloat16FeaturesKHR;

    VkPhysicalDeviceShaderBfloat16FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePortabilitySubsetFeaturesKHR
{
    using struct_type = VkPhysicalDevicePortabilitySubsetFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePortabilitySubsetFeaturesKHR;

    VkPhysicalDevicePortabilitySubsetFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePortabilitySubsetPropertiesKHR
{
    using struct_type = VkPhysicalDevicePortabilitySubsetPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePortabilitySubsetPropertiesKHR;

    VkPhysicalDevicePortabilitySubsetPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderClockFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderClockFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderClockFeaturesKHR;

    VkPhysicalDeviceShaderClockFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkFragmentShadingRateAttachmentInfoKHR
{
    using struct_type = VkFragmentShadingRateAttachmentInfoKHR;
    using api_element = schema::vulkan::api_elements::VkFragmentShadingRateAttachmentInfoKHR;

    VkFragmentShadingRateAttachmentInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentReference2>* pFragmentShadingRateAttachment{ nullptr };
    Decoded_VkExtent2D* shadingRateAttachmentTexelSize{ nullptr };
};

struct Decoded_VkPipelineFragmentShadingRateStateCreateInfoKHR
{
    using struct_type = VkPipelineFragmentShadingRateStateCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineFragmentShadingRateStateCreateInfoKHR;

    VkPipelineFragmentShadingRateStateCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* fragmentSize{ nullptr };
    PointerDecoder<VkFragmentShadingRateCombinerOpKHR> combinerOps;
};

struct Decoded_VkPhysicalDeviceFragmentShadingRateFeaturesKHR
{
    using struct_type = VkPhysicalDeviceFragmentShadingRateFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentShadingRateFeaturesKHR;

    VkPhysicalDeviceFragmentShadingRateFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentShadingRatePropertiesKHR
{
    using struct_type = VkPhysicalDeviceFragmentShadingRatePropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentShadingRatePropertiesKHR;

    VkPhysicalDeviceFragmentShadingRatePropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* minFragmentShadingRateAttachmentTexelSize{ nullptr };
    Decoded_VkExtent2D* maxFragmentShadingRateAttachmentTexelSize{ nullptr };
    Decoded_VkExtent2D* maxFragmentSize{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentShadingRateKHR
{
    using struct_type = VkPhysicalDeviceFragmentShadingRateKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentShadingRateKHR;

    VkPhysicalDeviceFragmentShadingRateKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* fragmentSize{ nullptr };
};

struct Decoded_VkRenderingFragmentShadingRateAttachmentInfoKHR
{
    using struct_type = VkRenderingFragmentShadingRateAttachmentInfoKHR;
    using api_element = schema::vulkan::api_elements::VkRenderingFragmentShadingRateAttachmentInfoKHR;

    VkRenderingFragmentShadingRateAttachmentInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId imageView{ format::kNullHandleId };
    Decoded_VkExtent2D* shadingRateAttachmentTexelSize{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderConstantDataFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderConstantDataFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderConstantDataFeaturesKHR;

    VkPhysicalDeviceShaderConstantDataFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderAbortFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderAbortFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderAbortFeaturesKHR;

    VkPhysicalDeviceShaderAbortFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceFaultShaderAbortMessageInfoKHR
{
    using struct_type = VkDeviceFaultShaderAbortMessageInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceFaultShaderAbortMessageInfoKHR;

    VkDeviceFaultShaderAbortMessageInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pMessageData;
};

struct Decoded_VkPhysicalDeviceShaderAbortPropertiesKHR
{
    using struct_type = VkPhysicalDeviceShaderAbortPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderAbortPropertiesKHR;

    VkPhysicalDeviceShaderAbortPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderQuadControlFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderQuadControlFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderQuadControlFeaturesKHR;

    VkPhysicalDeviceShaderQuadControlFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSurfaceProtectedCapabilitiesKHR
{
    using struct_type = VkSurfaceProtectedCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkSurfaceProtectedCapabilitiesKHR;

    VkSurfaceProtectedCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePresentWaitFeaturesKHR
{
    using struct_type = VkPhysicalDevicePresentWaitFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePresentWaitFeaturesKHR;

    VkPhysicalDevicePresentWaitFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR
{
    using struct_type = VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR;

    VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineInfoKHR
{
    using struct_type = VkPipelineInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineInfoKHR;

    VkPipelineInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
};

struct Decoded_VkPipelineExecutablePropertiesKHR
{
    using struct_type = VkPipelineExecutablePropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineExecutablePropertiesKHR;

    VkPipelineExecutablePropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder name;
    StringDecoder description;
};

struct Decoded_VkPipelineExecutableInfoKHR
{
    using struct_type = VkPipelineExecutableInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineExecutableInfoKHR;

    VkPipelineExecutableInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
};

struct Decoded_VkPipelineExecutableStatisticKHR
{
    using struct_type = VkPipelineExecutableStatisticKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineExecutableStatisticKHR;

    VkPipelineExecutableStatisticKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder name;
    StringDecoder description;
    Decoded_VkPipelineExecutableStatisticValueKHR* value{ nullptr };
};

struct Decoded_VkPipelineExecutableInternalRepresentationKHR
{
    using struct_type = VkPipelineExecutableInternalRepresentationKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineExecutableInternalRepresentationKHR;

    VkPipelineExecutableInternalRepresentationKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder name;
    StringDecoder description;
    PointerDecoder<uint8_t> pData;
};

struct Decoded_VkPipelineLibraryCreateInfoKHR
{
    using struct_type = VkPipelineLibraryCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineLibraryCreateInfoKHR;

    VkPipelineLibraryCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkPipeline> pLibraries;
};

struct Decoded_VkPresentIdKHR
{
    using struct_type = VkPresentIdKHR;
    using api_element = schema::vulkan::api_elements::VkPresentIdKHR;

    VkPresentIdKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint64_t> pPresentIds;
};

struct Decoded_VkPhysicalDevicePresentIdFeaturesKHR
{
    using struct_type = VkPhysicalDevicePresentIdFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePresentIdFeaturesKHR;

    VkPhysicalDevicePresentIdFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeInfoKHR
{
    using struct_type = VkVideoEncodeInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeInfoKHR;

    VkVideoEncodeInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId dstBuffer{ format::kNullHandleId };
    Decoded_VkVideoPictureResourceInfoKHR* srcPictureResource{ nullptr };
    StructPointerDecoder<Decoded_VkVideoReferenceSlotInfoKHR>* pSetupReferenceSlot{ nullptr };
    StructPointerDecoder<Decoded_VkVideoReferenceSlotInfoKHR>* pReferenceSlots{ nullptr };
};

struct Decoded_VkVideoEncodeCapabilitiesKHR
{
    using struct_type = VkVideoEncodeCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeCapabilitiesKHR;

    VkVideoEncodeCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* encodeInputPictureGranularity{ nullptr };
};

struct Decoded_VkQueryPoolVideoEncodeFeedbackCreateInfoKHR
{
    using struct_type = VkQueryPoolVideoEncodeFeedbackCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkQueryPoolVideoEncodeFeedbackCreateInfoKHR;

    VkQueryPoolVideoEncodeFeedbackCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeUsageInfoKHR
{
    using struct_type = VkVideoEncodeUsageInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeUsageInfoKHR;

    VkVideoEncodeUsageInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeRateControlLayerInfoKHR
{
    using struct_type = VkVideoEncodeRateControlLayerInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeRateControlLayerInfoKHR;

    VkVideoEncodeRateControlLayerInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeRateControlInfoKHR
{
    using struct_type = VkVideoEncodeRateControlInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeRateControlInfoKHR;

    VkVideoEncodeRateControlInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVideoEncodeRateControlLayerInfoKHR>* pLayers{ nullptr };
};

struct Decoded_VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR
{
    using struct_type = VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR;

    VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkVideoProfileInfoKHR>* pVideoProfile{ nullptr };
};

struct Decoded_VkVideoEncodeQualityLevelPropertiesKHR
{
    using struct_type = VkVideoEncodeQualityLevelPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeQualityLevelPropertiesKHR;

    VkVideoEncodeQualityLevelPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeQualityLevelInfoKHR
{
    using struct_type = VkVideoEncodeQualityLevelInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeQualityLevelInfoKHR;

    VkVideoEncodeQualityLevelInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeSessionParametersGetInfoKHR
{
    using struct_type = VkVideoEncodeSessionParametersGetInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeSessionParametersGetInfoKHR;

    VkVideoEncodeSessionParametersGetInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId videoSessionParameters{ format::kNullHandleId };
};

struct Decoded_VkVideoEncodeSessionParametersFeedbackInfoKHR
{
    using struct_type = VkVideoEncodeSessionParametersFeedbackInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeSessionParametersFeedbackInfoKHR;

    VkVideoEncodeSessionParametersFeedbackInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceAddressRangeKHR
{
    using struct_type = VkDeviceAddressRangeKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceAddressRangeKHR;

    VkDeviceAddressRangeKHR* decoded_value{ nullptr };
};

struct Decoded_VkStridedDeviceAddressRangeKHR
{
    using struct_type = VkStridedDeviceAddressRangeKHR;
    using api_element = schema::vulkan::api_elements::VkStridedDeviceAddressRangeKHR;

    VkStridedDeviceAddressRangeKHR* decoded_value{ nullptr };
};

struct Decoded_VkDeviceMemoryCopyKHR
{
    using struct_type = VkDeviceMemoryCopyKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceMemoryCopyKHR;

    VkDeviceMemoryCopyKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* srcRange{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* dstRange{ nullptr };
};

struct Decoded_VkCopyDeviceMemoryInfoKHR
{
    using struct_type = VkCopyDeviceMemoryInfoKHR;
    using api_element = schema::vulkan::api_elements::VkCopyDeviceMemoryInfoKHR;

    VkCopyDeviceMemoryInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDeviceMemoryCopyKHR>* pRegions{ nullptr };
};

struct Decoded_VkDeviceMemoryImageCopyKHR
{
    using struct_type = VkDeviceMemoryImageCopyKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceMemoryImageCopyKHR;

    VkDeviceMemoryImageCopyKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* addressRange{ nullptr };
    Decoded_VkImageSubresourceLayers* imageSubresource{ nullptr };
    Decoded_VkOffset3D* imageOffset{ nullptr };
    Decoded_VkExtent3D* imageExtent{ nullptr };
};

struct Decoded_VkCopyDeviceMemoryImageInfoKHR
{
    using struct_type = VkCopyDeviceMemoryImageInfoKHR;
    using api_element = schema::vulkan::api_elements::VkCopyDeviceMemoryImageInfoKHR;

    VkCopyDeviceMemoryImageInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkDeviceMemoryImageCopyKHR>* pRegions{ nullptr };
};

struct Decoded_VkMemoryRangeBarrierKHR
{
    using struct_type = VkMemoryRangeBarrierKHR;
    using api_element = schema::vulkan::api_elements::VkMemoryRangeBarrierKHR;

    VkMemoryRangeBarrierKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkMemoryRangeBarriersInfoKHR
{
    using struct_type = VkMemoryRangeBarriersInfoKHR;
    using api_element = schema::vulkan::api_elements::VkMemoryRangeBarriersInfoKHR;

    VkMemoryRangeBarriersInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkMemoryRangeBarrierKHR>* pMemoryRangeBarriers{ nullptr };
};

struct Decoded_VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR
{
    using struct_type = VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR;

    VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBindIndexBuffer3InfoKHR
{
    using struct_type = VkBindIndexBuffer3InfoKHR;
    using api_element = schema::vulkan::api_elements::VkBindIndexBuffer3InfoKHR;

    VkBindIndexBuffer3InfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkBindVertexBuffer3InfoKHR
{
    using struct_type = VkBindVertexBuffer3InfoKHR;
    using api_element = schema::vulkan::api_elements::VkBindVertexBuffer3InfoKHR;

    VkBindVertexBuffer3InfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkStridedDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkDrawIndirect2InfoKHR
{
    using struct_type = VkDrawIndirect2InfoKHR;
    using api_element = schema::vulkan::api_elements::VkDrawIndirect2InfoKHR;

    VkDrawIndirect2InfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkStridedDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkDrawIndirectCount2InfoKHR
{
    using struct_type = VkDrawIndirectCount2InfoKHR;
    using api_element = schema::vulkan::api_elements::VkDrawIndirectCount2InfoKHR;

    VkDrawIndirectCount2InfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkStridedDeviceAddressRangeKHR* addressRange{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* countAddressRange{ nullptr };
};

struct Decoded_VkDispatchIndirect2InfoKHR
{
    using struct_type = VkDispatchIndirect2InfoKHR;
    using api_element = schema::vulkan::api_elements::VkDispatchIndirect2InfoKHR;

    VkDispatchIndirect2InfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkConditionalRenderingBeginInfo2EXT
{
    using struct_type = VkConditionalRenderingBeginInfo2EXT;
    using api_element = schema::vulkan::api_elements::VkConditionalRenderingBeginInfo2EXT;

    VkConditionalRenderingBeginInfo2EXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkBindTransformFeedbackBuffer2InfoEXT
{
    using struct_type = VkBindTransformFeedbackBuffer2InfoEXT;
    using api_element = schema::vulkan::api_elements::VkBindTransformFeedbackBuffer2InfoEXT;

    VkBindTransformFeedbackBuffer2InfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkMemoryMarkerInfoAMD
{
    using struct_type = VkMemoryMarkerInfoAMD;
    using api_element = schema::vulkan::api_elements::VkMemoryMarkerInfoAMD;

    VkMemoryMarkerInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* dstRange{ nullptr };
};

struct Decoded_VkAccelerationStructureCreateInfo2KHR
{
    using struct_type = VkAccelerationStructureCreateInfo2KHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureCreateInfo2KHR;

    VkAccelerationStructureCreateInfo2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR
{
    using struct_type = VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR;

    VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR
{
    using struct_type = VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR;

    VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR;

    VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR
{
    using struct_type = VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR;

    VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR
{
    using struct_type = VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR;

    VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTraceRaysIndirectCommand2KHR
{
    using struct_type = VkTraceRaysIndirectCommand2KHR;
    using api_element = schema::vulkan::api_elements::VkTraceRaysIndirectCommand2KHR;

    VkTraceRaysIndirectCommand2KHR* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderUntypedPointersFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderUntypedPointersFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderUntypedPointersFeaturesKHR;

    VkPhysicalDeviceShaderUntypedPointersFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR;

    VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSurfaceCapabilitiesPresentId2KHR
{
    using struct_type = VkSurfaceCapabilitiesPresentId2KHR;
    using api_element = schema::vulkan::api_elements::VkSurfaceCapabilitiesPresentId2KHR;

    VkSurfaceCapabilitiesPresentId2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPresentId2KHR
{
    using struct_type = VkPresentId2KHR;
    using api_element = schema::vulkan::api_elements::VkPresentId2KHR;

    VkPresentId2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint64_t> pPresentIds;
};

struct Decoded_VkPhysicalDevicePresentId2FeaturesKHR
{
    using struct_type = VkPhysicalDevicePresentId2FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePresentId2FeaturesKHR;

    VkPhysicalDevicePresentId2FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSurfaceCapabilitiesPresentWait2KHR
{
    using struct_type = VkSurfaceCapabilitiesPresentWait2KHR;
    using api_element = schema::vulkan::api_elements::VkSurfaceCapabilitiesPresentWait2KHR;

    VkSurfaceCapabilitiesPresentWait2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePresentWait2FeaturesKHR
{
    using struct_type = VkPhysicalDevicePresentWait2FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePresentWait2FeaturesKHR;

    VkPhysicalDevicePresentWait2FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPresentWait2InfoKHR
{
    using struct_type = VkPresentWait2InfoKHR;
    using api_element = schema::vulkan::api_elements::VkPresentWait2InfoKHR;

    VkPresentWait2InfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR
{
    using struct_type = VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR;

    VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineBinaryFeaturesKHR
{
    using struct_type = VkPhysicalDevicePipelineBinaryFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineBinaryFeaturesKHR;

    VkPhysicalDevicePipelineBinaryFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineBinaryPropertiesKHR
{
    using struct_type = VkPhysicalDevicePipelineBinaryPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineBinaryPropertiesKHR;

    VkPhysicalDevicePipelineBinaryPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDevicePipelineBinaryInternalCacheControlKHR
{
    using struct_type = VkDevicePipelineBinaryInternalCacheControlKHR;
    using api_element = schema::vulkan::api_elements::VkDevicePipelineBinaryInternalCacheControlKHR;

    VkDevicePipelineBinaryInternalCacheControlKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineBinaryKeyKHR
{
    using struct_type = VkPipelineBinaryKeyKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineBinaryKeyKHR;

    VkPipelineBinaryKeyKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> key;
};

struct Decoded_VkPipelineBinaryDataKHR
{
    using struct_type = VkPipelineBinaryDataKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineBinaryDataKHR;

    VkPipelineBinaryDataKHR* decoded_value{ nullptr };

    PointerDecoder<uint8_t> pData;
};

struct Decoded_VkPipelineBinaryKeysAndDataKHR
{
    using struct_type = VkPipelineBinaryKeysAndDataKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineBinaryKeysAndDataKHR;

    VkPipelineBinaryKeysAndDataKHR* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkPipelineBinaryKeyKHR>* pPipelineBinaryKeys{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineBinaryDataKHR>* pPipelineBinaryData{ nullptr };
};

struct Decoded_VkPipelineCreateInfoKHR
{
    using struct_type = VkPipelineCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineCreateInfoKHR;

    VkPipelineCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineBinaryCreateInfoKHR
{
    using struct_type = VkPipelineBinaryCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineBinaryCreateInfoKHR;

    VkPipelineBinaryCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineBinaryKeysAndDataKHR>* pKeysAndDataInfo{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkPipelineCreateInfoKHR>* pPipelineCreateInfo{ nullptr };
};

struct Decoded_VkPipelineBinaryInfoKHR
{
    using struct_type = VkPipelineBinaryInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineBinaryInfoKHR;

    VkPipelineBinaryInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkPipelineBinaryKHR> pPipelineBinaries;
};

struct Decoded_VkReleaseCapturedPipelineDataInfoKHR
{
    using struct_type = VkReleaseCapturedPipelineDataInfoKHR;
    using api_element = schema::vulkan::api_elements::VkReleaseCapturedPipelineDataInfoKHR;

    VkReleaseCapturedPipelineDataInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
};

struct Decoded_VkPipelineBinaryDataInfoKHR
{
    using struct_type = VkPipelineBinaryDataInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineBinaryDataInfoKHR;

    VkPipelineBinaryDataInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipelineBinary{ format::kNullHandleId };
};

struct Decoded_VkPipelineBinaryHandlesInfoKHR
{
    using struct_type = VkPipelineBinaryHandlesInfoKHR;
    using api_element = schema::vulkan::api_elements::VkPipelineBinaryHandlesInfoKHR;

    VkPipelineBinaryHandlesInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkPipelineBinaryKHR> pPipelineBinaries;
};

struct Decoded_VkSurfacePresentModeKHR
{
    using struct_type = VkSurfacePresentModeKHR;
    using api_element = schema::vulkan::api_elements::VkSurfacePresentModeKHR;

    VkSurfacePresentModeKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSurfacePresentScalingCapabilitiesKHR
{
    using struct_type = VkSurfacePresentScalingCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkSurfacePresentScalingCapabilitiesKHR;

    VkSurfacePresentScalingCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* minScaledImageExtent{ nullptr };
    Decoded_VkExtent2D* maxScaledImageExtent{ nullptr };
};

struct Decoded_VkSurfacePresentModeCompatibilityKHR
{
    using struct_type = VkSurfacePresentModeCompatibilityKHR;
    using api_element = schema::vulkan::api_elements::VkSurfacePresentModeCompatibilityKHR;

    VkSurfacePresentModeCompatibilityKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkPresentModeKHR> pPresentModes;
};

struct Decoded_VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR
{
    using struct_type = VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR;

    VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSwapchainPresentFenceInfoKHR
{
    using struct_type = VkSwapchainPresentFenceInfoKHR;
    using api_element = schema::vulkan::api_elements::VkSwapchainPresentFenceInfoKHR;

    VkSwapchainPresentFenceInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkFence> pFences;
};

struct Decoded_VkSwapchainPresentModesCreateInfoKHR
{
    using struct_type = VkSwapchainPresentModesCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkSwapchainPresentModesCreateInfoKHR;

    VkSwapchainPresentModesCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkPresentModeKHR> pPresentModes;
};

struct Decoded_VkSwapchainPresentModeInfoKHR
{
    using struct_type = VkSwapchainPresentModeInfoKHR;
    using api_element = schema::vulkan::api_elements::VkSwapchainPresentModeInfoKHR;

    VkSwapchainPresentModeInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkPresentModeKHR> pPresentModes;
};

struct Decoded_VkSwapchainPresentScalingCreateInfoKHR
{
    using struct_type = VkSwapchainPresentScalingCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkSwapchainPresentScalingCreateInfoKHR;

    VkSwapchainPresentScalingCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkReleaseSwapchainImagesInfoKHR
{
    using struct_type = VkReleaseSwapchainImagesInfoKHR;
    using api_element = schema::vulkan::api_elements::VkReleaseSwapchainImagesInfoKHR;

    VkReleaseSwapchainImagesInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId swapchain{ format::kNullHandleId };
    PointerDecoder<uint32_t> pImageIndices;
};

struct Decoded_VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR
{
    using struct_type = VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR;

    VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCooperativeMatrixPropertiesKHR
{
    using struct_type = VkCooperativeMatrixPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkCooperativeMatrixPropertiesKHR;

    VkCooperativeMatrixPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixFeaturesKHR
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixFeaturesKHR;

    VkPhysicalDeviceCooperativeMatrixFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixPropertiesKHR
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixPropertiesKHR;

    VkPhysicalDeviceCooperativeMatrixPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR
{
    using struct_type = VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR;

    VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR
{
    using struct_type = VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR;

    VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeAV1ProfileInfoKHR
{
    using struct_type = VkVideoDecodeAV1ProfileInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeAV1ProfileInfoKHR;

    VkVideoDecodeAV1ProfileInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeAV1CapabilitiesKHR
{
    using struct_type = VkVideoDecodeAV1CapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeAV1CapabilitiesKHR;

    VkVideoDecodeAV1CapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeAV1SessionParametersCreateInfoKHR
{
    using struct_type = VkVideoDecodeAV1SessionParametersCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeAV1SessionParametersCreateInfoKHR;

    VkVideoDecodeAV1SessionParametersCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1SequenceHeader>* pStdSequenceHeader{ nullptr };
};

struct Decoded_VkVideoDecodeAV1PictureInfoKHR
{
    using struct_type = VkVideoDecodeAV1PictureInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeAV1PictureInfoKHR;

    VkVideoDecodeAV1PictureInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoDecodeAV1PictureInfo>* pStdPictureInfo{ nullptr };
    PointerDecoder<int32_t> referenceNameSlotIndices;
    PointerDecoder<uint32_t> pTileOffsets;
    PointerDecoder<uint32_t> pTileSizes;
};

struct Decoded_VkVideoDecodeAV1DpbSlotInfoKHR
{
    using struct_type = VkVideoDecodeAV1DpbSlotInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeAV1DpbSlotInfoKHR;

    VkVideoDecodeAV1DpbSlotInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoDecodeAV1ReferenceInfo>* pStdReferenceInfo{ nullptr };
};

struct Decoded_VkPhysicalDeviceVideoEncodeAV1FeaturesKHR
{
    using struct_type = VkPhysicalDeviceVideoEncodeAV1FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoEncodeAV1FeaturesKHR;

    VkPhysicalDeviceVideoEncodeAV1FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeAV1CapabilitiesKHR
{
    using struct_type = VkVideoEncodeAV1CapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1CapabilitiesKHR;

    VkVideoEncodeAV1CapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* codedPictureAlignment{ nullptr };
    Decoded_VkExtent2D* maxTiles{ nullptr };
    Decoded_VkExtent2D* minTileSize{ nullptr };
    Decoded_VkExtent2D* maxTileSize{ nullptr };
};

struct Decoded_VkVideoEncodeAV1QIndexKHR
{
    using struct_type = VkVideoEncodeAV1QIndexKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1QIndexKHR;

    VkVideoEncodeAV1QIndexKHR* decoded_value{ nullptr };
};

struct Decoded_VkVideoEncodeAV1QualityLevelPropertiesKHR
{
    using struct_type = VkVideoEncodeAV1QualityLevelPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1QualityLevelPropertiesKHR;

    VkVideoEncodeAV1QualityLevelPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkVideoEncodeAV1QIndexKHR* preferredConstantQIndex{ nullptr };
};

struct Decoded_VkVideoEncodeAV1SessionCreateInfoKHR
{
    using struct_type = VkVideoEncodeAV1SessionCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1SessionCreateInfoKHR;

    VkVideoEncodeAV1SessionCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeAV1SessionParametersCreateInfoKHR
{
    using struct_type = VkVideoEncodeAV1SessionParametersCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1SessionParametersCreateInfoKHR;

    VkVideoEncodeAV1SessionParametersCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoAV1SequenceHeader>* pStdSequenceHeader{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeAV1DecoderModelInfo>* pStdDecoderModelInfo{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeAV1OperatingPointInfo>* pStdOperatingPoints{ nullptr };
};

struct Decoded_VkVideoEncodeAV1PictureInfoKHR
{
    using struct_type = VkVideoEncodeAV1PictureInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1PictureInfoKHR;

    VkVideoEncodeAV1PictureInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeAV1PictureInfo>* pStdPictureInfo{ nullptr };
    PointerDecoder<int32_t> referenceNameSlotIndices;
};

struct Decoded_VkVideoEncodeAV1DpbSlotInfoKHR
{
    using struct_type = VkVideoEncodeAV1DpbSlotInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1DpbSlotInfoKHR;

    VkVideoEncodeAV1DpbSlotInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoEncodeAV1ReferenceInfo>* pStdReferenceInfo{ nullptr };
};

struct Decoded_VkVideoEncodeAV1ProfileInfoKHR
{
    using struct_type = VkVideoEncodeAV1ProfileInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1ProfileInfoKHR;

    VkVideoEncodeAV1ProfileInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeAV1FrameSizeKHR
{
    using struct_type = VkVideoEncodeAV1FrameSizeKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1FrameSizeKHR;

    VkVideoEncodeAV1FrameSizeKHR* decoded_value{ nullptr };
};

struct Decoded_VkVideoEncodeAV1GopRemainingFrameInfoKHR
{
    using struct_type = VkVideoEncodeAV1GopRemainingFrameInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1GopRemainingFrameInfoKHR;

    VkVideoEncodeAV1GopRemainingFrameInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeAV1RateControlInfoKHR
{
    using struct_type = VkVideoEncodeAV1RateControlInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1RateControlInfoKHR;

    VkVideoEncodeAV1RateControlInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeAV1RateControlLayerInfoKHR
{
    using struct_type = VkVideoEncodeAV1RateControlLayerInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1RateControlLayerInfoKHR;

    VkVideoEncodeAV1RateControlLayerInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkVideoEncodeAV1QIndexKHR* minQIndex{ nullptr };
    Decoded_VkVideoEncodeAV1QIndexKHR* maxQIndex{ nullptr };
    Decoded_VkVideoEncodeAV1FrameSizeKHR* maxFrameSize{ nullptr };
};

struct Decoded_VkPhysicalDeviceVideoDecodeVP9FeaturesKHR
{
    using struct_type = VkPhysicalDeviceVideoDecodeVP9FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoDecodeVP9FeaturesKHR;

    VkPhysicalDeviceVideoDecodeVP9FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeVP9ProfileInfoKHR
{
    using struct_type = VkVideoDecodeVP9ProfileInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeVP9ProfileInfoKHR;

    VkVideoDecodeVP9ProfileInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeVP9CapabilitiesKHR
{
    using struct_type = VkVideoDecodeVP9CapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeVP9CapabilitiesKHR;

    VkVideoDecodeVP9CapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoDecodeVP9PictureInfoKHR
{
    using struct_type = VkVideoDecodeVP9PictureInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoDecodeVP9PictureInfoKHR;

    VkVideoDecodeVP9PictureInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_StdVideoDecodeVP9PictureInfo>* pStdPictureInfo{ nullptr };
    PointerDecoder<int32_t> referenceNameSlotIndices;
};

struct Decoded_VkPhysicalDeviceVideoMaintenance1FeaturesKHR
{
    using struct_type = VkPhysicalDeviceVideoMaintenance1FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoMaintenance1FeaturesKHR;

    VkPhysicalDeviceVideoMaintenance1FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoInlineQueryInfoKHR
{
    using struct_type = VkVideoInlineQueryInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoInlineQueryInfoKHR;

    VkVideoInlineQueryInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId queryPool{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR
{
    using struct_type = VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR;

    VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAttachmentFeedbackLoopInfoEXT
{
    using struct_type = VkAttachmentFeedbackLoopInfoEXT;
    using api_element = schema::vulkan::api_elements::VkAttachmentFeedbackLoopInfoEXT;

    VkAttachmentFeedbackLoopInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCalibratedTimestampInfoKHR
{
    using struct_type = VkCalibratedTimestampInfoKHR;
    using api_element = schema::vulkan::api_elements::VkCalibratedTimestampInfoKHR;

    VkCalibratedTimestampInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSetDescriptorBufferOffsetsInfoEXT
{
    using struct_type = VkSetDescriptorBufferOffsetsInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSetDescriptorBufferOffsetsInfoEXT;

    VkSetDescriptorBufferOffsetsInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    PointerDecoder<uint32_t> pBufferIndices;
    PointerDecoder<VkDeviceSize> pOffsets;
};

struct Decoded_VkBindDescriptorBufferEmbeddedSamplersInfoEXT
{
    using struct_type = VkBindDescriptorBufferEmbeddedSamplersInfoEXT;
    using api_element = schema::vulkan::api_elements::VkBindDescriptorBufferEmbeddedSamplersInfoEXT;

    VkBindDescriptorBufferEmbeddedSamplersInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
};

struct Decoded_VkCopyMemoryIndirectCommandKHR
{
    using struct_type = VkCopyMemoryIndirectCommandKHR;
    using api_element = schema::vulkan::api_elements::VkCopyMemoryIndirectCommandKHR;

    VkCopyMemoryIndirectCommandKHR* decoded_value{ nullptr };
};

struct Decoded_VkCopyMemoryIndirectInfoKHR
{
    using struct_type = VkCopyMemoryIndirectInfoKHR;
    using api_element = schema::vulkan::api_elements::VkCopyMemoryIndirectInfoKHR;

    VkCopyMemoryIndirectInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkStridedDeviceAddressRangeKHR* copyAddressRange{ nullptr };
};

struct Decoded_VkCopyMemoryToImageIndirectCommandKHR
{
    using struct_type = VkCopyMemoryToImageIndirectCommandKHR;
    using api_element = schema::vulkan::api_elements::VkCopyMemoryToImageIndirectCommandKHR;

    VkCopyMemoryToImageIndirectCommandKHR* decoded_value{ nullptr };

    Decoded_VkImageSubresourceLayers* imageSubresource{ nullptr };
    Decoded_VkOffset3D* imageOffset{ nullptr };
    Decoded_VkExtent3D* imageExtent{ nullptr };
};

struct Decoded_VkCopyMemoryToImageIndirectInfoKHR
{
    using struct_type = VkCopyMemoryToImageIndirectInfoKHR;
    using api_element = schema::vulkan::api_elements::VkCopyMemoryToImageIndirectInfoKHR;

    VkCopyMemoryToImageIndirectInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkStridedDeviceAddressRangeKHR* copyAddressRange{ nullptr };
    format::HandleId dstImage{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkImageSubresourceLayers>* pImageSubresources{ nullptr };
};

struct Decoded_VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR
{
    using struct_type = VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR;

    VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR
{
    using struct_type = VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR;

    VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeIntraRefreshCapabilitiesKHR
{
    using struct_type = VkVideoEncodeIntraRefreshCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeIntraRefreshCapabilitiesKHR;

    VkVideoEncodeIntraRefreshCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeSessionIntraRefreshCreateInfoKHR
{
    using struct_type = VkVideoEncodeSessionIntraRefreshCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeSessionIntraRefreshCreateInfoKHR;

    VkVideoEncodeSessionIntraRefreshCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeIntraRefreshInfoKHR
{
    using struct_type = VkVideoEncodeIntraRefreshInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeIntraRefreshInfoKHR;

    VkVideoEncodeIntraRefreshInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoReferenceIntraRefreshInfoKHR
{
    using struct_type = VkVideoReferenceIntraRefreshInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoReferenceIntraRefreshInfoKHR;

    VkVideoReferenceIntraRefreshInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR
{
    using struct_type = VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR;

    VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeQuantizationMapCapabilitiesKHR
{
    using struct_type = VkVideoEncodeQuantizationMapCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeQuantizationMapCapabilitiesKHR;

    VkVideoEncodeQuantizationMapCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* maxQuantizationMapExtent{ nullptr };
};

struct Decoded_VkVideoFormatQuantizationMapPropertiesKHR
{
    using struct_type = VkVideoFormatQuantizationMapPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoFormatQuantizationMapPropertiesKHR;

    VkVideoFormatQuantizationMapPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* quantizationMapTexelSize{ nullptr };
};

struct Decoded_VkVideoEncodeQuantizationMapInfoKHR
{
    using struct_type = VkVideoEncodeQuantizationMapInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeQuantizationMapInfoKHR;

    VkVideoEncodeQuantizationMapInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId quantizationMap{ format::kNullHandleId };
    Decoded_VkExtent2D* quantizationMapExtent{ nullptr };
};

struct Decoded_VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR
{
    using struct_type = VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR;

    VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* quantizationMapTexelSize{ nullptr };
};

struct Decoded_VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR
{
    using struct_type = VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR;

    VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeH264QuantizationMapCapabilitiesKHR
{
    using struct_type = VkVideoEncodeH264QuantizationMapCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH264QuantizationMapCapabilitiesKHR;

    VkVideoEncodeH264QuantizationMapCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeH265QuantizationMapCapabilitiesKHR
{
    using struct_type = VkVideoEncodeH265QuantizationMapCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeH265QuantizationMapCapabilitiesKHR;

    VkVideoEncodeH265QuantizationMapCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoFormatH265QuantizationMapPropertiesKHR
{
    using struct_type = VkVideoFormatH265QuantizationMapPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoFormatH265QuantizationMapPropertiesKHR;

    VkVideoFormatH265QuantizationMapPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeAV1QuantizationMapCapabilitiesKHR
{
    using struct_type = VkVideoEncodeAV1QuantizationMapCapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeAV1QuantizationMapCapabilitiesKHR;

    VkVideoEncodeAV1QuantizationMapCapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoFormatAV1QuantizationMapPropertiesKHR
{
    using struct_type = VkVideoFormatAV1QuantizationMapPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoFormatAV1QuantizationMapPropertiesKHR;

    VkVideoFormatAV1QuantizationMapPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR;

    VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance7FeaturesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance7FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance7FeaturesKHR;

    VkPhysicalDeviceMaintenance7FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance7PropertiesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance7PropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance7PropertiesKHR;

    VkPhysicalDeviceMaintenance7PropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceLayeredApiPropertiesKHR
{
    using struct_type = VkPhysicalDeviceLayeredApiPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLayeredApiPropertiesKHR;

    VkPhysicalDeviceLayeredApiPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder deviceName;
};

struct Decoded_VkPhysicalDeviceLayeredApiPropertiesListKHR
{
    using struct_type = VkPhysicalDeviceLayeredApiPropertiesListKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLayeredApiPropertiesListKHR;

    VkPhysicalDeviceLayeredApiPropertiesListKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPhysicalDeviceLayeredApiPropertiesKHR>* pLayeredApis{ nullptr };
};

struct Decoded_VkPhysicalDeviceLayeredApiVulkanPropertiesKHR
{
    using struct_type = VkPhysicalDeviceLayeredApiVulkanPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLayeredApiVulkanPropertiesKHR;

    VkPhysicalDeviceLayeredApiVulkanPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkPhysicalDeviceProperties2* properties{ nullptr };
};

struct Decoded_VkPhysicalDeviceFaultFeaturesKHR
{
    using struct_type = VkPhysicalDeviceFaultFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFaultFeaturesKHR;

    VkPhysicalDeviceFaultFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFaultPropertiesKHR
{
    using struct_type = VkPhysicalDeviceFaultPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFaultPropertiesKHR;

    VkPhysicalDeviceFaultPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceFaultAddressInfoKHR
{
    using struct_type = VkDeviceFaultAddressInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceFaultAddressInfoKHR;

    VkDeviceFaultAddressInfoKHR* decoded_value{ nullptr };
};

struct Decoded_VkDeviceFaultVendorInfoKHR
{
    using struct_type = VkDeviceFaultVendorInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceFaultVendorInfoKHR;

    VkDeviceFaultVendorInfoKHR* decoded_value{ nullptr };

    StringDecoder description;
};

struct Decoded_VkDeviceFaultInfoKHR
{
    using struct_type = VkDeviceFaultInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceFaultInfoKHR;

    VkDeviceFaultInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder description;
    Decoded_VkDeviceFaultAddressInfoKHR* faultAddressInfo{ nullptr };
    Decoded_VkDeviceFaultAddressInfoKHR* instructionAddressInfo{ nullptr };
    Decoded_VkDeviceFaultVendorInfoKHR* vendorInfo{ nullptr };
};

struct Decoded_VkDeviceFaultDebugInfoKHR
{
    using struct_type = VkDeviceFaultDebugInfoKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceFaultDebugInfoKHR;

    VkDeviceFaultDebugInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pVendorBinaryData;
};

struct Decoded_VkDeviceFaultVendorBinaryHeaderVersionOneKHR
{
    using struct_type = VkDeviceFaultVendorBinaryHeaderVersionOneKHR;
    using api_element = schema::vulkan::api_elements::VkDeviceFaultVendorBinaryHeaderVersionOneKHR;

    VkDeviceFaultVendorBinaryHeaderVersionOneKHR* decoded_value{ nullptr };

    PointerDecoder<uint8_t> pipelineCacheUUID;
};

struct Decoded_VkMemoryBarrierAccessFlags3KHR
{
    using struct_type = VkMemoryBarrierAccessFlags3KHR;
    using api_element = schema::vulkan::api_elements::VkMemoryBarrierAccessFlags3KHR;

    VkMemoryBarrierAccessFlags3KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance8FeaturesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance8FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance8FeaturesKHR;

    VkPhysicalDeviceMaintenance8FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderFmaFeaturesKHR
{
    using struct_type = VkPhysicalDeviceShaderFmaFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderFmaFeaturesKHR;

    VkPhysicalDeviceShaderFmaFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance9FeaturesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance9FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance9FeaturesKHR;

    VkPhysicalDeviceMaintenance9FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance9PropertiesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance9PropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance9PropertiesKHR;

    VkPhysicalDeviceMaintenance9PropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueueFamilyOwnershipTransferPropertiesKHR
{
    using struct_type = VkQueueFamilyOwnershipTransferPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyOwnershipTransferPropertiesKHR;

    VkQueueFamilyOwnershipTransferPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR
{
    using struct_type = VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR;

    VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeFeedback2CapabilitiesKHR
{
    using struct_type = VkVideoEncodeFeedback2CapabilitiesKHR;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeFeedback2CapabilitiesKHR;

    VkVideoEncodeFeedback2CapabilitiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR
{
    using struct_type = VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR;

    VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDepthClampZeroOneFeaturesKHR
{
    using struct_type = VkPhysicalDeviceDepthClampZeroOneFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDepthClampZeroOneFeaturesKHR;

    VkPhysicalDeviceDepthClampZeroOneFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRobustness2FeaturesKHR
{
    using struct_type = VkPhysicalDeviceRobustness2FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRobustness2FeaturesKHR;

    VkPhysicalDeviceRobustness2FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRobustness2PropertiesKHR
{
    using struct_type = VkPhysicalDeviceRobustness2PropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRobustness2PropertiesKHR;

    VkPhysicalDeviceRobustness2PropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR
{
    using struct_type = VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR;

    VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMicromapUsageKHR
{
    using struct_type = VkMicromapUsageKHR;
    using api_element = schema::vulkan::api_elements::VkMicromapUsageKHR;

    VkMicromapUsageKHR* decoded_value{ nullptr };
};

struct Decoded_VkAccelerationStructureGeometryMicromapDataKHR
{
    using struct_type = VkAccelerationStructureGeometryMicromapDataKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureGeometryMicromapDataKHR;

    VkAccelerationStructureGeometryMicromapDataKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkMicromapUsageKHR>* pUsageCounts{ nullptr };
    StructPointerDecoder<Decoded_VkMicromapUsageKHR*>* ppUsageCounts{ nullptr };
};

struct Decoded_VkPhysicalDeviceOpacityMicromapFeaturesKHR
{
    using struct_type = VkPhysicalDeviceOpacityMicromapFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceOpacityMicromapFeaturesKHR;

    VkPhysicalDeviceOpacityMicromapFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceOpacityMicromapPropertiesKHR
{
    using struct_type = VkPhysicalDeviceOpacityMicromapPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceOpacityMicromapPropertiesKHR;

    VkPhysicalDeviceOpacityMicromapPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMicromapTriangleKHR
{
    using struct_type = VkMicromapTriangleKHR;
    using api_element = schema::vulkan::api_elements::VkMicromapTriangleKHR;

    VkMicromapTriangleKHR* decoded_value{ nullptr };
};

struct Decoded_VkAccelerationStructureTrianglesOpacityMicromapKHR
{
    using struct_type = VkAccelerationStructureTrianglesOpacityMicromapKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureTrianglesOpacityMicromapKHR;

    VkAccelerationStructureTrianglesOpacityMicromapKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId micromap{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceMaintenance10FeaturesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance10FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance10FeaturesKHR;

    VkPhysicalDeviceMaintenance10FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance10PropertiesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance10PropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance10PropertiesKHR;

    VkPhysicalDeviceMaintenance10PropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderingEndInfoKHR
{
    using struct_type = VkRenderingEndInfoKHR;
    using api_element = schema::vulkan::api_elements::VkRenderingEndInfoKHR;

    VkRenderingEndInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderingAttachmentFlagsInfoKHR
{
    using struct_type = VkRenderingAttachmentFlagsInfoKHR;
    using api_element = schema::vulkan::api_elements::VkRenderingAttachmentFlagsInfoKHR;

    VkRenderingAttachmentFlagsInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkResolveImageModeInfoKHR
{
    using struct_type = VkResolveImageModeInfoKHR;
    using api_element = schema::vulkan::api_elements::VkResolveImageModeInfoKHR;

    VkResolveImageModeInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR
{
    using struct_type = VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR;

    VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance11FeaturesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance11FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance11FeaturesKHR;

    VkPhysicalDeviceMaintenance11FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR
{
    using struct_type = VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR;

    VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent3D* optimalImageTransferGranularity{ nullptr };
};

struct Decoded_VkFormatProperties4KHR
{
    using struct_type = VkFormatProperties4KHR;
    using api_element = schema::vulkan::api_elements::VkFormatProperties4KHR;

    VkFormatProperties4KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageUsageFlags2CreateInfoKHR
{
    using struct_type = VkImageUsageFlags2CreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImageUsageFlags2CreateInfoKHR;

    VkImageUsageFlags2CreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageCreateFlags2CreateInfoKHR
{
    using struct_type = VkImageCreateFlags2CreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImageCreateFlags2CreateInfoKHR;

    VkImageCreateFlags2CreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageViewUsage2CreateInfoKHR
{
    using struct_type = VkImageViewUsage2CreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImageViewUsage2CreateInfoKHR;

    VkImageViewUsage2CreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExtendedFlagsFeaturesKHR
{
    using struct_type = VkPhysicalDeviceExtendedFlagsFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExtendedFlagsFeaturesKHR;

    VkPhysicalDeviceExtendedFlagsFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageStencilUsage2CreateInfoKHR
{
    using struct_type = VkImageStencilUsage2CreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkImageStencilUsage2CreateInfoKHR;

    VkImageStencilUsage2CreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSharedPresentSurfaceCapabilities2KHR
{
    using struct_type = VkSharedPresentSurfaceCapabilities2KHR;
    using api_element = schema::vulkan::api_elements::VkSharedPresentSurfaceCapabilities2KHR;

    VkSharedPresentSurfaceCapabilities2KHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance12FeaturesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance12FeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance12FeaturesKHR;

    VkPhysicalDeviceMaintenance12FeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMaintenance12PropertiesKHR
{
    using struct_type = VkPhysicalDeviceMaintenance12PropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMaintenance12PropertiesKHR;

    VkPhysicalDeviceMaintenance12PropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDebugReportCallbackCreateInfoEXT
{
    using struct_type = VkDebugReportCallbackCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDebugReportCallbackCreateInfoEXT;

    VkDebugReportCallbackCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pfnCallback{ 0 };
    uint64_t pUserData{ 0 };
};

struct Decoded_VkPipelineRasterizationStateRasterizationOrderAMD
{
    using struct_type = VkPipelineRasterizationStateRasterizationOrderAMD;
    using api_element = schema::vulkan::api_elements::VkPipelineRasterizationStateRasterizationOrderAMD;

    VkPipelineRasterizationStateRasterizationOrderAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDebugMarkerObjectNameInfoEXT
{
    using struct_type = VkDebugMarkerObjectNameInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDebugMarkerObjectNameInfoEXT;

    VkDebugMarkerObjectNameInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t object{ 0 };
    StringDecoder pObjectName;
};

struct Decoded_VkDebugMarkerObjectTagInfoEXT
{
    using struct_type = VkDebugMarkerObjectTagInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDebugMarkerObjectTagInfoEXT;

    VkDebugMarkerObjectTagInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t object{ 0 };
    PointerDecoder<uint8_t> pTag;
};

struct Decoded_VkDebugMarkerMarkerInfoEXT
{
    using struct_type = VkDebugMarkerMarkerInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDebugMarkerMarkerInfoEXT;

    VkDebugMarkerMarkerInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder pMarkerName;
    PointerDecoder<float> color;
};

struct Decoded_VkDedicatedAllocationImageCreateInfoNV
{
    using struct_type = VkDedicatedAllocationImageCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkDedicatedAllocationImageCreateInfoNV;

    VkDedicatedAllocationImageCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDedicatedAllocationBufferCreateInfoNV
{
    using struct_type = VkDedicatedAllocationBufferCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkDedicatedAllocationBufferCreateInfoNV;

    VkDedicatedAllocationBufferCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDedicatedAllocationMemoryAllocateInfoNV
{
    using struct_type = VkDedicatedAllocationMemoryAllocateInfoNV;
    using api_element = schema::vulkan::api_elements::VkDedicatedAllocationMemoryAllocateInfoNV;

    VkDedicatedAllocationMemoryAllocateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceTransformFeedbackFeaturesEXT
{
    using struct_type = VkPhysicalDeviceTransformFeedbackFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTransformFeedbackFeaturesEXT;

    VkPhysicalDeviceTransformFeedbackFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTransformFeedbackPropertiesEXT
{
    using struct_type = VkPhysicalDeviceTransformFeedbackPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTransformFeedbackPropertiesEXT;

    VkPhysicalDeviceTransformFeedbackPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineRasterizationStateStreamCreateInfoEXT
{
    using struct_type = VkPipelineRasterizationStateStreamCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineRasterizationStateStreamCreateInfoEXT;

    VkPipelineRasterizationStateStreamCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageViewHandleInfoNVX
{
    using struct_type = VkImageViewHandleInfoNVX;
    using api_element = schema::vulkan::api_elements::VkImageViewHandleInfoNVX;

    VkImageViewHandleInfoNVX* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId imageView{ format::kNullHandleId };
    format::HandleId sampler{ format::kNullHandleId };
};

struct Decoded_VkImageViewAddressPropertiesNVX
{
    using struct_type = VkImageViewAddressPropertiesNVX;
    using api_element = schema::vulkan::api_elements::VkImageViewAddressPropertiesNVX;

    VkImageViewAddressPropertiesNVX* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTextureLODGatherFormatPropertiesAMD
{
    using struct_type = VkTextureLODGatherFormatPropertiesAMD;
    using api_element = schema::vulkan::api_elements::VkTextureLODGatherFormatPropertiesAMD;

    VkTextureLODGatherFormatPropertiesAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkShaderResourceUsageAMD
{
    using struct_type = VkShaderResourceUsageAMD;
    using api_element = schema::vulkan::api_elements::VkShaderResourceUsageAMD;

    VkShaderResourceUsageAMD* decoded_value{ nullptr };
};

struct Decoded_VkShaderStatisticsInfoAMD
{
    using struct_type = VkShaderStatisticsInfoAMD;
    using api_element = schema::vulkan::api_elements::VkShaderStatisticsInfoAMD;

    VkShaderStatisticsInfoAMD* decoded_value{ nullptr };

    Decoded_VkShaderResourceUsageAMD* resourceUsage{ nullptr };
    PointerDecoder<uint32_t> computeWorkGroupSize;
};

struct Decoded_VkStreamDescriptorSurfaceCreateInfoGGP
{
    using struct_type = VkStreamDescriptorSurfaceCreateInfoGGP;
    using api_element = schema::vulkan::api_elements::VkStreamDescriptorSurfaceCreateInfoGGP;

    VkStreamDescriptorSurfaceCreateInfoGGP* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCornerSampledImageFeaturesNV
{
    using struct_type = VkPhysicalDeviceCornerSampledImageFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCornerSampledImageFeaturesNV;

    VkPhysicalDeviceCornerSampledImageFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExternalImageFormatPropertiesNV
{
    using struct_type = VkExternalImageFormatPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkExternalImageFormatPropertiesNV;

    VkExternalImageFormatPropertiesNV* decoded_value{ nullptr };

    Decoded_VkImageFormatProperties* imageFormatProperties{ nullptr };
};

struct Decoded_VkExternalMemoryImageCreateInfoNV
{
    using struct_type = VkExternalMemoryImageCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkExternalMemoryImageCreateInfoNV;

    VkExternalMemoryImageCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExportMemoryAllocateInfoNV
{
    using struct_type = VkExportMemoryAllocateInfoNV;
    using api_element = schema::vulkan::api_elements::VkExportMemoryAllocateInfoNV;

    VkExportMemoryAllocateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImportMemoryWin32HandleInfoNV
{
    using struct_type = VkImportMemoryWin32HandleInfoNV;
    using api_element = schema::vulkan::api_elements::VkImportMemoryWin32HandleInfoNV;

    VkImportMemoryWin32HandleInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t handle{ 0 };
};

struct Decoded_VkExportMemoryWin32HandleInfoNV
{
    using struct_type = VkExportMemoryWin32HandleInfoNV;
    using api_element = schema::vulkan::api_elements::VkExportMemoryWin32HandleInfoNV;

    VkExportMemoryWin32HandleInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_SECURITY_ATTRIBUTES>* pAttributes{ nullptr };
};

struct Decoded_VkWin32KeyedMutexAcquireReleaseInfoNV
{
    using struct_type = VkWin32KeyedMutexAcquireReleaseInfoNV;
    using api_element = schema::vulkan::api_elements::VkWin32KeyedMutexAcquireReleaseInfoNV;

    VkWin32KeyedMutexAcquireReleaseInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkDeviceMemory> pAcquireSyncs;
    PointerDecoder<uint64_t> pAcquireKeys;
    PointerDecoder<uint32_t> pAcquireTimeoutMilliseconds;
    HandlePointerDecoder<VkDeviceMemory> pReleaseSyncs;
    PointerDecoder<uint64_t> pReleaseKeys;
};

struct Decoded_VkValidationFlagsEXT
{
    using struct_type = VkValidationFlagsEXT;
    using api_element = schema::vulkan::api_elements::VkValidationFlagsEXT;

    VkValidationFlagsEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkValidationCheckEXT> pDisabledValidationChecks;
};

struct Decoded_VkViSurfaceCreateInfoNN
{
    using struct_type = VkViSurfaceCreateInfoNN;
    using api_element = schema::vulkan::api_elements::VkViSurfaceCreateInfoNN;

    VkViSurfaceCreateInfoNN* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t window{ 0 };
};

struct Decoded_VkImageViewASTCDecodeModeEXT
{
    using struct_type = VkImageViewASTCDecodeModeEXT;
    using api_element = schema::vulkan::api_elements::VkImageViewASTCDecodeModeEXT;

    VkImageViewASTCDecodeModeEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceASTCDecodeFeaturesEXT
{
    using struct_type = VkPhysicalDeviceASTCDecodeFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceASTCDecodeFeaturesEXT;

    VkPhysicalDeviceASTCDecodeFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkConditionalRenderingBeginInfoEXT
{
    using struct_type = VkConditionalRenderingBeginInfoEXT;
    using api_element = schema::vulkan::api_elements::VkConditionalRenderingBeginInfoEXT;

    VkConditionalRenderingBeginInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceConditionalRenderingFeaturesEXT
{
    using struct_type = VkPhysicalDeviceConditionalRenderingFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceConditionalRenderingFeaturesEXT;

    VkPhysicalDeviceConditionalRenderingFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCommandBufferInheritanceConditionalRenderingInfoEXT
{
    using struct_type = VkCommandBufferInheritanceConditionalRenderingInfoEXT;
    using api_element = schema::vulkan::api_elements::VkCommandBufferInheritanceConditionalRenderingInfoEXT;

    VkCommandBufferInheritanceConditionalRenderingInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkViewportWScalingNV
{
    using struct_type = VkViewportWScalingNV;
    using api_element = schema::vulkan::api_elements::VkViewportWScalingNV;

    VkViewportWScalingNV* decoded_value{ nullptr };
};

struct Decoded_VkPipelineViewportWScalingStateCreateInfoNV
{
    using struct_type = VkPipelineViewportWScalingStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineViewportWScalingStateCreateInfoNV;

    VkPipelineViewportWScalingStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkViewportWScalingNV>* pViewportWScalings{ nullptr };
};

struct Decoded_VkSurfaceCapabilities2EXT
{
    using struct_type = VkSurfaceCapabilities2EXT;
    using api_element = schema::vulkan::api_elements::VkSurfaceCapabilities2EXT;

    VkSurfaceCapabilities2EXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* currentExtent{ nullptr };
    Decoded_VkExtent2D* minImageExtent{ nullptr };
    Decoded_VkExtent2D* maxImageExtent{ nullptr };
};

struct Decoded_VkDisplayPowerInfoEXT
{
    using struct_type = VkDisplayPowerInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDisplayPowerInfoEXT;

    VkDisplayPowerInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceEventInfoEXT
{
    using struct_type = VkDeviceEventInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDeviceEventInfoEXT;

    VkDeviceEventInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDisplayEventInfoEXT
{
    using struct_type = VkDisplayEventInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDisplayEventInfoEXT;

    VkDisplayEventInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSwapchainCounterCreateInfoEXT
{
    using struct_type = VkSwapchainCounterCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSwapchainCounterCreateInfoEXT;

    VkSwapchainCounterCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRefreshCycleDurationGOOGLE
{
    using struct_type = VkRefreshCycleDurationGOOGLE;
    using api_element = schema::vulkan::api_elements::VkRefreshCycleDurationGOOGLE;

    VkRefreshCycleDurationGOOGLE* decoded_value{ nullptr };
};

struct Decoded_VkPastPresentationTimingGOOGLE
{
    using struct_type = VkPastPresentationTimingGOOGLE;
    using api_element = schema::vulkan::api_elements::VkPastPresentationTimingGOOGLE;

    VkPastPresentationTimingGOOGLE* decoded_value{ nullptr };
};

struct Decoded_VkPresentTimeGOOGLE
{
    using struct_type = VkPresentTimeGOOGLE;
    using api_element = schema::vulkan::api_elements::VkPresentTimeGOOGLE;

    VkPresentTimeGOOGLE* decoded_value{ nullptr };
};

struct Decoded_VkPresentTimesInfoGOOGLE
{
    using struct_type = VkPresentTimesInfoGOOGLE;
    using api_element = schema::vulkan::api_elements::VkPresentTimesInfoGOOGLE;

    VkPresentTimesInfoGOOGLE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPresentTimeGOOGLE>* pTimes{ nullptr };
};

struct Decoded_VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX
{
    using struct_type = VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX;

    VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMultiviewPerViewAttributesInfoNVX
{
    using struct_type = VkMultiviewPerViewAttributesInfoNVX;
    using api_element = schema::vulkan::api_elements::VkMultiviewPerViewAttributesInfoNVX;

    VkMultiviewPerViewAttributesInfoNVX* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkViewportSwizzleNV
{
    using struct_type = VkViewportSwizzleNV;
    using api_element = schema::vulkan::api_elements::VkViewportSwizzleNV;

    VkViewportSwizzleNV* decoded_value{ nullptr };
};

struct Decoded_VkPipelineViewportSwizzleStateCreateInfoNV
{
    using struct_type = VkPipelineViewportSwizzleStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineViewportSwizzleStateCreateInfoNV;

    VkPipelineViewportSwizzleStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkViewportSwizzleNV>* pViewportSwizzles{ nullptr };
};

struct Decoded_VkPhysicalDeviceDiscardRectanglePropertiesEXT
{
    using struct_type = VkPhysicalDeviceDiscardRectanglePropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDiscardRectanglePropertiesEXT;

    VkPhysicalDeviceDiscardRectanglePropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineDiscardRectangleStateCreateInfoEXT
{
    using struct_type = VkPipelineDiscardRectangleStateCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineDiscardRectangleStateCreateInfoEXT;

    VkPipelineDiscardRectangleStateCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkRect2D>* pDiscardRectangles{ nullptr };
};

struct Decoded_VkPhysicalDeviceConservativeRasterizationPropertiesEXT
{
    using struct_type = VkPhysicalDeviceConservativeRasterizationPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceConservativeRasterizationPropertiesEXT;

    VkPhysicalDeviceConservativeRasterizationPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineRasterizationConservativeStateCreateInfoEXT
{
    using struct_type = VkPipelineRasterizationConservativeStateCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineRasterizationConservativeStateCreateInfoEXT;

    VkPipelineRasterizationConservativeStateCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDepthClipEnableFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDepthClipEnableFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDepthClipEnableFeaturesEXT;

    VkPhysicalDeviceDepthClipEnableFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineRasterizationDepthClipStateCreateInfoEXT
{
    using struct_type = VkPipelineRasterizationDepthClipStateCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineRasterizationDepthClipStateCreateInfoEXT;

    VkPipelineRasterizationDepthClipStateCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkXYColorEXT
{
    using struct_type = VkXYColorEXT;
    using api_element = schema::vulkan::api_elements::VkXYColorEXT;

    VkXYColorEXT* decoded_value{ nullptr };
};

struct Decoded_VkHdrMetadataEXT
{
    using struct_type = VkHdrMetadataEXT;
    using api_element = schema::vulkan::api_elements::VkHdrMetadataEXT;

    VkHdrMetadataEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkXYColorEXT* displayPrimaryRed{ nullptr };
    Decoded_VkXYColorEXT* displayPrimaryGreen{ nullptr };
    Decoded_VkXYColorEXT* displayPrimaryBlue{ nullptr };
    Decoded_VkXYColorEXT* whitePoint{ nullptr };
};

struct Decoded_VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG
{
    using struct_type = VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG;

    VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkIOSSurfaceCreateInfoMVK
{
    using struct_type = VkIOSSurfaceCreateInfoMVK;
    using api_element = schema::vulkan::api_elements::VkIOSSurfaceCreateInfoMVK;

    VkIOSSurfaceCreateInfoMVK* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pView{ 0 };
};

struct Decoded_VkMacOSSurfaceCreateInfoMVK
{
    using struct_type = VkMacOSSurfaceCreateInfoMVK;
    using api_element = schema::vulkan::api_elements::VkMacOSSurfaceCreateInfoMVK;

    VkMacOSSurfaceCreateInfoMVK* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pView{ 0 };
};

struct Decoded_VkDebugUtilsLabelEXT
{
    using struct_type = VkDebugUtilsLabelEXT;
    using api_element = schema::vulkan::api_elements::VkDebugUtilsLabelEXT;

    VkDebugUtilsLabelEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder pLabelName;
    PointerDecoder<float> color;
};

struct Decoded_VkDebugUtilsObjectNameInfoEXT
{
    using struct_type = VkDebugUtilsObjectNameInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDebugUtilsObjectNameInfoEXT;

    VkDebugUtilsObjectNameInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t objectHandle{ 0 };
    StringDecoder pObjectName;
};

struct Decoded_VkDebugUtilsMessengerCallbackDataEXT
{
    using struct_type = VkDebugUtilsMessengerCallbackDataEXT;
    using api_element = schema::vulkan::api_elements::VkDebugUtilsMessengerCallbackDataEXT;

    VkDebugUtilsMessengerCallbackDataEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder pMessageIdName;
    StringDecoder pMessage;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT>* pQueueLabels{ nullptr };
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT>* pCmdBufLabels{ nullptr };
    StructPointerDecoder<Decoded_VkDebugUtilsObjectNameInfoEXT>* pObjects{ nullptr };
};

struct Decoded_VkDebugUtilsMessengerCreateInfoEXT
{
    using struct_type = VkDebugUtilsMessengerCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDebugUtilsMessengerCreateInfoEXT;

    VkDebugUtilsMessengerCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pfnUserCallback{ 0 };
    uint64_t pUserData{ 0 };
};

struct Decoded_VkDebugUtilsObjectTagInfoEXT
{
    using struct_type = VkDebugUtilsObjectTagInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDebugUtilsObjectTagInfoEXT;

    VkDebugUtilsObjectTagInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t objectHandle{ 0 };
    PointerDecoder<uint8_t> pTag;
};

struct Decoded_VkAndroidHardwareBufferUsageANDROID
{
    using struct_type = VkAndroidHardwareBufferUsageANDROID;
    using api_element = schema::vulkan::api_elements::VkAndroidHardwareBufferUsageANDROID;

    VkAndroidHardwareBufferUsageANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAndroidHardwareBufferPropertiesANDROID
{
    using struct_type = VkAndroidHardwareBufferPropertiesANDROID;
    using api_element = schema::vulkan::api_elements::VkAndroidHardwareBufferPropertiesANDROID;

    VkAndroidHardwareBufferPropertiesANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAndroidHardwareBufferFormatPropertiesANDROID
{
    using struct_type = VkAndroidHardwareBufferFormatPropertiesANDROID;
    using api_element = schema::vulkan::api_elements::VkAndroidHardwareBufferFormatPropertiesANDROID;

    VkAndroidHardwareBufferFormatPropertiesANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkComponentMapping* samplerYcbcrConversionComponents{ nullptr };
};

struct Decoded_VkImportAndroidHardwareBufferInfoANDROID
{
    using struct_type = VkImportAndroidHardwareBufferInfoANDROID;
    using api_element = schema::vulkan::api_elements::VkImportAndroidHardwareBufferInfoANDROID;

    VkImportAndroidHardwareBufferInfoANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t buffer{ 0 };
};

struct Decoded_VkMemoryGetAndroidHardwareBufferInfoANDROID
{
    using struct_type = VkMemoryGetAndroidHardwareBufferInfoANDROID;
    using api_element = schema::vulkan::api_elements::VkMemoryGetAndroidHardwareBufferInfoANDROID;

    VkMemoryGetAndroidHardwareBufferInfoANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkExternalFormatANDROID
{
    using struct_type = VkExternalFormatANDROID;
    using api_element = schema::vulkan::api_elements::VkExternalFormatANDROID;

    VkExternalFormatANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAndroidHardwareBufferFormatProperties2ANDROID
{
    using struct_type = VkAndroidHardwareBufferFormatProperties2ANDROID;
    using api_element = schema::vulkan::api_elements::VkAndroidHardwareBufferFormatProperties2ANDROID;

    VkAndroidHardwareBufferFormatProperties2ANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkComponentMapping* samplerYcbcrConversionComponents{ nullptr };
};

struct Decoded_VkGpaPerfBlockPropertiesAMD
{
    using struct_type = VkGpaPerfBlockPropertiesAMD;
    using api_element = schema::vulkan::api_elements::VkGpaPerfBlockPropertiesAMD;

    VkGpaPerfBlockPropertiesAMD* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceGpaFeaturesAMD
{
    using struct_type = VkPhysicalDeviceGpaFeaturesAMD;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceGpaFeaturesAMD;

    VkPhysicalDeviceGpaFeaturesAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceGpaPropertiesAMD
{
    using struct_type = VkPhysicalDeviceGpaPropertiesAMD;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceGpaPropertiesAMD;

    VkPhysicalDeviceGpaPropertiesAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkGpaPerfBlockPropertiesAMD>* pPerfBlocks{ nullptr };
};

struct Decoded_VkPhysicalDeviceGpaProperties2AMD
{
    using struct_type = VkPhysicalDeviceGpaProperties2AMD;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceGpaProperties2AMD;

    VkPhysicalDeviceGpaProperties2AMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkGpaPerfCounterAMD
{
    using struct_type = VkGpaPerfCounterAMD;
    using api_element = schema::vulkan::api_elements::VkGpaPerfCounterAMD;

    VkGpaPerfCounterAMD* decoded_value{ nullptr };
};

struct Decoded_VkGpaSampleBeginInfoAMD
{
    using struct_type = VkGpaSampleBeginInfoAMD;
    using api_element = schema::vulkan::api_elements::VkGpaSampleBeginInfoAMD;

    VkGpaSampleBeginInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkGpaPerfCounterAMD>* pPerfCounters{ nullptr };
};

struct Decoded_VkGpaDeviceClockModeInfoAMD
{
    using struct_type = VkGpaDeviceClockModeInfoAMD;
    using api_element = schema::vulkan::api_elements::VkGpaDeviceClockModeInfoAMD;

    VkGpaDeviceClockModeInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkGpaDeviceGetClockInfoAMD
{
    using struct_type = VkGpaDeviceGetClockInfoAMD;
    using api_element = schema::vulkan::api_elements::VkGpaDeviceGetClockInfoAMD;

    VkGpaDeviceGetClockInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkGpaSessionCreateInfoAMD
{
    using struct_type = VkGpaSessionCreateInfoAMD;
    using api_element = schema::vulkan::api_elements::VkGpaSessionCreateInfoAMD;

    VkGpaSessionCreateInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId secondaryCopySource{ format::kNullHandleId };
};

struct Decoded_VkHostAddressRangeEXT
{
    using struct_type = VkHostAddressRangeEXT;
    using api_element = schema::vulkan::api_elements::VkHostAddressRangeEXT;

    VkHostAddressRangeEXT* decoded_value{ nullptr };

    PointerDecoder<uint8_t> address;
};

struct Decoded_VkHostAddressRangeConstEXT
{
    using struct_type = VkHostAddressRangeConstEXT;
    using api_element = schema::vulkan::api_elements::VkHostAddressRangeConstEXT;

    VkHostAddressRangeConstEXT* decoded_value{ nullptr };

    PointerDecoder<uint8_t> address;
};

struct Decoded_VkTexelBufferDescriptorInfoEXT
{
    using struct_type = VkTexelBufferDescriptorInfoEXT;
    using api_element = schema::vulkan::api_elements::VkTexelBufferDescriptorInfoEXT;

    VkTexelBufferDescriptorInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* addressRange{ nullptr };
};

struct Decoded_VkImageDescriptorInfoEXT
{
    using struct_type = VkImageDescriptorInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImageDescriptorInfoEXT;

    VkImageDescriptorInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkImageViewCreateInfo>* pView{ nullptr };
};

struct Decoded_VkTensorViewCreateInfoARM
{
    using struct_type = VkTensorViewCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkTensorViewCreateInfoARM;

    VkTensorViewCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId tensor{ format::kNullHandleId };
};

struct Decoded_VkResourceDescriptorDataEXT
{
    using struct_type = VkResourceDescriptorDataEXT;
    using api_element = schema::vulkan::api_elements::VkResourceDescriptorDataEXT;

    VkResourceDescriptorDataEXT* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkImageDescriptorInfoEXT>* pImage{ nullptr };
    StructPointerDecoder<Decoded_VkTexelBufferDescriptorInfoEXT>* pTexelBuffer{ nullptr };
    StructPointerDecoder<Decoded_VkDeviceAddressRangeKHR>* pAddressRange{ nullptr };
    StructPointerDecoder<Decoded_VkTensorViewCreateInfoARM>* pTensorARM{ nullptr };
};

struct Decoded_VkResourceDescriptorInfoEXT
{
    using struct_type = VkResourceDescriptorInfoEXT;
    using api_element = schema::vulkan::api_elements::VkResourceDescriptorInfoEXT;

    VkResourceDescriptorInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkResourceDescriptorDataEXT* data{ nullptr };
};

struct Decoded_VkBindHeapInfoEXT
{
    using struct_type = VkBindHeapInfoEXT;
    using api_element = schema::vulkan::api_elements::VkBindHeapInfoEXT;

    VkBindHeapInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceAddressRangeKHR* heapRange{ nullptr };
};

struct Decoded_VkPushDataInfoEXT
{
    using struct_type = VkPushDataInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPushDataInfoEXT;

    VkPushDataInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkHostAddressRangeConstEXT* data{ nullptr };
};

struct Decoded_VkDescriptorMappingSourceConstantOffsetEXT
{
    using struct_type = VkDescriptorMappingSourceConstantOffsetEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorMappingSourceConstantOffsetEXT;

    VkDescriptorMappingSourceConstantOffsetEXT* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkSamplerCreateInfo>* pEmbeddedSampler{ nullptr };
};

struct Decoded_VkDescriptorMappingSourcePushIndexEXT
{
    using struct_type = VkDescriptorMappingSourcePushIndexEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorMappingSourcePushIndexEXT;

    VkDescriptorMappingSourcePushIndexEXT* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkSamplerCreateInfo>* pEmbeddedSampler{ nullptr };
};

struct Decoded_VkDescriptorMappingSourceIndirectIndexEXT
{
    using struct_type = VkDescriptorMappingSourceIndirectIndexEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorMappingSourceIndirectIndexEXT;

    VkDescriptorMappingSourceIndirectIndexEXT* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkSamplerCreateInfo>* pEmbeddedSampler{ nullptr };
};

struct Decoded_VkDescriptorMappingSourceHeapDataEXT
{
    using struct_type = VkDescriptorMappingSourceHeapDataEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorMappingSourceHeapDataEXT;

    VkDescriptorMappingSourceHeapDataEXT* decoded_value{ nullptr };
};

struct Decoded_VkDescriptorMappingSourceIndirectAddressEXT
{
    using struct_type = VkDescriptorMappingSourceIndirectAddressEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorMappingSourceIndirectAddressEXT;

    VkDescriptorMappingSourceIndirectAddressEXT* decoded_value{ nullptr };
};

struct Decoded_VkDescriptorMappingSourceShaderRecordIndexEXT
{
    using struct_type = VkDescriptorMappingSourceShaderRecordIndexEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorMappingSourceShaderRecordIndexEXT;

    VkDescriptorMappingSourceShaderRecordIndexEXT* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkSamplerCreateInfo>* pEmbeddedSampler{ nullptr };
};

struct Decoded_VkDescriptorMappingSourceIndirectIndexArrayEXT
{
    using struct_type = VkDescriptorMappingSourceIndirectIndexArrayEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorMappingSourceIndirectIndexArrayEXT;

    VkDescriptorMappingSourceIndirectIndexArrayEXT* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkSamplerCreateInfo>* pEmbeddedSampler{ nullptr };
};

struct Decoded_VkDescriptorMappingSourceDataEXT
{
    using struct_type = VkDescriptorMappingSourceDataEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorMappingSourceDataEXT;

    VkDescriptorMappingSourceDataEXT* decoded_value{ nullptr };

    Decoded_VkDescriptorMappingSourceConstantOffsetEXT* constantOffset{ nullptr };
    Decoded_VkDescriptorMappingSourcePushIndexEXT* pushIndex{ nullptr };
    Decoded_VkDescriptorMappingSourceIndirectIndexEXT* indirectIndex{ nullptr };
    Decoded_VkDescriptorMappingSourceIndirectIndexArrayEXT* indirectIndexArray{ nullptr };
    Decoded_VkDescriptorMappingSourceHeapDataEXT* heapData{ nullptr };
    Decoded_VkDescriptorMappingSourceIndirectAddressEXT* indirectAddress{ nullptr };
    Decoded_VkDescriptorMappingSourceShaderRecordIndexEXT* shaderRecordIndex{ nullptr };
};

struct Decoded_VkDescriptorSetAndBindingMappingEXT
{
    using struct_type = VkDescriptorSetAndBindingMappingEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetAndBindingMappingEXT;

    VkDescriptorSetAndBindingMappingEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDescriptorMappingSourceDataEXT* sourceData{ nullptr };
};

struct Decoded_VkShaderDescriptorSetAndBindingMappingInfoEXT
{
    using struct_type = VkShaderDescriptorSetAndBindingMappingInfoEXT;
    using api_element = schema::vulkan::api_elements::VkShaderDescriptorSetAndBindingMappingInfoEXT;

    VkShaderDescriptorSetAndBindingMappingInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDescriptorSetAndBindingMappingEXT>* pMappings{ nullptr };
};

struct Decoded_VkOpaqueCaptureDataCreateInfoEXT
{
    using struct_type = VkOpaqueCaptureDataCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkOpaqueCaptureDataCreateInfoEXT;

    VkOpaqueCaptureDataCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkHostAddressRangeConstEXT>* pData{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorHeapFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDescriptorHeapFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorHeapFeaturesEXT;

    VkPhysicalDeviceDescriptorHeapFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorHeapPropertiesEXT
{
    using struct_type = VkPhysicalDeviceDescriptorHeapPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorHeapPropertiesEXT;

    VkPhysicalDeviceDescriptorHeapPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCommandBufferInheritanceDescriptorHeapInfoEXT
{
    using struct_type = VkCommandBufferInheritanceDescriptorHeapInfoEXT;
    using api_element = schema::vulkan::api_elements::VkCommandBufferInheritanceDescriptorHeapInfoEXT;

    VkCommandBufferInheritanceDescriptorHeapInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkBindHeapInfoEXT>* pSamplerHeapBindInfo{ nullptr };
    StructPointerDecoder<Decoded_VkBindHeapInfoEXT>* pResourceHeapBindInfo{ nullptr };
};

struct Decoded_VkSamplerCustomBorderColorIndexCreateInfoEXT
{
    using struct_type = VkSamplerCustomBorderColorIndexCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSamplerCustomBorderColorIndexCreateInfoEXT;

    VkSamplerCustomBorderColorIndexCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSamplerCustomBorderColorCreateInfoEXT
{
    using struct_type = VkSamplerCustomBorderColorCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSamplerCustomBorderColorCreateInfoEXT;

    VkSamplerCustomBorderColorCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkClearColorValue* customBorderColor{ nullptr };
};

struct Decoded_VkIndirectCommandsLayoutPushDataTokenNV
{
    using struct_type = VkIndirectCommandsLayoutPushDataTokenNV;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsLayoutPushDataTokenNV;

    VkIndirectCommandsLayoutPushDataTokenNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSubsampledImageFormatPropertiesEXT
{
    using struct_type = VkSubsampledImageFormatPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkSubsampledImageFormatPropertiesEXT;

    VkSubsampledImageFormatPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorHeapTensorPropertiesARM
{
    using struct_type = VkPhysicalDeviceDescriptorHeapTensorPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorHeapTensorPropertiesARM;

    VkPhysicalDeviceDescriptorHeapTensorPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAttachmentSampleCountInfoAMD
{
    using struct_type = VkAttachmentSampleCountInfoAMD;
    using api_element = schema::vulkan::api_elements::VkAttachmentSampleCountInfoAMD;

    VkAttachmentSampleCountInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkSampleCountFlagBits> pColorAttachmentSamples;
};

struct Decoded_VkSampleLocationEXT
{
    using struct_type = VkSampleLocationEXT;
    using api_element = schema::vulkan::api_elements::VkSampleLocationEXT;

    VkSampleLocationEXT* decoded_value{ nullptr };
};

struct Decoded_VkSampleLocationsInfoEXT
{
    using struct_type = VkSampleLocationsInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSampleLocationsInfoEXT;

    VkSampleLocationsInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* sampleLocationGridSize{ nullptr };
    StructPointerDecoder<Decoded_VkSampleLocationEXT>* pSampleLocations{ nullptr };
};

struct Decoded_VkAttachmentSampleLocationsEXT
{
    using struct_type = VkAttachmentSampleLocationsEXT;
    using api_element = schema::vulkan::api_elements::VkAttachmentSampleLocationsEXT;

    VkAttachmentSampleLocationsEXT* decoded_value{ nullptr };

    Decoded_VkSampleLocationsInfoEXT* sampleLocationsInfo{ nullptr };
};

struct Decoded_VkSubpassSampleLocationsEXT
{
    using struct_type = VkSubpassSampleLocationsEXT;
    using api_element = schema::vulkan::api_elements::VkSubpassSampleLocationsEXT;

    VkSubpassSampleLocationsEXT* decoded_value{ nullptr };

    Decoded_VkSampleLocationsInfoEXT* sampleLocationsInfo{ nullptr };
};

struct Decoded_VkRenderPassSampleLocationsBeginInfoEXT
{
    using struct_type = VkRenderPassSampleLocationsBeginInfoEXT;
    using api_element = schema::vulkan::api_elements::VkRenderPassSampleLocationsBeginInfoEXT;

    VkRenderPassSampleLocationsBeginInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkAttachmentSampleLocationsEXT>* pAttachmentInitialSampleLocations{ nullptr };
    StructPointerDecoder<Decoded_VkSubpassSampleLocationsEXT>* pPostSubpassSampleLocations{ nullptr };
};

struct Decoded_VkPipelineSampleLocationsStateCreateInfoEXT
{
    using struct_type = VkPipelineSampleLocationsStateCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineSampleLocationsStateCreateInfoEXT;

    VkPipelineSampleLocationsStateCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkSampleLocationsInfoEXT* sampleLocationsInfo{ nullptr };
};

struct Decoded_VkPhysicalDeviceSampleLocationsPropertiesEXT
{
    using struct_type = VkPhysicalDeviceSampleLocationsPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSampleLocationsPropertiesEXT;

    VkPhysicalDeviceSampleLocationsPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* maxSampleLocationGridSize{ nullptr };
    PointerDecoder<float> sampleLocationCoordinateRange;
};

struct Decoded_VkMultisamplePropertiesEXT
{
    using struct_type = VkMultisamplePropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkMultisamplePropertiesEXT;

    VkMultisamplePropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* maxSampleLocationGridSize{ nullptr };
};

struct Decoded_VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT
{
    using struct_type = VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT;

    VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT
{
    using struct_type = VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT;

    VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineColorBlendAdvancedStateCreateInfoEXT
{
    using struct_type = VkPipelineColorBlendAdvancedStateCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineColorBlendAdvancedStateCreateInfoEXT;

    VkPipelineColorBlendAdvancedStateCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineCoverageToColorStateCreateInfoNV
{
    using struct_type = VkPipelineCoverageToColorStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineCoverageToColorStateCreateInfoNV;

    VkPipelineCoverageToColorStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineCoverageModulationStateCreateInfoNV
{
    using struct_type = VkPipelineCoverageModulationStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineCoverageModulationStateCreateInfoNV;

    VkPipelineCoverageModulationStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<float> pCoverageModulationTable;
};

struct Decoded_VkPhysicalDeviceShaderSMBuiltinsPropertiesNV
{
    using struct_type = VkPhysicalDeviceShaderSMBuiltinsPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderSMBuiltinsPropertiesNV;

    VkPhysicalDeviceShaderSMBuiltinsPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderSMBuiltinsFeaturesNV
{
    using struct_type = VkPhysicalDeviceShaderSMBuiltinsFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderSMBuiltinsFeaturesNV;

    VkPhysicalDeviceShaderSMBuiltinsFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDrmFormatModifierPropertiesEXT
{
    using struct_type = VkDrmFormatModifierPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkDrmFormatModifierPropertiesEXT;

    VkDrmFormatModifierPropertiesEXT* decoded_value{ nullptr };
};

struct Decoded_VkDrmFormatModifierPropertiesListEXT
{
    using struct_type = VkDrmFormatModifierPropertiesListEXT;
    using api_element = schema::vulkan::api_elements::VkDrmFormatModifierPropertiesListEXT;

    VkDrmFormatModifierPropertiesListEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDrmFormatModifierPropertiesEXT>* pDrmFormatModifierProperties{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageDrmFormatModifierInfoEXT
{
    using struct_type = VkPhysicalDeviceImageDrmFormatModifierInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageDrmFormatModifierInfoEXT;

    VkPhysicalDeviceImageDrmFormatModifierInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> pQueueFamilyIndices;
};

struct Decoded_VkImageDrmFormatModifierListCreateInfoEXT
{
    using struct_type = VkImageDrmFormatModifierListCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImageDrmFormatModifierListCreateInfoEXT;

    VkImageDrmFormatModifierListCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint64_t> pDrmFormatModifiers;
};

struct Decoded_VkImageDrmFormatModifierExplicitCreateInfoEXT
{
    using struct_type = VkImageDrmFormatModifierExplicitCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImageDrmFormatModifierExplicitCreateInfoEXT;

    VkImageDrmFormatModifierExplicitCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkSubresourceLayout>* pPlaneLayouts{ nullptr };
};

struct Decoded_VkImageDrmFormatModifierPropertiesEXT
{
    using struct_type = VkImageDrmFormatModifierPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkImageDrmFormatModifierPropertiesEXT;

    VkImageDrmFormatModifierPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDrmFormatModifierProperties2EXT
{
    using struct_type = VkDrmFormatModifierProperties2EXT;
    using api_element = schema::vulkan::api_elements::VkDrmFormatModifierProperties2EXT;

    VkDrmFormatModifierProperties2EXT* decoded_value{ nullptr };
};

struct Decoded_VkDrmFormatModifierPropertiesList2EXT
{
    using struct_type = VkDrmFormatModifierPropertiesList2EXT;
    using api_element = schema::vulkan::api_elements::VkDrmFormatModifierPropertiesList2EXT;

    VkDrmFormatModifierPropertiesList2EXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDrmFormatModifierProperties2EXT>* pDrmFormatModifierProperties{ nullptr };
};

struct Decoded_VkValidationCacheCreateInfoEXT
{
    using struct_type = VkValidationCacheCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkValidationCacheCreateInfoEXT;

    VkValidationCacheCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pInitialData;
};

struct Decoded_VkShaderModuleValidationCacheCreateInfoEXT
{
    using struct_type = VkShaderModuleValidationCacheCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkShaderModuleValidationCacheCreateInfoEXT;

    VkShaderModuleValidationCacheCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId validationCache{ format::kNullHandleId };
};

struct Decoded_VkShadingRatePaletteNV
{
    using struct_type = VkShadingRatePaletteNV;
    using api_element = schema::vulkan::api_elements::VkShadingRatePaletteNV;

    VkShadingRatePaletteNV* decoded_value{ nullptr };

    PointerDecoder<VkShadingRatePaletteEntryNV> pShadingRatePaletteEntries;
};

struct Decoded_VkPipelineViewportShadingRateImageStateCreateInfoNV
{
    using struct_type = VkPipelineViewportShadingRateImageStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineViewportShadingRateImageStateCreateInfoNV;

    VkPipelineViewportShadingRateImageStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkShadingRatePaletteNV>* pShadingRatePalettes{ nullptr };
};

struct Decoded_VkPhysicalDeviceShadingRateImageFeaturesNV
{
    using struct_type = VkPhysicalDeviceShadingRateImageFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShadingRateImageFeaturesNV;

    VkPhysicalDeviceShadingRateImageFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShadingRateImagePropertiesNV
{
    using struct_type = VkPhysicalDeviceShadingRateImagePropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShadingRateImagePropertiesNV;

    VkPhysicalDeviceShadingRateImagePropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* shadingRateTexelSize{ nullptr };
};

struct Decoded_VkCoarseSampleLocationNV
{
    using struct_type = VkCoarseSampleLocationNV;
    using api_element = schema::vulkan::api_elements::VkCoarseSampleLocationNV;

    VkCoarseSampleLocationNV* decoded_value{ nullptr };
};

struct Decoded_VkCoarseSampleOrderCustomNV
{
    using struct_type = VkCoarseSampleOrderCustomNV;
    using api_element = schema::vulkan::api_elements::VkCoarseSampleOrderCustomNV;

    VkCoarseSampleOrderCustomNV* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkCoarseSampleLocationNV>* pSampleLocations{ nullptr };
};

struct Decoded_VkPipelineViewportCoarseSampleOrderStateCreateInfoNV
{
    using struct_type = VkPipelineViewportCoarseSampleOrderStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineViewportCoarseSampleOrderStateCreateInfoNV;

    VkPipelineViewportCoarseSampleOrderStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkCoarseSampleOrderCustomNV>* pCustomSampleOrders{ nullptr };
};

struct Decoded_VkRayTracingShaderGroupCreateInfoNV
{
    using struct_type = VkRayTracingShaderGroupCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkRayTracingShaderGroupCreateInfoNV;

    VkRayTracingShaderGroupCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRayTracingPipelineCreateInfoNV
{
    using struct_type = VkRayTracingPipelineCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkRayTracingPipelineCreateInfoNV;

    VkRayTracingPipelineCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineShaderStageCreateInfo>* pStages{ nullptr };
    StructPointerDecoder<Decoded_VkRayTracingShaderGroupCreateInfoNV>* pGroups{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    format::HandleId basePipelineHandle{ format::kNullHandleId };
};

struct Decoded_VkGeometryTrianglesNV
{
    using struct_type = VkGeometryTrianglesNV;
    using api_element = schema::vulkan::api_elements::VkGeometryTrianglesNV;

    VkGeometryTrianglesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId vertexData{ format::kNullHandleId };
    format::HandleId indexData{ format::kNullHandleId };
    format::HandleId transformData{ format::kNullHandleId };
};

struct Decoded_VkGeometryAABBNV
{
    using struct_type = VkGeometryAABBNV;
    using api_element = schema::vulkan::api_elements::VkGeometryAABBNV;

    VkGeometryAABBNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId aabbData{ format::kNullHandleId };
};

struct Decoded_VkGeometryDataNV
{
    using struct_type = VkGeometryDataNV;
    using api_element = schema::vulkan::api_elements::VkGeometryDataNV;

    VkGeometryDataNV* decoded_value{ nullptr };

    Decoded_VkGeometryTrianglesNV* triangles{ nullptr };
    Decoded_VkGeometryAABBNV* aabbs{ nullptr };
};

struct Decoded_VkGeometryNV
{
    using struct_type = VkGeometryNV;
    using api_element = schema::vulkan::api_elements::VkGeometryNV;

    VkGeometryNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkGeometryDataNV* geometry{ nullptr };
};

struct Decoded_VkAccelerationStructureInfoNV
{
    using struct_type = VkAccelerationStructureInfoNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureInfoNV;

    VkAccelerationStructureInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkGeometryNV>* pGeometries{ nullptr };
};

struct Decoded_VkAccelerationStructureCreateInfoNV
{
    using struct_type = VkAccelerationStructureCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureCreateInfoNV;

    VkAccelerationStructureCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkAccelerationStructureInfoNV* info{ nullptr };
};

struct Decoded_VkBindAccelerationStructureMemoryInfoNV
{
    using struct_type = VkBindAccelerationStructureMemoryInfoNV;
    using api_element = schema::vulkan::api_elements::VkBindAccelerationStructureMemoryInfoNV;

    VkBindAccelerationStructureMemoryInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId accelerationStructure{ format::kNullHandleId };
    format::HandleId memory{ format::kNullHandleId };
    PointerDecoder<uint32_t> pDeviceIndices;
};

struct Decoded_VkWriteDescriptorSetAccelerationStructureNV
{
    using struct_type = VkWriteDescriptorSetAccelerationStructureNV;
    using api_element = schema::vulkan::api_elements::VkWriteDescriptorSetAccelerationStructureNV;

    VkWriteDescriptorSetAccelerationStructureNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkAccelerationStructureNV> pAccelerationStructures;
};

struct Decoded_VkAccelerationStructureMemoryRequirementsInfoNV
{
    using struct_type = VkAccelerationStructureMemoryRequirementsInfoNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureMemoryRequirementsInfoNV;

    VkAccelerationStructureMemoryRequirementsInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId accelerationStructure{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceRayTracingPropertiesNV
{
    using struct_type = VkPhysicalDeviceRayTracingPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingPropertiesNV;

    VkPhysicalDeviceRayTracingPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTransformMatrixKHR
{
    using struct_type = VkTransformMatrixKHR;
    using api_element = schema::vulkan::api_elements::VkTransformMatrixKHR;

    VkTransformMatrixKHR* decoded_value{ nullptr };

    PointerDecoder<float> matrix;
};

struct Decoded_VkAabbPositionsKHR
{
    using struct_type = VkAabbPositionsKHR;
    using api_element = schema::vulkan::api_elements::VkAabbPositionsKHR;

    VkAabbPositionsKHR* decoded_value{ nullptr };
};

struct Decoded_VkAccelerationStructureInstanceKHR
{
    using struct_type = VkAccelerationStructureInstanceKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureInstanceKHR;

    VkAccelerationStructureInstanceKHR* decoded_value{ nullptr };

    Decoded_VkTransformMatrixKHR* transform{ nullptr };
};

struct Decoded_VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV
{
    using struct_type = VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV;

    VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineRepresentativeFragmentTestStateCreateInfoNV
{
    using struct_type = VkPipelineRepresentativeFragmentTestStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineRepresentativeFragmentTestStateCreateInfoNV;

    VkPipelineRepresentativeFragmentTestStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageViewImageFormatInfoEXT
{
    using struct_type = VkPhysicalDeviceImageViewImageFormatInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageViewImageFormatInfoEXT;

    VkPhysicalDeviceImageViewImageFormatInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkFilterCubicImageViewImageFormatPropertiesEXT
{
    using struct_type = VkFilterCubicImageViewImageFormatPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkFilterCubicImageViewImageFormatPropertiesEXT;

    VkFilterCubicImageViewImageFormatPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM;

    VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM;

    VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImportMemoryHostPointerInfoEXT
{
    using struct_type = VkImportMemoryHostPointerInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImportMemoryHostPointerInfoEXT;

    VkImportMemoryHostPointerInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pHostPointer{ 0 };
};

struct Decoded_VkMemoryHostPointerPropertiesEXT
{
    using struct_type = VkMemoryHostPointerPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkMemoryHostPointerPropertiesEXT;

    VkMemoryHostPointerPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExternalMemoryHostPropertiesEXT
{
    using struct_type = VkPhysicalDeviceExternalMemoryHostPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalMemoryHostPropertiesEXT;

    VkPhysicalDeviceExternalMemoryHostPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineCompilerControlCreateInfoAMD
{
    using struct_type = VkPipelineCompilerControlCreateInfoAMD;
    using api_element = schema::vulkan::api_elements::VkPipelineCompilerControlCreateInfoAMD;

    VkPipelineCompilerControlCreateInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderCorePropertiesAMD
{
    using struct_type = VkPhysicalDeviceShaderCorePropertiesAMD;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderCorePropertiesAMD;

    VkPhysicalDeviceShaderCorePropertiesAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceMemoryOverallocationCreateInfoAMD
{
    using struct_type = VkDeviceMemoryOverallocationCreateInfoAMD;
    using api_element = schema::vulkan::api_elements::VkDeviceMemoryOverallocationCreateInfoAMD;

    VkDeviceMemoryOverallocationCreateInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT
{
    using struct_type = VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT;

    VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPresentFrameTokenGGP
{
    using struct_type = VkPresentFrameTokenGGP;
    using api_element = schema::vulkan::api_elements::VkPresentFrameTokenGGP;

    VkPresentFrameTokenGGP* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMeshShaderFeaturesNV
{
    using struct_type = VkPhysicalDeviceMeshShaderFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMeshShaderFeaturesNV;

    VkPhysicalDeviceMeshShaderFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMeshShaderPropertiesNV
{
    using struct_type = VkPhysicalDeviceMeshShaderPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMeshShaderPropertiesNV;

    VkPhysicalDeviceMeshShaderPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> maxTaskWorkGroupSize;
    PointerDecoder<uint32_t> maxMeshWorkGroupSize;
};

struct Decoded_VkDrawMeshTasksIndirectCommandNV
{
    using struct_type = VkDrawMeshTasksIndirectCommandNV;
    using api_element = schema::vulkan::api_elements::VkDrawMeshTasksIndirectCommandNV;

    VkDrawMeshTasksIndirectCommandNV* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderImageFootprintFeaturesNV
{
    using struct_type = VkPhysicalDeviceShaderImageFootprintFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderImageFootprintFeaturesNV;

    VkPhysicalDeviceShaderImageFootprintFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineViewportExclusiveScissorStateCreateInfoNV
{
    using struct_type = VkPipelineViewportExclusiveScissorStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineViewportExclusiveScissorStateCreateInfoNV;

    VkPipelineViewportExclusiveScissorStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkRect2D>* pExclusiveScissors{ nullptr };
};

struct Decoded_VkPhysicalDeviceExclusiveScissorFeaturesNV
{
    using struct_type = VkPhysicalDeviceExclusiveScissorFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExclusiveScissorFeaturesNV;

    VkPhysicalDeviceExclusiveScissorFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueueFamilyCheckpointPropertiesNV
{
    using struct_type = VkQueueFamilyCheckpointPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyCheckpointPropertiesNV;

    VkQueueFamilyCheckpointPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCheckpointDataNV
{
    using struct_type = VkCheckpointDataNV;
    using api_element = schema::vulkan::api_elements::VkCheckpointDataNV;

    VkCheckpointDataNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pCheckpointMarker{ 0 };
};

struct Decoded_VkQueueFamilyCheckpointProperties2NV
{
    using struct_type = VkQueueFamilyCheckpointProperties2NV;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyCheckpointProperties2NV;

    VkQueueFamilyCheckpointProperties2NV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCheckpointData2NV
{
    using struct_type = VkCheckpointData2NV;
    using api_element = schema::vulkan::api_elements::VkCheckpointData2NV;

    VkCheckpointData2NV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pCheckpointMarker{ 0 };
};

struct Decoded_VkPhysicalDevicePresentTimingFeaturesEXT
{
    using struct_type = VkPhysicalDevicePresentTimingFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePresentTimingFeaturesEXT;

    VkPhysicalDevicePresentTimingFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPresentTimingSurfaceCapabilitiesEXT
{
    using struct_type = VkPresentTimingSurfaceCapabilitiesEXT;
    using api_element = schema::vulkan::api_elements::VkPresentTimingSurfaceCapabilitiesEXT;

    VkPresentTimingSurfaceCapabilitiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSwapchainCalibratedTimestampInfoEXT
{
    using struct_type = VkSwapchainCalibratedTimestampInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSwapchainCalibratedTimestampInfoEXT;

    VkSwapchainCalibratedTimestampInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId swapchain{ format::kNullHandleId };
};

struct Decoded_VkSwapchainTimingPropertiesEXT
{
    using struct_type = VkSwapchainTimingPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkSwapchainTimingPropertiesEXT;

    VkSwapchainTimingPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSwapchainTimeDomainPropertiesEXT
{
    using struct_type = VkSwapchainTimeDomainPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkSwapchainTimeDomainPropertiesEXT;

    VkSwapchainTimeDomainPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkTimeDomainKHR> pTimeDomains;
    PointerDecoder<uint64_t> pTimeDomainIds;
};

struct Decoded_VkPastPresentationTimingInfoEXT
{
    using struct_type = VkPastPresentationTimingInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPastPresentationTimingInfoEXT;

    VkPastPresentationTimingInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId swapchain{ format::kNullHandleId };
};

struct Decoded_VkPresentStageTimeEXT
{
    using struct_type = VkPresentStageTimeEXT;
    using api_element = schema::vulkan::api_elements::VkPresentStageTimeEXT;

    VkPresentStageTimeEXT* decoded_value{ nullptr };
};

struct Decoded_VkPastPresentationTimingEXT
{
    using struct_type = VkPastPresentationTimingEXT;
    using api_element = schema::vulkan::api_elements::VkPastPresentationTimingEXT;

    VkPastPresentationTimingEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPresentStageTimeEXT>* pPresentStages{ nullptr };
};

struct Decoded_VkPastPresentationTimingPropertiesEXT
{
    using struct_type = VkPastPresentationTimingPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPastPresentationTimingPropertiesEXT;

    VkPastPresentationTimingPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPastPresentationTimingEXT>* pPresentationTimings{ nullptr };
};

struct Decoded_VkPresentTimingInfoEXT
{
    using struct_type = VkPresentTimingInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPresentTimingInfoEXT;

    VkPresentTimingInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPresentTimingsInfoEXT
{
    using struct_type = VkPresentTimingsInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPresentTimingsInfoEXT;

    VkPresentTimingsInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPresentTimingInfoEXT>* pTimingInfos{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL
{
    using struct_type = VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL;

    VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkInitializePerformanceApiInfoINTEL
{
    using struct_type = VkInitializePerformanceApiInfoINTEL;
    using api_element = schema::vulkan::api_elements::VkInitializePerformanceApiInfoINTEL;

    VkInitializePerformanceApiInfoINTEL* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pUserData{ 0 };
};

struct Decoded_VkQueryPoolPerformanceQueryCreateInfoINTEL
{
    using struct_type = VkQueryPoolPerformanceQueryCreateInfoINTEL;
    using api_element = schema::vulkan::api_elements::VkQueryPoolPerformanceQueryCreateInfoINTEL;

    VkQueryPoolPerformanceQueryCreateInfoINTEL* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerformanceMarkerInfoINTEL
{
    using struct_type = VkPerformanceMarkerInfoINTEL;
    using api_element = schema::vulkan::api_elements::VkPerformanceMarkerInfoINTEL;

    VkPerformanceMarkerInfoINTEL* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerformanceStreamMarkerInfoINTEL
{
    using struct_type = VkPerformanceStreamMarkerInfoINTEL;
    using api_element = schema::vulkan::api_elements::VkPerformanceStreamMarkerInfoINTEL;

    VkPerformanceStreamMarkerInfoINTEL* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerformanceOverrideInfoINTEL
{
    using struct_type = VkPerformanceOverrideInfoINTEL;
    using api_element = schema::vulkan::api_elements::VkPerformanceOverrideInfoINTEL;

    VkPerformanceOverrideInfoINTEL* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerformanceConfigurationAcquireInfoINTEL
{
    using struct_type = VkPerformanceConfigurationAcquireInfoINTEL;
    using api_element = schema::vulkan::api_elements::VkPerformanceConfigurationAcquireInfoINTEL;

    VkPerformanceConfigurationAcquireInfoINTEL* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePCIBusInfoPropertiesEXT
{
    using struct_type = VkPhysicalDevicePCIBusInfoPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePCIBusInfoPropertiesEXT;

    VkPhysicalDevicePCIBusInfoPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDisplayNativeHdrSurfaceCapabilitiesAMD
{
    using struct_type = VkDisplayNativeHdrSurfaceCapabilitiesAMD;
    using api_element = schema::vulkan::api_elements::VkDisplayNativeHdrSurfaceCapabilitiesAMD;

    VkDisplayNativeHdrSurfaceCapabilitiesAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSwapchainDisplayNativeHdrCreateInfoAMD
{
    using struct_type = VkSwapchainDisplayNativeHdrCreateInfoAMD;
    using api_element = schema::vulkan::api_elements::VkSwapchainDisplayNativeHdrCreateInfoAMD;

    VkSwapchainDisplayNativeHdrCreateInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImagePipeSurfaceCreateInfoFUCHSIA
{
    using struct_type = VkImagePipeSurfaceCreateInfoFUCHSIA;
    using api_element = schema::vulkan::api_elements::VkImagePipeSurfaceCreateInfoFUCHSIA;

    VkImagePipeSurfaceCreateInfoFUCHSIA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMetalSurfaceCreateInfoEXT
{
    using struct_type = VkMetalSurfaceCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMetalSurfaceCreateInfoEXT;

    VkMetalSurfaceCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pLayer{ 0 };
};

struct Decoded_VkPhysicalDeviceFragmentDensityMapFeaturesEXT
{
    using struct_type = VkPhysicalDeviceFragmentDensityMapFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentDensityMapFeaturesEXT;

    VkPhysicalDeviceFragmentDensityMapFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentDensityMapPropertiesEXT
{
    using struct_type = VkPhysicalDeviceFragmentDensityMapPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentDensityMapPropertiesEXT;

    VkPhysicalDeviceFragmentDensityMapPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* minFragmentDensityTexelSize{ nullptr };
    Decoded_VkExtent2D* maxFragmentDensityTexelSize{ nullptr };
};

struct Decoded_VkRenderPassFragmentDensityMapCreateInfoEXT
{
    using struct_type = VkRenderPassFragmentDensityMapCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkRenderPassFragmentDensityMapCreateInfoEXT;

    VkRenderPassFragmentDensityMapCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkAttachmentReference* fragmentDensityMapAttachment{ nullptr };
};

struct Decoded_VkRenderingFragmentDensityMapAttachmentInfoEXT
{
    using struct_type = VkRenderingFragmentDensityMapAttachmentInfoEXT;
    using api_element = schema::vulkan::api_elements::VkRenderingFragmentDensityMapAttachmentInfoEXT;

    VkRenderingFragmentDensityMapAttachmentInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId imageView{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceShaderCoreProperties2AMD
{
    using struct_type = VkPhysicalDeviceShaderCoreProperties2AMD;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderCoreProperties2AMD;

    VkPhysicalDeviceShaderCoreProperties2AMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCoherentMemoryFeaturesAMD
{
    using struct_type = VkPhysicalDeviceCoherentMemoryFeaturesAMD;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCoherentMemoryFeaturesAMD;

    VkPhysicalDeviceCoherentMemoryFeaturesAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT;

    VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMemoryBudgetPropertiesEXT
{
    using struct_type = VkPhysicalDeviceMemoryBudgetPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMemoryBudgetPropertiesEXT;

    VkPhysicalDeviceMemoryBudgetPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkDeviceSize> heapBudget;
    PointerDecoder<VkDeviceSize> heapUsage;
};

struct Decoded_VkPhysicalDeviceMemoryPriorityFeaturesEXT
{
    using struct_type = VkPhysicalDeviceMemoryPriorityFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMemoryPriorityFeaturesEXT;

    VkPhysicalDeviceMemoryPriorityFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryPriorityAllocateInfoEXT
{
    using struct_type = VkMemoryPriorityAllocateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMemoryPriorityAllocateInfoEXT;

    VkMemoryPriorityAllocateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV
{
    using struct_type = VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV;

    VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceBufferDeviceAddressFeaturesEXT
{
    using struct_type = VkPhysicalDeviceBufferDeviceAddressFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceBufferDeviceAddressFeaturesEXT;

    VkPhysicalDeviceBufferDeviceAddressFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBufferDeviceAddressCreateInfoEXT
{
    using struct_type = VkBufferDeviceAddressCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkBufferDeviceAddressCreateInfoEXT;

    VkBufferDeviceAddressCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkValidationFeaturesEXT
{
    using struct_type = VkValidationFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkValidationFeaturesEXT;

    VkValidationFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkValidationFeatureEnableEXT> pEnabledValidationFeatures;
    PointerDecoder<VkValidationFeatureDisableEXT> pDisabledValidationFeatures;
};

struct Decoded_VkCooperativeMatrixPropertiesNV
{
    using struct_type = VkCooperativeMatrixPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkCooperativeMatrixPropertiesNV;

    VkCooperativeMatrixPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixFeaturesNV
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixFeaturesNV;

    VkPhysicalDeviceCooperativeMatrixFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixPropertiesNV
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixPropertiesNV;

    VkPhysicalDeviceCooperativeMatrixPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCoverageReductionModeFeaturesNV
{
    using struct_type = VkPhysicalDeviceCoverageReductionModeFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCoverageReductionModeFeaturesNV;

    VkPhysicalDeviceCoverageReductionModeFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineCoverageReductionStateCreateInfoNV
{
    using struct_type = VkPipelineCoverageReductionStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineCoverageReductionStateCreateInfoNV;

    VkPipelineCoverageReductionStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkFramebufferMixedSamplesCombinationNV
{
    using struct_type = VkFramebufferMixedSamplesCombinationNV;
    using api_element = schema::vulkan::api_elements::VkFramebufferMixedSamplesCombinationNV;

    VkFramebufferMixedSamplesCombinationNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT
{
    using struct_type = VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT;

    VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceYcbcrImageArraysFeaturesEXT
{
    using struct_type = VkPhysicalDeviceYcbcrImageArraysFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceYcbcrImageArraysFeaturesEXT;

    VkPhysicalDeviceYcbcrImageArraysFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceProvokingVertexFeaturesEXT
{
    using struct_type = VkPhysicalDeviceProvokingVertexFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceProvokingVertexFeaturesEXT;

    VkPhysicalDeviceProvokingVertexFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceProvokingVertexPropertiesEXT
{
    using struct_type = VkPhysicalDeviceProvokingVertexPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceProvokingVertexPropertiesEXT;

    VkPhysicalDeviceProvokingVertexPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineRasterizationProvokingVertexStateCreateInfoEXT
{
    using struct_type = VkPipelineRasterizationProvokingVertexStateCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineRasterizationProvokingVertexStateCreateInfoEXT;

    VkPipelineRasterizationProvokingVertexStateCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSurfaceFullScreenExclusiveInfoEXT
{
    using struct_type = VkSurfaceFullScreenExclusiveInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSurfaceFullScreenExclusiveInfoEXT;

    VkSurfaceFullScreenExclusiveInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSurfaceCapabilitiesFullScreenExclusiveEXT
{
    using struct_type = VkSurfaceCapabilitiesFullScreenExclusiveEXT;
    using api_element = schema::vulkan::api_elements::VkSurfaceCapabilitiesFullScreenExclusiveEXT;

    VkSurfaceCapabilitiesFullScreenExclusiveEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSurfaceFullScreenExclusiveWin32InfoEXT
{
    using struct_type = VkSurfaceFullScreenExclusiveWin32InfoEXT;
    using api_element = schema::vulkan::api_elements::VkSurfaceFullScreenExclusiveWin32InfoEXT;

    VkSurfaceFullScreenExclusiveWin32InfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t hmonitor{ 0 };
};

struct Decoded_VkHeadlessSurfaceCreateInfoEXT
{
    using struct_type = VkHeadlessSurfaceCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkHeadlessSurfaceCreateInfoEXT;

    VkHeadlessSurfaceCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderAtomicFloatFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderAtomicFloatFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderAtomicFloatFeaturesEXT;

    VkPhysicalDeviceShaderAtomicFloatFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExtendedDynamicStateFeaturesEXT
{
    using struct_type = VkPhysicalDeviceExtendedDynamicStateFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExtendedDynamicStateFeaturesEXT;

    VkPhysicalDeviceExtendedDynamicStateFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMapMemoryPlacedFeaturesEXT
{
    using struct_type = VkPhysicalDeviceMapMemoryPlacedFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMapMemoryPlacedFeaturesEXT;

    VkPhysicalDeviceMapMemoryPlacedFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMapMemoryPlacedPropertiesEXT
{
    using struct_type = VkPhysicalDeviceMapMemoryPlacedPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMapMemoryPlacedPropertiesEXT;

    VkPhysicalDeviceMapMemoryPlacedPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryMapPlacedInfoEXT
{
    using struct_type = VkMemoryMapPlacedInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMemoryMapPlacedInfoEXT;

    VkMemoryMapPlacedInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pPlacedAddress{ 0 };
};

struct Decoded_VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT;

    VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV
{
    using struct_type = VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV;

    VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV
{
    using struct_type = VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV;

    VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkGraphicsShaderGroupCreateInfoNV
{
    using struct_type = VkGraphicsShaderGroupCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkGraphicsShaderGroupCreateInfoNV;

    VkGraphicsShaderGroupCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineShaderStageCreateInfo>* pStages{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineVertexInputStateCreateInfo>* pVertexInputState{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineTessellationStateCreateInfo>* pTessellationState{ nullptr };
};

struct Decoded_VkGraphicsPipelineShaderGroupsCreateInfoNV
{
    using struct_type = VkGraphicsPipelineShaderGroupsCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkGraphicsPipelineShaderGroupsCreateInfoNV;

    VkGraphicsPipelineShaderGroupsCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkGraphicsShaderGroupCreateInfoNV>* pGroups{ nullptr };
    HandlePointerDecoder<VkPipeline> pPipelines;
};

struct Decoded_VkBindShaderGroupIndirectCommandNV
{
    using struct_type = VkBindShaderGroupIndirectCommandNV;
    using api_element = schema::vulkan::api_elements::VkBindShaderGroupIndirectCommandNV;

    VkBindShaderGroupIndirectCommandNV* decoded_value{ nullptr };
};

struct Decoded_VkBindIndexBufferIndirectCommandNV
{
    using struct_type = VkBindIndexBufferIndirectCommandNV;
    using api_element = schema::vulkan::api_elements::VkBindIndexBufferIndirectCommandNV;

    VkBindIndexBufferIndirectCommandNV* decoded_value{ nullptr };
};

struct Decoded_VkBindVertexBufferIndirectCommandNV
{
    using struct_type = VkBindVertexBufferIndirectCommandNV;
    using api_element = schema::vulkan::api_elements::VkBindVertexBufferIndirectCommandNV;

    VkBindVertexBufferIndirectCommandNV* decoded_value{ nullptr };
};

struct Decoded_VkSetStateFlagsIndirectCommandNV
{
    using struct_type = VkSetStateFlagsIndirectCommandNV;
    using api_element = schema::vulkan::api_elements::VkSetStateFlagsIndirectCommandNV;

    VkSetStateFlagsIndirectCommandNV* decoded_value{ nullptr };
};

struct Decoded_VkIndirectCommandsStreamNV
{
    using struct_type = VkIndirectCommandsStreamNV;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsStreamNV;

    VkIndirectCommandsStreamNV* decoded_value{ nullptr };

    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkIndirectCommandsLayoutTokenNV
{
    using struct_type = VkIndirectCommandsLayoutTokenNV;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsLayoutTokenNV;

    VkIndirectCommandsLayoutTokenNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pushconstantPipelineLayout{ format::kNullHandleId };
    PointerDecoder<VkIndexType> pIndexTypes;
    PointerDecoder<uint32_t> pIndexTypeValues;
};

struct Decoded_VkIndirectCommandsLayoutCreateInfoNV
{
    using struct_type = VkIndirectCommandsLayoutCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsLayoutCreateInfoNV;

    VkIndirectCommandsLayoutCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkIndirectCommandsLayoutTokenNV>* pTokens{ nullptr };
    PointerDecoder<uint32_t> pStreamStrides;
};

struct Decoded_VkGeneratedCommandsInfoNV
{
    using struct_type = VkGeneratedCommandsInfoNV;
    using api_element = schema::vulkan::api_elements::VkGeneratedCommandsInfoNV;

    VkGeneratedCommandsInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
    format::HandleId indirectCommandsLayout{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkIndirectCommandsStreamNV>* pStreams{ nullptr };
    format::HandleId preprocessBuffer{ format::kNullHandleId };
    format::HandleId sequencesCountBuffer{ format::kNullHandleId };
    format::HandleId sequencesIndexBuffer{ format::kNullHandleId };
};

struct Decoded_VkGeneratedCommandsMemoryRequirementsInfoNV
{
    using struct_type = VkGeneratedCommandsMemoryRequirementsInfoNV;
    using api_element = schema::vulkan::api_elements::VkGeneratedCommandsMemoryRequirementsInfoNV;

    VkGeneratedCommandsMemoryRequirementsInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
    format::HandleId indirectCommandsLayout{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceInheritedViewportScissorFeaturesNV
{
    using struct_type = VkPhysicalDeviceInheritedViewportScissorFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceInheritedViewportScissorFeaturesNV;

    VkPhysicalDeviceInheritedViewportScissorFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCommandBufferInheritanceViewportScissorInfoNV
{
    using struct_type = VkCommandBufferInheritanceViewportScissorInfoNV;
    using api_element = schema::vulkan::api_elements::VkCommandBufferInheritanceViewportScissorInfoNV;

    VkCommandBufferInheritanceViewportScissorInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkViewport>* pViewportDepths{ nullptr };
};

struct Decoded_VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT
{
    using struct_type = VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT;

    VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderPassTransformBeginInfoQCOM
{
    using struct_type = VkRenderPassTransformBeginInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkRenderPassTransformBeginInfoQCOM;

    VkRenderPassTransformBeginInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCommandBufferInheritanceRenderPassTransformInfoQCOM
{
    using struct_type = VkCommandBufferInheritanceRenderPassTransformInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkCommandBufferInheritanceRenderPassTransformInfoQCOM;

    VkCommandBufferInheritanceRenderPassTransformInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkRect2D* renderArea{ nullptr };
};

struct Decoded_VkPhysicalDeviceDepthBiasControlFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDepthBiasControlFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDepthBiasControlFeaturesEXT;

    VkPhysicalDeviceDepthBiasControlFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDepthBiasInfoEXT
{
    using struct_type = VkDepthBiasInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDepthBiasInfoEXT;

    VkDepthBiasInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDepthBiasRepresentationInfoEXT
{
    using struct_type = VkDepthBiasRepresentationInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDepthBiasRepresentationInfoEXT;

    VkDepthBiasRepresentationInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDeviceMemoryReportFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDeviceMemoryReportFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDeviceMemoryReportFeaturesEXT;

    VkPhysicalDeviceDeviceMemoryReportFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceMemoryReportCallbackDataEXT
{
    using struct_type = VkDeviceMemoryReportCallbackDataEXT;
    using api_element = schema::vulkan::api_elements::VkDeviceMemoryReportCallbackDataEXT;

    VkDeviceMemoryReportCallbackDataEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t objectHandle{ 0 };
};

struct Decoded_VkDeviceDeviceMemoryReportCreateInfoEXT
{
    using struct_type = VkDeviceDeviceMemoryReportCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDeviceDeviceMemoryReportCreateInfoEXT;

    VkDeviceDeviceMemoryReportCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pfnUserCallback{ 0 };
    uint64_t pUserData{ 0 };
};

struct Decoded_VkPhysicalDeviceCustomBorderColorPropertiesEXT
{
    using struct_type = VkPhysicalDeviceCustomBorderColorPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCustomBorderColorPropertiesEXT;

    VkPhysicalDeviceCustomBorderColorPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCustomBorderColorFeaturesEXT
{
    using struct_type = VkPhysicalDeviceCustomBorderColorFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCustomBorderColorFeaturesEXT;

    VkPhysicalDeviceCustomBorderColorFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT
{
    using struct_type = VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT;

    VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePresentBarrierFeaturesNV
{
    using struct_type = VkPhysicalDevicePresentBarrierFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePresentBarrierFeaturesNV;

    VkPhysicalDevicePresentBarrierFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSurfaceCapabilitiesPresentBarrierNV
{
    using struct_type = VkSurfaceCapabilitiesPresentBarrierNV;
    using api_element = schema::vulkan::api_elements::VkSurfaceCapabilitiesPresentBarrierNV;

    VkSurfaceCapabilitiesPresentBarrierNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSwapchainPresentBarrierCreateInfoNV
{
    using struct_type = VkSwapchainPresentBarrierCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkSwapchainPresentBarrierCreateInfoNV;

    VkSwapchainPresentBarrierCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDiagnosticsConfigFeaturesNV
{
    using struct_type = VkPhysicalDeviceDiagnosticsConfigFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDiagnosticsConfigFeaturesNV;

    VkPhysicalDeviceDiagnosticsConfigFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceDiagnosticsConfigCreateInfoNV
{
    using struct_type = VkDeviceDiagnosticsConfigCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkDeviceDiagnosticsConfigCreateInfoNV;

    VkDeviceDiagnosticsConfigCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerfHintInfoQCOM
{
    using struct_type = VkPerfHintInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkPerfHintInfoQCOM;

    VkPerfHintInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceQueuePerfHintFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceQueuePerfHintFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceQueuePerfHintFeaturesQCOM;

    VkPhysicalDeviceQueuePerfHintFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceQueuePerfHintPropertiesQCOM
{
    using struct_type = VkPhysicalDeviceQueuePerfHintPropertiesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceQueuePerfHintPropertiesQCOM;

    VkPhysicalDeviceQueuePerfHintPropertiesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageProcessing3FeaturesQCOM
{
    using struct_type = VkPhysicalDeviceImageProcessing3FeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageProcessing3FeaturesQCOM;

    VkPhysicalDeviceImageProcessing3FeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM;

    VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM
{
    using struct_type = VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM;

    VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderSplitBarrierFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderSplitBarrierFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderSplitBarrierFeaturesEXT;

    VkPhysicalDeviceShaderSplitBarrierFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderSplitBarrierPropertiesEXT
{
    using struct_type = VkPhysicalDeviceShaderSplitBarrierPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderSplitBarrierPropertiesEXT;

    VkPhysicalDeviceShaderSplitBarrierPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTileShadingFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceTileShadingFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTileShadingFeaturesQCOM;

    VkPhysicalDeviceTileShadingFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTileShadingPropertiesQCOM
{
    using struct_type = VkPhysicalDeviceTileShadingPropertiesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTileShadingPropertiesQCOM;

    VkPhysicalDeviceTileShadingPropertiesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* tileGranularity{ nullptr };
    Decoded_VkExtent2D* maxTileShadingRate{ nullptr };
};

struct Decoded_VkRenderPassTileShadingCreateInfoQCOM
{
    using struct_type = VkRenderPassTileShadingCreateInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkRenderPassTileShadingCreateInfoQCOM;

    VkRenderPassTileShadingCreateInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* tileApronSize{ nullptr };
};

struct Decoded_VkPerTileBeginInfoQCOM
{
    using struct_type = VkPerTileBeginInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkPerTileBeginInfoQCOM;

    VkPerTileBeginInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerTileEndInfoQCOM
{
    using struct_type = VkPerTileEndInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkPerTileEndInfoQCOM;

    VkPerTileEndInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDispatchTileInfoQCOM
{
    using struct_type = VkDispatchTileInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkDispatchTileInfoQCOM;

    VkDispatchTileInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorBufferPropertiesEXT
{
    using struct_type = VkPhysicalDeviceDescriptorBufferPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorBufferPropertiesEXT;

    VkPhysicalDeviceDescriptorBufferPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorBufferFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDescriptorBufferFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorBufferFeaturesEXT;

    VkPhysicalDeviceDescriptorBufferFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorAddressInfoEXT
{
    using struct_type = VkDescriptorAddressInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorAddressInfoEXT;

    VkDescriptorAddressInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorBufferBindingInfoEXT
{
    using struct_type = VkDescriptorBufferBindingInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorBufferBindingInfoEXT;

    VkDescriptorBufferBindingInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorBufferBindingPushDescriptorBufferHandleEXT
{
    using struct_type = VkDescriptorBufferBindingPushDescriptorBufferHandleEXT;
    using api_element = schema::vulkan::api_elements::VkDescriptorBufferBindingPushDescriptorBufferHandleEXT;

    VkDescriptorBufferBindingPushDescriptorBufferHandleEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkBufferCaptureDescriptorDataInfoEXT
{
    using struct_type = VkBufferCaptureDescriptorDataInfoEXT;
    using api_element = schema::vulkan::api_elements::VkBufferCaptureDescriptorDataInfoEXT;

    VkBufferCaptureDescriptorDataInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkImageCaptureDescriptorDataInfoEXT
{
    using struct_type = VkImageCaptureDescriptorDataInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImageCaptureDescriptorDataInfoEXT;

    VkImageCaptureDescriptorDataInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId image{ format::kNullHandleId };
};

struct Decoded_VkImageViewCaptureDescriptorDataInfoEXT
{
    using struct_type = VkImageViewCaptureDescriptorDataInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImageViewCaptureDescriptorDataInfoEXT;

    VkImageViewCaptureDescriptorDataInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId imageView{ format::kNullHandleId };
};

struct Decoded_VkSamplerCaptureDescriptorDataInfoEXT
{
    using struct_type = VkSamplerCaptureDescriptorDataInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSamplerCaptureDescriptorDataInfoEXT;

    VkSamplerCaptureDescriptorDataInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId sampler{ format::kNullHandleId };
};

struct Decoded_VkOpaqueCaptureDescriptorDataCreateInfoEXT
{
    using struct_type = VkOpaqueCaptureDescriptorDataCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkOpaqueCaptureDescriptorDataCreateInfoEXT;

    VkOpaqueCaptureDescriptorDataCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t opaqueCaptureDescriptorData{ 0 };
};

struct Decoded_VkAccelerationStructureCaptureDescriptorDataInfoEXT
{
    using struct_type = VkAccelerationStructureCaptureDescriptorDataInfoEXT;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureCaptureDescriptorDataInfoEXT;

    VkAccelerationStructureCaptureDescriptorDataInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId accelerationStructure{ format::kNullHandleId };
    format::HandleId accelerationStructureNV{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT
{
    using struct_type = VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT;

    VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT
{
    using struct_type = VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT;

    VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT
{
    using struct_type = VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT;

    VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkGraphicsPipelineLibraryCreateInfoEXT
{
    using struct_type = VkGraphicsPipelineLibraryCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkGraphicsPipelineLibraryCreateInfoEXT;

    VkGraphicsPipelineLibraryCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD
{
    using struct_type = VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD;

    VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV
{
    using struct_type = VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV;

    VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV
{
    using struct_type = VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV;

    VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineFragmentShadingRateEnumStateCreateInfoNV
{
    using struct_type = VkPipelineFragmentShadingRateEnumStateCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineFragmentShadingRateEnumStateCreateInfoNV;

    VkPipelineFragmentShadingRateEnumStateCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkFragmentShadingRateCombinerOpKHR> combinerOps;
};

struct Decoded_VkAccelerationStructureGeometryMotionTrianglesDataNV
{
    using struct_type = VkAccelerationStructureGeometryMotionTrianglesDataNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureGeometryMotionTrianglesDataNV;

    VkAccelerationStructureGeometryMotionTrianglesDataNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* vertexData{ nullptr };
};

struct Decoded_VkAccelerationStructureMotionInfoNV
{
    using struct_type = VkAccelerationStructureMotionInfoNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureMotionInfoNV;

    VkAccelerationStructureMotionInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAccelerationStructureMatrixMotionInstanceNV
{
    using struct_type = VkAccelerationStructureMatrixMotionInstanceNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureMatrixMotionInstanceNV;

    VkAccelerationStructureMatrixMotionInstanceNV* decoded_value{ nullptr };

    Decoded_VkTransformMatrixKHR* transformT0{ nullptr };
    Decoded_VkTransformMatrixKHR* transformT1{ nullptr };
};

struct Decoded_VkSRTDataNV
{
    using struct_type = VkSRTDataNV;
    using api_element = schema::vulkan::api_elements::VkSRTDataNV;

    VkSRTDataNV* decoded_value{ nullptr };
};

struct Decoded_VkAccelerationStructureSRTMotionInstanceNV
{
    using struct_type = VkAccelerationStructureSRTMotionInstanceNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureSRTMotionInstanceNV;

    VkAccelerationStructureSRTMotionInstanceNV* decoded_value{ nullptr };

    Decoded_VkSRTDataNV* transformT0{ nullptr };
    Decoded_VkSRTDataNV* transformT1{ nullptr };
};

struct Decoded_VkAccelerationStructureMotionInstanceDataNV
{
    using struct_type = VkAccelerationStructureMotionInstanceDataNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureMotionInstanceDataNV;

    VkAccelerationStructureMotionInstanceDataNV* decoded_value{ nullptr };

    Decoded_VkAccelerationStructureInstanceKHR* staticInstance{ nullptr };
    Decoded_VkAccelerationStructureMatrixMotionInstanceNV* matrixMotionInstance{ nullptr };
    Decoded_VkAccelerationStructureSRTMotionInstanceNV* srtMotionInstance{ nullptr };
};

struct Decoded_VkAccelerationStructureMotionInstanceNV
{
    using struct_type = VkAccelerationStructureMotionInstanceNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureMotionInstanceNV;

    VkAccelerationStructureMotionInstanceNV* decoded_value{ nullptr };

    Decoded_VkAccelerationStructureMotionInstanceDataNV* data{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingMotionBlurFeaturesNV
{
    using struct_type = VkPhysicalDeviceRayTracingMotionBlurFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingMotionBlurFeaturesNV;

    VkPhysicalDeviceRayTracingMotionBlurFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT
{
    using struct_type = VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT;

    VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentDensityMap2FeaturesEXT
{
    using struct_type = VkPhysicalDeviceFragmentDensityMap2FeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentDensityMap2FeaturesEXT;

    VkPhysicalDeviceFragmentDensityMap2FeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentDensityMap2PropertiesEXT
{
    using struct_type = VkPhysicalDeviceFragmentDensityMap2PropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentDensityMap2PropertiesEXT;

    VkPhysicalDeviceFragmentDensityMap2PropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCopyCommandTransformInfoQCOM
{
    using struct_type = VkCopyCommandTransformInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkCopyCommandTransformInfoQCOM;

    VkCopyCommandTransformInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageCompressionControlFeaturesEXT
{
    using struct_type = VkPhysicalDeviceImageCompressionControlFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageCompressionControlFeaturesEXT;

    VkPhysicalDeviceImageCompressionControlFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageCompressionControlEXT
{
    using struct_type = VkImageCompressionControlEXT;
    using api_element = schema::vulkan::api_elements::VkImageCompressionControlEXT;

    VkImageCompressionControlEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkImageCompressionFixedRateFlagsEXT> pFixedRateFlags;
};

struct Decoded_VkImageCompressionPropertiesEXT
{
    using struct_type = VkImageCompressionPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkImageCompressionPropertiesEXT;

    VkImageCompressionPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT
{
    using struct_type = VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT;

    VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevice4444FormatsFeaturesEXT
{
    using struct_type = VkPhysicalDevice4444FormatsFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevice4444FormatsFeaturesEXT;

    VkPhysicalDevice4444FormatsFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFaultFeaturesEXT
{
    using struct_type = VkPhysicalDeviceFaultFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFaultFeaturesEXT;

    VkPhysicalDeviceFaultFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceFaultCountsEXT
{
    using struct_type = VkDeviceFaultCountsEXT;
    using api_element = schema::vulkan::api_elements::VkDeviceFaultCountsEXT;

    VkDeviceFaultCountsEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceFaultInfoEXT
{
    using struct_type = VkDeviceFaultInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDeviceFaultInfoEXT;

    VkDeviceFaultInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder description;
    StructPointerDecoder<Decoded_VkDeviceFaultAddressInfoKHR>* pAddressInfos{ nullptr };
    StructPointerDecoder<Decoded_VkDeviceFaultVendorInfoKHR>* pVendorInfos{ nullptr };
    uint64_t pVendorBinaryData{ 0 };
};

struct Decoded_VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT
{
    using struct_type = VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT;

    VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT
{
    using struct_type = VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT;

    VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDirectFBSurfaceCreateInfoEXT
{
    using struct_type = VkDirectFBSurfaceCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDirectFBSurfaceCreateInfoEXT;

    VkDirectFBSurfaceCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t dfb{ 0 };
    uint64_t surface{ 0 };
};

struct Decoded_VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT
{
    using struct_type = VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT;

    VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMutableDescriptorTypeListEXT
{
    using struct_type = VkMutableDescriptorTypeListEXT;
    using api_element = schema::vulkan::api_elements::VkMutableDescriptorTypeListEXT;

    VkMutableDescriptorTypeListEXT* decoded_value{ nullptr };

    PointerDecoder<VkDescriptorType> pDescriptorTypes;
};

struct Decoded_VkMutableDescriptorTypeCreateInfoEXT
{
    using struct_type = VkMutableDescriptorTypeCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMutableDescriptorTypeCreateInfoEXT;

    VkMutableDescriptorTypeCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkMutableDescriptorTypeListEXT>* pMutableDescriptorTypeLists{ nullptr };
};

struct Decoded_VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT
{
    using struct_type = VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT;

    VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVertexInputBindingDescription2EXT
{
    using struct_type = VkVertexInputBindingDescription2EXT;
    using api_element = schema::vulkan::api_elements::VkVertexInputBindingDescription2EXT;

    VkVertexInputBindingDescription2EXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVertexInputAttributeDescription2EXT
{
    using struct_type = VkVertexInputAttributeDescription2EXT;
    using api_element = schema::vulkan::api_elements::VkVertexInputAttributeDescription2EXT;

    VkVertexInputAttributeDescription2EXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDrmPropertiesEXT
{
    using struct_type = VkPhysicalDeviceDrmPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDrmPropertiesEXT;

    VkPhysicalDeviceDrmPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceAddressBindingReportFeaturesEXT
{
    using struct_type = VkPhysicalDeviceAddressBindingReportFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceAddressBindingReportFeaturesEXT;

    VkPhysicalDeviceAddressBindingReportFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceAddressBindingCallbackDataEXT
{
    using struct_type = VkDeviceAddressBindingCallbackDataEXT;
    using api_element = schema::vulkan::api_elements::VkDeviceAddressBindingCallbackDataEXT;

    VkDeviceAddressBindingCallbackDataEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDepthClipControlFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDepthClipControlFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDepthClipControlFeaturesEXT;

    VkPhysicalDeviceDepthClipControlFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineViewportDepthClipControlCreateInfoEXT
{
    using struct_type = VkPipelineViewportDepthClipControlCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineViewportDepthClipControlCreateInfoEXT;

    VkPipelineViewportDepthClipControlCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT
{
    using struct_type = VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT;

    VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImportMemoryZirconHandleInfoFUCHSIA
{
    using struct_type = VkImportMemoryZirconHandleInfoFUCHSIA;
    using api_element = schema::vulkan::api_elements::VkImportMemoryZirconHandleInfoFUCHSIA;

    VkImportMemoryZirconHandleInfoFUCHSIA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryZirconHandlePropertiesFUCHSIA
{
    using struct_type = VkMemoryZirconHandlePropertiesFUCHSIA;
    using api_element = schema::vulkan::api_elements::VkMemoryZirconHandlePropertiesFUCHSIA;

    VkMemoryZirconHandlePropertiesFUCHSIA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryGetZirconHandleInfoFUCHSIA
{
    using struct_type = VkMemoryGetZirconHandleInfoFUCHSIA;
    using api_element = schema::vulkan::api_elements::VkMemoryGetZirconHandleInfoFUCHSIA;

    VkMemoryGetZirconHandleInfoFUCHSIA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkImportSemaphoreZirconHandleInfoFUCHSIA
{
    using struct_type = VkImportSemaphoreZirconHandleInfoFUCHSIA;
    using api_element = schema::vulkan::api_elements::VkImportSemaphoreZirconHandleInfoFUCHSIA;

    VkImportSemaphoreZirconHandleInfoFUCHSIA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId semaphore{ format::kNullHandleId };
};

struct Decoded_VkSemaphoreGetZirconHandleInfoFUCHSIA
{
    using struct_type = VkSemaphoreGetZirconHandleInfoFUCHSIA;
    using api_element = schema::vulkan::api_elements::VkSemaphoreGetZirconHandleInfoFUCHSIA;

    VkSemaphoreGetZirconHandleInfoFUCHSIA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId semaphore{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceInvocationMaskFeaturesHUAWEI
{
    using struct_type = VkPhysicalDeviceInvocationMaskFeaturesHUAWEI;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceInvocationMaskFeaturesHUAWEI;

    VkPhysicalDeviceInvocationMaskFeaturesHUAWEI* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryGetRemoteAddressInfoNV
{
    using struct_type = VkMemoryGetRemoteAddressInfoNV;
    using api_element = schema::vulkan::api_elements::VkMemoryGetRemoteAddressInfoNV;

    VkMemoryGetRemoteAddressInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceExternalMemoryRDMAFeaturesNV
{
    using struct_type = VkPhysicalDeviceExternalMemoryRDMAFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalMemoryRDMAFeaturesNV;

    VkPhysicalDeviceExternalMemoryRDMAFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFrameBoundaryFeaturesEXT
{
    using struct_type = VkPhysicalDeviceFrameBoundaryFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFrameBoundaryFeaturesEXT;

    VkPhysicalDeviceFrameBoundaryFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkFrameBoundaryEXT
{
    using struct_type = VkFrameBoundaryEXT;
    using api_element = schema::vulkan::api_elements::VkFrameBoundaryEXT;

    VkFrameBoundaryEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkImage> pImages;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<uint8_t> pTag;
};

struct Decoded_VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT
{
    using struct_type = VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT;

    VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSubpassResolvePerformanceQueryEXT
{
    using struct_type = VkSubpassResolvePerformanceQueryEXT;
    using api_element = schema::vulkan::api_elements::VkSubpassResolvePerformanceQueryEXT;

    VkSubpassResolvePerformanceQueryEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMultisampledRenderToSingleSampledInfoEXT
{
    using struct_type = VkMultisampledRenderToSingleSampledInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMultisampledRenderToSingleSampledInfoEXT;

    VkMultisampledRenderToSingleSampledInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExtendedDynamicState2FeaturesEXT
{
    using struct_type = VkPhysicalDeviceExtendedDynamicState2FeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExtendedDynamicState2FeaturesEXT;

    VkPhysicalDeviceExtendedDynamicState2FeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkScreenSurfaceCreateInfoQNX
{
    using struct_type = VkScreenSurfaceCreateInfoQNX;
    using api_element = schema::vulkan::api_elements::VkScreenSurfaceCreateInfoQNX;

    VkScreenSurfaceCreateInfoQNX* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t context{ 0 };
    uint64_t window{ 0 };
};

struct Decoded_VkPhysicalDeviceColorWriteEnableFeaturesEXT
{
    using struct_type = VkPhysicalDeviceColorWriteEnableFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceColorWriteEnableFeaturesEXT;

    VkPhysicalDeviceColorWriteEnableFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineColorWriteCreateInfoEXT
{
    using struct_type = VkPipelineColorWriteCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineColorWriteCreateInfoEXT;

    VkPipelineColorWriteCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkBool32> pColorWriteEnables;
};

struct Decoded_VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT
{
    using struct_type = VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT;

    VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE
{
    using struct_type = VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE;

    VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeRgbConversionCapabilitiesVALVE
{
    using struct_type = VkVideoEncodeRgbConversionCapabilitiesVALVE;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeRgbConversionCapabilitiesVALVE;

    VkVideoEncodeRgbConversionCapabilitiesVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeProfileRgbConversionInfoVALVE
{
    using struct_type = VkVideoEncodeProfileRgbConversionInfoVALVE;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeProfileRgbConversionInfoVALVE;

    VkVideoEncodeProfileRgbConversionInfoVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkVideoEncodeSessionRgbConversionCreateInfoVALVE
{
    using struct_type = VkVideoEncodeSessionRgbConversionCreateInfoVALVE;
    using api_element = schema::vulkan::api_elements::VkVideoEncodeSessionRgbConversionCreateInfoVALVE;

    VkVideoEncodeSessionRgbConversionCreateInfoVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageViewMinLodFeaturesEXT
{
    using struct_type = VkPhysicalDeviceImageViewMinLodFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageViewMinLodFeaturesEXT;

    VkPhysicalDeviceImageViewMinLodFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageViewMinLodCreateInfoEXT
{
    using struct_type = VkImageViewMinLodCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImageViewMinLodCreateInfoEXT;

    VkImageViewMinLodCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMultiDrawFeaturesEXT
{
    using struct_type = VkPhysicalDeviceMultiDrawFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultiDrawFeaturesEXT;

    VkPhysicalDeviceMultiDrawFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMultiDrawPropertiesEXT
{
    using struct_type = VkPhysicalDeviceMultiDrawPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultiDrawPropertiesEXT;

    VkPhysicalDeviceMultiDrawPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMultiDrawInfoEXT
{
    using struct_type = VkMultiDrawInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMultiDrawInfoEXT;

    VkMultiDrawInfoEXT* decoded_value{ nullptr };
};

struct Decoded_VkMultiDrawIndexedInfoEXT
{
    using struct_type = VkMultiDrawIndexedInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMultiDrawIndexedInfoEXT;

    VkMultiDrawIndexedInfoEXT* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceImage2DViewOf3DFeaturesEXT
{
    using struct_type = VkPhysicalDeviceImage2DViewOf3DFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImage2DViewOf3DFeaturesEXT;

    VkPhysicalDeviceImage2DViewOf3DFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderTileImageFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderTileImageFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderTileImageFeaturesEXT;

    VkPhysicalDeviceShaderTileImageFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderTileImagePropertiesEXT
{
    using struct_type = VkPhysicalDeviceShaderTileImagePropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderTileImagePropertiesEXT;

    VkPhysicalDeviceShaderTileImagePropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMicromapUsageEXT
{
    using struct_type = VkMicromapUsageEXT;
    using api_element = schema::vulkan::api_elements::VkMicromapUsageEXT;

    VkMicromapUsageEXT* decoded_value{ nullptr };
};

struct Decoded_VkMicromapBuildInfoEXT
{
    using struct_type = VkMicromapBuildInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMicromapBuildInfoEXT;

    VkMicromapBuildInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId dstMicromap{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkMicromapUsageEXT>* pUsageCounts{ nullptr };
    StructPointerDecoder<Decoded_VkMicromapUsageEXT*>* ppUsageCounts{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* data{ nullptr };
    Decoded_VkDeviceOrHostAddressKHR* scratchData{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* triangleArray{ nullptr };
};

struct Decoded_VkMicromapCreateInfoEXT
{
    using struct_type = VkMicromapCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMicromapCreateInfoEXT;

    VkMicromapCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceOpacityMicromapFeaturesEXT
{
    using struct_type = VkPhysicalDeviceOpacityMicromapFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceOpacityMicromapFeaturesEXT;

    VkPhysicalDeviceOpacityMicromapFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceOpacityMicromapPropertiesEXT
{
    using struct_type = VkPhysicalDeviceOpacityMicromapPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceOpacityMicromapPropertiesEXT;

    VkPhysicalDeviceOpacityMicromapPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMicromapVersionInfoEXT
{
    using struct_type = VkMicromapVersionInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMicromapVersionInfoEXT;

    VkMicromapVersionInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pVersionData;
};

struct Decoded_VkCopyMicromapToMemoryInfoEXT
{
    using struct_type = VkCopyMicromapToMemoryInfoEXT;
    using api_element = schema::vulkan::api_elements::VkCopyMicromapToMemoryInfoEXT;

    VkCopyMicromapToMemoryInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId src{ format::kNullHandleId };
    Decoded_VkDeviceOrHostAddressKHR* dst{ nullptr };
};

struct Decoded_VkCopyMemoryToMicromapInfoEXT
{
    using struct_type = VkCopyMemoryToMicromapInfoEXT;
    using api_element = schema::vulkan::api_elements::VkCopyMemoryToMicromapInfoEXT;

    VkCopyMemoryToMicromapInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* src{ nullptr };
    format::HandleId dst{ format::kNullHandleId };
};

struct Decoded_VkCopyMicromapInfoEXT
{
    using struct_type = VkCopyMicromapInfoEXT;
    using api_element = schema::vulkan::api_elements::VkCopyMicromapInfoEXT;

    VkCopyMicromapInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId src{ format::kNullHandleId };
    format::HandleId dst{ format::kNullHandleId };
};

struct Decoded_VkMicromapBuildSizesInfoEXT
{
    using struct_type = VkMicromapBuildSizesInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMicromapBuildSizesInfoEXT;

    VkMicromapBuildSizesInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAccelerationStructureTrianglesOpacityMicromapEXT
{
    using struct_type = VkAccelerationStructureTrianglesOpacityMicromapEXT;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureTrianglesOpacityMicromapEXT;

    VkAccelerationStructureTrianglesOpacityMicromapEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* indexBuffer{ nullptr };
    StructPointerDecoder<Decoded_VkMicromapUsageEXT>* pUsageCounts{ nullptr };
    StructPointerDecoder<Decoded_VkMicromapUsageEXT*>* ppUsageCounts{ nullptr };
    format::HandleId micromap{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceDisplacementMicromapFeaturesNV
{
    using struct_type = VkPhysicalDeviceDisplacementMicromapFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDisplacementMicromapFeaturesNV;

    VkPhysicalDeviceDisplacementMicromapFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDisplacementMicromapPropertiesNV
{
    using struct_type = VkPhysicalDeviceDisplacementMicromapPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDisplacementMicromapPropertiesNV;

    VkPhysicalDeviceDisplacementMicromapPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAccelerationStructureTrianglesDisplacementMicromapNV
{
    using struct_type = VkAccelerationStructureTrianglesDisplacementMicromapNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureTrianglesDisplacementMicromapNV;

    VkAccelerationStructureTrianglesDisplacementMicromapNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* displacementBiasAndScaleBuffer{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* displacementVectorBuffer{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* displacedMicromapPrimitiveFlags{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* indexBuffer{ nullptr };
    StructPointerDecoder<Decoded_VkMicromapUsageEXT>* pUsageCounts{ nullptr };
    StructPointerDecoder<Decoded_VkMicromapUsageEXT*>* ppUsageCounts{ nullptr };
    format::HandleId micromap{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI
{
    using struct_type = VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI;

    VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI
{
    using struct_type = VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI;

    VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> maxWorkGroupCount;
    PointerDecoder<uint32_t> maxWorkGroupSize;
};

struct Decoded_VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI
{
    using struct_type = VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI;

    VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceBorderColorSwizzleFeaturesEXT
{
    using struct_type = VkPhysicalDeviceBorderColorSwizzleFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceBorderColorSwizzleFeaturesEXT;

    VkPhysicalDeviceBorderColorSwizzleFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSamplerBorderColorComponentMappingCreateInfoEXT
{
    using struct_type = VkSamplerBorderColorComponentMappingCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkSamplerBorderColorComponentMappingCreateInfoEXT;

    VkSamplerBorderColorComponentMappingCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkComponentMapping* components{ nullptr };
};

struct Decoded_VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT
{
    using struct_type = VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT;

    VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderCorePropertiesARM
{
    using struct_type = VkPhysicalDeviceShaderCorePropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderCorePropertiesARM;

    VkPhysicalDeviceShaderCorePropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceQueueShaderCoreControlCreateInfoARM
{
    using struct_type = VkDeviceQueueShaderCoreControlCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDeviceQueueShaderCoreControlCreateInfoARM;

    VkDeviceQueueShaderCoreControlCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceSchedulingControlsFeaturesARM
{
    using struct_type = VkPhysicalDeviceSchedulingControlsFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSchedulingControlsFeaturesARM;

    VkPhysicalDeviceSchedulingControlsFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceSchedulingControlsPropertiesARM
{
    using struct_type = VkPhysicalDeviceSchedulingControlsPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSchedulingControlsPropertiesARM;

    VkPhysicalDeviceSchedulingControlsPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDispatchParametersARM
{
    using struct_type = VkDispatchParametersARM;
    using api_element = schema::vulkan::api_elements::VkDispatchParametersARM;

    VkDispatchParametersARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM
{
    using struct_type = VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM;

    VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT
{
    using struct_type = VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT;

    VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageViewSlicedCreateInfoEXT
{
    using struct_type = VkImageViewSlicedCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImageViewSlicedCreateInfoEXT;

    VkImageViewSlicedCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE
{
    using struct_type = VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE;

    VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorSetBindingReferenceVALVE
{
    using struct_type = VkDescriptorSetBindingReferenceVALVE;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetBindingReferenceVALVE;

    VkDescriptorSetBindingReferenceVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId descriptorSetLayout{ format::kNullHandleId };
};

struct Decoded_VkDescriptorSetLayoutHostMappingInfoVALVE
{
    using struct_type = VkDescriptorSetLayoutHostMappingInfoVALVE;
    using api_element = schema::vulkan::api_elements::VkDescriptorSetLayoutHostMappingInfoVALVE;

    VkDescriptorSetLayoutHostMappingInfoVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT
{
    using struct_type = VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT;

    VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRenderPassStripedFeaturesARM
{
    using struct_type = VkPhysicalDeviceRenderPassStripedFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRenderPassStripedFeaturesARM;

    VkPhysicalDeviceRenderPassStripedFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRenderPassStripedPropertiesARM
{
    using struct_type = VkPhysicalDeviceRenderPassStripedPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRenderPassStripedPropertiesARM;

    VkPhysicalDeviceRenderPassStripedPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* renderPassStripeGranularity{ nullptr };
};

struct Decoded_VkRenderPassStripeInfoARM
{
    using struct_type = VkRenderPassStripeInfoARM;
    using api_element = schema::vulkan::api_elements::VkRenderPassStripeInfoARM;

    VkRenderPassStripeInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkRect2D* stripeArea{ nullptr };
};

struct Decoded_VkRenderPassStripeBeginInfoARM
{
    using struct_type = VkRenderPassStripeBeginInfoARM;
    using api_element = schema::vulkan::api_elements::VkRenderPassStripeBeginInfoARM;

    VkRenderPassStripeBeginInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkRenderPassStripeInfoARM>* pStripeInfos{ nullptr };
};

struct Decoded_VkRenderPassStripeSubmitInfoARM
{
    using struct_type = VkRenderPassStripeSubmitInfoARM;
    using api_element = schema::vulkan::api_elements::VkRenderPassStripeSubmitInfoARM;

    VkRenderPassStripeSubmitInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkSemaphoreSubmitInfo>* pStripeSemaphoreInfos{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT
{
    using struct_type = VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT;

    VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT
{
    using struct_type = VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT;

    VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* fragmentDensityOffsetGranularity{ nullptr };
};

struct Decoded_VkRenderPassFragmentDensityMapOffsetEndInfoEXT
{
    using struct_type = VkRenderPassFragmentDensityMapOffsetEndInfoEXT;
    using api_element = schema::vulkan::api_elements::VkRenderPassFragmentDensityMapOffsetEndInfoEXT;

    VkRenderPassFragmentDensityMapOffsetEndInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkOffset2D>* pFragmentDensityOffsets{ nullptr };
};

struct Decoded_VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV
{
    using struct_type = VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV;

    VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkComputePipelineIndirectBufferInfoNV
{
    using struct_type = VkComputePipelineIndirectBufferInfoNV;
    using api_element = schema::vulkan::api_elements::VkComputePipelineIndirectBufferInfoNV;

    VkComputePipelineIndirectBufferInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineIndirectDeviceAddressInfoNV
{
    using struct_type = VkPipelineIndirectDeviceAddressInfoNV;
    using api_element = schema::vulkan::api_elements::VkPipelineIndirectDeviceAddressInfoNV;

    VkPipelineIndirectDeviceAddressInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
};

struct Decoded_VkBindPipelineIndirectCommandNV
{
    using struct_type = VkBindPipelineIndirectCommandNV;
    using api_element = schema::vulkan::api_elements::VkBindPipelineIndirectCommandNV;

    VkBindPipelineIndirectCommandNV* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV
{
    using struct_type = VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV;

    VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAccelerationStructureGeometryLinearSweptSpheresDataNV
{
    using struct_type = VkAccelerationStructureGeometryLinearSweptSpheresDataNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureGeometryLinearSweptSpheresDataNV;

    VkAccelerationStructureGeometryLinearSweptSpheresDataNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* vertexData{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* radiusData{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* indexData{ nullptr };
};

struct Decoded_VkAccelerationStructureGeometrySpheresDataNV
{
    using struct_type = VkAccelerationStructureGeometrySpheresDataNV;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureGeometrySpheresDataNV;

    VkAccelerationStructureGeometrySpheresDataNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* vertexData{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* radiusData{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* indexData{ nullptr };
};

struct Decoded_VkPhysicalDeviceLinearColorAttachmentFeaturesNV
{
    using struct_type = VkPhysicalDeviceLinearColorAttachmentFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLinearColorAttachmentFeaturesNV;

    VkPhysicalDeviceLinearColorAttachmentFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT
{
    using struct_type = VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT;

    VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageViewSampleWeightCreateInfoQCOM
{
    using struct_type = VkImageViewSampleWeightCreateInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkImageViewSampleWeightCreateInfoQCOM;

    VkImageViewSampleWeightCreateInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkOffset2D* filterCenter{ nullptr };
    Decoded_VkExtent2D* filterSize{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageProcessingFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceImageProcessingFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageProcessingFeaturesQCOM;

    VkPhysicalDeviceImageProcessingFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageProcessingPropertiesQCOM
{
    using struct_type = VkPhysicalDeviceImageProcessingPropertiesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageProcessingPropertiesQCOM;

    VkPhysicalDeviceImageProcessingPropertiesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* maxWeightFilterDimension{ nullptr };
    Decoded_VkExtent2D* maxBlockMatchRegion{ nullptr };
    Decoded_VkExtent2D* maxBoxFilterBlockSize{ nullptr };
};

struct Decoded_VkPhysicalDeviceNestedCommandBufferFeaturesEXT
{
    using struct_type = VkPhysicalDeviceNestedCommandBufferFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceNestedCommandBufferFeaturesEXT;

    VkPhysicalDeviceNestedCommandBufferFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceNestedCommandBufferPropertiesEXT
{
    using struct_type = VkPhysicalDeviceNestedCommandBufferPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceNestedCommandBufferPropertiesEXT;

    VkPhysicalDeviceNestedCommandBufferPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkExternalMemoryAcquireUnmodifiedEXT
{
    using struct_type = VkExternalMemoryAcquireUnmodifiedEXT;
    using api_element = schema::vulkan::api_elements::VkExternalMemoryAcquireUnmodifiedEXT;

    VkExternalMemoryAcquireUnmodifiedEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExtendedDynamicState3FeaturesEXT
{
    using struct_type = VkPhysicalDeviceExtendedDynamicState3FeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExtendedDynamicState3FeaturesEXT;

    VkPhysicalDeviceExtendedDynamicState3FeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExtendedDynamicState3PropertiesEXT
{
    using struct_type = VkPhysicalDeviceExtendedDynamicState3PropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExtendedDynamicState3PropertiesEXT;

    VkPhysicalDeviceExtendedDynamicState3PropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkColorBlendEquationEXT
{
    using struct_type = VkColorBlendEquationEXT;
    using api_element = schema::vulkan::api_elements::VkColorBlendEquationEXT;

    VkColorBlendEquationEXT* decoded_value{ nullptr };
};

struct Decoded_VkColorBlendAdvancedEXT
{
    using struct_type = VkColorBlendAdvancedEXT;
    using api_element = schema::vulkan::api_elements::VkColorBlendAdvancedEXT;

    VkColorBlendAdvancedEXT* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT
{
    using struct_type = VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT;

    VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderPassCreationControlEXT
{
    using struct_type = VkRenderPassCreationControlEXT;
    using api_element = schema::vulkan::api_elements::VkRenderPassCreationControlEXT;

    VkRenderPassCreationControlEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRenderPassCreationFeedbackInfoEXT
{
    using struct_type = VkRenderPassCreationFeedbackInfoEXT;
    using api_element = schema::vulkan::api_elements::VkRenderPassCreationFeedbackInfoEXT;

    VkRenderPassCreationFeedbackInfoEXT* decoded_value{ nullptr };
};

struct Decoded_VkRenderPassCreationFeedbackCreateInfoEXT
{
    using struct_type = VkRenderPassCreationFeedbackCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkRenderPassCreationFeedbackCreateInfoEXT;

    VkRenderPassCreationFeedbackCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkRenderPassCreationFeedbackInfoEXT>* pRenderPassFeedback{ nullptr };
};

struct Decoded_VkRenderPassSubpassFeedbackInfoEXT
{
    using struct_type = VkRenderPassSubpassFeedbackInfoEXT;
    using api_element = schema::vulkan::api_elements::VkRenderPassSubpassFeedbackInfoEXT;

    VkRenderPassSubpassFeedbackInfoEXT* decoded_value{ nullptr };

    StringDecoder description;
};

struct Decoded_VkRenderPassSubpassFeedbackCreateInfoEXT
{
    using struct_type = VkRenderPassSubpassFeedbackCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkRenderPassSubpassFeedbackCreateInfoEXT;

    VkRenderPassSubpassFeedbackCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkRenderPassSubpassFeedbackInfoEXT>* pSubpassFeedback{ nullptr };
};

struct Decoded_VkDirectDriverLoadingInfoLUNARG
{
    using struct_type = VkDirectDriverLoadingInfoLUNARG;
    using api_element = schema::vulkan::api_elements::VkDirectDriverLoadingInfoLUNARG;

    VkDirectDriverLoadingInfoLUNARG* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pfnGetInstanceProcAddr{ 0 };
};

struct Decoded_VkDirectDriverLoadingListLUNARG
{
    using struct_type = VkDirectDriverLoadingListLUNARG;
    using api_element = schema::vulkan::api_elements::VkDirectDriverLoadingListLUNARG;

    VkDirectDriverLoadingListLUNARG* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDirectDriverLoadingInfoLUNARG>* pDrivers{ nullptr };
};

struct Decoded_VkTensorDescriptionARM
{
    using struct_type = VkTensorDescriptionARM;
    using api_element = schema::vulkan::api_elements::VkTensorDescriptionARM;

    VkTensorDescriptionARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<int64_t> pDimensions;
    PointerDecoder<int64_t> pStrides;
};

struct Decoded_VkTensorCreateInfoARM
{
    using struct_type = VkTensorCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkTensorCreateInfoARM;

    VkTensorCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkTensorDescriptionARM>* pDescription{ nullptr };
    PointerDecoder<uint32_t> pQueueFamilyIndices;
};

struct Decoded_VkTensorMemoryRequirementsInfoARM
{
    using struct_type = VkTensorMemoryRequirementsInfoARM;
    using api_element = schema::vulkan::api_elements::VkTensorMemoryRequirementsInfoARM;

    VkTensorMemoryRequirementsInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId tensor{ format::kNullHandleId };
};

struct Decoded_VkBindTensorMemoryInfoARM
{
    using struct_type = VkBindTensorMemoryInfoARM;
    using api_element = schema::vulkan::api_elements::VkBindTensorMemoryInfoARM;

    VkBindTensorMemoryInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId tensor{ format::kNullHandleId };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkWriteDescriptorSetTensorARM
{
    using struct_type = VkWriteDescriptorSetTensorARM;
    using api_element = schema::vulkan::api_elements::VkWriteDescriptorSetTensorARM;

    VkWriteDescriptorSetTensorARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkTensorViewARM> pTensorViews;
};

struct Decoded_VkTensorFormatPropertiesARM
{
    using struct_type = VkTensorFormatPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkTensorFormatPropertiesARM;

    VkTensorFormatPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTensorPropertiesARM
{
    using struct_type = VkPhysicalDeviceTensorPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTensorPropertiesARM;

    VkPhysicalDeviceTensorPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTensorMemoryBarrierARM
{
    using struct_type = VkTensorMemoryBarrierARM;
    using api_element = schema::vulkan::api_elements::VkTensorMemoryBarrierARM;

    VkTensorMemoryBarrierARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId tensor{ format::kNullHandleId };
};

struct Decoded_VkTensorDependencyInfoARM
{
    using struct_type = VkTensorDependencyInfoARM;
    using api_element = schema::vulkan::api_elements::VkTensorDependencyInfoARM;

    VkTensorDependencyInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkTensorMemoryBarrierARM>* pTensorMemoryBarriers{ nullptr };
};

struct Decoded_VkPhysicalDeviceTensorFeaturesARM
{
    using struct_type = VkPhysicalDeviceTensorFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTensorFeaturesARM;

    VkPhysicalDeviceTensorFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDeviceTensorMemoryRequirementsARM
{
    using struct_type = VkDeviceTensorMemoryRequirementsARM;
    using api_element = schema::vulkan::api_elements::VkDeviceTensorMemoryRequirementsARM;

    VkDeviceTensorMemoryRequirementsARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkTensorCreateInfoARM>* pCreateInfo{ nullptr };
};

struct Decoded_VkTensorCopyARM
{
    using struct_type = VkTensorCopyARM;
    using api_element = schema::vulkan::api_elements::VkTensorCopyARM;

    VkTensorCopyARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint64_t> pSrcOffset;
    PointerDecoder<uint64_t> pDstOffset;
    PointerDecoder<uint64_t> pExtent;
};

struct Decoded_VkCopyTensorInfoARM
{
    using struct_type = VkCopyTensorInfoARM;
    using api_element = schema::vulkan::api_elements::VkCopyTensorInfoARM;

    VkCopyTensorInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcTensor{ format::kNullHandleId };
    format::HandleId dstTensor{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkTensorCopyARM>* pRegions{ nullptr };
};

struct Decoded_VkMemoryDedicatedAllocateInfoTensorARM
{
    using struct_type = VkMemoryDedicatedAllocateInfoTensorARM;
    using api_element = schema::vulkan::api_elements::VkMemoryDedicatedAllocateInfoTensorARM;

    VkMemoryDedicatedAllocateInfoTensorARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId tensor{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceExternalTensorInfoARM
{
    using struct_type = VkPhysicalDeviceExternalTensorInfoARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalTensorInfoARM;

    VkPhysicalDeviceExternalTensorInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkTensorDescriptionARM>* pDescription{ nullptr };
};

struct Decoded_VkExternalTensorPropertiesARM
{
    using struct_type = VkExternalTensorPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkExternalTensorPropertiesARM;

    VkExternalTensorPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExternalMemoryProperties* externalMemoryProperties{ nullptr };
};

struct Decoded_VkExternalMemoryTensorCreateInfoARM
{
    using struct_type = VkExternalMemoryTensorCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkExternalMemoryTensorCreateInfoARM;

    VkExternalMemoryTensorCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorBufferTensorFeaturesARM
{
    using struct_type = VkPhysicalDeviceDescriptorBufferTensorFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorBufferTensorFeaturesARM;

    VkPhysicalDeviceDescriptorBufferTensorFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorBufferTensorPropertiesARM
{
    using struct_type = VkPhysicalDeviceDescriptorBufferTensorPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorBufferTensorPropertiesARM;

    VkPhysicalDeviceDescriptorBufferTensorPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDescriptorGetTensorInfoARM
{
    using struct_type = VkDescriptorGetTensorInfoARM;
    using api_element = schema::vulkan::api_elements::VkDescriptorGetTensorInfoARM;

    VkDescriptorGetTensorInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId tensorView{ format::kNullHandleId };
};

struct Decoded_VkTensorCaptureDescriptorDataInfoARM
{
    using struct_type = VkTensorCaptureDescriptorDataInfoARM;
    using api_element = schema::vulkan::api_elements::VkTensorCaptureDescriptorDataInfoARM;

    VkTensorCaptureDescriptorDataInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId tensor{ format::kNullHandleId };
};

struct Decoded_VkTensorViewCaptureDescriptorDataInfoARM
{
    using struct_type = VkTensorViewCaptureDescriptorDataInfoARM;
    using api_element = schema::vulkan::api_elements::VkTensorViewCaptureDescriptorDataInfoARM;

    VkTensorViewCaptureDescriptorDataInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId tensorView{ format::kNullHandleId };
};

struct Decoded_VkFrameBoundaryTensorsARM
{
    using struct_type = VkFrameBoundaryTensorsARM;
    using api_element = schema::vulkan::api_elements::VkFrameBoundaryTensorsARM;

    VkFrameBoundaryTensorsARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkTensorARM> pTensors;
};

struct Decoded_VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT;

    VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT
{
    using struct_type = VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT;

    VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> shaderModuleIdentifierAlgorithmUUID;
};

struct Decoded_VkPipelineShaderStageModuleIdentifierCreateInfoEXT
{
    using struct_type = VkPipelineShaderStageModuleIdentifierCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineShaderStageModuleIdentifierCreateInfoEXT;

    VkPipelineShaderStageModuleIdentifierCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pIdentifier;
};

struct Decoded_VkShaderModuleIdentifierEXT
{
    using struct_type = VkShaderModuleIdentifierEXT;
    using api_element = schema::vulkan::api_elements::VkShaderModuleIdentifierEXT;

    VkShaderModuleIdentifierEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> identifier;
};

struct Decoded_VkPhysicalDeviceOpticalFlowFeaturesNV
{
    using struct_type = VkPhysicalDeviceOpticalFlowFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceOpticalFlowFeaturesNV;

    VkPhysicalDeviceOpticalFlowFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceOpticalFlowPropertiesNV
{
    using struct_type = VkPhysicalDeviceOpticalFlowPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceOpticalFlowPropertiesNV;

    VkPhysicalDeviceOpticalFlowPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkOpticalFlowImageFormatInfoNV
{
    using struct_type = VkOpticalFlowImageFormatInfoNV;
    using api_element = schema::vulkan::api_elements::VkOpticalFlowImageFormatInfoNV;

    VkOpticalFlowImageFormatInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkOpticalFlowImageFormatPropertiesNV
{
    using struct_type = VkOpticalFlowImageFormatPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkOpticalFlowImageFormatPropertiesNV;

    VkOpticalFlowImageFormatPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkOpticalFlowSessionCreateInfoNV
{
    using struct_type = VkOpticalFlowSessionCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkOpticalFlowSessionCreateInfoNV;

    VkOpticalFlowSessionCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkOpticalFlowSessionCreatePrivateDataInfoNV
{
    using struct_type = VkOpticalFlowSessionCreatePrivateDataInfoNV;
    using api_element = schema::vulkan::api_elements::VkOpticalFlowSessionCreatePrivateDataInfoNV;

    VkOpticalFlowSessionCreatePrivateDataInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pPrivateData{ 0 };
};

struct Decoded_VkOpticalFlowExecuteInfoNV
{
    using struct_type = VkOpticalFlowExecuteInfoNV;
    using api_element = schema::vulkan::api_elements::VkOpticalFlowExecuteInfoNV;

    VkOpticalFlowExecuteInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkRect2D>* pRegions{ nullptr };
};

struct Decoded_VkPhysicalDeviceLegacyDitheringFeaturesEXT
{
    using struct_type = VkPhysicalDeviceLegacyDitheringFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLegacyDitheringFeaturesEXT;

    VkPhysicalDeviceLegacyDitheringFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExternalFormatResolveFeaturesANDROID
{
    using struct_type = VkPhysicalDeviceExternalFormatResolveFeaturesANDROID;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalFormatResolveFeaturesANDROID;

    VkPhysicalDeviceExternalFormatResolveFeaturesANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExternalFormatResolvePropertiesANDROID
{
    using struct_type = VkPhysicalDeviceExternalFormatResolvePropertiesANDROID;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalFormatResolvePropertiesANDROID;

    VkPhysicalDeviceExternalFormatResolvePropertiesANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAndroidHardwareBufferFormatResolvePropertiesANDROID
{
    using struct_type = VkAndroidHardwareBufferFormatResolvePropertiesANDROID;
    using api_element = schema::vulkan::api_elements::VkAndroidHardwareBufferFormatResolvePropertiesANDROID;

    VkAndroidHardwareBufferFormatResolvePropertiesANDROID* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceAntiLagFeaturesAMD
{
    using struct_type = VkPhysicalDeviceAntiLagFeaturesAMD;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceAntiLagFeaturesAMD;

    VkPhysicalDeviceAntiLagFeaturesAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAntiLagPresentationInfoAMD
{
    using struct_type = VkAntiLagPresentationInfoAMD;
    using api_element = schema::vulkan::api_elements::VkAntiLagPresentationInfoAMD;

    VkAntiLagPresentationInfoAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAntiLagDataAMD
{
    using struct_type = VkAntiLagDataAMD;
    using api_element = schema::vulkan::api_elements::VkAntiLagDataAMD;

    VkAntiLagDataAMD* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkAntiLagPresentationInfoAMD>* pPresentationInfo{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderObjectFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderObjectFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderObjectFeaturesEXT;

    VkPhysicalDeviceShaderObjectFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderObjectPropertiesEXT
{
    using struct_type = VkPhysicalDeviceShaderObjectPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderObjectPropertiesEXT;

    VkPhysicalDeviceShaderObjectPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> shaderBinaryUUID;
};

struct Decoded_VkShaderCreateInfoEXT
{
    using struct_type = VkShaderCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkShaderCreateInfoEXT;

    VkShaderCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pCode;
    StringDecoder pName;
    HandlePointerDecoder<VkDescriptorSetLayout> pSetLayouts;
    StructPointerDecoder<Decoded_VkPushConstantRange>* pPushConstantRanges{ nullptr };
    StructPointerDecoder<Decoded_VkSpecializationInfo>* pSpecializationInfo{ nullptr };
};

struct Decoded_VkDepthClampRangeEXT
{
    using struct_type = VkDepthClampRangeEXT;
    using api_element = schema::vulkan::api_elements::VkDepthClampRangeEXT;

    VkDepthClampRangeEXT* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceTilePropertiesFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceTilePropertiesFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTilePropertiesFeaturesQCOM;

    VkPhysicalDeviceTilePropertiesFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTilePropertiesQCOM
{
    using struct_type = VkTilePropertiesQCOM;
    using api_element = schema::vulkan::api_elements::VkTilePropertiesQCOM;

    VkTilePropertiesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent3D* tileSize{ nullptr };
    Decoded_VkExtent2D* apronSize{ nullptr };
    Decoded_VkOffset2D* origin{ nullptr };
};

struct Decoded_VkPhysicalDeviceAmigoProfilingFeaturesSEC
{
    using struct_type = VkPhysicalDeviceAmigoProfilingFeaturesSEC;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceAmigoProfilingFeaturesSEC;

    VkPhysicalDeviceAmigoProfilingFeaturesSEC* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAmigoProfilingSubmitInfoSEC
{
    using struct_type = VkAmigoProfilingSubmitInfoSEC;
    using api_element = schema::vulkan::api_elements::VkAmigoProfilingSubmitInfoSEC;

    VkAmigoProfilingSubmitInfoSEC* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM;

    VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV
{
    using struct_type = VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV;

    VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV
{
    using struct_type = VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV;

    VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeVectorPropertiesEXT
{
    using struct_type = VkPhysicalDeviceCooperativeVectorPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeVectorPropertiesEXT;

    VkPhysicalDeviceCooperativeVectorPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeVectorFeaturesNV
{
    using struct_type = VkPhysicalDeviceCooperativeVectorFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeVectorFeaturesNV;

    VkPhysicalDeviceCooperativeVectorFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCooperativeVectorPropertiesEXT
{
    using struct_type = VkCooperativeVectorPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkCooperativeVectorPropertiesEXT;

    VkCooperativeVectorPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkConvertCooperativeVectorMatrixInfoEXT
{
    using struct_type = VkConvertCooperativeVectorMatrixInfoEXT;
    using api_element = schema::vulkan::api_elements::VkConvertCooperativeVectorMatrixInfoEXT;

    VkConvertCooperativeVectorMatrixInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* srcData{ nullptr };
    PointerDecoder<size_t> pDstSize;
    Decoded_VkDeviceOrHostAddressKHR* dstData{ nullptr };
};

struct Decoded_VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV
{
    using struct_type = VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV;

    VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV
{
    using struct_type = VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV;

    VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT
{
    using struct_type = VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT;

    VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT
{
    using struct_type = VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT;

    VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkLayerSettingsCreateInfoEXT
{
    using struct_type = VkLayerSettingsCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkLayerSettingsCreateInfoEXT;

    VkLayerSettingsCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkLayerSettingEXT>* pSettings{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM
{
    using struct_type = VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM;

    VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM
{
    using struct_type = VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM;

    VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT;

    VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkLatencySleepModeInfoNV
{
    using struct_type = VkLatencySleepModeInfoNV;
    using api_element = schema::vulkan::api_elements::VkLatencySleepModeInfoNV;

    VkLatencySleepModeInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkLatencySleepInfoNV
{
    using struct_type = VkLatencySleepInfoNV;
    using api_element = schema::vulkan::api_elements::VkLatencySleepInfoNV;

    VkLatencySleepInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId signalSemaphore{ format::kNullHandleId };
};

struct Decoded_VkSetLatencyMarkerInfoNV
{
    using struct_type = VkSetLatencyMarkerInfoNV;
    using api_element = schema::vulkan::api_elements::VkSetLatencyMarkerInfoNV;

    VkSetLatencyMarkerInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkLatencyTimingsFrameReportNV
{
    using struct_type = VkLatencyTimingsFrameReportNV;
    using api_element = schema::vulkan::api_elements::VkLatencyTimingsFrameReportNV;

    VkLatencyTimingsFrameReportNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkGetLatencyMarkerInfoNV
{
    using struct_type = VkGetLatencyMarkerInfoNV;
    using api_element = schema::vulkan::api_elements::VkGetLatencyMarkerInfoNV;

    VkGetLatencyMarkerInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkLatencyTimingsFrameReportNV>* pTimings{ nullptr };
};

struct Decoded_VkLatencySubmissionPresentIdNV
{
    using struct_type = VkLatencySubmissionPresentIdNV;
    using api_element = schema::vulkan::api_elements::VkLatencySubmissionPresentIdNV;

    VkLatencySubmissionPresentIdNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSwapchainLatencyCreateInfoNV
{
    using struct_type = VkSwapchainLatencyCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkSwapchainLatencyCreateInfoNV;

    VkSwapchainLatencyCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkOutOfBandQueueTypeInfoNV
{
    using struct_type = VkOutOfBandQueueTypeInfoNV;
    using api_element = schema::vulkan::api_elements::VkOutOfBandQueueTypeInfoNV;

    VkOutOfBandQueueTypeInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkLatencySurfaceCapabilitiesNV
{
    using struct_type = VkLatencySurfaceCapabilitiesNV;
    using api_element = schema::vulkan::api_elements::VkLatencySurfaceCapabilitiesNV;

    VkLatencySurfaceCapabilitiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkPresentModeKHR> pPresentModes;
};

struct Decoded_VkPhysicalDeviceDataGraphFeaturesARM
{
    using struct_type = VkPhysicalDeviceDataGraphFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDataGraphFeaturesARM;

    VkPhysicalDeviceDataGraphFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineResourceInfoARM
{
    using struct_type = VkDataGraphPipelineResourceInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineResourceInfoARM;

    VkDataGraphPipelineResourceInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineCompilerControlCreateInfoARM
{
    using struct_type = VkDataGraphPipelineCompilerControlCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineCompilerControlCreateInfoARM;

    VkDataGraphPipelineCompilerControlCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder pVendorOptions;
};

struct Decoded_VkDataGraphPipelineCreateInfoARM
{
    using struct_type = VkDataGraphPipelineCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineCreateInfoARM;

    VkDataGraphPipelineCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkDataGraphPipelineResourceInfoARM>* pResourceInfos{ nullptr };
};

struct Decoded_VkDataGraphPipelineShaderModuleCreateInfoARM
{
    using struct_type = VkDataGraphPipelineShaderModuleCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineShaderModuleCreateInfoARM;

    VkDataGraphPipelineShaderModuleCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId module{ format::kNullHandleId };
    StringDecoder pName;
    StructPointerDecoder<Decoded_VkSpecializationInfo>* pSpecializationInfo{ nullptr };
    StructPointerDecoder<Decoded_VkDataGraphPipelineConstantARM>* pConstants{ nullptr };
};

struct Decoded_VkDataGraphPipelineSessionCreateInfoARM
{
    using struct_type = VkDataGraphPipelineSessionCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineSessionCreateInfoARM;

    VkDataGraphPipelineSessionCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId dataGraphPipeline{ format::kNullHandleId };
};

struct Decoded_VkDataGraphPipelineSessionBindPointRequirementsInfoARM
{
    using struct_type = VkDataGraphPipelineSessionBindPointRequirementsInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineSessionBindPointRequirementsInfoARM;

    VkDataGraphPipelineSessionBindPointRequirementsInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId session{ format::kNullHandleId };
};

struct Decoded_VkDataGraphPipelineSessionBindPointRequirementARM
{
    using struct_type = VkDataGraphPipelineSessionBindPointRequirementARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineSessionBindPointRequirementARM;

    VkDataGraphPipelineSessionBindPointRequirementARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineSessionMemoryRequirementsInfoARM
{
    using struct_type = VkDataGraphPipelineSessionMemoryRequirementsInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineSessionMemoryRequirementsInfoARM;

    VkDataGraphPipelineSessionMemoryRequirementsInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId session{ format::kNullHandleId };
};

struct Decoded_VkBindDataGraphPipelineSessionMemoryInfoARM
{
    using struct_type = VkBindDataGraphPipelineSessionMemoryInfoARM;
    using api_element = schema::vulkan::api_elements::VkBindDataGraphPipelineSessionMemoryInfoARM;

    VkBindDataGraphPipelineSessionMemoryInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId session{ format::kNullHandleId };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkDataGraphPipelineInfoARM
{
    using struct_type = VkDataGraphPipelineInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineInfoARM;

    VkDataGraphPipelineInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId dataGraphPipeline{ format::kNullHandleId };
};

struct Decoded_VkDataGraphPipelinePropertyQueryResultARM
{
    using struct_type = VkDataGraphPipelinePropertyQueryResultARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelinePropertyQueryResultARM;

    VkDataGraphPipelinePropertyQueryResultARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pData;
};

struct Decoded_VkDataGraphPipelineIdentifierCreateInfoARM
{
    using struct_type = VkDataGraphPipelineIdentifierCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineIdentifierCreateInfoARM;

    VkDataGraphPipelineIdentifierCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pIdentifier;
};

struct Decoded_VkDataGraphPipelineDispatchInfoARM
{
    using struct_type = VkDataGraphPipelineDispatchInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineDispatchInfoARM;

    VkDataGraphPipelineDispatchInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDataGraphProcessingEngineARM
{
    using struct_type = VkPhysicalDeviceDataGraphProcessingEngineARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDataGraphProcessingEngineARM;

    VkPhysicalDeviceDataGraphProcessingEngineARM* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceDataGraphOperationSupportARM
{
    using struct_type = VkPhysicalDeviceDataGraphOperationSupportARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDataGraphOperationSupportARM;

    VkPhysicalDeviceDataGraphOperationSupportARM* decoded_value{ nullptr };

    StringDecoder name;
};

struct Decoded_VkQueueFamilyDataGraphPropertiesARM
{
    using struct_type = VkQueueFamilyDataGraphPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyDataGraphPropertiesARM;

    VkQueueFamilyDataGraphPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkPhysicalDeviceDataGraphProcessingEngineARM* engine{ nullptr };
    Decoded_VkPhysicalDeviceDataGraphOperationSupportARM* operation{ nullptr };
};

struct Decoded_VkDataGraphProcessingEngineCreateInfoARM
{
    using struct_type = VkDataGraphProcessingEngineCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphProcessingEngineCreateInfoARM;

    VkDataGraphProcessingEngineCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPhysicalDeviceDataGraphProcessingEngineARM>* pProcessingEngines{ nullptr };
};

struct Decoded_VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM
{
    using struct_type = VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM;

    VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueueFamilyDataGraphProcessingEnginePropertiesARM
{
    using struct_type = VkQueueFamilyDataGraphProcessingEnginePropertiesARM;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyDataGraphProcessingEnginePropertiesARM;

    VkQueueFamilyDataGraphProcessingEnginePropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM
{
    using struct_type = VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM;

    VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM;

    VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM
{
    using struct_type = VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM;

    VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkRect2D>* pPerViewRenderAreas{ nullptr };
};

struct Decoded_VkPhysicalDevicePerStageDescriptorSetFeaturesNV
{
    using struct_type = VkPhysicalDevicePerStageDescriptorSetFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePerStageDescriptorSetFeaturesNV;

    VkPhysicalDevicePerStageDescriptorSetFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageProcessing2FeaturesQCOM
{
    using struct_type = VkPhysicalDeviceImageProcessing2FeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageProcessing2FeaturesQCOM;

    VkPhysicalDeviceImageProcessing2FeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageProcessing2PropertiesQCOM
{
    using struct_type = VkPhysicalDeviceImageProcessing2PropertiesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageProcessing2PropertiesQCOM;

    VkPhysicalDeviceImageProcessing2PropertiesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* maxBlockMatchWindow{ nullptr };
};

struct Decoded_VkSamplerBlockMatchWindowCreateInfoQCOM
{
    using struct_type = VkSamplerBlockMatchWindowCreateInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkSamplerBlockMatchWindowCreateInfoQCOM;

    VkSamplerBlockMatchWindowCreateInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* windowExtent{ nullptr };
};

struct Decoded_VkPhysicalDeviceCubicWeightsFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceCubicWeightsFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCubicWeightsFeaturesQCOM;

    VkPhysicalDeviceCubicWeightsFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSamplerCubicWeightsCreateInfoQCOM
{
    using struct_type = VkSamplerCubicWeightsCreateInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkSamplerCubicWeightsCreateInfoQCOM;

    VkSamplerCubicWeightsCreateInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBlitImageCubicWeightsInfoQCOM
{
    using struct_type = VkBlitImageCubicWeightsInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkBlitImageCubicWeightsInfoQCOM;

    VkBlitImageCubicWeightsInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceYcbcrDegammaFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceYcbcrDegammaFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceYcbcrDegammaFeaturesQCOM;

    VkPhysicalDeviceYcbcrDegammaFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM
{
    using struct_type = VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM;

    VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCubicClampFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceCubicClampFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCubicClampFeaturesQCOM;

    VkPhysicalDeviceCubicClampFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT
{
    using struct_type = VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT;

    VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceLayeredDriverPropertiesMSFT
{
    using struct_type = VkPhysicalDeviceLayeredDriverPropertiesMSFT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceLayeredDriverPropertiesMSFT;

    VkPhysicalDeviceLayeredDriverPropertiesMSFT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV
{
    using struct_type = VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV;

    VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTileMemoryHeapFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceTileMemoryHeapFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTileMemoryHeapFeaturesQCOM;

    VkPhysicalDeviceTileMemoryHeapFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceTileMemoryHeapPropertiesQCOM
{
    using struct_type = VkPhysicalDeviceTileMemoryHeapPropertiesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceTileMemoryHeapPropertiesQCOM;

    VkPhysicalDeviceTileMemoryHeapPropertiesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTileMemoryRequirementsQCOM
{
    using struct_type = VkTileMemoryRequirementsQCOM;
    using api_element = schema::vulkan::api_elements::VkTileMemoryRequirementsQCOM;

    VkTileMemoryRequirementsQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTileMemoryBindInfoQCOM
{
    using struct_type = VkTileMemoryBindInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkTileMemoryBindInfoQCOM;

    VkTileMemoryBindInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkTileMemorySizeInfoQCOM
{
    using struct_type = VkTileMemorySizeInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkTileMemorySizeInfoQCOM;

    VkTileMemorySizeInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDecompressMemoryRegionEXT
{
    using struct_type = VkDecompressMemoryRegionEXT;
    using api_element = schema::vulkan::api_elements::VkDecompressMemoryRegionEXT;

    VkDecompressMemoryRegionEXT* decoded_value{ nullptr };
};

struct Decoded_VkDecompressMemoryInfoEXT
{
    using struct_type = VkDecompressMemoryInfoEXT;
    using api_element = schema::vulkan::api_elements::VkDecompressMemoryInfoEXT;

    VkDecompressMemoryInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDecompressMemoryRegionEXT>* pRegions{ nullptr };
};

struct Decoded_VkPhysicalDeviceMemoryDecompressionFeaturesEXT
{
    using struct_type = VkPhysicalDeviceMemoryDecompressionFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMemoryDecompressionFeaturesEXT;

    VkPhysicalDeviceMemoryDecompressionFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMemoryDecompressionPropertiesEXT
{
    using struct_type = VkPhysicalDeviceMemoryDecompressionPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMemoryDecompressionPropertiesEXT;

    VkPhysicalDeviceMemoryDecompressionPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDisplaySurfaceStereoCreateInfoNV
{
    using struct_type = VkDisplaySurfaceStereoCreateInfoNV;
    using api_element = schema::vulkan::api_elements::VkDisplaySurfaceStereoCreateInfoNV;

    VkDisplaySurfaceStereoCreateInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDisplayModeStereoPropertiesNV
{
    using struct_type = VkDisplayModeStereoPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkDisplayModeStereoPropertiesNV;

    VkDisplayModeStereoPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRawAccessChainsFeaturesNV
{
    using struct_type = VkPhysicalDeviceRawAccessChainsFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRawAccessChainsFeaturesNV;

    VkPhysicalDeviceRawAccessChainsFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCommandBufferInheritanceFeaturesNV
{
    using struct_type = VkPhysicalDeviceCommandBufferInheritanceFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCommandBufferInheritanceFeaturesNV;

    VkPhysicalDeviceCommandBufferInheritanceFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV
{
    using struct_type = VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV;

    VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT;

    VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkTensorRollingBackingCreateInfoARM
{
    using struct_type = VkTensorRollingBackingCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkTensorRollingBackingCreateInfoARM;

    VkTensorRollingBackingCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> wraps;
};

struct Decoded_VkTensorExplicitTilingFormatPropertiesARM
{
    using struct_type = VkTensorExplicitTilingFormatPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkTensorExplicitTilingFormatPropertiesARM;

    VkTensorExplicitTilingFormatPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderFloat8FeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderFloat8FeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderFloat8FeaturesEXT;

    VkPhysicalDeviceShaderFloat8FeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingValidationFeaturesNV
{
    using struct_type = VkPhysicalDeviceRayTracingValidationFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingValidationFeaturesNV;

    VkPhysicalDeviceRayTracingValidationFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV
{
    using struct_type = VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV;

    VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV
{
    using struct_type = VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV;

    VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPartitionedAccelerationStructureFlagsNV
{
    using struct_type = VkPartitionedAccelerationStructureFlagsNV;
    using api_element = schema::vulkan::api_elements::VkPartitionedAccelerationStructureFlagsNV;

    VkPartitionedAccelerationStructureFlagsNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkStridedDeviceAddressNV
{
    using struct_type = VkStridedDeviceAddressNV;
    using api_element = schema::vulkan::api_elements::VkStridedDeviceAddressNV;

    VkStridedDeviceAddressNV* decoded_value{ nullptr };
};

struct Decoded_VkBuildPartitionedAccelerationStructureIndirectCommandNV
{
    using struct_type = VkBuildPartitionedAccelerationStructureIndirectCommandNV;
    using api_element = schema::vulkan::api_elements::VkBuildPartitionedAccelerationStructureIndirectCommandNV;

    VkBuildPartitionedAccelerationStructureIndirectCommandNV* decoded_value{ nullptr };

    Decoded_VkStridedDeviceAddressNV* argData{ nullptr };
};

struct Decoded_VkPartitionedAccelerationStructureWriteInstanceDataNV
{
    using struct_type = VkPartitionedAccelerationStructureWriteInstanceDataNV;
    using api_element = schema::vulkan::api_elements::VkPartitionedAccelerationStructureWriteInstanceDataNV;

    VkPartitionedAccelerationStructureWriteInstanceDataNV* decoded_value{ nullptr };

    Decoded_VkTransformMatrixKHR* transform{ nullptr };
    PointerDecoder<float> explicitAABB;
};

struct Decoded_VkPartitionedAccelerationStructureUpdateInstanceDataNV
{
    using struct_type = VkPartitionedAccelerationStructureUpdateInstanceDataNV;
    using api_element = schema::vulkan::api_elements::VkPartitionedAccelerationStructureUpdateInstanceDataNV;

    VkPartitionedAccelerationStructureUpdateInstanceDataNV* decoded_value{ nullptr };
};

struct Decoded_VkPartitionedAccelerationStructureWritePartitionTranslationDataNV
{
    using struct_type = VkPartitionedAccelerationStructureWritePartitionTranslationDataNV;
    using api_element = schema::vulkan::api_elements::VkPartitionedAccelerationStructureWritePartitionTranslationDataNV;

    VkPartitionedAccelerationStructureWritePartitionTranslationDataNV* decoded_value{ nullptr };

    PointerDecoder<float> partitionTranslation;
};

struct Decoded_VkWriteDescriptorSetPartitionedAccelerationStructureNV
{
    using struct_type = VkWriteDescriptorSetPartitionedAccelerationStructureNV;
    using api_element = schema::vulkan::api_elements::VkWriteDescriptorSetPartitionedAccelerationStructureNV;

    VkWriteDescriptorSetPartitionedAccelerationStructureNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkDeviceAddress> pAccelerationStructures;
};

struct Decoded_VkPartitionedAccelerationStructureInstancesInputNV
{
    using struct_type = VkPartitionedAccelerationStructureInstancesInputNV;
    using api_element = schema::vulkan::api_elements::VkPartitionedAccelerationStructureInstancesInputNV;

    VkPartitionedAccelerationStructureInstancesInputNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBuildPartitionedAccelerationStructureInfoNV
{
    using struct_type = VkBuildPartitionedAccelerationStructureInfoNV;
    using api_element = schema::vulkan::api_elements::VkBuildPartitionedAccelerationStructureInfoNV;

    VkBuildPartitionedAccelerationStructureInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkPartitionedAccelerationStructureInstancesInputNV* input{ nullptr };
};

struct Decoded_VkAccelerationStructureBuildSizesInfoKHR
{
    using struct_type = VkAccelerationStructureBuildSizesInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureBuildSizesInfoKHR;

    VkAccelerationStructureBuildSizesInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT;

    VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT
{
    using struct_type = VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT;

    VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkGeneratedCommandsMemoryRequirementsInfoEXT
{
    using struct_type = VkGeneratedCommandsMemoryRequirementsInfoEXT;
    using api_element = schema::vulkan::api_elements::VkGeneratedCommandsMemoryRequirementsInfoEXT;

    VkGeneratedCommandsMemoryRequirementsInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId indirectExecutionSet{ format::kNullHandleId };
    format::HandleId indirectCommandsLayout{ format::kNullHandleId };
};

struct Decoded_VkIndirectExecutionSetPipelineInfoEXT
{
    using struct_type = VkIndirectExecutionSetPipelineInfoEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectExecutionSetPipelineInfoEXT;

    VkIndirectExecutionSetPipelineInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId initialPipeline{ format::kNullHandleId };
};

struct Decoded_VkIndirectExecutionSetShaderLayoutInfoEXT
{
    using struct_type = VkIndirectExecutionSetShaderLayoutInfoEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectExecutionSetShaderLayoutInfoEXT;

    VkIndirectExecutionSetShaderLayoutInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkDescriptorSetLayout> pSetLayouts;
};

struct Decoded_VkIndirectExecutionSetShaderInfoEXT
{
    using struct_type = VkIndirectExecutionSetShaderInfoEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectExecutionSetShaderInfoEXT;

    VkIndirectExecutionSetShaderInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkShaderEXT> pInitialShaders;
    StructPointerDecoder<Decoded_VkIndirectExecutionSetShaderLayoutInfoEXT>* pSetLayoutInfos{ nullptr };
    StructPointerDecoder<Decoded_VkPushConstantRange>* pPushConstantRanges{ nullptr };
};

struct Decoded_VkIndirectExecutionSetInfoEXT
{
    using struct_type = VkIndirectExecutionSetInfoEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectExecutionSetInfoEXT;

    VkIndirectExecutionSetInfoEXT* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkIndirectExecutionSetPipelineInfoEXT>* pPipelineInfo{ nullptr };
    StructPointerDecoder<Decoded_VkIndirectExecutionSetShaderInfoEXT>* pShaderInfo{ nullptr };
};

struct Decoded_VkIndirectExecutionSetCreateInfoEXT
{
    using struct_type = VkIndirectExecutionSetCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectExecutionSetCreateInfoEXT;

    VkIndirectExecutionSetCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkIndirectExecutionSetInfoEXT* info{ nullptr };
};

struct Decoded_VkGeneratedCommandsInfoEXT
{
    using struct_type = VkGeneratedCommandsInfoEXT;
    using api_element = schema::vulkan::api_elements::VkGeneratedCommandsInfoEXT;

    VkGeneratedCommandsInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId indirectExecutionSet{ format::kNullHandleId };
    format::HandleId indirectCommandsLayout{ format::kNullHandleId };
};

struct Decoded_VkWriteIndirectExecutionSetPipelineEXT
{
    using struct_type = VkWriteIndirectExecutionSetPipelineEXT;
    using api_element = schema::vulkan::api_elements::VkWriteIndirectExecutionSetPipelineEXT;

    VkWriteIndirectExecutionSetPipelineEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
};

struct Decoded_VkIndirectCommandsPushConstantTokenEXT
{
    using struct_type = VkIndirectCommandsPushConstantTokenEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsPushConstantTokenEXT;

    VkIndirectCommandsPushConstantTokenEXT* decoded_value{ nullptr };

    Decoded_VkPushConstantRange* updateRange{ nullptr };
};

struct Decoded_VkIndirectCommandsVertexBufferTokenEXT
{
    using struct_type = VkIndirectCommandsVertexBufferTokenEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsVertexBufferTokenEXT;

    VkIndirectCommandsVertexBufferTokenEXT* decoded_value{ nullptr };
};

struct Decoded_VkIndirectCommandsIndexBufferTokenEXT
{
    using struct_type = VkIndirectCommandsIndexBufferTokenEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsIndexBufferTokenEXT;

    VkIndirectCommandsIndexBufferTokenEXT* decoded_value{ nullptr };
};

struct Decoded_VkIndirectCommandsExecutionSetTokenEXT
{
    using struct_type = VkIndirectCommandsExecutionSetTokenEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsExecutionSetTokenEXT;

    VkIndirectCommandsExecutionSetTokenEXT* decoded_value{ nullptr };
};

struct Decoded_VkIndirectCommandsTokenDataEXT
{
    using struct_type = VkIndirectCommandsTokenDataEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsTokenDataEXT;

    VkIndirectCommandsTokenDataEXT* decoded_value{ nullptr };

    StructPointerDecoder<Decoded_VkIndirectCommandsPushConstantTokenEXT>* pPushConstant{ nullptr };
    StructPointerDecoder<Decoded_VkIndirectCommandsVertexBufferTokenEXT>* pVertexBuffer{ nullptr };
    StructPointerDecoder<Decoded_VkIndirectCommandsIndexBufferTokenEXT>* pIndexBuffer{ nullptr };
    StructPointerDecoder<Decoded_VkIndirectCommandsExecutionSetTokenEXT>* pExecutionSet{ nullptr };
};

struct Decoded_VkIndirectCommandsLayoutTokenEXT
{
    using struct_type = VkIndirectCommandsLayoutTokenEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsLayoutTokenEXT;

    VkIndirectCommandsLayoutTokenEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkIndirectCommandsTokenDataEXT* data{ nullptr };
};

struct Decoded_VkIndirectCommandsLayoutCreateInfoEXT
{
    using struct_type = VkIndirectCommandsLayoutCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkIndirectCommandsLayoutCreateInfoEXT;

    VkIndirectCommandsLayoutCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipelineLayout{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkIndirectCommandsLayoutTokenEXT>* pTokens{ nullptr };
};

struct Decoded_VkDrawIndirectCountIndirectCommandEXT
{
    using struct_type = VkDrawIndirectCountIndirectCommandEXT;
    using api_element = schema::vulkan::api_elements::VkDrawIndirectCountIndirectCommandEXT;

    VkDrawIndirectCountIndirectCommandEXT* decoded_value{ nullptr };
};

struct Decoded_VkBindVertexBufferIndirectCommandEXT
{
    using struct_type = VkBindVertexBufferIndirectCommandEXT;
    using api_element = schema::vulkan::api_elements::VkBindVertexBufferIndirectCommandEXT;

    VkBindVertexBufferIndirectCommandEXT* decoded_value{ nullptr };
};

struct Decoded_VkBindIndexBufferIndirectCommandEXT
{
    using struct_type = VkBindIndexBufferIndirectCommandEXT;
    using api_element = schema::vulkan::api_elements::VkBindIndexBufferIndirectCommandEXT;

    VkBindIndexBufferIndirectCommandEXT* decoded_value{ nullptr };
};

struct Decoded_VkGeneratedCommandsPipelineInfoEXT
{
    using struct_type = VkGeneratedCommandsPipelineInfoEXT;
    using api_element = schema::vulkan::api_elements::VkGeneratedCommandsPipelineInfoEXT;

    VkGeneratedCommandsPipelineInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId pipeline{ format::kNullHandleId };
};

struct Decoded_VkGeneratedCommandsShaderInfoEXT
{
    using struct_type = VkGeneratedCommandsShaderInfoEXT;
    using api_element = schema::vulkan::api_elements::VkGeneratedCommandsShaderInfoEXT;

    VkGeneratedCommandsShaderInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkShaderEXT> pShaders;
};

struct Decoded_VkWriteIndirectExecutionSetShaderEXT
{
    using struct_type = VkWriteIndirectExecutionSetShaderEXT;
    using api_element = schema::vulkan::api_elements::VkWriteIndirectExecutionSetShaderEXT;

    VkWriteIndirectExecutionSetShaderEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId shader{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceImageAlignmentControlFeaturesMESA
{
    using struct_type = VkPhysicalDeviceImageAlignmentControlFeaturesMESA;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageAlignmentControlFeaturesMESA;

    VkPhysicalDeviceImageAlignmentControlFeaturesMESA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageAlignmentControlPropertiesMESA
{
    using struct_type = VkPhysicalDeviceImageAlignmentControlPropertiesMESA;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageAlignmentControlPropertiesMESA;

    VkPhysicalDeviceImageAlignmentControlPropertiesMESA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageAlignmentControlCreateInfoMESA
{
    using struct_type = VkImageAlignmentControlCreateInfoMESA;
    using api_element = schema::vulkan::api_elements::VkImageAlignmentControlCreateInfoMESA;

    VkImageAlignmentControlCreateInfoMESA* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPushConstantBankInfoNV
{
    using struct_type = VkPushConstantBankInfoNV;
    using api_element = schema::vulkan::api_elements::VkPushConstantBankInfoNV;

    VkPushConstantBankInfoNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePushConstantBankFeaturesNV
{
    using struct_type = VkPhysicalDevicePushConstantBankFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePushConstantBankFeaturesNV;

    VkPhysicalDevicePushConstantBankFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePushConstantBankPropertiesNV
{
    using struct_type = VkPhysicalDevicePushConstantBankPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePushConstantBankPropertiesNV;

    VkPhysicalDevicePushConstantBankPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT
{
    using struct_type = VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT;

    VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT
{
    using struct_type = VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT;

    VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDepthClampControlFeaturesEXT
{
    using struct_type = VkPhysicalDeviceDepthClampControlFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDepthClampControlFeaturesEXT;

    VkPhysicalDeviceDepthClampControlFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineViewportDepthClampControlCreateInfoEXT
{
    using struct_type = VkPipelineViewportDepthClampControlCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkPipelineViewportDepthClampControlCreateInfoEXT;

    VkPipelineViewportDepthClampControlCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDepthClampRangeEXT>* pDepthClampRange{ nullptr };
};

struct Decoded_VkPhysicalDeviceHdrVividFeaturesHUAWEI
{
    using struct_type = VkPhysicalDeviceHdrVividFeaturesHUAWEI;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceHdrVividFeaturesHUAWEI;

    VkPhysicalDeviceHdrVividFeaturesHUAWEI* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkHdrVividDynamicMetadataHUAWEI
{
    using struct_type = VkHdrVividDynamicMetadataHUAWEI;
    using api_element = schema::vulkan::api_elements::VkHdrVividDynamicMetadataHUAWEI;

    VkHdrVividDynamicMetadataHUAWEI* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pDynamicMetadata;
};

struct Decoded_VkCooperativeMatrixFlexibleDimensionsPropertiesNV
{
    using struct_type = VkCooperativeMatrixFlexibleDimensionsPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkCooperativeMatrixFlexibleDimensionsPropertiesNV;

    VkCooperativeMatrixFlexibleDimensionsPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrix2FeaturesNV
{
    using struct_type = VkPhysicalDeviceCooperativeMatrix2FeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrix2FeaturesNV;

    VkPhysicalDeviceCooperativeMatrix2FeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrix2PropertiesNV
{
    using struct_type = VkPhysicalDeviceCooperativeMatrix2PropertiesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrix2PropertiesNV;

    VkPhysicalDeviceCooperativeMatrix2PropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineOpacityMicromapFeaturesARM
{
    using struct_type = VkPhysicalDevicePipelineOpacityMicromapFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineOpacityMicromapFeaturesARM;

    VkPhysicalDevicePipelineOpacityMicromapFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImportMemoryMetalHandleInfoEXT
{
    using struct_type = VkImportMemoryMetalHandleInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImportMemoryMetalHandleInfoEXT;

    VkImportMemoryMetalHandleInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t handle{ 0 };
};

struct Decoded_VkMemoryMetalHandlePropertiesEXT
{
    using struct_type = VkMemoryMetalHandlePropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkMemoryMetalHandlePropertiesEXT;

    VkMemoryMetalHandlePropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkMemoryGetMetalHandleInfoEXT
{
    using struct_type = VkMemoryGetMetalHandleInfoEXT;
    using api_element = schema::vulkan::api_elements::VkMemoryGetMetalHandleInfoEXT;

    VkMemoryGetMetalHandleInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId memory{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDevicePerformanceCountersByRegionFeaturesARM
{
    using struct_type = VkPhysicalDevicePerformanceCountersByRegionFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePerformanceCountersByRegionFeaturesARM;

    VkPhysicalDevicePerformanceCountersByRegionFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePerformanceCountersByRegionPropertiesARM
{
    using struct_type = VkPhysicalDevicePerformanceCountersByRegionPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePerformanceCountersByRegionPropertiesARM;

    VkPhysicalDevicePerformanceCountersByRegionPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkExtent2D* performanceCounterRegionSize{ nullptr };
};

struct Decoded_VkPerformanceCounterARM
{
    using struct_type = VkPerformanceCounterARM;
    using api_element = schema::vulkan::api_elements::VkPerformanceCounterARM;

    VkPerformanceCounterARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPerformanceCounterDescriptionARM
{
    using struct_type = VkPerformanceCounterDescriptionARM;
    using api_element = schema::vulkan::api_elements::VkPerformanceCounterDescriptionARM;

    VkPerformanceCounterDescriptionARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StringDecoder name;
};

struct Decoded_VkRenderPassPerformanceCountersByRegionBeginInfoARM
{
    using struct_type = VkRenderPassPerformanceCountersByRegionBeginInfoARM;
    using api_element = schema::vulkan::api_elements::VkRenderPassPerformanceCountersByRegionBeginInfoARM;

    VkRenderPassPerformanceCountersByRegionBeginInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkDeviceAddress> pCounterAddresses;
    PointerDecoder<uint32_t> pCounterIndices;
};

struct Decoded_VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT
{
    using struct_type = VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT;

    VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFormatPackFeaturesARM
{
    using struct_type = VkPhysicalDeviceFormatPackFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFormatPackFeaturesARM;

    VkPhysicalDeviceFormatPackFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE
{
    using struct_type = VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE;

    VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE
{
    using struct_type = VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE;

    VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPipelineFragmentDensityMapLayeredCreateInfoVALVE
{
    using struct_type = VkPipelineFragmentDensityMapLayeredCreateInfoVALVE;
    using api_element = schema::vulkan::api_elements::VkPipelineFragmentDensityMapLayeredCreateInfoVALVE;

    VkPipelineFragmentDensityMapLayeredCreateInfoVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSetPresentConfigNV
{
    using struct_type = VkSetPresentConfigNV;
    using api_element = schema::vulkan::api_elements::VkSetPresentConfigNV;

    VkSetPresentConfigNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePresentMeteringFeaturesNV
{
    using struct_type = VkPhysicalDevicePresentMeteringFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePresentMeteringFeaturesNV;

    VkPhysicalDevicePresentMeteringFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT
{
    using struct_type = VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT;

    VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkSwapchainFlagsSurfaceCapabilitiesEXT
{
    using struct_type = VkSwapchainFlagsSurfaceCapabilitiesEXT;
    using api_element = schema::vulkan::api_elements::VkSwapchainFlagsSurfaceCapabilitiesEXT;

    VkSwapchainFlagsSurfaceCapabilitiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT
{
    using struct_type = VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT;

    VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShader64BitIndexingFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShader64BitIndexingFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShader64BitIndexingFeaturesEXT;

    VkPhysicalDeviceShader64BitIndexingFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCustomResolveFeaturesEXT
{
    using struct_type = VkPhysicalDeviceCustomResolveFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCustomResolveFeaturesEXT;

    VkPhysicalDeviceCustomResolveFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBeginCustomResolveInfoEXT
{
    using struct_type = VkBeginCustomResolveInfoEXT;
    using api_element = schema::vulkan::api_elements::VkBeginCustomResolveInfoEXT;

    VkBeginCustomResolveInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCustomResolveCreateInfoEXT
{
    using struct_type = VkCustomResolveCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkCustomResolveCreateInfoEXT;

    VkCustomResolveCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<VkFormat> pColorAttachmentFormats;
};

struct Decoded_VkPipelineCacheHeaderVersionDataGraphQCOM
{
    using struct_type = VkPipelineCacheHeaderVersionDataGraphQCOM;
    using api_element = schema::vulkan::api_elements::VkPipelineCacheHeaderVersionDataGraphQCOM;

    VkPipelineCacheHeaderVersionDataGraphQCOM* decoded_value{ nullptr };

    PointerDecoder<uint32_t> toolchainVersion;
};

struct Decoded_VkDataGraphPipelineBuiltinModelCreateInfoQCOM
{
    using struct_type = VkDataGraphPipelineBuiltinModelCreateInfoQCOM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineBuiltinModelCreateInfoQCOM;

    VkDataGraphPipelineBuiltinModelCreateInfoQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPhysicalDeviceDataGraphOperationSupportARM>* pOperation{ nullptr };
};

struct Decoded_VkPhysicalDeviceDataGraphModelFeaturesQCOM
{
    using struct_type = VkPhysicalDeviceDataGraphModelFeaturesQCOM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDataGraphModelFeaturesQCOM;

    VkPhysicalDeviceDataGraphModelFeaturesQCOM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM
{
    using struct_type = VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM;

    VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkQueueFamilyDataGraphOpticalFlowPropertiesARM
{
    using struct_type = VkQueueFamilyDataGraphOpticalFlowPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkQueueFamilyDataGraphOpticalFlowPropertiesARM;

    VkQueueFamilyDataGraphOpticalFlowPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineOpticalFlowCreateInfoARM
{
    using struct_type = VkDataGraphPipelineOpticalFlowCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineOpticalFlowCreateInfoARM;

    VkDataGraphPipelineOpticalFlowCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphOpticalFlowImageFormatPropertiesARM
{
    using struct_type = VkDataGraphOpticalFlowImageFormatPropertiesARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphOpticalFlowImageFormatPropertiesARM;

    VkDataGraphOpticalFlowImageFormatPropertiesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphOpticalFlowImageFormatInfoARM
{
    using struct_type = VkDataGraphOpticalFlowImageFormatInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphOpticalFlowImageFormatInfoARM;

    VkDataGraphOpticalFlowImageFormatInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineOpticalFlowDispatchInfoARM
{
    using struct_type = VkDataGraphPipelineOpticalFlowDispatchInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineOpticalFlowDispatchInfoARM;

    VkDataGraphPipelineOpticalFlowDispatchInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineResourceInfoImageLayoutARM
{
    using struct_type = VkDataGraphPipelineResourceInfoImageLayoutARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineResourceInfoImageLayoutARM;

    VkDataGraphPipelineResourceInfoImageLayoutARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineSingleNodeConnectionARM
{
    using struct_type = VkDataGraphPipelineSingleNodeConnectionARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineSingleNodeConnectionARM;

    VkDataGraphPipelineSingleNodeConnectionARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineSingleNodeCreateInfoARM
{
    using struct_type = VkDataGraphPipelineSingleNodeCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineSingleNodeCreateInfoARM;

    VkDataGraphPipelineSingleNodeCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkDataGraphPipelineSingleNodeConnectionARM>* pConnections{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderLongVectorFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderLongVectorFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderLongVectorFeaturesEXT;

    VkPhysicalDeviceShaderLongVectorFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderLongVectorPropertiesEXT
{
    using struct_type = VkPhysicalDeviceShaderLongVectorPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderLongVectorPropertiesEXT;

    VkPhysicalDeviceShaderLongVectorPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC
{
    using struct_type = VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC;

    VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT;

    VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkComputeOccupancyPriorityParametersNV
{
    using struct_type = VkComputeOccupancyPriorityParametersNV;
    using api_element = schema::vulkan::api_elements::VkComputeOccupancyPriorityParametersNV;

    VkComputeOccupancyPriorityParametersNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV
{
    using struct_type = VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV;

    VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMultiLevelAccelerationStructureFeaturesAMDX
{
    using struct_type = VkPhysicalDeviceMultiLevelAccelerationStructureFeaturesAMDX;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMultiLevelAccelerationStructureFeaturesAMDX;

    VkPhysicalDeviceMultiLevelAccelerationStructureFeaturesAMDX* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkCooperativeMatrixProperties2EXT
{
    using struct_type = VkCooperativeMatrixProperties2EXT;
    using api_element = schema::vulkan::api_elements::VkCooperativeMatrixProperties2EXT;

    VkCooperativeMatrixProperties2EXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixInfo2EXT
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixInfo2EXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixInfo2EXT;

    VkPhysicalDeviceCooperativeMatrixInfo2EXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT;

    VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT;

    VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM;

    VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT;

    VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE
{
    using struct_type = VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE;

    VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkThrottleHintSubmitInfoSEC
{
    using struct_type = VkThrottleHintSubmitInfoSEC;
    using api_element = schema::vulkan::api_elements::VkThrottleHintSubmitInfoSEC;

    VkThrottleHintSubmitInfoSEC* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceThrottleHintFeaturesSEC
{
    using struct_type = VkPhysicalDeviceThrottleHintFeaturesSEC;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceThrottleHintFeaturesSEC;

    VkPhysicalDeviceThrottleHintFeaturesSEC* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM
{
    using struct_type = VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM;

    VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineNeuralStatisticsCreateInfoARM
{
    using struct_type = VkDataGraphPipelineNeuralStatisticsCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineNeuralStatisticsCreateInfoARM;

    VkDataGraphPipelineNeuralStatisticsCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM
{
    using struct_type = VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM;
    using api_element = schema::vulkan::api_elements::VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM;

    VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT
{
    using struct_type = VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT;

    VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT
{
    using struct_type = VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT;

    VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT
{
    using struct_type = VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT;

    VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceImageTilingControlFeaturesEXT
{
    using struct_type = VkPhysicalDeviceImageTilingControlFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceImageTilingControlFeaturesEXT;

    VkPhysicalDeviceImageTilingControlFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkImageTilingControlCreateInfoEXT
{
    using struct_type = VkImageTilingControlCreateInfoEXT;
    using api_element = schema::vulkan::api_elements::VkImageTilingControlCreateInfoEXT;

    VkImageTilingControlCreateInfoEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV
{
    using struct_type = VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV;

    VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceCooperativeVectorFeaturesEXT
{
    using struct_type = VkPhysicalDeviceCooperativeVectorFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceCooperativeVectorFeaturesEXT;

    VkPhysicalDeviceCooperativeVectorFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT
{
    using struct_type = VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT;

    VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDevicePrivateDataBaseHandleFeaturesNV
{
    using struct_type = VkPhysicalDevicePrivateDataBaseHandleFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDevicePrivateDataBaseHandleFeaturesNV;

    VkPhysicalDevicePrivateDataBaseHandleFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceInfoPropertiesINTEL
{
    using struct_type = VkPhysicalDeviceInfoPropertiesINTEL;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceInfoPropertiesINTEL;

    VkPhysicalDeviceInfoPropertiesINTEL* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE
{
    using struct_type = VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE;

    VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE
{
    using struct_type = VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE;

    VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkBufferDeviceAddressAlignmentAllocateInfoVALVE
{
    using struct_type = VkBufferDeviceAddressAlignmentAllocateInfoVALVE;
    using api_element = schema::vulkan::api_elements::VkBufferDeviceAddressAlignmentAllocateInfoVALVE;

    VkBufferDeviceAddressAlignmentAllocateInfoVALVE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV
{
    using struct_type = VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV;

    VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkYcbcrImageMipmapsImageFormatPropertiesNV
{
    using struct_type = VkYcbcrImageMipmapsImageFormatPropertiesNV;
    using api_element = schema::vulkan::api_elements::VkYcbcrImageMipmapsImageFormatPropertiesNV;

    VkYcbcrImageMipmapsImageFormatPropertiesNV* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE
{
    using struct_type = VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE;

    VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkHdrSmpteSt209450GOOGLE
{
    using struct_type = VkHdrSmpteSt209450GOOGLE;
    using api_element = schema::vulkan::api_elements::VkHdrSmpteSt209450GOOGLE;

    VkHdrSmpteSt209450GOOGLE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pMetadata;
};

struct Decoded_VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE
{
    using struct_type = VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE;
    using api_element = schema::vulkan::api_elements::VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE;

    VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAccelerationStructureBuildRangeInfoKHR
{
    using struct_type = VkAccelerationStructureBuildRangeInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureBuildRangeInfoKHR;

    VkAccelerationStructureBuildRangeInfoKHR* decoded_value{ nullptr };
};

struct Decoded_VkAccelerationStructureGeometryTrianglesDataKHR
{
    using struct_type = VkAccelerationStructureGeometryTrianglesDataKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureGeometryTrianglesDataKHR;

    VkAccelerationStructureGeometryTrianglesDataKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* vertexData{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* indexData{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* transformData{ nullptr };
};

struct Decoded_VkAccelerationStructureGeometryAabbsDataKHR
{
    using struct_type = VkAccelerationStructureGeometryAabbsDataKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureGeometryAabbsDataKHR;

    VkAccelerationStructureGeometryAabbsDataKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* data{ nullptr };
};

struct Decoded_VkAccelerationStructureGeometryInstancesDataKHR
{
    using struct_type = VkAccelerationStructureGeometryInstancesDataKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureGeometryInstancesDataKHR;

    VkAccelerationStructureGeometryInstancesDataKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* data{ nullptr };
};

struct Decoded_VkAccelerationStructureBuildGeometryInfoKHR
{
    using struct_type = VkAccelerationStructureBuildGeometryInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureBuildGeometryInfoKHR;

    VkAccelerationStructureBuildGeometryInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId srcAccelerationStructure{ format::kNullHandleId };
    format::HandleId dstAccelerationStructure{ format::kNullHandleId };
    StructPointerDecoder<Decoded_VkAccelerationStructureGeometryKHR>* pGeometries{ nullptr };
    StructPointerDecoder<Decoded_VkAccelerationStructureGeometryKHR*>* ppGeometries{ nullptr };
    Decoded_VkDeviceOrHostAddressKHR* scratchData{ nullptr };
};

struct Decoded_VkAccelerationStructureCreateInfoKHR
{
    using struct_type = VkAccelerationStructureCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureCreateInfoKHR;

    VkAccelerationStructureCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId buffer{ format::kNullHandleId };
};

struct Decoded_VkWriteDescriptorSetAccelerationStructureKHR
{
    using struct_type = VkWriteDescriptorSetAccelerationStructureKHR;
    using api_element = schema::vulkan::api_elements::VkWriteDescriptorSetAccelerationStructureKHR;

    VkWriteDescriptorSetAccelerationStructureKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructures;
};

struct Decoded_VkPhysicalDeviceAccelerationStructureFeaturesKHR
{
    using struct_type = VkPhysicalDeviceAccelerationStructureFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceAccelerationStructureFeaturesKHR;

    VkPhysicalDeviceAccelerationStructureFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceAccelerationStructurePropertiesKHR
{
    using struct_type = VkPhysicalDeviceAccelerationStructurePropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceAccelerationStructurePropertiesKHR;

    VkPhysicalDeviceAccelerationStructurePropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkAccelerationStructureDeviceAddressInfoKHR
{
    using struct_type = VkAccelerationStructureDeviceAddressInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureDeviceAddressInfoKHR;

    VkAccelerationStructureDeviceAddressInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId accelerationStructure{ format::kNullHandleId };
};

struct Decoded_VkAccelerationStructureVersionInfoKHR
{
    using struct_type = VkAccelerationStructureVersionInfoKHR;
    using api_element = schema::vulkan::api_elements::VkAccelerationStructureVersionInfoKHR;

    VkAccelerationStructureVersionInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint8_t> pVersionData;
};

struct Decoded_VkCopyAccelerationStructureToMemoryInfoKHR
{
    using struct_type = VkCopyAccelerationStructureToMemoryInfoKHR;
    using api_element = schema::vulkan::api_elements::VkCopyAccelerationStructureToMemoryInfoKHR;

    VkCopyAccelerationStructureToMemoryInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId src{ format::kNullHandleId };
    Decoded_VkDeviceOrHostAddressKHR* dst{ nullptr };
};

struct Decoded_VkCopyMemoryToAccelerationStructureInfoKHR
{
    using struct_type = VkCopyMemoryToAccelerationStructureInfoKHR;
    using api_element = schema::vulkan::api_elements::VkCopyMemoryToAccelerationStructureInfoKHR;

    VkCopyMemoryToAccelerationStructureInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    Decoded_VkDeviceOrHostAddressConstKHR* src{ nullptr };
    format::HandleId dst{ format::kNullHandleId };
};

struct Decoded_VkCopyAccelerationStructureInfoKHR
{
    using struct_type = VkCopyAccelerationStructureInfoKHR;
    using api_element = schema::vulkan::api_elements::VkCopyAccelerationStructureInfoKHR;

    VkCopyAccelerationStructureInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    format::HandleId src{ format::kNullHandleId };
    format::HandleId dst{ format::kNullHandleId };
};

struct Decoded_VkRayTracingShaderGroupCreateInfoKHR
{
    using struct_type = VkRayTracingShaderGroupCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkRayTracingShaderGroupCreateInfoKHR;

    VkRayTracingShaderGroupCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    uint64_t pShaderGroupCaptureReplayHandle{ 0 };
};

struct Decoded_VkRayTracingPipelineInterfaceCreateInfoKHR
{
    using struct_type = VkRayTracingPipelineInterfaceCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkRayTracingPipelineInterfaceCreateInfoKHR;

    VkRayTracingPipelineInterfaceCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkRayTracingPipelineCreateInfoKHR
{
    using struct_type = VkRayTracingPipelineCreateInfoKHR;
    using api_element = schema::vulkan::api_elements::VkRayTracingPipelineCreateInfoKHR;

    VkRayTracingPipelineCreateInfoKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineShaderStageCreateInfo>* pStages{ nullptr };
    StructPointerDecoder<Decoded_VkRayTracingShaderGroupCreateInfoKHR>* pGroups{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineLibraryCreateInfoKHR>* pLibraryInfo{ nullptr };
    StructPointerDecoder<Decoded_VkRayTracingPipelineInterfaceCreateInfoKHR>* pLibraryInterface{ nullptr };
    StructPointerDecoder<Decoded_VkPipelineDynamicStateCreateInfo>* pDynamicState{ nullptr };
    format::HandleId layout{ format::kNullHandleId };
    format::HandleId basePipelineHandle{ format::kNullHandleId };
};

struct Decoded_VkPhysicalDeviceRayTracingPipelineFeaturesKHR
{
    using struct_type = VkPhysicalDeviceRayTracingPipelineFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingPipelineFeaturesKHR;

    VkPhysicalDeviceRayTracingPipelineFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayTracingPipelinePropertiesKHR
{
    using struct_type = VkPhysicalDeviceRayTracingPipelinePropertiesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayTracingPipelinePropertiesKHR;

    VkPhysicalDeviceRayTracingPipelinePropertiesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkStridedDeviceAddressRegionKHR
{
    using struct_type = VkStridedDeviceAddressRegionKHR;
    using api_element = schema::vulkan::api_elements::VkStridedDeviceAddressRegionKHR;

    VkStridedDeviceAddressRegionKHR* decoded_value{ nullptr };
};

struct Decoded_VkTraceRaysIndirectCommandKHR
{
    using struct_type = VkTraceRaysIndirectCommandKHR;
    using api_element = schema::vulkan::api_elements::VkTraceRaysIndirectCommandKHR;

    VkTraceRaysIndirectCommandKHR* decoded_value{ nullptr };
};

struct Decoded_VkPhysicalDeviceRayQueryFeaturesKHR
{
    using struct_type = VkPhysicalDeviceRayQueryFeaturesKHR;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceRayQueryFeaturesKHR;

    VkPhysicalDeviceRayQueryFeaturesKHR* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMeshShaderFeaturesEXT
{
    using struct_type = VkPhysicalDeviceMeshShaderFeaturesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMeshShaderFeaturesEXT;

    VkPhysicalDeviceMeshShaderFeaturesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
};

struct Decoded_VkPhysicalDeviceMeshShaderPropertiesEXT
{
    using struct_type = VkPhysicalDeviceMeshShaderPropertiesEXT;
    using api_element = schema::vulkan::api_elements::VkPhysicalDeviceMeshShaderPropertiesEXT;

    VkPhysicalDeviceMeshShaderPropertiesEXT* decoded_value{ nullptr };

    PNextNode* pNext{ nullptr };
    PointerDecoder<uint32_t> maxTaskWorkGroupCount;
    PointerDecoder<uint32_t> maxTaskWorkGroupSize;
    PointerDecoder<uint32_t> maxMeshWorkGroupCount;
    PointerDecoder<uint32_t> maxMeshWorkGroupSize;
};

struct Decoded_VkDrawMeshTasksIndirectCommandEXT
{
    using struct_type = VkDrawMeshTasksIndirectCommandEXT;
    using api_element = schema::vulkan::api_elements::VkDrawMeshTasksIndirectCommandEXT;

    VkDrawMeshTasksIndirectCommandEXT* decoded_value{ nullptr };
};

typedef Decoded_VkPhysicalDeviceVariablePointersFeatures Decoded_VkPhysicalDeviceVariablePointerFeatures;

typedef Decoded_VkPhysicalDeviceShaderDrawParametersFeatures Decoded_VkPhysicalDeviceShaderDrawParameterFeatures;

typedef Decoded_VkRenderingInfo Decoded_VkRenderingInfoKHR;

typedef Decoded_VkRenderingAttachmentInfo Decoded_VkRenderingAttachmentInfoKHR;

typedef Decoded_VkPipelineRenderingCreateInfo Decoded_VkPipelineRenderingCreateInfoKHR;

typedef Decoded_VkPhysicalDeviceDynamicRenderingFeatures Decoded_VkPhysicalDeviceDynamicRenderingFeaturesKHR;

typedef Decoded_VkCommandBufferInheritanceRenderingInfo Decoded_VkCommandBufferInheritanceRenderingInfoKHR;

typedef Decoded_VkRenderPassMultiviewCreateInfo Decoded_VkRenderPassMultiviewCreateInfoKHR;

typedef Decoded_VkPhysicalDeviceMultiviewFeatures Decoded_VkPhysicalDeviceMultiviewFeaturesKHR;

typedef Decoded_VkPhysicalDeviceMultiviewProperties Decoded_VkPhysicalDeviceMultiviewPropertiesKHR;

typedef Decoded_VkPhysicalDeviceFeatures2 Decoded_VkPhysicalDeviceFeatures2KHR;

typedef Decoded_VkPhysicalDeviceProperties2 Decoded_VkPhysicalDeviceProperties2KHR;

typedef Decoded_VkFormatProperties2 Decoded_VkFormatProperties2KHR;

typedef Decoded_VkImageFormatProperties2 Decoded_VkImageFormatProperties2KHR;

typedef Decoded_VkPhysicalDeviceImageFormatInfo2 Decoded_VkPhysicalDeviceImageFormatInfo2KHR;

typedef Decoded_VkQueueFamilyProperties2 Decoded_VkQueueFamilyProperties2KHR;

typedef Decoded_VkPhysicalDeviceMemoryProperties2 Decoded_VkPhysicalDeviceMemoryProperties2KHR;

typedef Decoded_VkSparseImageFormatProperties2 Decoded_VkSparseImageFormatProperties2KHR;

typedef Decoded_VkPhysicalDeviceSparseImageFormatInfo2 Decoded_VkPhysicalDeviceSparseImageFormatInfo2KHR;

typedef Decoded_VkMemoryAllocateFlagsInfo Decoded_VkMemoryAllocateFlagsInfoKHR;

typedef Decoded_VkDeviceGroupRenderPassBeginInfo Decoded_VkDeviceGroupRenderPassBeginInfoKHR;

typedef Decoded_VkDeviceGroupCommandBufferBeginInfo Decoded_VkDeviceGroupCommandBufferBeginInfoKHR;

typedef Decoded_VkDeviceGroupSubmitInfo Decoded_VkDeviceGroupSubmitInfoKHR;

typedef Decoded_VkDeviceGroupBindSparseInfo Decoded_VkDeviceGroupBindSparseInfoKHR;

typedef Decoded_VkBindBufferMemoryDeviceGroupInfo Decoded_VkBindBufferMemoryDeviceGroupInfoKHR;

typedef Decoded_VkBindImageMemoryDeviceGroupInfo Decoded_VkBindImageMemoryDeviceGroupInfoKHR;

typedef Decoded_VkPhysicalDeviceGroupProperties Decoded_VkPhysicalDeviceGroupPropertiesKHR;

typedef Decoded_VkDeviceGroupDeviceCreateInfo Decoded_VkDeviceGroupDeviceCreateInfoKHR;

typedef Decoded_VkExternalMemoryProperties Decoded_VkExternalMemoryPropertiesKHR;

typedef Decoded_VkPhysicalDeviceExternalImageFormatInfo Decoded_VkPhysicalDeviceExternalImageFormatInfoKHR;

typedef Decoded_VkExternalImageFormatProperties Decoded_VkExternalImageFormatPropertiesKHR;

typedef Decoded_VkPhysicalDeviceExternalBufferInfo Decoded_VkPhysicalDeviceExternalBufferInfoKHR;

typedef Decoded_VkExternalBufferProperties Decoded_VkExternalBufferPropertiesKHR;

typedef Decoded_VkPhysicalDeviceIDProperties Decoded_VkPhysicalDeviceIDPropertiesKHR;

typedef Decoded_VkExternalMemoryImageCreateInfo Decoded_VkExternalMemoryImageCreateInfoKHR;

typedef Decoded_VkExternalMemoryBufferCreateInfo Decoded_VkExternalMemoryBufferCreateInfoKHR;

typedef Decoded_VkExportMemoryAllocateInfo Decoded_VkExportMemoryAllocateInfoKHR;

typedef Decoded_VkPhysicalDeviceExternalSemaphoreInfo Decoded_VkPhysicalDeviceExternalSemaphoreInfoKHR;

typedef Decoded_VkExternalSemaphoreProperties Decoded_VkExternalSemaphorePropertiesKHR;

typedef Decoded_VkExportSemaphoreCreateInfo Decoded_VkExportSemaphoreCreateInfoKHR;

typedef Decoded_VkPhysicalDevicePushDescriptorProperties Decoded_VkPhysicalDevicePushDescriptorPropertiesKHR;

typedef Decoded_VkPhysicalDeviceShaderFloat16Int8Features Decoded_VkPhysicalDeviceShaderFloat16Int8FeaturesKHR;

typedef Decoded_VkPhysicalDeviceShaderFloat16Int8Features Decoded_VkPhysicalDeviceFloat16Int8FeaturesKHR;

typedef Decoded_VkPhysicalDevice16BitStorageFeatures Decoded_VkPhysicalDevice16BitStorageFeaturesKHR;

typedef Decoded_VkDescriptorUpdateTemplateEntry Decoded_VkDescriptorUpdateTemplateEntryKHR;

typedef Decoded_VkDescriptorUpdateTemplateCreateInfo Decoded_VkDescriptorUpdateTemplateCreateInfoKHR;

typedef Decoded_VkPhysicalDeviceImagelessFramebufferFeatures Decoded_VkPhysicalDeviceImagelessFramebufferFeaturesKHR;

typedef Decoded_VkFramebufferAttachmentsCreateInfo Decoded_VkFramebufferAttachmentsCreateInfoKHR;

typedef Decoded_VkFramebufferAttachmentImageInfo Decoded_VkFramebufferAttachmentImageInfoKHR;

typedef Decoded_VkRenderPassAttachmentBeginInfo Decoded_VkRenderPassAttachmentBeginInfoKHR;

typedef Decoded_VkRenderPassCreateInfo2 Decoded_VkRenderPassCreateInfo2KHR;

typedef Decoded_VkAttachmentDescription2 Decoded_VkAttachmentDescription2KHR;

typedef Decoded_VkAttachmentReference2 Decoded_VkAttachmentReference2KHR;

typedef Decoded_VkSubpassDescription2 Decoded_VkSubpassDescription2KHR;

typedef Decoded_VkSubpassDependency2 Decoded_VkSubpassDependency2KHR;

typedef Decoded_VkSubpassBeginInfo Decoded_VkSubpassBeginInfoKHR;

typedef Decoded_VkSubpassEndInfo Decoded_VkSubpassEndInfoKHR;

typedef Decoded_VkPhysicalDeviceExternalFenceInfo Decoded_VkPhysicalDeviceExternalFenceInfoKHR;

typedef Decoded_VkExternalFenceProperties Decoded_VkExternalFencePropertiesKHR;

typedef Decoded_VkExportFenceCreateInfo Decoded_VkExportFenceCreateInfoKHR;

typedef Decoded_VkPhysicalDevicePointClippingProperties Decoded_VkPhysicalDevicePointClippingPropertiesKHR;

typedef Decoded_VkRenderPassInputAttachmentAspectCreateInfo Decoded_VkRenderPassInputAttachmentAspectCreateInfoKHR;

typedef Decoded_VkInputAttachmentAspectReference Decoded_VkInputAttachmentAspectReferenceKHR;

typedef Decoded_VkImageViewUsageCreateInfo Decoded_VkImageViewUsageCreateInfoKHR;

typedef Decoded_VkPipelineTessellationDomainOriginStateCreateInfo Decoded_VkPipelineTessellationDomainOriginStateCreateInfoKHR;

typedef Decoded_VkPhysicalDeviceVariablePointersFeatures Decoded_VkPhysicalDeviceVariablePointerFeaturesKHR;

typedef Decoded_VkPhysicalDeviceVariablePointersFeatures Decoded_VkPhysicalDeviceVariablePointersFeaturesKHR;

typedef Decoded_VkMemoryDedicatedRequirements Decoded_VkMemoryDedicatedRequirementsKHR;

typedef Decoded_VkMemoryDedicatedAllocateInfo Decoded_VkMemoryDedicatedAllocateInfoKHR;

typedef Decoded_VkBufferMemoryRequirementsInfo2 Decoded_VkBufferMemoryRequirementsInfo2KHR;

typedef Decoded_VkImageMemoryRequirementsInfo2 Decoded_VkImageMemoryRequirementsInfo2KHR;

typedef Decoded_VkImageSparseMemoryRequirementsInfo2 Decoded_VkImageSparseMemoryRequirementsInfo2KHR;

typedef Decoded_VkMemoryRequirements2 Decoded_VkMemoryRequirements2KHR;

typedef Decoded_VkSparseImageMemoryRequirements2 Decoded_VkSparseImageMemoryRequirements2KHR;

typedef Decoded_VkImageFormatListCreateInfo Decoded_VkImageFormatListCreateInfoKHR;

typedef Decoded_VkSamplerYcbcrConversionCreateInfo Decoded_VkSamplerYcbcrConversionCreateInfoKHR;

typedef Decoded_VkSamplerYcbcrConversionInfo Decoded_VkSamplerYcbcrConversionInfoKHR;

typedef Decoded_VkBindImagePlaneMemoryInfo Decoded_VkBindImagePlaneMemoryInfoKHR;

typedef Decoded_VkImagePlaneMemoryRequirementsInfo Decoded_VkImagePlaneMemoryRequirementsInfoKHR;

typedef Decoded_VkPhysicalDeviceSamplerYcbcrConversionFeatures Decoded_VkPhysicalDeviceSamplerYcbcrConversionFeaturesKHR;

typedef Decoded_VkSamplerYcbcrConversionImageFormatProperties Decoded_VkSamplerYcbcrConversionImageFormatPropertiesKHR;

typedef Decoded_VkBindBufferMemoryInfo Decoded_VkBindBufferMemoryInfoKHR;

typedef Decoded_VkBindImageMemoryInfo Decoded_VkBindImageMemoryInfoKHR;

typedef Decoded_VkPhysicalDeviceMaintenance3Properties Decoded_VkPhysicalDeviceMaintenance3PropertiesKHR;

typedef Decoded_VkDescriptorSetLayoutSupport Decoded_VkDescriptorSetLayoutSupportKHR;

typedef Decoded_VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures Decoded_VkPhysicalDeviceShaderSubgroupExtendedTypesFeaturesKHR;

typedef Decoded_VkPhysicalDevice8BitStorageFeatures Decoded_VkPhysicalDevice8BitStorageFeaturesKHR;

typedef Decoded_VkPhysicalDeviceShaderAtomicInt64Features Decoded_VkPhysicalDeviceShaderAtomicInt64FeaturesKHR;

typedef Decoded_VkDeviceQueueGlobalPriorityCreateInfo Decoded_VkDeviceQueueGlobalPriorityCreateInfoKHR;

typedef Decoded_VkPhysicalDeviceGlobalPriorityQueryFeatures Decoded_VkPhysicalDeviceGlobalPriorityQueryFeaturesKHR;

typedef Decoded_VkQueueFamilyGlobalPriorityProperties Decoded_VkQueueFamilyGlobalPriorityPropertiesKHR;

typedef Decoded_VkConformanceVersion Decoded_VkConformanceVersionKHR;

typedef Decoded_VkPhysicalDeviceDriverProperties Decoded_VkPhysicalDeviceDriverPropertiesKHR;

typedef Decoded_VkPhysicalDeviceFloatControlsProperties Decoded_VkPhysicalDeviceFloatControlsPropertiesKHR;

typedef Decoded_VkSubpassDescriptionDepthStencilResolve Decoded_VkSubpassDescriptionDepthStencilResolveKHR;

typedef Decoded_VkPhysicalDeviceDepthStencilResolveProperties Decoded_VkPhysicalDeviceDepthStencilResolvePropertiesKHR;

typedef Decoded_VkPhysicalDeviceTimelineSemaphoreFeatures Decoded_VkPhysicalDeviceTimelineSemaphoreFeaturesKHR;

typedef Decoded_VkPhysicalDeviceTimelineSemaphoreProperties Decoded_VkPhysicalDeviceTimelineSemaphorePropertiesKHR;

typedef Decoded_VkSemaphoreTypeCreateInfo Decoded_VkSemaphoreTypeCreateInfoKHR;

typedef Decoded_VkTimelineSemaphoreSubmitInfo Decoded_VkTimelineSemaphoreSubmitInfoKHR;

typedef Decoded_VkSemaphoreWaitInfo Decoded_VkSemaphoreWaitInfoKHR;

typedef Decoded_VkSemaphoreSignalInfo Decoded_VkSemaphoreSignalInfoKHR;

typedef Decoded_VkPhysicalDeviceVulkanMemoryModelFeatures Decoded_VkPhysicalDeviceVulkanMemoryModelFeaturesKHR;

typedef Decoded_VkPhysicalDeviceShaderTerminateInvocationFeatures Decoded_VkPhysicalDeviceShaderTerminateInvocationFeaturesKHR;

typedef Decoded_VkPhysicalDeviceDynamicRenderingLocalReadFeatures Decoded_VkPhysicalDeviceDynamicRenderingLocalReadFeaturesKHR;

typedef Decoded_VkRenderingAttachmentLocationInfo Decoded_VkRenderingAttachmentLocationInfoKHR;

typedef Decoded_VkRenderingInputAttachmentIndexInfo Decoded_VkRenderingInputAttachmentIndexInfoKHR;

typedef Decoded_VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures Decoded_VkPhysicalDeviceSeparateDepthStencilLayoutsFeaturesKHR;

typedef Decoded_VkAttachmentReferenceStencilLayout Decoded_VkAttachmentReferenceStencilLayoutKHR;

typedef Decoded_VkAttachmentDescriptionStencilLayout Decoded_VkAttachmentDescriptionStencilLayoutKHR;

typedef Decoded_VkPhysicalDeviceUniformBufferStandardLayoutFeatures Decoded_VkPhysicalDeviceUniformBufferStandardLayoutFeaturesKHR;

typedef Decoded_VkPhysicalDeviceBufferDeviceAddressFeatures Decoded_VkPhysicalDeviceBufferDeviceAddressFeaturesKHR;

typedef Decoded_VkBufferDeviceAddressInfo Decoded_VkBufferDeviceAddressInfoKHR;

typedef Decoded_VkBufferOpaqueCaptureAddressCreateInfo Decoded_VkBufferOpaqueCaptureAddressCreateInfoKHR;

typedef Decoded_VkMemoryOpaqueCaptureAddressAllocateInfo Decoded_VkMemoryOpaqueCaptureAddressAllocateInfoKHR;

typedef Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo Decoded_VkDeviceMemoryOpaqueCaptureAddressInfoKHR;

typedef Decoded_VkMemoryMapInfo Decoded_VkMemoryMapInfoKHR;

typedef Decoded_VkMemoryUnmapInfo Decoded_VkMemoryUnmapInfoKHR;

typedef Decoded_VkPhysicalDeviceShaderIntegerDotProductFeatures Decoded_VkPhysicalDeviceShaderIntegerDotProductFeaturesKHR;

typedef Decoded_VkPhysicalDeviceShaderIntegerDotProductProperties Decoded_VkPhysicalDeviceShaderIntegerDotProductPropertiesKHR;

typedef Decoded_VkMemoryBarrier2 Decoded_VkMemoryBarrier2KHR;

typedef Decoded_VkBufferMemoryBarrier2 Decoded_VkBufferMemoryBarrier2KHR;

typedef Decoded_VkImageMemoryBarrier2 Decoded_VkImageMemoryBarrier2KHR;

typedef Decoded_VkDependencyInfo Decoded_VkDependencyInfoKHR;

typedef Decoded_VkSubmitInfo2 Decoded_VkSubmitInfo2KHR;

typedef Decoded_VkSemaphoreSubmitInfo Decoded_VkSemaphoreSubmitInfoKHR;

typedef Decoded_VkCommandBufferSubmitInfo Decoded_VkCommandBufferSubmitInfoKHR;

typedef Decoded_VkPhysicalDeviceSynchronization2Features Decoded_VkPhysicalDeviceSynchronization2FeaturesKHR;

typedef Decoded_VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures Decoded_VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeaturesKHR;

typedef Decoded_VkCopyBufferInfo2 Decoded_VkCopyBufferInfo2KHR;

typedef Decoded_VkCopyImageInfo2 Decoded_VkCopyImageInfo2KHR;

typedef Decoded_VkCopyBufferToImageInfo2 Decoded_VkCopyBufferToImageInfo2KHR;

typedef Decoded_VkCopyImageToBufferInfo2 Decoded_VkCopyImageToBufferInfo2KHR;

typedef Decoded_VkBlitImageInfo2 Decoded_VkBlitImageInfo2KHR;

typedef Decoded_VkResolveImageInfo2 Decoded_VkResolveImageInfo2KHR;

typedef Decoded_VkBufferCopy2 Decoded_VkBufferCopy2KHR;

typedef Decoded_VkImageCopy2 Decoded_VkImageCopy2KHR;

typedef Decoded_VkImageBlit2 Decoded_VkImageBlit2KHR;

typedef Decoded_VkBufferImageCopy2 Decoded_VkBufferImageCopy2KHR;

typedef Decoded_VkImageResolve2 Decoded_VkImageResolve2KHR;

typedef Decoded_VkFormatProperties3 Decoded_VkFormatProperties3KHR;

typedef Decoded_VkPhysicalDeviceMaintenance4Features Decoded_VkPhysicalDeviceMaintenance4FeaturesKHR;

typedef Decoded_VkPhysicalDeviceMaintenance4Properties Decoded_VkPhysicalDeviceMaintenance4PropertiesKHR;

typedef Decoded_VkDeviceBufferMemoryRequirements Decoded_VkDeviceBufferMemoryRequirementsKHR;

typedef Decoded_VkDeviceImageMemoryRequirements Decoded_VkDeviceImageMemoryRequirementsKHR;

typedef Decoded_VkPhysicalDeviceShaderSubgroupRotateFeatures Decoded_VkPhysicalDeviceShaderSubgroupRotateFeaturesKHR;

typedef Decoded_VkPhysicalDeviceMaintenance5Features Decoded_VkPhysicalDeviceMaintenance5FeaturesKHR;

typedef Decoded_VkPhysicalDeviceMaintenance5Properties Decoded_VkPhysicalDeviceMaintenance5PropertiesKHR;

typedef Decoded_VkRenderingAreaInfo Decoded_VkRenderingAreaInfoKHR;

typedef Decoded_VkDeviceImageSubresourceInfo Decoded_VkDeviceImageSubresourceInfoKHR;

typedef Decoded_VkImageSubresource2 Decoded_VkImageSubresource2KHR;

typedef Decoded_VkSubresourceLayout2 Decoded_VkSubresourceLayout2KHR;

typedef Decoded_VkPipelineCreateFlags2CreateInfo Decoded_VkPipelineCreateFlags2CreateInfoKHR;

typedef Decoded_VkBufferUsageFlags2CreateInfo Decoded_VkBufferUsageFlags2CreateInfoKHR;

typedef Decoded_VkPhysicalDeviceVertexAttributeDivisorProperties Decoded_VkPhysicalDeviceVertexAttributeDivisorPropertiesKHR;

typedef Decoded_VkVertexInputBindingDivisorDescription Decoded_VkVertexInputBindingDivisorDescriptionKHR;

typedef Decoded_VkPipelineVertexInputDivisorStateCreateInfo Decoded_VkPipelineVertexInputDivisorStateCreateInfoKHR;

typedef Decoded_VkPhysicalDeviceVertexAttributeDivisorFeatures Decoded_VkPhysicalDeviceVertexAttributeDivisorFeaturesKHR;

typedef Decoded_VkPhysicalDeviceShaderFloatControls2Features Decoded_VkPhysicalDeviceShaderFloatControls2FeaturesKHR;

typedef Decoded_VkPhysicalDeviceIndexTypeUint8Features Decoded_VkPhysicalDeviceIndexTypeUint8FeaturesKHR;

typedef Decoded_VkPhysicalDeviceLineRasterizationFeatures Decoded_VkPhysicalDeviceLineRasterizationFeaturesKHR;

typedef Decoded_VkPhysicalDeviceLineRasterizationProperties Decoded_VkPhysicalDeviceLineRasterizationPropertiesKHR;

typedef Decoded_VkPipelineRasterizationLineStateCreateInfo Decoded_VkPipelineRasterizationLineStateCreateInfoKHR;

typedef Decoded_VkPhysicalDeviceShaderExpectAssumeFeatures Decoded_VkPhysicalDeviceShaderExpectAssumeFeaturesKHR;

typedef Decoded_VkPhysicalDeviceMaintenance6Features Decoded_VkPhysicalDeviceMaintenance6FeaturesKHR;

typedef Decoded_VkPhysicalDeviceMaintenance6Properties Decoded_VkPhysicalDeviceMaintenance6PropertiesKHR;

typedef Decoded_VkBindMemoryStatus Decoded_VkBindMemoryStatusKHR;

typedef Decoded_VkBindDescriptorSetsInfo Decoded_VkBindDescriptorSetsInfoKHR;

typedef Decoded_VkPushConstantsInfo Decoded_VkPushConstantsInfoKHR;

typedef Decoded_VkPushDescriptorSetInfo Decoded_VkPushDescriptorSetInfoKHR;

typedef Decoded_VkPushDescriptorSetWithTemplateInfo Decoded_VkPushDescriptorSetWithTemplateInfoKHR;

typedef Decoded_VkPhysicalDeviceTextureCompressionASTCHDRFeatures Decoded_VkPhysicalDeviceTextureCompressionASTCHDRFeaturesEXT;

typedef Decoded_VkPhysicalDevicePipelineRobustnessFeatures Decoded_VkPhysicalDevicePipelineRobustnessFeaturesEXT;

typedef Decoded_VkPhysicalDevicePipelineRobustnessProperties Decoded_VkPhysicalDevicePipelineRobustnessPropertiesEXT;

typedef Decoded_VkPipelineRobustnessCreateInfo Decoded_VkPipelineRobustnessCreateInfoEXT;

typedef Decoded_VkSamplerReductionModeCreateInfo Decoded_VkSamplerReductionModeCreateInfoEXT;

typedef Decoded_VkPhysicalDeviceSamplerFilterMinmaxProperties Decoded_VkPhysicalDeviceSamplerFilterMinmaxPropertiesEXT;

typedef Decoded_VkDeviceAddressRangeKHR Decoded_VkDeviceAddressRangeEXT;

typedef Decoded_VkPhysicalDeviceInlineUniformBlockFeatures Decoded_VkPhysicalDeviceInlineUniformBlockFeaturesEXT;

typedef Decoded_VkPhysicalDeviceInlineUniformBlockProperties Decoded_VkPhysicalDeviceInlineUniformBlockPropertiesEXT;

typedef Decoded_VkWriteDescriptorSetInlineUniformBlock Decoded_VkWriteDescriptorSetInlineUniformBlockEXT;

typedef Decoded_VkDescriptorPoolInlineUniformBlockCreateInfo Decoded_VkDescriptorPoolInlineUniformBlockCreateInfoEXT;

typedef Decoded_VkAttachmentSampleCountInfoAMD Decoded_VkAttachmentSampleCountInfoNV;

typedef Decoded_VkDescriptorSetLayoutBindingFlagsCreateInfo Decoded_VkDescriptorSetLayoutBindingFlagsCreateInfoEXT;

typedef Decoded_VkPhysicalDeviceDescriptorIndexingFeatures Decoded_VkPhysicalDeviceDescriptorIndexingFeaturesEXT;

typedef Decoded_VkPhysicalDeviceDescriptorIndexingProperties Decoded_VkPhysicalDeviceDescriptorIndexingPropertiesEXT;

typedef Decoded_VkDescriptorSetVariableDescriptorCountAllocateInfo Decoded_VkDescriptorSetVariableDescriptorCountAllocateInfoEXT;

typedef Decoded_VkDescriptorSetVariableDescriptorCountLayoutSupport Decoded_VkDescriptorSetVariableDescriptorCountLayoutSupportEXT;

typedef Decoded_VkTransformMatrixKHR Decoded_VkTransformMatrixNV;

typedef Decoded_VkAabbPositionsKHR Decoded_VkAabbPositionsNV;

typedef Decoded_VkAccelerationStructureInstanceKHR Decoded_VkAccelerationStructureInstanceNV;

typedef Decoded_VkDeviceQueueGlobalPriorityCreateInfo Decoded_VkDeviceQueueGlobalPriorityCreateInfoEXT;

typedef Decoded_VkCalibratedTimestampInfoKHR Decoded_VkCalibratedTimestampInfoEXT;

typedef Decoded_VkVertexInputBindingDivisorDescription Decoded_VkVertexInputBindingDivisorDescriptionEXT;

typedef Decoded_VkPipelineVertexInputDivisorStateCreateInfo Decoded_VkPipelineVertexInputDivisorStateCreateInfoEXT;

typedef Decoded_VkPhysicalDeviceVertexAttributeDivisorFeatures Decoded_VkPhysicalDeviceVertexAttributeDivisorFeaturesEXT;

typedef Decoded_VkPipelineCreationFeedbackCreateInfo Decoded_VkPipelineCreationFeedbackCreateInfoEXT;

typedef Decoded_VkPipelineCreationFeedback Decoded_VkPipelineCreationFeedbackEXT;

typedef Decoded_VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR Decoded_VkPhysicalDeviceComputeShaderDerivativesFeaturesNV;

typedef Decoded_VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR Decoded_VkPhysicalDeviceFragmentShaderBarycentricFeaturesNV;

typedef Decoded_VkQueryPoolPerformanceQueryCreateInfoINTEL Decoded_VkQueryPoolCreateInfoINTEL;

typedef Decoded_VkPhysicalDeviceScalarBlockLayoutFeatures Decoded_VkPhysicalDeviceScalarBlockLayoutFeaturesEXT;

typedef Decoded_VkPhysicalDeviceSubgroupSizeControlFeatures Decoded_VkPhysicalDeviceSubgroupSizeControlFeaturesEXT;

typedef Decoded_VkPhysicalDeviceSubgroupSizeControlProperties Decoded_VkPhysicalDeviceSubgroupSizeControlPropertiesEXT;

typedef Decoded_VkPipelineShaderStageRequiredSubgroupSizeCreateInfo Decoded_VkPipelineShaderStageRequiredSubgroupSizeCreateInfoEXT;

typedef Decoded_VkPhysicalDeviceBufferDeviceAddressFeaturesEXT Decoded_VkPhysicalDeviceBufferAddressFeaturesEXT;

typedef Decoded_VkBufferDeviceAddressInfo Decoded_VkBufferDeviceAddressInfoEXT;

typedef Decoded_VkPhysicalDeviceToolProperties Decoded_VkPhysicalDeviceToolPropertiesEXT;

typedef Decoded_VkImageStencilUsageCreateInfo Decoded_VkImageStencilUsageCreateInfoEXT;

typedef Decoded_VkPhysicalDeviceLineRasterizationFeatures Decoded_VkPhysicalDeviceLineRasterizationFeaturesEXT;

typedef Decoded_VkPhysicalDeviceLineRasterizationProperties Decoded_VkPhysicalDeviceLineRasterizationPropertiesEXT;

typedef Decoded_VkPipelineRasterizationLineStateCreateInfo Decoded_VkPipelineRasterizationLineStateCreateInfoEXT;

typedef Decoded_VkPhysicalDeviceHostQueryResetFeatures Decoded_VkPhysicalDeviceHostQueryResetFeaturesEXT;

typedef Decoded_VkPhysicalDeviceIndexTypeUint8Features Decoded_VkPhysicalDeviceIndexTypeUint8FeaturesEXT;

typedef Decoded_VkPhysicalDeviceHostImageCopyFeatures Decoded_VkPhysicalDeviceHostImageCopyFeaturesEXT;

typedef Decoded_VkPhysicalDeviceHostImageCopyProperties Decoded_VkPhysicalDeviceHostImageCopyPropertiesEXT;

typedef Decoded_VkMemoryToImageCopy Decoded_VkMemoryToImageCopyEXT;

typedef Decoded_VkImageToMemoryCopy Decoded_VkImageToMemoryCopyEXT;

typedef Decoded_VkCopyMemoryToImageInfo Decoded_VkCopyMemoryToImageInfoEXT;

typedef Decoded_VkCopyImageToMemoryInfo Decoded_VkCopyImageToMemoryInfoEXT;

typedef Decoded_VkCopyImageToImageInfo Decoded_VkCopyImageToImageInfoEXT;

typedef Decoded_VkHostImageLayoutTransitionInfo Decoded_VkHostImageLayoutTransitionInfoEXT;

typedef Decoded_VkSubresourceHostMemcpySize Decoded_VkSubresourceHostMemcpySizeEXT;

typedef Decoded_VkHostImageCopyDevicePerformanceQuery Decoded_VkHostImageCopyDevicePerformanceQueryEXT;

typedef Decoded_VkSubresourceLayout2 Decoded_VkSubresourceLayout2EXT;

typedef Decoded_VkImageSubresource2 Decoded_VkImageSubresource2EXT;

typedef Decoded_VkSurfacePresentModeKHR Decoded_VkSurfacePresentModeEXT;

typedef Decoded_VkSurfacePresentScalingCapabilitiesKHR Decoded_VkSurfacePresentScalingCapabilitiesEXT;

typedef Decoded_VkSurfacePresentModeCompatibilityKHR Decoded_VkSurfacePresentModeCompatibilityEXT;

typedef Decoded_VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR Decoded_VkPhysicalDeviceSwapchainMaintenance1FeaturesEXT;

typedef Decoded_VkSwapchainPresentFenceInfoKHR Decoded_VkSwapchainPresentFenceInfoEXT;

typedef Decoded_VkSwapchainPresentModesCreateInfoKHR Decoded_VkSwapchainPresentModesCreateInfoEXT;

typedef Decoded_VkSwapchainPresentModeInfoKHR Decoded_VkSwapchainPresentModeInfoEXT;

typedef Decoded_VkSwapchainPresentScalingCreateInfoKHR Decoded_VkSwapchainPresentScalingCreateInfoEXT;

typedef Decoded_VkReleaseSwapchainImagesInfoKHR Decoded_VkReleaseSwapchainImagesInfoEXT;

typedef Decoded_VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures Decoded_VkPhysicalDeviceShaderDemoteToHelperInvocationFeaturesEXT;

typedef Decoded_VkPhysicalDeviceTexelBufferAlignmentProperties Decoded_VkPhysicalDeviceTexelBufferAlignmentPropertiesEXT;

typedef Decoded_VkPhysicalDeviceRobustness2FeaturesKHR Decoded_VkPhysicalDeviceRobustness2FeaturesEXT;

typedef Decoded_VkPhysicalDeviceRobustness2PropertiesKHR Decoded_VkPhysicalDeviceRobustness2PropertiesEXT;

typedef Decoded_VkPhysicalDevicePrivateDataFeatures Decoded_VkPhysicalDevicePrivateDataFeaturesEXT;

typedef Decoded_VkDevicePrivateDataCreateInfo Decoded_VkDevicePrivateDataCreateInfoEXT;

typedef Decoded_VkPrivateDataSlotCreateInfo Decoded_VkPrivateDataSlotCreateInfoEXT;

typedef Decoded_VkPhysicalDevicePipelineCreationCacheControlFeatures Decoded_VkPhysicalDevicePipelineCreationCacheControlFeaturesEXT;

typedef Decoded_VkPhysicalDeviceImageRobustnessFeatures Decoded_VkPhysicalDeviceImageRobustnessFeaturesEXT;

typedef Decoded_VkDeviceFaultAddressInfoKHR Decoded_VkDeviceFaultAddressInfoEXT;

typedef Decoded_VkDeviceFaultVendorInfoKHR Decoded_VkDeviceFaultVendorInfoEXT;

typedef Decoded_VkDeviceFaultVendorBinaryHeaderVersionOneKHR Decoded_VkDeviceFaultVendorBinaryHeaderVersionOneEXT;

typedef Decoded_VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT Decoded_VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesARM;

typedef Decoded_VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT Decoded_VkPhysicalDeviceMutableDescriptorTypeFeaturesVALVE;

typedef Decoded_VkMutableDescriptorTypeListEXT Decoded_VkMutableDescriptorTypeListVALVE;

typedef Decoded_VkMutableDescriptorTypeCreateInfoEXT Decoded_VkMutableDescriptorTypeCreateInfoVALVE;

typedef Decoded_VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR Decoded_VkPhysicalDevicePresentModeFifoLatestReadyFeaturesEXT;

typedef Decoded_VkPhysicalDeviceGlobalPriorityQueryFeatures Decoded_VkPhysicalDeviceGlobalPriorityQueryFeaturesEXT;

typedef Decoded_VkQueueFamilyGlobalPriorityProperties Decoded_VkQueueFamilyGlobalPriorityPropertiesEXT;

typedef Decoded_VkMicromapTriangleKHR Decoded_VkMicromapTriangleEXT;

typedef Decoded_VkPhysicalDeviceDepthClampZeroOneFeaturesKHR Decoded_VkPhysicalDeviceDepthClampZeroOneFeaturesEXT;

typedef Decoded_VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT Decoded_VkPhysicalDeviceFragmentDensityMapOffsetFeaturesQCOM;

typedef Decoded_VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT Decoded_VkPhysicalDeviceFragmentDensityMapOffsetPropertiesQCOM;

typedef Decoded_VkRenderPassFragmentDensityMapOffsetEndInfoEXT Decoded_VkSubpassFragmentDensityMapOffsetEndInfoQCOM;

typedef Decoded_VkPhysicalDevicePipelineProtectedAccessFeatures Decoded_VkPhysicalDevicePipelineProtectedAccessFeaturesEXT;

typedef Decoded_VkPipelineShaderStageRequiredSubgroupSizeCreateInfo Decoded_VkShaderRequiredSubgroupSizeCreateInfoEXT;

typedef Decoded_VkPhysicalDeviceCooperativeVectorPropertiesEXT Decoded_VkPhysicalDeviceCooperativeVectorPropertiesNV;

typedef Decoded_VkCooperativeVectorPropertiesEXT Decoded_VkCooperativeVectorPropertiesNV;

typedef Decoded_VkConvertCooperativeVectorMatrixInfoEXT Decoded_VkConvertCooperativeVectorMatrixInfoNV;

typedef Decoded_VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR Decoded_VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesEXT;

typedef Decoded_VkRenderingEndInfoKHR Decoded_VkRenderingEndInfoEXT;

struct Decoded_VkBaseOutStructure
{
    using struct_type = VkBaseOutStructure;

    union VkBaseOutStructureSizeUnion
    {
        VkQueueFamilyDataGraphOpticalFlowPropertiesARM a;
        VkQueueFamilyDataGraphProcessingEnginePropertiesARM b;
    };

    using union_size_type = VkBaseOutStructureSizeUnion;

    VkBaseOutStructure* decoded_value{ nullptr };
    PNextNode*          pNext{ nullptr };

    static Decoded_VkBaseOutStructure* AllocateAppropriate(const uint8_t* buffer, size_t buffer_size, size_t len, bool initialize = false)
    {
        Decoded_VkBaseOutStructure* return_type = nullptr;

        uint32_t peek_structure_type = 0;
        ValueDecoder::DecodeUInt32Value(buffer, buffer_size, &peek_structure_type);
        VkStructureType vk_type = static_cast<VkStructureType>(peek_structure_type);

        switch (vk_type)
        {
            default:
                GFXRECON_LOG_WARNING_ONCE("Decoded_VkBaseOutStructure::AllocateAppropriate: unrecognized sType 0x%x", peek_structure_type);
                return_type = DecodeAllocator::Allocate<Decoded_VkBaseOutStructure>(len, initialize);
                break;
            case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_OPTICAL_FLOW_PROPERTIES_ARM:
                return_type = reinterpret_cast<Decoded_VkBaseOutStructure*>(DecodeAllocator::Allocate<Decoded_VkQueueFamilyDataGraphOpticalFlowPropertiesARM>(len, initialize));
                break;
            case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROCESSING_ENGINE_PROPERTIES_ARM:
                return_type = reinterpret_cast<Decoded_VkBaseOutStructure*>(DecodeAllocator::Allocate<Decoded_VkQueueFamilyDataGraphProcessingEnginePropertiesARM>(len, initialize));
                break;
        }
        return return_type;
    }

    static size_t DecodeAppropriate(const uint8_t* buffer, size_t buffer_size, Decoded_VkBaseOutStructure* dest)
    {
        size_t bytes_read = 0;

        uint32_t peek_structure_type = 0;
        ValueDecoder::DecodeUInt32Value(buffer, buffer_size, &peek_structure_type);
        VkStructureType vk_type = static_cast<VkStructureType>(peek_structure_type);

        switch (vk_type)
        {
            default:
                GFXRECON_LOG_WARNING_ONCE("Decoded_VkBaseOutStructure::DecodeAppropriate: unrecognized sType 0x%x", peek_structure_type);
                bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), dest);
                break;
            case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_OPTICAL_FLOW_PROPERTIES_ARM:
            {
                Decoded_VkQueueFamilyDataGraphOpticalFlowPropertiesARM* local_dest = reinterpret_cast<Decoded_VkQueueFamilyDataGraphOpticalFlowPropertiesARM*>(dest);
                bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), local_dest);
                break;
            }
            case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROCESSING_ENGINE_PROPERTIES_ARM:
            {
                Decoded_VkQueueFamilyDataGraphProcessingEnginePropertiesARM* local_dest = reinterpret_cast<Decoded_VkQueueFamilyDataGraphProcessingEnginePropertiesARM*>(dest);
                bytes_read += DecodeStruct((buffer + bytes_read), (buffer_size - bytes_read), local_dest);
                break;
            }
        }
        return bytes_read;
    }

    VkBaseOutStructure* AllocateOutputData(size_t len)
    {
        assert(decoded_value != nullptr);

        switch (decoded_value->sType)
        {
            default:
                return DecodeAllocator::Allocate<VkBaseOutStructure>(len);
            case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_OPTICAL_FLOW_PROPERTIES_ARM:
            {
                auto* allocation = DecodeAllocator::Allocate<VkQueueFamilyDataGraphOpticalFlowPropertiesARM>(len);
                for (size_t i = 0; i < len; ++i)
                {
                    allocation[i] = VkQueueFamilyDataGraphOpticalFlowPropertiesARM{ VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_OPTICAL_FLOW_PROPERTIES_ARM, nullptr };
                }
                return reinterpret_cast<VkBaseOutStructure*>(allocation);
            }
            case VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROCESSING_ENGINE_PROPERTIES_ARM:
            {
                auto* allocation = DecodeAllocator::Allocate<VkQueueFamilyDataGraphProcessingEnginePropertiesARM>(len);
                for (size_t i = 0; i < len; ++i)
                {
                    allocation[i] = VkQueueFamilyDataGraphProcessingEnginePropertiesARM{ VK_STRUCTURE_TYPE_QUEUE_FAMILY_DATA_GRAPH_PROCESSING_ENGINE_PROPERTIES_ARM, nullptr };
                }
                return reinterpret_cast<VkBaseOutStructure*>(allocation);
            }
        }
    }
};


GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_GENERATED_VULKAN_STRUCT_DECODERS_H
