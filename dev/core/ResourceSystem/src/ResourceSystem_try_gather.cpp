#include "ResourceSystem.hpp"

#include <algorithm>

namespace frontier::core::resource_system
{
    resource::quantity_t ResourceSystem::tryGather(
        survivor::Survivor         &survivor,
        const resource::Resource    resource,
        const resource::quantity_t  quantity,
        world::World               &world) const noexcept
    {
        resource::quantity_t gathered = 0U;

        /* The survivor must stand on a valid, walkable cell */
        if (world.canMoveTo(survivor.getPosition()) && resource::isValidResource(resource))
        {
            auto &cell      = world.getCell(survivor.getPosition());
            auto &inventory = survivor.getInventory();

            const resource::quantity_t amount = std::min({
                                                    quantity,
                                                    cell.getResourceQuantity(resource),
                                                    inventory.getFreeSpaceFor(resource)});

            /* Take from the cell first, then store exactly what was taken */
            gathered = inventory.add(resource, cell.takeResource(resource, amount));
        }

        return gathered;
    }
}
