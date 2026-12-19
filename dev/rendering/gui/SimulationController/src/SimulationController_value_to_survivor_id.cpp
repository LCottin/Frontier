#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    bool SimulationController::_ValueToSurvivorId(
        const std::int64_t      value,
        survivor::survivorID_t &id) const noexcept
    {
        if ((value < 0) || (value > static_cast<std::int64_t>(std::numeric_limits<survivor::survivorID_t>::max())))
        {
            return false;
        }

        id = static_cast<survivor::survivorID_t>(value);

        return true;
    }
}
