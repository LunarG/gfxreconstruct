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

#include "format/handle_id_source.h"

#include "util/callbacks.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(format)

std::atomic<HandleId>              HandleIdSource::capture_count_{ kNullHandleId };
HandleId                           HandleIdSource::capture_offset_ = 0;
thread_local std::vector<HandleId> HandleIdSource::recapture_ids_;

HandleId HandleIdSource::NextCaptureId()
{
    // An injected call has no block in the original file, so it takes a fresh id and leaves the pushed ids to the calls
    // of the file.
    if (util::InjectedCommandsActive() || recapture_ids_.empty())
    {
        return ++capture_count_ + capture_offset_;
    }

    const HandleId id = recapture_ids_.back();
    recapture_ids_.pop_back();
    return id;
}

void HandleIdSource::SetupRecapture()
{
    capture_offset_ = kRecaptureOffset;
}

void HandleIdSource::PushRecaptureIds(std::span<const HandleId> ids)
{
    // NextCaptureId takes the last id first, so the ids go in reversed and come out in the order of the call.
    for (auto id = ids.rbegin(); id != ids.rend(); ++id)
    {
        if ((*id != kNullHandleId) && (*id < kRecaptureOffset))
        {
            recapture_ids_.push_back(*id);
        }
    }
}

void HandleIdSource::ClearRecaptureIds()
{
    recapture_ids_.clear();
}

GFXRECON_END_NAMESPACE(format)
GFXRECON_END_NAMESPACE(gfxrecon)
