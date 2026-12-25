#include "story1.h"
#include "../dialogs/sfx.h"
#include "../dialogs/dialogue.h"

namespace {
    const Speaker BINAR = {"BINAR"};
    const Speaker ELIZA = {"ELIZA"};
}

void story_1() {

    setTextSpeed(120);
    setTypingSfx(true);
    //intro
    narrate("...",aliza_text::TextEffect::ContinuousGlitch);
    narrate("Outsider",aliza_text::TextEffect::ContinuousGlitch);
    narrate("I have always been",aliza_text::TextEffect::ContinuousGlitch);
    narrate("an outsider",aliza_text::TextEffect::ContinuousGlitch);
    narrate("which world do I really belong to?",aliza_text::TextEffect::ContinuousGlitch);
    narrate("...",aliza_text::TextEffect::ContinuousGlitch);
    


    setTextSpeed(85);
    say(BINAR,"yea this is a run");
    setTypingSfx(false);
    system("cls");
}