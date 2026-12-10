#include "Simulation.hpp"

#include <stdexcept>

namespace frontier::core::simulation
{
    const inventory::Inventory &Simulation::getSurvivorInventory(
        const survivor::survivorID_t id) const
    {
        const survivor::Survivor *survivor = findSurvivorById(id);

        if (survivor == nullptr)
        {
            throw std::out_of_range("Survivor ID is out of range");
        }

        return survivor->getInventory();
    }
}
