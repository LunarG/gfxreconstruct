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

#include "replay_event_sink.h"

#include <util/date_time.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(plugin)

uint32_t GetEventAbiVersion(GfxrReplayEventType type)
{
    int idx = type - 1;
    return kEventTraits[idx].since_version;
}

static size_t GetSizeOfStruct(GfxrReplayEventType type)
{
    int idx = type - 1;
    return kEventTraits[idx].size;
}

GfxrReplayEventHeader ReplayEventSink::CreateEventHeader(GfxrReplayEventType type)
{
    GfxrReplayEventHeader header = {};
    header.abi_version           = GetEventAbiVersion(type);
    header.struct_size           = GetSizeOfStruct(type);
    header.type                  = type;
    header.timestamp_ns          = static_cast<uint64_t>(util::datetime::GetTimestamp());
    header.frame_index           = current_frame_index_;
    return header;
}

void ReplayEventSink::StateSetupBegin()
{
    GfxrReplayStateSetupBeginEvent event = {};
    event.header                         = CreateEventHeader(GFXR_REPLAY_EVENT_STATE_SETUP_BEGIN);

    EmitStateSetupBegin(event);
}

void ReplayEventSink::StateSetupEnd()
{
    GfxrReplayStateSetupEndEvent event = {};
    event.header                       = CreateEventHeader(GFXR_REPLAY_EVENT_STATE_SETUP_END);

    EmitStateSetupEnd(event);
}

uint64_t ReplayEventSink::QueueSubmitBegin(format::HandleId queue_id)
{
    // Submits outside a frame belong to state setup. Plugins do not see them.
    if (!frame_active_)
    {
        return GFXR_REPLAY_INVALID_SUBMIT_INDEX;
    }

    GfxrReplayQueueSubmitBeginEvent event = {};
    event.header                          = CreateEventHeader(GFXR_REPLAY_EVENT_QUEUE_SUBMIT_BEGIN);

    last_submit_index_ = current_submit_index_;
    if (first_submit_index_ == GFXR_REPLAY_INVALID_SUBMIT_INDEX)
    {
        first_submit_index_ = current_submit_index_;
    }

    event.submit_index = current_submit_index_;
    event.queue_id     = static_cast<uint64_t>(queue_id);

    EmitQueueSubmitBegin(event);

    return event.submit_index;
}

void ReplayEventSink::QueueSubmitEnd(uint64_t                              submit_index,
                                     format::HandleId                      queue_id,
                                     int32_t                               result,
                                     GfxrReplayQueueSubmitCompletionSource completion_source)
{
    if (submit_index == GFXR_REPLAY_INVALID_SUBMIT_INDEX)
    {
        return;
    }

    GFXRECON_ASSERT(frame_active_);

    GfxrReplayQueueSubmitEndEvent event = {};
    event.header                        = CreateEventHeader(GFXR_REPLAY_EVENT_QUEUE_SUBMIT_END);

    event.submit_index      = submit_index;
    event.queue_id          = static_cast<uint64_t>(queue_id);
    event.result            = result;
    event.completion_source = completion_source;

    EmitQueueSubmitEnd(event);

    ++current_submit_index_;
}

void ReplayEventSink::FrameBegin(uint64_t frame_index)
{
    GFXRECON_ASSERT(!frame_active_);
    // The application ends each frame, even one that ended early.
    GFXRECON_ASSERT(!frame_ended_early_);

    current_frame_index_ = frame_index;

    GfxrReplayFrameBeginEvent event = {};
    event.header                    = CreateEventHeader(GFXR_REPLAY_EVENT_FRAME_BEGIN);

    EmitFrameBegin(event);

    frame_active_ = true;
}

void ReplayEventSink::FrameEnd()
{
    if (frame_ended_early_)
    {
        // EndFrameEarly() already emitted the event of this frame.
        GFXRECON_ASSERT(!frame_active_);
        frame_ended_early_ = false;
        return;
    }

    GFXRECON_ASSERT(frame_active_);

    GfxrReplayFrameEndEvent event = {};
    event.header                  = CreateEventHeader(GFXR_REPLAY_EVENT_FRAME_END);
    event.first_submit_index      = first_submit_index_;
    event.last_submit_index       = last_submit_index_;

    EmitFrameEnd(event);

    frame_active_       = false;
    first_submit_index_ = GFXR_REPLAY_INVALID_SUBMIT_INDEX;
    last_submit_index_  = GFXR_REPLAY_INVALID_SUBMIT_INDEX;
}

