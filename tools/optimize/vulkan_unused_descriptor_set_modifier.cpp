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

#include "vulkan_unused_descriptor_set_modifier.h"

#include "util/logging.h"

#include <algorithm>
#include <iterator>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)

namespace
{

void RemoveNullHandles(std::vector<format::HandleId>& sets)
{
    std::erase(sets, format::kNullHandleId);
}

} // namespace

bool VulkanUnusedDescriptorSetModifier::IsDead(const std::vector<format::HandleId>& written) const
{
    return !written.empty() &&
           std::none_of(written.begin(), written.end(), [&](format::HandleId set) { return live_sets_.contains(set); });
}

void VulkanUnusedDescriptorSetModifier::HandleCall(std::vector<format::HandleId> written,
                                                   std::vector<format::HandleId> read)
{
    RemoveNullHandles(written);
    RemoveNullHandles(read);

    // Decide from the call itself, since block indices differ between the passes when a capture uses an asset file.
    if (IsModificationPass())
    {
        if (IsDead(written))
        {
            CurrentBlockEdit().DropBlock();
        }
    }
    else
    {
        calls_.push_back({ std::move(written), std::move(read) });
    }
}

void VulkanUnusedDescriptorSetModifier::RecordUse(const format::HandleId* sets, size_t count)
{
    if (sets != nullptr)
    {
        std::copy_if(sets, sets + count, std::inserter(live_sets_, live_sets_.end()), [](format::HandleId set) {
            return set != format::kNullHandleId;
        });
    }
}

