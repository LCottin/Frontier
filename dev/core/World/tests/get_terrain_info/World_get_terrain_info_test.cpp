#include <gtest/gtest.h>

#include "Terrain.hpp"

namespace frontier::unit_test::world::test_data
{
    using frontier::core::terrain::Terrain;
    using frontier::core::terrain::getTerrainInfo;

    TEST(WorldTerrainInfoTest, MapsEveryTerrainToItsExpectedNameAndSymbol)
    {
        EXPECT_EQ(getTerrainInfo(Terrain::GRASS).name, "Grass");
        EXPECT_EQ(getTerrainInfo(Terrain::GRASS).symbol, '.');

        EXPECT_EQ(getTerrainInfo(Terrain::WATER).name, "Water");
        EXPECT_EQ(getTerrainInfo(Terrain::WATER).symbol, '~');

        EXPECT_EQ(getTerrainInfo(Terrain::FOREST).name, "Forest");
        EXPECT_EQ(getTerrainInfo(Terrain::FOREST).symbol, 'T');
    }
}
