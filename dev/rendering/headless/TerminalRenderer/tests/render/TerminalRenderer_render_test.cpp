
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
    using frontier::core::simulation::constants::DEFAULT_SURVIVOR_COUNT;
    using frontier::rendering::terminal_renderer::TerminalRenderer;
    using frontier::core::world::WorldConfig;

    class TerminalRendererTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::TerminalRendererScenario>
    {
    };

    TEST_P(TerminalRendererTest, )
    {
        const auto& scenario = GetParam();

        WorldConfig config{
            .width = scenario.inputs.world_width,
            .height = scenario.inputs.world_height,
            .seed = scenario.inputs.world_seed
        };

        if (scenario.inputs.verify_survivor_resources == true)
        {
            bool found_resource_seed = false;
            for (std::uint32_t seed = 0U; seed < 1000U; seed++)
            {
                const Simulation candidate(
                    WorldConfig{.width = 1U, .height = 1U, .seed = seed},
                    0U);
                if (
                    (candidate.getWorld().canMoveTo({0U, 0U}) == true)
                    && (candidate.getWorld().getCell(0U, 0U).hasResources() == true))
                {
                    config.seed = seed;
                    found_resource_seed = true;
                    break;
                }
            }
            ASSERT_TRUE(found_resource_seed);
        }

        const std::size_t survivor_count =
            scenario.inputs.verify_survivor_resources == true
                ? 1U
                : DEFAULT_SURVIVOR_COUNT;
        Simulation simulation(config, survivor_count);

        if (scenario.inputs.verify_survivor_resources == true)
        {
            auto* survivor = simulation.findSurvivorById(0U);
            ASSERT_NE(survivor, nullptr);
            survivor->moveTo({0U, 0U});
        }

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

        if (scenario.inputs.verify_survivor_resources == true)
        {
            const auto* survivor = simulation.findSurvivorById(0U);
            ASSERT_NE(survivor, nullptr);
            const auto& cell = simulation.getWorld().getCell(survivor->getPosition());

            ostringstream expected;
            expected << "Available resources:";
            for (size_t i = 0U; i < RESOURCE_COUNT; i++)
            {
                const Resource resource = static_cast<Resource>(i);
                const auto quantity = cell.getResourceQuantity(resource);
                expected << ((i == 0U) ? " " : ", ")
                    << getResourceInfo(resource).name.front() << "=" << quantity;
            }

            EXPECT_NE(output.str().find(expected.str()), string::npos);
        }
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

