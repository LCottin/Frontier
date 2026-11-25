#include "Simulation.hpp"

#include <algorithm>

namespace frontier::core::simulation
{
    survivor::Survivor *Simulation::_FindSurvivor(survivor::survivorID_t id) noexcept
    {
        const auto it = std::find_if(
                            _Survivors.begin(),
                            _Survivors.end(),
                            [id](const survivor::Survivor &survivor)
                            {
                                return survivor.getID() == id;
                            });

        return (it != _Survivors.end()) ? &(*it) : nullptr;
    }
}
