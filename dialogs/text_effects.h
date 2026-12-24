#ifndef ALIZA_TEXT_EFFECTS_H
#define ALIZA_TEXT_EFFECTS_H

#include <string>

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

// Displays dialogue with the selected console text effect.
// The default effect is ordinary typewriter text.
void dialogue(const std::string& text,
              TextEffect effect = TextEffect::Normal);

} // namespace aliza_text

#endif // ALIZA_TEXT_EFFECTS_H
