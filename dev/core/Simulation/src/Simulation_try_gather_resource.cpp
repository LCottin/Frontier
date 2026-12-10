#include "Simulation.hpp"

namespace frontier::core::simulation
{
    resource::quantity_t Simulation::tryGatherResource(
        survivor::survivorID_t id,
        resource::Resource     resource,
        resource::quantity_t   quantity) noexcept
    {
        resource::quantity_t  gathered = 0U;
        survivor::Survivor   *survivor = findSurvivorById(id);

        if (survivor != nullptr)
        {
            gathered = _ResourceSystem.tryGather(*survivor, resource, quantity, _World);
        }

        return gathered;
    }
}
