#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Speaker {
    string name;
};

void setScene(const string& sceneName);
void setTextSpeed(int delay);

void say(const Speaker& speaker, const string& text);
void narrate(const string& text);

int choice(const vector<string>& options);

#endif