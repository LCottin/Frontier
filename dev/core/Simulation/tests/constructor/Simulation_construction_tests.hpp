#ifndef __SIMULATION_CONSTRUCTION_TESTS_HPP__
#define __SIMULATION_CONSTRUCTION_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Simulation.hpp"

namespace frontier::unit_test::simulation::test_data
{
    using frontier::core::world::seed_t;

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
                .world_width  = 1,
                .world_height = 1,
                .world_seed   = 0,
                .nb_survivors = 0,
            },
            .expected =
            {
                .world_width  = 1,
                .world_height = 1,
                .world_seed   = 0,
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
                .world_width  = 1920,
                .world_height = 1080,
                .world_seed   = UINT32_MAX,
                .nb_survivors = UINT16_MAX,
            },
            .expected =
            {
                .world_width  = 1920,
                .world_height = 1080,
                .world_seed   = UINT32_MAX,
                .nb_survivors = UINT16_MAX
            }
        },
    };
}

#endif /* __SIMULATION_CONSTRUCTION_TESTS_HPP__ */
