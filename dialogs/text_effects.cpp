#include "text_effects.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cctype>
#include <iostream>
#include <random>
#include <thread>
#include <vector>

using namespace std;

namespace aliza_text {

namespace {

// ========================================
// RANDOM NUMBER GENERATOR
// ========================================

int randomInt(int minValue, int maxValue) {
    static mt19937 generator(random_device{}());

    uniform_int_distribution<int> distribution(
        minValue,
        maxValue
    );

    return distribution(generator);
}

// ========================================
// UTILITIES
// ========================================

void waitMs(int milliseconds) {
    this_thread::sleep_for(
        chrono::milliseconds(milliseconds)
    );
}

void clearLine() {
    cout << "\r\033[2K";
}

void typeNormally(const string& text, int delayMs) {
    for (char c : text) {
        cout << c << flush;
        waitMs(delayMs);
    }

    cout << '\n';
}

// ========================================
// NORMAL
// ========================================

void normalEffect(const string& text) {
    typeNormally(text, 35);
}

// ========================================
// SHAKY
// ========================================

void shakyEffect(const string& text) {
    const auto start = chrono::steady_clock::now();

    constexpr int durationMs = 1800;

    while (chrono::duration_cast<chrono::milliseconds>(
        chrono::steady_clock::now() - start
    ).count() < durationMs) {

        clearLine();

        int padding = 6 + randomInt(-3, 3);

        cout << string(padding, ' ')
             << text << flush;

        waitMs(55);
    }

    clearLine();
    cout << text << '\n';
}

// ========================================
// GLITCH
// ========================================

string makeCorrupted(const string& text) {
    static const vector<string> symbols = {
        u8"☠", u8"☣", u8"⚠", u8"✠",
        u8"✟", u8"♠", u8"♣", u8"♦",
        u8"⌘", u8"⌖", u8"◈", u8"⊗",
        u8"⛧", u8"※", u8"✦", u8"⚙"
    };

    string corrupted;
    corrupted.reserve(text.size() * 3);

    bool replaced = false;

    for (char c : text) {
        if (c != ' ' && randomInt(1, 100) <= 28) {

            corrupted += symbols[
                randomInt(0, static_cast<int>(symbols.size()) - 1)
            ];

            replaced = true;
        }
        else {
            corrupted += c;
        }
    }

    if (!replaced) {
        corrupted.clear();

        bool firstCharacterReplaced = false;

        for (char c : text) {
            if (c != ' ' && !firstCharacterReplaced) {
                corrupted += u8"☠";
                firstCharacterReplaced = true;
            }
            else {
                corrupted += c;
            }
        }
    }

    return corrupted;
}

void glitchEffect(const string& text) {
    string displayed;
    displayed.reserve(text.size());

    for (char c : text) {
        displayed += c;

        if (randomInt(1, 100) <= 24 && !displayed.empty()) {

            for (int burst = 0; burst < randomInt(1, 2); burst++) {

                clearLine();
                cout << makeCorrupted(displayed) << flush;

                waitMs(randomInt(65, 145));

                clearLine();
                cout << displayed << flush;

                waitMs(35);
            }
        }
        else {
            cout << c << flush;
        }

        waitMs(randomInt(25, 65));
    }

    cout << '\n';
}

// ========================================
// STUTTER
// ========================================

void stutterEffect(const string& text) {
    for (char c : text) {
        cout << c << flush;

        if (c != ' ' && randomInt(1, 100) <= 16) {

            waitMs(90);
            cout << c << flush;

            if (randomInt(1, 100) <= 30) {
                cout << c << flush;
            }
        }

        waitMs(randomInt(25, 75));
    }

    cout << '\n';
}

// ========================================
// UNSTABLE
// ========================================

void unstableEffect(const string& text) {
    for (char c : text) {
        cout << c << flush;

        waitMs(randomInt(15, 145));

        if (c != ' ' && randomInt(1, 100) <= 10) {
            cout << c << flush;
            waitMs(110);
        }

        if (randomInt(1, 100) <= 8) {
            waitMs(randomInt(250, 750));
        }
    }

    cout << '\n';
}

// ========================================
// ZALGO
// ========================================

void zalgoEffect(const string& text) {
    static const array<string, 8> marks = {
        "\u0301", "\u0300", "\u0302", "\u0303",
        "\u0307", "\u0308", "\u0336", "\u0338"
    };

    for (char c : text) {
        cout << c;

        if (c != ' ') {
            int count = randomInt(1, 3);

            for (int i = 0; i < count; i++) {
                cout << marks[
                    randomInt(0, static_cast<int>(marks.size()) - 1)
                ];
            }
        }

        cout << flush;
        waitMs(35);
    }

    cout << '\n';
}

// ========================================
// FLICKER
// ========================================

void flickerEffect(const string& text) {
    for (char c : text) {
        cout << c << flush;
        waitMs(25);
    }

    for (int i = 0; i < 7; i++) {
        clearLine();

        if (i % 2 == 0) {
            cout << text << flush;
        }
        else {
            cout << flush;
        }

        waitMs(randomInt(70, 150));
    }

    clearLine();
    cout << text << '\n';
}

// ========================================
// REVERSE
// ========================================

void reverseEffect(const string& text) {
    string reversed = text;

    reverse(reversed.begin(), reversed.end());

    typeNormally(reversed, 35);
}

// ========================================
// WAVE
// ========================================

void waveEffect(const string& text) {
    array<string, 3> rows;

    for (string& row : rows) {
        row.assign(text.size(), ' ');
    }

    cout << "\n\n\n" << flush;

    for (int frame = 0; frame < 18; frame++) {

        for (string& row : rows) {
            fill(row.begin(), row.end(), ' ');
        }

        for (size_t i = 0; i < text.size(); i++) {

            double angle = static_cast<double>(i) * 0.65
                         + frame * 0.38;

            int row = static_cast<int>(
                (sin(angle) + 1.0) * 0.5 * 2.0 + 0.5
            );

            rows[min(2, row)][i] = text[i];
        }

        cout << "\033[3A";

        for (const string& row : rows) {
            cout << "\r\033[2K" << row << '\n';
        }

        cout << flush;
        waitMs(85);
    }

    cout << text << '\n';
}

// ========================================
// ECHO
// ========================================

void echoEffect(const string& text) {
    typeNormally(text, 30);

    waitMs(150);

    cout << "\033[90m" << text << "\033[0m\n";

    waitMs(100);

    cout << "\033[90m" << text << "\033[0m\n";
}

// ========================================
// VANISH
// ========================================

void vanishEffect(const string& text) {
    for (char c : text) {
        cout << c << flush;
        waitMs(30);
    }

    for (size_t length = text.size(); length > 0; length--) {

        clearLine();

        cout << text.substr(0, length - 1) << flush;

        waitMs(45);
    }

    clearLine();
    cout << '\n';
}

// ========================================
// RAPID
// ========================================

void rapidEffect(const string& text) {
    typeNormally(text, 5);
}

// ========================================
// SPACED
// ========================================

void spacedEffect(const string& text) {
    for (char c : text) {
        cout << c << flush;

        if (c != ' ') {
            cout << (randomInt(1, 100) <= 35 ? "   " : " ")
                 << flush;
        }

        waitMs(45);
    }

    cout << '\n';
}

// ========================================
// RANDOM CASE
// ========================================

void randomCaseEffect(const string& text) {
    for (unsigned char c : text) {

        if (isalpha(c)) {

            char output = randomInt(0, 1) == 0
                ? static_cast<char>(tolower(c))
                : static_cast<char>(toupper(c));

            cout << output;
        }
        else {
            cout << static_cast<char>(c);
        }

        cout << flush;
        waitMs(35);
    }

    cout << '\n';
}

// ========================================
// RAINBOW
// ========================================

void rainbowEffect(const string& text) {
    static const array<const char*, 6> colors = {
        "\033[31m", "\033[33m", "\033[32m",
        "\033[36m", "\033[34m", "\033[35m"
    };

    size_t colorIndex = 0;

    for (char c : text) {

        if (c != ' ') {
            cout << colors[colorIndex % colors.size()];
            colorIndex++;
        }

        cout << c << "\033[0m" << flush;

        waitMs(30);
    }

    cout << '\n';
}

} // End of internal functions


// ========================================
// PUBLIC CORRUPTION FUNCTION
// ========================================

string corruptText(const string& text, int chance) {

    static const string symbols = "@#$%!?/\\|[]{}<>";

    if (chance <= 0 || text.empty()) {
        return text;
    }

    if (chance > 100) {
        chance = 100;
    }

    string result = text;
    bool changed = false;

    for (char& c : result) {

        if (c != ' ' && c != '\t' && randomInt(1, 100) <= chance) {

            int index = randomInt(
                0,
                static_cast<int>(symbols.size()) - 1
            );

            c = symbols[index];

            changed = true;
        }
    }

    // Ensure at least one visible character is corrupted.
    if (!changed) {

        for (char& c : result) {

            if (c != ' ' && c != '\t') {

                int index = randomInt(
                    0,
                    static_cast<int>(symbols.size()) - 1
                );

                c = symbols[index];

                break;
            }
        }
    }

    return result;
}


// ========================================
// MAIN TEXT EFFECT FUNCTION
// ========================================

void dialogue(const string& text, TextEffect effect) {

    switch (effect) {

        case TextEffect::Normal:
            normalEffect(text);
            break;

        case TextEffect::Shaky:
            shakyEffect(text);
            break;

        case TextEffect::Glitch:
            glitchEffect(text);
            break;

        case TextEffect::Stutter:
            stutterEffect(text);
            break;

        case TextEffect::Unstable:
            unstableEffect(text);
            break;

        case TextEffect::Zalgo:
            zalgoEffect(text);
            break;

        case TextEffect::Flicker:
            flickerEffect(text);
            break;

        case TextEffect::Reverse:
            reverseEffect(text);
            break;

        case TextEffect::Wave:
            waveEffect(text);
            break;

        case TextEffect::Echo:
            echoEffect(text);
            break;

        case TextEffect::Vanish:
            vanishEffect(text);
            break;

        case TextEffect::Rapid:
            rapidEffect(text);
            break;

        case TextEffect::Spaced:
            spacedEffect(text);
            break;

        case TextEffect::RandomCase:
            randomCaseEffect(text);
            break;

        case TextEffect::Rainbow:
            rainbowEffect(text);
            break;

        case TextEffect::ContinuousGlitch:
            normalEffect(text);
            break;
    }
}

} // namespace aliza_text