#ifndef ALIZA_TEXT_EFFECTS_H
#define ALIZA_TEXT_EFFECTS_H

#include <string>

using namespace std;

namespace aliza_text {

enum class TextEffect {
    Normal,
    Shaky,
    Glitch,
    Stutter,
    Unstable,
    Zalgo,
    Flicker,
    Reverse,
    Wave,
    Echo,
    Vanish,
    Rapid,
    Spaced,
    RandomCase,
    Rainbow,
    ContinuousGlitch
};

// Generates a corrupted version of text.
// Chance determines the percentage of characters that may be corrupted.
string corruptText(const string& text, int chance = 28);

// Displays dialogue with the selected text effect.
void dialogue(
    const string& text,
    TextEffect effect = TextEffect::Normal
);

}

#endif