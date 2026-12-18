#include <gtest/gtest.h>
#include <utility>

#include "World.hpp"

namespace frontier::unit_test::world
{
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::survivor::position_t;
    using frontier::core::terrain::Terrain;
    using frontier::core::resource::Resource;

    TEST(WorldGetCellTest, IdenticalAndInRangeCells)
    {
        const World world{WorldConfig{}};

        for (std::uint32_t y = 0; y < world.getHeight(); ++y)
        {
            for (std::uint32_t x = 0; x < world.getWidth(); ++x)
            {
                const position_t position{x, y};

                EXPECT_EQ(
                    &world.getCell(position),
                    &world.getCell(x, y));

                EXPECT_LT(
                    world.getCell(position).getTerrain(),
                    Terrain::COUNT);
            }
        }
    }

    TEST(WorldGetCellTest, NonConstAccessModifiesTheWorldCell)
    {
        World world{WorldConfig{}};

        const position_t position{1, 1};

        const Resource resource   = Resource::WOOD;
        const auto     before     = world.getCell(position).getResourceQuantity(resource);
        const auto     added      = world.getCell(position).addResource(resource, 1U);

        EXPECT_EQ(
            std::as_const(world).getCell(position).getResourceQuantity(resource),
            before + added);

        /* Neighbour cells are untouched */
        EXPECT_NE(
            &world.getCell(position),
            &world.getCell(2, 1));
    }

    TEST(WorldGetCellTest, ThrowsForCoordinatesOutsideWorld)
    {
        const World world{WorldConfig{}};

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

    TEST(WorldGetCellTest, NonConstAccessThrowsForCoordinatesOutsideWorld)
    {
        World world{WorldConfig{}};

        EXPECT_THROW(
            world.getCell(world.getWidth(), 0),
            std::out_of_range);

        EXPECT_THROW(
            world.getCell({UINT32_MAX, UINT32_MAX}),
            std::out_of_range);
    }
}
