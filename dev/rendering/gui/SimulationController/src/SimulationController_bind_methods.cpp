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
            godot::D_METHOD("startMoveSurvivor", "survivor_id", "direction"),
            &SimulationController::startMoveSurvivor);

        godot::ClassDB::bind_method(
            godot::D_METHOD("stopMoveSurvivor", "survivor_id"),
            &SimulationController::stopMoveSurvivor);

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

        godot::ClassDB::bind_method(
            godot::D_METHOD("getSurvivorInventory", "survivor_id"),
            &SimulationController::getSurvivorInventory);

        godot::ClassDB::bind_method(
            godot::D_METHOD("getSurvivorTileResources", "survivor_id"),
            &SimulationController::getSurvivorTileResources);

        godot::ClassDB::bind_method(
            godot::D_METHOD("gatherResource", "survivor_id", "resource_id", "quantity"),
            &SimulationController::gatherResource);

        godot::ClassDB::bind_method(
            godot::D_METHOD("dropResource", "survivor_id", "resource_id", "quantity"),
            &SimulationController::dropResource);
    }
}
