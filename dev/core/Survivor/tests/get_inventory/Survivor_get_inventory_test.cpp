#include <gtest/gtest.h>

#include "Survivor.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;
    using frontier::core::resource::Resource;

    TEST(SurvivorGetInventoryTest, NewSurvivorHasAnEmptyInventory)
    {
        const Survivor survivor(0);

        EXPECT_TRUE(survivor.getInventory().isEmpty());
    }

    TEST(SurvivorGetInventoryTest, ModificationsThroughNonConstAccessAreKept)
    {
        Survivor survivor(0);

        ASSERT_EQ(survivor.getInventory().add(Resource::WOOD, 7U), 7U);

        const Survivor &constSurvivor = survivor;

        EXPECT_EQ(constSurvivor.getInventory().count(Resource::WOOD), 7U);
        EXPECT_FALSE(constSurvivor.getInventory().isEmpty());
    }

    TEST(SurvivorGetInventoryTest, EachSurvivorOwnsItsInventory)
    {
        Survivor first(0);
        Survivor second(1);

        ASSERT_EQ(first.getInventory().add(Resource::STONE, 3U), 3U);

        EXPECT_EQ(first.getInventory().count(Resource::STONE), 3U);
        EXPECT_EQ(second.getInventory().count(Resource::STONE), 0U);

        /* A copy (used when survivors are moved in the simulation) is independent too */
        Survivor copy = first;
        ASSERT_EQ(copy.getInventory().remove(Resource::STONE, 3U), 3U);

        EXPECT_EQ(first.getInventory().count(Resource::STONE), 3U);
    }
}
