#ifndef __SIMULATION_CONSTRUCTION_TESTS_HPP__
#define __SIMULATION_CONSTRUCTION_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Simulation.hpp"

namespace frontier::unit_test::simulation::test_data
{
    using frontier::core::world::seed_t;

    namespace world_constants      = frontier::core::world::constants;
    namespace simulation_constants = frontier::core::simulation::constants;

    struct SimulationConstructionInputs
    {
        std::uint64_t world_width;
        std::uint64_t world_height;
        seed_t        world_seed;
        uint32_t      nb_survivors;
    };

    struct SimulationConstructionExpected
    {
        std::uint64_t world_width;
        std::uint64_t world_height;
        seed_t        world_seed;
        uint32_t      nb_survivors;
    };

    struct SimulationConstructionScenario
    {
        std::string_view                    name;
        SimulationConstructionInputs        inputs;
        SimulationConstructionExpected      expected;
    };

    constexpr std::array simulation_construction_scenarios
    {
        SimulationConstructionScenario
        {
            .name   = "Minimal_values",
            .inputs =
            {
                .world_width  = world_constants::MIN_WIDTH,
                .world_height = world_constants::MIN_HEIGHT,
                .world_seed   = world_constants::DEFAULT_SEED,
                .nb_survivors = 0,
            },
            .expected =
            {
                .world_width  = world_constants::MIN_WIDTH,
                .world_height = world_constants::MIN_HEIGHT,
                .world_seed   = world_constants::DEFAULT_SEED,
                .nb_survivors = 0
            }
        },

        SimulationConstructionScenario
        {
            .name   = "Intermediate_values",
            .inputs =
            {
                .world_width  = UINT8_MAX,
                .world_height = UINT8_MAX,
                .world_seed   = UINT16_MAX,
                .nb_survivors = UINT8_MAX,
            },
            .expected =
            {
                .world_width  = UINT8_MAX,
                .world_height = UINT8_MAX,
                .world_seed   = UINT16_MAX,
                .nb_survivors = UINT8_MAX
            }
        },

        SimulationConstructionScenario
        {
            .name   = "Maximal_values",
            .inputs =
            {
                .world_width  = world_constants::MAX_WIDTH,
                .world_height = world_constants::MAX_HEIGHT,
                .world_seed   = UINT32_MAX,
                .nb_survivors = UINT16_MAX,
            },
            .expected =
            {
                .world_width  = world_constants::MAX_WIDTH,
                .world_height = world_constants::MAX_HEIGHT,
                .world_seed   = UINT32_MAX,
                .nb_survivors = UINT16_MAX
            }
        },
    };
}

#endif /* __SIMULATION_CONSTRUCTION_TESTS_HPP__ */
