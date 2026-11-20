#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    void SimulationController::update(void)
    {
        _Simulation.update();
    }
}
