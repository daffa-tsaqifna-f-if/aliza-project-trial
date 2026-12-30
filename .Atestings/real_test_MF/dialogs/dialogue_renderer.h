#ifndef DIALOGUE_RENDERER_H
#define DIALOGUE_RENDERER_H

#include <string>

#include "text_effects.h"

using namespace std;

void clearDialogueScreen();
void setDialoguePanel(int topRow, int height);
bool isDialoguePanelMode();


void drawDialogueFrame(
    const string& scene,
    aliza_text::TextEffect sceneEffect,
    const string& speaker,
    const string& text,
    aliza_text::TextEffect effect,
    int frame,
    bool finished
);

#endif