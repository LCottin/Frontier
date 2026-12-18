#ifndef __MOVEMENTS_SYSTEM_TRY_MOVE_HPP__
#define __MOVEMENTS_SYSTEM_TRY_MOVE_HPP__

#include <string_view>

#include "MovementSystem.hpp"

namespace frontier::unit_test::movement_system::test_data
{
    using frontier::core::movement_system::Direction;
    using frontier::core::survivor::position_t;


    struct MovementSystemTryMoveInput
    {
        position_t position;
        Direction  direction;
        bool       destination_is_water = false;
    };

    struct MovementSystemTryMoveExpected
    {
        bool       success;
        position_t position;
    };

    struct MovementSystemTryMoveScenario
    {
        std::string_view               name;
        MovementSystemTryMoveInput     inputs;
        MovementSystemTryMoveExpected  expected;
    };

    constexpr std::array movement_system_try_move_scenarios
    {
        // Nominal cases
        MovementSystemTryMoveScenario
        {
            .name   = "Move_north",
            .inputs =
            {
                .position  = {2, 2},
                .direction = Direction::NORTH,
            },
            .expected =
            {
                .success  = true,
                .position = {2, 1}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "Move_south",
            .inputs =
            {
                .position  = {2, 2},
                .direction = Direction::SOUTH,
            },
            .expected =
            {
                .success  = true,
                .position = {2, 3}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "Move_east",
            .inputs =
            {
                .position  = {2, 2},
                .direction = Direction::EAST,
            },
            .expected =
            {
                .success  = true,
                .position = {3, 2}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "Move_west",
            .inputs =
            {
                .position  = {2, 2},
                .direction = Direction::WEST,
            },
            .expected =
            {
                .success  = true,
                .position = {1, 2}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "Move_north_east",
            .inputs =
            {
                .position  = {2, 2},
                .direction = Direction::NORTH_EAST,
            },
            .expected =
            {
                .success  = true,
                .position = {3, 1}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "Move_north_west",
            .inputs =
            {
                .position  = {2, 2},
                .direction = Direction::NORTH_WEST,
            },
            .expected =
            {
                .success  = true,
                .position = {1, 1}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "Move_south_east",
            .inputs =
            {
                .position  = {2, 2},
                .direction = Direction::SOUTH_EAST,
            },
            .expected =
            {
                .success  = true,
                .position = {3, 3}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "Move_south_west",
            .inputs =
            {
                .position  = {2, 2},
                .direction = Direction::SOUTH_WEST,
            },
            .expected =
            {
                .success  = true,
                .position = {1, 3}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "Move_water",
            .inputs =
            {
                .position  = {0, 0},
                .direction = Direction::SOUTH,
                .destination_is_water = true
            },
            .expected =
            {
                .success  = false,
                .position = {0, 0}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "North_boundary",
            .inputs =
            {
                .position  = {2, 0},
                .direction = Direction::NORTH,
            },
            .expected =
            {
                .success  = false,
                .position = {2, 0}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "South_boundary",
            .inputs =
            {
                .position  = {2, 4},
                .direction = Direction::SOUTH,
            },
            .expected =
            {
                .success  = false,
                .position = {2, 4}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "East_boundary",
            .inputs =
            {
                .position = {4, 2},
                .direction = Direction::EAST,
            },
            .expected =
            {
                .success  = false,
                .position = {4, 2}
            }
        },

        MovementSystemTryMoveScenario
        {
            .name   = "West_boundary",
            .inputs =
            {
                .position  = {0, 2},
                .direction = Direction::WEST,
            },
            .expected =
            {
                .success  = false,
                .position = {0, 2}
            }
        },

        // Abnormal cases: invalid direction
        MovementSystemTryMoveScenario
        {
            .name   = "Invalid_direction",
            .inputs =
            {
                .position  = {2, 2},
                .direction = static_cast<Direction>(255),
            },
            .expected =
            {
                .success  = false,
                .position = {2, 2}
            }
        }
    };
}

#endif /* __MOVEMENTS_SYSTEM_TRY_MOVE_HPP__ */