void VulkanUnusedDescriptorSetModifier::DropIfDroppedSet(bool is_set, uint64_t object)
{
    if (IsModificationPass() && is_set && dropped_sets_.contains(object))
    {
        CurrentBlockEdit().DropBlock();
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkAllocateDescriptorSets(const decode::ApiCallInfo& call_info,
                                                                         decode::args::AllocateDescriptorSets& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!args.pDescriptorSets.IsNull())
    {
        const format::HandleId* sets = args.pDescriptorSets.GetPointer();
        HandleCall({ sets, sets + args.pDescriptorSets.GetLength() }, {});
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkFreeDescriptorSets(const decode::ApiCallInfo&        call_info,
                                                                     decode::args::FreeDescriptorSets& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!args.pDescriptorSets.IsNull())
    {
        const format::HandleId* sets = args.pDescriptorSets.GetPointer();
        HandleCall({ sets, sets + args.pDescriptorSets.GetLength() }, {});
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkUpdateDescriptorSets(const decode::ApiCallInfo&          call_info,
                                                                       decode::args::UpdateDescriptorSets& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    std::vector<format::HandleId> written;
    std::vector<format::HandleId> read;

    if (!args.pDescriptorWrites.IsNull())
    {
        const auto* writes = args.pDescriptorWrites.GetMetaStructPointer();
        for (size_t i = 0; i < args.pDescriptorWrites.GetLength(); ++i)
        {
            written.push_back(writes[i].dstSet);
        }
    }
    if (!args.pDescriptorCopies.IsNull())
    {
        const auto* copies = args.pDescriptorCopies.GetMetaStructPointer();
        for (size_t i = 0; i < args.pDescriptorCopies.GetLength(); ++i)
        {
            written.push_back(copies[i].dstSet);
            read.push_back(copies[i].srcSet);
        }
    }
    HandleCall(std::move(written), std::move(read));
}

void VulkanUnusedDescriptorSetModifier::Process_vkUpdateDescriptorSetWithTemplate(
    const decode::ApiCallInfo& call_info, decode::args::UpdateDescriptorSetWithTemplate& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    HandleCall({ args.descriptorSet }, {});
}

void VulkanUnusedDescriptorSetModifier::Process_vkUpdateDescriptorSetWithTemplateKHR(
    const decode::ApiCallInfo& call_info, decode::args::UpdateDescriptorSetWithTemplateKHR& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    HandleCall({ args.descriptorSet }, {});
}

void VulkanUnusedDescriptorSetModifier::Process_vkCmdBindDescriptorSets(const decode::ApiCallInfo&           call_info,
                                                                        decode::args::CmdBindDescriptorSets& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!IsModificationPass() && !args.pDescriptorSets.IsNull())
    {
        RecordUse(args.pDescriptorSets.GetPointer(), args.pDescriptorSets.GetLength());
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkCmdBindDescriptorSets2(const decode::ApiCallInfo& call_info,
                                                                         decode::args::CmdBindDescriptorSets2& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!IsModificationPass() && !args.pBindDescriptorSetsInfo.IsNull())
    {
        const auto* info = args.pBindDescriptorSetsInfo.GetMetaStructPointer();
        if (!info->pDescriptorSets.IsNull())
        {
            RecordUse(info->pDescriptorSets.GetPointer(), info->pDescriptorSets.GetLength());
        }
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkCmdBindDescriptorSets2KHR(
    const decode::ApiCallInfo& call_info, decode::args::CmdBindDescriptorSets2KHR& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!IsModificationPass() && !args.pBindDescriptorSetsInfo.IsNull())
    {
        const auto* info = args.pBindDescriptorSetsInfo.GetMetaStructPointer();
        if (!info->pDescriptorSets.IsNull())
        {
            RecordUse(info->pDescriptorSets.GetPointer(), info->pDescriptorSets.GetLength());
        }
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkGetDescriptorSetHostMappingVALVE(
    const decode::ApiCallInfo& call_info, decode::args::GetDescriptorSetHostMappingVALVE& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    // The application can write the set through the returned pointer, without an update call.
    if (!IsModificationPass())
    {
        RecordUse(&args.descriptorSet, 1);
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkSetDebugUtilsObjectNameEXT(
    const decode::ApiCallInfo& call_info, decode::args::SetDebugUtilsObjectNameEXT& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!args.pNameInfo.IsNull())
    {
        const auto* info = args.pNameInfo.GetMetaStructPointer();
        DropIfDroppedSet(info->decoded_value->objectType == VK_OBJECT_TYPE_DESCRIPTOR_SET, info->objectHandle);
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkSetDebugUtilsObjectTagEXT(
    const decode::ApiCallInfo& call_info, decode::args::SetDebugUtilsObjectTagEXT& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!args.pTagInfo.IsNull())
    {
        const auto* info = args.pTagInfo.GetMetaStructPointer();
        DropIfDroppedSet(info->decoded_value->objectType == VK_OBJECT_TYPE_DESCRIPTOR_SET, info->objectHandle);
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkDebugMarkerSetObjectNameEXT(
    const decode::ApiCallInfo& call_info, decode::args::DebugMarkerSetObjectNameEXT& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!args.pNameInfo.IsNull())
    {
        const auto* info = args.pNameInfo.GetMetaStructPointer();
        DropIfDroppedSet(info->decoded_value->objectType == VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_SET_EXT,
                         info->object);
    }
}

void VulkanUnusedDescriptorSetModifier::Process_vkDebugMarkerSetObjectTagEXT(
    const decode::ApiCallInfo& call_info, decode::args::DebugMarkerSetObjectTagEXT& args)
{
    GFXRECON_UNREFERENCED_PARAMETER(call_info);

    if (!args.pTagInfo.IsNull())
    {
        const auto* info = args.pTagInfo.GetMetaStructPointer();
        DropIfDroppedSet(info->decoded_value->objectType == VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_SET_EXT,
                         info->object);
    }
}

bool VulkanUnusedDescriptorSetModifier::CanOptimize()
{
    // A call that names a live set keeps every set it names, and the sets it reads from. Repeat until
    // no call adds a set.
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (const auto& call : calls_)
        {
            if (IsDead(call.written))
            {
                continue;
            }

            for (const auto* sets : { &call.written, &call.read })
            {
                for (format::HandleId set : *sets)
                {
                    changed = live_sets_.insert(set).second || changed;
                }
            }
        }
    }

    // A call that names no live set is dropped, and so are the sets it names.
    size_t dropped_calls = 0;
    for (const auto& call : calls_)
    {
        if (IsDead(call.written))
        {
            ++dropped_calls;
            dropped_sets_.insert(call.written.begin(), call.written.end());
        }
    }

    GFXRECON_LOG_INFO("Unused descriptor sets: dropping %zu of %zu call(s), %zu set(s) live.",
                      dropped_calls,
                      calls_.size(),
                      live_sets_.size());

    return dropped_calls > 0;
}

GFXRECON_END_NAMESPACE(gfxrecon)
