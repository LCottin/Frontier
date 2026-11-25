#ifndef __WORLD_HPP__
#define __WORLD_HPP__

#include <cstdint>
#include <vector>

#include "Cell.hpp"
#include "Terrain.hpp"
#include "Survivor.hpp"

namespace frontier::core::world
{
    namespace constants
    {
        inline constexpr std::size_t   MIN_WIDTH      =    1U;
        inline constexpr std::size_t   MIN_HEIGHT     =    1U;
        inline constexpr std::size_t   DEFAULT_WIDTH  =  800U;
        inline constexpr std::size_t   DEFAULT_HEIGHT =  600U;
        inline constexpr std::uint32_t DEFAULT_SEED   =    0U;
        inline constexpr std::size_t   MAX_WIDTH      = 1920U;
        inline constexpr std::size_t   MAX_HEIGHT     = 1080U;
    }

    namespace cell     = frontier::core::cell;
    namespace terrain  = frontier::core::terrain;
    namespace survivor = frontier::core::survivor;

    using seed_t = std::uint32_t;

    class World
    {
        public:
            explicit World(
                        const std::size_t width  = constants::DEFAULT_WIDTH,
                        const std::size_t height = constants::DEFAULT_HEIGHT,
                        const seed_t      seed   = constants::DEFAULT_SEED);

            std::size_t     getWidth(void)                                         const noexcept;
            std::size_t     getHeight(void)                                        const noexcept;
            seed_t          getSeed(void)                                          const noexcept;
            bool            canMoveTo(const survivor::position_t &position)        const noexcept;
            const cell::Cell &getCell(const survivor::position_t &position) const;
            const cell::Cell &getCell(
                                const std::size_t row,
                                const std::size_t line)             const;
            cell::Cell       &getCell(const survivor::position_t &position);
            cell::Cell       &getCell(
                                const std::size_t row,
                                const std::size_t line);

        private:
            std::size_t          _Width;
            std::size_t          _Height;
            seed_t               _Seed;
            std::vector<cell::Cell> _Cells;

            void _Generate(void)                                               noexcept;
            bool _IsPositionInside(const survivor::position_t &position) const noexcept;
            bool _IsPositionInside(
                    const std::size_t row,
                    const std::size_t line)                   const noexcept;

            bool _IsCellWalkable(const terrain::Terrain cell) const noexcept;
    };
}

#endif /* __WORLD_HPP__ */
