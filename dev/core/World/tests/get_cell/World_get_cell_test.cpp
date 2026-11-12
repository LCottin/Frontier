#include <gtest/gtest.h>

#include "World.hpp"

namespace frontier::unit_test::world
{
    using frontier::core::world::World;
    using frontier::core::survivor::position_t;
    using frontier::core::terrain::Terrain;

    TEST(WorldGetCellTest, IdenticalAndInRangeCells)
    {
        const World world;

        for (std::uint32_t y = 0; y < world.getHeight(); ++y)
        {
            for (std::uint32_t x = 0; x < world.getWidth(); ++x)
            {
                const position_t position{x, y};

                EXPECT_EQ(
                    world.getCell(position),
                    world.getCell(x, y));

                EXPECT_LT(
                    world.getCell(position),
                    Terrain::COUNT);
            }
        }
    }

    TEST(WorldGetCellTest, ThrowsForCoordinatesOutsideWorld)
    {
        const World world;

        EXPECT_THROW(
            world.getCell(world.getWidth(), 0),
            std::out_of_range);

        EXPECT_THROW(
            world.getCell(0, world.getHeight()),
            std::out_of_range);

        EXPECT_THROW(
            world.getCell(world.getWidth(), world.getHeight()),
            std::out_of_range);

        EXPECT_THROW(
            world.getCell({UINT32_MAX, UINT32_MAX}),
            std::out_of_range);
    }
}
