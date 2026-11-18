#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_remove_dead_tests.hpp"

namespace frontier::integration::simulation::test_data
{
    using frontier::core::simulation::Simulation;
    using frontier::core::time::tick_t;
    using frontier::core::survivor::Survivor;
    using frontier::core::survivor::survivorID_t;
    using frontier::core::movement_system::Direction;
    using frontier::core::world::World;

    class SimulationRemoveDeadTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationRemoveDeadScenario>
    {
    };

    TEST_P(SimulationRemoveDeadTest, )
    {
        const auto& scenario = GetParam();

        Simulation simulation;

        for (tick_t tick = 0; tick < scenario.inputs.nb_ticks; tick++)
        {
            simulation.update();
        }

        const std::vector<Survivor>& survivors = simulation.getSurvivors();

        EXPECT_TRUE(survivors.empty());

    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationRemoveDeadTest,
        ::testing::ValuesIn(test_data::simulation_remove_dead_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationRemoveDeadScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
