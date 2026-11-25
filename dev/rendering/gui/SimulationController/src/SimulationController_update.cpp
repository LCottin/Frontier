#include "SimulationController.hpp"

#include <exception>

#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    void SimulationController::update(void)
    {
        if (_Simulation != nullptr)
        {
            try
            {
                _Simulation->update();
            }
            catch (const std::exception &error)
            {
                godot::UtilityFunctions::push_error(
                    godot::String("SimulationController: update failed: ") +
                    godot::String(error.what()));
            }
        }
    }
}
