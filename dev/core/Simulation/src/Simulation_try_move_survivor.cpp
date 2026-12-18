#include "Simulation.hpp"

namespace frontier::core::simulation
{
    using survivor::Survivor;
    using survivor::survivorID_t;
    using movement_system::Direction;

    bool Simulation::tryMoveSurvivor(
        survivorID_t id,
        Direction    direction) noexcept
    {
        bool      canMove  = false;
        Survivor *survivor = findSurvivorById(id);

        if (survivor != nullptr)
        {
            canMove = _MovementSystem.advance(*survivor, direction, _World);
        }

        return canMove;
    }
}
