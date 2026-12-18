#ifndef __COMMAND_SYSTEM_GET_STATUS_NAME_TESTS_HPP__
#define __COMMAND_SYSTEM_GET_STATUS_NAME_TESTS_HPP__

#include <array>
#include <string_view>

#include "CommandSystem.hpp"

namespace frontier::unit_test::command_system::test_data
{
    struct CommandSystemGetStatusNameScenario
    {
        std::string_view                                  name;
        frontier::core::command_system::CommandStatus     status;
        std::string_view                                  expected_name;
    };

    inline constexpr std::array command_system_get_status_name_scenarios
    {
        CommandSystemGetStatusNameScenario
        {
            .name          = "OK",
            .status        = frontier::core::command_system::CommandStatus::OK,
            .expected_name = "ok",
        },
        CommandSystemGetStatusNameScenario
        {
            .name          = "Unknown_survivor",
            .status        = frontier::core::command_system::CommandStatus::UNKNOWN_SURVIVOR,
            .expected_name = "unknown_survivor",
        },
        CommandSystemGetStatusNameScenario
        {
            .name          = "Nothing_available",
            .status        = frontier::core::command_system::CommandStatus::NOTHING_AVAILABLE,
            .expected_name = "nothing_available",
        },
        CommandSystemGetStatusNameScenario
        {
            .name          = "Nothing_moved",
            .status        = frontier::core::command_system::CommandStatus::NOTHING_MOVED,
            .expected_name = "nothing_moved",
        },
    };
}

#endif /* __COMMAND_SYSTEM_GET_STATUS_NAME_TESTS_HPP__ */
