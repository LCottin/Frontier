#include "SimulationController.hpp"
#include "World.hpp"

#include <exception>
#include <memory>

#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    namespace world = frontier::core::world;

    SimulationController::SimulationController(void)
    {
        try
        {
            _Simulation = std::make_unique<simulation::Simulation>(
                            world::WorldConfig
                            {
                                constants::WORLD_WIDTH,
                                constants::WORLD_HEIGHT,
                                constants::WORLD_SEED,
                            },
                            2);

            _CommandSystem = std::make_unique<command_system::CommandSystem>(*_Simulation);
        }
        catch (const std::exception &error)
        {
            godot::UtilityFunctions::push_error(
                godot::String("SimulationController: cannot create simulation: ") +
                godot::String(error.what()));
        }
    }
}
