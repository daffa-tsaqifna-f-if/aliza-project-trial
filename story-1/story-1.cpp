#include "story1.h"
#include "../dialogs/sfx.h"
#include "../dialogs/dialogue.h"

namespace {
    const Speaker BINAR = {"BINAR"};
    const Speaker ELIZA = {"ELIZA"};
}

void story_1() {
    setScene("CLASSROOM - AFTERNOON");
    setTextSpeed(120);
    setTypingSfx(true);

    narrate("The room becomes completely silent.",aliza_text::TextEffect::ContinuousGlitch);
    narrate("IT SCREAM FOR BLOOD",aliza_text::TextEffect::ContinuousGlitch);
    // Disable typing sounds for this section

    setTextSpeed(85);
    say(BINAR,"yea this is a run");
    setTypingSfx(false);
    system("cls");
}