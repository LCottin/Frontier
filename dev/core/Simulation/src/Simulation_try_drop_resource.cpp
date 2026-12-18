#include "Simulation.hpp"

namespace frontier::core::simulation
{
    resource::quantity_t Simulation::tryDropResource(
        survivor::survivorID_t id,
        resource::Resource     resource,
        resource::quantity_t   quantity) noexcept
    {
        resource::quantity_t  dropped  = 0U;
        survivor::Survivor   *survivor = findSurvivorById(id);

        if (survivor != nullptr)
        {
            dropped = _ResourceSystem.tryDrop(*survivor, resource, quantity, _World);
        }

        return dropped;
    }
}
