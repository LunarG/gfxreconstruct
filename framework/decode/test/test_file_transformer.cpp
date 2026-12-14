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

#include "decode/file_transformer.h"
#include "format/format.h"
#include "format/format_util.h"

#include <nlohmann/json.hpp>

#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace
{

namespace format = gfxrecon::format;

using Bytes = std::vector<uint8_t>;

// The annotation the capture layer writes near the start of every capture file.
const char kCaptureOperation[] = "{\n"
                                 "    \"tool\": \"capture\",\n"
                                 "    \"timestamp\": \"2026-12-11T08:53:07Z\",\n"
                                 "    \"gfxrecon-version\": \"1.0.5\",\n"
                                 "    \"vulkan-version\": \"1.4.370\"\n"
                                 "}";

struct Block
{
    format::BlockType type{ format::BlockType::kUnknownBlock };
    std::string       label; // Annotation blocks only.
    std::string       data;  // Annotation blocks only.
    Bytes             bytes; // The whole block, header included.
};

void Append(Bytes& bytes, const void* data, size_t size)
{
    const auto* start = static_cast<const uint8_t*>(data);
    bytes.insert(bytes.end(), start, start + size);
}

Bytes MakeAnnotation(format::AnnotationType type, const std::string& label, const std::string& data)
{
    const format::AnnotationHeader header = format::MakeAnnotationHeader(type, label.size(), data.size());

    Bytes bytes;
    Append(bytes, &header, sizeof(header));
    Append(bytes, label.data(), label.size());
    Append(bytes, data.data(), data.size());
    return bytes;
}

// A block that is not an annotation, standing in for the calls and meta-data of a capture.
Bytes MakeMetaData(uint64_t queue_submit_index)
{
    format::CaptureStartQueueSubmitIndexCommand command{};
    command.meta_header.block_header.type = format::BlockType::kMetaDataBlock;
    command.meta_header.block_header.size = format::GetMetaDataBlockBaseSize(command);
    command.meta_header.meta_data_id      = format::MakeMetaDataId(
        format::ApiFamilyId::ApiFamily_Vulkan, format::MetaDataType::kCaptureStartQueueSubmitIndexCommand);
    command.thread_id          = 1;
    command.queue_submit_index = queue_submit_index;

    Bytes bytes;
    Append(bytes, &command, sizeof(command));
    return bytes;
}

Bytes ReadFile(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary);
    return { std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };
}

std::filesystem::path TestFile(const char* name)
{
    return std::filesystem::temp_directory_path() / (std::string("gfxrecon_test_file_transformer_") + name);
}

void WriteCapture(const std::filesystem::path& path, const std::vector<Bytes>& blocks)
{
    format::FileHeader header{};
    header.fourcc        = GFXRECON_FOURCC;
    header.major_version = GFXRECON_CURRENT_FILE_MAJOR;
    header.minor_version = GFXRECON_CURRENT_FILE_MINOR;
    header.num_options   = 0;

    std::ofstream file(path, std::ios::binary);
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    for (const auto& block : blocks)
    {
        file.write(reinterpret_cast<const char*>(block.data()), static_cast<std::streamsize>(block.size()));
    }
}

std::vector<Block> ReadBlocks(const std::filesystem::path& path)
{
    const Bytes        file = ReadFile(path);
    std::vector<Block> blocks;

    size_t offset = sizeof(format::FileHeader);
    while (offset + sizeof(format::BlockHeader) <= file.size())
    {
        format::BlockHeader header{};
        std::memcpy(&header, &file[offset], sizeof(header));

        const size_t block_size = sizeof(header) + static_cast<size_t>(header.size);
        REQUIRE(offset + block_size <= file.size());

        Block block;
        block.type = header.type;
        block.bytes.assign(file.begin() + offset, file.begin() + offset + block_size);

        if (header.type == format::BlockType::kAnnotation)
        {
            format::AnnotationHeader annotation{};
            std::memcpy(&annotation, block.bytes.data(), sizeof(annotation));

            const char* label = reinterpret_cast<const char*>(block.bytes.data()) + sizeof(annotation);
            block.label.assign(label, annotation.label_length);
            block.data.assign(label + annotation.label_length, static_cast<size_t>(annotation.data_length));
        }

        blocks.push_back(std::move(block));
        offset += block_size;
    }

    REQUIRE(offset == file.size());
    return blocks;
}