void ReplayEventSink::EndFrameEarly()
{
    // Replay can reach a frame boundary outside a frame, as when it preloads frames. There is no frame to end then.
    if (!frame_active_)
    {
        return;
    }

    FrameEnd();
    frame_ended_early_ = true;
}

void ReplayEventSink::WaitBegin(uint32_t requested_duration_ms)
{
    GfxrReplayWaitBeginEvent event = {};
    event.header                   = CreateEventHeader(GFXR_REPLAY_EVENT_WAIT_BEGIN);
    event.requested_duration_ms    = requested_duration_ms;

    EmitWaitBegin(event);
}

void ReplayEventSink::WaitEnd()
{
    GfxrReplayWaitEndEvent event = {};
    event.header                 = CreateEventHeader(GFXR_REPLAY_EVENT_WAIT_END);

    EmitWaitEnd(event);
}

PluginReplayEventSink::PluginReplayEventSink(util::platform::LibraryHandle library,
                                             GfxrReplayPluginV1*           plugin,
                                             uint32_t                      abi_version,
                                             CloseLibraryFunc              close_library) :
    library_(library),
    plugin_(plugin), negotiated_abi_version_(abi_version), close_library_(close_library), disabled_(false)
{
    GFXRECON_ASSERT(library != nullptr);
    GFXRECON_ASSERT(plugin != nullptr);
    GFXRECON_ASSERT(plugin->on_event != nullptr);
    GFXRECON_ASSERT(negotiated_abi_version_ != 0);
    GFXRECON_ASSERT(close_library != nullptr);
}

PluginReplayEventSink::~PluginReplayEventSink()
{
    if (plugin_ != nullptr)
    {
        plugin_->destroy(plugin_);
    }
    if (library_ != nullptr)
    {
        close_library_(library_);
    }
}

void PluginReplayEventSink::EmitStateSetupBegin(const GfxrReplayStateSetupBeginEvent& event)
{
    Forward(event.header);
}

void PluginReplayEventSink::EmitStateSetupEnd(const GfxrReplayStateSetupEndEvent& event)
{
    Forward(event.header);
}

void PluginReplayEventSink::EmitQueueSubmitBegin(const GfxrReplayQueueSubmitBeginEvent& event)
{
    Forward(event.header);
}

void PluginReplayEventSink::EmitQueueSubmitEnd(const GfxrReplayQueueSubmitEndEvent& event)
{
    Forward(event.header);
}

void PluginReplayEventSink::EmitFrameBegin(const GfxrReplayFrameBeginEvent& event)
{
    Forward(event.header);
}

void PluginReplayEventSink::EmitFrameEnd(const GfxrReplayFrameEndEvent& event)
{
    Forward(event.header);
}

void PluginReplayEventSink::EmitWaitBegin(const GfxrReplayWaitBeginEvent& event)
{
    Forward(event.header);
}

void PluginReplayEventSink::EmitWaitEnd(const GfxrReplayWaitEndEvent& event)
{
    Forward(event.header);
}

void PluginReplayEventSink::Forward(const GfxrReplayEventHeader& event)
{
    if (disabled_ || event.abi_version > negotiated_abi_version_)
    {
        return;
    }

    GfxrReplayPluginResult result = plugin_->on_event(plugin_, &event);
    if (result != GFXR_REPLAY_PLUGIN_RESULT_OK)
    {
        GFXRECON_LOG_ERROR("Plugin event handler returned error result %u for event type %u", result, event.type);
        GFXRECON_LOG_WARNING("Disabling plugin due to error result");
        disabled_ = true;
    }
}

GFXRECON_END_NAMESPACE(plugin)
GFXRECON_END_NAMESPACE(gfxrecon)
