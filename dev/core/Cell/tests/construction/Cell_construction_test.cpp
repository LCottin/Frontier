#include <gtest/gtest.h>

#include "Cell.hpp"

namespace frontier::unit_test::cell
{
    using frontier::core::cell::Cell;
    using frontier::core::resource::Resource;
    using frontier::core::terrain::Terrain;

    TEST(CellConstructionTest, DefaultCellIsEmptyGrass)
    {
        const Cell cell;

        EXPECT_EQ(cell.getTerrain(), Terrain::GRASS);
        EXPECT_FALSE(cell.hasResources());
    }

    TEST(CellConstructionTest, KeepsItsTerrain)
    {
        for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(Terrain::COUNT); i++)
        {
            const Terrain terrain = static_cast<Terrain>(i);
            const Cell    cell(terrain);

            EXPECT_EQ(cell.getTerrain(), terrain);
        }
    }

    TEST(CellConstructionTest, StartsWithoutAnyResource)
    {
        const Cell cell(Terrain::FOREST);

        for (std::size_t i = 0; i < frontier::core::resource::constants::RESOURCE_COUNT; i++)
        {
            EXPECT_EQ(cell.getResourceQuantity(static_cast<Resource>(i)), 0U);
        }
    }

    TEST(CellConstructionTest, InvalidResourceHasNoQuantity)
    {
        const Cell cell;

        EXPECT_EQ(cell.getResourceQuantity(Resource::COUNT), 0U);
    }
}
