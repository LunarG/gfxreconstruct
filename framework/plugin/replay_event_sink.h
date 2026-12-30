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

#ifndef GFXRECON_PLUGIN_REPLAY_EVENT_SINK_H
#define GFXRECON_PLUGIN_REPLAY_EVENT_SINK_H

#include <util/defines.h>
#include <util/platform.h>
#include <format/format.h>
#include <gfxr/replay_event_plugin.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(plugin)

struct EventTraits
{
    GfxrReplayEventType type;
    size_t              size;
    uint32_t            since_version;
};

constexpr EventTraits kEventTraits[] = {
    { GFXR_REPLAY_EVENT_QUEUE_SUBMIT_BEGIN, sizeof(GfxrReplayQueueSubmitBeginEvent), 1 },
    { GFXR_REPLAY_EVENT_QUEUE_SUBMIT_END, sizeof(GfxrReplayQueueSubmitEndEvent), 1 },
    { GFXR_REPLAY_EVENT_FRAME_BEGIN, sizeof(GfxrReplayFrameBeginEvent), 1 },
    { GFXR_REPLAY_EVENT_FRAME_END, sizeof(GfxrReplayFrameEndEvent), 1 },
    { GFXR_REPLAY_EVENT_STATE_SETUP_BEGIN, sizeof(GfxrReplayStateSetupBeginEvent), 2 },
    { GFXR_REPLAY_EVENT_STATE_SETUP_END, sizeof(GfxrReplayStateSetupEndEvent), 2 },
    { GFXR_REPLAY_EVENT_WAIT_BEGIN, sizeof(GfxrReplayWaitBeginEvent), 3 },
    { GFXR_REPLAY_EVENT_WAIT_END, sizeof(GfxrReplayWaitEndEvent), 3 },
};

uint32_t GetEventAbiVersion(GfxrReplayEventType type);

class ReplayEventSink
{
  public:
    virtual ~ReplayEventSink() = default;

    void StateSetupBegin();
    void StateSetupEnd();

    uint64_t QueueSubmitBegin(format::HandleId queue_id);
    void     QueueSubmitEnd(uint64_t                              submit_index,
                            format::HandleId                      queue_id,
                            int32_t                               result,
                            GfxrReplayQueueSubmitCompletionSource completion_source);

    void FrameBegin(uint64_t frame_index);
    void FrameEnd();

    // Ends the active frame before the application ends it.
    void EndFrameEarly();

    void WaitBegin(uint32_t requested_duration_ms);
    void WaitEnd();

    bool IsFrameActive() const { return frame_active_; }

  protected:
    virtual void EmitStateSetupBegin(const GfxrReplayStateSetupBeginEvent& event)   = 0;
    virtual void EmitStateSetupEnd(const GfxrReplayStateSetupEndEvent& event)       = 0;
    virtual void EmitQueueSubmitBegin(const GfxrReplayQueueSubmitBeginEvent& event) = 0;
    virtual void EmitQueueSubmitEnd(const GfxrReplayQueueSubmitEndEvent& event)     = 0;
    virtual void EmitFrameBegin(const GfxrReplayFrameBeginEvent& event)             = 0;
    virtual void EmitFrameEnd(const GfxrReplayFrameEndEvent& event)                 = 0;
    virtual void EmitWaitBegin(const GfxrReplayWaitBeginEvent& event)               = 0;
    virtual void EmitWaitEnd(const GfxrReplayWaitEndEvent& event)                   = 0;

  private:
    GfxrReplayEventHeader CreateEventHeader(GfxrReplayEventType type);

    bool     frame_active_        = false;
    bool     frame_ended_early_   = false;
    uint64_t current_frame_index_ = 0;

    uint64_t current_submit_index_ = 0;
    uint64_t first_submit_index_   = GFXR_REPLAY_INVALID_SUBMIT_INDEX;
    uint64_t last_submit_index_    = GFXR_REPLAY_INVALID_SUBMIT_INDEX;
};

class NullReplayEventSink final : public ReplayEventSink
{
  protected:
    void EmitStateSetupBegin(const GfxrReplayStateSetupBeginEvent& event) override {}
    void EmitStateSetupEnd(const GfxrReplayStateSetupEndEvent& event) override {}
    void EmitQueueSubmitBegin(const GfxrReplayQueueSubmitBeginEvent&) override {}
    void EmitQueueSubmitEnd(const GfxrReplayQueueSubmitEndEvent&) override {}
    void EmitFrameBegin(const GfxrReplayFrameBeginEvent&) override {}
    void EmitFrameEnd(const GfxrReplayFrameEndEvent&) override {}
    void EmitWaitBegin(const GfxrReplayWaitBeginEvent&) override {}
    void EmitWaitEnd(const GfxrReplayWaitEndEvent&) override {}
};

class PluginReplayEventSink final : public ReplayEventSink
{
  public:
    using CloseLibraryFunc = void (*)(util::platform::LibraryHandle library);

    PluginReplayEventSink(util::platform::LibraryHandle library,
                          GfxrReplayPluginV1*           plugin,
                          uint32_t                      abi_version,
                          CloseLibraryFunc              close_library = util::platform::CloseLibrary);
    ~PluginReplayEventSink();

  protected:
    void EmitStateSetupBegin(const GfxrReplayStateSetupBeginEvent& event) override;
    void EmitStateSetupEnd(const GfxrReplayStateSetupEndEvent& event) override;
    void EmitQueueSubmitBegin(const GfxrReplayQueueSubmitBeginEvent& event) override;
    void EmitQueueSubmitEnd(const GfxrReplayQueueSubmitEndEvent& event) override;
    void EmitFrameBegin(const GfxrReplayFrameBeginEvent& event) override;
    void EmitFrameEnd(const GfxrReplayFrameEndEvent& event) override;
    void EmitWaitBegin(const GfxrReplayWaitBeginEvent& event) override;
    void EmitWaitEnd(const GfxrReplayWaitEndEvent& event) override;

  private:
    void Forward(const GfxrReplayEventHeader& event);

    bool                          disabled_               = false;
    uint32_t                      negotiated_abi_version_ = 0; // Negotiated version from IsValidPlugin()
    util::platform::LibraryHandle library_                = nullptr;
    GfxrReplayPluginV1*           plugin_                 = nullptr;
    CloseLibraryFunc              close_library_          = nullptr;
};

GFXRECON_END_NAMESPACE(plugin)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_PLUGIN_REPLAY_EVENT_SINK_H
