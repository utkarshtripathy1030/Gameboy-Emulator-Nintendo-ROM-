#pragma once

#include "pocketcore/core/cpu/Registers.hpp"

#include <cstdint>

namespace pocketcore::core::cpu {

class Alu {
public:
    [[nodiscard]] static std::uint8_t add(Registers& registers, std::uint8_t lhs,
                                          std::uint8_t rhs, bool carryIn = false) noexcept;
    [[nodiscard]] static std::uint8_t subtract(Registers& registers, std::uint8_t lhs,
                                               std::uint8_t rhs, bool borrowIn = false) noexcept;
    [[nodiscard]] static std::uint8_t increment(Registers& registers, std::uint8_t value) noexcept;
    [[nodiscard]] static std::uint8_t decrement(Registers& registers, std::uint8_t value) noexcept;
    [[nodiscard]] static std::uint16_t add_hl(Registers& registers, std::uint16_t value) noexcept;
};

} // namespace pocketcore::core::cpu
