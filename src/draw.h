#pragma once

using namespace std;

class DrawSystem{
    private:
        bool gfx[32][64]; //Pixeles
        float pixelColor[3] = {1.0, 0.0, 0.0}; //Color del pixel
        float backColor[4] = {0.0f, 0.0f, 0.0f, 0.0f}; //Color del fondo
        int width; //Ancho de la pantalla
        int heigth; //Alto de la pantalla
    public:
        DrawSystem(int w, int h);
        bool drawPixel(int x, int y);
        void draw();
        void clear();
        void initialize();
};