void Transform(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& tool)
{
    // The output file is closed, and so complete, once the transformer is destroyed.
    gfxrecon::decode::FileTransformer transformer;
    REQUIRE(transformer.Initialize(input.string(), output.string(), tool));
    REQUIRE(transformer.Process());
}

std::vector<std::string> Keys(const nlohmann::ordered_json& object)
{
    std::vector<std::string> keys;
    for (const auto& item : object.items())
    {
        keys.push_back(item.key());
    }
    return keys;
}

// Stores a value in the operation annotation, the way a tool records data without adding a block.
class AnnotatingTransformer : public gfxrecon::decode::FileTransformer
{
  public:
    uint32_t edit_count{ 0 };

  protected:
    bool EditOperationAnnotation(nlohmann::ordered_json& operation) override
    {
        ++edit_count;
        operation["note"] = "edited";
        return true;
    }
};

// Returns how many operation annotations the transformer was offered.
uint32_t
TransformAndAnnotate(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& tool)
{
    // The output file is closed, and so complete, once the transformer is destroyed.
    AnnotatingTransformer transformer;
    REQUIRE(transformer.Initialize(input.string(), output.string(), tool));
    REQUIRE(transformer.Process());
    return transformer.edit_count;
}

} // namespace

TEST_CASE("FileTransformer records the tool in the operation annotation and keeps every block index",
          "[file_transformer]")
{
    const auto input  = TestFile("merge_in.gfxr");
    const auto once   = TestFile("merge_once.gfxr");
    const auto twice  = TestFile("merge_twice.gfxr");
    const auto blocks = std::vector<Bytes>{ MakeMetaData(1),
                                            MakeAnnotation(format::kJson, "operation", kCaptureOperation),
                                            MakeMetaData(2),
                                            MakeAnnotation(format::kText, "note", "text"),
                                            MakeMetaData(3) };
    WriteCapture(input, blocks);

    Transform(input, once, "optimize");
    Transform(once, twice, "compress");

    for (const auto& output : { once, twice })
    {
        const auto written = ReadBlocks(output);
        REQUIRE(written.size() == blocks.size());

        // Only the operation annotation is rewritten.
        for (const size_t index : { 0u, 2u, 3u, 4u })
        {
            REQUIRE(written[index].bytes == blocks[index]);
        }
        REQUIRE(written[1].type == format::BlockType::kAnnotation);
        REQUIRE(written[1].label == format::kAnnotationLabelOperation);
    }

    const auto operation = nlohmann::ordered_json::parse(ReadBlocks(twice)[1].data);
    REQUIRE(Keys(operation) ==
            std::vector<std::string>{ "tool", "timestamp", "gfxrecon-version", "vulkan-version", "transformations" });

    // What the capture layer wrote is left as it was. Readers take the frame marker support of the file from the
    // version here, so it must stay the version of the layer that captured it.
    REQUIRE(operation["tool"] == "capture");
    REQUIRE(operation["gfxrecon-version"] == "1.0.5");

    const auto& history = operation[format::kOperationAnnotationTransformations];
    REQUIRE(history.size() == 2);
    REQUIRE(history[0]["tool"] == "optimize");
    REQUIRE(history[0]["input"] == input.string());
    REQUIRE(history[0]["output"] == once.string());
    REQUIRE(history[0].contains("version"));
    REQUIRE(history[0].contains("timestamp"));
    REQUIRE(history[1]["tool"] == "compress");
    REQUIRE(history[1]["input"] == once.string());
    REQUIRE(history[1]["output"] == twice.string());

    for (const auto& file : { input, once, twice })
    {
        std::filesystem::remove(file);
    }
}

