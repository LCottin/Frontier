#ifndef __RESOURCE_BINDING_HPP__
#define __RESOURCE_BINDING_HPP__

#include <algorithm>
#include <cstdint>

#include <godot_cpp/variant/dictionary.hpp>

#include "CommandSystem.hpp"
#include "GodotBinding.hpp"
#include "ResourceSystem.hpp"


namespace frontier::rendering::gui::binding
{
    namespace resource_keys
    {
        inline constexpr const char *ID       = "id";
        inline constexpr const char *NAME     = "name";
        inline constexpr const char *QUANTITY = "quantity";
    }

    inline godot::Dictionary toVariant(const core::resource::ResourceStack &stack)
    {
        godot::Dictionary entry;

        setEntry(entry, resource_keys::ID,       toGodotInt(stack.resource));
        setEntry(entry, resource_keys::NAME,     toGodotString(
            core::resource::getResourceInfo(stack.resource).name));
        setEntry(entry, resource_keys::QUANTITY, toGodotInt(stack.quantity));

        return entry;
    }

    /* From GDScript: a negative quantity means "all" */
    inline core::resource::quantity_t toQuantity(const std::int64_t quantity)
    {
        constexpr auto all = core::command_system::QUANTITY_ALL;

        if (quantity < 0)
        {
            return all;
        }

        return static_cast<core::resource::quantity_t>(
            std::min<std::int64_t>(quantity, static_cast<std::int64_t>(all)));
    }

    /* From GDScript: false when the id is not a valid resource */
    inline bool toResource(const std::int64_t id, core::resource::Resource &resourceType)
    {
        if (id < 0 || id >= static_cast<std::int64_t>(core::resource::constants::RESOURCE_COUNT))
        {
            return false;
        }

        resourceType = static_cast<core::resource::Resource>(id);
        return true;
    }
}

#endif /* __RESOURCE_BINDING_HPP__ */
