#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    godot::Dictionary SimulationController::dropResource(
        const std::int64_t           survivor_Id,
        const std::int64_t           resourceId,
        const std::int64_t           quantity)
    {
        return _ExecuteTransfer(false, survivor_Id, resourceId, quantity);
    }
}
