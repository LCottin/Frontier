#include <gtest/gtest.h>

#include "ResourceSystem.hpp"
#include "ResourceSystem_try_gather_tests.hpp"

namespace frontier::unit_test::resource_system
{
    using frontier::core::resource_system::ResourceSystem;
    using frontier::core::survivor::Survivor;
    using frontier::core::resource::Resource;

    class ResourceSystemTryGatherTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::ResourceSystemTryGatherScenario>
    {
    };

    TEST_P(ResourceSystemTryGatherTest, )
    {
        const auto& scenario = GetParam();

        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {0, 0});

        ASSERT_EQ(
            world.getCell(0, 0).addResource(Resource::WOOD, scenario.inputs.cell_quantity),
            scenario.inputs.cell_quantity);

        ASSERT_EQ(
            survivor.getInventory().add(Resource::WOOD, scenario.inputs.inventory_prefill),
            scenario.inputs.inventory_prefill);

        const ResourceSystem system;

        EXPECT_EQ(
            system.tryGather(survivor, Resource::WOOD, scenario.inputs.requested, world),
            scenario.expected.gathered);

        EXPECT_EQ(
            world.getCell(0, 0).getResourceQuantity(Resource::WOOD),
            scenario.expected.cell_left);

        EXPECT_EQ(
            survivor.getInventory().count(Resource::WOOD),
            scenario.expected.inventory_total);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        ResourceSystemTryGatherTest,
        ::testing::ValuesIn(test_data::resource_system_try_gather_scenarios),
        [](const ::testing::TestParamInfo<test_data::ResourceSystemTryGatherScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );

    TEST(ResourceSystemTryGatherPlainTest, OtherResourcesOfTheCellAreUntouched)
    {
        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {0, 0});

        world.getCell(0, 0).addResource(Resource::WOOD, 10U);
        world.getCell(0, 0).addResource(Resource::STONE, 10U);

        const ResourceSystem system;

        EXPECT_EQ(system.tryGather(survivor, Resource::WOOD, 10U, world), 10U);

        EXPECT_EQ(world.getCell(0, 0).getResourceQuantity(Resource::STONE), 10U);
        EXPECT_EQ(survivor.getInventory().count(Resource::STONE), 0U);
    }

    TEST(ResourceSystemTryGatherPlainTest, SurvivorOutsideTheWorldGathersNothing)
    {
        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {5, 5});

        world.getCell(0, 0).addResource(Resource::WOOD, 10U);

        const ResourceSystem system;

        EXPECT_EQ(system.tryGather(survivor, Resource::WOOD, 10U, world), 0U);

        EXPECT_EQ(world.getCell(0, 0).getResourceQuantity(Resource::WOOD), 10U);
        EXPECT_TRUE(survivor.getInventory().isEmpty());
    }

    TEST(ResourceSystemTryGatherPlainTest, SurvivorOnWaterGathersNothing)
    {
        auto     world = test_data::makeWaterWorld();
        Survivor survivor(0, {0, 0});

        world.getCell(0, 0).addResource(Resource::WOOD, 10U);

        const ResourceSystem system;

        EXPECT_EQ(system.tryGather(survivor, Resource::WOOD, 10U, world), 0U);

        EXPECT_EQ(world.getCell(0, 0).getResourceQuantity(Resource::WOOD), 10U);
        EXPECT_TRUE(survivor.getInventory().isEmpty());
    }

    TEST(ResourceSystemTryGatherPlainTest, InvalidResourceGathersNothing)
    {
        auto     world = test_data::makeWalkableWorld();
        Survivor survivor(0, {0, 0});

        world.getCell(0, 0).addResource(Resource::WOOD, 10U);

        const ResourceSystem system;

        EXPECT_EQ(system.tryGather(survivor, Resource::COUNT, 10U, world), 0U);
        EXPECT_TRUE(survivor.getInventory().isEmpty());
    }
}
