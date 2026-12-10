#pragma once

#include <cstdint>

namespace pocketcore::core::cpu {

enum class Flag : std::uint8_t {
    Carry = 0x10,
    HalfCarry = 0x20,
    Subtract = 0x40,
    Zero = 0x80
};

class Registers {
public:
    [[nodiscard]] std::uint8_t a() const noexcept { return a_; }
    [[nodiscard]] std::uint8_t f() const noexcept { return f_; }
    [[nodiscard]] std::uint8_t b() const noexcept { return b_; }
    [[nodiscard]] std::uint8_t c() const noexcept { return c_; }
    [[nodiscard]] std::uint8_t d() const noexcept { return d_; }
    [[nodiscard]] std::uint8_t e() const noexcept { return e_; }
    [[nodiscard]] std::uint8_t h() const noexcept { return h_; }
    [[nodiscard]] std::uint8_t l() const noexcept { return l_; }
    [[nodiscard]] std::uint16_t pc() const noexcept { return pc_; }
    [[nodiscard]] std::uint16_t sp() const noexcept { return sp_; }

    void set_a(std::uint8_t value) noexcept { a_ = value; }
    void set_f(std::uint8_t value) noexcept { f_ = value & 0xF0; }
    void set_b(std::uint8_t value) noexcept { b_ = value; }
    void set_c(std::uint8_t value) noexcept { c_ = value; }
    void set_d(std::uint8_t value) noexcept { d_ = value; }
    void set_e(std::uint8_t value) noexcept { e_ = value; }
    void set_h(std::uint8_t value) noexcept { h_ = value; }
    void set_l(std::uint8_t value) noexcept { l_ = value; }
    void set_pc(std::uint16_t value) noexcept { pc_ = value; }
    void set_sp(std::uint16_t value) noexcept { sp_ = value; }

    [[nodiscard]] std::uint16_t af() const noexcept;
    [[nodiscard]] std::uint16_t bc() const noexcept;
    [[nodiscard]] std::uint16_t de() const noexcept;
    [[nodiscard]] std::uint16_t hl() const noexcept;

    void set_af(std::uint16_t value) noexcept;
    void set_bc(std::uint16_t value) noexcept;
    void set_de(std::uint16_t value) noexcept;
    void set_hl(std::uint16_t value) noexcept;

    [[nodiscard]] bool flag(Flag flag) const noexcept;
    void set_flag(Flag flag, bool enabled) noexcept;

private:
    std::uint8_t a_ = 0;
    std::uint8_t f_ = 0;
    std::uint8_t b_ = 0;
    std::uint8_t c_ = 0;
    std::uint8_t d_ = 0;
    std::uint8_t e_ = 0;
    std::uint8_t h_ = 0;
    std::uint8_t l_ = 0;
    std::uint16_t pc_ = 0;
    std::uint16_t sp_ = 0;
};

} // namespace pocketcore::core::cpu
