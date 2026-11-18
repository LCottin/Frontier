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

                timers.satietyTimer -= constants::TIMER_STEP;

                if (timers.satietyTimer == 0U)
                {
                    survivor.reduceSatiety(constants::NEED_DECAY_AMOUNT);

                    timers.satietyTimer = constants::NEED_DECAY_INTERVAL;
                }

                if (survivor.getSatiety() == 0U)
                {
                    timers.healthTimer -= constants::TIMER_STEP;

                    if (timers.healthTimer == 0U)
                    {
                        survivor.takeDamage(constants::NEED_DECAY_AMOUNT);

                        timers.healthTimer = constants::NEED_DECAY_INTERVAL;
                    }
                }
                else
                {
                    timers.healthTimer = constants::NEED_DECAY_INTERVAL;
                }
            }
        }
    }
}
