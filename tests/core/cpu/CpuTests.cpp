#include "pocketcore/core/cpu/Alu.hpp"
#include "pocketcore/core/cpu/Registers.hpp"

#include <catch2/catch_test_macros.hpp>

using pocketcore::core::cpu::Alu;
using pocketcore::core::cpu::Flag;
using pocketcore::core::cpu::Registers;

TEST_CASE("AF pair masks the unused low flag bits", "[cpu][registers]")
{
    Registers registers;
    registers.set_af(0x12FF);

    REQUIRE(registers.af() == 0x12F0);
    REQUIRE(registers.a() == 0x12);
    REQUIRE(registers.f() == 0xF0);
}

TEST_CASE("Register pairs preserve high and low byte ordering", "[cpu][registers]")
{
    Registers registers;
    registers.set_bc(0x1234);
    registers.set_de(0xABCD);
    registers.set_hl(0xFEDC);

    REQUIRE(registers.bc() == 0x1234);
    REQUIRE(registers.de() == 0xABCD);
    REQUIRE(registers.hl() == 0xFEDC);
}

TEST_CASE("8-bit addition reports zero, half carry, and carry", "[cpu][alu]")
{
    Registers registers;
    const auto result = Alu::add(registers, 0xFF, 0x01);

    REQUIRE(result == 0);
    REQUIRE(registers.flag(Flag::Zero));
    REQUIRE_FALSE(registers.flag(Flag::Subtract));
    REQUIRE(registers.flag(Flag::HalfCarry));
    REQUIRE(registers.flag(Flag::Carry));
}

TEST_CASE("8-bit subtraction reports borrow flags", "[cpu][alu]")
{
    Registers registers;
    const auto result = Alu::subtract(registers, 0x10, 0x01);

    REQUIRE(result == 0x0F);
    REQUIRE_FALSE(registers.flag(Flag::Zero));
    REQUIRE(registers.flag(Flag::Subtract));
    REQUIRE(registers.flag(Flag::HalfCarry));
    REQUIRE_FALSE(registers.flag(Flag::Carry));
}

TEST_CASE("Increment and decrement preserve carry", "[cpu][alu]")
{
    Registers registers;
    registers.set_flag(Flag::Carry, true);

    REQUIRE(Alu::increment(registers, 0x0F) == 0x10);
    REQUIRE(registers.flag(Flag::HalfCarry));
    REQUIRE(registers.flag(Flag::Carry));

    REQUIRE(Alu::decrement(registers, 0x10) == 0x0F);
    REQUIRE(registers.flag(Flag::HalfCarry));
    REQUIRE(registers.flag(Flag::Carry));
}

TEST_CASE("Adding to HL preserves the zero flag and reports 12-bit carry", "[cpu][alu]")
{
    Registers registers;
    registers.set_hl(0x0FFF);
    registers.set_flag(Flag::Zero, true);

    REQUIRE(Alu::add_hl(registers, 0x0001) == 0x1000);
    REQUIRE(registers.flag(Flag::Zero));
    REQUIRE_FALSE(registers.flag(Flag::Subtract));
    REQUIRE(registers.flag(Flag::HalfCarry));
    REQUIRE_FALSE(registers.flag(Flag::Carry));
}
