
#include <gtest/gtest.h>
#include <sstream>

#include "TerminalRenderer.hpp"
#include "TerminalRenderer_render_tests.hpp"

using namespace std;

namespace frontier::unit_test::terminal_render
{
    using frontier::core::simulation::Simulation;
    using frontier::rendering::terminal_renderer::TerminalRenderer;

    class TerminalRendererTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::TerminalRendererScenario>
    {
    };

    TEST_P(TerminalRendererTest, )
    {
        const auto& scenario = GetParam();

        const Simulation simulation(
            scenario.inputs.world_width,
            scenario.inputs.world_height,
            scenario.inputs.world_seed);

        const TerminalRenderer renderer;
        ostringstream output;

        renderer.render(simulation, output);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_world_size),
            string::npos);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_world_seed),
            string::npos);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_world_legend),
            string::npos);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_world_survivors),
            string::npos);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_world_S),
            string::npos);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_world_ID),
            string::npos);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_world_health),
            string::npos);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_world_satiety),
            string::npos);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        TerminalRendererTest,
        ::testing::ValuesIn(test_data::terminal_renderer_render_scenarios),
        [](const ::testing::TestParamInfo<test_data::TerminalRendererScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}

