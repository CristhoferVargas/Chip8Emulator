#include <glad/glad.h>
#include <GLFW/glfw3.h>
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

    chip8.loadROM("roms/PONG.ch8");

    // ==================================
    // 6. BUCLE PRINCIPAL
    // ==================================

    while (!glfwWindowShouldClose(window))
    {
        // Procesar controles
        glfwPollEvents();

        // Ejecutar instrucciones del CHIP-8
        chip8.emulateCycle();

    if (chip8.drawFlag)
            {
                // Renderizar pantalla
                glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
                glClear(GL_COLOR_BUFFER_BIT);

                // Aquí dibujarías los píxeles del CHIP-8
                // chip8.draw();

                glfwSwapBuffers(window);
                chip8.drawFlag = false;
            }   

        // Renderizar pantalla
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Aquí dibujarías los píxeles del CHIP-8
        // chip8.draw();

        glfwSwapBuffers(window);
    }

    // 7. Liberar recursos
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}