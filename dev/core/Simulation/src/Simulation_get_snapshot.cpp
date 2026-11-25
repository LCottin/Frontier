#include "Simulation.hpp"

namespace frontier::core::simulation
{
    simulation_snapshot_t Simulation::getSnapshot(void) const noexcept
    {
        simulation_snapshot_t snapshot =
        {
            .tick               = _Time.getTick(),
            .survivors_snapshot = [this]()
            {
                std::vector<survivor::snapshot_t> snapshots;
                snapshots.reserve(_Survivors.size());

                for (const survivor::Survivor &survivor: _Survivors)
                {
                    survivor::snapshot_t survivor_snapshot = survivor.getSnapshot();
                    snapshots.push_back(survivor_snapshot);
                }

                return snapshots;
            }()
        };

        return snapshot;
    }
}
