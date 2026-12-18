#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    bool SimulationController::_ValueToDirection(
        const std::int64_t          value,
        movement_system::Direction &direction) const noexcept
    {
        using Direction = movement_system::Direction;

        switch (value)
        {
            case 0:
                direction = Direction::NORTH;
                return true;
            case 1:
                direction = Direction::EAST;
                return true;
            case 2:
                direction = Direction::SOUTH;
                return true;
            case 3:
                direction = Direction::WEST;
                return true;
            default:
                return false;
        }
    }
}
