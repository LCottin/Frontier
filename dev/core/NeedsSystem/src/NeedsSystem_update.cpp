#include "NeedsSystem.hpp"

namespace frontier::core::needs_system
{
    using survivor::Survivor;

    void NeedsSystem::update(std::vector<Survivor> &survivors)
    {
        for (auto &survivor: survivors)
        {
            auto it = _SurvivorTimers.find(survivor.getID());

            if (it != _SurvivorTimers.end())
            {
                SurvivorTimers &timers = it->second;

                timers.satietyTimer -= 1U;

                if (timers.satietyTimer == 0U)
                {
                    survivor.reduceSatiety(1U);

                    timers.satietyTimer = 100U;
                }

                if (survivor.getSatiety() == 0U)
                {
                    timers.healthTimer -= 1U;

                    if (timers.healthTimer == 0U)
                    {
                        survivor.takeDamage(1U);

                        timers.healthTimer = 100U;
                    }
                }
                else
                {
                    timers.healthTimer = 100U;
                }
            }
        }
    }
}
