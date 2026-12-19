#include "Simulation.hpp"

namespace frontier::core::simulation
{
    void Simulation::clearMoveIntent(const survivor::survivorID_t id) noexcept
    {
        _MoveIntents.erase(id);
    }
}
