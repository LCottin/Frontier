#ifndef __COMMAND_BINDING_HPP__
#define __COMMAND_BINDING_HPP__

#include <cstdint>
#include <limits>

#include <godot_cpp/variant/dictionary.hpp>

#include "CommandSystem.hpp"
#include "GodotBinding.hpp"
#include "ResourceBinding.hpp"


namespace frontier::rendering::gui::binding
{
    namespace command_keys
    {
        inline constexpr const char *STATUS           = "status";
        inline constexpr const char *MOVED            = "moved";
        inline constexpr const char *INVALID_ARGUMENT = "invalid_argument";
    }

    inline godot::Dictionary toVariant(const core::command_system::CommandResult &result)
    {
        godot::Dictionary dictionary;

        setEntry(dictionary, command_keys::STATUS, toGodotString(
            core::command_system::getCommandStatusName(result.status)));

        setEntry(dictionary, command_keys::MOVED,  toGodotInt(result.moved));

        return dictionary;
    }

    inline godot::Dictionary invalidArgumentResult()
    {
        godot::Dictionary dictionary;

        setEntry(dictionary, command_keys::STATUS, toGodotString(command_keys::INVALID_ARGUMENT));
        setEntry(dictionary, command_keys::MOVED,  toGodotInt(0));

        return dictionary;
    }

    inline bool toTransferCommand(
        const bool                     gather,
        const std::int64_t             survivorId,
        const std::int64_t             resourceId,
        const std::int64_t             quantity,
        core::command_system::Command &command)
    {
        core::resource::Resource resourceType = core::resource::Resource{};

        if ((survivorId < 0) || (toResource(resourceId, resourceType) == false))
        {
            return false;
        }

        const auto id     = static_cast<core::survivor::survivorID_t>(survivorId);
        const auto amount = toQuantity(quantity);

        if (gather)
        {
            command = core::command_system::GatherCommand{ id, resourceType, amount };
        }
        else
        {
            command = core::command_system::DropCommand{ id, resourceType, amount };
        }

        return true;
    }
}

#endif /* __COMMAND_BINDING_HPP__ */