TEST_CASE("FileTransformer appends the record when no operation annotation can hold it", "[file_transformer]")
{
    const auto input  = TestFile("append_in.gfxr");
    const auto output = TestFile("append_out.gfxr");

    // The second set has an operation annotation, but one where the history key is already taken.
    const std::vector<std::vector<Bytes>> inputs = {
        { MakeMetaData(1), MakeAnnotation(format::kText, "note", "text"), MakeMetaData(2) },
        { MakeMetaData(1),
          MakeAnnotation(format::kJson, "operation", "{\"tool\": \"capture\", \"transformations\": \"none\"}"),
          MakeMetaData(2) }
    };

    for (const auto& blocks : inputs)
    {
        WriteCapture(input, blocks);
        Transform(input, output, "optimize");

        const auto written = ReadBlocks(output);
        REQUIRE(written.size() == blocks.size() + 1);
        for (size_t index = 0; index < blocks.size(); ++index)
        {
            REQUIRE(written[index].bytes == blocks[index]);
        }

        const auto& record = written.back();
        REQUIRE(record.type == format::BlockType::kAnnotation);
        REQUIRE(record.label == format::kAnnotationLabelTransformer);
        REQUIRE(nlohmann::json::parse(record.data)["tool"] == "optimize");
    }

    std::filesystem::remove(input);
    std::filesystem::remove(output);
}

TEST_CASE("FileTransformer lets a derived class edit the operation annotation and keeps every block index",
          "[file_transformer]")
{
    const auto input  = TestFile("edit_in.gfxr");
    const auto output = TestFile("edit_out.gfxr");
    const auto blocks = std::vector<Bytes>{ MakeMetaData(1),
                                            MakeAnnotation(format::kJson, "operation", kCaptureOperation),
                                            MakeMetaData(2),
                                            MakeAnnotation(format::kText, "note", "text"),
                                            MakeMetaData(3) };
    WriteCapture(input, blocks);

    // The edit is written with or without a transformation record next to it.
    const std::string tool = GENERATE(std::string("optimize"), std::string());

    REQUIRE(TransformAndAnnotate(input, output, tool) == 1);

    const auto written = ReadBlocks(output);
    REQUIRE(written.size() == blocks.size());
    for (const size_t index : { 0u, 2u, 3u, 4u })
    {
        REQUIRE(written[index].bytes == blocks[index]);
    }
    REQUIRE(written[1].type == format::BlockType::kAnnotation);
    REQUIRE(written[1].label == format::kAnnotationLabelOperation);

    const auto operation = nlohmann::ordered_json::parse(written[1].data);
    REQUIRE(operation["tool"] == "capture");
    REQUIRE(operation["note"] == "edited");
    REQUIRE(operation.contains(format::kOperationAnnotationTransformations) == !tool.empty());

    std::filesystem::remove(input);
    std::filesystem::remove(output);
}

TEST_CASE("FileTransformer offers a derived class nothing when the file has no operation annotation",
          "[file_transformer]")
{
    const auto input  = TestFile("no_edit_in.gfxr");
    const auto output = TestFile("no_edit_out.gfxr");

    // The second set has an operation annotation, but one that is not a JSON object.
    const std::vector<std::vector<Bytes>> inputs = {
        { MakeMetaData(1), MakeAnnotation(format::kText, "note", "text"), MakeMetaData(2) },
        { MakeMetaData(1), MakeAnnotation(format::kJson, "operation", "[\"capture\"]"), MakeMetaData(2) }
    };

    for (const auto& blocks : inputs)
    {
        WriteCapture(input, blocks);

        REQUIRE(TransformAndAnnotate(input, output, "") == 0);
        REQUIRE(ReadFile(output) == ReadFile(input));
    }

    std::filesystem::remove(input);
    std::filesystem::remove(output);
}

TEST_CASE("FileTransformer without a tool name copies the file unchanged", "[file_transformer]")
{
    const auto input  = TestFile("copy_in.gfxr");
    const auto output = TestFile("copy_out.gfxr");

    WriteCapture(input,
                 { MakeMetaData(1), MakeAnnotation(format::kJson, "operation", kCaptureOperation), MakeMetaData(2) });
    Transform(input, output, "");

    REQUIRE(ReadFile(output) == ReadFile(input));

    std::filesystem::remove(input);
    std::filesystem::remove(output);
}
