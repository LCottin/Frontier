#include "Simulation.hpp"

namespace frontier::core::simulation
{
    using namespace std;
    using world::seed_t;
    using world::WorldConfig;

    Simulation::Simulation(
        const WorldConfig &config,
        const size_t       survivors) :
            _World(config)
    {
        _Survivors.reserve(survivors);

        for (size_t i = 0; i < survivors; i++)
        {
            _Survivors.emplace_back(_NextSurvivorId);
            _NeedsSystem.onSurvivorCreated(_NextSurvivorId);

            _NextSurvivorId += 1U;
        }
    }
}
