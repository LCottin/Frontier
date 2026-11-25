#ifndef __SIMULATION_GET_SNAPSHOT_TESTS_HPP__
#define __SIMULATION_GET_SNAPSHOT_TESTS_HPP__

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

#include "Simulation.hpp"
#include "World.hpp"

namespace frontier::unit_test::simulation::test_data
{
    using frontier::core::time::tick_t;
    using frontier::core::world::seed_t;
    using frontier::core::world::constants::DEFAULT_HEIGHT;
    using frontier::core::world::constants::DEFAULT_SEED;
    using frontier::core::world::constants::DEFAULT_WIDTH;
    using frontier::core::survivor::constants::INITIAL_HEALTH;
    using frontier::core::survivor::constants::INITIAL_POSITION;
    using frontier::core::survivor::constants::INITIAL_SATIETY;
    using frontier::core::survivor::position_t;
    using frontier::core::simulation::constants::DEFAULT_SURVIVOR_COUNT;

    struct SimulationGetSnapshotInputs
    {
        std::size_t world_width;
        std::size_t world_height;
        seed_t      world_seed;
        std::size_t nb_survivors;
        tick_t      nb_updates;
    };

    struct SimulationGetSnapshotExpected
    {
        tick_t       tick;
        std::size_t  nb_survivors;
        std::uint8_t health;
        std::uint8_t satiety;
        position_t   position;
    };

    struct SimulationGetSnapshotScenario
    {
        std::string_view                    name;
        SimulationGetSnapshotInputs         inputs;
        SimulationGetSnapshotExpected       expected;
    };

    constexpr std::array simulation_get_snapshot_scenarios
    {
        SimulationGetSnapshotScenario
        {
            .name = "Empty_survivor_list",
            .inputs =
            {
                .world_width  = DEFAULT_WIDTH,
                .world_height = DEFAULT_HEIGHT,
                .world_seed   = DEFAULT_SEED,
                .nb_survivors = 0,
                .nb_updates   = 0
            },
            .expected =
            {
                .tick         = 0,
                .nb_survivors = 0,
                .health       = INITIAL_HEALTH,
                .satiety      = INITIAL_SATIETY,
                .position     = INITIAL_POSITION
            }
        },
        SimulationGetSnapshotScenario
        {
            .name = "Multiple_survivors_after_update",
            .inputs =
            {
                .world_width  = DEFAULT_WIDTH,
                .world_height = DEFAULT_HEIGHT,
                .world_seed   = DEFAULT_SEED,
                .nb_survivors = DEFAULT_SURVIVOR_COUNT,
                .nb_updates   = 1
            },
            .expected =
            {
                .tick         = 1,
                .nb_survivors = DEFAULT_SURVIVOR_COUNT,
                .health       = INITIAL_HEALTH,
                .satiety      = INITIAL_SATIETY,
                .position     = INITIAL_POSITION
            }
        }
    };
}

#endif /* __SIMULATION_GET_SNAPSHOT_TESTS_HPP__ */
