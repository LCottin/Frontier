
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_get_height_test.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::world::World;
    using frontier::core::survivor::position_t;
    using frontier::core::terrain::Terrain;

    namespace constants = frontier::core::world::constants;

    class WorldGetHeightTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldGetHeightScenario>
    {
    };

    TEST_P(WorldGetHeightTest, )
    {
        const auto& scenario = GetParam();

        const World world = [&]() -> World
        {
            if (scenario.inputs.use_default == false)
            {
                return World{
                        constants::MIN_WIDTH,
                        scenario.inputs.height,
                        constants::DEFAULT_SEED};
            }

            return World{};
        }();

        EXPECT_EQ(
            world.getHeight(),
            scenario.expected.expected_height);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        WorldGetHeightTest,
        ::testing::ValuesIn(test_data::world_get_height_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldGetHeightScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
