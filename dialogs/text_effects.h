#ifndef TEXT_EFFECTS_H
#define TEXT_EFFECTS_H

#include <string>

using namespace std;

namespace aliza_text {

enum class TextEffect {
    Normal,
    Rainbow,
    Glitch,
    ContinuousGlitch,
    Shaky,
    Flicker,
    Fade,
    Wave,
    RandomCase,
    Stutter,
    Unstable
};

string applyEffect(
    const string& text,
    TextEffect effect,
    int frame
);

int getEffectOffset(TextEffect effect, int frame);

bool shouldShowEffect(TextEffect effect, int frame);

int getEffectDelay(TextEffect effect, int baseDelay);

}

#endif