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

#include "decode/vulkan_resource_aliasing_groups.h"

#include "util/logging.h"
#include "util/platform.h"

#include "nlohmann/json.hpp"

#include <algorithm>
#include <cinttypes>
#include <utility>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

static constexpr char kBase64Alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static std::string Base64Encode(const std::vector<uint8_t>& bytes)
{
    std::string text;
    text.reserve(((bytes.size() + 2) / 3) * 4);

    for (size_t offset = 0; offset < bytes.size(); offset += 3)
    {
        const size_t count = std::min<size_t>(3, bytes.size() - offset);

        uint32_t chunk = static_cast<uint32_t>(bytes[offset]) << 16;
        if (count > 1)
        {
            chunk |= static_cast<uint32_t>(bytes[offset + 1]) << 8;
        }
        if (count > 2)
        {
            chunk |= static_cast<uint32_t>(bytes[offset + 2]);
        }

        text.push_back(kBase64Alphabet[(chunk >> 18) & 0x3f]);
        text.push_back(kBase64Alphabet[(chunk >> 12) & 0x3f]);
        text.push_back((count > 1) ? kBase64Alphabet[(chunk >> 6) & 0x3f] : '=');
        text.push_back((count > 2) ? kBase64Alphabet[chunk & 0x3f] : '=');
    }

    return text;
}

// The value of one base64 character, or a negative number for a character outside the alphabet.
static int32_t Base64Value(char character)
{
    if ((character >= 'A') && (character <= 'Z'))
    {
        return character - 'A';
    }
    if ((character >= 'a') && (character <= 'z'))
    {
        return character - 'a' + 26;
    }
    if ((character >= '0') && (character <= '9'))
    {
        return character - '0' + 52;
    }
    if (character == '+')
    {
        return 62;
    }
    if (character == '/')
    {
        return 63;
    }
    return -1;
}

static bool Base64Decode(const std::string& text, std::vector<uint8_t>& bytes)
{
    bytes.clear();

    if ((text.size() % 4) != 0)
    {
        return false;
    }

    bytes.reserve((text.size() / 4) * 3);

    for (size_t offset = 0; offset < text.size(); offset += 4)
    {
        uint32_t chunk   = 0;
        size_t   padding = 0;

        for (size_t index = 0; index < 4; ++index)
        {
            const char character = text[offset + index];
            int32_t    value     = 0;

            if (character == '=')
            {
                // Padding takes at most the last two characters of the last group.
                if (((offset + 4) != text.size()) || (index < 2))
                {
                    return false;
                }
                ++padding;
            }
            else
            {
                value = Base64Value(character);
                if ((value < 0) || (padding != 0))
                {
                    return false;
                }
            }

            chunk = (chunk << 6) | static_cast<uint32_t>(value);
        }

        bytes.push_back(static_cast<uint8_t>((chunk >> 16) & 0xff));
        if (padding < 2)
        {
            bytes.push_back(static_cast<uint8_t>((chunk >> 8) & 0xff));
        }
        if (padding < 1)
        {
            bytes.push_back(static_cast<uint8_t>(chunk & 0xff));
        }
    }

    return true;
}

// Whether the bytes are one complete resource aliasing groups meta-data block, and for which device.
static bool IsResourceAliasingGroupsBlock(const std::vector<uint8_t>& block, format::HandleId& device_id)
{
    format::ResourceAliasingGroupsCommandHeader header{};
    if (block.size() < sizeof(header))
    {
        return false;
    }
    util::platform::MemoryCopy(&header, sizeof(header), block.data(), sizeof(header));

    device_id = header.device_id;

    return (header.meta_header.block_header.type == format::BlockType::kMetaDataBlock) &&
           (header.meta_header.block_header.size == (block.size() - sizeof(format::BlockHeader))) &&
           (header.meta_header.meta_data_id ==
            format::MakeMetaDataId(format::ApiFamilyId::ApiFamily_Vulkan,
                                   format::MetaDataType::kResourceAliasingGroupsCommand));
}

