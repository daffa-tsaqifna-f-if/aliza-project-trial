#include "story1.h"
#include "sfx.h"
#include "../dialogs/dialogue.h"
#include "../dialogs/text_effects.h"

namespace {
    const Speaker BINAR = {"BINAR"};
    const Speaker ELIZA = {"ELIZA"};
}

void story_1() {

    setScene("CLASSROOM - AFTERNOON");

    setTextSpeed(35);
    setTypingSfx(true);

    say(BINAR, "Hey, Eliza. You're spacing out again.");

    say(ELIZA, "...Was I?");

    // Disable typing sounds for this section
    setTypingSfx(false);

    narrate("The room becomes completely silent.");

    // Enable them again
    setTypingSfx(true);

    say(BINAR, "Are you listening?");
}