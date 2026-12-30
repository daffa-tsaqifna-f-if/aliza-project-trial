#include "menu/start.h"
#include "func.h"
#include "combat.h"
using namespace std;
int main() {
    system("chcp 65001 > nul");

    drawCombatFrame(
        "PLAYER", 85, 100,
        "ENEMY", 60, 80,
        "The enemy approaches cautiously. What will you do?",
        {"ATTACK", "ABILITY", "ITEM", "DEFEND", "FLEE"},
        0,
        true
    );

    system("pause");
    return 0;
}