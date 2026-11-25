#include <gtest/gtest.h>

#include "Cell.hpp"
#include "Cell_add_resource_tests.hpp"

namespace frontier::unit_test::cell
{
    using frontier::core::cell::Cell;
    using frontier::core::resource::Resource;
    using frontier::core::terrain::Terrain;

    class CellAddResourceTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::CellAddResourceScenario>
    {
    };

    TEST_P(CellAddResourceTest, )
    {
        const auto& scenario = GetParam();

        Cell cell(Terrain::FOREST);

        ASSERT_EQ(
            cell.addResource(Resource::WOOD, scenario.inputs.prefill),
            scenario.inputs.prefill);

        EXPECT_EQ(
            cell.addResource(Resource::WOOD, scenario.inputs.quantity),
            scenario.expected.added);

        EXPECT_EQ(
            cell.getResourceQuantity(Resource::WOOD),
            scenario.expected.total);

        EXPECT_EQ(
            cell.hasResources(),
            scenario.expected.total > 0U);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        CellAddResourceTest,
        ::testing::ValuesIn(test_data::cell_add_resource_scenarios),
        [](const ::testing::TestParamInfo<test_data::CellAddResourceScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );

    TEST(CellAddResourcePlainTest, ResourcesAreIndependent)
    {
        Cell cell;

        EXPECT_EQ(cell.addResource(Resource::WOOD, 3U), 3U);
        EXPECT_EQ(cell.addResource(Resource::STONE, 4U), 4U);

        EXPECT_EQ(cell.getResourceQuantity(Resource::WOOD), 3U);
        EXPECT_EQ(cell.getResourceQuantity(Resource::STONE), 4U);
        EXPECT_EQ(cell.getResourceQuantity(Resource::FIBER), 0U);
    }

    TEST(CellAddResourcePlainTest, InvalidResourceIsRejected)
    {
        Cell cell;

        EXPECT_EQ(cell.addResource(Resource::COUNT, 3U), 0U);
        EXPECT_FALSE(cell.hasResources());
    }
}
