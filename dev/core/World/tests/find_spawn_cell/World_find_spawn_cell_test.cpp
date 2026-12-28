#include <gtest/gtest.h>

#include "World.hpp"
#include "World_find_spawn_cell_test.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::terrain::Terrain;
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;

    class WorldFindSpawnCellTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldFindSpawnCellScenario>
    {
    };

    TEST_P(WorldFindSpawnCellTest, FindsWalkableCellNearCenter)
    {
        const auto& scenario = GetParam();
        const World world{
            WorldConfig{
                .width  = scenario.inputs.width,
                .height = scenario.inputs.height,
                .seed   = scenario.inputs.seed
            }};

        const auto spawn = world.findSpawnCell();

        ASSERT_TRUE(spawn.has_value());
        EXPECT_LT(spawn->x, world.getWidth());
        EXPECT_LT(spawn->y, world.getHeight());

        const Terrain terrain = world.getCell(*spawn).getTerrain();
        EXPECT_TRUE((terrain == Terrain::GRASS) || (terrain == Terrain::FOREST));
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        WorldFindSpawnCellTest,
        ::testing::ValuesIn(test_data::world_find_spawn_cell_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldFindSpawnCellScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
