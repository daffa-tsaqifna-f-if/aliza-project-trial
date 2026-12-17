#include "text_effects.h"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

using aliza_text::TextEffect;
using aliza_text::dialogue;

int main() {
#ifdef _WIN32
    // Enable UTF-8 output and ANSI cursor/color effects in Windows Terminal
    // and the VS Code integrated terminal.
    SetConsoleOutputCP(CP_UTF8);
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(output, &mode)) {
        SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif

    std::cout << "========================================\n";
    std::cout << "       ALIZA - TEXT EFFECT PLAYGROUND\n";
    std::cout << "========================================\n\n";

    std::cout << "[1] Normal\n";
    dialogue("I think I remember this place.", TextEffect::Normal);

    std::cout << "\n[2] Shaky\n";
    dialogue("Something doesn't feel right...", TextEffect::Shaky);

    std::cout << "\n[3] Glitch\n";
    dialogue("THIS IS NOT WHAT I REMEMBER.", TextEffect::Glitch);

    std::cout << "\n[4] Stutter\n";
    dialogue("I... I don't know.", TextEffect::Stutter);

    std::cout << "\n[5] Unstable\n";
    dialogue("PLEASE. JUST STOP LOOKING AT ME.", TextEffect::Unstable);

    std::cout << "\n[6] Zalgo\n";
    dialogue("Something is watching.", TextEffect::Zalgo);

    std::cout << "\n[7] Flicker\n";
    dialogue("Did you see that?", TextEffect::Flicker);

    std::cout << "\n[8] Reverse\n";
    dialogue("Do not trust the reflection.", TextEffect::Reverse);

    std::cout << "\n[9] Wave\n";
    dialogue("The room is moving around me.", TextEffect::Wave);

    std::cout << "\n[10] Echo\n";
    dialogue("Are you still there?", TextEffect::Echo);

    std::cout << "\n[11] Vanish\n";
    dialogue("This message will disappear.", TextEffect::Vanish);

    std::cout << "\n[12] Rapid\n";
    dialogue("GET OUT GET OUT GET OUT!", TextEffect::Rapid);

    std::cout << "\n[13] Spaced\n";
    dialogue("Why is everything so far away?", TextEffect::Spaced);

    std::cout << "\n[14] Random case\n";
    dialogue("I REALLY DON'T KNOW WHAT TO SAY.", TextEffect::RandomCase);

    std::cout << "\n[15] Rainbow\n";
    dialogue("This is probably not a good sign.", TextEffect::Rainbow);

    std::cout << "\n========================================\n";
    std::cout << "              TEST COMPLETE\n";
    std::cout << "========================================\n";

    return 0;
}
