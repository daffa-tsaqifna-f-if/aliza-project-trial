#include "dialogue_log.h"

#include <algorithm>
#include <conio.h>
#include <iostream>
#include <vector>

using namespace std;

namespace {

struct LogEntry {
    string speaker;
    string text;
};

vector<LogEntry> conversationLog;

const int PAGE_SIZE = 8;

const int KEY_UP = 1072;
const int KEY_DOWN = 1080;

int readLogKey() {
    int key = _getch();

    if (key == 0 || key == 224) {
        return 1000 + _getch();
    }

    return key;
}

}

// ========================================
// ADD ENTRY
// ========================================

void addDialogueLog(
    const string& speaker,
    const string& text
) {
    conversationLog.push_back({speaker, text});
}

// ========================================
// DISPLAY LOG
// ========================================

void showDialogueLog() {
    size_t maxStart = 0;

    if (conversationLog.size() > PAGE_SIZE) {
        maxStart = conversationLog.size() - PAGE_SIZE;
    }

    size_t start = maxStart;

    while (true) {

        system("cls");

        cout << "==================================================\n";
        cout << "                CONVERSATION LOG\n";
        cout << "==================================================\n\n";

        size_t end = min(
            start + PAGE_SIZE,
            conversationLog.size()
        );

        for (size_t i = start; i < end; i++) {

            if (conversationLog[i].speaker.empty()) {
                cout << "[Narration]\n";
            }
            else {
                cout << conversationLog[i].speaker << ":\n";
            }

            cout << "  " << conversationLog[i].text << "\n\n";
        }

        cout << "--------------------------------------------------\n";
        cout << " [UP/DOWN] Scroll       [TAB/ESC] Return\n";
        cout << "==================================================\n";

        int key = readLogKey();

        if (key == 9 || key == 27) {
            system("cls");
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