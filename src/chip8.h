#pragma once
#include "draw.h"
#include <chrono>

class Chip8 {
public:
    Chip8();
    void initialize();
    void loadROM(const char* filename);
    void emulateCycle();
    bool drawFlag; // Indicates if the screen needs to be redrawn
    bool once = false;
    void drawScreen();
    void setKeyState(int n, bool pressed);
    void handleInvalidOpcode(unsigned short opcode);
    unsigned char sound_timer; // Sound timer
    void updateTimers();
private:
    unsigned short opcode; // Current opcode
    unsigned char memory[4096]; // 4K memory
    unsigned char V[16]; // CPU registers: V0 to VF
    unsigned short I; // Index register
    unsigned short pc; // Program counter
    unsigned char delay_timer; // Delay timer
    unsigned short stack[16]; // Stack (16 levels)
    unsigned short sp; // Stack pointer
    unsigned char key[16]; // Keypad state (16 keys)
    DrawSystem drawSystem;
    void fetchOpcode();
    void decodeAndExecuteOpcode();
    std::chrono::steady_clock::time_point last_delay;
};
