
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_generate_test.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::world::World;
    using frontier::core::survivor::position_t;
    using frontier::core::terrain::Terrain;

    class WorldGetWidthTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldGenerateScenario>
    {
    };

    TEST_P(WorldGetWidthTest, )
    {
        const World world;

        for (std::size_t h = 0; h < world.getHeight(); h++)
        {
            for (std::size_t w = 0; w < world.getWidth(); w++)
            {
                EXPECT_LT(
                    static_cast<std::uint8_t>(world.getCell(w, h).getTerrain()),
                    static_cast<std::uint8_t>(Terrain::COUNT));
            }
        }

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
        WorldGetWidthTest,
        ::testing::ValuesIn(test_data::world_generate_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldGenerateScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
