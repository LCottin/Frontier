#ifndef __WORLD_CONSTRUCTION_ERROR_TEST_HPP__
#define __WORLD_CONSTRUCTION_ERROR_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::unit_test::world::test_data
{
    namespace constants = frontier::core::world::constants;

    struct WorldConstructionErrorInputs
    {
        std::size_t   width;
        std::size_t   height;
        std::uint32_t seed;
    };

    struct WorldConstructionErrorScenario
    {
        std::string_view                name;
        WorldConstructionErrorInputs    inputs;
    };

    constexpr std::array world_construction_error_scenarios
    {
        WorldConstructionErrorScenario
        {
            .name   = "Out_of_range_minimal_width",
            .inputs =
            {
                .width  = constants::MIN_WIDTH - 1U,
                .height = constants::MIN_HEIGHT,
                .seed   = constants::DEFAULT_SEED
            },
        },

        WorldConstructionErrorScenario
        {
            .name   = "Out_of_range_maximal_width",
            .inputs =
            {
                .width  = constants::MAX_WIDTH + 1U,
                .height = constants::MIN_HEIGHT,
                .seed   = constants::DEFAULT_SEED
            },
        },

        WorldConstructionErrorScenario
        {
            .name   = "Out_of_range_minimal_height",
            .inputs =
            {
                .width  = constants::MIN_WIDTH,
                .height = constants::MIN_HEIGHT - 1U,
                .seed   = constants::DEFAULT_SEED
            },
        },

        WorldConstructionErrorScenario
        {
            .name   = "Out_of_range_maximal_height",
            .inputs =
            {
                .width  = constants::MIN_WIDTH,
                .height = constants::MAX_HEIGHT + 1U,
                .seed   = constants::DEFAULT_SEED
            },
        }
    };
}

#endif /* __WORLD_CONSTRUCTION_ERROR_TEST_HPP__ */
