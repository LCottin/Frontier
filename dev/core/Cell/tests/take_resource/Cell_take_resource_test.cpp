#include <gtest/gtest.h>

#include "Cell.hpp"
#include "Cell_take_resource_tests.hpp"

namespace frontier::unit_test::cell
{
    using frontier::core::cell::Cell;
    using frontier::core::resource::Resource;

    class CellTakeResourceTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::CellTakeResourceScenario>
    {
    };

    TEST_P(CellTakeResourceTest, )
    {
        const auto& scenario = GetParam();

        Cell cell;

        ASSERT_EQ(
            cell.addResource(Resource::BERRIES, scenario.inputs.prefill),
            scenario.inputs.prefill);

        EXPECT_EQ(
            cell.takeResource(Resource::BERRIES, scenario.inputs.quantity),
            scenario.expected.taken);

        EXPECT_EQ(
            cell.getResourceQuantity(Resource::BERRIES),
            scenario.expected.left);

        EXPECT_EQ(
            cell.hasResources(),
            scenario.expected.left > 0U);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        CellTakeResourceTest,
        ::testing::ValuesIn(test_data::cell_take_resource_scenarios),
        [](const ::testing::TestParamInfo<test_data::CellTakeResourceScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );

    TEST(CellTakeResourcePlainTest, OtherResourcesAreUntouched)
    {
        Cell cell;

        ASSERT_EQ(cell.addResource(Resource::WOOD, 5U), 5U);
        ASSERT_EQ(cell.addResource(Resource::STONE, 6U), 6U);

        EXPECT_EQ(cell.takeResource(Resource::WOOD, 5U), 5U);

        EXPECT_EQ(cell.getResourceQuantity(Resource::STONE), 6U);
        EXPECT_TRUE(cell.hasResources());
    }

    TEST(CellTakeResourcePlainTest, InvalidResourceIsRejected)
    {
        Cell cell;

        ASSERT_EQ(cell.addResource(Resource::WOOD, 5U), 5U);

        EXPECT_EQ(cell.takeResource(Resource::COUNT, 5U), 0U);
        EXPECT_EQ(cell.getResourceQuantity(Resource::WOOD), 5U);
    }
}
