#include "NeedsSystem.hpp"

#include <stdexcept>

void NeedsSystem::onSurvivorRemoved(const survivorID_t id)
{
    const auto it = _SurvivorTimers.find(id);

    if (it == _SurvivorTimers.end())
    {
        throw std::invalid_argument("Survivor does not exist");
    }

    _SurvivorTimers.erase(it);
}
