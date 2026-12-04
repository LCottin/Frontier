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
            godot::D_METHOD("getWorldConfiguration"),
            &SimulationController::getWorldConfiguration);

        godot::ClassDB::bind_method(
            godot::D_METHOD("moveSurvivorDown", "survivor_id"),
            &SimulationController::moveSurvivorDown);

        godot::ClassDB::bind_method(
            godot::D_METHOD("moveSurvivorUp", "survivor_id"),
            &SimulationController::moveSurvivorUp);

        godot::ClassDB::bind_method(
            godot::D_METHOD("moveSurvivorLeft", "survivor_id"),
            &SimulationController::moveSurvivorLeft);

        godot::ClassDB::bind_method(
            godot::D_METHOD("moveSurvivorRight", "survivor_id"),
            &SimulationController::moveSurvivorRight);
    }
}
