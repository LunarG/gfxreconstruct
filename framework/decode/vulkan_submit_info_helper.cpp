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

#include "decode/vulkan_submit_info_helper.h"
#include "graphics/vulkan_struct_get_pnext.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// Returns one value per semaphore. Values past the app's count are zero and extra values are dropped. The value count
// can differ from the semaphore count when all semaphores are binary.
static std::vector<uint64_t> CopySemaphoreValues(const uint64_t* values, uint32_t value_count, uint32_t semaphore_count)
{
    std::vector<uint64_t> result(semaphore_count, 0);
    if (values != nullptr)
    {
        for (uint32_t i = 0; i < value_count && i < semaphore_count; ++i)
        {
            result[i] = values[i];
        }
    }
    return result;
}

template <typename Parent_T>
static bool ReplaceTimelineSemaphoreSubmitInfo(Parent_T& parent, VkTimelineSemaphoreSubmitInfo& owned_info)
{
    const auto* existing_info = graphics::vulkan_struct_get_pnext<VkTimelineSemaphoreSubmitInfo>(&parent);
    if (existing_info == nullptr)
    {
        return false;
    }

    owned_info = *existing_info;
    graphics::vulkan_struct_add_pnext(&parent, &owned_info);
    return true;
}

VulkanSubmitInfoHelper::VulkanSubmitInfoHelper(VkSubmitInfo& submit_info) : submit_info_(submit_info)
{
    CopyTimelineSemaphoreSubmitInfo();
    CopyWaitSemaphores();
    CopyWaitDstStageMasks();
    CopyWaitValues();
    CopySignalSemaphores();
    CopySignalValues();
}

void VulkanSubmitInfoHelper::CopyWaitSemaphores()
{
    if (submit_info_.pWaitSemaphores != nullptr && submit_info_.waitSemaphoreCount > 0)
    {
        wait_semaphores_ =
            std::vector(submit_info_.pWaitSemaphores, submit_info_.pWaitSemaphores + submit_info_.waitSemaphoreCount);
    }

    // Override wait semaphores pointer.
    submit_info_.pWaitSemaphores = wait_semaphores_.data();
}

void VulkanSubmitInfoHelper::AddWaitSemaphore(VkSemaphore semaphore)
{
    wait_semaphores_.push_back(semaphore);
    submit_info_.pWaitSemaphores    = wait_semaphores_.data();
    submit_info_.waitSemaphoreCount = static_cast<uint32_t>(wait_semaphores_.size());

    wait_dst_stage_masks_.push_back(VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT);
    submit_info_.pWaitDstStageMask = wait_dst_stage_masks_.data();

    wait_semaphore_values_.push_back(0);

    timeline_semaphore_info_.pWaitSemaphoreValues    = wait_semaphore_values_.data();
    timeline_semaphore_info_.waitSemaphoreValueCount = static_cast<uint32_t>(wait_semaphore_values_.size());

    GFXRECON_ASSERT(wait_semaphores_.size() == wait_semaphore_values_.size());
}

void VulkanSubmitInfoHelper::AddWaitSemaphore(const graphics::VulkanSemaphore& semaphore)
{
    AddWaitSemaphore(semaphore.semaphore);
    wait_semaphore_values_.back() = semaphore.timeline_value;

    // VulkanSemaphore does not record the semaphore type, so assume it may be a timeline semaphore.
    graphics::vulkan_struct_add_pnext(&submit_info_, &timeline_semaphore_info_);
}

void VulkanSubmitInfoHelper::AddWaitSemaphore(const VulkanInjectedSemaphore& semaphore)
{
    graphics::vulkan_struct_add_pnext(&submit_info_, &timeline_semaphore_info_);

    wait_semaphores_.push_back(semaphore.GetHandle());
    submit_info_.pWaitSemaphores    = wait_semaphores_.data();
    submit_info_.waitSemaphoreCount = static_cast<uint32_t>(wait_semaphores_.size());

    wait_dst_stage_masks_.push_back(VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT);
    submit_info_.pWaitDstStageMask = wait_dst_stage_masks_.data();

    wait_semaphore_values_.push_back(semaphore.GetTargetValue());

    timeline_semaphore_info_.pWaitSemaphoreValues    = wait_semaphore_values_.data();
    timeline_semaphore_info_.waitSemaphoreValueCount = static_cast<uint32_t>(wait_semaphore_values_.size());

    GFXRECON_ASSERT(wait_semaphores_.size() == wait_semaphore_values_.size());
}

