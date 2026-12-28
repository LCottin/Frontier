#ifndef __WORLD_FIND_SPAWN_CELL_TEST_HPP__
#define __WORLD_FIND_SPAWN_CELL_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::unit_test::world::test_data
{
    struct WorldFindSpawnCellInputs
    {
        std::size_t   width;
        std::size_t   height;
        std::uint32_t seed;
    };

    struct WorldFindSpawnCellScenario
    {
        std::string_view             name;
        WorldFindSpawnCellInputs     inputs;
    };

    constexpr std::array world_find_spawn_cell_scenarios
    {
        WorldFindSpawnCellScenario
        {
            .name   = "Default_dimensions",
            .inputs =
            {
                .width  = 64U,
                .height = 64U,
                .seed   = 141U
            }
        },

        WorldFindSpawnCellScenario
        {
            .name   = "Rectangular_world",
            .inputs =
            {
                .width  = 48U,
                .height = 32U,
                .seed   = 42U
            }
        },

        WorldFindSpawnCellScenario
        {
            .name   = "Alternate_seed",
            .inputs =
            {
                .width  = 32U,
                .height = 24U,
                .seed   = 7U
            }
        }
    };
}

#endif /* __WORLD_FIND_SPAWN_CELL_TEST_HPP__ */
