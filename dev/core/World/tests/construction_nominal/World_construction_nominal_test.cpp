
#include <gtest/gtest.h>

#include "World.hpp"
#include "World_construction_nominal_test.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::world::World;
    using frontier::core::survivor::position_t;
    using frontier::core::terrain::Terrain;

    class WorldConstructionNominalTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::WorldConstructionNominalScenario>
    {
    };

    TEST_P(WorldConstructionNominalTest, ConstructsCorrectly)
    {
        const auto& scenario = GetParam();

        if (scenario.inputs.use_default == false)
        {
            EXPECT_NO_THROW(
                World world(
                    scenario.inputs.width,
                    scenario.inputs.height,
                    scenario.inputs.seed));
        }
        else
        {
            EXPECT_NO_THROW(World world{});
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        WorldConstructionNominalTest,
        ::testing::ValuesIn(test_data::world_construction_nominal_scenarios),
        [](const ::testing::TestParamInfo<test_data::WorldConstructionNominalScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
