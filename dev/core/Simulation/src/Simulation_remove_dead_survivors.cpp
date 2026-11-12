#include "Simulation.hpp"

void Simulation::removeDeadSurvivors(void) noexcept
{
    for (const Survivor& survivor : _Survivors)
    {
        if (!survivor.isAlive())
        {
            _NeedsSystem.onSurvivorRemoved(survivor.getID());
        }
    }

    std::erase_if(_Survivors,
        [](const Survivor& survivor)
        {
            return survivor.isAlive() == false;
        });
}
