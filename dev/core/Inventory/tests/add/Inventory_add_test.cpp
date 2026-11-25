#include <gtest/gtest.h>

#include <algorithm>

#include "Inventory.hpp"
#include "Inventory_add_tests.hpp"

namespace frontier::unit_test::inventory
{
    using frontier::core::inventory::Inventory;
    using frontier::core::resource::Resource;

    static std::size_t usedSlots(const Inventory &inventory)
    {
        const auto &slots = inventory.getSlots();

        return static_cast<std::size_t>(std::count_if(
                    slots.begin(),
                    slots.end(),
                    [](const auto &slot) { return slot.has_value(); }));
    }

    class InventoryAddTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::InventoryAddScenario>
    {
    };

    TEST_P(InventoryAddTest, )
    {
        const auto& scenario = GetParam();

        Inventory inventory;

        ASSERT_EQ(
            inventory.add(Resource::WOOD, scenario.inputs.prefill),
            scenario.inputs.prefill);

        EXPECT_EQ(
            inventory.add(Resource::WOOD, scenario.inputs.quantity),
            scenario.expected.added);

        EXPECT_EQ(
            inventory.count(Resource::WOOD),
            scenario.expected.total);

        EXPECT_EQ(
            usedSlots(inventory),
            scenario.expected.used_slots);

        /* An occupied slot is never empty nor above the max stack */
        for (const auto &slot : inventory.getSlots())
        {
            if (slot.has_value())
            {
                EXPECT_GT(slot->quantity, 0U);
                EXPECT_LE(slot->quantity, test_data::STACK);
            }
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        InventoryAddTest,
        ::testing::ValuesIn(test_data::inventory_add_scenarios),
        [](const ::testing::TestParamInfo<test_data::InventoryAddScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );

    TEST(InventoryAddPlainTest, InvalidResourceIsRejected)
    {
        Inventory inventory;

        EXPECT_EQ(inventory.add(Resource::COUNT, 5U), 0U);
        EXPECT_TRUE(inventory.isEmpty());
    }

    TEST(InventoryAddPlainTest, DifferentResourcesUseSeparateStacks)
    {
        Inventory inventory;

        EXPECT_EQ(inventory.add(Resource::WOOD, 5U), 5U);
        EXPECT_EQ(inventory.add(Resource::STONE, 7U), 7U);

        EXPECT_EQ(usedSlots(inventory), 2U);
        EXPECT_EQ(inventory.count(Resource::WOOD), 5U);
        EXPECT_EQ(inventory.count(Resource::STONE), 7U);
    }

    TEST(InventoryAddPlainTest, FullInventoryRejectsAnotherResource)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::WOOD, test_data::CAPACITY), test_data::CAPACITY);

        EXPECT_EQ(inventory.add(Resource::STONE, 1U), 0U);
        EXPECT_EQ(inventory.count(Resource::WOOD), test_data::CAPACITY);
        EXPECT_EQ(inventory.count(Resource::STONE), 0U);
    }
}
