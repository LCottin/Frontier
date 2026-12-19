#include "Binding.hpp"
#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    namespace binding = frontier::rendering::gui::binding;

    godot::Array SimulationController::getSurvivorTileResources(const survivor::survivorID_t survivor_Id) const
    {
        core::resource::ResourceStacks stacks;

        /* Unknown id: empty list, no exception */
        if ((_Simulation != nullptr) && (_Simulation->findSurvivorById(survivor_Id) != nullptr))
        {
            stacks = _Simulation->getSurvivorTileResources(survivor_Id);
        }

        return binding::toArray(stacks);
    }
}
