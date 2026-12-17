
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <random>

using namespace std;

// Random number generator
random_device rd;
mt19937 rng(rd());

int randomInt(int min, int max) {
    uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

void wait(int milliseconds) {
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

// 1. Normal typewriter
void normalText(string text, int delay = 40) {
    for (char c : text) {
        cout << c << flush;
        wait(delay);
    }
    cout << endl;
}

// 2. Shaky text: continuously moves the entire sentence
void shakyText(string text, int duration = 3000) {
    auto start = chrono::steady_clock::now();

    while (chrono::duration_cast<chrono::milliseconds>(
        chrono::steady_clock::now() - start).count() < duration) {

        int offset = randomInt(-3, 3);

        // Return cursor to the beginning of the line
        cout << "\r";

        // Move text randomly left or right
        int padding = 5 + offset;
        cout << string(padding, ' ');

        cout << text << "          " << flush;

        wait(60);
    }

    // Clear animated line
    cout << "\r" << string(text.size() + 20, ' ') << "\r";

    // Print final stable text
    cout << text << endl;
}



#include <vector>

// 3. Glitch typing
void glitchText(string text) {

    vector<string> glitches = {
        "☠ ☣ ⚠", "✠ ✟ ✞", "♠ ♣ ♦",
        "☼ ☽ ☾", "⌘ ⌖ ⌬", "◈ ◉ ◎",
        "※ ⁂ ⁑", "✧ ✦ ✴", "⚙ ⚒ ⚡",
        "♜ ♞ ♟", "⊗ ⊕ ⊘", "⛧ ⛥ ⛤"
    };

    for (char c : text) {

        if (randomInt(1, 100) <= 20) {

            int index = randomInt(0, glitches.size() - 1);

            string glitch = glitches[index];

            cout << glitch << flush;
            wait(randomInt(50, 180));

            // Erase the glitch symbols
            cout << "\r" << string(text.size() + 30, ' ') << "\r";

            // Reprint the text already typed
            static string displayed = "";
            displayed += c;
            cout << displayed << flush;

        } else {
            cout << c << flush;

            // Keep track of displayed characters
            static string displayed = "";
            displayed += c;
        }

        wait(randomInt(25, 90));
    }

    cout << endl;
}


// 4. Stuttering: occasional character repetition
void stutterText(string text) {
    for (char c : text) {
        cout << c << flush;

        if (c != ' ' && randomInt(1, 100) <= 15) {
            wait(100);
            cout << c << flush;
        }

        wait(randomInt(30, 100));
    }

    cout << endl;
}

// 5. Unstable dialogue: combines multiple effects
void unstableText(string text) {
    for (char c : text) {
        cout << c << flush;

        // Random typing speed
        wait(randomInt(15, 160));

        // Occasional stutter
        if (c != ' ' && randomInt(1, 100) <= 10) {
            cout << c << flush;
            wait(120);
        }

        // Occasional long pause
        if (randomInt(1, 100) <= 8) {
            wait(randomInt(300, 900));
        }
    }

    cout << endl;
}

int main() {
    cout << "====================================\n";
    cout << "         ALIZA TEXT EFFECTS\n";
    cout << "====================================\n\n";

    cout << "[1] Normal Typewriter:\n";
    normalText("I think I remember this place.");

    wait(500);

    cout << "\n[2] Shaky Text:\n";
    shakyText("Something doesn't feel right...", 3000);

    wait(500);

    cout << "\n[3] Glitch Typing:\n";
    glitchText("this is a test of glitching and glitchiness of the text.");

    wait(500);

    cout << "\n[4] Stuttering:\n";
    stutterText("I... I don't know.");

    wait(500);

    cout << "\n[5] Unstable Dialogue:\n";
    unstableText("PLEASE. JUST STOP LOOKING AT ME.");

    cout << "\n====================================\n";
    cout << "             TEST END\n";
    cout << "====================================\n";

    return 0;
}
