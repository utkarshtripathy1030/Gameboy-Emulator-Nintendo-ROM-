#include "pocketcore/core/Emulator.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Emulator foundation exposes a version", "[core][emulator]")
{
    const pocketcore::core::Emulator emulator;
    REQUIRE(emulator.version() == 0x00010000u);
}
