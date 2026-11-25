#include <gtest/gtest.h>

#include "ResourceSystem.hpp"
#include "ResourceSystem_try_drop_tests.hpp"

namespace frontier::unit_test::resource_system
{
    using frontier::core::resource_system::ResourceSystem;
    using frontier::core::survivor::Survivor;
    using frontier::core::resource::Resource;

    class ResourceSystemTryDropTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::ResourceSystemTryDropScenario>
    {
    };

    TEST_P(ResourceSystemTryDropTest, )
    {
        const auto& scenario = GetParam();

        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {0, 0});

        ASSERT_EQ(
            world.getCell(0, 0).addResource(Resource::WOOD, scenario.inputs.cell_prefill),
            scenario.inputs.cell_prefill);

        ASSERT_EQ(
            survivor.getInventory().add(Resource::WOOD, scenario.inputs.inventory_quantity),
            scenario.inputs.inventory_quantity);

        const ResourceSystem system;

        EXPECT_EQ(
            system.tryDrop(survivor, Resource::WOOD, scenario.inputs.requested, world),
            scenario.expected.dropped);

        EXPECT_EQ(
            survivor.getInventory().count(Resource::WOOD),
            scenario.expected.inventory_left);

        EXPECT_EQ(
            world.getCell(0, 0).getResourceQuantity(Resource::WOOD),
            scenario.expected.cell_total);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        ResourceSystemTryDropTest,
        ::testing::ValuesIn(test_data::resource_system_try_drop_scenarios),
        [](const ::testing::TestParamInfo<test_data::ResourceSystemTryDropScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );

    TEST(ResourceSystemTryDropPlainTest, OtherResourcesOfTheInventoryAreUntouched)
    {
        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {0, 0});

        survivor.getInventory().add(Resource::WOOD, 10U);
        survivor.getInventory().add(Resource::STONE, 10U);

        const ResourceSystem system;

        EXPECT_EQ(system.tryDrop(survivor, Resource::WOOD, 10U, world), 10U);

        EXPECT_EQ(survivor.getInventory().count(Resource::STONE), 10U);
        EXPECT_EQ(world.getCell(0, 0).getResourceQuantity(Resource::STONE), 0U);
    }

    TEST(ResourceSystemTryDropPlainTest, GatherThenDropRestoresTheCell)
    {
        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {0, 0});

        world.getCell(0, 0).addResource(Resource::FIBER, 12U);

        const ResourceSystem system;

        ASSERT_EQ(system.tryGather(survivor, Resource::FIBER, 12U, world), 12U);
        ASSERT_EQ(world.getCell(0, 0).getResourceQuantity(Resource::FIBER), 0U);

        EXPECT_EQ(system.tryDrop(survivor, Resource::FIBER, 12U, world), 12U);

        EXPECT_EQ(world.getCell(0, 0).getResourceQuantity(Resource::FIBER), 12U);
        EXPECT_TRUE(survivor.getInventory().isEmpty());
    }

    TEST(ResourceSystemTryDropPlainTest, SurvivorOutsideTheWorldDropsNothing)
    {
        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {5, 5});

        survivor.getInventory().add(Resource::WOOD, 10U);

        const ResourceSystem system;

        EXPECT_EQ(system.tryDrop(survivor, Resource::WOOD, 10U, world), 0U);

        EXPECT_EQ(survivor.getInventory().count(Resource::WOOD), 10U);
        EXPECT_FALSE(world.getCell(0, 0).hasResources());
    }

    TEST(ResourceSystemTryDropPlainTest, SurvivorOnWaterDropsNothing)
    {
        auto     world = test_data::makeWaterWorld();
        Survivor survivor(0, {0, 0});

        survivor.getInventory().add(Resource::WOOD, 10U);

        const ResourceSystem system;

        EXPECT_EQ(system.tryDrop(survivor, Resource::WOOD, 10U, world), 0U);

        EXPECT_EQ(survivor.getInventory().count(Resource::WOOD), 10U);
        EXPECT_FALSE(world.getCell(0, 0).hasResources());
    }

    TEST(ResourceSystemTryDropPlainTest, InvalidResourceDropsNothing)
    {
        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {0, 0});

        survivor.getInventory().add(Resource::WOOD, 10U);

        const ResourceSystem system;

        EXPECT_EQ(system.tryDrop(survivor, Resource::COUNT, 10U, world), 0U);
        EXPECT_EQ(survivor.getInventory().count(Resource::WOOD), 10U);
    }
}