bool DecodeResourceAliasingGroups(const uint8_t*                      parameter_buffer,
                                  size_t                              buffer_size,
                                  format::HandleId*                   device_id,
                                  std::vector<ResourceAliasingGroup>* groups)
{
    GFXRECON_ASSERT((parameter_buffer != nullptr) && (device_id != nullptr) && (groups != nullptr));

    size_t offset = 0;

    auto read = [&](void* destination, size_t size) {
        if ((buffer_size - offset) < size)
        {
            return false;
        }
        util::platform::MemoryCopy(destination, size, parameter_buffer + offset, size);
        offset += size;
        return true;
    };

    format::ResourceAliasingGroupsCommandHeader header{};
    if (!read(&header.thread_id, sizeof(header.thread_id)) || !read(&header.device_id, sizeof(header.device_id)) ||
        !read(&header.layout_version, sizeof(header.layout_version)) ||
        !read(&header.group_count, sizeof(header.group_count)))
    {
        GFXRECON_LOG_WARNING("Ignoring a truncated resource aliasing groups meta-data block.");
        return false;
    }

    if (header.layout_version != format::kResourceAliasingGroupsLayoutVersion)
    {
        GFXRECON_LOG_WARNING("Ignoring a resource aliasing groups meta-data block with layout version %u, this "
                             "build reads version %u.",
                             header.layout_version,
                             format::kResourceAliasingGroupsLayoutVersion);
        return false;
    }

    *device_id = header.device_id;

    // reserve from what the block can actually hold, not from a count a corrupt block controls
    groups->clear();
    groups->reserve(
        std::min<size_t>(header.group_count, (buffer_size - offset) / sizeof(format::ResourceAliasingGroupHeader)));

    for (uint32_t group_index = 0; group_index < header.group_count; ++group_index)
    {
        format::ResourceAliasingGroupHeader group_header{};
        if (!read(&group_header, sizeof(group_header)))
        {
            GFXRECON_LOG_WARNING("Ignoring a truncated resource aliasing groups meta-data block.");
            return false;
        }

        ResourceAliasingGroup group;
        group.memory_id = group_header.memory_id;
        group.group_id  = group_header.group_id;
        group.members.reserve(std::min<size_t>(group_header.member_count,
                                               (buffer_size - offset) / sizeof(format::ResourceAliasingMemberHeader)));

        for (uint32_t member_index = 0; member_index < group_header.member_count; ++member_index)
        {
            format::ResourceAliasingMemberHeader member_header{};
            if (!read(&member_header, sizeof(member_header)))
            {
                GFXRECON_LOG_WARNING("Ignoring a truncated resource aliasing groups meta-data block.");
                return false;
            }

            ResourceAliasingMember member;
            member.resource_id = member_header.resource_id;
            member.bind_offset = member_header.bind_offset;

            switch (static_cast<format::ResourceAliasingResourceType>(member_header.resource_type))
            {
                case format::ResourceAliasingResourceType::kBuffer:
                    member.create_info.emplace<StructPointerDecoder<Decoded_VkBufferCreateInfo>>();
                    break;
                case format::ResourceAliasingResourceType::kImage:
                    member.create_info.emplace<StructPointerDecoder<Decoded_VkImageCreateInfo>>();
                    break;
                case format::ResourceAliasingResourceType::kTensor:
                    member.create_info.emplace<StructPointerDecoder<Decoded_VkTensorCreateInfoARM>>();
                    break;
                default:
                    GFXRECON_LOG_WARNING("Ignoring a resource aliasing groups meta-data block with unknown resource "
                                         "type %u for resource %" PRIu64 ".",
                                         member_header.resource_type,
                                         member_header.resource_id);
                    return false;
            }

            bool has_create_info = false;

            for (uint32_t property_index = 0; property_index < member_header.property_count; ++property_index)
            {
                format::ResourceAliasingPropertyHeader property_header{};
                if (!read(&property_header, sizeof(property_header)) ||
                    ((buffer_size - offset) < property_header.property_size))
                {
                    GFXRECON_LOG_WARNING("Ignoring a truncated resource aliasing groups meta-data block.");
                    return false;
                }

                if (static_cast<format::ResourceAliasingPropertyId>(property_header.property_id) ==
                    format::ResourceAliasingPropertyId::kCreateInfo)
                {
                    const size_t decoded_size = std::visit(
                        [&](auto& create_info_decoder) {
                            return create_info_decoder.Decode(parameter_buffer + offset, property_header.property_size);
                        },
                        member.create_info);

                    if (decoded_size != property_header.property_size)
                    {
                        GFXRECON_LOG_WARNING("Ignoring a resource aliasing groups meta-data block whose create-info "
                                             "for resource %" PRIu64 " decoded %" PRIuPTR " of %u bytes.",
                                             member_header.resource_id,
                                             decoded_size,
                                             property_header.property_size);
                        return false;
                    }
                    has_create_info = true;
                }
                // An unknown property is skipped by its length, which is what lets a reader of this layout
                // version read a block that carries properties added later.

                offset += property_header.property_size;
            }

            if (!has_create_info)
            {
                GFXRECON_LOG_WARNING("Ignoring a resource aliasing groups meta-data block with no create-info for "
                                     "resource %" PRIu64 ".",
                                     member_header.resource_id);
                return false;
            }

            group.members.emplace_back(std::move(member));
        }

        groups->emplace_back(std::move(group));
    }

    return true;
}

