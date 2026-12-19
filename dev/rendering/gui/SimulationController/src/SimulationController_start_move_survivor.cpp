#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    bool SimulationController::startMoveSurvivor(
        const std::int64_t survivorId,
        const std::int64_t direction)
    {
        survivor::survivorID_t                     id;
        frontier::core::movement_system::Direction mapped;

        if ((_Simulation == nullptr) || (_ValueToSurvivorId(survivorId, id) == false) || (_ValueToDirection(direction, mapped) == false))
        {
            return false;
        }

        /* Only stores the order: the survivor moves during update() */
        return _Simulation->setMoveIntent(id, mapped);
    }
}
