#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <ctime>
#include "chip8.h"

#include <iostream>

using namespace std;

Chip8 chip8;

int main()
{
    // 1. Inicializar GLFW
    if (!glfwInit())
    {
        cout << "Error iniciando GLFW\n";
        return -1;
    }

    srand(static_cast<unsigned int>(std::time(nullptr)));

    // 2. Configurar OpenGL
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 3. Crear ventana
    GLFWwindow* window = glfwCreateWindow(
        1366, 768,
        "CHIP-8 Emulator",
        nullptr, nullptr
    );

    if (!window)
    {
        cout << "Error creando ventana\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // 4. Inicializar GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        cout << "Error cargando GLAD\n";
        glfwTerminate();
        return -1;
    }

    // ==================================
    // 5. INICIALIZAR TU EMULADOR CHIP-8
    // ==================================

    chip8.initialize();

    // Aquí cargarías tu ROM
    // chip8.loadROM("roms/PONG.ch8");

    chip8.loadROM("roms/6-keypad.ch8");

    // ==================================
    // 6. BUCLE PRINCIPAL
    // ==================================

    while (!glfwWindowShouldClose(window))
    {
        // Procesar controles
        glfwPollEvents();

        // Ejecutar instrucciones del CHIP-8
        chip8.setKeyState(0, glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS);
        chip8.setKeyState(1, glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS);
        chip8.setKeyState(2, glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS);
        chip8.setKeyState(3, glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS);
        chip8.setKeyState(4, glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS);
        chip8.setKeyState(5, glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);
        chip8.setKeyState(6, glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS);
        chip8.setKeyState(7, glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
        chip8.setKeyState(8, glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);
        chip8.setKeyState(9, glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS);
        chip8.setKeyState(10, glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS);
        chip8.setKeyState(11, glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS);
        chip8.setKeyState(12, glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS);
        chip8.setKeyState(13, glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS);
        chip8.setKeyState(14, glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS);
        chip8.setKeyState(15, glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS);
        chip8.emulateCycle();

        // Dibujar la pantalla una vez por cuadro
        chip8.drawScreen();
        chip8.drawFlag = false;
        glfwSwapBuffers(window);
    }

    // 7. Liberar recursos
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
