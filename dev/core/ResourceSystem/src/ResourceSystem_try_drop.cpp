#include "ResourceSystem.hpp"

#include <algorithm>

namespace frontier::core::resource_system
{
    resource::quantity_t ResourceSystem::tryDrop(
        survivor::Survivor         &survivor,
        const resource::Resource    resource,
        const resource::quantity_t  quantity,
        world::World               &world) const noexcept
    {
        resource::quantity_t dropped = 0U;

        /* The survivor must stand on a valid, walkable cell */
        if (world.canMoveTo(survivor.getPosition()) && resource::isValidResource(resource))
        {
            auto &cell      = world.getCell(survivor.getPosition());
            auto &inventory = survivor.getInventory();

            const resource::quantity_t amount = std::min(quantity, inventory.count(resource));

            /* Put in the cell first (it may be full), then remove exactly what fitted */
            dropped = inventory.remove(resource, cell.addResource(resource, amount));
        }

        return dropped;
    }
}
