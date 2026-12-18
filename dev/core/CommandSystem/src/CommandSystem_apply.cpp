#include "CommandSystem.hpp"

#include <algorithm>

namespace frontier::core::command_system
{
    namespace inventory       = frontier::core::inventory;
    namespace resource_system = frontier::core::resource_system;

    CommandResult CommandSystem::_Apply(const GatherCommand &command) const
    {
        if (_Simulation.findSurvivorById(command.survivorID) == nullptr)
        {
            return { CommandStatus::UNKNOWN_SURVIVOR, 0 };
        }

        const resource::ResourceStacks resourceOnGround = _Simulation.getSurvivorTileResources(command.survivorID);

        /* Never ask for more than what lies on the cell */
        const resource::quantity_t requested = std::min(
                                                    command.quantity,
                                                    resource_system::ResourceSystem{}.findQuantity(resourceOnGround, command.resourceType));

        if (requested == 0)
        {
            return { CommandStatus::NOTHING_AVAILABLE, 0 };
        }

        /* The simulation still limits by free inventory space */
        const resource::quantity_t moved = _Simulation.tryGatherResource(
                                                command.survivorID,
                                                command.resourceType,
                                                requested);

        return { (moved > 0) ? CommandStatus::OK : CommandStatus::NOTHING_MOVED, moved };
    }


    CommandResult CommandSystem::_Apply(const DropCommand &command) const
    {
        const survivor::Survivor *survivor = _Simulation.findSurvivorById(command.survivorID);

        if (survivor == nullptr)
        {
            return { CommandStatus::UNKNOWN_SURVIVOR, 0 };
        }

        const inventory::Inventory &inventory = survivor->getInventory();
        const resource::quantity_t requested  = std::min(
                                                    command.quantity,
                                                    inventory.count(command.resourceType));

        if (requested == 0)
        {
            return { CommandStatus::NOTHING_AVAILABLE, 0 };
        }

        const resource::quantity_t moved = _Simulation.tryDropResource(
                                                command.survivorID,
                                                command.resourceType,
                                                requested);

        return { (moved > 0) ? CommandStatus::OK : CommandStatus::NOTHING_MOVED, moved };
    }
}
