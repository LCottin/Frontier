#ifndef __WORLD_GET_HEIGHT_TEST_HPP__
#define __WORLD_GET_HEIGHT_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::unit_test::world::test_data
{
    namespace constants = frontier::core::world::constants;

    struct WorldGetHeightInputs
    {
        std::size_t   height;
        bool          use_default;
    };

    struct WorldGetHeightExpected
    {
        std::size_t   expected_height;
    };

    struct WorldGetHeightScenario
    {
        std::string_view        name;
        WorldGetHeightInputs    inputs;
        WorldGetHeightExpected  expected;
    };

    constexpr std::array world_get_height_scenarios
    {
        WorldGetHeightScenario
        {
            .name   = "In_range_minimal_height",
            .inputs =
            {
                .height      = constants::MIN_HEIGHT,
                .use_default = false,
            },
            .expected =
            {
                .expected_height  = constants::MIN_HEIGHT,
            }
        },

        WorldGetHeightScenario
        {
            .name   = "In_range_standard_height",
            .inputs =
            {
                .height      = constants::DEFAULT_WIDTH,
                .use_default = false,
            },
            .expected =
            {
                .expected_height = constants::DEFAULT_WIDTH,
            }
        },

        WorldGetHeightScenario
        {
            .name   = "In_range_maximal_height",
            .inputs =
            {
                .height      = constants::MAX_HEIGHT,
                .use_default = false,
            },
            .expected =
            {
                .expected_height = constants::MAX_HEIGHT,
            }
        },

        WorldGetHeightScenario
        {
            .name   = "Default_height",
            .inputs =
            {
                .height      = 0,
                .use_default = true,
            },
            .expected =
            {
                .expected_height = constants::DEFAULT_HEIGHT,
            }
        },
    };
}

#endif /* __WORLD_GET_HEIGHT_TEST_HPP__ */
