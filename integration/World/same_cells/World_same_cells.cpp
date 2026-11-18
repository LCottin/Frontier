
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_same_cells.hpp"

namespace frontier::integration::world::test_data
{
    using frontier::core::world::World;

    class WorldSameCellsTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldSameCellsScenario>
    {
    };

    TEST_P(WorldSameCellsTest, )
    {
        const auto& scenario = GetParam();

        World world1(
            scenario.inputs.width,
            scenario.inputs.height,
            scenario.inputs.seed);

        World world2(
            scenario.inputs.width,
            scenario.inputs.height,
            scenario.inputs.seed);

        for (std::size_t h = 0; h < world1.getHeight(); h++)
        {
            for (std::size_t w = 0; w < world1.getWidth(); w++)
            {
                EXPECT_EQ(
                    static_cast<uint8_t>(world1.getCell(w, h)),
                    static_cast<uint8_t>(world2.getCell(w, h)));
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
