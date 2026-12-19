#include "Binding.hpp"
#include "SimulationController.hpp"
namespace frontier::rendering::gui::simulation_controller
{
    namespace binding   = frontier::rendering::gui::binding;
    namespace inventory = frontier::core::inventory;

    godot::Array SimulationController::getSurvivorInventory(const survivor::survivorID_t survivor_Id) const
    {
        core::resource::ResourceStacks stacks;

        /* Unknown id (e.g. the selected survivor just died): empty inventory, no exception */
        if ((_Simulation != nullptr) && (_Simulation->findSurvivorById(survivor_Id) != nullptr))
        {
            const inventory::slots_t &slots = _Simulation->getSurvivorInventory(survivor_Id).getSlots();

            for (const inventory::slot_t &slot: slots)
            {
                if (slot.has_value() == true)
                {
                    stacks.push_back(*slot);
                }
            }
        }

        return binding::toArray(stacks);
    }
}
