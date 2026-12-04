#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    using Direction = frontier::core::movement_system::Direction;

    void SimulationController::moveSurvivorDown(const survivor::survivorID_t survivor_id) const noexcept
    {
        if (_Simulation != nullptr)
        {
            _Simulation->tryMoveSurvivor(survivor_id, Direction::SOUTH);
        }
    }
}
