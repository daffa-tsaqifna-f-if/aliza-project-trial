#include "text_effects.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cctype>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

namespace aliza_text {
namespace {

int randomInt(int minValue, int maxValue) {
    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(minValue, maxValue);
    return distribution(generator);
}

void waitMs(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void clearLine() {
    // ANSI: return to column 1 and clear the current terminal line.
    std::cout << "\r\033[2K";
}

void typeNormally(const std::string& text, int delayMs) {
    for (char c : text) {
        std::cout << c << std::flush;
        waitMs(delayMs);
    }
    std::cout << '\n';
}

void normalEffect(const std::string& text) {
    typeNormally(text, 35);
}

void shakyEffect(const std::string& text) {
    // Redraw the complete sentence at a changing horizontal offset.
    const auto start = std::chrono::steady_clock::now();
    constexpr int durationMs = 1800;

    while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now() - start).count() < durationMs) {
        clearLine();
        const int padding = 6 + randomInt(-3, 3);
        std::cout << std::string(static_cast<std::size_t>(padding), ' ')
                  << text << std::flush;
        waitMs(55);
    }

    clearLine();
    std::cout << text << '\n';
}

std::string makeCorrupted(const std::string& text) {
    // Wingdings-like Unicode symbols (not the Microsoft Wingdings font itself).
    // The original dialogue is expected to be ordinary ASCII text.
    static const std::vector<std::string> symbols = {
        u8"☠", u8"☣", u8"⚠", u8"✠", u8"✟", u8"♠",
        u8"♣", u8"♦", u8"⌘", u8"⌖", u8"◈", u8"⊗",
        u8"⛧", u8"※", u8"✦", u8"⚙"
    };

    std::string corrupted;
    corrupted.reserve(text.size() * 3);
    bool replaced = false;

    for (char c : text) {
        if (c != ' ' && randomInt(1, 100) <= 28) {
            corrupted += symbols[static_cast<std::size_t>(
                randomInt(0, static_cast<int>(symbols.size()) - 1))];
            replaced = true;
        } else {
            corrupted += c;
        }
    }

    // Ensure every glitch burst changes at least one visible character.
    if (!replaced) {
        corrupted.clear();
        bool firstCharacterReplaced = false;
        for (char c : text) {
            if (c != ' ' && !firstCharacterReplaced) {
                corrupted += u8"☠";
                firstCharacterReplaced = true;
            } else {
                corrupted += c;
            }
        }
    }

    return corrupted;
}

void glitchEffect(const std::string& text) {
    std::string displayed;
    displayed.reserve(text.size());

    for (char c : text) {
        displayed += c;

        if (randomInt(1, 100) <= 24 && !displayed.empty()) {
            for (int burst = 0; burst < randomInt(1, 2); ++burst) {
                clearLine();
                std::cout << makeCorrupted(displayed) << std::flush;
                waitMs(randomInt(65, 145));

                clearLine();
                std::cout << displayed << std::flush;
                waitMs(35);
            }
        } else {
            std::cout << c << std::flush;
        }

        waitMs(randomInt(25, 65));
    }

    std::cout << '\n';
}

void stutterEffect(const std::string& text) {
    for (char c : text) {
        std::cout << c << std::flush;

        if (c != ' ' && randomInt(1, 100) <= 16) {
            waitMs(90);
            std::cout << c << std::flush;
            if (randomInt(1, 100) <= 30) {
                std::cout << c << std::flush;
            }
        }

        waitMs(randomInt(25, 75));
    }
    std::cout << '\n';
}

void unstableEffect(const std::string& text) {
    for (char c : text) {
        std::cout << c << std::flush;
        waitMs(randomInt(15, 145));

        if (c != ' ' && randomInt(1, 100) <= 10) {
            std::cout << c << std::flush;
            waitMs(110);
        }

        if (randomInt(1, 100) <= 8) {
            waitMs(randomInt(250, 750));
        }
    }
    std::cout << '\n';
}

void zalgoEffect(const std::string& text) {
    // Combining marks are UTF-8. The input dialogue should be ASCII for this demo.
    static const std::array<std::string, 8> marks = {
        "\u0301", "\u0300", "\u0302", "\u0303",
        "\u0307", "\u0308", "\u0336", "\u0338"
    };

    for (char c : text) {
        std::cout << c;
        if (c != ' ') {
            const int count = randomInt(1, 3);
            for (int i = 0; i < count; ++i) {
                std::cout << marks[static_cast<std::size_t>(
                    randomInt(0, static_cast<int>(marks.size()) - 1))];
            }
        }
        std::cout << std::flush;
        waitMs(35);
    }
    std::cout << '\n';
}

void flickerEffect(const std::string& text) {
    // Type the line without advancing, then flicker that same line.
    for (char c : text) {
        std::cout << c << std::flush;
        waitMs(25);
    }

    for (int i = 0; i < 7; ++i) {
        clearLine();
        if (i % 2 == 0) {
            std::cout << text << std::flush;
        } else {
            std::cout << std::flush;
        }
        waitMs(randomInt(70, 150));
    }

    clearLine();
    std::cout << text << '\n';
}

void reverseEffect(const std::string& text) {
    std::string reversed = text;
    std::reverse(reversed.begin(), reversed.end());
    typeNormally(reversed, 35);
}

void waveEffect(const std::string& text) {
    // Draw the sentence across three terminal rows, moving each character
    // between rows to create a simple wave. Designed for ASCII dialogue.
    std::array<std::string, 3> rows;
    for (std::string& row : rows) {
        row.assign(text.size(), ' ');
    }

    // Reserve three rows; each frame rewrites this same area.
    std::cout << "\n\n\n" << std::flush;

    for (int frame = 0; frame < 18; ++frame) {
        for (std::string& row : rows) {
            std::fill(row.begin(), row.end(), ' ');
        }

        for (std::size_t i = 0; i < text.size(); ++i) {
            const double angle = static_cast<double>(i) * 0.65 + frame * 0.38;
            const int row = static_cast<int>((std::sin(angle) + 1.0) * 0.5 * 2.0 + 0.5);
            rows[static_cast<std::size_t>(std::min(2, row))][i] = text[i];
        }

        // Cursor is below the reserved area; move to its first row.
        std::cout << "\033[3A";
        for (const std::string& row : rows) {
            std::cout << "\r\033[2K" << row << '\n';
        }
        std::cout << std::flush;
        waitMs(85);
    }

    // Leave a clean, readable final version below the animation.
    std::cout << text << '\n';
}

void echoEffect(const std::string& text) {
    typeNormally(text, 30);
    waitMs(150);

    std::cout << "\033[90m" << text << "\033[0m\n";
    waitMs(100);
    std::cout << "\033[90m" << text << "\033[0m\n";
}

void vanishEffect(const std::string& text) {
    // Type the line without a newline so it can be erased in place.
    for (char c : text) {
        std::cout << c << std::flush;
        waitMs(30);
    }

    for (std::size_t length = text.size(); length > 0; --length) {
        clearLine();
        std::cout << text.substr(0, length - 1) << std::flush;
        waitMs(45);
    }
    clearLine();
    std::cout << '\n';
}

void rapidEffect(const std::string& text) {
    typeNormally(text, 5);
}

void spacedEffect(const std::string& text) {
    for (char c : text) {
        std::cout << c << std::flush;
        if (c != ' ') {
            std::cout << (randomInt(1, 100) <= 35 ? "   " : " ") << std::flush;
        }
        waitMs(45);
    }
    std::cout << '\n';
}

void randomCaseEffect(const std::string& text) {
    for (unsigned char c : text) {
        if (std::isalpha(c)) {
            const char output = randomInt(0, 1) == 0
                ? static_cast<char>(std::tolower(c))
                : static_cast<char>(std::toupper(c));
            std::cout << output;
        } else {
            std::cout << static_cast<char>(c);
        }
        std::cout << std::flush;
        waitMs(35);
    }
    std::cout << '\n';
}

void rainbowEffect(const std::string& text) {
    static const std::array<const char*, 6> colors = {
        "\033[31m", "\033[33m", "\033[32m",
        "\033[36m", "\033[34m", "\033[35m"
    };

    std::size_t colorIndex = 0;
    for (char c : text) {
        if (c != ' ') {
            std::cout << colors[colorIndex % colors.size()];
            ++colorIndex;
        }
        std::cout << c << "\033[0m" << std::flush;
        waitMs(30);
    }
    std::cout << '\n';
}

} // namespace

void dialogue(const std::string& text, TextEffect effect) {
    switch (effect) {
        case TextEffect::Normal:     normalEffect(text); break;
        case TextEffect::Shaky:      shakyEffect(text); break;
        case TextEffect::Glitch:     glitchEffect(text); break;
        case TextEffect::Stutter:    stutterEffect(text); break;
        case TextEffect::Unstable:   unstableEffect(text); break;
        case TextEffect::Zalgo:      zalgoEffect(text); break;
        case TextEffect::Flicker:    flickerEffect(text); break;
        case TextEffect::Reverse:    reverseEffect(text); break;
        case TextEffect::Wave:       waveEffect(text); break;
        case TextEffect::Echo:       echoEffect(text); break;
        case TextEffect::Vanish:     vanishEffect(text); break;
        case TextEffect::Rapid:      rapidEffect(text); break;
        case TextEffect::Spaced:     spacedEffect(text); break;
        case TextEffect::RandomCase: randomCaseEffect(text); break;
        case TextEffect::Rainbow:    rainbowEffect(text); break;
    }
}

} // namespace aliza_text
