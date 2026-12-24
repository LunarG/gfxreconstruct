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

/// Tests for the --dump-resources input json parser: the legacy flat schema and the tree schema.

#include <catch2/catch.hpp>

#include "parse_dump_resources_cli.h"

#include "decode/vulkan_replay_options.h"
#include "util/platform.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

using namespace gfxrecon;
using decode::Index;

namespace
{

struct TempJsonFile
{
    std::filesystem::path path;

    explicit TempJsonFile(const std::string& text)
    {
        static int counter = 0;
        path               = std::filesystem::temp_directory_path() /
               ("gfxrecon_vdr_test_" + std::to_string(util::platform::GetCurrentProcessId()) + "_" +
                std::to_string(counter++) + ".json");
        std::ofstream(path) << text;
    }

    ~TempJsonFile()
    {
        std::error_code ec;
        std::filesystem::remove(path, ec);
    }
};

struct ParseResult
{
    bool                        ok{ false };
    decode::VulkanReplayOptions options;
};

ParseResult ParseFile(const std::filesystem::path& path)
{
    ParseResult result;
    result.options.dump_resources_block_indices = path.string();
    result.ok                                   = parse_dump_resources::parse_dump_resources_arg(result.options);
    return result;
}

ParseResult Parse(const std::string& text)
{
    TempJsonFile file(text);
    return ParseFile(file.path);
}

using Pairs = std::vector<decode::BeginCmdBufQueueSubmitPair>;
using Rows  = std::vector<decode::CommandIndices>;
using RPs   = std::vector<decode::RenderPassIndices>;

// One command buffer row with everything the replayer reads for it, independent of row order and of how empty
// render pass rows were spelled.
struct Row
{
    decode::BeginCmdBufQueueSubmitPair      key;
    decode::CommandIndices                  draw;
    decode::CommandIndices                  dispatch;
    decode::CommandIndices                  trace_rays;
    decode::CommandIndices                  transfer;
    decode::RenderPassIndices               render_passes;
    std::map<Index, decode::CommandIndices> execute_commands;

    bool operator==(const Row& other) const = default;
};

template <typename Vector>
typename Vector::value_type RowOrEmpty(const Vector& rows, size_t i)
{
    return i < rows.size() ? rows[i] : typename Vector::value_type{};
}

std::vector<Row> Canonical(const decode::VulkanReplayOptions& options)
{
    std::vector<Row> rows;
    for (size_t i = 0; i < options.BeginCommandBufferQueueSubmit_Indices.size(); ++i)
    {
        Row row;
        row.key           = options.BeginCommandBufferQueueSubmit_Indices[i];
        row.draw          = RowOrEmpty(options.Draw_Indices, i);
        row.dispatch      = RowOrEmpty(options.Dispatch_Indices, i);
        row.trace_rays    = RowOrEmpty(options.TraceRays_Indices, i);
        row.transfer      = RowOrEmpty(options.Transfer_Indices, i);
        row.render_passes = RowOrEmpty(options.RenderPass_Indices, i);
        row.render_passes.erase(std::remove_if(row.render_passes.begin(),
                                               row.render_passes.end(),
                                               [](const decode::CommandIndices& r) { return r.empty(); }),
                                row.render_passes.end());

        for (const auto& [ec, secondaries] : RowOrEmpty(options.ExecuteCommands_Indices, i))
        {
            decode::CommandIndices sorted = secondaries;
            std::sort(sorted.begin(), sorted.end());
            row.execute_commands[ec] = sorted;
        }
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.key < b.key; });
    return rows;
}

void RequireSameRequest(const decode::VulkanReplayOptions& a, const decode::VulkanReplayOptions& b)
{
    REQUIRE(Canonical(a) == Canonical(b));
    REQUIRE(a.DrawSubresources == b.DrawSubresources);
    REQUIRE(a.DispatchSubresources == b.DispatchSubresources);
    REQUIRE(a.TraceRaysSubresources == b.TraceRaysSubresources);
    REQUIRE(a.TransferSubresources == b.TransferSubresources);
    REQUIRE(a.QueueSubmit_Positions == b.QueueSubmit_Positions);
    REQUIRE(a.ExecuteCommands_Positions == b.ExecuteCommands_Positions);

    REQUIRE(a.dump_resources_scale == b.dump_resources_scale);
    REQUIRE(a.dump_resources_output_dir == b.dump_resources_output_dir);
    REQUIRE(a.dump_resources_color_attachment_index == b.dump_resources_color_attachment_index);
    REQUIRE(a.dump_resources_before == b.dump_resources_before);
    REQUIRE(a.dump_resources_dump_depth == b.dump_resources_dump_depth);
    REQUIRE(a.dump_resources_dump_vertex_index_buffer == b.dump_resources_dump_vertex_index_buffer);
    REQUIRE(a.dump_all_descriptors == b.dump_all_descriptors);
    REQUIRE(a.dump_resources_dump_all_image_subresources == b.dump_resources_dump_all_image_subresources);
    REQUIRE(a.dump_resources_dump_raw_images == b.dump_resources_dump_raw_images);
    REQUIRE(a.dump_resources_dump_separate_alpha == b.dump_resources_dump_separate_alpha);
    REQUIRE(a.dump_resources_dump_unused_vertex_bindings == b.dump_resources_dump_unused_vertex_bindings);
    REQUIRE(a.dump_resources_image_format == b.dump_resources_image_format);
    REQUIRE(a.dump_resources_json_per_command == b.dump_resources_json_per_command);
    REQUIRE(a.dump_resources_binary_file_compression_type == b.dump_resources_binary_file_compression_type);
    REQUIRE(a.dump_resources_dump_build_AS_input_buffers == b.dump_resources_dump_build_AS_input_buffers);
}

const decode::ImageSubresourceRanges kAllSubresources{ VK_IMAGE_ASPECT_NONE,      0, VK_REMAINING_MIP_LEVELS,    0,
                                                       VK_REMAINING_ARRAY_LAYERS, 0, decode::REMAINING_Z_INDICES };

// Example 4.2 of the schema proposal without the two Resources entries.
const char* kTreeExample42 = R"({
  "SchemaVersion": "1.0",
  "QueueSubmits": [ {
    "Index": 2002,
    "CommandBuffers": [ {
      "Index": 1000,
      "RenderPasses": [ [ 1009, 1015, 1022, 1024, 1036 ] ],
      "Draw":      [ 1014, 1020, 1021, 1029, 1035 ],
      "Dispatch":  [ 1003 ],
      "TraceRays": [ 1007 ],
      "Transfer":  [ 1004, 1008 ],
      "ExecuteCommands": [
        { "Index": 1023, "CommandBuffers": [ { "Index": 100, "Draw": [ 105 ] } ] },
        { "Index": 1030, "CommandBuffers": [ { "Index": 200, "Draw": [ 205, 206 ] },
                                             { "Index": 300, "Draw": [ 305, 306 ] } ] },
        { "Index": 1037, "CommandBuffers": [ { "Index": 400, "Dispatch": [ 403 ] } ] },
        { "Index": 1038, "CommandBuffers": [ { "Index": 500, "RenderPasses": [ [ 501, 507 ] ],
                                                             "Draw": [ 506 ] } ] }
      ]
    } ]
  } ]
})";

// The same request in the legacy schema, as printed in the proposal.
const char* kLegacyExample42 = R"({
  "BeginCommandBuffer": [ 1000, 100, 200, 300, 400, 500 ],
  "QueueSubmit":        [ 2002, 2002, 2002, 2002, 2002, 2002 ],
  "Draw":      [ [ 1014, 1020, 1021, 1029, 1035 ], [ 105 ], [ 205, 206 ], [ 305, 306 ], [ ], [ 506 ] ],
  "Dispatch":  [ [ 1003 ], [ ], [ ], [ ], [ 403 ], [ ] ],
  "TraceRays": [ [ 1007 ], [ ], [ ], [ ], [ ], [ ] ],
  "Transfer":  [ [ 1004, 1008 ], [ ], [ ], [ ], [ ], [ ] ],
  "RenderPass": [ [ [ 1009, 1015, 1022, 1024, 1036 ] ], [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ], [ [ 501, 507 ] ] ],
  "ExecuteCommands": [ [ [ 1023, 100 ], [ 1030, 200, 300 ], [ 1037, 400 ], [ 1038, 500 ] ], [ ], [ ], [ ], [ ], [ ] ]
})";

} // namespace

// Legacy flat schema

TEST_CASE("legacy: minimal draw request", "[vdr-parse][legacy]")
{
    const auto r = Parse(R"({ "BeginCommandBuffer": [ 301 ], "Draw": [ [ 307, 308 ] ],
                              "RenderPass": [ [ [ 302, 313 ] ] ], "QueueSubmit": [ 315 ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.dumping_resources);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 301, 315 } });
    REQUIRE(r.options.Draw_Indices == Rows{ { 307, 308 } });
    REQUIRE(r.options.RenderPass_Indices == RPs{ { { 302, 313 } } });
    REQUIRE(r.options.Dispatch_Indices.empty());
    REQUIRE(r.options.ExecuteCommands_Indices.empty());
    REQUIRE_FALSE(r.options.dump_resources_request.has_value());

    // The legacy schema has no version key and is reported as 0.0.
    REQUIRE(r.options.input_json_schema_major == 0);
    REQUIRE(r.options.input_json_schema_minor == 0);
}

TEST_CASE("legacy: secondary executed from a primary keeps file order", "[vdr-parse][legacy]")
{
    const auto r = Parse(R"({
        "BeginCommandBuffer": [ 754, 736 ],
        "Draw": [ [ 761 ], [ ] ],
        "RenderPass": [ [ [ ] ], [ [ 3948, 3950 ] ] ],
        "ExecuteCommands": [ [ [ ] ], [ [ 3949, 754 ] ] ],
        "QueueSubmit": [ 3952, 3952 ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 754, 3952 }, { 736, 3952 } });
    REQUIRE(r.options.Draw_Indices == Rows{ { 761 }, {} });
    REQUIRE(r.options.RenderPass_Indices == RPs{ { {} }, { { 3948, 3950 } } });
    REQUIRE(r.options.ExecuteCommands_Indices.size() == 2);
    REQUIRE(r.options.ExecuteCommands_Indices[0].empty());
    REQUIRE(r.options.ExecuteCommands_Indices[1] == decode::ExecuteCommands{ { 3949, { 754 } } });
}

