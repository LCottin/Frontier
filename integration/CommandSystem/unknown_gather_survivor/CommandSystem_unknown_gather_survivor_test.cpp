#include <gtest/gtest.h>

#include "../CommandSystem_test_utils.hpp"
#include "CommandSystem.hpp"

namespace frontier::integration::command_system
{
    using frontier::core::command_system::CommandSystem;
    using frontier::core::command_system::CommandStatus;
    using frontier::core::command_system::GatherCommand;
    using frontier::core::simulation::Simulation;
    using test_utils::findResourceSpot;

    TEST(
        CommandSystemUnknownGatherSurvivorTest,
        DoesNotChangeWorldOrSurvivorInventory)
    {
        const auto spot = findResourceSpot();
        ASSERT_TRUE(spot.has_value());

        Simulation simulation(
            frontier::core::world::WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
            1U);
        CommandSystem commandSystem(simulation);

        const auto result = commandSystem.execute(
            GatherCommand{UINT32_MAX, spot->resource, 1U});

        EXPECT_EQ(result.status, CommandStatus::UNKNOWN_SURVIVOR);
        EXPECT_EQ(result.moved, 0U);
        EXPECT_EQ(
            simulation.getWorld().getCell(0U, 0U).getResourceQuantity(spot->resource),
            spot->quantity);
        EXPECT_EQ(
            simulation.getSurvivors().front().getInventory().count(spot->resource),
            0U);
    }
}
