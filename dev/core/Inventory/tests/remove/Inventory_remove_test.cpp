#include <gtest/gtest.h>

#include <algorithm>

#include "Inventory.hpp"
#include "Inventory_remove_tests.hpp"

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

    class InventoryRemoveTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::InventoryRemoveScenario>
    {
    };

    TEST_P(InventoryRemoveTest, )
    {
        const auto& scenario = GetParam();

        Inventory inventory;

        ASSERT_EQ(
            inventory.add(Resource::WOOD, scenario.inputs.prefill),
            scenario.inputs.prefill);

        EXPECT_EQ(
            inventory.remove(Resource::WOOD, scenario.inputs.quantity),
            scenario.expected.removed);

        EXPECT_EQ(
            inventory.count(Resource::WOOD),
            scenario.expected.total);

        EXPECT_EQ(
            usedSlots(inventory),
            scenario.expected.used_slots);

        EXPECT_EQ(
            inventory.isEmpty(),
            scenario.expected.total == 0U);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        InventoryRemoveTest,
        ::testing::ValuesIn(test_data::inventory_remove_scenarios),
        [](const ::testing::TestParamInfo<test_data::InventoryRemoveScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );

    TEST(InventoryRemovePlainTest, InvalidResourceIsRejected)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::WOOD, 5U), 5U);

        EXPECT_EQ(inventory.remove(Resource::COUNT, 5U), 0U);
        EXPECT_EQ(inventory.count(Resource::WOOD), 5U);
    }

    TEST(InventoryRemovePlainTest, OtherResourcesAreUntouched)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::WOOD, 5U), 5U);
        ASSERT_EQ(inventory.add(Resource::STONE, 7U), 7U);

        EXPECT_EQ(inventory.remove(Resource::STONE, 100U), 7U);
        EXPECT_EQ(inventory.count(Resource::WOOD), 5U);
        EXPECT_EQ(inventory.count(Resource::STONE), 0U);
    }

    TEST(InventoryRemovePlainTest, FreedSlotsCanBeReusedByAnotherResource)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::WOOD, test_data::CAPACITY), test_data::CAPACITY);
        ASSERT_EQ(inventory.add(Resource::STONE, 1U), 0U);

        ASSERT_EQ(inventory.remove(Resource::WOOD, test_data::STACK), test_data::STACK);

        EXPECT_EQ(inventory.add(Resource::STONE, 1U), 1U);
    }
}
