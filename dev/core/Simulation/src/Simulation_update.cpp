#include "Simulation.hpp"

namespace frontier::core::simulation
{
    void Simulation::update(void)
    {
        _ApplyMoveIntents();
        _Time.update();
        _NeedsSystem.update(_Survivors);
        _RemoveDeadSurvivors();
    }
}
