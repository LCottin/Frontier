#ifndef __CELL_HPP__
#define __CELL_HPP__

#include <array>
#include <cstdint>

#include "Terrain.hpp"
#include "Resource.hpp"

namespace frontier::core::cell
{
    namespace constants
    {
        inline constexpr std::uint32_t MAX_QUANTITY_PER_RESOURCE = 256U;
    }

    namespace terrain  = frontier::core::terrain;
    namespace resource = frontier::core::resource;

    class Cell
    {
        public:
            explicit Cell(const terrain::Terrain terrain = terrain::Terrain::GRASS) noexcept;

            terrain::Terrain     getTerrain(void)                                       const noexcept;
            resource::quantity_t getResourceQuantity(const resource::Resource resource) const noexcept;
            bool                 hasResources(void)                                     const noexcept;

            resource::quantity_t addResource(
                                    const resource::Resource   resource,
                                    const resource::quantity_t quantity)                      noexcept;

            resource::quantity_t takeResource(
                                    const resource::Resource   resource,
                                    const resource::quantity_t quantity)                      noexcept;

        private:
            terrain::Terrain                                                      _Terrain;
            std::array<resource::quantity_t, resource::constants::RESOURCE_COUNT> _Resources;
    };
}

#endif /* __CELL_HPP__ */
