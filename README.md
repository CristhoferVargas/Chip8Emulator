# CHIP-8 Emulator

A basic CHIP-8 emulator developed in C++ as a learning project. The goal is to understand the fundamentals of emulation, virtual CPU operation, memory management, instructions, and graphical rendering.

## Features

- Emulation of all 35 classic CHIP-8 instructions.
- 4 KB of memory.
- 16 general-purpose registers (V0–VF).
- Stack for subroutine calls and returns.
- 64 × 32 pixel display.
- 16-key input system.
- Independent timers running at 60 Hz.
- Configurable CPU execution frequency (currently 700 Hz).
- Basic sound generation using a buzzer.

## Technologies Used

- **C++:** Main programming language.
- **CMake:** Project configuration and build system.
- **GLFW:** Window creation and input handling.
- **GLAD:** OpenGL function loading.
- **OpenGL:** CHIP-8 display rendering.
- **miniaudio:** Audio playback.

## Project Structure

```text
Chip8Emulator/
│
├── include/
│   └── miniaudio.h
│
├── src/
│   ├── main.cpp
│   ├── chip8.h
│   ├── chip8.cpp
│   ├── DrawSystem.h
│   ├── DrawSystem.cpp
│   ├── AudioSystem.h
│   ├── AudioSystem.cpp
│   └── miniaudio.cpp
│
├── roms/
│   └── PONG.ch8
│
├── CMakeLists.txt
└── README.md
```

## Controls

The keyboard uses the traditional CHIP-8 key mapping:

| CHIP-8 | Keyboard |
|:---:|:---:|
| 1 2 3 C | 1 2 3 4 |
| 4 5 6 D | Q W E R |
| 7 8 9 E | A S D F |
| A 0 B F | Z X C V |

## Building and Running

The project uses CMake for compilation.

### Requirements

- A C++ compatible compiler.
- CMake.
- GLFW.
- GLAD.
- miniaudio.

### Build

Run the following commands from the project root directory:

```bash
cmake -S . -B build
cmake --build build
```

After building, run the generated executable inside the `build` directory.

## Architecture

The emulator is divided into three main components:

### Chip8

Handles the virtual machine emulation:

- Memory management.
- Registers.
- Stack.
- Instruction execution.
- Timers.
- Keyboard input.

### DrawSystem

Handles graphical rendering of the CHIP-8 display using OpenGL.

### AudioSystem

Handles basic sound generation using miniaudio.

## Timing

The emulator uses two independent timing systems:

- **CPU:** 700 cycles per second.
- **Timers:** 60 updates per second.

This allows the delay and sound timers to maintain their original timing regardless of the CPU instruction execution frequency.

## Project Goal

This project was developed for educational purposes, focusing on learning about:

- Basic computer architecture.
- Instruction emulation.
- Memory management.
- Input and output systems.
- Graphics rendering.
- Time management and timers.

