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

#include "vulkan_file_optimizer.h"

#include "format/format.h"
#include "format/format_util.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{

namespace format = gfxrecon::format;

using Bytes = std::vector<uint8_t>;

constexpr format::HandleId kUsedBuffer   = 10;
constexpr format::HandleId kUnusedBuffer = 11;
constexpr format::HandleId kUnusedImage  = 12;
constexpr format::HandleId kUnusedTensor = 13;

constexpr uint64_t kResourceData = 0x0123456789abcdef;

void Append(Bytes& bytes, const void* data, size_t size)
{
    const auto* start = static_cast<const uint8_t*>(data);
    bytes.insert(bytes.end(), start, start + size);
}

// Completes the header and appends the payload that follows it.
template <typename Header>
Bytes MakeInitBlock(Header header, format::MetaDataType type, const std::vector<uint64_t>& payload)
{
    const size_t payload_size = payload.size() * sizeof(uint64_t);

    header.meta_header.block_header.type = format::BlockType::kMetaDataBlock;
    header.meta_header.block_header.size = format::GetMetaDataBlockBaseSize(header) + payload_size;
    header.meta_header.meta_data_id      = format::MakeMetaDataId(format::ApiFamilyId::ApiFamily_Vulkan, type);
    header.thread_id                     = 1;
    header.device_id                     = 1;
    header.data_size                     = sizeof(kResourceData);

    Bytes bytes;
    Append(bytes, &header, sizeof(header));
    Append(bytes, payload.data(), payload_size);
    return bytes;
}

Bytes MakeInitBuffer(format::HandleId buffer_id)
{
    format::InitBufferCommandHeader header{};
    header.buffer_id = buffer_id;
    return MakeInitBlock(header, format::MetaDataType::kInitBufferCommand, { kResourceData });
}

Bytes MakeInitImage(format::HandleId image_id)
{
    format::InitImageCommandHeader header{};
    header.image_id    = image_id;
    header.level_count = 1;
    // The size of each level comes before the data.
    return MakeInitBlock(header, format::MetaDataType::kInitImageCommand, { sizeof(kResourceData), kResourceData });
}

Bytes MakeInitTensor(format::HandleId tensor_id)
{
    format::InitTensorCommandHeader header{};
    header.tensor_id = tensor_id;
    return MakeInitBlock(header, format::MetaDataType::kInitTensorCommand, { kResourceData });
}

void WriteCapture(const std::filesystem::path& path, const std::vector<Bytes>& blocks)
{
    format::FileHeader header{};
    header.fourcc        = GFXRECON_FOURCC;
    header.major_version = GFXRECON_CURRENT_FILE_MAJOR;
    header.minor_version = GFXRECON_CURRENT_FILE_MINOR;

    std::ofstream file(path, std::ios::binary);
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    for (const auto& block : blocks)
    {
        file.write(reinterpret_cast<const char*>(block.data()), static_cast<std::streamsize>(block.size()));
    }
}

std::vector<Bytes> ReadBlocks(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary);
    const Bytes   bytes{ std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };

    std::vector<Bytes> blocks;
    size_t             offset = sizeof(format::FileHeader);
    while (offset + sizeof(format::BlockHeader) <= bytes.size())
    {
        format::BlockHeader header{};
        std::memcpy(&header, &bytes[offset], sizeof(header));

        const size_t block_size = sizeof(header) + static_cast<size_t>(header.size);
        REQUIRE(offset + block_size <= bytes.size());

        blocks.emplace_back(bytes.begin() + offset, bytes.begin() + offset + block_size);
        offset += block_size;
    }

    REQUIRE(offset == bytes.size());
    return blocks;
}

format::BlockType GetBlockType(const Bytes& block)
{
    format::BlockHeader header{};
    std::memcpy(&header, block.data(), sizeof(header));
    return header.type;
}

// Changes nothing, but an active modifier selects the modifier path of the optimizer.
class PassiveModifier : public gfxrecon::VulkanModifierBase
{
  public:
    bool CanOptimize() override { return true; }
};

} // namespace

TEST_CASE("VulkanFileOptimizer replaces each dropped init block with one annotation", "[optimize]")
{
    const bool with_modifier = GENERATE(false, true);
    CAPTURE(with_modifier);

    const auto directory = std::filesystem::temp_directory_path();
    const auto input     = directory / "gfxrecon_test_vulkan_file_optimizer_in.gfxr";
    const auto output    = directory / "gfxrecon_test_vulkan_file_optimizer_out.gfxr";

    // Used and unused blocks alternate, so a shift moves a block that is kept.
    const Bytes              used = MakeInitBuffer(kUsedBuffer);
    const std::vector<Bytes> dropped{ MakeInitBuffer(kUnusedBuffer),
                                      MakeInitImage(kUnusedImage),
                                      MakeInitTensor(kUnusedTensor) };
    const std::vector<Bytes> blocks{ used, dropped[0], used, dropped[1], used, dropped[2], used };
    WriteCapture(input, blocks);

    const std::unordered_set<format::HandleId> unreferenced_ids{ kUnusedBuffer, kUnusedImage, kUnusedTensor };
    {
        gfxrecon::VulkanFileOptimizer::Modifiers modifiers;
        if (with_modifier)
        {
            modifiers.push_back(std::make_unique<PassiveModifier>());
        }

        // The output file is closed, and so complete, once the optimizer is destroyed.
        gfxrecon::VulkanFileOptimizer optimizer(unreferenced_ids, std::move(modifiers));
        REQUIRE(optimizer.Initialize(input.string(), output.string()));
        REQUIRE(optimizer.Process());
        REQUIRE(optimizer.GetNumRemovedBlocks() == dropped.size());
    }

    const auto written = ReadBlocks(output);
    REQUIRE(written.size() == blocks.size());
    for (const size_t index : { 0u, 2u, 4u, 6u })
    {
        REQUIRE(written[index] == blocks[index]);
    }
    for (const size_t index : { 1u, 3u, 5u })
    {
        REQUIRE(GetBlockType(written[index]) == format::BlockType::kAnnotation);
    }

    std::filesystem::remove(input);
    std::filesystem::remove(output);
}
