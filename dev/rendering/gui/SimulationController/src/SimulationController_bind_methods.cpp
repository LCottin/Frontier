#include "SimulationController.hpp"

#include <godot_cpp/core/class_db.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    void SimulationController::_bind_methods(void)
    {
        godot::ClassDB::bind_method(
            godot::D_METHOD("update"),
            &SimulationController::update);

        godot::ClassDB::bind_method(
            godot::D_METHOD("getSnapshot"),
            &SimulationController::getSnapshot);

        godot::ClassDB::bind_method(
            godot::D_METHOD("getTerrainMap"),
            &SimulationController::getTerrainMap);

        godot::ClassDB::bind_method(
            godot::D_METHOD("getTerrainNames"),
            &SimulationController::getTerrainNames);
    }
}