TEST_CASE("legacy: descriptors with a subresource range", "[vdr-parse][legacy]")
{
    const auto r = Parse(R"({
        "BeginCommandBuffer": [ 2525 ], "QueueSubmit": [ 2548 ], "RenderPass": [ [ [ 2526, 2538 ] ] ],
        "Draw": [ [ { "Index": 2533, "Descriptors": [
                        { "Set": 0, "Binding": 1, "ArrayIndex": 0,
                          "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "BaseMipLevel": 1,
                                                "LevelCount": "VK_REMAINING_MIP_LEVELS", "BaseArrayLayer": 1,
                                                "LayerCount": 1 } },
                        { "Set": 0, "Binding": 1, "ArrayIndex": 0 } ] },
                    { "Index": 2537 }, 2538 ] ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.Draw_Indices == Rows{ { 2533, 2537, 2538 } });
    REQUIRE(r.options.DrawSubresources.size() == 1);
    const auto& descriptors = r.options.DrawSubresources.at(decode::CommandLocation(2525, 2548, 2533));
    REQUIRE(descriptors.size() == 1); // the duplicate descriptor is dropped
    REQUIRE(descriptors[0].first == decode::DescriptorLocation(0, 1, 0));
    REQUIRE(descriptors[0].second ==
            decode::ImageSubresourceRanges{
                VK_IMAGE_ASPECT_COLOR_BIT, 1, VK_REMAINING_MIP_LEVELS, 1, 1, 0, decode::REMAINING_Z_INDICES });
}

TEST_CASE("legacy: one dimensional Dispatch list is accepted", "[vdr-parse][legacy]")
{
    const auto r = Parse(R"({ "BeginCommandBuffer": [ 229 ], "QueueSubmit": [ 234 ], "Dispatch": [ 232 ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.Dispatch_Indices == Rows{ { 232 } });
}

TEST_CASE("legacy: state setup block with placeholder TraceRays row", "[vdr-parse][legacy]")
{
    const auto r = Parse(R"({ "BeginCommandBuffer": [ 0 ], "TraceRays": [ [ ] ], "Transfer": [ [ 261, 262 ] ],
                              "QueueSubmit": [ 0 ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 0, 0 } });
    REQUIRE(r.options.TraceRays_Indices == Rows{ {} });
    REQUIRE(r.options.Transfer_Indices == Rows{ { 261, 262 } });
}

TEST_CASE("legacy: DumpResourcesOptions are case insensitive and lenient", "[vdr-parse][legacy]")
{
    const auto r = Parse(R"({
        "DumpResourcesOptions": { "scale": 0.5, "IMAGEFORMAT": "png", "DumpDepth": true,
                                  "BinaryFileCompressionType": "ZSTD", "ColorAttachmentIndex": 2,
                                  "OutputDir": "out", "NotAnOption": 1, "DumpBuildAccelerationStructuresInputBuffers": true },
        "BeginCommandBuffer": [ 301 ], "Draw": [ [ 307 ] ], "RenderPass": [ [ [ 302, 313 ] ] ],
        "QueueSubmit": [ 315 ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.dump_resources_scale == 0.5f);
    REQUIRE(r.options.dump_resources_image_format == util::ScreenshotFormat::kPng);
    REQUIRE(r.options.dump_resources_dump_depth);
    REQUIRE(r.options.dump_resources_binary_file_compression_type == format::CompressionType::kZstd);
    REQUIRE(r.options.dump_resources_color_attachment_index == 2);
    REQUIRE(r.options.dump_resources_output_dir == "out");
    REQUIRE(r.options.dump_resources_dump_build_AS_input_buffers);
}

TEST_CASE("legacy: transfer descriptors land in TransferSubresources", "[vdr-parse][legacy]")
{
    const auto r = Parse(R"({ "BeginCommandBuffer": [ 125 ], "QueueSubmit": [ 130 ],
                              "Transfer": [ [ { "Index": 126, "Descriptors": [ { "Set": 0, "Binding": 0, "ArrayIndex": 0 } ] } ] ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.Transfer_Indices == Rows{ { 126 } });
    REQUIRE(r.options.TransferSubresources.count(decode::CommandLocation(125, 130, 126)) == 1);
    REQUIRE(r.options.TraceRaysSubresources.empty());
}

TEST_CASE("legacy: malformed requests are rejected", "[vdr-parse][legacy]")
{
    const char* malformed[] = {
        // duplicate (bcb, qs) pair
        R"({ "BeginCommandBuffer": [ 301, 301 ], "Draw": [ [ 307 ], [ 308 ] ], "QueueSubmit": [ 315, 315 ] })",
        // length mismatch
        R"({ "BeginCommandBuffer": [ 301, 302 ], "Draw": [ [ 307 ], [ ] ], "QueueSubmit": [ 315 ] })",
        // Draw present but every row empty
        R"({ "BeginCommandBuffer": [ 301 ], "Draw": [ [ ] ], "QueueSubmit": [ 315 ] })",
        // render pass range with a single entry
        R"({ "BeginCommandBuffer": [ 301 ], "Draw": [ [ 307 ] ], "RenderPass": [ [ [ 302 ] ] ], "QueueSubmit": [ 315 ] })",
        // syntax error
        R"({ "BeginCommandBuffer": [ 301 ], "Draw": [ [ 307 ] ], )",
        // type mismatch inside the options
        R"({ "DumpResourcesOptions": { "Scale": "big" }, "BeginCommandBuffer": [ 301 ], "Draw": [ [ 307 ] ],
             "RenderPass": [ [ [ 302, 313 ] ] ], "QueueSubmit": [ 315 ] })",
        // type mismatch inside an index list
        R"({ "BeginCommandBuffer": [ "301" ], "Draw": [ [ 307 ] ], "RenderPass": [ [ [ 302, 313 ] ] ], "QueueSubmit": [ 315 ] })",
    };

    for (const char* text : malformed)
    {
        INFO(text);
        const auto r = Parse(text);
        REQUIRE_FALSE(r.ok);
        REQUIRE_FALSE(r.options.dumping_resources);
    }
}

TEST_CASE("legacy: Transfer indices must be sorted and listed once", "[vdr-parse][legacy]")
{
    const auto sorted = Parse(R"({ "BeginCommandBuffer": [ 125, 140 ], "QueueSubmit": [ 130, 150 ],
                                   "Transfer": [ [ 126, 127 ], [ ] ] })");
    REQUIRE(sorted.ok);
    REQUIRE(sorted.options.Transfer_Indices == Rows{ { 126, 127 }, {} });

    // The meta commands of the state setup section are held to the same rule
    const auto state_setup =
        Parse(R"({ "BeginCommandBuffer": [ 0 ], "QueueSubmit": [ 0 ], "Transfer": [ [ 86, 87, 97 ] ] })");
    REQUIRE(state_setup.ok);

    const char* malformed[] = {
        // not sorted
        R"({ "BeginCommandBuffer": [ 125 ], "QueueSubmit": [ 130 ], "Transfer": [ [ 127, 126 ] ] })",
        // not sorted, in a row other than the first
        R"({ "BeginCommandBuffer": [ 125, 140 ], "QueueSubmit": [ 130, 150 ], "Transfer": [ [ 126 ], [ 143, 141 ] ] })",
        // the same command twice
        R"({ "BeginCommandBuffer": [ 125 ], "QueueSubmit": [ 130 ], "Transfer": [ [ 126, 126 ] ] })",
        R"({ "BeginCommandBuffer": [ 125 ], "QueueSubmit": [ 130 ], "Transfer": [ [ 126, 127, 127, 128 ] ] })",
        R"({ "BeginCommandBuffer": [ 0 ], "QueueSubmit": [ 0 ], "Transfer": [ [ 86, 86 ] ] })",
    };

    for (const char* text : malformed)
    {
        INFO(text);
        const auto r = Parse(text);
        REQUIRE_FALSE(r.ok);
        REQUIRE_FALSE(r.options.dumping_resources);
    }
}

TEST_CASE("legacy: arguments that are not a json file are ignored", "[vdr-parse][legacy]")
{
    decode::VulkanReplayOptions options;
    options.dump_resources_block_indices = "QueueSubmit=315,BeginCommandBuffer=301,Draw=307";
    REQUIRE(parse_dump_resources::parse_dump_resources_arg(options));
    REQUIRE(options.BeginCommandBufferQueueSubmit_Indices.empty());

    options.dump_resources_block_indices = "";
    REQUIRE(parse_dump_resources::parse_dump_resources_arg(options));
    REQUIRE(options.BeginCommandBufferQueueSubmit_Indices.empty());
}

// Tree schema

TEST_CASE("tree: minimal request lowers like the legacy one", "[vdr-parse][tree]")
{
    const auto tree = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [
                                   { "Index": 301, "RenderPasses": [ [ 302, 313 ] ], "Draw": [ 307, 308 ] } ] } ] })");
    REQUIRE(tree.ok);
    REQUIRE(tree.options.dumping_resources);
    REQUIRE(tree.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 301, 315 } });
    REQUIRE(tree.options.Draw_Indices == Rows{ { 307, 308 } });
    REQUIRE(tree.options.RenderPass_Indices == RPs{ { { 302, 313 } } });
    REQUIRE(tree.options.Dispatch_Indices.empty());
    REQUIRE(tree.options.TraceRays_Indices.empty());
    REQUIRE(tree.options.Transfer_Indices.empty());
    REQUIRE(tree.options.ExecuteCommands_Indices.empty());

    const auto legacy = Parse(R"({ "BeginCommandBuffer": [ 301 ], "Draw": [ [ 307, 308 ] ],
                                   "RenderPass": [ [ [ 302, 313 ] ] ], "QueueSubmit": [ 315 ] })");
    REQUIRE(legacy.ok);
    RequireSameRequest(tree.options, legacy.options);

    // The request tree is kept for the replayer.
    REQUIRE(tree.options.dump_resources_request.has_value());
    decode::DumpResourcesRequest expected;
    expected.queue_submits.push_back({ { 315 }, { {} } });
    auto& cb         = expected.queue_submits[0].command_buffers[0];
    cb.index         = 301;
    cb.render_passes = { { 302, 313 } };
    cb.draws         = { { 307 }, { 308 } };
    REQUIRE(*tree.options.dump_resources_request == expected);
}