void VulkanSubmitInfoHelper::AddSignalSemaphore(const VulkanInjectedSemaphore& semaphore)
{
    graphics::vulkan_struct_add_pnext(&submit_info_, &timeline_semaphore_info_);

    signal_semaphores_.push_back(semaphore.GetHandle());
    submit_info_.pSignalSemaphores    = signal_semaphores_.data();
    submit_info_.signalSemaphoreCount = static_cast<uint32_t>(signal_semaphores_.size());

    signal_semaphore_values_.push_back(semaphore.GetTargetValue());

    timeline_semaphore_info_.pSignalSemaphoreValues    = signal_semaphore_values_.data();
    timeline_semaphore_info_.signalSemaphoreValueCount = static_cast<uint32_t>(signal_semaphore_values_.size());

    GFXRECON_ASSERT(signal_semaphores_.size() == signal_semaphore_values_.size());
}

void VulkanSubmitInfoHelper::CopySignalSemaphores()
{
    if (submit_info_.pSignalSemaphores != nullptr && submit_info_.signalSemaphoreCount > 0)
    {
        signal_semaphores_ = std::vector(submit_info_.pSignalSemaphores,
                                         submit_info_.pSignalSemaphores + submit_info_.signalSemaphoreCount);
    }

    // Override signal semaphore pointer.
    submit_info_.pSignalSemaphores = signal_semaphores_.data();
}

void VulkanSubmitInfoHelper::CopyWaitValues()
{
    VkTimelineSemaphoreSubmitInfo& timeline_info = timeline_semaphore_info_;
    wait_semaphore_values_                       = CopySemaphoreValues(
        timeline_info.pWaitSemaphoreValues, timeline_info.waitSemaphoreValueCount, submit_info_.waitSemaphoreCount);

    // Override any existing values pointer and count.
    timeline_info.waitSemaphoreValueCount = static_cast<uint32_t>(wait_semaphore_values_.size());
    timeline_info.pWaitSemaphoreValues    = wait_semaphore_values_.data();
}

void VulkanSubmitInfoHelper::CopySignalValues()
{
    VkTimelineSemaphoreSubmitInfo& timeline_info = timeline_semaphore_info_;
    signal_semaphore_values_                     = CopySemaphoreValues(timeline_info.pSignalSemaphoreValues,
                                                   timeline_info.signalSemaphoreValueCount,
                                                   submit_info_.signalSemaphoreCount);

    // Override signal semaphore values and count.
    timeline_info.signalSemaphoreValueCount = static_cast<uint32_t>(signal_semaphore_values_.size());
    timeline_info.pSignalSemaphoreValues    = signal_semaphore_values_.data();
}

void VulkanSubmitInfoHelper::CopyWaitDstStageMasks()
{
    // Make sure there is injected storage for wait dst stage masks for this submit info.
    if (submit_info_.pWaitDstStageMask != nullptr && submit_info_.waitSemaphoreCount > 0)
    {
        // Copy existing wait dst stage masks if they exist.
        wait_dst_stage_masks_ = std::vector<VkPipelineStageFlags>(
            submit_info_.pWaitDstStageMask, submit_info_.pWaitDstStageMask + submit_info_.waitSemaphoreCount);
    }
    else
    {
        // Otherwise, initialize wait dst stage masks with a valid default for each wait semaphore.
        wait_dst_stage_masks_ =
            std::vector<VkPipelineStageFlags>(submit_info_.waitSemaphoreCount, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT);
    }

    // Override wait dst stage mask pointer.
    submit_info_.pWaitDstStageMask = wait_dst_stage_masks_.data();
}

