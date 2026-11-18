#include <gtest/gtest.h>
#include <sstream>

#include "Simulation.hpp"
#include "Simulation_try_move_survivor_tests.hpp"

using namespace std;

namespace frontier::unit_test::simulation
{
    using frontier::core::simulation::Simulation;
    using frontier::core::world::World;
    using frontier::core::survivor::Survivor;
    using frontier::core::survivor::survivorID_t;

    class SimulationTryMoveSurvivorTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationTryMoveSurvivorScenario>
    {
    };

    TEST_P(SimulationTryMoveSurvivorTest, )
    {
        const auto& scenario = GetParam();

        Simulation simulation;

        EXPECT_FALSE(simulation.tryMoveSurvivor(UINT32_MAX, scenario.inputs.direction));
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationTryMoveSurvivorTest,
        ::testing::ValuesIn(test_data::simulation_try_move_survivor_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationTryMoveSurvivorScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}