TEST_CASE("tree: primary with secondaries (proposal example 4.2)", "[vdr-parse][tree]")
{
    const auto r = Parse(kTreeExample42);
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices ==
            Pairs{ { 1000, 2002 }, { 100, 2002 }, { 200, 2002 }, { 300, 2002 }, { 400, 2002 }, { 500, 2002 } });
    REQUIRE(r.options.Draw_Indices ==
            Rows{ { 1014, 1020, 1021, 1029, 1035 }, { 105 }, { 205, 206 }, { 305, 306 }, {}, { 506 } });
    REQUIRE(r.options.Dispatch_Indices == Rows{ { 1003 }, {}, {}, {}, { 403 }, {} });
    REQUIRE(r.options.TraceRays_Indices == Rows{ { 1007 }, {}, {}, {}, {}, {} });
    REQUIRE(r.options.Transfer_Indices == Rows{ { 1004, 1008 }, {}, {}, {}, {}, {} });
    REQUIRE(r.options.RenderPass_Indices ==
            RPs{ { { 1009, 1015, 1022, 1024, 1036 } }, {}, {}, {}, {}, { { 501, 507 } } });
    REQUIRE(r.options.ExecuteCommands_Indices.size() == 6);
    REQUIRE(r.options.ExecuteCommands_Indices[0] ==
            decode::ExecuteCommands{ { 1023, { 100 } }, { 1030, { 200, 300 } }, { 1037, { 400 } }, { 1038, { 500 } } });
    for (size_t i = 1; i < 6; ++i)
    {
        REQUIRE(r.options.ExecuteCommands_Indices[i].empty());
    }

    const auto legacy = Parse(kLegacyExample42);
    REQUIRE(legacy.ok);
    RequireSameRequest(r.options, legacy.options);
}

TEST_CASE("tree: a QueueSubmit index list repeats the subtree per submission", "[vdr-parse][tree]")
{
    std::string text = kTreeExample42;
    text.replace(text.find("\"Index\": 2002"), std::string("\"Index\": 2002").size(), "\"Index\": [ 2002, 2000 ]");

    const auto r = Parse(text);
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices.size() == 12);
    for (size_t i = 0; i < 6; ++i)
    {
        REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices[i].second == 2000);
        REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices[i + 6].second == 2002);
        REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices[i].first ==
                r.options.BeginCommandBufferQueueSubmit_Indices[i + 6].first);
        REQUIRE(r.options.Draw_Indices[i] == r.options.Draw_Indices[i + 6]);
        REQUIRE(r.options.ExecuteCommands_Indices[i] == r.options.ExecuteCommands_Indices[i + 6]);
    }
    REQUIRE(r.options.dump_resources_request->queue_submits[0].indices == std::vector<Index>{ 2000, 2002 });
}

TEST_CASE("tree: secondary under a primary that only carries the render pass (example 4.4)", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2000, "CommandBuffers": [ {
        "Index": 1000, "RenderPasses": [ [ 1001, 1003 ] ],
        "ExecuteCommands": [ { "Index": 1002, "CommandBuffers": [ { "Index": 100, "Draw": [ 105 ] } ] } ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 1000, 2000 }, { 100, 2000 } });
    REQUIRE(r.options.Draw_Indices == Rows{ {}, { 105 } });
    REQUIRE(r.options.RenderPass_Indices == RPs{ { { 1001, 1003 } }, {} });
    REQUIRE(r.options.ExecuteCommands_Indices[0] == decode::ExecuteCommands{ { 1002, { 100 } } });
    REQUIRE(r.options.Dispatch_Indices.empty());
    REQUIRE(r.options.TraceRays_Indices.empty());
    REQUIRE(r.options.Transfer_Indices.empty());
}

TEST_CASE("tree: descriptor culling (example 4.6)", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2548, "CommandBuffers": [ {
        "Index": 2525, "RenderPasses": [ [ 2526, 2538 ] ],
        "Draw": [ { "Index": 2533, "Descriptors": [ { "Set": 0, "Binding": 1, "ArrayIndex": 0 } ] }, 2537 ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.Draw_Indices == Rows{ { 2533, 2537 } });
    REQUIRE(r.options.DrawSubresources.size() == 1);
    const auto& descriptors = r.options.DrawSubresources.at(decode::CommandLocation(2525, 2548, 2533));
    REQUIRE(descriptors.size() == 1);
    REQUIRE(descriptors[0].first == decode::DescriptorLocation(0, 1, 0));
    REQUIRE(descriptors[0].second == kAllSubresources);
}

TEST_CASE("tree: descriptor subresource ranges", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2548, "CommandBuffers": [ {
        "Index": 2525, "Dispatch": [ { "Index": 2533, "Descriptors": [
            { "Set": 0, "Binding": 1, "ArrayIndex": 0,
              "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT",
                                    "BaseMipLevel": 2, "LevelCount": 1, "BaseArrayLayer": 3,
                                    "LayerCount": "VK_REMAINING_ARRAY_LAYERS", "BaseZIndex": 4, "ZCount": 4294967295 } },
            { "Set": 0, "Binding": 2, "ArrayIndex": 0,
              "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_PLANE_0_BIT_KHR|VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT" } },
            { "Set": 4294967295, "Binding": 3, "ArrayIndex": 0,
              "SubresourceRange": { "AspectMask": " VK_IMAGE_ASPECT_NONE " } } ] } ] } ] } ] })");
    REQUIRE(r.ok);
    const auto& descriptors = r.options.DispatchSubresources.at(decode::CommandLocation(2525, 2548, 2533));
    REQUIRE(descriptors.size() == 3);
    REQUIRE(descriptors[0].second ==
            decode::ImageSubresourceRanges{ VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT,
                                            2,
                                            1,
                                            3,
                                            VK_REMAINING_ARRAY_LAYERS,
                                            4,
                                            decode::REMAINING_Z_INDICES });
    REQUIRE(descriptors[1].second.aspect_mask ==
            (VK_IMAGE_ASPECT_PLANE_0_BIT | VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT));
    REQUIRE(descriptors[2].first == decode::DescriptorLocation(4294967295u, 3, 0));
    REQUIRE(descriptors[2].second == kAllSubresources);
}

TEST_CASE("tree: state setup meta commands (example 4.7)", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "StateSetup": { "Transfer": [ 267, 266 ] } })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 0, 0 } });
    REQUIRE(r.options.Transfer_Indices == Rows{ { 266, 267 } });
    REQUIRE(r.options.Draw_Indices.empty());
    REQUIRE(r.options.Dispatch_Indices.empty());
    REQUIRE(r.options.TraceRays_Indices.empty());
    REQUIRE(r.options.RenderPass_Indices.empty());
    REQUIRE(r.options.ExecuteCommands_Indices.empty());
    REQUIRE(r.options.dump_resources_request->state_setup_transfers.size() == 2);

    const auto legacy = Parse(R"({ "BeginCommandBuffer": [ 0 ], "QueueSubmit": [ 0 ], "Transfer": [ [ 266, 267 ] ] })");
    REQUIRE(legacy.ok);
    RequireSameRequest(r.options, legacy.options);
}

TEST_CASE("tree: state setup next to queue submits", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "StateSetup": { "Transfer": [ 266 ] },
                              "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Transfer": [ 303 ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 301, 315 }, { 0, 0 } });
    REQUIRE(r.options.Transfer_Indices == Rows{ { 303 }, { 266 } });
}

