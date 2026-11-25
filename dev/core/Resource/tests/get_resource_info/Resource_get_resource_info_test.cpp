#include <gtest/gtest.h>

#include <set>

#include "Resource.hpp"

namespace frontier::unit_test::resource
{
    using frontier::core::resource::Resource;
    using frontier::core::resource::getResourceInfo;
    using frontier::core::resource::isValidResource;
    using frontier::core::resource::resource_info;
    using frontier::core::resource::toIndex;

    namespace constants = frontier::core::resource::constants;

    TEST(ResourceGetResourceInfoTest, MapsEveryResourceToItsExpectedNameSymbolAndMaxStack)
    {
        EXPECT_EQ(getResourceInfo(Resource::WOOD).name, "Wood");
        EXPECT_EQ(getResourceInfo(Resource::WOOD).symbol, 'w');
        EXPECT_EQ(getResourceInfo(Resource::WOOD).maxStack, 20U);

        EXPECT_EQ(getResourceInfo(Resource::STONE).name, "Stone");
        EXPECT_EQ(getResourceInfo(Resource::STONE).symbol, 's');
        EXPECT_EQ(getResourceInfo(Resource::STONE).maxStack, 20U);

        EXPECT_EQ(getResourceInfo(Resource::FIBER).name, "Fiber");
        EXPECT_EQ(getResourceInfo(Resource::FIBER).symbol, 'f');
        EXPECT_EQ(getResourceInfo(Resource::FIBER).maxStack, 50U);

        EXPECT_EQ(getResourceInfo(Resource::BERRIES).name, "Berries");
        EXPECT_EQ(getResourceInfo(Resource::BERRIES).symbol, 'b');
        EXPECT_EQ(getResourceInfo(Resource::BERRIES).maxStack, 30U);
    }

    TEST(ResourceGetResourceInfoTest, EveryResourceHasADefinition)
    {
        EXPECT_EQ(resource_info.size(), constants::RESOURCE_COUNT);
        EXPECT_EQ(constants::RESOURCE_COUNT, static_cast<std::size_t>(Resource::COUNT));
    }

    TEST(ResourceGetResourceInfoTest, SymbolsAndNamesAreUniqueAndMaxStacksPositive)
    {
        std::set<char>        symbols;
        std::set<std::string_view> names;

        for (const auto &info : resource_info)
        {
            EXPECT_TRUE(symbols.insert(info.symbol).second) << "Duplicated symbol " << info.symbol;
            EXPECT_TRUE(names.insert(info.name).second)     << "Duplicated name " << info.name;
            EXPECT_GT(info.maxStack, 0U);
        }
    }

    TEST(ResourceGetResourceInfoTest, ValidatesResources)
    {
        for (std::size_t i = 0; i < constants::RESOURCE_COUNT; i++)
        {
            const Resource resource = static_cast<Resource>(i);

            EXPECT_TRUE(isValidResource(resource));
            EXPECT_EQ(toIndex(resource), i);
        }

        EXPECT_FALSE(isValidResource(Resource::COUNT));
        EXPECT_FALSE(isValidResource(static_cast<Resource>(UINT8_MAX)));
    }
}
