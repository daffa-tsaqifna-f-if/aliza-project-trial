#include "story1.h"
#include "../dialogs/dialogue.h"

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

    choice({
        "Sometimes.",
        "What are you talking about?",
        "Never mind."
    });
}