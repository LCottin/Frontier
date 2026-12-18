
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_get_seed_test.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::survivor::position_t;

    namespace constants = frontier::core::world::constants;

    class WorldGetSeedTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldGetSeedScenario>
    {
    };

    TEST_P(WorldGetSeedTest, )
    {
        const auto& scenario = GetParam();

        const World world = [&]() -> World
        {
            if (scenario.inputs.use_default == false)
            {
                return World{
                    WorldConfig{
                        .width = constants::MIN_WIDTH,
                        .height = constants::MIN_HEIGHT,
                        .seed = scenario.inputs.seed
                    }};
            }

            return World{WorldConfig{}};
        }();

        EXPECT_EQ(
            world.getSeed(),
            scenario.expected.expected_seed);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        WorldGetSeedTest,
        ::testing::ValuesIn(test_data::world_get_seed_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldGetSeedScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
