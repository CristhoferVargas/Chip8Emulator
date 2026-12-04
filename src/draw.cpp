#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "draw.h"

using namespace std;

DrawSystem::DrawSystem(int w, int h){
    width = w;
    heigth = h;
    initialize();
};

void DrawSystem::initialize(){
    for (int i = 0; i < 32; i++){
        for (int j = 0; j < 64; j++){
            gfx[i][j] = false;
        }
    }
}

bool DrawSystem::drawPixel(int x, int y){
    if ((x < 0 || x > 63) || (y < 0 || y > 31)){
        cout << "Pixel fuera de los limites" << endl;
        return false;
    }
    if (gfx[y][x] == false){
        gfx[y][x] = true;
        return false;
    }
    else{
        gfx[y][x] = false;
        return true;
    }
}

void DrawSystem::draw() {
    // Limpia toda la ventana con el color de fondo
    glDisable(GL_SCISSOR_TEST);
    glClearColor(backColor[0], backColor[1], backColor[2], backColor[3]);
    glClear(GL_COLOR_BUFFER_BIT);

    const int cellWidth = width / 64;
    const int cellHeight = heigth / 32;

    glEnable(GL_SCISSOR_TEST);
    glClearColor(pixelColor[0], pixelColor[1], pixelColor[2], 1.0f);

    for (int y = 0; y < 32; ++y) {
        for (int x = 0; x < 64; ++x) {
            if (gfx[y][x]) {
                const int screenX = x * cellWidth;
                const int screenY = heigth - (y + 1) * cellHeight;

                glScissor(screenX, screenY, cellWidth, cellHeight);
                glClear(GL_COLOR_BUFFER_BIT);
            }
        }
    }

    glDisable(GL_SCISSOR_TEST);
}

void DrawSystem::clear(){
    for (int i = 0; i < 32; i++){
        for (int j = 0; j < 64; j++){
            gfx[i][j] = false;
        }
    }
}
