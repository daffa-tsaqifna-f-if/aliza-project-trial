#include "dialogue.h"

#include "dialogue_renderer.h"
#include "dialogue_log.h"
#include "sfx.h"

#include <algorithm>
#include <chrono>
#include <conio.h>
#include <cctype>
#include <iostream>
#include <thread>
#include <vector>

using namespace std;

namespace {

// ========================================
// GLOBAL DIALOGUE SETTINGS
// ========================================

string currentScene = "";
aliza_text::TextEffect currentSceneEffect = aliza_text::TextEffect::Normal;

int typingSpeed = 45;

TypingMode defaultTypingMode = TypingMode::Character;

// ========================================
// KEYBOARD
// ========================================

int readKey() {
    int key = _getch();

    if (key == 0 || key == 224) {
        return 1000 + _getch();
    }

    return key;
}

int readKeyIfPressed() {
    if (!_kbhit()) {
        return -1;
    }

    return readKey();
}

// ========================================
// CHARACTER CHECK
// ========================================

bool isWhitespace(char c) {
    return isspace(
        static_cast<unsigned char>(c)
    );
}

// ========================================
// REVEAL NEXT CHARACTER
// ========================================

bool revealCharacter(
    const string& text,
    size_t& visible
) {
    if (visible >= text.size()) {
        return false;
    }

    char c = text[visible];

    visible++;

    return !isWhitespace(c);
}

// ========================================
// REVEAL NEXT WORD
// ========================================

bool revealWord(
    const string& text,
    size_t& visible
) {
    if (visible >= text.size()) {
        return false;
    }

    // Skip the spaces before the next word.
    while (
        visible < text.size() &&
        isWhitespace(text[visible])
    ) {
        visible++;
    }

    if (visible >= text.size()) {
        return false;
    }

    // Reveal the complete word.
    size_t wordStart = visible;

    while (
        visible < text.size() &&
        !isWhitespace(text[visible])
    ) {
        visible++;
    }

    // Reveal the spaces after the word too.
    while (
        visible < text.size() &&
        isWhitespace(text[visible])
    ) {
        visible++;
    }

    return visible > wordStart;
}

// ========================================
// DIALOGUE DISPLAY
// ========================================

void displayDialogue(
    const string& speaker,
    const string& text,
    const DialogueOptions& options
) {
    addDialogueLog(speaker, text);

    clearDialogueScreen();

    TypingMode selectedMode = options.typingMode;

    if (selectedMode == TypingMode::Default) {
        selectedMode = defaultTypingMode;
    }

    size_t visible = 0;

    bool finished = text.empty();

    int frame = 0;

    auto now = chrono::steady_clock::now();

    auto nextReveal = now + chrono::milliseconds(
        typingSpeed
    );

    auto lastFrame = now;

    const int FRAME_INTERVAL = 80;

    // ========================================
    // MAIN UPDATE LOOP
    // ========================================

    while (true) {

        now = chrono::steady_clock::now();

        bool redraw = false;

        // ====================================
        // KEYBOARD INPUT
        // ====================================

        int key = readKeyIfPressed();

        if (key != -1) {

            // TAB opens the conversation log.
            if (key == 9 && !isDialoguePanelMode()) {

                showDialogueLog();

                clearDialogueScreen();

                redraw = true;
                lastFrame = chrono::steady_clock::now();
            }

            // ENTER finishes the current text.
            else if (!finished && key == 13) {

                visible = text.size();
                finished = true;

                redraw = true;
            }

            // ENTER or SPACE advances after typing.
            else if (
                finished &&
                (key == 13 || key == 32)
            ) {
                break;
            }
        }

        // ====================================
        // TEXT REVEAL
        // ====================================

        if (
            !finished &&
            now >= nextReveal
        ) {

            size_t previousVisible = visible;

            bool playSound = false;

            if (selectedMode == TypingMode::Word) {

                playSound = revealWord(text, visible);
            }
            else {

                playSound = revealCharacter(text, visible);
            }

            if (playSound) {
                playTypingSfx();
            }

            redraw = true;

            if (visible >= text.size()) {
                finished = true;
            }
            else {

                int delay = typingSpeed;

                if (selectedMode == TypingMode::Word) {

                    // Word mode keeps approximately the same
                    // reading duration as character mode.
                    int revealedCount = static_cast<int>(
                        visible - previousVisible
                    );

                    delay *= max(1, revealedCount);
                }

                delay = aliza_text::getEffectDelay(
                    options.effect,
                    delay
                );

                nextReveal = now + chrono::milliseconds(
                    max(0, delay)
                );
            }
        }

        // ====================================
        // ANIMATION UPDATE
        // ====================================

        bool continuousAnimation =
        options.effect == aliza_text::TextEffect::ContinuousGlitch ||
        currentSceneEffect == aliza_text::TextEffect::ContinuousGlitch;

        bool shouldAnimate =
            !finished || continuousAnimation;

        if (
            shouldAnimate &&
            now - lastFrame >= chrono::milliseconds(
                FRAME_INTERVAL
            )
        ) {
            redraw = true;
        }

        // ====================================
        // DRAW SCREEN
        // ====================================

        if (redraw) {

            int frameToDraw = frame;

            // Always show the completed text after typing.
            if (
                finished &&
                (
                    options.effect == aliza_text::TextEffect::Flicker ||
                    currentSceneEffect == aliza_text::TextEffect::Flicker
                )
            )
            {
                frameToDraw = 1;
            }

            drawDialogueFrame(
            currentScene,
            currentSceneEffect,
            speaker,
            text.substr(0, visible),
            options.effect,
            frameToDraw,
            finished
        );

            frame++;

            lastFrame = chrono::steady_clock::now();
        }

        // Small sleep prevents the loop from constantly
        // consuming CPU while waiting for the next event.
        this_thread::sleep_for(
            chrono::milliseconds(5)
        );
    }
}

}

