#ifndef __WORLD_CONSTRUCTION_NOMINAL_TEST_HPP__
#define __WORLD_CONSTRUCTION_NOMINAL_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace Frontier::unit_test::world::test_data
{
    struct WorldConstructionNominalInputs
    {
        std::size_t   width;
        std::size_t   height;
        std::uint32_t seed;
        bool          use_default;
    };

    struct WorldConstructionNominalExpected
    {
        std::size_t   expected_width;
        std::size_t   expected_height;
        std::uint32_t expected_seed;
    };

    struct WorldConstructionNominalScenario
    {
        std::string_view                  name;
        WorldConstructionNominalInputs    inputs;
        WorldConstructionNominalExpected  expected;
    };

    constexpr std::array world_construction_nominal_scenarios
    {
        WorldConstructionNominalScenario
        {
            .name   = "In_range_minimal_inputs",
            .inputs =
            {
                .width       = 1,
                .height      = 1,
                .seed        = 0,
                .use_default = false
            },
            .expected =
            {
                .expected_width  = 1,
                .expected_height = 1,
                .expected_seed   = 0
            }
        },

        WorldConstructionNominalScenario
        {
            .name   = "In_range_standard_inputs",
            .inputs =
            {
                .width       = 800,
                .height      = 600,
                .seed        = 0xA5A5A5A5,
                .use_default = false
            },
            .expected =
            {
                .expected_width  = 800,
                .expected_height = 600,
                .expected_seed   = 0xA5A5A5A5
            }
        },

        WorldConstructionNominalScenario
        {
            .name   = "In_range_maximal_inputs",
            .inputs =
            {
                .width       = 1920,
                .height      = 1080,
                .seed        = UINT32_MAX,
                .use_default = false
            },
            .expected =
            {
                .expected_width  = 1920,
                .expected_height = 1080,
                .expected_seed   = UINT32_MAX
            }
        },

        WorldConstructionNominalScenario
        {
            .name   = "Default_values",
            .inputs =
            {
                .use_default = true
            },
            .expected =
            {
                .expected_width  = 800,
                .expected_height = 600,
                .expected_seed   = 0
            }
        },
    };
}

#endif /* __WORLD_CONSTRUCTION_NOMINAL_TEST_HPP__ */
