#ifndef __WORLD_GET_WIDTH_TEST_HPP__
#define __WORLD_GET_WIDTH_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace Frontier::unit_test::world::test_data
{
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
                .width       = 1,
                .use_default = false,
            },
            .expected =
            {
                .expected_width  = 1,
            }
        },

        WorldGetWidthScenario
        {
            .name   = "In_range_standard_width",
            .inputs =
            {
                .width       = 600,
                .use_default = false,
            },
            .expected =
            {
                .expected_width = 600,
            }
        },

        WorldGetWidthScenario
        {
            .name   = "In_range_maximal_width",
            .inputs =
            {
                .width       = 1920,
                .use_default = false,
            },
            .expected =
            {
                .expected_width = 1920,
            }
        },

        WorldGetWidthScenario
        {
            .name   = "Default_width",
            .inputs =
            {
                .use_default = true,
            },
            .expected =
            {
                .expected_width = 800,
            }
        },
    };
}

#endif /* __WORLD_GET_WIDTH_TEST_HPP__ */
