#include <gtest/gtest.h>

#include "World.hpp"
#include "World_can_move_to_tests.hpp"

namespace frontier::unit_test::world
{
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::survivor::position_t;
    using frontier::core::terrain::Terrain;

    class WorldCanMoveToTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldCanMoveToScenario>
    {
    };

    TEST_P(WorldCanMoveToTest, )
    {
        const World world{WorldConfig{}};
        bool found_walkable = false;
        bool found_water    = false;

        for (std::uint32_t y = 0; y < world.getHeight(); y++)
        {
            for (std::uint32_t x = 0; x < world.getWidth(); x++)
            {
                const bool can_move = world.canMoveTo({x, y});

                if (world.getCell({x, y}).getTerrain() == Terrain::WATER)
                {
                    found_water = true;
                    EXPECT_FALSE(can_move);
                }
                else
                {
                    found_walkable = true;
                    EXPECT_TRUE(can_move);
                }
            }
        }

        ASSERT_TRUE(found_walkable);
        ASSERT_TRUE(found_water);
        EXPECT_FALSE(world.canMoveTo({static_cast<std::uint32_t>(world.getWidth()), 0}));
        EXPECT_FALSE(world.canMoveTo({0, static_cast<std::uint32_t>(world.getHeight())}));
        EXPECT_FALSE(world.canMoveTo({UINT32_MAX, UINT32_MAX}));
    }

    INSTANTIATE_TEST_SUITE_P(
        Scenarios,
        WorldCanMoveToTest,
        ::testing::ValuesIn(test_data::world_can_move_to_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldCanMoveToScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