void VulkanSubmitInfoHelper::CopyTimelineSemaphoreSubmitInfo()
{
    // Only replace an existing timeline submit info here.
    ReplaceTimelineSemaphoreSubmitInfo(submit_info_, timeline_semaphore_info_);
}

void VulkanSubmitInfoHelper::InjectSemaphore(VulkanInjectedSemaphore& semaphore)
{
    // Wait on the current value, then signal the next value on the same injected timeline semaphore.
    AddWaitSemaphore(semaphore);
    semaphore.IncreaseTargetValue();
    AddSignalSemaphore(semaphore);
}

void VulkanSubmitInfoHelper::RemoveSemaphores(const SemaphoreFilter& filter)
{
    size_t kept_waits = 0;
    for (size_t i = 0; i < wait_semaphores_.size(); ++i)
    {
        if (!filter.waits.contains(wait_semaphores_[i]))
        {
            wait_semaphores_[kept_waits]       = wait_semaphores_[i];
            wait_dst_stage_masks_[kept_waits]  = wait_dst_stage_masks_[i];
            wait_semaphore_values_[kept_waits] = wait_semaphore_values_[i];
            ++kept_waits;
        }
    }
    wait_semaphores_.resize(kept_waits);
    wait_dst_stage_masks_.resize(kept_waits);
    wait_semaphore_values_.resize(kept_waits);

    size_t kept_signals = 0;
    for (size_t i = 0; i < signal_semaphores_.size(); ++i)
    {
        if (!filter.signals.contains(signal_semaphores_[i]))
        {
            signal_semaphores_[kept_signals]       = signal_semaphores_[i];
            signal_semaphore_values_[kept_signals] = signal_semaphore_values_[i];
            ++kept_signals;
        }
    }
    signal_semaphores_.resize(kept_signals);
    signal_semaphore_values_.resize(kept_signals);

    submit_info_.waitSemaphoreCount   = static_cast<uint32_t>(wait_semaphores_.size());
    submit_info_.pWaitSemaphores      = wait_semaphores_.data();
    submit_info_.pWaitDstStageMask    = wait_dst_stage_masks_.data();
    submit_info_.signalSemaphoreCount = static_cast<uint32_t>(signal_semaphores_.size());
    submit_info_.pSignalSemaphores    = signal_semaphores_.data();

    timeline_semaphore_info_.waitSemaphoreValueCount   = static_cast<uint32_t>(wait_semaphore_values_.size());
    timeline_semaphore_info_.pWaitSemaphoreValues      = wait_semaphore_values_.data();
    timeline_semaphore_info_.signalSemaphoreValueCount = static_cast<uint32_t>(signal_semaphore_values_.size());
    timeline_semaphore_info_.pSignalSemaphoreValues    = signal_semaphore_values_.data();
}

VulkanSubmitInfo2Helper::VulkanSubmitInfo2Helper(VkSubmitInfo2& submit_info2) : submit_info2_(submit_info2)
{
    CopyWaitSemaphoreInfos();
    CopySignalSemaphoreInfos();
}

void VulkanSubmitInfo2Helper::CopyWaitSemaphoreInfos()
{
    if (submit_info2_.pWaitSemaphoreInfos != nullptr && submit_info2_.waitSemaphoreInfoCount > 0)
    {
        wait_semaphore_infos_ = std::vector(submit_info2_.pWaitSemaphoreInfos,
                                            submit_info2_.pWaitSemaphoreInfos + submit_info2_.waitSemaphoreInfoCount);
    }

    // Override any existing wait semaphore pointer.
    submit_info2_.pWaitSemaphoreInfos = wait_semaphore_infos_.data();
}

void VulkanSubmitInfo2Helper::CopySignalSemaphoreInfos()
{
    if (submit_info2_.pSignalSemaphoreInfos != nullptr && submit_info2_.signalSemaphoreInfoCount > 0)
    {
        signal_semaphore_infos_ =
            std::vector(submit_info2_.pSignalSemaphoreInfos,
                        submit_info2_.pSignalSemaphoreInfos + submit_info2_.signalSemaphoreInfoCount);
    }

    // Override any existing signal semaphore pointer.
    submit_info2_.pSignalSemaphoreInfos = signal_semaphore_infos_.data();
}