TEST_CASE("tree: top-level DumpingOptions apply to the request (example 4.8)", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({
        "SchemaVersion": "1.0",
        "DumpingOptions": { "ImageFormat": "png", "DumpDepth": true, "Scale": 0.25, "OutputDir": "out",
                            "BinaryFileCompressionType": "lz4", "ColorAttachmentIndex": -1, "JsonOutputPerCommand": true },
        "QueueSubmits": [ { "Index": 315, "CommandBuffers": [
            { "Index": 301, "RenderPasses": [ [ 302, 313 ] ], "Draw": [ 307, 308 ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.dump_resources_image_format == util::ScreenshotFormat::kPng);
    REQUIRE(r.options.dump_resources_dump_depth);
    REQUIRE(r.options.dump_resources_scale == 0.25f);
    REQUIRE(r.options.dump_resources_output_dir == "out");
    REQUIRE(r.options.dump_resources_binary_file_compression_type == format::CompressionType::kLz4);
    REQUIRE(r.options.dump_resources_color_attachment_index == -1);
    REQUIRE(r.options.dump_resources_json_per_command);
    REQUIRE(r.options.dump_resources_request->dumping_options.image_format == util::ScreenshotFormat::kPng);
    REQUIRE_FALSE(r.options.dump_resources_request->dumping_options.dump_raw_images.has_value());
}

TEST_CASE("tree: lists are sorted by the parser", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [
        { "Index": 301, "RenderPasses": [ [ 320, 330 ], [ 302, 313 ] ], "Draw": [ 309, 307, 308 ], "Dispatch": [ 325, 322 ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.Draw_Indices == Rows{ { 307, 308, 309 } });
    REQUIRE(r.options.Dispatch_Indices == Rows{ { 322, 325 } });
    REQUIRE(r.options.RenderPass_Indices == RPs{ { { 302, 313 }, { 320, 330 } } });
}

TEST_CASE("tree: a secondary executed from several places with the same request shares one row", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 425, "CommandBuffers": [ {
        "Index": 311, "RenderPasses": [ [ 327, 330 ] ],
        "ExecuteCommands": [ { "Index": 328, "CommandBuffers": [ { "Index": 241, "Draw": [ 246 ] } ] },
                             { "Index": 329, "CommandBuffers": [ { "Index": 241, "Draw": [ 246 ] } ] } ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 311, 425 }, { 241, 425 } });
    REQUIRE(r.options.Draw_Indices == Rows{ {}, { 246 } });
    REQUIRE(r.options.ExecuteCommands_Indices[0] == decode::ExecuteCommands{ { 328, { 241 } }, { 329, { 241 } } });

    const auto different = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 425, "CommandBuffers": [ {
        "Index": 311, "RenderPasses": [ [ 327, 330 ] ],
        "ExecuteCommands": [ { "Index": 328, "CommandBuffers": [ { "Index": 241, "Draw": [ 246 ] } ] },
                             { "Index": 329, "CommandBuffers": [ { "Index": 241, "Draw": [ 247 ] } ] } ] } ] } ] })");
    REQUIRE_FALSE(different.ok);
}

TEST_CASE("tree: a secondary executed from two primaries shares one row", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 500, "CommandBuffers": [
        { "Index": 300, "ExecuteCommands": [ { "Index": 310, "CommandBuffers": [ { "Index": 100, "Dispatch": [ 103 ] } ] } ] },
        { "Index": 400, "ExecuteCommands": [ { "Index": 410, "CommandBuffers": [ { "Index": 100, "Dispatch": [ 103 ] } ] } ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 300, 500 }, { 100, 500 }, { 400, 500 } });
    REQUIRE(r.options.Dispatch_Indices == Rows{ {}, { 103 }, {} });
    REQUIRE(r.options.ExecuteCommands_Indices[0] == decode::ExecuteCommands{ { 310, { 100 } } });
    REQUIRE(r.options.ExecuteCommands_Indices[2] == decode::ExecuteCommands{ { 410, { 100 } } });
}

TEST_CASE("tree: Position under a QueueSubmit selects appearances of a primary (example 4.3)", "[vdr-parse][tree]")
{
    const char* request = R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2000, "CommandBuffers": [ {
        "Index": 1000, POSITION "RenderPasses": [ [ 1009, 1015, 1021 ] ], "Draw": [ 1014, 1020 ],
        "Dispatch": [ 1003 ], "TraceRays": [ 1007 ], "Transfer": [ 1004, 1008 ] } ] } ] })";

    const auto with_position = [request](const std::string& position) {
        std::string text = request;
        text.replace(text.find("POSITION"), std::string("POSITION").size(), position);
        return Parse(text);
    };

    // Without a Position the first appearance is dumped, which takes no entry.
    const auto first = with_position("");
    REQUIRE(first.ok);
    REQUIRE(first.options.QueueSubmit_Positions.empty());
    REQUIRE(first.options.ExecuteCommands_Positions.empty());

    const auto pair = with_position(R"("Position": [ 0, 1 ],)");
    REQUIRE(pair.ok);
    REQUIRE(pair.options.QueueSubmit_Positions == decode::SubmitPositions{ { { 1000, 2000 }, { { 0, 1 } } } });

    // A list, sorted by the parser.
    const auto list = with_position(R"("Position": [ [ 1, 0 ], [ 0, 1 ], [ 0, 0 ] ],)");
    REQUIRE(list.ok);
    REQUIRE(list.options.QueueSubmit_Positions ==
            decode::SubmitPositions{ { { 1000, 2000 }, { { 0, 0 }, { 0, 1 }, { 1, 0 } } } });
    REQUIRE(list.options.ExecuteCommands_Positions.empty());

    // The Position does not change the rows of the request.
    REQUIRE(Canonical(list.options) == Canonical(first.options));
    REQUIRE(list.options.dump_resources_request->queue_submits[0].command_buffers[0].submit_positions ==
            std::vector<decode::SubmitPosition>{ { 0, 0 }, { 0, 1 }, { 1, 0 } });
}

TEST_CASE("tree: Position applies to each submission of a QueueSubmit index list", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": [ 2002, 2000 ], "CommandBuffers": [
        { "Index": 1000, "Position": [ [ 0, 0 ], [ 0, 1 ] ], "Dispatch": [ 1003 ] },
        { "Index": 1100, "Dispatch": [ 1103 ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.QueueSubmit_Positions == decode::SubmitPositions{ { { 1000, 2000 }, { { 0, 0 }, { 0, 1 } } },
                                                                        { { 1000, 2002 }, { { 0, 0 }, { 0, 1 } } } });
}

TEST_CASE("tree: Position under an ExecuteCommands selects appearances of a secondary (example 4.4)",
          "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2000, "CommandBuffers": [ {
        "Index": 1000, "RenderPasses": [ [ 1001, 1003 ] ],
        "ExecuteCommands": [ { "Index": 1002, "CommandBuffers": [ { "Index": 100, "Position": [ 1, 0 ], "Draw": [ 105 ] } ] } ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 1000, 2000 }, { 100, 2000 } });
    REQUIRE(r.options.ExecuteCommands_Indices[0] == decode::ExecuteCommands{ { 1002, { 100 } } });
    REQUIRE(r.options.QueueSubmit_Positions.empty());
    REQUIRE(r.options.ExecuteCommands_Positions ==
            decode::ExecutePositions{ { decode::ExecuteCommandsLocation{ 1000, 2000, 1002, 100 }, { 0, 1 } } });

    // What the secondary dumps makes no difference: one appearance or several can be chosen for any kind of command.
    const auto dispatch = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2000, "CommandBuffers": [ {
        "Index": 1000,
        "ExecuteCommands": [ { "Index": 1002, "CommandBuffers": [ { "Index": 100, "Position": 2, "Dispatch": [ 105 ] },
                                                                  { "Index": 200, "Position": [ 3 ], "TraceRays": [ 205 ] },
                                                                  { "Index": 300, "Dispatch": [ 305 ] },
                                                                  { "Index": 400, "Position": 1, "Transfer": [ 405 ] } ] } ] } ] } ] })");
    REQUIRE(dispatch.ok);
    REQUIRE(dispatch.options.ExecuteCommands_Positions ==
            decode::ExecutePositions{ { decode::ExecuteCommandsLocation{ 1000, 2000, 1002, 100 }, { 2 } },
                                      { decode::ExecuteCommandsLocation{ 1000, 2000, 1002, 200 }, { 3 } },
                                      { decode::ExecuteCommandsLocation{ 1000, 2000, 1002, 400 }, { 1 } } });

    const auto lists = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2000, "CommandBuffers": [ {
        "Index": 1000,
        "ExecuteCommands": [ { "Index": 1002, "CommandBuffers": [ { "Index": 100, "Position": [ 2, 0 ], "Dispatch": [ 105 ] },
                                                                  { "Index": 200, "Position": [ 1, 3 ], "TraceRays": [ 205 ] },
                                                                  { "Index": 400, "Position": [ 5, 4 ], "Transfer": [ 405 ], "Dispatch": [ 403 ] } ] } ] } ] } ] })");
    REQUIRE(lists.ok);
    REQUIRE(lists.options.BeginCommandBufferQueueSubmit_Indices ==
            Pairs{ { 1000, 2000 }, { 100, 2000 }, { 200, 2000 }, { 400, 2000 } });
    REQUIRE(lists.options.Dispatch_Indices == Rows{ {}, { 105 }, {}, { 403 } });
    REQUIRE(lists.options.TraceRays_Indices == Rows{ {}, {}, { 205 }, {} });
    REQUIRE(lists.options.Transfer_Indices == Rows{ {}, {}, {}, { 405 } });
    REQUIRE(lists.options.ExecuteCommands_Positions ==
            decode::ExecutePositions{ { decode::ExecuteCommandsLocation{ 1000, 2000, 1002, 100 }, { 0, 2 } },
                                      { decode::ExecuteCommandsLocation{ 1000, 2000, 1002, 200 }, { 1, 3 } },
                                      { decode::ExecuteCommandsLocation{ 1000, 2000, 1002, 400 }, { 4, 5 } } });

    // Several positions of a secondary that dumps through a nested secondary. The nested one keeps a Position of
    // its own, under the vkCmdExecuteCommands of the secondary that executes it.
    const auto nested = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2000, "CommandBuffers": [ {
        "Index": 1000, "RenderPasses": [ [ 1001, 1003 ] ],
        "ExecuteCommands": [ { "Index": 1002, "CommandBuffers": [ { "Index": 100, "Position": [ 0, 1 ], "Draw": [ 105 ],
            "ExecuteCommands": [ { "Index": 106, "CommandBuffers": [ { "Index": 50, "Position": 2, "Dispatch": [ 53 ] } ] } ] } ] } ] } ] } ] })");
    REQUIRE(nested.ok);
    REQUIRE(nested.options.ExecuteCommands_Positions ==
            decode::ExecutePositions{ { decode::ExecuteCommandsLocation{ 100, 2000, 106, 50 }, { 2 } },
                                      { decode::ExecuteCommandsLocation{ 1000, 2000, 1002, 100 }, { 0, 1 } } });
}

TEST_CASE("tree: the Position of a secondary belongs to the ExecuteCommands it is listed under", "[vdr-parse][tree]")
{
    // The same secondary under two vkCmdExecuteCommands of a primary and under another primary, each asking for
    // different appearances. It still shares one row.
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 425, "CommandBuffers": [
        { "Index": 311, "RenderPasses": [ [ 327, 330 ] ],
          "ExecuteCommands": [ { "Index": 328, "CommandBuffers": [ { "Index": 241, "Position": [ 0, 2 ], "Draw": [ 246 ] } ] },
                               { "Index": 329, "CommandBuffers": [ { "Index": 241, "Draw": [ 246 ] } ] } ] },
        { "Index": 411, "RenderPasses": [ [ 427, 430 ] ],
          "ExecuteCommands": [ { "Index": 428, "CommandBuffers": [ { "Index": 241, "Position": 1, "Draw": [ 246 ] } ] } ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 311, 425 }, { 241, 425 }, { 411, 425 } });
    REQUIRE(r.options.Draw_Indices == Rows{ {}, { 246 }, {} });
    REQUIRE(r.options.ExecuteCommands_Indices[0] == decode::ExecuteCommands{ { 328, { 241 } }, { 329, { 241 } } });
    REQUIRE(r.options.ExecuteCommands_Indices[2] == decode::ExecuteCommands{ { 428, { 241 } } });
    REQUIRE(r.options.ExecuteCommands_Positions ==
            decode::ExecutePositions{ { decode::ExecuteCommandsLocation{ 311, 425, 328, 241 }, { 0, 2 } },
                                      { decode::ExecuteCommandsLocation{ 411, 425, 428, 241 }, { 1 } } });

    // What the secondary dumps must still be the same everywhere.
    const auto different = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 425, "CommandBuffers": [ {
        "Index": 311, "RenderPasses": [ [ 327, 330 ] ],
        "ExecuteCommands": [ { "Index": 328, "CommandBuffers": [ { "Index": 241, "Position": [ 0, 2 ], "Draw": [ 246 ] } ] },
                             { "Index": 329, "CommandBuffers": [ { "Index": 241, "Draw": [ 247 ] } ] } ] } ] } ] })");
    REQUIRE_FALSE(different.ok);
}

