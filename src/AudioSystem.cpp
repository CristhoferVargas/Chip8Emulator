
#include "AudioSystem.h"
#include <iostream>

AudioSystem::AudioSystem() {
}

AudioSystem::~AudioSystem() {
    shutdown();
}

bool AudioSystem::initialize() {
    ma_device_config config = ma_device_config_init(
        ma_device_type_playback
    );

    config.playback.format = ma_format_f32;
    config.playback.channels = 2;
    config.sampleRate = 48000;

    config.dataCallback = audioCallback;
    config.pUserData = this;

    ma_result result = ma_device_init(
        nullptr,
        &config,
        &device
    );

    if (result != MA_SUCCESS) {
        std::cout << "Error inicializando dispositivo de audio\n";
        return false;
    }

    result = ma_device_start(&device);

    if (result != MA_SUCCESS) {
        std::cout << "Error iniciando dispositivo de audio\n";
        ma_device_uninit(&device);
        return false;
    }

    initialized = true;
    return true;
}

void AudioSystem::update(bool enabled) {
    soundEnabled.store(enabled);
}

void AudioSystem::shutdown() {
    if (initialized) {
        ma_device_uninit(&device);
        initialized = false;
    }
}

void AudioSystem::audioCallback(
    ma_device* device,
    void* output,
    const void* input,
    ma_uint32 frameCount
) {
    auto* audio = static_cast<AudioSystem*>(device->pUserData);
    auto* outputBuffer = static_cast<float*>(output);

    const float frequency = 440.0f;
    const float sampleRate = static_cast<float>(device->sampleRate);
    const float amplitude = 0.08f;

    static double phase = 0.0;

    const double phaseIncrement = frequency / sampleRate;

    for (ma_uint32 i = 0; i < frameCount; i++) {

        float sample = 0.0f;

        if (audio->soundEnabled.load()) {

            sample = (phase < 0.5) ? amplitude : -amplitude;

            phase += phaseIncrement;

            if (phase >= 1.0)
                phase -= 1.0;
        }

        // Audio estéreo: dos canales por frame
        outputBuffer[i * 2] = sample;
        outputBuffer[i * 2 + 1] = sample;
    }
}

