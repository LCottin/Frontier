#ifndef __INVENTORY_HPP__
#define __INVENTORY_HPP__

#include <array>
#include <cstddef>
#include <optional>

#include "Resource.hpp"

namespace frontier::core::inventory
{
    namespace constants
    {
        inline constexpr std::size_t SLOT_COUNT = 8U;
    }

    namespace resource = frontier::core::resource;

    /* An empty slot is std::nullopt, an occupied slot always holds quantity > 0 */
    using slot_t  = std::optional<resource::ResourceStack>;
    using slots_t = std::array<slot_t, constants::SLOT_COUNT>;

    class Inventory
    {
        public:
            const slots_t       &getSlots(void)                                   const noexcept;
            bool                 isEmpty(void)                                    const noexcept;
            resource::quantity_t count(const resource::Resource resource)         const noexcept;
            bool                 contains(
                                    const resource::Resource resource,
                                    const resource::quantity_t quantity = 1U)     const noexcept;
            resource::quantity_t getFreeSpaceFor(const resource::Resource resource) const noexcept;

            /* Both return the quantity really added / removed */
            resource::quantity_t add(
                                    const resource::Resource   resource,
                                    const resource::quantity_t quantity)                noexcept;
            resource::quantity_t remove(
                                    const resource::Resource   resource,
                                    const resource::quantity_t quantity)                noexcept;

        private:
            slots_t _Slots;
    };
}

#endif /* __INVENTORY_HPP__ */
