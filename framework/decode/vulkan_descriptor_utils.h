/*
** Copyright (c) 2026 Valve Corporation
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

#include "decode/common_object_info_table.h"
#include "decode/custom_vulkan_struct_decoders.h"
#include "decode/descriptor_update_template_decoder.h"
#include "decode/struct_pointer_decoder.h"
#include "util/defines.h"
#include "vulkan_object_info.h"

#include <cstdint>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

void HandleDescriptorUpdate(CommonObjectInfoTable&                                    object_info_table,
                            uint32_t                                                  descriptor_write_count,
                            const StructPointerDecoder<Decoded_VkWriteDescriptorSet>* p_descriptor_writes,
                            VulkanDescriptorSetInfo::VulkanDescriptorBindingsInfo*    descriptor_bindings = nullptr,
                            VkShaderStageFlags stage_flags = VK_SHADER_STAGE_FLAG_BITS_MAX_ENUM);

// Same as HandleDescriptorUpdate but for updates done with a VkDescriptorUpdateTemplate
void HandleDescriptorUpdateWithTemplate(const CommonObjectInfoTable&                           object_info_table,
                                        const VulkanDescriptorUpdateTemplateInfo*              template_info,
                                        const DescriptorUpdateTemplateDecoder*                 decoder,
                                        VulkanDescriptorSetInfo::VulkanDescriptorBindingsInfo* descriptor_bindings,
                                        VkShaderStageFlags stage_flags = VK_SHADER_STAGE_FLAG_BITS_MAX_ENUM);

VkShaderStageFlags PipelineBindPointToShaderStageFlags(VkPipelineBindPoint bind_point);

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)