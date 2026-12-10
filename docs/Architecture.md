# Architecture

PocketCore separates hardware emulation from desktop presentation:

- `include/pocketcore/core`: public core interfaces.
- `src/core`: CPU, memory, cartridge, PPU, APU, timers, interrupts, joypad, serial, and emulator implementation.
- `src/frontend`: SDL2 window, renderer, audio, input, and Dear ImGui interface.
- `src/debugger`: hardware debugger.
- `src/persistence`: cartridge saves and save states.
- `src/utilities`: configuration and shared utilities.

The emulation core must remain independent of SDL2, Dear ImGui, and platform APIs.
