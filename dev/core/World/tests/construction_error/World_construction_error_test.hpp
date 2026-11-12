#ifndef __WORLD_CONSTRUCTION_ERROR_TEST_HPP__
#define __WORLD_CONSTRUCTION_ERROR_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::unit_test::world::test_data
{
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
                .width  = 0,
                .height = 1,
                .seed   = 0
            },
        },

        WorldConstructionErrorScenario
        {
            .name   = "Out_of_range_maximal_width",
            .inputs =
            {
                .width  = 1921,
                .height = 1,
                .seed   = 0
            },
        },

        WorldConstructionErrorScenario
        {
            .name   = "Out_of_range_minimal_height",
            .inputs =
            {
                .width  = 1,
                .height = 0,
                .seed   = 0
            },
        },

        WorldConstructionErrorScenario
        {
            .name   = "Out_of_range_maximal_height",
            .inputs =
            {
                .width  = 1,
                .height = 1081,
                .seed   = 0
            },
        }
    };
}

#endif /* __WORLD_CONSTRUCTION_ERROR_TEST_HPP__ */
