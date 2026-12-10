#include "pocketcore/core/cpu/Alu.hpp"

namespace pocketcore::core::cpu {

std::uint8_t Alu::add(Registers& registers, std::uint8_t lhs, std::uint8_t rhs,
                      bool carryIn) noexcept
{
    const auto carry = static_cast<std::uint16_t>(carryIn ? 1 : 0);
    const auto result = static_cast<std::uint16_t>(lhs) + rhs + carry;
    registers.set_flag(Flag::Zero, static_cast<std::uint8_t>(result) == 0);
    registers.set_flag(Flag::Subtract, false);
    registers.set_flag(Flag::HalfCarry,
                       static_cast<unsigned>(lhs & 0x0F) + (rhs & 0x0F) + carry > 0x0F);
    registers.set_flag(Flag::Carry, result > 0xFF);
    return static_cast<std::uint8_t>(result);
}

std::uint8_t Alu::subtract(Registers& registers, std::uint8_t lhs, std::uint8_t rhs,
                           bool borrowIn) noexcept
{
    const auto borrow = static_cast<unsigned>(borrowIn ? 1 : 0);
    const auto subtrahend = static_cast<unsigned>(rhs) + borrow;
    const auto result = static_cast<std::uint8_t>(static_cast<unsigned>(lhs) - subtrahend);
    registers.set_flag(Flag::Zero, result == 0);
    registers.set_flag(Flag::Subtract, true);
    registers.set_flag(Flag::HalfCarry,
                       static_cast<unsigned>(lhs & 0x0F) < (rhs & 0x0F) + borrow);
    registers.set_flag(Flag::Carry, static_cast<unsigned>(lhs) < subtrahend);
    return result;
}

std::uint8_t Alu::increment(Registers& registers, std::uint8_t value) noexcept
{
    const auto result = static_cast<std::uint8_t>(value + 1);
    registers.set_flag(Flag::Zero, result == 0);
    registers.set_flag(Flag::Subtract, false);
    registers.set_flag(Flag::HalfCarry, (value & 0x0F) == 0x0F);
    return result;
}

std::uint8_t Alu::decrement(Registers& registers, std::uint8_t value) noexcept
{
    const auto result = static_cast<std::uint8_t>(value - 1);
    registers.set_flag(Flag::Zero, result == 0);
    registers.set_flag(Flag::Subtract, true);
    registers.set_flag(Flag::HalfCarry, (value & 0x0F) == 0);
    return result;
}

std::uint16_t Alu::add_hl(Registers& registers, std::uint16_t value) noexcept
{
    const auto lhs = registers.hl();
    const auto result = static_cast<std::uint32_t>(lhs) + value;
    registers.set_flag(Flag::Subtract, false);
    registers.set_flag(Flag::HalfCarry,
                       static_cast<std::uint32_t>(lhs & 0x0FFF) + (value & 0x0FFF) > 0x0FFF);
    registers.set_flag(Flag::Carry, result > 0xFFFF);
    return static_cast<std::uint16_t>(result);
}

} // namespace pocketcore::core::cpu