void VulkanSubmitInfo2Helper::AddWaitSemaphore(VkSemaphoreSubmitInfo semaphore_info)
{
    std::vector<VkSemaphoreSubmitInfo>& wait_semaphores = wait_semaphore_infos_;
    wait_semaphores.push_back(semaphore_info);
    submit_info2_.pWaitSemaphoreInfos    = wait_semaphores.data();
    submit_info2_.waitSemaphoreInfoCount = static_cast<uint32_t>(wait_semaphores.size());
}

void VulkanSubmitInfo2Helper::AddWaitSemaphore(const VulkanInjectedSemaphoreInfo& semaphore)
{
    std::vector<VkSemaphoreSubmitInfo>& wait_semaphores = wait_semaphore_infos_;
    wait_semaphores.push_back(semaphore.info);
    submit_info2_.pWaitSemaphoreInfos    = wait_semaphores.data();
    submit_info2_.waitSemaphoreInfoCount = static_cast<uint32_t>(wait_semaphores.size());
}

void VulkanSubmitInfo2Helper::AddSignalSemaphore(const VulkanInjectedSemaphoreInfo& semaphore)
{
    std::vector<VkSemaphoreSubmitInfo>& signal_semaphores = signal_semaphore_infos_;
    signal_semaphores.push_back(semaphore.info);
    submit_info2_.pSignalSemaphoreInfos    = signal_semaphores.data();
    submit_info2_.signalSemaphoreInfoCount = static_cast<uint32_t>(signal_semaphores.size());
}

void VulkanSubmitInfo2Helper::InjectSemaphore(VulkanInjectedSemaphoreInfo& semaphore_info)
{
    // Wait on the current value, then signal the next value on the same injected timeline semaphore.
    AddWaitSemaphore(semaphore_info);
    semaphore_info.info.value++;
    semaphore_info.info.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    semaphore_info.semaphore.IncreaseTargetValue();
    AddSignalSemaphore(semaphore_info);
}

void VulkanSubmitInfo2Helper::RemoveSemaphores(const SemaphoreFilter& filter)
{
    std::erase_if(wait_semaphore_infos_,
                  [&filter](const VkSemaphoreSubmitInfo& info) { return filter.waits.contains(info.semaphore); });
    std::erase_if(signal_semaphore_infos_,
                  [&filter](const VkSemaphoreSubmitInfo& info) { return filter.signals.contains(info.semaphore); });

    submit_info2_.waitSemaphoreInfoCount   = static_cast<uint32_t>(wait_semaphore_infos_.size());
    submit_info2_.pWaitSemaphoreInfos      = wait_semaphore_infos_.data();
    submit_info2_.signalSemaphoreInfoCount = static_cast<uint32_t>(signal_semaphore_infos_.size());
    submit_info2_.pSignalSemaphoreInfos    = signal_semaphore_infos_.data();
}

VulkanBindSparseInfoHelper::VulkanBindSparseInfoHelper(VkBindSparseInfo& bind_info) : bind_info_(bind_info)
{
    CopyTimelineSemaphoreSubmitInfo();
    CopyWaitSemaphores();
    CopyWaitValues();
    CopySignalSemaphores();
    CopySignalValues();
}

void VulkanBindSparseInfoHelper::CopyWaitSemaphores()
{
    if (bind_info_.pWaitSemaphores != nullptr && bind_info_.waitSemaphoreCount > 0)
    {
        wait_semaphores_ =
            std::vector(bind_info_.pWaitSemaphores, bind_info_.pWaitSemaphores + bind_info_.waitSemaphoreCount);
    }

    // Override wait semaphores pointer.
    bind_info_.pWaitSemaphores = wait_semaphores_.data();
}

void VulkanBindSparseInfoHelper::CopySignalSemaphores()
{
    if (bind_info_.pSignalSemaphores != nullptr && bind_info_.signalSemaphoreCount > 0)
    {
        signal_semaphores_ =
            std::vector(bind_info_.pSignalSemaphores, bind_info_.pSignalSemaphores + bind_info_.signalSemaphoreCount);
    }

    // Override signal semaphore pointer.
    bind_info_.pSignalSemaphores = signal_semaphores_.data();
}