TEST_CASE("tree: nested secondaries get their own ExecuteCommands row", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 500, "CommandBuffers": [
        { "Index": 300, "ExecuteCommands": [ { "Index": 310, "CommandBuffers": [
            { "Index": 200, "ExecuteCommands": [ { "Index": 210, "CommandBuffers": [
                { "Index": 100, "Dispatch": [ 103 ] } ] } ] } ] } ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 300, 500 }, { 200, 500 }, { 100, 500 } });
    REQUIRE(r.options.ExecuteCommands_Indices[0] == decode::ExecuteCommands{ { 310, { 200 } } });
    REQUIRE(r.options.ExecuteCommands_Indices[1] == decode::ExecuteCommands{ { 210, { 100 } } });
    REQUIRE(r.options.ExecuteCommands_Indices[2].empty());
    REQUIRE(r.options.Dispatch_Indices == Rows{ {}, {}, { 103 } });
}

TEST_CASE("tree: SchemaVersion is required, recorded and tolerates a newer minor", "[vdr-parse][tree]")
{
    const char* request =
        R"("QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ])";

    SECTION("a tree request without the key is rejected")
    {
        const auto r = Parse("{ " + std::string(request) + " }");
        REQUIRE_FALSE(r.ok);
        REQUIRE_FALSE(r.options.dumping_resources);
        REQUIRE_FALSE(r.options.dump_resources_request.has_value());
        REQUIRE(r.options.input_json_schema_major == 0);
        REQUIRE(r.options.input_json_schema_minor == 0);
    }

    SECTION("the implemented version")
    {
        const std::string version = decode::DumpResourcesSchemaVersionString(
            decode::kDumpResourcesRequestSchemaVersionMajor, decode::kDumpResourcesRequestSchemaVersionMinor);
        const auto r = Parse("{ \"SchemaVersion\": \"" + version + "\", " + request + " }");
        REQUIRE(r.ok);
        REQUIRE(r.options.input_json_schema_major == decode::kDumpResourcesRequestSchemaVersionMajor);
        REQUIRE(r.options.input_json_schema_minor == decode::kDumpResourcesRequestSchemaVersionMinor);
        REQUIRE(r.options.dump_resources_request->input_json_schema_major ==
                decode::kDumpResourcesRequestSchemaVersionMajor);
        REQUIRE(r.options.dump_resources_request->input_json_schema_minor ==
                decode::kDumpResourcesRequestSchemaVersionMinor);
    }

    SECTION("the key may appear anywhere at the top level")
    {
        const auto r = Parse("{ " + std::string(request) + ", \"SchemaVersion\": \"1.0\" }");
        REQUIRE(r.ok);
        REQUIRE(r.options.input_json_schema_major == 1);
        REQUIRE(r.options.input_json_schema_minor == 0);
    }

    SECTION("a newer minor version of the same major is read with a warning")
    {
        const std::string version = decode::DumpResourcesSchemaVersionString(
            decode::kDumpResourcesRequestSchemaVersionMajor, decode::kDumpResourcesRequestSchemaVersionMinor + 1);
        const auto r = Parse("{ \"SchemaVersion\": \"" + version + "\", " + request + " }");
        REQUIRE(r.ok);
        REQUIRE(r.options.input_json_schema_major == decode::kDumpResourcesRequestSchemaVersionMajor);
        REQUIRE(r.options.input_json_schema_minor == decode::kDumpResourcesRequestSchemaVersionMinor + 1);
        REQUIRE(r.options.dump_resources_request->input_json_schema_minor ==
                decode::kDumpResourcesRequestSchemaVersionMinor + 1);
    }

    SECTION("the key is case sensitive like the rest of the tree")
    {
        const auto r = Parse("{ \"schemaVersion\": \"1.0\", " + std::string(request) + " }");
        REQUIRE_FALSE(r.ok);
    }
}

TEST_CASE("tree: per-command DumpingOptions override the top-level ones (example 4.8)", "[vdr-parse][tree]")
{
    const auto r = Parse(R"({
        "SchemaVersion": "1.0",
        "DumpingOptions": { "ImageFormat": "png", "DumpDepth": true },
        "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "RenderPasses": [ [ 302, 313 ] ],
            "Draw": [ 307, { "Index": 308, "DumpingOptions": { "Scale": 0.5, "DumpVertexIndexBuffer": true } }, 309 ],
            "Dispatch": [ { "Index": 320, "DumpingOptions": { "DumpRawImages": true, "DumpDepth": false } } ],
            "TraceRays": [ { "Index": 321,
                             "DumpingOptions": { "DumpBuildAccelerationStructuresInputBuffers": true } } ],
            "Transfer": [ { "Index": 322, "DumpingOptions": { "ImageFormat": "bmp" } }, 323 ] } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.dumping_resources);

    // The top-level options are not changed by the ones of a command
    REQUIRE(r.options.dump_resources_image_format == util::ScreenshotFormat::kPng);
    REQUIRE(r.options.dump_resources_dump_depth);
    REQUIRE(r.options.dump_resources_scale == 1.0f);
    REQUIRE_FALSE(r.options.dump_resources_dump_vertex_index_buffer);
    REQUIRE_FALSE(r.options.dump_resources_dump_raw_images);
    REQUIRE_FALSE(r.options.dump_resources_dump_build_AS_input_buffers);

    // Only the commands with options of their own have an entry
    const auto& commands_options = r.options.CommandDumpingOptions;
    REQUIRE(commands_options.size() == 4);
    REQUIRE(commands_options.count(decode::CommandLocation(301, 315, 307)) == 0);
    REQUIRE(commands_options.count(decode::CommandLocation(301, 315, 323)) == 0);
    REQUIRE(r.options.ResourcesDumpingOptions.empty());

    // The entry holds only the keys that were set on the command
    const auto& draw_overrides = commands_options.at(decode::CommandLocation(301, 315, 308));
    REQUIRE(draw_overrides.scale == 0.5f);
    REQUIRE(draw_overrides.dump_vertex_index_buffer == true);
    REQUIRE_FALSE(draw_overrides.image_format.has_value());
    REQUIRE_FALSE(draw_overrides.dump_depth.has_value());

    // A key set on the command wins. The rest are inherited from the top level
    const decode::DumpResourcesCommandOptions draw =
        decode::GetCommandDumpingOptions(r.options, commands_options, decode::CommandLocation(301, 315, 308));
    REQUIRE(draw.scale == 0.5f);
    REQUIRE(draw.dump_vertex_index_buffer);
    REQUIRE(draw.image_format == util::ScreenshotFormat::kPng);
    REQUIRE(draw.dump_depth);
    REQUIRE_FALSE(draw.dump_raw_images);
    REQUIRE_FALSE(draw.dump_build_as_input_buffers);
    REQUIRE(draw.color_attachment_index == decode::kUnspecifiedColorAttachment);

    // A command can also turn off what the top level turned on
    const decode::DumpResourcesCommandOptions dispatch =
        decode::GetCommandDumpingOptions(r.options, commands_options, decode::CommandLocation(301, 315, 320));
    REQUIRE(dispatch.dump_raw_images);
    REQUIRE_FALSE(dispatch.dump_depth);
    REQUIRE(dispatch.image_format == util::ScreenshotFormat::kPng);
    REQUIRE(dispatch.scale == 1.0f);

    const decode::DumpResourcesCommandOptions trace_rays =
        decode::GetCommandDumpingOptions(r.options, commands_options, decode::CommandLocation(301, 315, 321));
    REQUIRE(trace_rays.dump_build_as_input_buffers);
    REQUIRE(trace_rays.dump_depth);

    const decode::DumpResourcesCommandOptions transfer =
        decode::GetCommandDumpingOptions(r.options, commands_options, decode::CommandLocation(301, 315, 322));
    REQUIRE(transfer.image_format == util::ScreenshotFormat::kBmp);
    REQUIRE(transfer.dump_depth);

    // A command without options of its own gets the top-level ones
    const decode::DumpResourcesCommandOptions top_level = decode::GetCommandDumpingOptions(r.options);
    REQUIRE(top_level.image_format == util::ScreenshotFormat::kPng);
    REQUIRE(top_level.dump_depth);
    REQUIRE(top_level.scale == 1.0f);
    REQUIRE_FALSE(top_level.dump_vertex_index_buffer);
    REQUIRE(decode::GetCommandDumpingOptions(r.options, commands_options, decode::CommandLocation(301, 315, 307)) ==
            top_level);
    REQUIRE(decode::GetCommandDumpingOptions(r.options, commands_options, decode::CommandLocation(301, 315, 323)) ==
            top_level);
    REQUIRE_FALSE(draw == top_level);

    // The request as written is kept too
    const auto& request_draws = r.options.dump_resources_request->queue_submits[0].command_buffers[0].draws;
    REQUIRE(request_draws.size() == 3);
    REQUIRE(request_draws[0].dumping_options.Empty());
    REQUIRE(request_draws[1].dumping_options.scale == 0.5f);
}

