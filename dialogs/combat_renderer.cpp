#include "combat_renderer.h"

#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std;

namespace {

const int BOX_WIDTH = 50;
const char BORDER_CHARACTER = '-';

string border() {
    return string(BOX_WIDTH, BORDER_CHARACTER);
}

string centerText(const string& text) {
    if (text.length() >= BOX_WIDTH)
        return text.substr(0, BOX_WIDTH);

    int padding = (BOX_WIDTH - text.length()) / 2;

    return string(padding, ' ') + text;
}

vector<string> wrapText(const string& text) {
    vector<string> lines;
    istringstream input(text);

    string word;
    string line;

    const int MAX_WIDTH = BOX_WIDTH - 4;

    while (input >> word) {
        if (!line.empty() &&
            line.length() + word.length() + 1 > MAX_WIDTH) {

            lines.push_back(line);
            line.clear();
        }

        if (!line.empty())
            line += " ";

        line += word;
    }

    if (!line.empty())
        lines.push_back(line);

    if (lines.empty())
        lines.push_back("");

    return lines;
}

}

void drawCombatFrame(
    const string& playerName,
    int playerHP,
    int playerMaxHP,
    const string& enemyName,
    int enemyHP,
    int enemyMaxHP,
    const string& text,
    const vector<string>& options,
    int selected,
    bool showOptions
) {
    system("cls");

    cout << string(BOX_WIDTH, '=') << "\n";
    cout << centerText("[ COMBAT ]") << "\n";
    cout << string(BOX_WIDTH, '=') << "\n\n";

    // Character status
    cout << playerName << "\n";
    cout << "HP: " << playerHP << " / " << playerMaxHP << "\n";
    cout << border() << "\n";

    cout << enemyName << "\n";
    cout << "HP: " << enemyHP << " / " << enemyMaxHP << "\n";
    cout << border() << "\n\n";

    // Combat dialogue
    for (const string& line : wrapText(text)) {
        cout << "  " << line << "\n";
    }

    cout << "\n";
    cout << border() << "\n";

    // Action menu
    if (showOptions) {

        for (size_t i = 0; i < options.size(); i++) {
            cout << (static_cast<int>(i) == selected ? "  > " : "    ");
            cout << options[i] << "\n";
        }

        cout << border() << "\n";
        cout << " [UP/DOWN] Select              [ENTER] Confirm\n";
    }
    else {
        cout << " [ENTER/SPACE] Continue          [TAB] View Log\n";
    }

    cout << "\n";
    cout << string(BOX_WIDTH, '=') << "\n";

    cout.flush();
}