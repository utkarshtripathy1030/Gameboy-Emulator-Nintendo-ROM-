#pragma once

#include <cstdint>

namespace pocketcore::core {

class Emulator {
public:
    Emulator() = default;

    [[nodiscard]] std::uint32_t version() const noexcept;
};

} // namespace pocketcore::core
