#ifndef __WORLD_GET_HEIGHT_TEST_HPP__
#define __WORLD_GET_HEIGHT_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::unit_test::world::test_data
{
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
                .height      = 1,
                .use_default = false,
            },
            .expected =
            {
                .expected_height  = 1,
            }
        },

        WorldGetHeightScenario
        {
            .name   = "In_range_standard_height",
            .inputs =
            {
                .height      = 800,
                .use_default = false,
            },
            .expected =
            {
                .expected_height = 800,
            }
        },

        WorldGetHeightScenario
        {
            .name   = "In_range_maximal_height",
            .inputs =
            {
                .height      = 1080,
                .use_default = false,
            },
            .expected =
            {
                .expected_height = 1080,
            }
        },

        WorldGetHeightScenario
        {
            .name   = "Default_height",
            .inputs =
            {
                .use_default = true,
            },
            .expected =
            {
                .expected_height = 600,
            }
        },
    };
}

#endif /* __WORLD_GET_HEIGHT_TEST_HPP__ */
