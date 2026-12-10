#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    using Direction = frontier::core::movement_system::Direction;

    void SimulationController::moveSurvivorRight(const survivor::survivorID_t survivor_Id) const noexcept
    {
        if (_Simulation != nullptr)
        {
            _Simulation->tryMoveSurvivor(survivor_Id, Direction::EAST);
        }
    }
}
