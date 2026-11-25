#include "SimulationController.hpp"

#include <exception>
#include <memory>

#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    SimulationController::SimulationController(void)
    {
        try
        {
            _Simulation = std::make_unique<simulation::Simulation>(
                            constants::WORLD_WIDTH,
                            constants::WORLD_HEIGHT,
                            constants::WORLD_SEED,
                            constants::SURVIVOR_NB);
        }
        catch (const std::exception &error)
        {
            godot::UtilityFunctions::push_error(
                godot::String("SimulationController: cannot create simulation: ") +
                godot::String(error.what()));
        }
    }
}
