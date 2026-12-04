#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    using Direction = frontier::core::movement_system::Direction;

    void SimulationController::moveSurvivorRight(void) const noexcept
    {
        if (_Simulation != nullptr)
        {
            _Simulation->tryMoveSurvivor(0, Direction::EAST);
        }
    }
}
