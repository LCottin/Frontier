#include "World.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace frontier::core::world
{
    namespace
    {
        inline constexpr std::size_t SPAWN_FULL_ROW_STEP         = 1U;
        inline constexpr std::size_t SPAWN_SPARSE_ROW_MULTIPLIER = 2U;
    }

    std::optional<survivor::position_t> World::_FindNearestCell(
        const terrain::Terrain kind) const noexcept
    {
        const std::size_t centerX   = _WorldConfig.width / 2U;
        const std::size_t centerY   = _WorldConfig.height / 2U;
        const std::size_t maxRadius = std::max(_WorldConfig.width, _WorldConfig.height);

        for (std::size_t radius = 0U; radius <= maxRadius; radius++)
        {
            for (std::ptrdiff_t dy = -static_cast<std::ptrdiff_t>(radius);
                 dy <= static_cast<std::ptrdiff_t>(radius);
                 dy++)
            {
                const std::size_t absoluteDy =
                    (dy >= 0)
                        ? static_cast<std::size_t>(dy)
                        : static_cast<std::size_t>(-dy);
                const bool fullRow = (absoluteDy == radius);
                const std::ptrdiff_t step =
                    (fullRow || (radius == 0U))
                        ? static_cast<std::ptrdiff_t>(SPAWN_FULL_ROW_STEP)
                        : static_cast<std::ptrdiff_t>(SPAWN_SPARSE_ROW_MULTIPLIER * radius);

                for (std::ptrdiff_t dx = -static_cast<std::ptrdiff_t>(radius);
                     dx <= static_cast<std::ptrdiff_t>(radius);
                     dx += step)
                {
                    const std::ptrdiff_t candidateX =
                        static_cast<std::ptrdiff_t>(centerX) + dx;
                    const std::ptrdiff_t candidateY =
                        static_cast<std::ptrdiff_t>(centerY) + dy;

                    if ((candidateX >= 0) &&
                        (candidateY >= 0) &&
                        (static_cast<std::size_t>(candidateX) < _WorldConfig.width) &&
                        (static_cast<std::size_t>(candidateY) < _WorldConfig.height))
                    {
                        const std::size_t x = static_cast<std::size_t>(candidateX);
                        const std::size_t y = static_cast<std::size_t>(candidateY);

                        if (_Cells[y * _WorldConfig.width + x].getTerrain() == kind)
                        {
                            return survivor::position_t{
                                static_cast<std::uint32_t>(x),
                                static_cast<std::uint32_t>(y)};
                        }
                    }
                }
            }
        }

        return std::nullopt;
    }
}
