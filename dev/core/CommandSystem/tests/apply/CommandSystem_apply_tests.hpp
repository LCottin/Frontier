#ifndef __COMMAND_SYSTEM_APPLY_TESTS_HPP__
#define __COMMAND_SYSTEM_APPLY_TESTS_HPP__

#include <array>
#include <string_view>

#include "CommandSystem.hpp"

namespace frontier::unit_test::command_system::test_data
{
    using frontier::core::command_system::CommandStatus;
    using frontier::core::resource::Resource;
    using frontier::core::resource::quantity_t;

    enum class Action
    {
        GATHER,
        DROP
    };

    struct CommandSystemApplyInputs
    {
        Action       action;
        bool         known_survivor;
        Resource     resource;
        quantity_t   requested;
        quantity_t   ground_quantity;
        quantity_t   inventory_quantity;
        Resource     inventory_resource;
    };

    struct CommandSystemApplyExpected
    {
        CommandStatus status;
        quantity_t    moved;
        quantity_t    ground_left;
        quantity_t    inventory_left;
    };

    struct CommandSystemApplyScenario
    {
        std::string_view             name;
        CommandSystemApplyInputs     inputs;
        CommandSystemApplyExpected   expected;
    };

    inline constexpr std::array command_system_apply_scenarios
    {
        CommandSystemApplyScenario
        {
            .name     = "Gather_unknown_survivor",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = false,
                .resource           = Resource::WOOD,
                .requested          = 1U,
                .ground_quantity    = 0U,
                .inventory_quantity = 0U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::UNKNOWN_SURVIVOR,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 0U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Gather_zero_quantity",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 0U,
                .ground_quantity    = 10U,
                .inventory_quantity = 0U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_AVAILABLE,
                .moved          = 0U,
                .ground_left    = 10U,
                .inventory_left = 0U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Gather_invalid_resource",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = true,
                .resource           = Resource::COUNT,
                .requested          = 10U,
                .ground_quantity    = 0U,
                .inventory_quantity = 0U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_AVAILABLE,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 0U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Gather_limited_by_ground",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 10U,
                .ground_quantity    = 3U,
                .inventory_quantity = 0U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::OK,
                .moved          = 3U,
                .ground_left    = 0U,
                .inventory_left = 3U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Gather_limited_by_inventory_space",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = true,
                .resource           = Resource::STONE,
                .requested          = 10U,
                .ground_quantity    = 10U,
                .inventory_quantity = 130U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::OK,
                .moved          = 10U,
                .ground_left    = 0U,
                .inventory_left = 10U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Gather_nothing_moved_inventory_full",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 10U,
                .ground_quantity    = 10U,
                .inventory_quantity = 160U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_MOVED,
                .moved          = 0U,
                .ground_left    = 10U,
                .inventory_left = 160U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Drop_unknown_survivor",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = false,
                .resource           = Resource::WOOD,
                .requested          = 1U,
                .ground_quantity    = 0U,
                .inventory_quantity = 0U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::UNKNOWN_SURVIVOR,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 0U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Drop_zero_quantity",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 0U,
                .ground_quantity    = 0U,
                .inventory_quantity = 5U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_AVAILABLE,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 5U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Drop_invalid_resource",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = true,
                .resource           = Resource::COUNT,
                .requested          = 10U,
                .ground_quantity    = 0U,
                .inventory_quantity = 0U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_AVAILABLE,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 0U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Drop_limited_by_inventory",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 10U,
                .ground_quantity    = 0U,
                .inventory_quantity = 3U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::OK,
                .moved          = 3U,
                .ground_left    = 3U,
                .inventory_left = 0U,
            },
        },
        CommandSystemApplyScenario
        {
            .name     = "Drop_nothing_moved_ground_full",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 5U,
                .ground_quantity    = 256U,
                .inventory_quantity = 5U,
                .inventory_resource = Resource::WOOD,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_MOVED,
                .moved          = 0U,
                .ground_left    = 256U,
                .inventory_left = 5U,
            },
        },
    };
}

#endif /* __COMMAND_SYSTEM_APPLY_TESTS_HPP__ */