TEST_CASE("tree: per-command DumpingOptions follow the command buffer row", "[vdr-parse][tree]")
{
    // One entry for each queue submit the command buffer is dumped in. The commands of a secondary are keyed by the
    // secondary's own BeginCommandBuffer index.
    const auto r = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": [ 2000, 2002 ], "CommandBuffers": [ {
        "Index": 1000, "RenderPasses": [ [ 1009, 1036 ] ],
        "Draw": [ { "Index": 1014, "DumpingOptions": { "ColorAttachmentIndex": 1 } } ],
        "ExecuteCommands": [ { "Index": 1023, "CommandBuffers": [ { "Index": 100,
            "Draw": [ { "Index": 105, "DumpingOptions": { "DumpDepth": true } } ] } ] } ] } ] } ] })");
    REQUIRE(r.ok);

    const auto& commands_options = r.options.CommandDumpingOptions;
    REQUIRE(commands_options.size() == 4);
    for (const Index qs : { Index(2000), Index(2002) })
    {
        REQUIRE(commands_options.at(decode::CommandLocation(1000, qs, 1014)).color_attachment_index == 1);
        REQUIRE(commands_options.at(decode::CommandLocation(100, qs, 105)).dump_depth == true);
        REQUIRE(commands_options.count(decode::CommandLocation(1000, qs, 105)) == 0);
    }

    // The meta commands of the state setup block have zero BeginCommandBuffer and QueueSubmit indices
    const auto state_setup = Parse(R"({ "SchemaVersion": "1.0",
        "StateSetup": { "Transfer": [ 266, { "Index": 267, "DumpingOptions": { "Scale": 2.0 } } ] } })");
    REQUIRE(state_setup.ok);
    REQUIRE(state_setup.options.CommandDumpingOptions.size() == 1);
    REQUIRE(state_setup.options.CommandDumpingOptions.at(decode::CommandLocation(0, 0, 267)).scale == 2.0f);

    // A secondary executed from several places has one row. Its commands must have the same options under each
    const auto same = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 425, "CommandBuffers": [ {
        "Index": 311, "RenderPasses": [ [ 327, 330 ] ],
        "ExecuteCommands": [
            { "Index": 328, "CommandBuffers": [ { "Index": 241,
                "Draw": [ { "Index": 246, "DumpingOptions": { "Scale": 0.5 } } ] } ] },
            { "Index": 329, "CommandBuffers": [ { "Index": 241,
                "Draw": [ { "Index": 246, "DumpingOptions": { "Scale": 0.5 } } ] } ] } ] } ] } ] })");
    REQUIRE(same.ok);
    REQUIRE(same.options.CommandDumpingOptions.size() == 1);
    REQUIRE(same.options.CommandDumpingOptions.at(decode::CommandLocation(241, 425, 246)).scale == 0.5f);

    const auto different = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 425, "CommandBuffers": [ {
        "Index": 311, "RenderPasses": [ [ 327, 330 ] ],
        "ExecuteCommands": [
            { "Index": 328, "CommandBuffers": [ { "Index": 241,
                "Draw": [ { "Index": 246, "DumpingOptions": { "Scale": 0.5 } } ] } ] },
            { "Index": 329, "CommandBuffers": [ { "Index": 241, "Draw": [ 246 ] } ] } ] } ] } ] })");
    REQUIRE_FALSE(different.ok);
    REQUIRE(different.options.CommandDumpingOptions.empty());
}

TEST_CASE("tree: per-snapshot DumpingOptions", "[vdr-parse][tree]")
{
    // Block 1008 is both a dumped transfer command and a snapshot. Each has its own options
    const auto r = Parse(R"({
      "SchemaVersion": "1.0",
      "DumpingOptions": { "Scale": 0.5 },
      "QueueSubmits": [ { "Index": 2000, "CommandBuffers": [ {
          "Index": 1000,
          "Transfer":  [ { "Index": 1008, "DumpingOptions": { "DumpAllImageSubresources": true } } ],
          "Resources": [ 1012, { "Index": 1008, "IDs": [ 75 ], "DumpingOptions": { "ImageFormat": "png" } } ]
      } ] } ],
      "Resources": [ 2005, { "Index": 2001, "DumpingOptions": { "Scale": 0.25, "DumpRawImages": true } } ]
    })");
    REQUIRE(r.ok);

    const decode::CommandLocation location(1000, 2000, 1008);

    REQUIRE(r.options.CommandDumpingOptions.size() == 1);
    REQUIRE(r.options.CommandDumpingOptions.at(location).dump_all_image_subresources == true);
    REQUIRE_FALSE(r.options.CommandDumpingOptions.at(location).image_format.has_value());

    REQUIRE(r.options.ResourcesDumpingOptions.size() == 1);
    REQUIRE(r.options.ResourcesDumpingOptions.at(location).image_format == util::ScreenshotFormat::kPng);
    REQUIRE_FALSE(r.options.ResourcesDumpingOptions.at(location).dump_all_image_subresources.has_value());

    const decode::DumpResourcesCommandOptions snapshot =
        decode::GetCommandDumpingOptions(r.options, r.options.ResourcesDumpingOptions, location);
    REQUIRE(snapshot.image_format == util::ScreenshotFormat::kPng);
    REQUIRE(snapshot.scale == 0.5f);
    REQUIRE_FALSE(snapshot.dump_all_image_subresources);

    // The options of a snapshot that is not taken inside a command buffer stay in its own entry
    const auto& top_level = r.options.TopLevelResources;
    REQUIRE(top_level.size() == 2);
    REQUIRE(top_level[0].index == 2001);
    REQUIRE(top_level[0].dumping_options.scale == 0.25f);
    REQUIRE(top_level[0].dumping_options.dump_raw_images == true);
    REQUIRE(top_level[1].index == 2005);
    REQUIRE(top_level[1].dumping_options.Empty());

    const decode::DumpResourcesCommandOptions block_snapshot =
        decode::GetCommandDumpingOptions(r.options, &top_level[0].dumping_options);
    REQUIRE(block_snapshot.scale == 0.25f);
    REQUIRE(block_snapshot.dump_raw_images);
    REQUIRE(decode::GetCommandDumpingOptions(r.options, &top_level[1].dumping_options).scale == 0.5f);
}

TEST_CASE("tree: global options are rejected inside a command or a snapshot", "[vdr-parse][tree]")
{
    // OutputDir, DumpBeforeCommand, JsonOutputPerCommand and BinaryFileCompressionType can only be set at the top
    // level
    const char* global_options[] = {
        R"("OutputDir": "out")",
        R"("DumpBeforeCommand": true)",
        R"("JsonOutputPerCommand": true)",
        R"("BinaryFileCompressionType": "lz4")",
    };

    for (const char* option : global_options)
    {
        const std::string in_command =
            std::string(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ {
                "Index": 301, "RenderPasses": [ [ 302, 313 ] ],
                "Draw": [ { "Index": 308, "DumpingOptions": { "Scale": 0.5, )") +
            option + " } } ] } ] } ] }";
        const std::string in_snapshot =
            std::string(R"({ "SchemaVersion": "1.0", "Resources": [ { "Index": 2001, "DumpingOptions": { )") + option +
            " } } ] }";
        const std::string in_command_buffer_snapshot =
            std::string(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2000, "CommandBuffers": [ {
                "Index": 1000, "Resources": [ { "Index": 1008, "DumpingOptions": { )") +
            option + " } } ] } ] } ] }";

        for (const std::string& text : { in_command, in_snapshot, in_command_buffer_snapshot })
        {
            INFO(text);
            const auto r = Parse(text);
            REQUIRE_FALSE(r.ok);
            REQUIRE_FALSE(r.options.dumping_resources);
            REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices.empty());
            REQUIRE(r.options.CommandDumpingOptions.empty());
            REQUIRE(r.options.ResourcesDumpingOptions.empty());
            REQUIRE(r.options.TopLevelResources.empty());
        }

        // The same option is fine at the top level
        const std::string at_top_level =
            std::string(R"({ "SchemaVersion": "1.0", "DumpingOptions": { )") + option +
            R"( }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })";
        INFO(at_top_level);
        REQUIRE(Parse(at_top_level).ok);
    }

    // The options of a command are checked as strictly as the top-level ones
    const char* malformed[] = {
        R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "DumpingOptions": { "Sclae": 1.0 } } ] } ] } ] })",
        R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "DumpingOptions": { "Scale": 0 } } ] } ] } ] })",
        R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "DumpingOptions": { "DumpRawImages": 1 } } ] } ] } ] })",
        R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "DumpingOptions": [ ] } ] } ] } ] })",
        R"({ "SchemaVersion": "1.0", "Resources": [ { "Index": 2001, "DumpingOptions": { "ImageFormat": "jpg" } } ] })",
    };

    for (const char* text : malformed)
    {
        INFO(text);
        const auto r = Parse(text);
        REQUIRE_FALSE(r.ok);
        REQUIRE(r.options.CommandDumpingOptions.empty());
    }

    // An empty per-command or per-snapshot DumpingOptions object changes nothing and is accepted.
    const auto empty_options =
        Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301,
        "RenderPasses": [ [ 302, 313 ] ], "Draw": [ { "Index": 308, "DumpingOptions": { } } ] } ] } ] })");
    REQUIRE(empty_options.ok);
    REQUIRE(empty_options.options.CommandDumpingOptions.empty());

    const auto empty_snapshot_options =
        Parse(R"({ "SchemaVersion": "1.0", "Resources": [ { "Index": 2001, "DumpingOptions": { } } ] })");
    REQUIRE(empty_snapshot_options.ok);
    REQUIRE(empty_snapshot_options.options.TopLevelResources[0].dumping_options.Empty());
}

