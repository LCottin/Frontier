#ifndef __SURVIVOR_GET_SNAPSHOT_TESTS_HPP__
#define __SURVIVOR_GET_SNAPSHOT_TESTS_HPP__

#include <array>
#include <cstdint>
#include <limits>
#include <string_view>

#include "Survivor.hpp"

namespace frontier::unit_test::survivor::test_data
{
    using frontier::core::survivor::position_t;
    using frontier::core::survivor::precise_position_t;
    using frontier::core::survivor::survivorID_t;

    namespace survivor_constants = frontier::core::survivor::constants;

    inline constexpr position_t MAXIMUM_POSITION
    {
        std::numeric_limits<std::uint32_t>::max(),
        std::numeric_limits<std::uint32_t>::max()
    };

    inline constexpr survivorID_t MAXIMUM_SURVIVOR_ID =
        std::numeric_limits<survivorID_t>::max();

    inline constexpr std::uint8_t SNAPSHOT_TEST_DAMAGE            = 17U;
    inline constexpr std::uint8_t SNAPSHOT_TEST_SATIETY_REDUCTION = 29U;

    struct SurvivorGetSnapshotInputs
    {
        survivorID_t id;
        position_t   initial_position;
        std::uint8_t damage;
        std::uint8_t satiety_reduction;
        position_t   position;
        position_t   position_after_snapshot;
    };

    struct SurvivorGetSnapshotExpected
    {
        survivorID_t id;
        std::uint8_t health;
        std::uint8_t satiety;
        position_t   position;
        precise_position_t precise_position;
    };

    struct SurvivorGetSnapshotScenario
    {
        std::string_view                 name;
        SurvivorGetSnapshotInputs        inputs;
        SurvivorGetSnapshotExpected      expected;
    };

    constexpr std::array survivor_get_snapshot_scenarios
    {
        SurvivorGetSnapshotScenario
        {
            .name = "Initial_state",
            .inputs =
            {
                .id                      = 0,
                .initial_position        = survivor_constants::INITIAL_POSITION,
                .damage                  = 0,
                .satiety_reduction       = 0,
                .position                = survivor_constants::INITIAL_POSITION,
                .position_after_snapshot = {1, 2}
            },
            .expected =
            {
                .id       = 0,
                .health   = 100,
                .satiety  = 100,
                .position = survivor_constants::INITIAL_POSITION,
                .precise_position = {50500, 50500}
            }
        },
        SurvivorGetSnapshotScenario
        {
            .name = "Updated_state",
            .inputs =
            {
                .id                      = 42,
                .initial_position        = {3, 5},
                .damage                  = 17,
                .satiety_reduction       = 29,
                .position                = {7, 11},
                .position_after_snapshot = {1, 2}
            },
            .expected =
            {
                .id       = 42,
                .health   = 83,
                .satiety  = 71,
                .position = {7, 11},
                .precise_position = {7500, 11500}
            }
        }
    };
}

#endif /* __SURVIVOR_GET_SNAPSHOT_TESTS_HPP__ */
