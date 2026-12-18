#include "Simulation.hpp"

namespace frontier::core::simulation
{
    void Simulation::_ApplyMoveIntents(void) noexcept
    {
        for (const auto &[id, direction] : _MoveIntents)
        {
            survivor::Survivor *survivor = findSurvivorById(id);

            if (survivor != nullptr)
            {
                /* A blocked step is not an error: the intent stays until it is cleared */
                static_cast<void>(_MovementSystem.advance(*survivor, direction, _World));
            }
        }
    }
}
