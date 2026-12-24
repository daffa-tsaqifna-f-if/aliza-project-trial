#include "dialogue.h"
#include "sfx.h"
#include <vector>
#include <conio.h>
#include <thread>
#include <chrono>
#include <algorithm>
#include <atomic>

using namespace std;

// ========================================
// INTERNAL DATA
// ========================================

struct LogEntry {
    string speaker;
    string text;
    aliza_text::TextEffect effect = aliza_text::TextEffect::Normal;
};

namespace {
    vector<LogEntry> conversationLog;

    string currentScene = "";
    int typingDelay = 45;

    const int PAGE_SIZE = 8;

    const int KEY_UP = 1072;
    const int KEY_DOWN = 1080;

    // ========================================
    // SCREEN
    // ========================================

    void clearScreen() {
        system("cls");
    }

    void drawHeader() {
        cout << "==================================================\n";
        cout << "                      ALIZA\n";
        cout << "==================================================\n\n";

        string sceneText = "[ " + currentScene + " ]";
        int padding = max(0, (50 - static_cast<int>(sceneText.length())) / 2);

        cout << string(padding, ' ') << sceneText << "\n\n";
    }

    // ========================================
    // TYPEWRITER
    // ========================================

   void typeText(const string& text) {
    for (char c : text) {

        // Play a blip for every non-space character.
            if (c != ' ' && c != '\t') {
                playTypingSfx();
            }

        cout << c << flush;

            

            if (typingDelay > 0) {
                this_thread::sleep_for(
                    chrono::milliseconds(typingDelay)
                );
            }
        }

        cout << "\n";
    }

    // ========================================
    // KEYBOARD
    // ========================================

    int readKey() {
        int key = _getch();

        // Arrow keys return an extended key code.
        if (key == 0 || key == 224) {
            return 1000 + _getch();
        }

        return key;
    }

    // ========================================
    // DIALOGUE DISPLAY
    // ========================================

    void drawDialogue(const LogEntry& entry, bool animate) {
        cout << "\033[H";
        drawHeader();

        cout << "--------------------------------------------------\n";
        cout << "                      " << entry.speaker << "\n";
        cout << "--------------------------------------------------\n\n";

        cout << "  ";

        if (animate) {

        if (entry.effect == aliza_text::TextEffect::Normal) {
            typeText(entry.text);
            }
            else {
             aliza_text::dialogue(entry.text, entry.effect);
                }
            }
            else {
                cout << entry.text << "\n";
                }

        cout << "\n\n";
        cout << "--------------------------------------------------\n";
        cout << " [ENTER] Continue                 [TAB] View Log\n";
        cout << "==================================================\n";
    }

    void drawGlitchDialogue(const LogEntry& entry,size_t visibleCharacters,int frame) {
    cout << "\033[H";
    drawHeader();

    string border(50, '-');
    string speaker = entry.speaker;
    string displayedText = entry.text.substr(0, visibleCharacters);

    // Vary the corruption intensity slightly.
    int textChance = 8 + (frame % 3) * 3;

    // Glitch the box.
    border = aliza_text::corruptText(border, 30);

    // Glitch the speaker name.
    if (!speaker.empty()) {
        speaker = aliza_text::corruptText(speaker, 30);
    }

    // Glitch the text currently being typed.
    if (!displayedText.empty()) {
        displayedText = aliza_text::corruptText(
            displayedText,
            textChance
        );
    }

    if (speaker.empty()) {
        // Narrator: only one line above the text.
        cout << border << "\n\n";
        }
        else {
            // Character: keep the speaker box.
            cout << border << "\n";
            cout << "                      " << speaker << "\n";
            cout << border << "\n\n";
    }

    cout << "  " << displayedText << "\n\n";

    cout << border << "\n";
    cout << " [ENTER] Continue                 [TAB] View Log\n";
    cout << "==================================================\n";
}

    // ========================================
    // CONVERSATION LOG
    // ========================================

