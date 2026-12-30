#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <iostream>
#include <string>
#include <vector>

#include "text_effects.h"

using namespace std;

struct Speaker {
    string name;
};

enum class TypingMode {
    Default,       // Use the global typing mode
    Character,     // Reveal one character at a time
    Word           // Reveal one word at a time
};

struct DialogueOptions {
    aliza_text::TextEffect effect = aliza_text::TextEffect::Normal;
    TypingMode typingMode = TypingMode::Default;
};

// Global settings
void setScene(const string& sceneName,aliza_text::TextEffect effect = aliza_text::TextEffect::Normal);
void setTextSpeed(int delayMs);
void setTypingMode(TypingMode mode);

// Dialogue commands
void say(const Speaker& speaker, const string& text, aliza_text::TextEffect effect = aliza_text::TextEffect::Normal);

void say(const Speaker& speaker, const string& text, const DialogueOptions& options);

void narrate(const string& text, aliza_text::TextEffect effect = aliza_text::TextEffect::Normal);

void narrate(const string& text, const DialogueOptions& options);

// Choices
int choice(const vector<string>& options);

#endif