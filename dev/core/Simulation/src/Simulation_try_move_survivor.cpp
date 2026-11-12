#include "Simulation.hpp"

#include <algorithm>

namespace frontier::core::simulation
{
    using survivor::Survivor;
    using survivor::survivorID_t;
    using movement_system::Direction;

    bool Simulation::tryMoveSurvivor(
        survivorID_t id,
        Direction    direction) noexcept
    {
        bool canMove;

        auto it = std::find_if(
                    _Survivors.begin(),
                    _Survivors.end(),
                    [id](Survivor &survivor)
                    {
                        return survivor.getID() == id;
                    });

        if (it != _Survivors.end())
        {
            Survivor &survivor = *it;
            canMove            = _MovementSystem.tryMove(survivor, direction, _World);
        }
        else
        {
            canMove = false;
        }

        return canMove;
    }
}
