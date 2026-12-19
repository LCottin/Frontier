#include <gtest/gtest.h>

#include <optional>

#include "Simulation.hpp"
#include "Simulation_gather_and_drop_tests.hpp"

namespace frontier::integration::simulation
{
    using frontier::core::simulation::Simulation;
    using frontier::core::resource::Resource;
    using frontier::core::resource::quantity_t;
    using frontier::core::world::seed_t;
    using frontier::core::world::WorldConfig;

    namespace resource_constants = frontier::core::resource::constants;

    struct Spot
    {
        seed_t      seed;
        Resource    resource;
        quantity_t  quantity;
    };

    static std::optional<Spot> findResourceSpot(void)
    {
        for (seed_t seed = 0U; seed < 1000U; seed++)
        {
            const Simulation simulation(
                WorldConfig{.width = 1U, .height = 1U, .seed = seed},
                1U);
            const auto& cell = simulation.getWorld().getCell(0U, 0U);

            if (simulation.getWorld().canMoveTo({0U, 0U}) == true)
            {
                for (std::size_t i = 0U; i < resource_constants::RESOURCE_COUNT; i++)
                {
                    const Resource resource = static_cast<Resource>(i);
                    const quantity_t quantity = cell.getResourceQuantity(resource);

                    if (quantity > 0U)
                    {
                        return Spot{seed, resource, quantity};
                    }
                }
            }
        }

        return std::nullopt;
    }

    class SimulationGatherAndDropTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationGatherAndDropScenario>
    {
    };

    TEST_P(SimulationGatherAndDropTest, )
    {
        const auto& scenario = GetParam();
        const auto spot = findResourceSpot();
        ASSERT_TRUE(spot.has_value());

        switch (scenario.action)
        {
            case test_data::Action::GATHER_RESOURCES:
            {
                Simulation simulation(
                    WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
                    1U);
                auto* survivor = simulation.findSurvivorById(0U);
                ASSERT_NE(survivor, nullptr);
                survivor->moveTo({0U, 0U});

                EXPECT_EQ(
                    simulation.tryGatherResource(
                        survivor->getID(),
                        spot->resource,
                        scenario.requested_quantity),
                    spot->quantity);
                EXPECT_EQ(
                    simulation.getWorld().getCell(0U, 0U).getResourceQuantity(spot->resource),
                    0U);
                EXPECT_EQ(
                    survivor->getInventory().count(spot->resource),
                    spot->quantity);
                break;
            }

            case test_data::Action::GATHER_AND_DROP_RESOURCES:
            {
                Simulation simulation(
                    WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
                    1U);
                auto* survivor = simulation.findSurvivorById(0U);
                ASSERT_NE(survivor, nullptr);
                survivor->moveTo({0U, 0U});

                ASSERT_EQ(
                    simulation.tryGatherResource(
                        survivor->getID(),
                        spot->resource,
                        scenario.requested_quantity),
                    spot->quantity);
                EXPECT_EQ(
                    simulation.tryDropResource(
                        survivor->getID(),
                        spot->resource,
                        scenario.requested_quantity),
                    spot->quantity);
                EXPECT_EQ(
                    simulation.getWorld().getCell(0U, 0U).getResourceQuantity(spot->resource),
                    spot->quantity);
                EXPECT_TRUE(survivor->getInventory().isEmpty());
                break;
            }

            case test_data::Action::REJECT_UNKNOWN_SURVIVOR:
            {
                Simulation simulation(
                    WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
                    1U);

                EXPECT_EQ(
                    simulation.tryGatherResource(UINT32_MAX, spot->resource, scenario.requested_quantity),
                    0U);
                EXPECT_EQ(
                    simulation.tryDropResource(UINT32_MAX, spot->resource, scenario.requested_quantity),
                    0U);
                EXPECT_EQ(
                    simulation.getWorld().getCell(0U, 0U).getResourceQuantity(spot->resource),
                    spot->quantity);
                break;
            }

            case test_data::Action::KEEP_INVENTORY_WHILE_TIME_PASSES:
            {
                Simulation simulation(
                    WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
                    1U);
                auto* survivor = simulation.findSurvivorById(0U);
                ASSERT_NE(survivor, nullptr);
                survivor->moveTo({0U, 0U});

                ASSERT_EQ(
                    simulation.tryGatherResource(
                        survivor->getID(),
                        spot->resource,
                        scenario.requested_quantity),
                    spot->quantity);

                for (std::uint32_t tick = 0U; tick < scenario.update_ticks; tick++)
                {
                    simulation.update();
                }

                ASSERT_EQ(simulation.getSurvivors().size(), 1U);
                EXPECT_EQ(
                    survivor->getInventory().count(spot->resource),
                    spot->quantity);
                break;
            }

            case test_data::Action::SAME_SEED_GIVES_SAME_GATHERING:
            {
                Simulation first(
                    WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
                    1U);
                Simulation second(
                    WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
                    1U);
                auto* first_survivor = first.findSurvivorById(0U);
                auto* second_survivor = second.findSurvivorById(0U);
                ASSERT_NE(first_survivor, nullptr);
                ASSERT_NE(second_survivor, nullptr);
                first_survivor->moveTo({0U, 0U});
                second_survivor->moveTo({0U, 0U});

                EXPECT_EQ(
                    first.tryGatherResource(
                        first_survivor->getID(),
                        spot->resource,
                        scenario.requested_quantity),
                    second.tryGatherResource(
                        second_survivor->getID(),
                        spot->resource,
                        scenario.requested_quantity));
                break;
            }
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationGatherAndDropTest,
        ::testing::ValuesIn(test_data::simulation_gather_and_drop_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationGatherAndDropScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
