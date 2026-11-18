#ifndef __WORLD_GET_SEED_TEST_HPP__
#define __WORLD_GET_SEED_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::world::seed_t;

    namespace constants = frontier::core::world::constants;

    struct WorldGetSeedInputs
    {
        seed_t        seed;
        bool          use_default;
    };

    struct WorldGetSeedExpected
    {
        std::size_t   expected_seed;
    };

    struct WorldGetSeedScenario
    {
        std::string_view      name;
        WorldGetSeedInputs    inputs;
        WorldGetSeedExpected  expected;
    };

    constexpr std::array world_get_seed_scenarios
    {
        WorldGetSeedScenario
        {
            .name   = "In_range_minimal_seed",
            .inputs =
            {
                .seed        = constants::DEFAULT_SEED,
                .use_default = false,
            },
            .expected =
            {
                .expected_seed  = constants::DEFAULT_SEED,
            }
        },

        WorldGetSeedScenario
        {
            .name   = "In_range_standard_seed",
            .inputs =
            {
                .seed        = UINT32_MAX/2,
                .use_default = false,
            },
            .expected =
            {
                .expected_seed = UINT32_MAX/2,
            }
        },

        WorldGetSeedScenario
        {
            .name   = "In_range_maximal_seed",
            .inputs =
            {
                .seed        = UINT32_MAX,
                .use_default = false,
            },
            .expected =
            {
                .expected_seed = UINT32_MAX,
            }
        },

        WorldGetSeedScenario
        {
            .name   = "Default_seed",
            .inputs =
            {
                .seed        = 0,
                .use_default = true,
            },
            .expected =
            {
                .expected_seed = constants::DEFAULT_SEED,
            }
        },
    };
}

#endif /* __WORLD_GET_SEED_TEST_HPP__ */
