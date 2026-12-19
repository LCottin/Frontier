#include <gtest/gtest.h>

#include "Survivor.hpp"
#include "Survivor_get_snapshot_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorGetSnapshotTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorGetSnapshotScenario>
    {
    };

    TEST_P(SurvivorGetSnapshotTest, CapturesExpectedState)
    {
        const auto& scenario = GetParam();

        Survivor survivor(
            scenario.inputs.id,
            scenario.inputs.initial_position);

        survivor.takeDamage(scenario.inputs.damage);
        survivor.reduceSatiety(scenario.inputs.satiety_reduction);
        survivor.moveTo(scenario.inputs.position);

        const auto snapshot = survivor.getSnapshot();

        EXPECT_EQ(
            snapshot.id,
            scenario.expected.id);

        EXPECT_EQ(
            snapshot.health,
            scenario.expected.health);

        EXPECT_EQ(
            snapshot.satiety,
            scenario.expected.satiety);

        EXPECT_EQ(
            snapshot.position.x,
            scenario.expected.position.x);

            EXPECT_EQ(
            snapshot.position.y,
            scenario.expected.position.y);

            EXPECT_EQ(
                snapshot.precise_position.x,
                scenario.expected.precise_position.x);

            EXPECT_EQ(
                snapshot.precise_position.y,
                scenario.expected.precise_position.y);

        survivor.moveTo(scenario.inputs.position_after_snapshot);

        EXPECT_EQ(
            snapshot.position.x,
            scenario.expected.position.x);

        EXPECT_EQ(
            snapshot.position.y,
            scenario.expected.position.y);

        EXPECT_EQ(
            snapshot.precise_position.x,
            scenario.expected.precise_position.x);

        EXPECT_EQ(
            snapshot.precise_position.y,
            scenario.expected.precise_position.y);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorGetSnapshotTest,
        ::testing::ValuesIn(test_data::survivor_get_snapshot_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorGetSnapshotScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
