#include "Simulation.hpp"

#include <stdexcept>

namespace frontier::core::simulation
{
    const resource::ResourceStacks Simulation::getSurvivorTileResources(
        const survivor::survivorID_t id) const
    {
        resource::ResourceStacks resourceOnCell;

        const survivor::Survivor *survivor = findSurvivorById(id);

        if (survivor == nullptr)
        {
            throw std::out_of_range("Survivor ID is out of range");
        }

        const survivor::position_t &survivorPosition = survivor->getPosition();
        const cell::Cell           &cell             = _World.getCell(survivorPosition);

        for (uint8_t resourceType = 0; resourceType < static_cast<uint8_t>(resource::Resource::COUNT); resourceType++)
        {
            const resource::Resource resource   = static_cast<resource::Resource>(resourceType);
            const resource::quantity_t quantity = cell.getResourceQuantity(resource);

            if (quantity > 0)
            {
                resourceOnCell.push_back({ resource, quantity });
            }
        }

        return resourceOnCell;
    }
}
