#include <gtest/gtest.h>

#include "Inventory.hpp"

namespace frontier::unit_test::inventory
{
    using frontier::core::inventory::Inventory;
    using frontier::core::resource::Resource;
    using frontier::core::resource::getResourceInfo;
    using frontier::core::resource::quantity_t;

    namespace constants = frontier::core::inventory::constants;

    static quantity_t emptyCapacity(const Resource resource)
    {
        return static_cast<quantity_t>(constants::SLOT_COUNT) * getResourceInfo(resource).maxStack;
    }

    TEST(InventoryGetFreeSpaceForTest, EmptyInventoryOffersEverySlot)
    {
        const Inventory inventory;

        for (std::size_t i = 0; i < frontier::core::resource::constants::RESOURCE_COUNT; i++)
        {
            const Resource resource = static_cast<Resource>(i);

            EXPECT_EQ(inventory.getFreeSpaceFor(resource), emptyCapacity(resource));
        }
    }

    TEST(InventoryGetFreeSpaceForTest, DecreasesWhenResourceIsAdded)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::WOOD, 5U), 5U);

        EXPECT_EQ(inventory.getFreeSpaceFor(Resource::WOOD), emptyCapacity(Resource::WOOD) - 5U);
    }

    TEST(InventoryGetFreeSpaceForTest, OccupiedSlotsAreLostForOtherResources)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::WOOD, 1U), 1U);

        EXPECT_EQ(
            inventory.getFreeSpaceFor(Resource::STONE),
            static_cast<quantity_t>(constants::SLOT_COUNT - 1U) * getResourceInfo(Resource::STONE).maxStack);
    }

    TEST(InventoryGetFreeSpaceForTest, FullInventoryHasNoSpace)
    {
        Inventory inventory;

        ASSERT_EQ(inventory.add(Resource::WOOD, emptyCapacity(Resource::WOOD)), emptyCapacity(Resource::WOOD));

        EXPECT_EQ(inventory.getFreeSpaceFor(Resource::WOOD), 0U);
        EXPECT_EQ(inventory.getFreeSpaceFor(Resource::STONE), 0U);
    }

    TEST(InventoryGetFreeSpaceForTest, InvalidResourceHasNoSpace)
    {
        const Inventory inventory;

        EXPECT_EQ(inventory.getFreeSpaceFor(Resource::COUNT), 0U);
    }
}
