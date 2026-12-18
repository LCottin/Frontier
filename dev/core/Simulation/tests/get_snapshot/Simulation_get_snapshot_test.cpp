#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_get_snapshot_tests.hpp"

namespace frontier::unit_test::simulation
{
    using frontier::core::simulation::Simulation;
    using frontier::core::world::WorldConfig;

    class SimulationGetSnapshotTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationGetSnapshotScenario>
    {
    };

    TEST_P(SimulationGetSnapshotTest, )
    {
        const auto& scenario = GetParam();

        Simulation simulation(
            WorldConfig{
                .width = scenario.inputs.world_width,
                .height = scenario.inputs.world_height,
                .seed = scenario.inputs.world_seed
            },
            scenario.inputs.nb_survivors);

        for (frontier::core::time::tick_t tick = 0; tick < scenario.inputs.nb_updates; tick++)
        {
            simulation.update();
        }

        const auto snapshot   = simulation.getSnapshot();
        const auto& survivors = simulation.getSurvivors();

        ASSERT_EQ(
            snapshot.tick,
            scenario.expected.tick);

        ASSERT_EQ(
            snapshot.survivors_snapshot.size(),
            scenario.expected.nb_survivors);

        ASSERT_EQ(
            survivors.size(),
            scenario.expected.nb_survivors);

        for (std::size_t i = 0; i < survivors.size(); i++)
        {
            const auto& survivor_snapshot = snapshot.survivors_snapshot[i];

            EXPECT_EQ(
                survivor_snapshot.id,
                survivors[i].getID());

            EXPECT_EQ(
                survivor_snapshot.health,
                scenario.expected.health);

            EXPECT_EQ(
                survivor_snapshot.satiety,
                scenario.expected.satiety);

            EXPECT_EQ(
                survivor_snapshot.position.x,
                scenario.expected.position.x);

            EXPECT_EQ(
                survivor_snapshot.position.y,
                scenario.expected.position.y);
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationGetSnapshotTest,
        ::testing::ValuesIn(test_data::simulation_get_snapshot_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationGetSnapshotScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
