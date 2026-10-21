
#include <gtest/gtest.h>

#include "Simulation.hpp"

class SimulationIntegrationTest :
    public ::testing::Test
{
    protected:
        Simulation simulation;
};

TEST_F(SimulationIntegrationTest, CompletesAnUpdateSequence)
{
    constexpr std::size_t update_count = 10;

    for (std::size_t i = 0; i < update_count; i++)
    {
        ASSERT_NO_THROW(simulation.update());
    }
}
