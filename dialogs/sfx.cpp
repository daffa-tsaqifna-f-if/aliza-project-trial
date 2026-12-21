#define MINIAUDIO_IMPLEMENTATION
#include "../miniaudio.h"

#include "sfx.h"

#include <iostream>

using namespace std;

namespace {
    ma_engine engine;
    ma_sound typingSound;

    bool engineInitialized = false;
    bool soundInitialized = false;
    bool typingSfxEnabled = true;

    // CHANGE THIS TO ADJUST AUDIO SPEED
    float typingSfxPitch = 1.0f;

    bool initializeTypingSfx() {
        if (!engineInitialized) {
            if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
                cerr << "Failed to initialize audio engine.\n";
                return false;
            }

            engineInitialized = true;
        }

        if (!soundInitialized) {
            if (ma_sound_init_from_file(
                &engine,
                "assets/audio/blip_1_root.wav",
                MA_SOUND_FLAG_DECODE | MA_SOUND_FLAG_NO_SPATIALIZATION,
                NULL,
                NULL,
                &typingSound
            ) != MA_SUCCESS) {
                cerr << "Failed to load typing sound.\n";
                return false;
            }

            soundInitialized = true;
            ma_sound_set_pitch(&typingSound, typingSfxPitch);
        }

        return true;
    }
}

void setTypingSfx(bool enabled) {
    typingSfxEnabled = enabled;
}

void setTypingSfxPitch(float pitch) {
    if (pitch <= 0.0f) {
        return;
    }

    typingSfxPitch = pitch;

    if (soundInitialized) {
        ma_sound_set_pitch(&typingSound, typingSfxPitch);
    }
}

void playTypingSfx() {
    if (!typingSfxEnabled || !initializeTypingSfx()) {
        return;
    }

    ma_sound_stop(&typingSound);
    ma_sound_seek_to_pcm_frame(&typingSound, 0);
    ma_sound_start(&typingSound);
}

void shutdownTypingSfx() {
    if (soundInitialized) {
        ma_sound_uninit(&typingSound);
        soundInitialized = false;
    }

    if (engineInitialized) {
        ma_engine_uninit(&engine);
        engineInitialized = false;
    }
}