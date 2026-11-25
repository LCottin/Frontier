#ifndef __CELL_ADD_RESOURCE_TESTS_HPP__
#define __CELL_ADD_RESOURCE_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Cell.hpp"

namespace frontier::unit_test::cell::test_data
{
    using frontier::core::resource::quantity_t;

    inline constexpr quantity_t MAX = frontier::core::cell::constants::MAX_QUANTITY_PER_RESOURCE;

    struct CellAddResourceInputs
    {
        quantity_t prefill;
        quantity_t quantity;
    };

    struct CellAddResourceExpected
    {
        quantity_t added;
        quantity_t total;
    };

    struct CellAddResourceScenario
    {
        std::string_view         name;
        CellAddResourceInputs    inputs;
        CellAddResourceExpected  expected;
    };

    constexpr std::array cell_add_resource_scenarios
    {
        CellAddResourceScenario
        {
            .name     = "Add_nothing",
            .inputs   = {0, 0},
            .expected = {0, 0}
        },

        CellAddResourceScenario
        {
            .name     = "Add_one",
            .inputs   = {0, 1},
            .expected = {1, 1}
        },

        CellAddResourceScenario
        {
            .name     = "Add_up_to_the_maximum",
            .inputs   = {0, MAX},
            .expected = {MAX, MAX}
        },

        CellAddResourceScenario
        {
            .name     = "Exceed_the_maximum",
            .inputs   = {0, MAX + 1},
            .expected = {MAX, MAX}
        },

        CellAddResourceScenario
        {
            .name     = "Add_to_existing_quantity",
            .inputs   = {10, 5},
            .expected = {5, 15}
        },

        CellAddResourceScenario
        {
            .name     = "Add_to_nearly_full_cell",
            .inputs   = {MAX - 3, 10},
            .expected = {3, MAX}
        },

        CellAddResourceScenario
        {
            .name     = "Full_cell_rejects_everything",
            .inputs   = {MAX, 1},
            .expected = {0, MAX}
        },

        CellAddResourceScenario
        {
            .name     = "Add_maximal_quantity",
            .inputs   = {10, UINT32_MAX},
            .expected = {MAX - 10, MAX}
        },
    };
}

#endif /* __CELL_ADD_RESOURCE_TESTS_HPP__ */
