#ifndef __WORLD_SAME_CELLS_HPP__
#define __WORLD_SAME_CELLS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::integration::world::test_data
{
    using frontier::core::world::seed_t;

    struct WorldSameCellsInputs
    {
        std::size_t width;
        std::size_t height;
        seed_t      seed;
    };

    struct WorldSameCellsScenario
    {
        std::string_view        name;
        WorldSameCellsInputs    inputs;
    };

    constexpr std::array world_same_cells_scenarios
    {
        WorldSameCellsScenario
        {
            .name   = "Minimal_seed",
            .inputs =
            {
                .width  = UINT8_MAX,
                .height = UINT8_MAX,
                .seed   = 0
            }
        },

        WorldSameCellsScenario
        {
            .name   = "Intermediate_seed",
            .inputs =
            {
                .width  = UINT8_MAX,
                .height = UINT8_MAX,
                .seed   = UINT32_MAX / 2
            }
        },

        WorldSameCellsScenario
        {
            .name   = "Maximal_seed",
            .inputs =
            {
                .width  = 1920,
                .height = 1080,
                .seed   = UINT32_MAX
            }
        },
    };
}

#endif /* __WORLD_SAME_CELLS_HPP__ */
