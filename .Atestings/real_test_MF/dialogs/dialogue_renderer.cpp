#include "dialogue_renderer.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

namespace {

// ========================================
// ENABLE ANSI
// ========================================

void enableANSI() {
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (GetConsoleMode(output, &mode)) {
        SetConsoleMode(
            output,
            mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
    }
}


// ========================================
// BOX CONFIGURATION
// CHANGE THESE TO CUSTOMIZE THE TEXT BOX
// ========================================

const int BOX_WIDTH = 50;
const char BORDER_CHARACTER = '-';
const string GAME_TITLE = "ALIZA";
bool dialoguePanelEnabled = false;
int dialoguePanelTopRow = 0;
int dialoguePanelHeight = 0;

void clearDialoguePanel() {
    for (int row = 0; row < dialoguePanelHeight; row++) {
        cout << "\033[" << dialoguePanelTopRow + row + 1 << ";1H";
        cout << "\033[2K";
    }
}

// ========================================
// CENTER TEXT
// ========================================

string centerText(const string& text) {
    if (static_cast<int>(text.length()) >= BOX_WIDTH) {
        return text.substr(0, BOX_WIDTH);
    }

    int padding = (BOX_WIDTH - text.length()) / 2;

    return string(padding, ' ') + text;
}

// ========================================
// WRAP TEXT
// ========================================

vector<string> wrapText(const string& text) {
    vector<string> lines;

    istringstream input(text);
    string word;
    string currentLine;

    const int MAX_TEXT_WIDTH = BOX_WIDTH - 4;

    while (input >> word) {

        if (static_cast<int>(word.length()) > MAX_TEXT_WIDTH) {

            if (!currentLine.empty()) {
                lines.push_back(currentLine);
                currentLine.clear();
            }

            while (static_cast<int>(word.length()) > MAX_TEXT_WIDTH) {
                lines.push_back(word.substr(0, MAX_TEXT_WIDTH));
                word.erase(0, MAX_TEXT_WIDTH);
            }
        }

        if (currentLine.empty()) {
            currentLine = word;
        }
        else if (
            static_cast<int>(
                currentLine.length() + word.length() + 1
            ) <= MAX_TEXT_WIDTH
        ) {
            currentLine += " " + word;
        }
        else {
            lines.push_back(currentLine);
            currentLine = word;
        }
    }

    if (!currentLine.empty()) {
        lines.push_back(currentLine);
    }

    if (lines.empty()) {
        lines.push_back("");
    }

    return lines;
}

}

// ========================================
// CLEAR SCREEN
// ========================================

void setDialoguePanel(int topRow, int height) {
    dialoguePanelTopRow = max(0, topRow);
    dialoguePanelHeight = max(1, height);
    dialoguePanelEnabled = true;
}

bool isDialoguePanelMode() {
    return dialoguePanelEnabled;
}

void clearDialogueScreen() {
    enableANSI();

    if (dialoguePanelEnabled) {
        clearDialoguePanel();
        cout.flush();
        return;
    }

    system("cls");
}

// ========================================
// DRAW HEADER
// ========================================

void drawDialogueFrame(
    const string& scene,
    aliza_text::TextEffect sceneEffect,
    const string& speaker,
    const string& text,
    aliza_text::TextEffect effect,
    int frame,
    bool finished
) {
    string border(BOX_WIDTH, BORDER_CHARACTER);

    // Position dialogue at the panel, or at the top of the screen.
    if (dialoguePanelEnabled) {
        clearDialoguePanel();
        cout << "\033[" << dialoguePanelTopRow + 1 << ";1H";
    }
    else {
        cout << "\033[H";
    }

    // Header
    cout << string(BOX_WIDTH, '=') << "\n";
    cout << centerText(GAME_TITLE) << "\n";
    cout << string(BOX_WIDTH, '=') << "\n\n";

    if (!scene.empty()) {

    string sceneText = centerText("[ " + scene + " ]");

    if (aliza_text::shouldShowEffect(sceneEffect, frame)) {

        int offset = aliza_text::getEffectOffset(
            sceneEffect,
            frame
        );

        if (offset > 0) {
            cout << string(offset, ' ');
        }

        cout << aliza_text::applyEffect(
            sceneText,
            sceneEffect,
            frame
        );
    }

    cout << "\n\n";
}

    // Speaker layout
    if (!speaker.empty()) {
        cout << border << "\n";
        cout << centerText(speaker) << "\n";
        cout << border << "\n\n";
    }
    else {
        // Narrator uses one upper border.
        cout << border << "\n\n";
    }

    // Text
    vector<string> lines = wrapText(text);

    for (const string& line : lines) {

        cout << "  ";

        if (aliza_text::shouldShowEffect(effect, frame)) {

            int offset = aliza_text::getEffectOffset(
                effect,
                frame
            );

            if (offset > 0) {
                cout << string(offset, ' ');
            }

            cout << aliza_text::applyEffect(
                line,
                effect,
                frame
            );
        }

        cout << "\n";
    }

    cout << "\n";
    cout << border << "\n";

    // Controls
    if (dialoguePanelEnabled) {
        if (finished) {
            cout << " [ENTER/SPACE] Continue\n";
        }
        else {
            cout << " [ENTER] Finish Typing\n";
        }
    }
    else {
        if (finished) {
            cout << " [ENTER/SPACE] Continue          [TAB] View Log\n";
        }
        else {
            cout << " [ENTER] Finish Typing           [TAB] View Log\n";
        }
    }

    cout << string(BOX_WIDTH, '=') << "\n";

    cout.flush();
}