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

#ifndef GFXRECON_VULKAN_UNUSED_DESCRIPTOR_SET_MODIFIER_H
#define GFXRECON_VULKAN_UNUSED_DESCRIPTOR_SET_MODIFIER_H

#include "vulkan_modifier_base.h"

#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)

/**
 * @brief   Drops the allocation, updates, freeing and debug names of descriptor sets that nothing uses.
 *
 * A trimmed capture allocates and fills every descriptor set of the application, while the frames bind
 * a fraction of them. A set is live when a recorded vkCmdBindDescriptorSets* call or
 * vkGetDescriptorSetHostMappingVALVE names it. A call that names a live set is kept whole, so every set
 * it names becomes live, and so does every set it copies from.
 */
class VulkanUnusedDescriptorSetModifier : public VulkanModifierBase
{
  public:
    bool CanOptimize() override;

    void Process_vkAllocateDescriptorSets(const decode::ApiCallInfo&            call_info,
                                          decode::args::AllocateDescriptorSets& args) override;
    void Process_vkFreeDescriptorSets(const decode::ApiCallInfo&        call_info,
                                      decode::args::FreeDescriptorSets& args) override;
    void Process_vkUpdateDescriptorSets(const decode::ApiCallInfo&          call_info,
                                        decode::args::UpdateDescriptorSets& args) override;
    void Process_vkUpdateDescriptorSetWithTemplate(const decode::ApiCallInfo&                     call_info,
                                                   decode::args::UpdateDescriptorSetWithTemplate& args) override;
    void Process_vkUpdateDescriptorSetWithTemplateKHR(const decode::ApiCallInfo&                        call_info,
                                                      decode::args::UpdateDescriptorSetWithTemplateKHR& args) override;
    void Process_vkCmdBindDescriptorSets(const decode::ApiCallInfo&           call_info,
                                         decode::args::CmdBindDescriptorSets& args) override;
    void Process_vkCmdBindDescriptorSets2(const decode::ApiCallInfo&            call_info,
                                          decode::args::CmdBindDescriptorSets2& args) override;
    void Process_vkCmdBindDescriptorSets2KHR(const decode::ApiCallInfo&               call_info,
                                             decode::args::CmdBindDescriptorSets2KHR& args) override;
    void Process_vkGetDescriptorSetHostMappingVALVE(const decode::ApiCallInfo&                      call_info,
                                                    decode::args::GetDescriptorSetHostMappingVALVE& args) override;
    void Process_vkSetDebugUtilsObjectNameEXT(const decode::ApiCallInfo&                call_info,
                                              decode::args::SetDebugUtilsObjectNameEXT& args) override;
    void Process_vkSetDebugUtilsObjectTagEXT(const decode::ApiCallInfo&               call_info,
                                             decode::args::SetDebugUtilsObjectTagEXT& args) override;
    void Process_vkDebugMarkerSetObjectNameEXT(const decode::ApiCallInfo&                 call_info,
                                               decode::args::DebugMarkerSetObjectNameEXT& args) override;
    void Process_vkDebugMarkerSetObjectTagEXT(const decode::ApiCallInfo&                call_info,
                                              decode::args::DebugMarkerSetObjectTagEXT& args) override;

  private:
    // The sets one call writes (allocates, updates, frees) and the sets it copies from.
    struct SetCall
    {
        std::vector<format::HandleId> written;
        std::vector<format::HandleId> read;
    };

    void RecordCall(uint64_t block_index, std::vector<format::HandleId> written, std::vector<format::HandleId> read);
    void RecordUse(const format::HandleId* sets, size_t count);
    void DropIfDead(uint64_t block_index);
    void DropIfDroppedSet(bool is_set, uint64_t object);

    std::unordered_map<uint64_t, SetCall> calls_;
    std::unordered_set<format::HandleId>  live_sets_;

    // Decided by CanOptimize() at the end of the scan pass.
    std::unordered_set<uint64_t>         dropped_blocks_;
    std::unordered_set<format::HandleId> dropped_sets_;
};

GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_VULKAN_UNUSED_DESCRIPTOR_SET_MODIFIER_H
