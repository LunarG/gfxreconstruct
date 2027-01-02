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

#ifndef GFXRECON_FORMAT_HANDLE_ID_SOURCE_H
#define GFXRECON_FORMAT_HANDLE_ID_SOURCE_H

#include "format/format.h"
#include "util/defines.h"

#include <atomic>
#include <span>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(format)

// HandleIdSource holds every range of handle ids, so one file shows them all and a static_assert keeps them in
// order. A synthetic id is an id for an object that the capture file doesn't hold.
//
//     from                    made by                               written to a file
//     1                       NextCaptureId                         yes
//     kRecaptureOffset + 1    NextCaptureId after SetupRecapture    yes
//     kSyntheticOffset + 1    Next                                  no
//
// NextCaptureId is static, so one count serves the whole process and a function pointer with no argument, such as
// encode::PFN_GetHandleId, can wrap it. Next is a member, so the ids of one replay don't depend on what else ran in
// the process. Give each replay one source and pass it by reference to the code that needs synthetic ids.
class HandleIdSource
{
  public:
    // Synthetic ids start at kSyntheticOffset + 1. The offset sits above kRecaptureOffset, so PushRecaptureIds drops
    // every synthetic id and none reaches a recaptured file. The gap between the two offsets leaves room for the ids
    // of recapture. Compare an id against kSyntheticOffset to tell a synthetic id from an id of the file.
    static constexpr HandleId kSyntheticOffset = 15000000000000000000ULL;

    HandleIdSource() = default;

    // Two copies of one source hand out the same ids, so copies are deleted. Pass a source by reference.
    HandleIdSource(const HandleIdSource&)            = delete;
    HandleIdSource& operator=(const HandleIdSource&) = delete;

    // An object that the capture file doesn't hold needs an id that differs from every id of the file and from the id
    // of every other such object. Every source counts from kSyntheticOffset + 1, so take all ids of one replay from
    // one source. The count isn't atomic, so call Next from one thread at a time.
    HandleId Next() { return kSyntheticOffset + ++synthetic_count_; }

    // Capture

    // One count serves every thread and every handle type, so an id never names two objects of one file. Take the id
    // of each new object of a capture from here.
    static HandleId NextCaptureId();

    // Recapture

    // A recaptured file keeps the ids of the original file, which start at 1. SetupRecapture moves the capture count
    // above them, so every object that the original file doesn't hold gets an id of its own. Call SetupRecapture
    // before the first call to NextCaptureId, because until then NextCaptureId counts from 1 and can repeat an id of
    // the original file.
    static void SetupRecapture();

    // A recaptured file gives each object the id that the original file gave it. Push the ids of one create call right
    // before the call, on its thread and in the order that the call creates the objects, so NextCaptureId hands them
    // out in that order. PushRecaptureIds drops null ids and ids from kRecaptureOffset up, so their objects get fresh
    // ids. Mark each call that the original file doesn't hold with util::MarkInjectedCommandsHelper, so the call
    // takes a fresh id and leaves the pushed ids to the calls of the original file.
    static void PushRecaptureIds(std::span<const HandleId> ids);

    // A create call can leave pushed ids unused, for example when it fails. Call ClearRecaptureIds right after each
    // call that pushed ids, so no later object takes them.
    static void ClearRecaptureIds();

  private:
    // After SetupRecapture, NextCaptureId counts from kRecaptureOffset + 1, far above the ids of a capture, which
    // count from 1. PushRecaptureIds drops the ids from here up, because NextCaptureId hands them out again.
    static constexpr HandleId kRecaptureOffset = 10000000000000000000ULL;

    static_assert(kSyntheticOffset > kRecaptureOffset, "Recapture would write synthetic ids into the file");

    static std::atomic<HandleId> capture_count_;
    static HandleId              capture_offset_;

    // PushRecaptureIds and NextCaptureId run on the thread of the create call. Each thread keeps its own ids, so two
    // threads never take each other's ids.
    static thread_local std::vector<HandleId> recapture_ids_;

    HandleId synthetic_count_ = 0;
};

GFXRECON_END_NAMESPACE(format)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_FORMAT_HANDLE_ID_SOURCE_H
