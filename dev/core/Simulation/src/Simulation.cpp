#include "Simulation.hpp"

namespace frontier::core::simulation
{
    using namespace std;
    using survivor::survivorID_t;
    using world::seed_t;
    using world::WorldConfig;

    static survivorID_t G_survivor_id = 0;

    Simulation::Simulation(
        const WorldConfig &config,
        const size_t       survivors) :
            _World(config)
    {
        _Survivors.reserve(survivors);

        for (size_t i = 0; i < survivors; i++)
        {
            _Survivors.emplace_back(G_survivor_id);
            _NeedsSystem.onSurvivorCreated(G_survivor_id);

            G_survivor_id += 1U;
        }
    }
}
