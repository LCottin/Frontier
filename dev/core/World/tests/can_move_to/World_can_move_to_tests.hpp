#ifndef __WORLD_CAN_MOVE_TO_TESTS_HPP__
#define __WORLD_CAN_MOVE_TO_TESTS_HPP__

#include <array>
#include <string_view>

namespace Frontier::unit_test::world::test_data
{
    struct WorldCanMoveToScenario
    {
        std::string_view name;
    };

    constexpr std::array world_can_move_to_scenarios
    {
        WorldCanMoveToScenario
        {
            .name = "Generated_world"
        },
    };
}

#endif /* __WORLD_CAN_MOVE_TO_TESTS_HPP__ */
