#ifndef __SIMULATION_DETERMINISM_HPP__
#define __SIMULATION_DETERMINISM_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::integration::simulation::test_data
{
    using frontier::core::world::seed_t;

    namespace world_constants = frontier::core::world::constants;

    struct SimulationDeterminismInputs
    {
        std::size_t   width;
        std::size_t   height;
        seed_t        seed;
        std::uint32_t nb_survivors;
        std::uint32_t nb_ticks;
    };

    struct SimulationDeterminismScenario
    {
        std::string_view                name;
        SimulationDeterminismInputs     inputs;
    };

    constexpr std::array simulation_determinism_scenarios
    {
        SimulationDeterminismScenario
        {
            .name   = "Minimal_values",
            .inputs =
            {
                .width        = world_constants::MIN_WIDTH,
                .height       = world_constants::MIN_HEIGHT,
                .seed         = world_constants::DEFAULT_SEED,
                .nb_survivors = 2,
                .nb_ticks     = 0,
            }
        },

        SimulationDeterminismScenario
        {
            .name   = "Intermediate_values",
            .inputs =
            {
                .width        = UINT8_MAX,
                .height       = UINT8_MAX,
                .seed         = UINT16_MAX,
                .nb_survivors = UINT8_MAX/2,
                .nb_ticks     = UINT16_MAX,
            }
        },

        SimulationDeterminismScenario
        {
            .name   = "Maximal_values",
            .inputs =
            {
                .width        = world_constants::MAX_WIDTH,
                .height       = world_constants::MAX_HEIGHT,
                .seed         = UINT32_MAX,
                .nb_survivors = UINT8_MAX,
                .nb_ticks     = UINT16_MAX,
            }
        },
    };
}

#endif /* __SIMULATION_DETERMINISM_HPP__ */
