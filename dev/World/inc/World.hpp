#ifndef __WORLD_HPP__
#define __WORLD_HPP__

#include <cstdint>
#include <vector>

#include "Terrain.hpp"

using seed_t = std::uint32_t;

class World
{
    public:
        World(
            const std::size_t width,
            const std::size_t height,
            const seed_t      seed);

    private:
        std::size_t          _Width;
        std::size_t          _Height;
        seed_t               _Seed;
        std::vector<Terrain> _Cells;

        void _Generate(void) noexcept;
};

#endif /* __WORLD_HPP__ */