TEST_CASE("tree: Resources at the top level", "[vdr-parse][tree]")
{
    // Nothing but snapshots after blocks that are not recorded in a command buffer: there are no rows at all.
    const auto r = Parse(R"({ "SchemaVersion": "1.0",
        "Resources": [ 2005, { "Index": 2001, "IDs": [ 75, { "Id": 80, "SubresourceRange": {
            "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "BaseMipLevel": 1, "LevelCount": 2 } } ] } ] })");
    REQUIRE(r.ok);
    REQUIRE(r.options.dumping_resources);
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices.empty());
    REQUIRE(r.options.Resources_Indices.empty());
    REQUIRE(r.options.Resources_RequestedIds.empty());

    // Sorted by block index
    const auto& snapshots = r.options.TopLevelResources;
    REQUIRE(snapshots.size() == 2);
    REQUIRE(snapshots[0].index == 2001);
    REQUIRE(snapshots[0].ids.size() == 2);
    REQUIRE(snapshots[0].ids[0].id == 75);
    REQUIRE_FALSE(snapshots[0].ids[0].subresource_range.has_value());
    REQUIRE(snapshots[0].ids[1].id == 80);
    REQUIRE(snapshots[0].ids[1].subresource_range.has_value());
    REQUIRE(snapshots[0].ids[1].subresource_range->aspect_mask == VK_IMAGE_ASPECT_COLOR_BIT);
    REQUIRE(snapshots[0].ids[1].subresource_range->base_mip_level == 1);
    REQUIRE(snapshots[0].ids[1].subresource_range->level_count == 2);
    REQUIRE(snapshots[1].index == 2005);
    REQUIRE(snapshots[1].ids.empty());
}

TEST_CASE("tree: Resources inside command buffers", "[vdr-parse][tree]")
{
    // Example 4.2 of the schema proposal: a snapshot at the index of a dumped transfer command, restricted to two
    // buffers, one more in a secondary and one at the top level.
    const auto r = Parse(R"({
      "SchemaVersion": "1.0",
      "QueueSubmits": [ {
        "Index": [ 2000, 2002 ],
        "CommandBuffers": [ {
          "Index": 1000,
          "Transfer":  [ 1004, 1008 ],
          "ExecuteCommands": [
            { "Index": 1037, "CommandBuffers": [ { "Index": 400, "Resources": [ 403 ] } ] }
          ],
          "Resources": [ 1012, { "Index": 1008, "IDs": [ 75, 76 ] } ]
        } ]
      } ],
      "Resources": [ 2001 ]
    })");
    REQUIRE(r.ok);
    REQUIRE(r.options.dumping_resources);

    const Pairs pairs{ { 1000, 2000 }, { 400, 2000 }, { 1000, 2002 }, { 400, 2002 } };
    REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices == pairs);
    REQUIRE(r.options.Transfer_Indices == Rows{ { 1004, 1008 }, {}, { 1004, 1008 }, {} });
    REQUIRE(r.options.Resources_Indices == Rows{ { 1008, 1012 }, { 403 }, { 1008, 1012 }, { 403 } });

    // Only the restricted snapshot has an entry, one for each queue submit it is dumped in
    REQUIRE(r.options.Resources_RequestedIds.size() == 2);
    for (const Index qs : { Index(2000), Index(2002) })
    {
        const auto entry = r.options.Resources_RequestedIds.find(decode::CommandLocation(1000, qs, 1008));
        REQUIRE(entry != r.options.Resources_RequestedIds.end());
        REQUIRE(entry->second.size() == 2);
        REQUIRE(entry->second[0].id == 75);
        REQUIRE(entry->second[1].id == 76);
    }

    REQUIRE(r.options.TopLevelResources.size() == 1);
    REQUIRE(r.options.TopLevelResources[0].index == 2001);

    // A command buffer that requests nothing but snapshots gets a row
    const auto only_snapshots = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315,
        "CommandBuffers": [ { "Index": 301, "Resources": [ 305 ] } ] } ] })");
    REQUIRE(only_snapshots.ok);
    REQUIRE(only_snapshots.options.BeginCommandBufferQueueSubmit_Indices == Pairs{ { 301, 315 } });
    REQUIRE(only_snapshots.options.Resources_Indices == Rows{ { 305 } });
    REQUIRE(only_snapshots.options.Draw_Indices.empty());
    REQUIRE(only_snapshots.options.Transfer_Indices.empty());
    REQUIRE(only_snapshots.options.TopLevelResources.empty());

    // A request without snapshots has none of the three
    const auto no_snapshots = Parse(kTreeExample42);
    REQUIRE(no_snapshots.ok);
    REQUIRE(no_snapshots.options.Resources_Indices.empty());
    REQUIRE(no_snapshots.options.Resources_RequestedIds.empty());
    REQUIRE(no_snapshots.options.TopLevelResources.empty());
}

TEST_CASE("tree: malformed Resources are rejected", "[vdr-parse][tree]")
{
    const char* malformed[] = {
        // the same block twice
        R"({ "SchemaVersion": "1.0", "Resources": [ 2001, { "Index": 2001 } ] })",
        // the same object twice in a snapshot
        R"({ "SchemaVersion": "1.0", "Resources": [ { "Index": 2001, "IDs": [ 75, { "Id": 75 } ] } ] })",
        // not a list
        R"({ "SchemaVersion": "1.0", "Resources": 2001 })",
        // unknown key
        R"({ "SchemaVersion": "1.0", "Resources": [ { "Index": 2001, "Ids": [ 75 ] } ] })",
        // an object without its block index
        R"({ "SchemaVersion": "1.0", "Resources": [ { "IDs": [ 75 ] } ] })",
        // options that can only be set at the top level
        R"({ "SchemaVersion": "1.0", "Resources": [ { "Index": 2001, "DumpingOptions": { "DumpBeforeCommand": true } } ] })",
    };

    for (const char* text : malformed)
    {
        INFO(text);
        const auto r = Parse(text);
        REQUIRE_FALSE(r.ok);
        REQUIRE_FALSE(r.options.dumping_resources);
        REQUIRE(r.options.TopLevelResources.empty());
    }
}

TEST_CASE("tree: malformed requests are rejected", "[vdr-parse][tree]")
{
    const char*
        malformed
            [] = {
                // unknown and legacy keys at the top level
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ], "QueueSubmit": [ 315 ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ], "DumpResourcesOptions": { } })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ], "Foo": 1 })",
                R"({ "SchemaVersion": "1.0" })",
                R"({ "SchemaVersion": "1.0", "DumpingOptions": { "Scale": 1.0 } })",
                R"([ 1, 2, 3 ])",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ ] })",
                // unknown keys inside nodes
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ], "Extra": 1 } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "RenderPass": [ [ 302, 313 ] ], "Draw": [ 307 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Draw": [ { "Index": 307, "Descriptor": [ ] } ] } ] } ] })",
                // missing or malformed indices
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": -1, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315.0, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": "315", "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 0, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": [ ], "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": [ 315, 315 ], "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303, "304" ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": 303 } ] } ] })",
                // duplicates
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] }, { "Index": 301, "Dispatch": [ 304 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] },
                               { "Index": 315, "CommandBuffers": [ { "Index": 302, "Dispatch": [ 304 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303, 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ], "Draw": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "ExecuteCommands": [
             { "Index": 310, "CommandBuffers": [ { "Index": 100, "Dispatch": [ 103 ] } ] },
             { "Index": 310, "CommandBuffers": [ { "Index": 200, "Dispatch": [ 203 ] } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "ExecuteCommands": [
             { "Index": 310, "CommandBuffers": [ { "Index": 100, "Dispatch": [ 103 ] }, { "Index": 100, "Dispatch": [ 103 ] } ] } ] } ] } ] })",
                // render pass ranges
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "RenderPasses": [ [ 302 ] ], "Draw": [ 307 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "RenderPasses": [ [ ] ], "Draw": [ 307 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "RenderPasses": [ [ 313, 302 ] ], "Draw": [ 307 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "RenderPasses": [ [ 302, 313 ], [ 302, 320 ] ], "Draw": [ 307 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "RenderPasses": [ 302, 313 ], "Draw": [ 307 ] } ] } ] })",
                // a primary with draw calls and no render pass range
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Draw": [ 307 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "RenderPasses": [ ], "Draw": [ 307 ] } ] } ] })",
                // Position shapes
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Position": [ 0 ], "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Position": 0, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Position": [ 0, 1, 2 ], "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Position": [ [ 0, 0 ], [ 0, 0 ] ], "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "ExecuteCommands": [
             { "Index": 310, "CommandBuffers": [ { "Index": 100, "Position": [ [ 0, 1 ] ], "Dispatch": [ 103 ] } ] } ] } ] } ] })",
                // ExecuteCommands shapes
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "ExecuteCommands": [ { "Index": 310, "CommandBuffers": [ ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "ExecuteCommands": [ { "Index": 310 } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "ExecuteCommands": [ [ 310, 100 ] ] } ] } ] })",
                // descriptors
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [ { "Binding": 1, "ArrayIndex": 0 } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0 }, { "Set": 0, "Binding": 1, "ArrayIndex": 0 } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "LevelCount": "ALL" } } ] } ] } ] } ] })",
                // descriptors: unknown keys
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRanges": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT" } } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "BaseMip": 1 } } ] } ] } ] } ] })",
                // descriptors: types and ranges
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 4294967296, "Binding": 1, "ArrayIndex": 0 } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": -1, "ArrayIndex": 0 } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "BaseMipLevel": -1 } } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "BaseArrayLayer": 2.5 } } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "BaseZIndex": "0" } } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "ZCount": 4294967296 } } ] } ] } ] } ] })",
                // descriptors: aspect masks
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "COLOR" } } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "" } } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_DEPTH_BIT | " } } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_DEPTH_BIT, VK_IMAGE_ASPECT_STENCIL_BIT" } } ] } ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "Descriptors": [
             { "Set": 0, "Binding": 1, "ArrayIndex": 0, "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_DEPTH_BITS" } } ] } ] } ] } ] })",
                // DumpingOptions
                R"({ "SchemaVersion": "1.0", "DumpingOptions": { "Sclae": 1.0 }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "DumpingOptions": { "Scale": "1.0" }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "DumpingOptions": { "Scale": 0 }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "DumpingOptions": { "DumpDepth": 1 }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "DumpingOptions": { "ImageFormat": "jpg" }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "DumpingOptions": { "BinaryFileCompressionType": "gzip" }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "DumpingOptions": { "ColorAttachmentIndex": -2 }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ { "Index": 303, "DumpingOptions": { "JsonOutputPerCommand": true } } ] } ] } ] })",
                // StateSetup
                R"({ "SchemaVersion": "1.0", "StateSetup": { "Draw": [ 266 ] } })",
                R"({ "SchemaVersion": "1.0", "StateSetup": { } })",
                R"({ "SchemaVersion": "1.0", "StateSetup": [ 266 ] })",
                // SchemaVersion: missing, wrong type or shape, the legacy major 0, and a different major than the
                // implemented
                // one
                R"({ "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": 1.0, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": 1, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": [ 1, 0 ], "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": { "Major": 1, "Minor": 0 }, "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": ".0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "v1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.0 ", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "-1.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "1.256", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "0.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "0.1", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "2.0", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                R"({ "SchemaVersion": "255.255", "QueueSubmits": [ { "Index": 315, "CommandBuffers": [ { "Index": 301, "Dispatch": [ 303 ] } ] } ] })",
                // a legacy file may not carry a SchemaVersion
                R"({ "SchemaVersion": "1.0", "BeginCommandBuffer": [ 301 ], "Dispatch": [ [ 303 ] ], "QueueSubmit": [ 315 ] })",
                // syntax error
                R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 315, )",
            };

    for (const char* text : malformed)
    {
        INFO(text);
        const auto r = Parse(text);
        REQUIRE_FALSE(r.ok);
        REQUIRE_FALSE(r.options.dumping_resources);
        REQUIRE(r.options.BeginCommandBufferQueueSubmit_Indices.empty());
        REQUIRE_FALSE(r.options.dump_resources_request.has_value());
    }
}

