#ifndef __INVENTORY_REMOVE_TESTS_HPP__
#define __INVENTORY_REMOVE_TESTS_HPP__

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

    /* Two full stacks and a stack of 5 */
    inline constexpr quantity_t   PREFILL  = 2 * STACK + 5;

    struct InventoryRemoveInputs
    {
        quantity_t prefill;
        quantity_t quantity;
    };

    struct InventoryRemoveExpected
    {
        quantity_t  removed;
        quantity_t  total;
        std::size_t used_slots;
    };

    struct InventoryRemoveScenario
    {
        std::string_view         name;
        InventoryRemoveInputs    inputs;
        InventoryRemoveExpected  expected;
    };

    constexpr std::array inventory_remove_scenarios
    {
        InventoryRemoveScenario
        {
            .name     = "Remove_nothing",
            .inputs   = {PREFILL, 0},
            .expected = {0, PREFILL, 3}
        },

        InventoryRemoveScenario
        {
            .name     = "Remove_part_of_the_last_stack",
            .inputs   = {PREFILL, 3},
            .expected = {3, PREFILL - 3, 3}
        },

        InventoryRemoveScenario
        {
            .name     = "Remove_the_whole_last_stack",
            .inputs   = {PREFILL, 5},
            .expected = {5, PREFILL - 5, 2}
        },

        InventoryRemoveScenario
        {
            .name     = "Remove_across_two_stacks",
            .inputs   = {PREFILL, 10},
            .expected = {10, PREFILL - 10, 2}
        },

        InventoryRemoveScenario
        {
            .name     = "Remove_up_to_a_stack_boundary",
            .inputs   = {PREFILL, STACK + 5},
            .expected = {STACK + 5, STACK, 1}
        },

        InventoryRemoveScenario
        {
            .name     = "Remove_everything",
            .inputs   = {PREFILL, PREFILL},
            .expected = {PREFILL, 0, 0}
        },

        InventoryRemoveScenario
        {
            .name     = "Remove_more_than_owned",
            .inputs   = {PREFILL, UINT32_MAX},
            .expected = {PREFILL, 0, 0}
        },

        InventoryRemoveScenario
        {
            .name     = "Remove_from_empty_inventory",
            .inputs   = {0, 10},
            .expected = {0, 0, 0}
        },
    };
}

#endif /* __INVENTORY_REMOVE_TESTS_HPP__ */
