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

    TEST(CommandSystemGatherEmptyCellTest, ReportsNothingAvailableAfterGatheringAll)
    {
        const auto spot = findResourceSpot();
        ASSERT_TRUE(spot.has_value());

        Simulation simulation(
            frontier::core::world::WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
            1U);
        const auto survivorID = simulation.getSurvivors().front().getID();
        auto* survivor = simulation.findSurvivorById(survivorID);
        ASSERT_NE(survivor, nullptr);
        survivor->moveTo({0U, 0U});
        CommandSystem commandSystem(simulation);

        const auto initialGather = commandSystem.execute(
            GatherCommand{
                survivorID,
                spot->resource,
                frontier::core::command_system::QUANTITY_ALL});
        ASSERT_EQ(initialGather.status, CommandStatus::OK);
        ASSERT_EQ(initialGather.moved, spot->quantity);

        const auto result = commandSystem.execute(
            GatherCommand{survivorID, spot->resource, 1U});

        EXPECT_EQ(result.status, CommandStatus::NOTHING_AVAILABLE);
        EXPECT_EQ(result.moved, 0U);
        EXPECT_EQ(
            simulation.getWorld().getCell(0U, 0U).getResourceQuantity(spot->resource),
            0U);
        EXPECT_EQ(
            simulation.getSurvivorInventory(survivorID).count(spot->resource),
            spot->quantity);
    }
}
