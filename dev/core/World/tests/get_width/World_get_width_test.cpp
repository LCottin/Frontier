
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_get_width_test.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::survivor::position_t;

    namespace constants = frontier::core::world::constants;

    class WorldGetWidthTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldGetWidthScenario>
    {
    };

    TEST_P(WorldGetWidthTest, )
    {
        const auto& scenario = GetParam();

        const World world = [&]() -> World
        {
            if (scenario.inputs.use_default == false)
            {
                return World{
                    WorldConfig{
                        .width = scenario.inputs.width,
                        .height = constants::MIN_HEIGHT,
                        .seed = constants::DEFAULT_SEED
                    }};
            }

            return World{WorldConfig{}};
        }();

        EXPECT_EQ(
            world.getWidth(),
            scenario.expected.expected_width);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        WorldGetWidthTest,
        ::testing::ValuesIn(test_data::world_get_width_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldGetWidthScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
