# CHIP-8 Emulator

A CHIP-8 emulator written from scratch in C11, with a modular architecture that separates the CPU core from the SDL2 platform layer.

## Screenshots

| **IBM Logo** | **Pong** |
| :---: | :---: |
| ![IBM Logo running in the CHIP-8 emulator](screenshots/ibm_logo.png) | ![Pong running in the CHIP-8 emulator](screenshots/pong.png) |
| Classic test ROM verifying basic display clearing (`00E0`), index loading (`ANNN`), and sprite drawing (`DXYN`). | Two-player Pong (Paul Vervalin, 1990) exercising keypad input (`1`/`Q` and `4`/`R`), `VF` collision detection, fontset score rendering, and 60 Hz timing. |

| **Space Invaders — Title Screen** | **Space Invaders — Gameplay** |
| :---: | :---: |
| ![Space Invaders title screen in the CHIP-8 emulator](screenshots/space_invaders_title.png) | ![Space Invaders gameplay in the CHIP-8 emulator](screenshots/space_invaders_gameplay.png) |
| Title screen of David Winter's Space Invaders waiting for key input (`W` to start). | Active gameplay testing sprite animation, horizontal movement (`Q`/`E`), shooting (`W`), and collision detection. |

## Overview

The emulator implements the full 35-opcode CHIP-8 instruction set, 60 Hz delay timer and fixed-timestep execution (~600 Hz CPU clock), SDL2 video rendering, and full 16-key keypad input.

### Core (`chip8`)
- 4 KB memory, 16 8-bit registers (`V0`–`VF`), index register (`I`), program counter (`PC`), 16-level stack, stack pointer (`SP`), 60 Hz `delay_timer`, 16-key keypad state, and `64x32` monochrome display buffer
- Built-in hexadecimal fontset loaded at `0x050`–`0x09F`
- `chip8_init`, `chip8_load_rom`, `chip8_cycle`, and `chip8_tick`
- Unit tests in `tests/test_chip8.c` covering initialization, ROM loading, instruction families, memory bounds, and delay timer behavior (runnable via CTest)

### Audio (Intentionally Omitted)

Audio output and the CHIP-8 sound timer are **intentionally not implemented** by design. The goal of this project is to keep the codebase focused and lightweight around the CPU core, graphics, timing, and input without introducing an audio subsystem.

Because CHIP-8 programs cannot read the sound timer back, omitting `sound_timer` from the CPU state does not affect game logic or compatibility. The `FX18` (`LD ST, Vx`) opcode is still decoded and handled as a no-op so ROMs that trigger sound continue to run cleanly without errors.

### Implemented Opcodes (35 / 35)