void VulkanBindSparseInfoHelper::CopyWaitValues()
{
    VkTimelineSemaphoreSubmitInfo& timeline_info = timeline_semaphore_info_;
    wait_semaphore_values_                       = CopySemaphoreValues(
        timeline_info.pWaitSemaphoreValues, timeline_info.waitSemaphoreValueCount, bind_info_.waitSemaphoreCount);

    // Override any existing values pointer and count.
    timeline_info.waitSemaphoreValueCount = static_cast<uint32_t>(wait_semaphore_values_.size());
    timeline_info.pWaitSemaphoreValues    = wait_semaphore_values_.data();
}

void VulkanBindSparseInfoHelper::CopySignalValues()
{
    VkTimelineSemaphoreSubmitInfo& timeline_info = timeline_semaphore_info_;
    signal_semaphore_values_                     = CopySemaphoreValues(
        timeline_info.pSignalSemaphoreValues, timeline_info.signalSemaphoreValueCount, bind_info_.signalSemaphoreCount);

    // Override signal semaphore values and count.
    timeline_info.signalSemaphoreValueCount = static_cast<uint32_t>(signal_semaphore_values_.size());
    timeline_info.pSignalSemaphoreValues    = signal_semaphore_values_.data();
}

void VulkanBindSparseInfoHelper::CopyTimelineSemaphoreSubmitInfo()
{
    // Unlike VulkanSubmitInfoHelper, nothing adds timeline semaphores to a bind, so the owned timeline submit info is
    // only inserted in place of an existing one.
    ReplaceTimelineSemaphoreSubmitInfo(bind_info_, timeline_semaphore_info_);
}

void VulkanBindSparseInfoHelper::RemoveSemaphores(const SemaphoreFilter& filter)
{
    GFXRECON_ASSERT(wait_semaphore_values_.size() == wait_semaphores_.size());
    GFXRECON_ASSERT(signal_semaphore_values_.size() == signal_semaphores_.size());

    // Compact the arrays in place, moving each kept semaphore's timeline value along with it.
    size_t kept_waits = 0;
    for (size_t i = 0; i < wait_semaphores_.size(); ++i)
    {
        if (!filter.waits.contains(wait_semaphores_[i]))
        {
            wait_semaphores_[kept_waits]       = wait_semaphores_[i];
            wait_semaphore_values_[kept_waits] = wait_semaphore_values_[i];
            ++kept_waits;
        }
    }
    wait_semaphores_.resize(kept_waits);
    wait_semaphore_values_.resize(kept_waits);

    size_t kept_signals = 0;
    for (size_t i = 0; i < signal_semaphores_.size(); ++i)
    {
        if (!filter.signals.contains(signal_semaphores_[i]))
        {
            signal_semaphores_[kept_signals]       = signal_semaphores_[i];
            signal_semaphore_values_[kept_signals] = signal_semaphore_values_[i];
            ++kept_signals;
        }
    }
    signal_semaphores_.resize(kept_signals);
    signal_semaphore_values_.resize(kept_signals);

    bind_info_.waitSemaphoreCount   = static_cast<uint32_t>(wait_semaphores_.size());
    bind_info_.pWaitSemaphores      = wait_semaphores_.data();
    bind_info_.signalSemaphoreCount = static_cast<uint32_t>(signal_semaphores_.size());
    bind_info_.pSignalSemaphores    = signal_semaphores_.data();

    timeline_semaphore_info_.waitSemaphoreValueCount   = static_cast<uint32_t>(wait_semaphore_values_.size());
    timeline_semaphore_info_.pWaitSemaphoreValues      = wait_semaphore_values_.data();
    timeline_semaphore_info_.signalSemaphoreValueCount = static_cast<uint32_t>(signal_semaphore_values_.size());
    timeline_semaphore_info_.pSignalSemaphoreValues    = signal_semaphore_values_.data();
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
