
#include <array>
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_generate_test.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::world::World;
    using frontier::core::terrain::Terrain;

    class WorldGenerateTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldGenerateScenario>
    {
    };

    TEST_P(WorldGenerateTest, )
    {
        const World world(
            frontier::core::world::constants::DEFAULT_WIDTH,
            frontier::core::world::constants::DEFAULT_HEIGHT,
            frontier::core::world::constants::DEFAULT_SEED);

        const World repeated(
            frontier::core::world::constants::DEFAULT_WIDTH,
            frontier::core::world::constants::DEFAULT_HEIGHT,
            frontier::core::world::constants::DEFAULT_SEED);

        std::array<std::size_t, static_cast<std::size_t>(Terrain::COUNT)> terrain_counts{};
        std::size_t matching_neighbors = 0U;
        std::size_t neighbour_pairs    = 0U;

        for (std::size_t h = 0; h < world.getHeight(); h++)
        {
            for (std::size_t w = 0; w < world.getWidth(); w++)
            {
                const Terrain terrain = world.getCell(w, h).getTerrain();
                EXPECT_LT(
                    static_cast<std::uint8_t>(terrain),
                    static_cast<std::uint8_t>(Terrain::COUNT));
                EXPECT_EQ(terrain, repeated.getCell(w, h).getTerrain());
                ++terrain_counts[static_cast<std::size_t>(terrain)];

                if ((w + 1U) < world.getWidth())
                {
                    neighbour_pairs++;
                    matching_neighbors +=
                        (terrain == world.getCell(w + 1U, h).getTerrain()) ? 1U : 0U;
                }

                if ((h + 1U) < world.getHeight())
                {
                    neighbour_pairs++;
                    matching_neighbors +=
                        (terrain == world.getCell(w, h + 1U).getTerrain()) ? 1U : 0U;
                }
            }
        }

        EXPECT_GT(terrain_counts[static_cast<std::size_t>(Terrain::GRASS)], 0U);
        EXPECT_GT(terrain_counts[static_cast<std::size_t>(Terrain::WATER)], 0U);
        EXPECT_GT(terrain_counts[static_cast<std::size_t>(Terrain::FOREST)], 0U);

        EXPECT_GT(matching_neighbors * 100U, neighbour_pairs * 60U);

        EXPECT_THROW(
            world.getCell(world.getWidth(), 0),
            std::out_of_range);

        EXPECT_THROW(
            world.getCell(0, world.getHeight()),
            std::out_of_range);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        WorldGenerateTest,
        ::testing::ValuesIn(test_data::world_generate_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldGenerateScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
