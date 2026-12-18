
#include <gtest/gtest.h>
#include <sstream>

#include "Resource.hpp"
#include "TerminalRenderer.hpp"
#include "TerminalRenderer_render_tests.hpp"

using namespace std;

namespace frontier::unit_test::terminal_render
{
    using frontier::core::resource::Resource;
    using frontier::core::resource::constants::RESOURCE_COUNT;
    using frontier::core::resource::getResourceInfo;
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
            frontier::core::world::WorldConfig{
                .width = scenario.inputs.world_width,
                .height = scenario.inputs.world_height,
                .seed = scenario.inputs.world_seed
            });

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
            output.str().find(scenario.expected.tag_world_resources),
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

        EXPECT_NE(
            output.str().find(scenario.expected.tag_survivor_inventory),
            string::npos);

        EXPECT_NE(
            output.str().find(scenario.expected.tag_survivor_resources),
            string::npos);
    }

    TEST(TerminalRendererRenderTest, DisplaysResourcesFromSurvivorCell)
    {
        std::uint32_t seed = 0U;
        for (; seed < 1000U; seed++)
        {
            const Simulation candidate(
                frontier::core::world::WorldConfig{.width = 1U, .height = 1U, .seed = seed},
                0U);
            if (candidate.getWorld().getCell(0U, 0U).hasResources() == true)
            {
                break;
            }
        }
        ASSERT_LT(seed, 1000U);

        const Simulation simulation(
            frontier::core::world::WorldConfig{.width = 1U, .height = 1U, .seed = seed},
            1U);
        const auto& survivor = simulation.getSurvivors().front();
        const auto& cell = simulation.getWorld().getCell(survivor.getPosition());

        ostringstream expected;
        expected << "Available resources:";
        for (size_t i = 0U; i < RESOURCE_COUNT; i++)
        {
            const Resource resource = static_cast<Resource>(i);
            const auto quantity = cell.getResourceQuantity(resource);
            expected << ((i == 0U) ? " " : ", ")
                << getResourceInfo(resource).name.front() << "=" << quantity;
        }

        const TerminalRenderer renderer;
        ostringstream output;
        renderer.render(simulation, output);

        const string rendered = output.str();
        EXPECT_NE(rendered.find(expected.str()), string::npos);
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

