#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    SimulationController::SimulationController(void)
        : _Simulation(
            constants::WORLD_WIDTH,
            constants::WORLD_HEIGHT,
            constants::WORLD_SEED,
            constants::SURVIVOR_NB)
    {
    }
}