| Opcode | Description |
| :--- | :--- |
| `00E0` | Clear the display |
| `00EE` | Return from subroutine (pops `PC` from the stack with underflow check) |
| `0NNN` | Legacy `SYS` call; ignored because CHIP-8 system routines are not available |
| `1NNN` | Jump to address `NNN` |
| `2NNN` | Call subroutine at address `NNN` (pushes `PC` onto the stack with overflow check) |
| `3XNN` | Skip next instruction if `VX == NN` |
| `4XNN` | Skip next instruction if `VX != NN` |
| `5XY0` | Skip next instruction if `VX == VY` |
| `6XNN` | Set register `VX` to `NN` |
| `7XNN` | Add `NN` to register `VX` (without affecting `VF`) |
| `8XY0` | Set register `VX` to the value of `VY` |
| `8XY1` | Set `VX` to the bitwise OR of `VX` and `VY` |
| `8XY2` | Set `VX` to the bitwise AND of `VX` and `VY` |
| `8XY3` | Set `VX` to the bitwise XOR of `VX` and `VY` |
| `8XY4` | Store the low byte of `VX + VY` in `VX` and set `VF` to the carry bit |
| `8XY5` | Set `VX` to `VX - VY` and `VF` to 1 if no borrow occurs, otherwise 0 |
| `8XY6` | Shift `VX` right by one bit and store the original least significant bit in `VF` |
| `8XY7` | Set `VX` to `VY - VX` and `VF` to 1 if no borrow occurs, otherwise 0 |
| `8XYE` | Shift `VX` left by one bit and store the original most significant bit in `VF` |
| `9XY0` | Skip next instruction if `VX != VY` |
| `ANNN` | Set index register `I` to `NNN` |
| `BNNN` | Jump to `NNN + V0`, wrapping to 12 bits |
| `CXNN` | Set `VX` to a random byte masked with `NN` using bitwise AND |
| `DXYN` | Draw an `N`-byte sprite at `(VX, VY)` with XOR drawing, clipping, and `VF` collision detection |
| `EX9E` | Skip the next instruction if key `VX & 0x0F` is pressed |
| `EXA1` | Skip the next instruction if key `VX & 0x0F` is not pressed |
| `FX07` | Copy the delay timer into `VX` |
| `FX0A` | Wait until a key is pressed and store the lowest pressed key index in `VX` |
| `FX15` | Set the delay timer to `VX` |
| `FX18` | Recognized as a no-op (audio and sound timer are intentionally omitted) |
| `FX1E` | Add `VX` to `I` |
| `FX29` | Set `I` to the font sprite address for the hexadecimal digit `VX & 0x0F` |
| `FX33` | Store the hundreds, tens, and ones digits of `VX` at `I`, `I+1`, and `I+2` |
| `FX55` | Store `V0` through `VX` in memory starting at `I`, then advance `I` |
| `FX65` | Load `V0` through `VX` from memory starting at `I`, then advance `I` |

Memory transfers reject ranges that would extend past the 4 KB address space.

### Platform Layer (`platform` / SDL2)
- Resizable window with logical `64x32` resolution, nearest-neighbor scaling, VSYNC, and software renderer fallback (`platform_init`)
- `ARGB8888` streaming texture rendering from the monochrome display buffer (`platform_render`)
- Fixed 60 Hz pacing loop executing 10 CPU cycles and 1 delay timer tick per step (~600 Hz CPU clock), independent of monitor refresh rate
- Event polling with CHIP-8 keypad press/release handling, focus-loss key reset, and clean exit on window close or `Esc` (`platform_process_input`)
- Safe resource teardown (`platform_destroy`)

### Controls

The SDL2 platform maps the left side of a QWERTY keyboard to the 16-key CHIP-8 keypad:

```text
CHIP-8 Keypad       Keyboard Mapping
1 2 3 C             1 2 3 4
4 5 6 D             Q W E R
7 8 9 E             A S D F
A 0 B F             Z X C V
```

Press `Esc` or close the window to quit.

## Project Structure

```text
chip_8/
├── include/
│   ├── chip8.h
│   └── platform.h
├── src/
│   ├── chip8.c
│   ├── main.c
│   └── platform.c
├── tests/
│   └── test_chip8.c
├── roms/
│   ├── IBM Logo.ch8
│   ├── pong.ch8
│   └── space_invaders.ch8
├── screenshots/
│   ├── ibm_logo.png
│   ├── pong.png
│   ├── space_invaders_gameplay.png
│   └── space_invaders_title.png
├── CMakeLists.txt
├── Makefile
├── LICENSE
└── README.md
```

## Build & Run

### Prerequisites
- A C11-compatible compiler (e.g., `clang` or `gcc`)
- CMake
- SDL2 (on macOS: `brew install sdl2`)

### Build with CMake

```bash
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build
```

Or using `make`:

```bash
make
make test
```

Run from the repository root (defaults to `roms/IBM Logo.ch8`):

```bash
./build/chip8
```

You can pass any ROM path as a command-line argument:

```bash
./build/chip8 roms/pong.ch8
./build/chip8 roms/space_invaders.ch8
```

### Run Unit Tests

```bash
ctest --test-dir build --output-on-failure
```

### Quick Build Without CMake

```bash
clang -std=c11 -Wall -Wextra -Wpedantic -Iinclude \
  src/main.c src/chip8.c src/platform.c \
  $(sdl2-config --cflags --libs) \
  -o chip8
./chip8
```

## License

Released under the MIT License. See the [LICENSE](LICENSE) file for details.
