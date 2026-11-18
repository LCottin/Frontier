#ifndef __WORLD_GET_WIDTH_TEST_HPP__
#define __WORLD_GET_WIDTH_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::unit_test::world::test_data
{
    namespace constants = frontier::core::world::constants;

    struct WorldGetWidthInputs
    {
        std::size_t   width;
        bool          use_default;
    };

    struct WorldGetWidthExpected
    {
        std::size_t   expected_width;
    };

    struct WorldGetWidthScenario
    {
        std::string_view       name;
        WorldGetWidthInputs    inputs;
        WorldGetWidthExpected  expected;
    };

    constexpr std::array world_get_width_scenarios
    {
        WorldGetWidthScenario
        {
            .name   = "In_range_minimal_width",
            .inputs =
            {
                .width       = constants::MIN_WIDTH,
                .use_default = false,
            },
            .expected =
            {
                .expected_width  = constants::MIN_WIDTH,
            }
        },

        WorldGetWidthScenario
        {
            .name   = "In_range_standard_width",
            .inputs =
            {
                .width       = constants::DEFAULT_HEIGHT,
                .use_default = false,
            },
            .expected =
            {
                .expected_width = constants::DEFAULT_HEIGHT,
            }
        },

        WorldGetWidthScenario
        {
            .name   = "In_range_maximal_width",
            .inputs =
            {
                .width       = constants::MAX_WIDTH,
                .use_default = false,
            },
            .expected =
            {
                .expected_width = constants::MAX_WIDTH,
            }
        },

        WorldGetWidthScenario
        {
            .name   = "Default_width",
            .inputs =
            {
                .width       = 0,
                .use_default = true,
            },
            .expected =
            {
                .expected_width = constants::DEFAULT_WIDTH,
            }
        },
    };
}

#endif /* __WORLD_GET_WIDTH_TEST_HPP__ */
