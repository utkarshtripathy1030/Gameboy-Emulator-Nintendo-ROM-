#include "pocketcore/core/Emulator.hpp"

namespace pocketcore::core {

std::uint32_t Emulator::version() const noexcept
{
    return 0x00010000u;
}

} // namespace pocketcore::core
