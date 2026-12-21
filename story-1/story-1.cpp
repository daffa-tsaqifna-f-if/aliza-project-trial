#include "story1.h"
#include "../dialogs/sfx.h"
#include "../dialogs/dialogue.h"

namespace {
    const Speaker BINAR = {"BINAR"};
    const Speaker ELIZA = {"ELIZA"};
}

void story_1() {

    setScene("CLASSROOM - AFTERNOON");

    setTextSpeed(100);
    setTypingSfx(true);

    say(BINAR, "Hey, Eliza. You're spacing out again.");

    say(ELIZA, "...Was I?");



    narrate("The room becomes completely silent.");


    say(BINAR, "Are you listening?");

    say(ELIZA, "WHAT THE FUCK IS HAPPENING",aliza_text::TextEffect::Glitch);

    // Disable typing sounds for this section
    setTypingSfx(false);
    system("cls");
}