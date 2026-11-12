#ifndef __NEEDS_SYSTEM_HPP__
#define __NEEDS_SYSTEM_HPP__

#include <cstdint>
#include <vector>
#include <unordered_map>

#include "Survivor.hpp"

namespace frontier::core::needs_system
{
    namespace survivor = frontier::core::survivor;

    class NeedsSystem
    {
        public:

            void update(std::vector<survivor::Survivor> &survivors);
            void onSurvivorCreated(const survivor::survivorID_t id);
            void onSurvivorRemoved(const survivor::survivorID_t id);

        private:
            struct SurvivorTimers
            {
                std::uint32_t satietyTimer;
                std::uint32_t healthTimer;
            };

            std::unordered_map<survivor::survivorID_t, SurvivorTimers> _SurvivorTimers;
    };
}

#endif /* __NEEDS_SYSTEM_HPP__ */
