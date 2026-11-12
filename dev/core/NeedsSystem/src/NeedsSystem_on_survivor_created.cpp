#include "NeedsSystem.hpp"

#include <stdexcept>

void NeedsSystem::onSurvivorCreated(const survivorID_t id)
{
    const auto [it, inserted] = _SurvivorTimers.try_emplace(id, SurvivorTimers{100U, 100U});

    if (inserted == false)
    {
        throw std::invalid_argument("Survivor already exists");
    }
}
