#include "Simulation.hpp"

namespace frontier::core::simulation
{
    bool Simulation::setMoveIntent(
        const survivor::survivorID_t     id,
        const movement_system::Direction direction)
    {
        if (findSurvivorById(id) == nullptr)
        {
            return false;
        }

        _MoveIntents.insert_or_assign(id, direction);

        return true;
    }
}
