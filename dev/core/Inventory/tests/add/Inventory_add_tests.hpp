#ifndef __INVENTORY_ADD_TESTS_HPP__
#define __INVENTORY_ADD_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Inventory.hpp"

namespace frontier::unit_test::inventory::test_data
{
    using frontier::core::resource::Resource;
    using frontier::core::resource::quantity_t;

    namespace constants = frontier::core::inventory::constants;

    inline constexpr quantity_t   STACK    = frontier::core::resource::getResourceInfo(Resource::WOOD).maxStack;
    inline constexpr std::size_t  SLOTS    = constants::SLOT_COUNT;
    inline constexpr quantity_t   CAPACITY = static_cast<quantity_t>(SLOTS) * STACK;

    struct InventoryAddInputs
    {
        quantity_t prefill;
        quantity_t quantity;
    };

    struct InventoryAddExpected
    {
        quantity_t  added;
        quantity_t  total;
        std::size_t used_slots;
    };

    struct InventoryAddScenario
    {
        std::string_view      name;
        InventoryAddInputs    inputs;
        InventoryAddExpected  expected;
    };

    constexpr std::array inventory_add_scenarios
    {
        InventoryAddScenario
        {
            .name     = "Add_nothing",
            .inputs   = {0, 0},
            .expected = {0, 0, 0}
        },

        InventoryAddScenario
        {
            .name     = "Add_one",
            .inputs   = {0, 1},
            .expected = {1, 1, 1}
        },

        InventoryAddScenario
        {
            .name     = "Fill_exactly_one_stack",
            .inputs   = {0, STACK},
            .expected = {STACK, STACK, 1}
        },

        InventoryAddScenario
        {
            .name     = "Overflow_to_a_second_stack",
            .inputs   = {0, STACK + 1},
            .expected = {STACK + 1, STACK + 1, 2}
        },

        InventoryAddScenario
        {
            .name     = "Top_up_a_partial_stack",
            .inputs   = {STACK / 2, STACK / 2},
            .expected = {STACK / 2, STACK, 1}
        },

        InventoryAddScenario
        {
            .name     = "Top_up_then_open_a_new_stack",
            .inputs   = {STACK / 2, STACK},
            .expected = {STACK, STACK + STACK / 2, 2}
        },

        InventoryAddScenario
        {
            .name     = "Fill_the_whole_inventory",
            .inputs   = {0, CAPACITY},
            .expected = {CAPACITY, CAPACITY, SLOTS}
        },

        InventoryAddScenario
        {
            .name     = "Exceed_the_capacity",
            .inputs   = {0, CAPACITY + 1},
            .expected = {CAPACITY, CAPACITY, SLOTS}
        },

        InventoryAddScenario
        {
            .name     = "Full_inventory_rejects_everything",
            .inputs   = {CAPACITY, 1},
            .expected = {0, CAPACITY, SLOTS}
        },

        InventoryAddScenario
        {
            .name     = "Add_maximal_quantity",
            .inputs   = {0, UINT32_MAX},
            .expected = {CAPACITY, CAPACITY, SLOTS}
        },
    };
}

#endif /* __INVENTORY_ADD_TESTS_HPP__ */
