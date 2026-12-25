#include "text_effects.h"

#include <algorithm>
#include <cmath>
#include <cctype>
#include <random>
#include <string>

using namespace std;

namespace aliza_text {

namespace {

int randomInt(int minimum, int maximum) {
    static mt19937 generator(random_device{}());

    uniform_int_distribution<int> distribution(
        minimum,
        maximum
    );

    return distribution(generator);
}

string rainbowText(const string& text) {
    const string colors[] = {
        "\033[31m",
        "\033[33m",
        "\033[32m",
        "\033[36m",
        "\033[34m",
        "\033[35m"
    };

    string result;

    int colorIndex = 0;

    for (char c : text) {
        if (c == ' ') {
            result += c;
            continue;
        }

        result += colors[colorIndex % 6];
        result += c;
        result += "\033[0m";

        colorIndex++;
    }

    return result;
}

string glitchText(const string& text, int chance) {
    const string symbols = "@#$%!?/\\|[]{}<>";

    string result = text;

    for (char& c : result) {
        if (c != ' ' && randomInt(1, 100) <= chance) {
            c = symbols[randomInt(0, symbols.size() - 1)];
        }
    }

    return result;
}

string randomCaseText(const string& text) {
    string result = text;

    for (char& c : result) {
        unsigned char character = static_cast<unsigned char>(c);

        if (!isalpha(character)) {
            continue;
        }

        if (randomInt(0, 1) == 0) {
            c = static_cast<char>(tolower(character));
        }
        else {
            c = static_cast<char>(toupper(character));
        }
    }

    return result;
}

string stutterText(const string& text, int frame) {
    string result;

    for (size_t i = 0; i < text.size(); i++) {
        result += text[i];

        if (
            text[i] != ' ' &&
            (static_cast<int>(i) + frame) % 7 == 0
        ) {
            result += text[i];
        }
    }

    return result;
}

string waveText(const string& text, int frame) {
    string result;

    for (size_t i = 0; i < text.size(); i++) {
        result += text[i];

        double wave = sin(
            static_cast<double>(i) * 0.7 + frame * 0.4
        );

        if (wave > 0.65 && text[i] != ' ') {
            result += " ";
        }
    }

    return result;
}

}

// ========================================
// APPLY VISUAL EFFECT
// ========================================

string applyEffect(
    const string& text,
    TextEffect effect,
    int frame
) {
    switch (effect) {

        case TextEffect::Normal:
            return text;

        case TextEffect::Rainbow:
            return rainbowText(text);

        case TextEffect::Glitch:
            return glitchText(text, 18);

        case TextEffect::ContinuousGlitch:
            return glitchText(text, 25);

        case TextEffect::Shaky:
            return text;

        case TextEffect::Flicker:
            return text;

        case TextEffect::Fade:
            if (frame < 5) {
                return "\033[90m" + text + "\033[0m";
            }

            return "\033[97m" + text + "\033[0m";

        case TextEffect::Wave:
            return waveText(text, frame);

        case TextEffect::RandomCase:
            return randomCaseText(text);

        case TextEffect::Stutter:
            return stutterText(text, frame);

        case TextEffect::Unstable:
            return glitchText(text, 8);
    }

    return text;
}

// ========================================
// EFFECT POSITION
// ========================================

int getEffectOffset(TextEffect effect, int frame) {
    if (effect != TextEffect::Shaky) {
        return 0;
    }

    const int offsets[] = {
        0, 2, 1, -1, -2, 0, 1, -1
    };

    return offsets[frame % 8];
}

// ========================================
// EFFECT VISIBILITY
// ========================================

bool shouldShowEffect(TextEffect effect, int frame) {
    if (effect == TextEffect::Flicker) {
        return frame % 4 != 0;
    }

    return true;
}

// ========================================
// EFFECT TIMING
// ========================================

int getEffectDelay(TextEffect effect, int baseDelay) {
    if (effect != TextEffect::Unstable) {
        return baseDelay;
    }

    return randomInt(
        max(1, baseDelay / 2),
        max(2, baseDelay * 2)
    );
}

}