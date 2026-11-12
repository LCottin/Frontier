#include "Simulation.hpp"

namespace frontier::core::simulation
{
    const std::vector<survivor::Survivor> &Simulation::getSurvivors(void) const noexcept
    {
        return _Survivors;
    }
}
