#ifndef __WORLD_HPP__
#define __WORLD_HPP__

#include <cstdint>
#include <vector>

#include "Terrain.hpp"
#include "Survivor.hpp"

namespace frontier::core::world
{
    namespace terrain = frontier::core::terrain;
    namespace survivor = frontier::core::survivor;

    using seed_t = std::uint32_t;

    class World
    {
        public:
            explicit World(
                        const std::size_t width  = 800,
                        const std::size_t height = 600,
                        const seed_t      seed   = 0);

            std::uint32_t   getWidth(void)                                         const noexcept;
            std::uint32_t   getHeight(void)                                        const noexcept;
            seed_t          getSeed(void)                                          const noexcept;
            bool            canMoveTo(const survivor::position_t &position)        const noexcept;
            terrain::Terrain         getCell(const survivor::position_t &position) const;
            terrain::Terrain         getCell(
                                const std::size_t row,
                                const std::size_t line) const;

        private:
            std::size_t          _Width;
            std::size_t          _Height;
            seed_t               _Seed;
            std::vector<terrain::Terrain> _Cells;

            void _Generate(void)                                               noexcept;
            bool _IsPositionInside(const survivor::position_t &position) const noexcept;
            bool _IsPositionInside(
                    const std::size_t row,
                    const std::size_t line)                   const noexcept;

            bool _IsCellWalkable(const terrain::Terrain cell) const noexcept;
    };
}

#endif /* __WORLD_HPP__ */
