#include "pocketcore/core/Emulator.hpp"

#include <iostream>

int main()
{
    pocketcore::core::Emulator emulator;
    std::cout << "PocketCore foundation " << emulator.version() << '\n';
    return 0;
}
