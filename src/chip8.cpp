#include "chip8.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>

using namespace std;

namespace {
constexpr unsigned short kProgramStart = 0x200;
constexpr std::array<unsigned char, 80> kFont = {
    0xF0,0x90,0x90,0x90,0xF0, 0x20,0x60,0x20,0x20,0x70,
    0xF0,0x10,0xF0,0x80,0xF0, 0xF0,0x10,0xF0,0x10,0xF0,
    0x90,0x90,0xF0,0x10,0x10, 0xF0,0x80,0xF0,0x10,0xF0,
    0xF0,0x80,0xF0,0x90,0xF0, 0xF0,0x10,0x20,0x40,0x40,
    0xF0,0x90,0xF0,0x90,0xF0, 0xF0,0x90,0xF0,0x10,0xF0,
    0xF0,0x90,0xF0,0x90,0x90, 0xE0,0x90,0xE0,0x90,0xE0,
    0xF0,0x80,0x80,0x80,0xF0, 0xE0,0x90,0x90,0x90,0xE0,
    0xF0,0x80,0xF0,0x80,0xF0, 0xF0,0x80,0xF0,0x80,0x80
};
}

Chip8::Chip8() : drawSystem(1366, 768) {
    initialize();
}

void Chip8::initialize() {
    std::fill(std::begin(V), std::end(V), 0);
    std::fill(std::begin(memory), std::end(memory), 0);
    std::copy(kFont.begin(), kFont.end(), memory + 0x50);
    std::fill(std::begin(stack), std::end(stack), 0);
    std::fill(std::begin(key), std::end(key), 0);
    opcode = 0;
    I = 0;
    sp = 0; 
    pc = 0x200;
    delay_timer = 0;
    sound_timer = 0;
    drawFlag = false;
    last_delay = std::chrono::steady_clock::now();
}

void Chip8::loadROM(const char* filename) {
    std::ifstream rom(filename, std::ios::binary);
    if (!rom){
        std::cerr << "No se pudo abrir la rom: "<< filename << std::endl;
        return;
    }

    rom.seekg(0, std::ios::end);
    std::streamsize size = rom.tellg();

    if( size < 0 || size > sizeof(memory) - 0x200){
        std::cerr << "El tamaño de la rom supera la memoria" << "\n";
        return;
    }

    rom.seekg(0, std::ios::beg);
    rom.read(reinterpret_cast<char*>(&memory[0x200]), size);

    if (!rom) {
        std::cerr << "Error al leer la ROM\n";
        return;
    }
}

void Chip8::emulateCycle() {

    //Determinar instrucción
    fetchOpcode();

    //Ejecutar instrucción
    decodeAndExecuteOpcode();

    //Reloj
    auto now = std::chrono::steady_clock::now();
    if (now - last_delay >= std::chrono::duration<double>(1.0 / 60.0)) {
        if (delay_timer > 0) {
            --delay_timer;
        }
        if (sound_timer > 0) {
            --sound_timer;
        }
        last_delay = now;
    }

    //Truncate once at startup, then record every executed cycle.
    // static std::ofstream results("resultados.txt", std::ios::out | std::ios::trunc);
    // if (results) {
    //     results << "Opcode: " << std::hex << opcode << '\n'
    //             << "pc: " << std::hex << pc << '\n'
    //             << "I: " << static_cast<int>(I) << '\n'
    //             << "Delay timer: " << static_cast<int>(delay_timer) << '\n'
    //             << "V: ";
    //     for (unsigned short i = 0; i < 16; ++i) {
    //         if (i > 0) results << ", ";
    //         results << static_cast<int>(V[i]);
    //     }
    //     results << '\n';
    // }
}

void Chip8::fetchOpcode() {
    opcode = (memory[pc] << 8 | memory[pc + 1]);
    pc += 2;
}

