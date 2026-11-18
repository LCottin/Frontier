#ifndef __WORLD_GENERATE_TEST_HPP__
#define __WORLD_GENERATE_TEST_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::unit_test::world::test_data
{
    struct WorldGenerateScenario
    {
        std::string_view name;
    };

    constexpr std::array world_generate_scenarios
    {
        WorldGenerateScenario
        {
            .name = "All_cells_in_range",
        },
    };
}

#endif /* __WORLD_GENERATE_TEST_HPP__ */
