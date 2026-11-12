#include "Simulation.hpp"

void Simulation::update(void)
{
    _Time.update();
    _NeedsSystem.update(_Survivors);
    removeDeadSurvivors();
}
