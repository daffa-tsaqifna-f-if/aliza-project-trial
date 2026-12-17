#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <conio.h>
#include <windows.h>
#include <iomanip>
#include <sstream>

using namespace std;

struct Pixel {
    int r, g, b;
};

const int PLAYER_WIDTH = 5;
const int PLAYER_HEIGHT = 10;

int playerX = 39;
int playerY = 27;

vector<vector<Pixel>> roomMap;
int mapWidth = 0;
int mapHeight = 0;

bool loadMap(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Could not open " << filename << "\n";
        return false;
    }

    file >> mapWidth >> mapHeight;
    if (mapWidth <= 0 || mapHeight <= 0) {
        cout << "Invalid map dimensions.\n";
        return false;
    }

    roomMap.assign(mapHeight, vector<Pixel>(mapWidth));

    string hex;
    for (int y = 0; y < mapHeight; y++) {
        for (int x = 0; x < mapWidth; x++) {
            if (!(file >> hex) || hex.size() != 6) {
                cout << "Map data is incomplete at (" << x << ", " << y << ").\n";
                return false;
            }

            roomMap[y][x] = {
                stoi(hex.substr(0, 2), nullptr, 16),
                stoi(hex.substr(2, 2), nullptr, 16),
                stoi(hex.substr(4, 2), nullptr, 16)
            };
        }
    }

    return true;
}

void enableANSI() {
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(output, &mode)) {
        SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}

void renderMap() {
    cout << "\x1b[H";

    for (int y = 0; y < mapHeight; y++) {
        for (int x = 0; x < mapWidth; x++) {
            bool isPlayer =
                x >= playerX && x < playerX + PLAYER_WIDTH &&
                y >= playerY && y < playerY + PLAYER_HEIGHT;

            if (isPlayer) {
                cout << "\x1b[41m  \x1b[0m";
            } else {
                const Pixel& p = roomMap[y][x];
                cout << "\x1b[48;2;" << p.r << ";" << p.g << ";" << p.b << "m  \x1b[0m";
            }
        }
        cout << "\n";
    }

    cout << "\nWASD / Arrow Keys: move | SPACE: refresh | Q: quit\n";
    cout.flush();
}

void movePlayer(char key) {
    int nextX = playerX;
    int nextY = playerY;

    if (key == 'w' || key == 'W') nextY--;
    if (key == 's' || key == 'S') nextY++;
    if (key == 'a' || key == 'A') nextX--;
    if (key == 'd' || key == 'D') nextX++;

    if (nextX >= 0 && nextY >= 0 &&
        nextX + PLAYER_WIDTH <= mapWidth &&
        nextY + PLAYER_HEIGHT <= mapHeight) {
        playerX = nextX;
        playerY = nextY;
    }
}

char getMovementInput() {
    int key = _getch();

    if (key == 0 || key == 224) {
        key = _getch();
        if (key == 72) return 'w';
        if (key == 80) return 's';
        if (key == 75) return 'a';
        if (key == 77) return 'd';
    }

    return static_cast<char>(key);
}

int main() {
    enableANSI();

    if (!loadMap("room_map.txt")) {
        cout << "\nPress any key to close...";
        _getch();
        return 1;
    }

    // Clear the console once, then redraw in place.
    cout << "\x1b[2J\x1b[H";

    bool running = true;
    while (running) {
        renderMap();

        char key = getMovementInput();
        if (key == 'q' || key == 'Q') {
            running = false;
        } else if (key == ' ') {
            // Space refreshes the display without moving.
        } else {
            movePlayer(key);
        }
    }

    cout << "\x1b[0m\n";
    return 0;
}
