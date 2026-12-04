#pragma once

using namespace std;

class DrawSystem{
    private:
        bool gfx[32][64]; //Pixeles
        float pixelColor[3] = {1.0, 0.0, 0.0}; //Color del pixel
        int width; //Ancho de la pantalla
        int heigth; //Alto de la pantalla

    public:
        DrawSystem();
        void drawPixel(int x, int y);
        void draw();
};