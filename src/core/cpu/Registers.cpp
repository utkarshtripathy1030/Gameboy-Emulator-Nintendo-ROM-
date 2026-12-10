#include "pocketcore/core/cpu/Registers.hpp"

namespace pocketcore::core::cpu {

std::uint16_t Registers::af() const noexcept
{
    return static_cast<std::uint16_t>((static_cast<std::uint16_t>(a_) << 8) | f_);
}

std::uint16_t Registers::bc() const noexcept
{
    return static_cast<std::uint16_t>((static_cast<std::uint16_t>(b_) << 8) | c_);
}

std::uint16_t Registers::de() const noexcept
{
    return static_cast<std::uint16_t>((static_cast<std::uint16_t>(d_) << 8) | e_);
}

std::uint16_t Registers::hl() const noexcept
{
    return static_cast<std::uint16_t>((static_cast<std::uint16_t>(h_) << 8) | l_);
}

void Registers::set_af(std::uint16_t value) noexcept
{
    a_ = static_cast<std::uint8_t>(value >> 8);
    set_f(static_cast<std::uint8_t>(value));
}

void Registers::set_bc(std::uint16_t value) noexcept
{
    b_ = static_cast<std::uint8_t>(value >> 8);
    c_ = static_cast<std::uint8_t>(value);
}

void Registers::set_de(std::uint16_t value) noexcept
{
    d_ = static_cast<std::uint8_t>(value >> 8);
    e_ = static_cast<std::uint8_t>(value);
}

void Registers::set_hl(std::uint16_t value) noexcept
{
    h_ = static_cast<std::uint8_t>(value >> 8);
    l_ = static_cast<std::uint8_t>(value);
}

bool Registers::flag(Flag flagValue) const noexcept
{
    return (f_ & static_cast<std::uint8_t>(flagValue)) != 0;
}

void Registers::set_flag(Flag flagValue, bool enabled) noexcept
{
    const auto mask = static_cast<std::uint8_t>(flagValue);
    f_ = enabled ? static_cast<std::uint8_t>(f_ | mask)
                 : static_cast<std::uint8_t>(f_ & static_cast<std::uint8_t>(~mask));
}

} // namespace pocketcore::core::cpu
