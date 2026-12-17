#ifndef DIALOGUE_H
#define DIALOGUE_H
#include "text_effects.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Speaker {
    string name;
};

void setScene(const string& sceneName);
void setTextSpeed(int delay);

void say(
    const Speaker& speaker,
    const string& text,
    aliza_text::TextEffect effect = aliza_text::TextEffect::Normal
);

void narrate(
    const string& text,
    aliza_text::TextEffect effect = aliza_text::TextEffect::Normal
);

int choice(const vector<string>& options);

#endif