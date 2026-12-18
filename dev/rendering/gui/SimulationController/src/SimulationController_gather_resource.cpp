#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    godot::Dictionary SimulationController::gatherResource(
        const std::int64_t           survivor_Id,
        const std::int64_t           resourceId,
        const std::int64_t           quantity)
    {
        return _ExecuteTransfer(true, survivor_Id, resourceId, quantity);
    }
}
