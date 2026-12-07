#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include "chip8.h"
#include "AudioSystem.h"

#include <iostream>

using namespace std;

Chip8 chip8;
AudioSystem audio;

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

    // Inicializar emulador
    chip8.initialize();
    chip8.loadROM("roms/PONG.ch8");

    // Inicializar audio
    if (!audio.initialize()) {
        std::cout << "Error inicializando el audio\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    using clock = std::chrono::steady_clock;

    auto lastUpdate = clock::now();

    const double cpuInterval = 1.0 / 700.0;
    const double timerInterval = 1.0 / 60.0;

    double cpuAccumulator = 0.0;
    double timerAccumulator = 0.0;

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
        // Calcular el tiempo transcurrido
        auto now = clock::now();
        double deltaTime = std::chrono::duration<double>(
            now - lastUpdate
        ).count();
        lastUpdate = now;

        // Acumular tiempo para cada sistema
        cpuAccumulator += deltaTime;
        timerAccumulator += deltaTime;

        // Ejecutar CPU a 700 Hz
        while (cpuAccumulator >= cpuInterval) {
            chip8.emulateCycle();
            cpuAccumulator -= cpuInterval;
        }

        // Actualizar temporizadores a 60 Hz
        while (timerAccumulator >= timerInterval) {
            chip8.updateTimers();
            timerAccumulator -= timerInterval;
        }

        // Actualizar sonido
        audio.update(chip8.sound_timer > 0);
        audio.update(chip8.sound_timer > 0);

        // Dibujar
        if (chip8.drawFlag) {
            chip8.drawScreen();
            chip8.drawFlag = false;
        }
        glfwSwapBuffers(window);
    }

    // 7. Liberar recursos
    audio.shutdown();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
