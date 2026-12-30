#ifndef DIALOGUE_LOG_H
#define DIALOGUE_LOG_H

#include <string>

using namespace std;

void addDialogueLog(
    const string& speaker,
    const string& text
);

void showDialogueLog();

#endif