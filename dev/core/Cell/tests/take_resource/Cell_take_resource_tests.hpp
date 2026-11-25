#ifndef __CELL_TAKE_RESOURCE_TESTS_HPP__
#define __CELL_TAKE_RESOURCE_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Cell.hpp"

namespace frontier::unit_test::cell::test_data
{
    using frontier::core::resource::quantity_t;

    struct CellTakeResourceInputs
    {
        quantity_t prefill;
        quantity_t quantity;
    };

    struct CellTakeResourceExpected
    {
        quantity_t taken;
        quantity_t left;
    };

    struct CellTakeResourceScenario
    {
        std::string_view          name;
        CellTakeResourceInputs    inputs;
        CellTakeResourceExpected  expected;
    };

    constexpr std::array cell_take_resource_scenarios
    {
        CellTakeResourceScenario
        {
            .name     = "Take_nothing",
            .inputs   = {10, 0},
            .expected = {0, 10}
        },

        CellTakeResourceScenario
        {
            .name     = "Take_part",
            .inputs   = {10, 4},
            .expected = {4, 6}
        },

        CellTakeResourceScenario
        {
            .name     = "Take_everything",
            .inputs   = {10, 10},
            .expected = {10, 0}
        },

        CellTakeResourceScenario
        {
            .name     = "Take_more_than_available",
            .inputs   = {10, 100},
            .expected = {10, 0}
        },

        CellTakeResourceScenario
        {
            .name     = "Take_maximal_quantity",
            .inputs   = {10, UINT32_MAX},
            .expected = {10, 0}
        },

        CellTakeResourceScenario
        {
            .name     = "Take_from_empty_cell",
            .inputs   = {0, 5},
            .expected = {0, 0}
        },
    };
}

#endif /* __CELL_TAKE_RESOURCE_TESTS_HPP__ */
