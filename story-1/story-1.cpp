#include "story1.h"
#include "../dialogs/dialogue.h"
#include "../dialogs/text_effects.h"

namespace {
    const Speaker BINAR = {"BINAR"};
    const Speaker ELIZA = {"ELIZA"};
}

void story_1() {

    setScene("CLASSROOM - AFTERNOON");

    say(BINAR, "Hey, Eliza. You're spacing out again.");

    say(ELIZA, "...Was I?");

    narrate("The sunlight slowly disappears.");

    say(BINAR, "You've been staring at that window.");

    say(ELIZA, "I remember everything.",
        aliza_text::TextEffect::Glitch);

    say(ELIZA, "PLEASE HELP ME.",
        aliza_text::TextEffect::Shaky);

    narrate("Something is watching.",
        aliza_text::TextEffect::Zalgo);
}