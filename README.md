# CHIP-8 Emulator

A work-in-progress CHIP-8 emulator written from scratch in C, with a modular architecture that separates the CPU core from the SDL2 platform layer.

## Screenshot

![IBM Logo running in the CHIP-8 emulator](screenshots/ibm_logo.png)

## Current Status

The emulator can initialize the CHIP-8 state, load a ROM, execute the CHIP-8 instruction set listed below (including subroutines with stack bounds checking, conditional skips, arithmetic, bit shifts, and bitwise operations), and render **IBM Logo** in an SDL2 window.

### Core (`chip8`)
- 4 KB memory, 16 8-bit registers (`V0`–`VF`), index register (`I`), program counter (`PC`), 16-level stack, stack pointer (`SP`), and `64x32` monochrome display buffer
- Built-in hexadecimal fontset
- `chip8_init`, `chip8_load_rom`, and `chip8_cycle`
- Unit tests in `tests/test_chip8.c` covering initialization and ROM loading (runnable via CTest); opcode verification moving to visual test ROMs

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
| `FX18` | Set the sound timer to `VX` |
| `FX1E` | Add `VX` to `I` |
| `FX29` | Set `I` to the font sprite address for the hexadecimal digit `VX & 0x0F` |
| `FX33` | Store the hundreds, tens, and ones digits of `VX` at `I`, `I+1`, and `I+2` |
| `FX55` | Store `V0` through `VX` in memory starting at `I`, then advance `I` |
| `FX65` | Load `V0` through `VX` from memory starting at `I`, then advance `I` |

Memory transfers reject ranges that would extend past the 4 KB address space.

**Runtime limitations** — The CPU handles keypad and timer instructions, but SDL2 does not yet update the CHIP-8 keypad. The timers do not count down yet.

### Platform Layer (`platform` / SDL2)
- Resizable window with logical `64x32` resolution, nearest-neighbor scaling, and VSYNC (`platform_init`)
- `ARGB8888` streaming texture rendering from the monochrome display buffer (`platform_render`)
- Event polling with clean exit on window close or `Esc` (`platform_process_input`)
- Safe resource teardown (`platform_destroy`)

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
│   └── IBM Logo.ch8
├── screenshots/
│   └── ibm_logo.png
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

Run from the repository root (defaults to `roms/IBM Logo.ch8`):

```bash
./build/chip8
```

You can also pass a ROM path as a command-line argument:

```bash
./build/chip8 "roms/IBM Logo.ch8"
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

Press `Esc` or close the window to quit.

## License

Released under the MIT License. See the [LICENSE](LICENSE) file for details.
