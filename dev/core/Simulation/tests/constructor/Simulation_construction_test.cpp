#include <gtest/gtest.h>
#include <sstream>

#include "Simulation.hpp"
#include "Simulation_construction_tests.hpp"

using namespace std;

namespace frontier::unit_test::simulation
{
    using frontier::core::simulation::Simulation;
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::survivor::Survivor;
    using frontier::core::survivor::survivorID_t;

    class SimulationConstructionTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationConstructionScenario>
    {
    };

    TEST_P(SimulationConstructionTest, )
    {
        const auto& scenario = GetParam();

        const Simulation simulation(
            WorldConfig{
                .width = scenario.inputs.world_width,
                .height = scenario.inputs.world_height,
                .seed = scenario.inputs.world_seed
            },
            scenario.inputs.nb_survivors);

        const World& world    = simulation.getWorld();

        EXPECT_EQ(
            world.getHeight(),
            scenario.expected.world_height);

        EXPECT_EQ(
            world.getWidth(),
            scenario.expected.world_width);

        EXPECT_EQ(
            world.getSeed(),
            scenario.expected.world_seed);

        const auto& survivors = simulation.getSurvivors();

        EXPECT_EQ(
            survivors.size(),
            scenario.expected.nb_survivors);

        for (survivorID_t id = 0; id < survivors.size(); id++)
        {
            const Survivor survivor = survivors[id];
            EXPECT_EQ(
                survivor.getID(),
                id);
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationConstructionTest,
        ::testing::ValuesIn(test_data::simulation_construction_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationConstructionScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}

