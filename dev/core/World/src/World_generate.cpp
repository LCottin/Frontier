#include "World.hpp"
#include <random>

namespace frontier::core::world
{
    using namespace std;

    void World::_Generate(void) noexcept
    {
        mt19937 rng(_Seed);
        uniform_int_distribution<uint32_t> dist(0, UINT8_MAX);

        for (size_t y = 0; y < _Height; y++)
        {
            for (size_t x = 0; x < _Width; x++)
            {
                const uint32_t value = dist(rng);
                _Cells[y * _Width + x] = static_cast<terrain::Terrain>(value % static_cast<uint32_t>(terrain::Terrain::COUNT));
            }
        }
    }
}
