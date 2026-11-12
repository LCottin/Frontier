#include "Survivor.hpp"

void Survivor::displayInfo(std::ostream& output) const noexcept
{
    output << "Survivor ID: " << _ID << " | ";
    output << "Position: (" << _Position.x << ", " << _Position.y << ")" << " | ";
    output << "Satiety: " << static_cast<uint32_t>(_Satiety) << " | ";
    output << "Health: " << static_cast<uint32_t>(_Health);
}
