#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_update_needs_tests.hpp"

namespace frontier::integration::simulation::test_data
{
    using frontier::core::simulation::Simulation;
    using frontier::core::time::tick_t;
    using frontier::core::survivor::Survivor;
    using frontier::core::survivor::survivorID_t;
    using frontier::core::movement_system::Direction;
    using frontier::core::world::World;

    class SimulationUpdateNeedsTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationUpdateNeedsScenario>
    {
    };

    TEST_P(SimulationUpdateNeedsTest, )
    {
        const auto& scenario = GetParam();

        Simulation simulation;

        for (tick_t tick = 0; tick < scenario.inputs.nb_ticks; tick++)
        {
            simulation.update();
        }

        const std::vector<Survivor>& survivors = simulation.getSurvivors();

        ASSERT_EQ(
            survivors.size(),
            10);

        for (Survivor survivor : survivors)
        {
            EXPECT_TRUE(survivor.isAlive());

            EXPECT_EQ(
                survivor.getSatiety(),
                scenario.expected.satiety);

            EXPECT_EQ(
                survivor.getHealth(),
                scenario.expected.health);
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationUpdateNeedsTest,
        ::testing::ValuesIn(test_data::simulation_update_needs_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationUpdateNeedsScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
