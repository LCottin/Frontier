#include "Simulation.hpp"

namespace frontier::core::simulation
{
    const world::World &Simulation::getWorld(void) const noexcept
    {
        return _World;
    }
}
