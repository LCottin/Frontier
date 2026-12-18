#ifndef __COMMAND_SYSTEM_EXECUTE_TESTS_HPP__
#define __COMMAND_SYSTEM_EXECUTE_TESTS_HPP__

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

    struct CommandSystemExecuteInputs
    {
        Action       action;
        bool         known_survivor;
        Resource     resource;
        quantity_t   requested;
        quantity_t   ground_quantity;
        quantity_t   inventory_quantity;
    };

    struct CommandSystemExecuteExpected
    {
        CommandStatus status;
        quantity_t    moved;
        quantity_t    ground_left;
        quantity_t    inventory_left;
    };

    struct CommandSystemExecuteScenario
    {
        std::string_view                name;
        CommandSystemExecuteInputs      inputs;
        CommandSystemExecuteExpected    expected;
    };

    inline constexpr std::array command_system_execute_scenarios
    {
        CommandSystemExecuteScenario
        {
            .name     = "Unknown_gather_survivor",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = false,
                .resource           = Resource::WOOD,
                .requested          = 1U,
                .ground_quantity    = 0U,
                .inventory_quantity = 0U,
            },
            .expected =
            {
                .status         = CommandStatus::UNKNOWN_SURVIVOR,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 0U,
            },
        },
        CommandSystemExecuteScenario
        {
            .name     = "Unknown_drop_survivor",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = false,
                .resource           = Resource::WOOD,
                .requested          = 1U,
                .ground_quantity    = 0U,
                .inventory_quantity = 0U,
            },
            .expected =
            {
                .status         = CommandStatus::UNKNOWN_SURVIVOR,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 0U,
            },
        },
        CommandSystemExecuteScenario
        {
            .name     = "Gather_nothing_available",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 5U,
                .ground_quantity    = 0U,
                .inventory_quantity = 0U,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_AVAILABLE,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 0U,
            },
        },
        CommandSystemExecuteScenario
        {
            .name     = "Gather_moves_available_quantity",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = frontier::core::command_system::QUANTITY_ALL,
                .ground_quantity    = 3U,
                .inventory_quantity = 0U,
            },
            .expected =
            {
                .status         = CommandStatus::OK,
                .moved          = 3U,
                .ground_left    = 0U,
                .inventory_left = 3U,
            },
        },
        CommandSystemExecuteScenario
        {
            .name     = "Gather_inventory_full",
            .inputs   =
            {
                .action             = Action::GATHER,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 10U,
                .ground_quantity    = 10U,
                .inventory_quantity = 160U,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_MOVED,
                .moved          = 0U,
                .ground_left    = 10U,
                .inventory_left = 160U,
            },
        },
        CommandSystemExecuteScenario
        {
            .name     = "Drop_nothing_available",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 5U,
                .ground_quantity    = 0U,
                .inventory_quantity = 0U,
            },
            .expected =
            {
                .status         = CommandStatus::NOTHING_AVAILABLE,
                .moved          = 0U,
                .ground_left    = 0U,
                .inventory_left = 0U,
            },
        },
        CommandSystemExecuteScenario
        {
            .name     = "Drop_moves_available_quantity",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 10U,
                .ground_quantity    = 0U,
                .inventory_quantity = 5U,
            },
            .expected =
            {
                .status         = CommandStatus::OK,
                .moved          = 5U,
                .ground_left    = 5U,
                .inventory_left = 0U,
            },
        },
        CommandSystemExecuteScenario
        {
            .name     = "Drop_ground_full",
            .inputs   =
            {
                .action             = Action::DROP,
                .known_survivor     = true,
                .resource           = Resource::WOOD,
                .requested          = 5U,
                .ground_quantity    = 256U,
                .inventory_quantity = 5U,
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

#endif /* __COMMAND_SYSTEM_EXECUTE_TESTS_HPP__ */
