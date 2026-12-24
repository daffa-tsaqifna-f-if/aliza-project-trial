#include <windows.h>
#include <mmsystem.h>

#include "sfx.h"

namespace {
    bool typingSfxEnabled = true;

    const char* typingSound = "assets/audio/blip_1_root.wav";
}

void setTypingSfx(bool enabled) {
    typingSfxEnabled = enabled;
}

void playTypingSfx() {
    if (!typingSfxEnabled) {
        return;
    }

    PlaySoundA(
        typingSound,
        NULL,
        SND_FILENAME | SND_ASYNC | SND_NODEFAULT
    );
}