#include <gtest/gtest.h>

#include "Inventory.hpp"

namespace frontier::unit_test::inventory
{
    using frontier::core::inventory::Inventory;
    using frontier::core::resource::Resource;
    using frontier::core::resource::getResourceInfo;

    TEST(InventoryQueriesTest, NewInventoryIsEmpty)
    {
        const Inventory inventory;

        EXPECT_TRUE(inventory.isEmpty());

        for (const auto &slot : inventory.getSlots())
        {
            EXPECT_FALSE(slot.has_value());
        }

        EXPECT_EQ(inventory.count(Resource::WOOD), 0U);
        EXPECT_FALSE(inventory.contains(Resource::WOOD));
    }

    TEST(InventoryQueriesTest, CountSumsEveryStackOfTheResource)
    {
        Inventory inventory;

        const auto stack = getResourceInfo(Resource::WOOD).maxStack;

        ASSERT_EQ(inventory.add(Resource::WOOD, stack + 3U), stack + 3U);
        ASSERT_EQ(inventory.add(Resource::STONE, 4U), 4U);

        EXPECT_EQ(inventory.count(Resource::WOOD), stack + 3U);
        EXPECT_EQ(inventory.count(Resource::STONE), 4U);
        EXPECT_EQ(inventory.count(Resource::FIBER), 0U);
        EXPECT_FALSE(inventory.isEmpty());
    }

    TEST(InventoryQueriesTest, ContainsComparesWithTheRequestedQuantity)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::BERRIES, 10U), 10U);

        EXPECT_TRUE(inventory.contains(Resource::BERRIES));
        EXPECT_TRUE(inventory.contains(Resource::BERRIES, 10U));
        EXPECT_FALSE(inventory.contains(Resource::BERRIES, 11U));
        EXPECT_TRUE(inventory.contains(Resource::BERRIES, 0U));
        EXPECT_FALSE(inventory.contains(Resource::FIBER));
    }

    TEST(InventoryQueriesTest, InvalidResourceIsNeverContained)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::WOOD, 1U), 1U);

        EXPECT_EQ(inventory.count(Resource::COUNT), 0U);
        EXPECT_FALSE(inventory.contains(Resource::COUNT));
    }
}
