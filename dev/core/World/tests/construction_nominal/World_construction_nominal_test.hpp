#ifndef __WORLD_CONSTRUCTION_NOMINAL_TEST_HPP__
#define __WORLD_CONSTRUCTION_NOMINAL_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::unit_test::world::test_data
{
    namespace constants = frontier::core::world::constants;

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
                .width       = constants::MIN_WIDTH,
                .height      = constants::MIN_HEIGHT,
                .seed        = constants::DEFAULT_SEED,
                .use_default = false
            },
            .expected =
            {
                .expected_width  = constants::MIN_WIDTH,
                .expected_height = constants::MIN_HEIGHT,
                .expected_seed   = constants::DEFAULT_SEED
            }
        },

        WorldConstructionNominalScenario
        {
            .name   = "In_range_standard_inputs",
            .inputs =
            {
                .width       = constants::DEFAULT_WIDTH,
                .height      = constants::DEFAULT_HEIGHT,
                .seed        = 0xA5A5A5A5,
                .use_default = false
            },
            .expected =
            {
                .expected_width  = constants::DEFAULT_WIDTH,
                .expected_height = constants::DEFAULT_HEIGHT,
                .expected_seed   = 0xA5A5A5A5
            }
        },

        WorldConstructionNominalScenario
        {
            .name   = "In_range_maximal_inputs",
            .inputs =
            {
                .width       = constants::MAX_WIDTH,
                .height      = constants::MAX_HEIGHT,
                .seed        = UINT32_MAX,
                .use_default = false
            },
            .expected =
            {
                .expected_width  = constants::MAX_WIDTH,
                .expected_height = constants::MAX_HEIGHT,
                .expected_seed   = UINT32_MAX
            }
        },

        WorldConstructionNominalScenario
        {
            .name   = "Default_values",
            .inputs =
            {
                .width       = 0,
                .height      = 0,
                .seed        = 0,
                .use_default = true
            },
            .expected =
            {
                .expected_width  = constants::DEFAULT_WIDTH,
                .expected_height = constants::DEFAULT_HEIGHT,
                .expected_seed   = constants::DEFAULT_SEED
            }
        },
    };
}

#endif /* __WORLD_CONSTRUCTION_NOMINAL_TEST_HPP__ */
