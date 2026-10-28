
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_get_seed_test.hpp"

namespace Frontier::unit_test::world::test_data
{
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
                        1,
                        1,
                        scenario.inputs.seed};
            }

            return World{};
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
        [](const ::testing::TestParamInfo<test_data::WorldGetSeedScenario>& info)
        {
            return std::string(info.param.name);
        }
    );
}