    void showLog() {
        size_t maxStart = 0;

        if (conversationLog.size() > PAGE_SIZE) {
            maxStart = conversationLog.size() - PAGE_SIZE;
        }

        size_t start = maxStart;

        while (true) {
            clearScreen();

            cout << "==================================================\n";
            cout << "                CONVERSATION LOG\n";
            cout << "==================================================\n\n";

            size_t end = min(start + PAGE_SIZE,
                             conversationLog.size());

            for (size_t i = start; i < end; i++) {
                cout << conversationLog[i].speaker << ":\n";
                cout << "  " << conversationLog[i].text << "\n\n";
            }

            cout << "--------------------------------------------------\n";
            cout << " [UP/DOWN] Scroll          [TAB/ESC] Return\n";
            cout << "==================================================\n";

            int key = readKey();

            if (key == 9 || key == 27) {
                return;
            }

            if (key == KEY_UP && start > 0) {
                start--;
            }

            if (key == KEY_DOWN && start < maxStart) {
                start++;
            }
        }
    }

    // ========================================
    // MAIN DIALOGUE FUNCTION
    // ========================================

    void displayDialogue(const LogEntry& entry) {
        conversationLog.push_back(entry);
        clearScreen();
        if (entry.effect == aliza_text::TextEffect::ContinuousGlitch) {

            atomic<size_t> visibleCharacters(0);

            int frame = 0;

            // Typing runs independently from the glitch animation.
            thread typingThread([&]() {

                for (size_t i = 0; i < entry.text.size(); i++) {

                    char c = entry.text[i];

                    if (c != ' ' && c != '\t') {
                        playTypingSfx();
                    }

                    visibleCharacters.store(i + 1);

                    if (typingDelay > 0) {
                        this_thread::sleep_for(
                            chrono::milliseconds(typingDelay)
                        );
                    }
                }
            });

            // Glitch animation runs at its own interval.
            while (true) {

                size_t currentCharacters = visibleCharacters.load();

                drawGlitchDialogue(
                    entry,
                    currentCharacters,
                    frame++
                );

                // Only allow continuing after typing finishes.
                if (currentCharacters >= entry.text.size() && _kbhit()) {

                    int key = readKey();

                    if (key == 13) {
                        break;
                    }

                    if (key == 9) {
                        showLog();
                        clearScreen();
                    }
                }

                this_thread::sleep_for(
                    chrono::milliseconds(120)
                );
            }

            typingThread.join();

            return;
        }

        // Normal dialogue mode remains unchanged.
        drawDialogue(entry, true);

        while (true) {
            int key = readKey();

            if (key == 9) {
                showLog();
                drawDialogue(entry, false);
            }
            else if (key == 13) {
                break;
            }
        }
    }
}

// ========================================
// PUBLIC FUNCTIONS
// ========================================

void setScene(const string& sceneName) {
    currentScene = sceneName;
}

void setTextSpeed(int delay) {
    typingDelay = max(0, delay);
}

void say(
    const Speaker& speaker,
    const string& text,
    aliza_text::TextEffect effect
) {
    LogEntry entry;

    entry.speaker = speaker.name;
    entry.text = text;
    entry.effect = effect;

    displayDialogue(entry);
}

void narrate(
    const string& text,
    aliza_text::TextEffect effect
) {
    LogEntry entry;

    entry.speaker = "";
    entry.text = text;
    entry.effect = effect;

    displayDialogue(entry);
}

int choice(const vector<string>& options) {
    if (options.empty()) {
        return -1;
    }

    size_t selected = 0;

    while (true) {
        clearScreen();
        drawHeader();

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
        else if (key == KEY_DOWN && selected + 1 < options.size()) {
            selected++;
        }
        else if (key == 9) {
            showLog();
        }
        else if (key == 13) {
            conversationLog.push_back({"YOU", options[selected]});
            return static_cast<int>(selected);
        }
        else if (key == 27) {
            return -1;
        }
    }
}