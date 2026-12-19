#ifndef __COMMAND_SYSTEM_HPP__
#define __COMMAND_SYSTEM_HPP__

#include <cstdint>
#include <limits>
#include <variant>

#include "Resource.hpp"
#include "Simulation.hpp"
#include "Survivor.hpp"


namespace frontier::core::command_system
{
    inline constexpr resource::quantity_t QUANTITY_ALL = std::numeric_limits<resource::quantity_t>::max();

    struct GatherCommand
    {
        survivor::survivorID_t survivorID;
        resource::Resource     resourceType;
        resource::quantity_t   quantity;
    };

    struct DropCommand
    {
        survivor::survivorID_t survivorID;
        resource::Resource     resourceType;
        resource::quantity_t   quantity;
    };

    using Command        = std::variant<GatherCommand, DropCommand>;
    namespace simulation = frontier::core::simulation;

    enum class CommandStatus : std::uint8_t
    {
        OK,                 /* something was moved                                  */
        UNKNOWN_SURVIVOR,   /* no such survivor                                     */
        NOTHING_AVAILABLE,  /* cell empty (gather) or inventory empty (drop)        */
        NOTHING_MOVED       /* accepted, but nothing moved (inventory full, ...)    */
    };

    struct CommandResult
    {
        CommandStatus        status;
        resource::quantity_t moved;
    };

    /* Stable lowercase name, used by the Godot side */
    constexpr const char *getCommandStatusName(const CommandStatus status) noexcept
    {
        switch (status)
        {
            case CommandStatus::OK:
                return "ok";

            case CommandStatus::UNKNOWN_SURVIVOR:
                return "unknown_survivor";

            case CommandStatus::NOTHING_AVAILABLE:
                return "nothing_available";

            case CommandStatus::NOTHING_MOVED:
                return "nothing_moved";
        }

        return "unknown";
    }

    class CommandSystem
    {
        public:
            explicit CommandSystem(simulation::Simulation &simulation);

            CommandResult execute(const Command &command) const;

        private:
            simulation::Simulation &_Simulation;

            CommandResult _Apply(const GatherCommand &command) const;
            CommandResult _Apply(const DropCommand   &command) const;
    };
}

#endif /* __COMMAND_SYSTEM_HPP__ */
