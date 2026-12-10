#ifndef __SIMULATION_HPP__
#define __SIMULATION_HPP__

#include <cstdint>
#include <vector>

#include "Time.hpp"
#include "World.hpp"
#include "Survivor.hpp"
#include "NeedsSystem.hpp"
#include "MovementSystem.hpp"
#include "Resource.hpp"
#include "ResourceSystem.hpp"

namespace frontier::core::simulation
{
    namespace constants
    {
        inline constexpr std::size_t DEFAULT_SURVIVOR_COUNT = 10U;
    }

    namespace time            = frontier::core::time;
    namespace world           = frontier::core::world;
    namespace survivor        = frontier::core::survivor;
    namespace needs_system    = frontier::core::needs_system ;
    namespace movement_system = frontier::core::movement_system;
    namespace resource        = frontier::core::resource;
    namespace resource_system = frontier::core::resource_system;

    typedef struct
    {
        time::tick_t                      tick;
        std::vector<survivor::snapshot_t> survivors_snapshot;
    } simulation_snapshot_t;

    class Simulation
    {
        public:
            explicit Simulation(
                        const std::size_t   width     = world::constants::DEFAULT_WIDTH,
                        const std::size_t   height    = world::constants::DEFAULT_HEIGHT,
                        const world::seed_t seed      = world::constants::DEFAULT_SEED,
                        const std::size_t   survivors = constants::DEFAULT_SURVIVOR_COUNT);

            void update(void);

            const world::World                    &getWorld(void)     const noexcept;
            const std::vector<survivor::Survivor> &getSurvivors(void) const noexcept;

            bool tryMoveSurvivor(
                    survivor::survivorID_t     id,
                    movement_system::Direction direction) noexcept;

            simulation_snapshot_t getSnapshot(void) const noexcept;

            const resource::ResourceStacks  getSurvivorTileResources(const survivor::survivorID_t id) const;
            const inventory::Inventory     &getSurvivorInventory(const survivor::survivorID_t id)     const;

            survivor::Survivor *findSurvivorById(const survivor::survivorID_t id)             noexcept;
            const survivor::Survivor *findSurvivorById(const survivor::survivorID_t id) const noexcept;

            resource::quantity_t tryGatherResource(
                    survivor::survivorID_t id,
                    resource::Resource     resource,
                    resource::quantity_t   quantity) noexcept;

            resource::quantity_t tryDropResource(
                    survivor::survivorID_t id,
                    resource::Resource     resource,
                    resource::quantity_t   quantity) noexcept;

        private:
            time::Time                      _Time;
            world::World                    _World;
            std::vector<survivor::Survivor> _Survivors;
            needs_system::NeedsSystem       _NeedsSystem;
            movement_system::MovementSystem _MovementSystem;
            resource_system::ResourceSystem _ResourceSystem;

            void _RemoveDeadSurvivors(void) noexcept;
    };
}

#endif /* __SIMULATION_HPP__ */
