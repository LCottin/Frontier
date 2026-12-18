
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_same_cells.hpp"

namespace frontier::integration::world::test_data
{
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;

    class WorldSameCellsTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldSameCellsScenario>
    {
    };

    TEST_P(WorldSameCellsTest, )
    {
        const auto& scenario = GetParam();

        World world1(
            WorldConfig{
                .width = scenario.inputs.width,
                .height = scenario.inputs.height,
                .seed = scenario.inputs.seed
            });

        World world2(
            WorldConfig{
                .width = scenario.inputs.width,
                .height = scenario.inputs.height,
                .seed = scenario.inputs.seed
            });

        for (std::size_t h = 0; h < world1.getHeight(); h++)
        {
            for (std::size_t w = 0; w < world1.getWidth(); w++)
            {
                const auto &cell1 = world1.getCell(w, h);
                const auto &cell2 = world2.getCell(w, h);

                EXPECT_EQ(
                    static_cast<uint8_t>(cell1.getTerrain()),
                    static_cast<uint8_t>(cell2.getTerrain()));

                for (std::size_t i = 0; i < frontier::core::resource::constants::RESOURCE_COUNT; i++)
                {
                    const auto resource = static_cast<frontier::core::resource::Resource>(i);

                    EXPECT_EQ(
                        cell1.getResourceQuantity(resource),
                        cell2.getResourceQuantity(resource));
                }
            }
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        WorldSameCellsTest,
        ::testing::ValuesIn(test_data::world_same_cells_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldSameCellsScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
