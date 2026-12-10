# PocketCore

PocketCore is a from-scratch Nintendo Game Boy (DMG-01) emulator project written in C++20.

The current implementation includes the build foundation, a CPU register file, and tested SM83 8-bit/16-bit
arithmetic flag helpers. Instruction execution, memory, cartridge, PPU, APU, debugger, and desktop interface
are still in progress.

## Requirements

- Windows 10 or Windows 11
- CMake 3.25 or newer
- MSVC 2022 (recommended) or LLVM Clang
- Ninja (for the LLVM and MinGW presets)
- vcpkg

## Configure and build

Double-click `run.bat` for a one-click Visual Studio build, test, and launch.
You can also run the commands below manually:

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --preset windows-debug
```

The optional LLVM and MinGW presets use Ninja: `windows-clang-debug` and `windows-mingw-debug`.
