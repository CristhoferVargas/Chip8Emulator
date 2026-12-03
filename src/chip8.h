#pragma once

class Chip8 {
public:

    unsigned short opcode; // Current opcode
    unsigned char memory[4096]; // 4K memory
    unsigned char V[16]; // CPU registers: V0 to VF
    unsigned short I; // Index register
    unsigned short pc; // Program counter
    unsigned char gfx[64 * 32]; // Total amount of pixels: 2048
    unsigned char delay_timer; // Delay timer
    unsigned char sound_timer; // Sound timer
    unsigned short stack[16]; // Stack (16 levels)
    unsigned short sp; // Stack pointer
    unsigned char key[16]; // Keypad state (16 keys)
    Chip8();
    void initialize();
    void loadROM(const char* filename);
    void emulateCycle();
    bool drawFlag; // Indicates if the screen needs to be redrawn
private:
    void fetchOpcode();
    void decodeAndExecuteOpcode();
};