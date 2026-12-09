
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <conio.h>
#include <cstdlib>

using namespace std;

// Player dimensions
const int PLAYER_WIDTH = 5;
const int PLAYER_HEIGHT = 10;

// Movement distance
const int MOVE_X = 1;
const int MOVE_Y = 1;

// Player position
struct Position {
    int x;
    int y;
};

// Map information
struct GameMap {
    vector<string> layout;
    int width = 0;
    int height = 0;
};

// Keyboard input
char getMovementInput() {
    char input = _getch();

    // Arrow key handling
    if (input == 0 || input == 224) {
        input = _getch();

        switch (input) {
            case 72: return 'w';
            case 80: return 's';
            case 75: return 'a';
            case 77: return 'd';
        }
    }

    return input;
}

// Manual refresh
void waitForRefresh() {
    cout << "\nPress SPACE to continue...";

    while (_getch() != ' ') {
        // Wait for Space
    }
}

// Load map from map.txt
void loadMap(GameMap &map, string filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Cannot open " << filename << endl;
        exit(1);
    }

    string line;

    while (getline(file, line)) {

        // Remove Windows carriage return
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        map.layout.push_back(line);

        if ((int)line.length() > map.width) {
            map.width = line.length();
        }
    }

    file.close();

    map.height = map.layout.size();
}

// Render full-resolution map
void renderMap(GameMap &map, Position player, string message) {

    system("cls");

    cout << "========== ALIZA MAP TEST ==========\n";
    cout << "WASD: Move | Q: Quit\n";
    cout << "Original map: " << map.width
         << "x" << map.height << "\n\n";

    for (int y = 0; y < map.height; y++) {

        for (int x = 0; x < map.width; x++) {

            // Check player position
            bool isPlayer =
                x >= player.x &&
                x < player.x + PLAYER_WIDTH &&
                y >= player.y &&
                y < player.y + PLAYER_HEIGHT;

            if (isPlayer) {

                // Red player marker
                cout << "\033[41m \033[0m";

            }
            else if (x < (int)map.layout[y].length()) {

                cout << map.layout[y][x];

            }
            else {

                cout << ' ';
            }
        }

        cout << '\n';
    }

    cout << "\nPlayer position: "
         << player.x << ", " << player.y << endl;

    cout << "Status: " << message << endl;
}

// Move player
bool movePlayer(Position &player, char input, GameMap &map) {

    int newX = player.x;
    int newY = player.y;

    switch (input) {

        case 'w':
        case 'W':
            newY -= MOVE_Y;
            break;

        case 's':
        case 'S':
            newY += MOVE_Y;
            break;

        case 'a':
        case 'A':
            newX -= MOVE_X;
            break;

        case 'd':
        case 'D':
            newX += MOVE_X;
            break;

        default:
            return false;
    }

    // Check map boundaries
    if (newX < 0 ||
        newX + PLAYER_WIDTH > map.width ||
        newY < 0 ||
        newY + PLAYER_HEIGHT > map.height) {

        return false;
    }

    // Update player position
    player.x = newX;
    player.y = newY;

    return true;
}

// Main
int main() {

    GameMap map;

    // Load map
    loadMap(map, "map.txt");

    if (map.width == 0 || map.height == 0) {
        cout << "Map is empty!" << endl;
        return 1;
    }

    // Check player dimensions
    if (map.width < PLAYER_WIDTH ||
        map.height < PLAYER_HEIGHT) {

        cout << "Map is too small!" << endl;
        return 1;
    }

    // Initialize player
    Position player;

    player.x = (map.width - PLAYER_WIDTH) / 2;
    player.y = (map.height - PLAYER_HEIGHT) / 2;

    string message = "Ready";

    // Initial rendering
    renderMap(map, player, message);

    // Main game loop
    while (true) {

        cout << "\nEnter movement: ";

        char input = getMovementInput();

        if (input == 'q' || input == 'Q') {
            break;
        }

        bool moved = movePlayer(player, input, map);

        if (moved) {
            message = "Movement successful!";
        }
        else {
            message = "Movement blocked or invalid input.";
        }

        // Render updated map
        renderMap(map, player, message);


    }

    system("cls");

    cout << "Map test ended.\n";

    return 0;
}
