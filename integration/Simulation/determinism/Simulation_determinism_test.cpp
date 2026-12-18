#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_determinism_tests.hpp"

namespace frontier::integration::simulation::test_data
{
    using frontier::core::simulation::Simulation;
    using frontier::core::time::tick_t;
    using frontier::core::survivor::survivorID_t;
    using frontier::core::world::WorldConfig;

    class SimulationDeterminismTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationDeterminismScenario>
    {
    };

    TEST_P(SimulationDeterminismTest, )
    {
        const auto& scenario = GetParam();

        Simulation first(
            WorldConfig{
                .width = scenario.inputs.width,
                .height = scenario.inputs.height,
                .seed = scenario.inputs.seed
            },
            scenario.inputs.nb_survivors);

        Simulation second(
            WorldConfig{
                .width = scenario.inputs.width,
                .height = scenario.inputs.height,
                .seed = scenario.inputs.seed
            },
            scenario.inputs.nb_survivors);

        for (tick_t tick = 0; tick < scenario.inputs.nb_ticks; tick++)
        {
            first.update();
            second.update();
        }

        ASSERT_EQ(
            first.getSurvivors().size(),
            second.getSurvivors().size());

        for (std::size_t i = 0; i < first.getSurvivors().size(); i++)
        {
            const auto& lhs = first.getSurvivors()[i];
            const auto& rhs = second.getSurvivors()[i];

            EXPECT_EQ(
                lhs.getPosition().x,
                rhs.getPosition().x);

            EXPECT_EQ(
                lhs.getPosition().y,
                rhs.getPosition().y);

            EXPECT_EQ(
                lhs.getSatiety(),
                rhs.getSatiety());

            EXPECT_EQ(
                lhs.getHealth(),
                rhs.getHealth());
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationDeterminismTest,
        ::testing::ValuesIn(test_data::simulation_determinism_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationDeterminismScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
