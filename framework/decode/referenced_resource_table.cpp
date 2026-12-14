/*
** Copyright (c) 2020 LunarG, Inc.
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

#include "decode/referenced_resource_table.h"

#include <ranges>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

void ReferencedResourceTable::AddResource(format::HandleId resource_id)
{
    if (resource_id != format::kNullHandleId)
    {
        resources_.emplace(resource_id, std::make_shared<ResourceInfo>());
    }
}

void ReferencedResourceTable::AddResource(format::HandleId parent_id, format::HandleId resource_id, bool add_children)
{
    if (parent_id != format::kNullHandleId && resource_id != format::kNullHandleId)
    {
        auto parent_entry = resources_.find(parent_id);

        if (parent_entry != resources_.end())
        {
            auto& parent_info = parent_entry->second;
            GFXRECON_ASSERT(parent_info != nullptr);

            auto resource_entry = resources_.find(resource_id);
            if (resource_entry == resources_.end())
            {
                // The resource is not in the table, so add it to both the table and to the parent's child list.
                auto resource_info = std::make_shared<ResourceInfo>();

                parent_info->child_infos.emplace(resource_id, resource_info);
                resources_.emplace(resource_id, resource_info);
            }
            else
            {
                // The resource has already been added to the table, but has multiple parent objects (e.g. a framebuffer
                // is created from multiple image views), so we add it to the parent's child list.
                parent_info->child_infos.emplace(resource_id, resource_entry->second);

                if (add_children)
                {
                    for (const auto& [child_id, child_info] : resource_entry->second->child_infos)
                    {
                        parent_info->child_infos.emplace(child_id, child_info);
                    }
                }
            }
        }
    }
}

void ReferencedResourceTable::AddResource(size_t                  parent_id_count,
                                          const format::HandleId* parent_ids,
                                          format::HandleId        resource_id)
{
    if (parent_ids != nullptr && resource_id != format::kNullHandleId)
    {
        for (size_t i = 0; i < parent_id_count; ++i)
        {
            AddResource(parent_ids[i], resource_id);
        }
    }
}

void ReferencedResourceTable::AddResourceToContainer(format::HandleId container_id,
                                                     format::HandleId resource_id,
                                                     uint32_t         binding,
                                                     uint32_t         element)
{
    if ((container_id != format::kNullHandleId) && (resource_id != format::kNullHandleId))
    {
        auto container_entry = containers_.find(container_id);
        if (container_entry != containers_.end())
        {
            auto& container_info = container_entry->second;
            auto  resource_entry = resources_.find(resource_id);

            if (resource_entry != resources_.end())
            {
                auto& resource_info = resource_entry->second;
                GFXRECON_ASSERT(container_info != nullptr && resource_info != nullptr);

                container_info->resource_infos.emplace(resource_id, resource_info);
                container_info->resource_bindings[binding].insert(std::make_pair(element, resource_id));
            }
        }
    }
}

void ReferencedResourceTable::AddResourceToUser(format::HandleId user_id, format::HandleId resource_id)
{
    if (user_id != format::kNullHandleId && resource_id != format::kNullHandleId)
    {
        if (auto user_entry = users_.find(user_id); user_entry != users_.end())
        {
            auto& user_info      = user_entry->second;
            auto  resource_entry = resources_.find(resource_id);

            if (resource_entry != resources_.end())
            {
                auto& resource_info = resource_entry->second;
                GFXRECON_ASSERT(user_info != nullptr && resource_info != nullptr);

                // add actual resource
                user_info->resource_infos.emplace(resource_id, resource_info);

                // add potential child resources
                for (const auto& [child_resource_id, child_resource_info] : resource_info->child_infos)
                {
                    user_info->resource_infos.emplace(child_resource_id, child_resource_info);
                }

                // A user that has already been submitted keeps all of its recorded blocks in the optimized file,
                // even if the current recording is never submitted, so the resource must be treated as referenced.
                if (user_info->used)
                {
                    MarkResourceUsed(resource_info.get());
                }
            }
        }
    }
}

void ReferencedResourceTable::AddContainerToUser(format::HandleId user_id, format::HandleId container_id)
{
    if (user_id != format::kNullHandleId && container_id != format::kNullHandleId)
    {
        auto user_entry = users_.find(user_id);
        if (user_entry != users_.end())
        {
            auto& user_info       = user_entry->second;
            auto  container_entry = containers_.find(container_id);

            if (container_entry != containers_.end())
            {
                auto& container_info = container_entry->second;
                GFXRECON_ASSERT((user_info != nullptr) && (container_info != nullptr));

                user_info->container_infos.emplace(container_id, container_info);
            }
        }
    }
}

void ReferencedResourceTable::AddUserToUser(format::HandleId user_id, format::HandleId child_user_id)
{
    if (user_id != format::kNullHandleId && child_user_id != format::kNullHandleId)
    {
        if (auto user_entry = users_.find(user_id); user_entry != users_.end())
        {
            auto& user_info = user_entry->second;

            if (auto child_user_entry = users_.find(child_user_id); child_user_entry != users_.end())
            {
                const auto& child_user_info = child_user_entry->second;
                GFXRECON_ASSERT(user_info != nullptr && child_user_info != nullptr);

                user_info->child_infos.emplace(child_user_id, child_user_info);

                // Copy resource and container info from source user to destination user.
                for (auto& source_resource_info : child_user_info->resource_infos)
                {
                    if (!source_resource_info.second.expired())
                    {
                        user_info->resource_infos.insert(source_resource_info);
                    }
                }

                for (auto& source_container_info : child_user_info->container_infos)
                {
                    if (!source_container_info.second.expired())
                    {
                        user_info->container_infos.insert(source_container_info);
                    }
                }

                // An already-submitted user keeps all of its recorded blocks, including this execute-commands
                // block, so the child user's recording must be treated as submitted as well.
                if (user_info->used)
                {
                    ProcessUserSubmission(child_user_id);
                }
            }
        }
    }
}

void ReferencedResourceTable::AddContainer(format::HandleId pool_id, format::HandleId container_id)
{
    if (pool_id != format::kNullHandleId && container_id != format::kNullHandleId)
    {
        auto container_info     = std::make_shared<ResourceContainerInfo>();
        container_info->pool_id = pool_id;
        containers_.emplace(container_id, std::move(container_info));
        container_pool_handles_[pool_id].insert(container_id);
    }
}

void ReferencedResourceTable::AddUser(format::HandleId pool_id, format::HandleId user_id)
{
    if (pool_id != format::kNullHandleId && user_id != format::kNullHandleId)
    {
        auto user_info     = std::make_shared<ResourceUserInfo>();
        user_info->pool_id = pool_id;
        users_.emplace(user_id, std::move(user_info));
        user_pool_handles_[pool_id].insert(user_id);
    }
}

void ReferencedResourceTable::RemoveContainer(format::HandleId container_id)
{
    if (container_id != format::kNullHandleId)
    {
        auto container_entry = containers_.find(container_id);
        if (container_entry != containers_.end())
        {
            auto& container_info = container_entry->second;
            GFXRECON_ASSERT(container_info != nullptr);

            container_pool_handles_[container_info->pool_id].erase(container_id);
            containers_.erase(container_entry);
        }
    }
}

void ReferencedResourceTable::RemoveUser(format::HandleId user_id)
{
    if (user_id != format::kNullHandleId)
    {
        auto user_entry = users_.find(user_id);
        if (user_entry != users_.end())
        {
            auto& user_info = user_entry->second;
            GFXRECON_ASSERT(user_info != nullptr);

            user_pool_handles_[user_info->pool_id].erase(user_id);

            // NOTE: the user entry is intentionally kept in the table.  Handle ids are never reused within a capture,
            // and the blocks recorded into a destroyed user remain in the capture file, so the user must still be
            // classified by GetReferencedHandleIds: either as unreferenced (never submitted), so that its recorded
            // blocks are removed together with the creation calls of resources only it references, or as referenced
            // (submitted), so that the resources it references stay alive.
        }
    }
}

void ReferencedResourceTable::ResetContainer(format::HandleId container_id)
{
    if (container_id != format::kNullHandleId)
    {
        auto container_entry = containers_.find(container_id);
        if (container_entry != containers_.end())
        {
            auto& container_info = container_entry->second;
            GFXRECON_ASSERT(container_info != nullptr);

            container_info->resource_infos.clear();
            container_info->resource_bindings.clear();
        }
    }
}

void ReferencedResourceTable::ResetUser(format::HandleId user_id)
{
    if (user_id != format::kNullHandleId)
    {
        if (auto user_entry = users_.find(user_id); user_entry != users_.end())
        {
            const auto& user_info = user_entry->second;
            GFXRECON_ASSERT(user_info != nullptr);

            // NOTE: we void clearing resources here. this is required for correctness under certain conditions
            // see: gfxreconstruct/issues/2744

            user_info->container_infos.clear();
        }
    }
}

void ReferencedResourceTable::ResetContainers(format::HandleId pool_id)
{
    if (pool_id != format::kNullHandleId)
    {
        auto& container_ids = container_pool_handles_[pool_id];
        for (auto container_id : container_ids)
        {
            ResetContainer(container_id);
        }
    }
}

void ReferencedResourceTable::ResetUsers(format::HandleId pool_id)
{
    if (pool_id != format::kNullHandleId)
    {
        auto& user_ids = user_pool_handles_[pool_id];
        for (auto user_id : user_ids)
        {
            ResetUser(user_id);
        }
    }
}

void ReferencedResourceTable::ClearContainers(format::HandleId pool_id)
{
    if (pool_id != format::kNullHandleId)
    {
        auto& container_ids = container_pool_handles_[pool_id];
        for (auto container_id : container_ids)
        {
            containers_.erase(container_id);
        }

        container_ids.clear();
    }
}

void ReferencedResourceTable::ClearUsers(format::HandleId pool_id)
{
    if (pool_id != format::kNullHandleId)
    {
        // NOTE: the user entries are intentionally kept in the table so they can still be classified by
        // GetReferencedHandleIds; see RemoveUser.
        user_pool_handles_[pool_id].clear();
    }
}

void ReferencedResourceTable::CopyContainerEntry(format::HandleId source_container_id,
                                                 uint32_t         source_binding,
                                                 uint32_t         source_element,
                                                 format::HandleId destination_container_id,
                                                 uint32_t         destination_binding,
                                                 uint32_t         destination_element)
{
    if (source_container_id != format::kNullHandleId)
    {
        const auto container_entry = containers_.find(source_container_id);
        if (container_entry != containers_.end())
        {
            const auto& container_info = container_entry->second;
            const auto  binding_entry  = container_info->resource_bindings.find(source_binding);
            if (binding_entry != container_info->resource_bindings.end())
            {
                const auto& binding_elements = binding_entry->second;
                const auto  element_entry    = binding_elements.find(source_element);
                if (element_entry != binding_elements.end())
                {
                    AddResourceToContainer(
                        destination_container_id, element_entry->second, destination_binding, destination_element);
                }
            }
        }
    }
}

void ReferencedResourceTable::ProcessUserSubmission(format::HandleId user_id)
{
    std::unordered_set<format::HandleId> processed_users;
    ProcessUserSubmission(user_id, processed_users);
}

void ReferencedResourceTable::ProcessUserSubmission(format::HandleId                      user_id,
                                                    std::unordered_set<format::HandleId>& processed_users)
{
    if ((user_id != format::kNullHandleId) && processed_users.insert(user_id).second)
    {
        if (auto user_entry = users_.find(user_id); user_entry != users_.end())
        {
            auto& user_info = user_entry->second;
            GFXRECON_ASSERT(user_info != nullptr);

            // set command-buffer as submitted
            user_info->used = true;

            for (auto& resource_info : user_info->resource_infos)
            {
                // attempt to lock a std::weak_ptr
                if (auto resource_info_ptr = resource_info.second.lock())
                {
                    MarkResourceUsed(resource_info_ptr.get());
                }
            }

            for (auto& container_info : user_info->container_infos)
            {
                // attempt to lock a std::weak_ptr
                if (auto container_info_ptr = container_info.second.lock())
                {
                    for (auto& resource_info : container_info_ptr->resource_infos)
                    {
                        // attempt to lock a std::weak_ptr
                        if (auto resource_info_ptr = resource_info.second.lock())
                        {
                            MarkResourceUsed(resource_info_ptr.get());
                        }
                    }
                }
            }

            // Child users (secondary command buffers) are submitted along with this user, so process them
            // recursively; this also marks resources that were recorded into a child but never copied here.
            for (const auto& child_user_id : user_info->child_infos | std::views::keys)
            {
                ProcessUserSubmission(child_user_id, processed_users);
            }
        }
    }
}

void ReferencedResourceTable::MarkResourceUsed(ResourceInfo* resource_info)
{
    GFXRECON_ASSERT(resource_info != nullptr);

    resource_info->used = true;

    for (auto& child_info_weak : resource_info->child_infos | std::views::values)
    {
        // attempt to lock a std::weak_ptr
        if (auto child_info_ptr = child_info_weak.lock())
        {
            child_info_ptr->used = true;
        }
    }
}

void ReferencedResourceTable::GetReferencedHandleIds(std::unordered_set<format::HandleId>* referenced_ids,
                                                     std::unordered_set<format::HandleId>* unreferenced_ids) const
{
    for (auto& [handle_id, user_entry] : users_)
    {
        if (!user_entry->used && unreferenced_ids != nullptr)
        {
            unreferenced_ids->insert(handle_id);
        }
    }

    // A resource is referenced if it is used, directly or through a child, or if it descends from a used resource.
    std::vector<std::pair<format::HandleId, const ResourceInfo*>> pending;
    for (const auto& [handle_id, resource_info] : resources_)
    {
        if (IsUsed(resource_info.get()))
        {
            pending.emplace_back(handle_id, resource_info.get());
        }
    }

    std::unordered_set<format::HandleId> referenced;
    while (!pending.empty())
    {
        const auto [handle_id, resource_info] = pending.back();
        pending.pop_back();

        if (referenced.insert(handle_id).second && resource_info != nullptr)
        {
            for (const auto& [child_id, child_info] : resource_info->child_infos)
            {
                // The table owns every resource, so the pointer outlives the lock.
                pending.emplace_back(child_id, child_info.lock().get());
            }
        }
    }

    if (referenced_ids != nullptr)
    {
        referenced_ids->insert(referenced.begin(), referenced.end());
    }

    if (unreferenced_ids != nullptr)
    {
        for (const auto& handle_id : resources_ | std::views::keys)
        {
            if (!referenced.contains(handle_id))
            {
                unreferenced_ids->insert(handle_id);
            }
        }
    }
}

bool ReferencedResourceTable::IsUsed(const ResourceInfo* resource_info) const
{
    GFXRECON_ASSERT(resource_info != nullptr);

    if (resource_info->used)
    {
        return true;
    }

    // If the resource was not used directly, check to see if it was used indirectly through a child.
    for (const auto& child_info : resource_info->child_infos | std::views::values)
    {
        // attempt to lock a std::weak_ptr
        if (const auto child_info_ptr = child_info.lock())
        {
            if (IsUsed(child_info_ptr.get()))
            {
                return true;
            }
        }
    }
    return false;
}

void ReferencedResourceTable::MarkResourceAsUsed(format::HandleId resource)
{
    auto resource_entry = resources_.find(resource);
    if (resource_entry != resources_.end())
    {
        resource_entry->second->used = true;
    }
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