void WriteResourceAliasingGroupsAnnotation(nlohmann::ordered_json&                  operation,
                                           const std::vector<std::vector<uint8_t>>& blocks)
{
    if (!operation.is_object())
    {
        return;
    }

    if (blocks.empty())
    {
        operation.erase(format::kOperationAnnotationResourceAliasingGroups);
        return;
    }

    auto encoded_blocks = nlohmann::ordered_json::array();
    for (const auto& block : blocks)
    {
        encoded_blocks.push_back(Base64Encode(block));
    }
    operation[format::kOperationAnnotationResourceAliasingGroups] = std::move(encoded_blocks);
}

ResourceAliasingGroupsPayloads ReadResourceAliasingGroupsAnnotation(const std::string& annotation)
{
    ResourceAliasingGroupsPayloads payloads;

    const auto operation = nlohmann::json::parse(annotation, nullptr, false);
    if (!operation.is_object())
    {
        return payloads;
    }

    const auto entry = operation.find(format::kOperationAnnotationResourceAliasingGroups);
    if (entry == operation.end())
    {
        return payloads;
    }

    if (!entry->is_array())
    {
        GFXRECON_LOG_WARNING("Ignoring the resource aliasing groups of the operation annotation, which are not a "
                             "list of blocks.");
        return payloads;
    }

    for (const auto& encoded_block : *entry)
    {
        std::vector<uint8_t> block;
        format::HandleId     device_id = format::kNullHandleId;

        if (!encoded_block.is_string() || !Base64Decode(encoded_block.get_ref<const std::string&>(), block) ||
            !IsResourceAliasingGroupsBlock(block, device_id))
        {
            GFXRECON_LOG_WARNING("Ignoring an entry of the operation annotation that is not a resource aliasing "
                                 "groups meta-data block.");
            continue;
        }

        // The decoder takes the block without its MetaDataHeader.
        const auto payload_start = block.begin() + sizeof(format::MetaDataHeader);
        if (!payloads.try_emplace(device_id, payload_start, block.end()).second)
        {
            GFXRECON_LOG_WARNING("Ignoring a second resource aliasing groups block for device %" PRIu64
                                 " in the operation annotation.",
                                 device_id);
        }
    }

    return payloads;
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
