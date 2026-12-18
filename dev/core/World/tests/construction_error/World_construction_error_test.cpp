
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_construction_error_test.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::survivor::position_t;

    class WorldConstructionErrorTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldConstructionErrorScenario>
    {
    };

    TEST_P(WorldConstructionErrorTest, )
    {
        const auto& scenario = GetParam();

        EXPECT_THROW(
            {
                World world(
                    WorldConfig{
                        .width = scenario.inputs.width,
                        .height = scenario.inputs.height,
                        .seed = scenario.inputs.seed
                    });
            },
            std::invalid_argument);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        WorldConstructionErrorTest,
        ::testing::ValuesIn(test_data::world_construction_error_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldConstructionErrorScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
