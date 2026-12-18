#include <gtest/gtest.h>

#include "World.hpp"

namespace frontier::unit_test::world
{
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::resource::Resource;
    using frontier::core::resource::quantity_t;
    using frontier::core::terrain::Terrain;

    namespace resource_constants = frontier::core::resource::constants;
    namespace cell_constants     = frontier::core::cell::constants;

    TEST(WorldGenerateResourcesTest, WaterCellsHoldNoResources)
    {
        const World world{WorldConfig{}};

        for (std::size_t y = 0; y < world.getHeight(); y++)
        {
            for (std::size_t x = 0; x < world.getWidth(); x++)
            {
                const auto &cell = world.getCell(x, y);

                if (cell.getTerrain() == Terrain::WATER)
                {
                    EXPECT_FALSE(cell.hasResources());
                }
            }
        }
    }

    TEST(WorldGenerateResourcesTest, QuantitiesNeverExceedTheCellCapacity)
    {
        const World world{WorldConfig{}};

        for (std::size_t y = 0; y < world.getHeight(); y++)
        {
            for (std::size_t x = 0; x < world.getWidth(); x++)
            {
                for (std::size_t i = 0; i < resource_constants::RESOURCE_COUNT; i++)
                {
                    EXPECT_LE(
                        world.getCell(x, y).getResourceQuantity(static_cast<Resource>(i)),
                        cell_constants::MAX_QUANTITY_PER_RESOURCE);
                }
            }
        }
    }

    TEST(WorldGenerateResourcesTest, ForestsOnlyProvideWoodAndBerries)
    {
        const World world{WorldConfig{}};

        std::size_t woodCells = 0;

        for (std::size_t y = 0; y < world.getHeight(); y++)
        {
            for (std::size_t x = 0; x < world.getWidth(); x++)
            {
                const auto &cell = world.getCell(x, y);

                if (cell.getTerrain() == Terrain::FOREST)
                {
                    const quantity_t wood = cell.getResourceQuantity(Resource::WOOD);

                    EXPECT_EQ(cell.getResourceQuantity(Resource::STONE), 0U);
                    EXPECT_EQ(cell.getResourceQuantity(Resource::FIBER), 0U);

                    if (wood > 0U)
                    {
                        woodCells++;
                        EXPECT_GE(wood, 5U);
                        EXPECT_LE(wood, 20U);
                    }
                }
            }
        }

        EXPECT_GT(woodCells, 0U);
    }

    TEST(WorldGenerateResourcesTest, GrassNeverProvidesWood)
    {
        const World world{WorldConfig{}};

        std::size_t fiberCells = 0;

        for (std::size_t y = 0; y < world.getHeight(); y++)
        {
            for (std::size_t x = 0; x < world.getWidth(); x++)
            {
                const auto &cell = world.getCell(x, y);

                if (cell.getTerrain() == Terrain::GRASS)
                {
                    const quantity_t fiber = cell.getResourceQuantity(Resource::FIBER);

                    EXPECT_EQ(cell.getResourceQuantity(Resource::WOOD), 0U);

                    if (fiber > 0U)
                    {
                        fiberCells++;
                        EXPECT_GE(fiber, 2U);
                        EXPECT_LE(fiber, 10U);
                    }
                }
            }
        }

        EXPECT_GT(fiberCells, 0U);
    }
}
