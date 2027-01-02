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

#include <catch2/catch.hpp>

#include "format/handle_id_source.h"
#include "util/callbacks.h"

using gfxrecon::format::HandleId;
using gfxrecon::format::HandleIdSource;
using gfxrecon::format::kNullHandleId;

TEST_CASE("Recapture keeps the ids of the app and nothing else", "[handle_id]")
{
    HandleIdSource handle_ids;
    const HandleId ids[] = { 5, handle_ids.Next(), kNullHandleId, 7 };
    HandleIdSource::PushRecaptureIds(ids);

    // The push drops the synthetic id and the null id, so 7 comes out right after 5.
    CHECK(HandleIdSource::NextCaptureId() == 5);
    CHECK(HandleIdSource::NextCaptureId() == 7);

    HandleIdSource::ClearRecaptureIds();
}

TEST_CASE("A recapture id that a create left unused does not reach the next create", "[handle_id]")
{
    // The capture count of this test stays far below a million, so only the push can hand out this id.
    const HandleId unused = 1000000;
    HandleIdSource::PushRecaptureIds(std::span<const HandleId>(&unused, 1));
    HandleIdSource::ClearRecaptureIds();

    CHECK(HandleIdSource::NextCaptureId() != unused);
}

TEST_CASE("A call that replay injects leaves the ids of the app to the calls of the app", "[handle_id]")
{
    const HandleId app_id = 5;
    HandleIdSource::PushRecaptureIds(std::span<const HandleId>(&app_id, 1));
    {
        gfxrecon::util::MarkInjectedCommandsHelper injected;
        CHECK(HandleIdSource::NextCaptureId() != app_id);
    }
    CHECK(HandleIdSource::NextCaptureId() == app_id);
}

TEST_CASE("A second recapture gives fresh ids to the objects that the first one added", "[handle_id]")
{
    HandleIdSource::SetupRecapture();

    // Replay added this object in the first recapture, and the second recapture reads it from the file.
    const HandleId added = HandleIdSource::NextCaptureId();
    HandleIdSource::PushRecaptureIds(std::span<const HandleId>(&added, 1));

    CHECK(HandleIdSource::NextCaptureId() != added);

    HandleIdSource::ClearRecaptureIds();
}
