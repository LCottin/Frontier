#include <gtest/gtest.h>

#include "CommandSystem.hpp"
#include "CommandSystem_apply_tests.hpp"

namespace frontier::unit_test::command_system
{
    using frontier::core::command_system::CommandSystem;
    using frontier::core::command_system::GatherCommand;
    using frontier::core::command_system::DropCommand;
    using frontier::core::resource::Resource;
    using frontier::core::simulation::Simulation;

    namespace survivor = frontier::core::survivor;
    namespace world = frontier::core::world;

    class CommandSystemApplyTest :
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::CommandSystemApplyScenario>
    {
    };

    TEST_P(CommandSystemApplyTest, )
    {
        const auto& scenario = GetParam();

        Simulation simulation(
            world::WorldConfig{.width = 1U, .height = 1U, .seed = 0U},
            1U);

        for (world::seed_t seed = 0U; seed < 1000U; seed++)
        {
            simulation = Simulation(
                world::WorldConfig{.width = 1U, .height = 1U, .seed = seed},
                1U);
            if (simulation.getWorld().canMoveTo({0U, 0U}))
            {
                break;
            }
        }

        world::World &mutableWorld         = const_cast<world::World &>(simulation.getWorld());
        frontier::core::cell::Cell &ground = mutableWorld.getCell(0U, 0U);

        for (std::size_t i = 0U; i < frontier::core::resource::constants::RESOURCE_COUNT; i++)
        {
            ground.takeResource(static_cast<Resource>(i), UINT32_MAX);
        }

        const survivor::survivorID_t id = simulation.getSurvivors().front().getID();
        survivor::Survivor *target      = simulation.findSurvivorById(id);

        ASSERT_NE(target, nullptr);
        target->moveTo({0U, 0U});

        if (scenario.inputs.ground_quantity > 0U)
        {
            ASSERT_EQ(
                ground.addResource(
                    scenario.inputs.resource == Resource::COUNT
                        ? Resource::WOOD
                        : scenario.inputs.resource,
                    scenario.inputs.ground_quantity),
                scenario.inputs.ground_quantity);
        }

        if (scenario.inputs.inventory_quantity > 0U)
        {
            ASSERT_EQ(
                target->getInventory().add(
                    scenario.inputs.inventory_resource,
                    scenario.inputs.inventory_quantity),
                scenario.inputs.inventory_quantity);
        }

        const survivor::survivorID_t commandID = scenario.inputs.known_survivor ? id : UINT32_MAX;
        CommandSystem system(simulation);

        const frontier::core::command_system::CommandResult result =
            scenario.inputs.action == test_data::Action::GATHER
                ? system.execute(GatherCommand{
                    commandID,
                    scenario.inputs.resource,
                    scenario.inputs.requested})
                : system.execute(DropCommand{
                    commandID,
                    scenario.inputs.resource,
                    scenario.inputs.requested});

        EXPECT_EQ(result.status, scenario.expected.status);
        EXPECT_EQ(result.moved, scenario.expected.moved);

        const Resource expectedGroundResource =
            scenario.inputs.resource == Resource::COUNT
                ? Resource::WOOD
                : scenario.inputs.resource;
        EXPECT_EQ(
            ground.getResourceQuantity(expectedGroundResource),
            scenario.expected.ground_left);

        if ((scenario.inputs.inventory_quantity > 0U) || (scenario.inputs.action == test_data::Action::DROP))
        {
            const Resource inventoryResource =
                scenario.inputs.resource == Resource::COUNT
                    ? scenario.inputs.inventory_resource
                    : scenario.inputs.resource;
            EXPECT_EQ(
                target->getInventory().count(inventoryResource),
                scenario.expected.inventory_left);
        }
    }

    INSTANTIATE_TEST_SUITE_P(
        Scenarios,
        CommandSystemApplyTest,
        ::testing::ValuesIn(test_data::command_system_apply_scenarios),
        [](const ::testing::TestParamInfo<test_data::CommandSystemApplyScenario> &scenario_info)
        {
            return std::string(scenario_info.param.name);
        });
}
