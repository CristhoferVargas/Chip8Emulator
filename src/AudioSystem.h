
#pragma once

#include "miniaudio.h"
#include <atomic>

class AudioSystem {
public:
    AudioSystem();
    ~AudioSystem();

    bool initialize();
    void update(bool soundEnabled);
    void shutdown();

private:
    ma_device device;

    std::atomic<bool> soundEnabled{false};
    bool initialized = false;

    static void audioCallback(
        ma_device* device,
        void* output,
        const void* input,
        ma_uint32 frameCount
    );
};
