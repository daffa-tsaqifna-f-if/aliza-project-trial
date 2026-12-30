#ifndef COMBAT_RENDERER_H
#define COMBAT_RENDERER_H

#include <string>
#include <vector>

using namespace std;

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
);

#endif