void Chip8::decodeAndExecuteOpcode(){
    unsigned short n = opcode;
    unsigned short digit = (n & 0xF000) >> 12;

        switch (digit){

        case 0: {
            switch (opcode) {
                case 0x00E0: {
                    drawSystem.clear();
                    drawFlag = true;
                    break;
                }

                case 0x00EE: {
                    if (sp > 0) {
                        sp--;
                        pc = stack[sp];
                    }
                    else {
                        cout << "Stack underflow" << endl;
                    }
                    break;
                }

                default: {
                    handleInvalidOpcode(opcode);
                    break;
                }
            }
            break;
        }

        case 1:{
            pc = opcode & 0x0FFF;
            break;
        }

        case 2:{
            unsigned short dir = opcode & 0x0FFF;
            if(sp < 16){
                    stack[sp] = pc;
                    sp++;
                    pc = dir;
            }
            else{
                cout << "Stack overflow" << endl;
            }
            break;
        }


        case 3:{
            // Defining expected and pos
            unsigned short pos = (opcode & 0x0F00) >> 8;
            unsigned short exp = opcode & 0x00FF;
            if( V[pos] == exp){
                pc += 2;
            }
            break;
        }

        case 4:{
            unsigned short pos = (opcode & 0x0F00) >> 8;
            unsigned short exp = opcode & 0x00FF;
            if( V[pos] != exp){
                pc += 2;
            }
            break;
        }

        case 5: {
            if ((opcode & 0x000F) != 0) {
                handleInvalidOpcode(opcode);
                break;
            }

            unsigned short x = (opcode & 0x0F00) >> 8;
            unsigned short y = (opcode & 0x00F0) >> 4;

            if (V[x] == V[y]) {
                pc += 2;
            }
            break;
        }

        // Guardar valor
        case 6:{
            //Definir digito y posición a guardar
            unsigned short pos = (n & 0x0F00) >> 8;
            unsigned short value = n & 0x00FF;

            //Guardar digito
            V[pos] = value;
            break;
        }

        case 7:{
            //Definir digito y posición a guardar
            unsigned short pos = (n & 0x0F00) >> 8;
            unsigned short value = n & 0x00FF;

            //Sumar digito
            V[pos] += value;
            break;
        }

        case 8:{
            unsigned short ins = opcode & 0x000F;
            
            unsigned short x = (opcode & 0x0F00) >> 8;
            unsigned short y = (opcode & 0x00F0) >> 4;

            switch (ins){
                case 0:{
                    V[x] = V[y];
                    break;
                }
                case 1:{
                    V[x] = V[x] | V[y];
                    break;
                }
                case 2:{
                    V[x] = V[x] & V[y];
                    break;
                }
                case 3:{
                    V[x] = V[x] ^ V[y];
                    break;
                }
                case 4: {
                    unsigned short sum = V[x] + V[y];
                    unsigned char result = sum & 0xFF;
                    unsigned char carry = (sum > 0xFF) ? 1 : 0;
                    V[x] = result;
                    V[0xF] = carry;
                    break;
                }
                case 5: {
                    unsigned char oldX = V[x];
                    unsigned char oldY = V[y];
                    unsigned char result = oldX - oldY;
                    unsigned char borrow = (oldX >= oldY) ? 1 : 0;
                    V[x] = result;
                    V[0xF] = borrow;
                    break;
                }
                case 6:{
                    unsigned short temp = V[y];
                    unsigned short bit = temp & 0x01;
                    unsigned short moved = temp >> 1;
                    V[15] = bit;
                    V[x] = moved;
                    break;
                }
                case 7: {
                    unsigned char oldX = V[x];
                    unsigned char oldY = V[y];
                    unsigned char result = oldY - oldX;
                    unsigned char borrow = (oldY >= oldX) ? 1 : 0;
                    V[x] = result;
                    V[0xF] = borrow;
                    break;
                }
                case 14:{
                    unsigned short temp = V[y];
                    unsigned short bit = (temp & 0x80) >> 7;
                    unsigned short moved = temp << 1;
                    V[15] = bit;
                    V[x] = moved;
                    break;
                }
                default:{
                    handleInvalidOpcode(opcode);
                    break;
                }
            }
            break;
        }

        case 9:{
            if((opcode & 0x000F) != 0){
                handleInvalidOpcode(opcode);
                break;
            }
            unsigned short x = (opcode & 0x0F00) >> 8;
            unsigned short y = (opcode & 0x00F0) >> 4;
            if(V[x] != V[y]){
                pc += 2;
            }
            break;
        }

        case 10:{
            //Definir valor
            unsigned short val = opcode & 0x0FFF;

            //Guardar en I
            I = val;
            break;
        }

        case 11:{
            unsigned short val = opcode & 0x0FFF;
            pc = val + V[0];
            break;
        }

        case 12:{
            unsigned char kk = opcode & 0x00FF;
            unsigned char x = (opcode & 0x0F00) >> 8;

            unsigned short val = (rand() % 256) & kk;
            V[x] = val;
            break;
        }

        case 13:{
            //Def parameters
            unsigned char x = (opcode & 0x0F00) >> 8;
            unsigned char y = (opcode & 0x00F0) >> 4;
            unsigned char longitud = opcode & 0x000F;
            V[15] = 0;
            drawFlag = true;
            if (I + longitud > 4096) {
                cerr << "Memory overflow" << endl;
                break;
            }
            for (int i = 0; i < longitud; i++){
                unsigned short byte = memory[I + i];
                for (int col = 0; col < 8; col++)
                {
                    unsigned short mask = 0x80 >> col;
                    if((byte & mask) != 0){
                        if (drawSystem.drawPixel((V[x] + col) % 64, (V[y] + i) % 32))
                        {
                            V[15] = 1;
                        }
                    }
                }
            }
            break;
        }

        case 14:{
            unsigned short x = (opcode & 0x0F00) >> 8;
            unsigned short ins = opcode & 0X00FF;

            if(!(V[x] < 16)){
                cerr << "Key error" << endl;
                break;
            }
            switch (ins){
                case 0x9E:{
                    if(key[V[x]]){
                        pc += 2;
                    }
                    break;
                }
                case 0xA1:{
                    if(!key[V[x]]){
                        pc += 2;
                    }
                    break;
                }
                default:{
                    handleInvalidOpcode(opcode);
                    break;
                }
            }
            break;
        }

        case 15:{
            // Determinar instrucción y posición
            unsigned short ins = n & 0x00FF;
            unsigned short pos = (n & 0x0F00) >> 8;

            switch (ins){
                case 0x07:{
                    V[pos] = delay_timer;
                    break;
                }
                case 0x0A:{
                    bool pressed = false;
                    int keyIndex;
                    for (int i = 0; i < 16; i++)
                    {
                        if (key[i]){
                            pressed = true;
                            keyIndex = i;
                            break;
                        }
                    }
                    if (pressed){
                        V[pos] = keyIndex;
                    }
                    else{
                        pc -= 2;
                    }
                    break;
                }
                case 0x33:{
                    unsigned int val = V[pos];
                    if((I + 2) < 4096){
                        memory[I] = val / 100;
                        memory[I + 1] = (val / 10) % 10;
                        memory[I + 2] = val % 10;
                    }
                    break;
                }
                case 0x55:{
                    if(I + pos >= 4096){
                        cerr << "Memory overflow" << endl;
                        break;
                    }
                    for (int i = 0; i <= pos; i++){
                        memory[I + i] = V[i];
                    }
                    break;
                }
                case 0x65:{
                    if(I + pos >= 4096){
                        cerr << "Memory overflow" << endl;
                        break;
                    }
                    for (int i = 0; i < pos + 1; i++){
                        V[i] = memory[I + i];
                    }
                    break;
                }
                case 0x15:{
                    delay_timer = V[pos];
                    break;
                }
                case 0x18:{
                    sound_timer = V[pos];
                    break;
                }
                case 0x29:{
                    I = 0x50 + (V[pos] & 0x000F) * 5;
                    break;
                }
                case 0x1E:{
                    I += V[pos];
                    break;
                }
                default:{
                    handleInvalidOpcode(opcode);
                    break;
                }
            }
            break;
        }

        default: 
            handleInvalidOpcode(opcode);
            break;
        }
}

void Chip8::drawScreen(){
    drawSystem.draw();
}

void Chip8::setKeyState(int n, bool pressed){
    key[n] = pressed;
}

void Chip8::handleInvalidOpcode(unsigned short opcode) {
    cerr << "Invalid opcode: 0x"
        << hex << opcode << dec
        << " at address: 0x"
        << hex << (pc - 2) << dec
        << endl;
}

void Chip8::updateTimers() {
    if (delay_timer > 0) {
        delay_timer--;
    }

    if (sound_timer > 0) {
        sound_timer--;
    }
}