// Legacy requests from the CI suites converted by hand to the tree schema must lower to the same rows.

TEST_CASE("equivalence: dispatch indirect from a secondary", "[vdr-parse][equivalence]")
{
    const auto legacy = Parse(R"({ "BeginCommandBuffer": [ 1232, 1230 ], "Dispatch": [ [ 1238, 1243 ], [ ] ],
                                   "ExecuteCommands": [ [ [ ] ], [ [ 1247, 1232 ] ] ], "QueueSubmit": [ 1309, 1309 ] })");
    const auto tree =
        Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 1309, "CommandBuffers": [ { "Index": 1230,
                                   "ExecuteCommands": [ { "Index": 1247, "CommandBuffers": [ { "Index": 1232, "Dispatch": [ 1238, 1243 ] } ] } ] } ] } ] })");
    REQUIRE(legacy.ok);
    REQUIRE(tree.ok);
    RequireSameRequest(legacy.options, tree.options);
}

TEST_CASE("equivalence: transfer from a secondary", "[vdr-parse][equivalence]")
{
    const auto legacy = Parse(R"({ "BeginCommandBuffer": [ 114, 120 ], "ExecuteCommands": [ [ [ ] ], [ [ 121, 114 ] ] ],
                                   "Transfer": [ [ 116 ], [ ] ], "QueueSubmit": [ 124, 124 ] })");
    const auto tree =
        Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 124, "CommandBuffers": [ { "Index": 120,
                                   "ExecuteCommands": [ { "Index": 121, "CommandBuffers": [ { "Index": 114, "Transfer": [ 116 ] } ] } ] } ] } ] })");
    REQUIRE(legacy.ok);
    REQUIRE(tree.ok);
    RequireSameRequest(legacy.options, tree.options);
}

TEST_CASE("equivalence: dynamic rendering in secondaries over two submissions", "[vdr-parse][equivalence]")
{
    const auto legacy =
        Parse(R"({ "BeginCommandBuffer": [ 954, 940, 1258, 1244 ], "Draw": [ [ 963 ], [ ], [ 1267 ], [ ] ],
                                   "RenderPass": [ [ [ 955, 964 ] ], [ [ ] ], [ [ 1259, 1268 ] ], [ [ ] ] ],
                                   "ExecuteCommands": [ [ [ ] ], [ [ 966, 954 ] ], [ [ ] ], [ [ 1270, 1258 ] ] ],
                                   "QueueSubmit": [ 970, 970, 1274, 1274 ] })");
    const auto tree = Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [
        { "Index": 970, "CommandBuffers": [ { "Index": 940, "ExecuteCommands": [ { "Index": 966, "CommandBuffers": [
            { "Index": 954, "RenderPasses": [ [ 955, 964 ] ], "Draw": [ 963 ] } ] } ] } ] },
        { "Index": 1274, "CommandBuffers": [ { "Index": 1244, "ExecuteCommands": [ { "Index": 1270, "CommandBuffers": [
            { "Index": 1258, "RenderPasses": [ [ 1259, 1268 ] ], "Draw": [ 1267 ] } ] } ] } ] } ] })");
    REQUIRE(legacy.ok);
    REQUIRE(tree.ok);
    RequireSameRequest(legacy.options, tree.options);
}

TEST_CASE("equivalence: secondaries executed from several places with empty descriptor lists",
          "[vdr-parse][equivalence]")
{
    const auto legacy = Parse(R"({
        "BeginCommandBuffer": [ 269, 311, 206, 213, 220, 227, 234, 241, 248 ],
        "QueueSubmit": [ 425, 425, 425, 425, 425, 425, 425, 425, 425 ],
        "ExecuteCommands": [ [ [ ] ], [ [ 318, 206 ], [ 323, 213, 220, 227, 234 ], [ 328, 241 ], [ 329, 241 ], [ 334, 248 ], [ 341, 269 ] ],
                             [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ] ],
        "Draw": [ [ { "Index": 274, "Descriptors": [ ] } ], [ ], [ { "Index": 211, "Descriptors": [ ] } ],
                  [ { "Index": 218, "Descriptors": [ ] } ], [ { "Index": 225, "Descriptors": [ ] } ],
                  [ { "Index": 232, "Descriptors": [ ] } ], [ { "Index": 239, "Descriptors": [ ] } ],
                  [ { "Index": 246, "Descriptors": [ ] } ], [ { "Index": 253, "Descriptors": [ ] } ] ],
        "RenderPass": [ [ [ ] ], [ [ 317, 319 ], [ 322, 324 ], [ 327, 330 ], [ 333, 335 ], [ 338, 340, 342 ] ],
                        [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ], [ [ ] ] ] })");
    const auto tree =
        Parse(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 425, "CommandBuffers": [ { "Index": 311,
        "RenderPasses": [ [ 317, 319 ], [ 322, 324 ], [ 327, 330 ], [ 333, 335 ], [ 338, 340, 342 ] ],
        "ExecuteCommands": [
            { "Index": 318, "CommandBuffers": [ { "Index": 206, "Draw": [ { "Index": 211, "Descriptors": [ ] } ] } ] },
            { "Index": 323, "CommandBuffers": [ { "Index": 213, "Draw": [ { "Index": 218, "Descriptors": [ ] } ] },
                                                { "Index": 220, "Draw": [ { "Index": 225, "Descriptors": [ ] } ] },
                                                { "Index": 227, "Draw": [ { "Index": 232, "Descriptors": [ ] } ] },
                                                { "Index": 234, "Draw": [ { "Index": 239, "Descriptors": [ ] } ] } ] },
            { "Index": 328, "CommandBuffers": [ { "Index": 241, "Draw": [ { "Index": 246, "Descriptors": [ ] } ] } ] },
            { "Index": 329, "CommandBuffers": [ { "Index": 241, "Draw": [ { "Index": 246, "Descriptors": [ ] } ] } ] },
            { "Index": 334, "CommandBuffers": [ { "Index": 248, "Draw": [ { "Index": 253, "Descriptors": [ ] } ] } ] },
            { "Index": 341, "CommandBuffers": [ { "Index": 269, "Draw": [ { "Index": 274, "Descriptors": [ ] } ] } ] } ] } ] } ] })");
    REQUIRE(legacy.ok);
    REQUIRE(tree.ok);
    RequireSameRequest(legacy.options, tree.options);
    REQUIRE(tree.options.DrawSubresources.size() == 8);
}

TEST_CASE("equivalence: descriptor subresource range", "[vdr-parse][equivalence]")
{
    const char* descriptors = R"([ { "Set": 0, "Binding": 1, "ArrayIndex": 0,
        "SubresourceRange": { "AspectMask": "VK_IMAGE_ASPECT_COLOR_BIT", "BaseMipLevel": 1, "LevelCount": "VK_REMAINING_MIP_LEVELS",
                              "BaseArrayLayer": 1, "LayerCount": 1 } } ])";
    const auto  legacy      = Parse(std::string(R"({ "BeginCommandBuffer": [ 2525 ], "QueueSubmit": [ 2548 ],
        "Draw": [ [ { "Index": 2533, "Descriptors": )") +
                              descriptors + R"( }, { "Index": 2537 } ] ],
        "RenderPass": [ [ [ 2526, 2538 ] ] ] })");
    const auto  tree        = Parse(
        std::string(R"({ "SchemaVersion": "1.0", "QueueSubmits": [ { "Index": 2548, "CommandBuffers": [ { "Index": 2525,
        "RenderPasses": [ [ 2526, 2538 ] ], "Draw": [ { "Index": 2533, "Descriptors": )") +
        descriptors + R"( }, 2537 ] } ] } ] })");
    REQUIRE(legacy.ok);
    REQUIRE(tree.ok);
    RequireSameRequest(legacy.options, tree.options);
}

// Hidden: parses every "*.dr-args.json" below the directory named by GFXRECON_VDR_JSON_DIR, and when a
// "<name>.dr-args.json.tree.json" sibling exists (the same request written in the tree schema) requires both to lower
// to the same rows. Run with: gfxrecon_replay_test "[vdr-suite]"
TEST_CASE("every request below GFXRECON_VDR_JSON_DIR parses and matches its tree sibling", "[.][vdr-suite]")
{
    const char* dir = std::getenv("GFXRECON_VDR_JSON_DIR");
    if (dir == nullptr)
    {
        WARN("GFXRECON_VDR_JSON_DIR is not set; nothing to check");
        return;
    }

    const std::string suffix       = ".dr-args.json";
    size_t            legacy_files = 0;
    size_t            tree_files   = 0;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(dir))
    {
        const std::string name = entry.path().filename().string();
        if (!entry.is_regular_file() || name.size() < suffix.size() ||
            name.compare(name.size() - suffix.size(), suffix.size(), suffix) != 0)
        {
            continue;
        }

        INFO(entry.path().string());
        const auto legacy = ParseFile(entry.path());
        REQUIRE(legacy.ok);
        ++legacy_files;

        const std::filesystem::path tree_path = entry.path().string() + ".tree.json";
        if (std::filesystem::exists(tree_path))
        {
            const auto tree = ParseFile(tree_path);
            REQUIRE(tree.ok);
            REQUIRE(tree.options.dump_resources_request.has_value());
            RequireSameRequest(legacy.options, tree.options);
            ++tree_files;
        }
    }

    INFO("legacy files: " << legacy_files << ", with tree sibling: " << tree_files);
    REQUIRE(legacy_files > 0);
}
