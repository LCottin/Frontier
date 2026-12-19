#include "Simulation.hpp"

namespace frontier::core::simulation
{
    void Simulation::_RemoveDeadSurvivors(void) noexcept
    {
        for (const survivor::Survivor& survivor : _Survivors)
        {
            if (!survivor.isAlive())
            {
                _NeedsSystem.onSurvivorRemoved(survivor.getID());
                _MoveIntents.erase(survivor.getID());
            }
        }

        std::erase_if(_Survivors,
            [](const survivor::Survivor& survivor)
            {
                return survivor.isAlive() == false;
            });
    }
}