// ========================================
// GLOBAL SETTINGS
// ========================================

void setScene(const string& sceneName,aliza_text::TextEffect effect) {
    currentScene = sceneName;
    currentSceneEffect = effect;
}

void setTextSpeed(int delayMs) {
    typingSpeed = max(0, delayMs);
}

void setTypingMode(TypingMode mode) {

    if (mode == TypingMode::Default) {
        return;
    }

    defaultTypingMode = mode;
}

// ========================================
// SAY
// ========================================

void say(
    const Speaker& speaker,
    const string& text,
    aliza_text::TextEffect effect
) {
    DialogueOptions options;

    options.effect = effect;
    options.typingMode = TypingMode::Default;

    displayDialogue(
        speaker.name,
        text,
        options
    );
}

void say(
    const Speaker& speaker,
    const string& text,
    const DialogueOptions& options
) {
    displayDialogue(
        speaker.name,
        text,
        options
    );
}

// ========================================
// NARRATE
// ========================================

void narrate(
    const string& text,
    aliza_text::TextEffect effect
) {
    DialogueOptions options;

    options.effect = effect;
    options.typingMode = TypingMode::Default;

    displayDialogue(
        "",
        text,
        options
    );
}

void narrate(
    const string& text,
    const DialogueOptions& options
) {
    displayDialogue(
        "",
        text,
        options
    );
}

// ========================================
// CHOICE
// ========================================

int choice(const vector<string>& options) {

    if (options.empty()) {
        return -1;
    }

    size_t selected = 0;

    const int KEY_UP = 1072;
    const int KEY_DOWN = 1080;

    while (true) {

        clearDialogueScreen();

        cout << "==================================================\n";
        cout << "                      ALIZA\n";
        cout << "==================================================\n\n";

        cout << "--------------------------------------------------\n";
        cout << "                       CHOICE\n";
        cout << "--------------------------------------------------\n\n";

        for (size_t i = 0; i < options.size(); i++) {

            cout << (i == selected ? "  > " : "    ");
            cout << options[i] << "\n";
        }

        cout << "\n--------------------------------------------------\n";
        cout << " [UP/DOWN] Select   [ENTER] Confirm   [TAB] Log\n";
        cout << " [ESC] Cancel\n";

        int key = readKey();

        if (key == KEY_UP && selected > 0) {
            selected--;
        }
        else if (
            key == KEY_DOWN &&
            selected + 1 < options.size()
        ) {
            selected++;
        }
        else if (key == 9) {

            showDialogueLog();

        }
        else if (key == 13) {

            addDialogueLog("YOU", options[selected]);

            return static_cast<int>(selected);
        }
        else if (key == 27) {

            return -1;
        }
    }
}