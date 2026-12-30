#include <sstream>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <windows.h>
#include <algorithm>
#include "dialogs/dialogue.h"
#include "dialogs/dialogue_renderer.h"

using namespace std;

const int PLAYER_WIDTH = 1;
const int PLAYER_HEIGHT = 1;
const int HEADER_HEIGHT = 2;

struct Position {
    int x = 0;
    int y = 0;
};

struct MovementInput {
    int dx = 0;
    int dy = 0;
    bool quit = false;
    bool interact = false;
};

struct GameMap {
    vector<string> layout;
    int width = 0;
    int height = 0;
};

struct Sprite {
    vector<string> rows;
    int width = 0;
    int height = 0;

    // Bounds of all non-space characters.
    int minX = 0;
    int maxX = -1;
    int minY = 0;
    int maxY = -1;

    // Center of the occupied bounding box.
    int centerX = 0;
    int centerY = 0;
    int rightEdgeY = 0;
};

Sprite eliza;

struct Camera {
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
};

const int MOVE_INTERVAL = 70;

HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

// ==================================================
// TERMINAL
// ==================================================

bool getTerminalSize(int &width, int &height) {
    CONSOLE_SCREEN_BUFFER_INFO info;

    if (!GetConsoleScreenBufferInfo(consoleHandle, &info)) {
        return false;
    }

    width = info.srWindow.Right - info.srWindow.Left + 1;
    height = info.srWindow.Bottom - info.srWindow.Top + 1;

    return true;
}

void enableANSI() {
    DWORD mode;

    if (GetConsoleMode(consoleHandle, &mode)) {
        SetConsoleMode(
            consoleHandle,
            mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
    }
}

void setCursor(int x, int y) {
    cout << "\033[" << y + 1 << ";" << x + 1 << "H";
}

// ==================================================
// INPUT
// ==================================================

MovementInput getMovementInput() {
    MovementInput input;

    while (true) {

        // Quit
        if (GetAsyncKeyState('Q') & 0x8000) {
            input.quit = true;
            return input;
        }
        // Interact
        if (GetAsyncKeyState('E') & 0x8000) {
            input.interact = true;

            // Wait for key release to prevent repeated interaction.
            while (GetAsyncKeyState('E') & 0x8000) {
                Sleep(1);
            }

            return input;
        }

        // Horizontal movement
        if ((GetAsyncKeyState('A') & 0x8000) ||
            (GetAsyncKeyState(VK_LEFT) & 0x8000)) {

            input.dx = -1;
        }
        else if ((GetAsyncKeyState('D') & 0x8000) ||
                 (GetAsyncKeyState(VK_RIGHT) & 0x8000)) {

            input.dx = 1;
        }

        // Vertical movement
        if ((GetAsyncKeyState('W') & 0x8000) ||
            (GetAsyncKeyState(VK_UP) & 0x8000)) {

            input.dy = -1;
        }
        else if ((GetAsyncKeyState('S') & 0x8000) ||
                 (GetAsyncKeyState(VK_DOWN) & 0x8000)) {

            input.dy = 1;
        }

        // Return when at least one direction is pressed
        if (input.dx != 0 || input.dy != 0) {
            return input;
        }

        Sleep(1);
    }
}

// ==================================================
// MAP LOADING
// ==================================================

bool loadMap(GameMap &map, const string &filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    string line;

    while (getline(file, line)) {

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        map.width = max(
            map.width,
            (int)line.length()
        );

        map.layout.push_back(line);
    }

    map.height = (int)map.layout.size();

    return true;
}

bool loadSprite(Sprite &sprite, const string &filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    sprite = Sprite{};

    string line;

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        sprite.width = max(
            sprite.width,
            (int)line.length()
        );

        sprite.rows.push_back(line);
    }

    sprite.height = (int)sprite.rows.size();

    bool found = false;

    // Find every non-space character.
    for (int y = 0; y < sprite.height; y++) {
        for (int x = 0; x < (int)sprite.rows[y].length(); x++) {

            if (sprite.rows[y][x] == ' ') {
                continue;
            }

            if (!found) {
                sprite.minX = sprite.maxX = x;
                sprite.minY = sprite.maxY = y;
                found = true;
            }
            else {
                sprite.minX = min(sprite.minX, x);
                sprite.maxX = max(sprite.maxX, x);
                sprite.minY = min(sprite.minY, y);
                sprite.maxY = max(sprite.maxY, y);
            }
        }
    }

    if (!found) {
        return false;
    }

    // Center is based on the occupied ASCII boundaries.
    sprite.centerX = (sprite.minX + sprite.maxX) / 2;
    sprite.centerY = (sprite.minY + sprite.maxY) / 2;

    // Find a row containing the rightmost occupied character.
    for (int y = sprite.minY; y <= sprite.maxY; y++) {
        if (sprite.maxX < (int)sprite.rows[y].length() &&
            sprite.rows[y][sprite.maxX] != ' ') {

            sprite.rightEdgeY = y;
            break;
        }
    }

    return true;
}

char getMapChar(const GameMap &map, int x, int y) {
    if (y < 0 || y >= map.height ||
        x < 0 || x >= (int)map.layout[y].length()) {

        return ' ';
    }

    return map.layout[y][x];
}

char getSpriteChar(
    const Sprite &sprite,
    const Position &player,
    int mapX,
    int mapY
) {
    // Player position represents the center of Eliza's occupied shape.
    int spriteLeft = player.x - sprite.centerX;
    int spriteTop = player.y - sprite.centerY;

    int spriteX = mapX - spriteLeft;
    int spriteY = mapY - spriteTop;

    if (spriteX < 0 || spriteX >= sprite.width ||
        spriteY < 0 || spriteY >= sprite.height) {
        return '\0';
    }

    if (spriteX >= (int)sprite.rows[spriteY].length()) {
        return '\0';
    }

    char pixel = sprite.rows[spriteY][spriteX];

    // Spaces are transparent.
    return pixel == ' ' ? '\0' : pixel;
}

// ==================================================
// CAMERA
// ==================================================

void updateCamera(
    Camera &camera,
    const Position &player,
    const GameMap &map
) {
    camera.x = player.x - camera.width / 2;
    camera.y = player.y - camera.height / 2;

    camera.x = max(
        0,
        min(camera.x, max(0, map.width - camera.width))
    );

    camera.y = max(
        0,
        min(camera.y, max(0, map.height - camera.height))
    );
}

// ==================================================
// RENDERING
// ==================================================

string buildMapRow(
    const GameMap &map,
    const Position &player,
    const Position &npc,
    const Camera &camera,
    int screenY
) {
    string output;

    int mapY = camera.y + screenY;



    for (int screenX = 0;
         screenX < camera.width;
         screenX++) {

        int mapX = camera.x + screenX;

        if (mapX == npc.x && mapY == npc.y) {
            output += 'A';
        }
        else {
            char pixel = getSpriteChar(
                eliza,
                player,
                mapX,
                mapY
            );

            if (pixel != '\0') {
                output += pixel;
            }
            else {
                output += getMapChar(map, mapX, mapY);
            }
        }
    }

    return output;
}

// Full viewport rendering
void renderMap(
    const GameMap &map,
    const Position &player,
    const Position &npc,
    const Camera &camera
) {
    setCursor(0, 0);

    cout << "========== ALIZA MAP TEST ==========";

    setCursor(0, 1);

    cout << "Map: " << map.width << " x " << map.height
         << " | Camera: " << camera.x << ", " << camera.y
         << " | WASD / Arrows: Move | E: Interact | Q: Quit";

    // Draw visible map
    for (int y = 0; y < camera.height; y++) {

        setCursor(0, HEADER_HEIGHT + y);

        cout << buildMapRow(
            map,
            player,
            npc,
            camera,
            y
        );
    }

    cout.flush();
}

// ==================================================
// PARTIAL RENDERING
// ==================================================

// Restore one original map cell
void restoreMapCell(
    const GameMap &map,
    const Position &npc,
    int screenX,
    int screenY,
    int mapX,
    int mapY
) {
    setCursor(screenX, HEADER_HEIGHT + screenY);

    if (mapX == npc.x && mapY == npc.y) {
        cout << 'A';
    }
    else {
        cout << getMapChar(map, mapX, mapY);
    }
}

// Draw one red player cell
void drawPlayerCell(
    int screenX,
    int screenY
) {
    setCursor(screenX, HEADER_HEIGHT + screenY);

    cout << '@';
}

// Update only cells that changed between two player positions
void updatePlayer(
    const GameMap &map,
    const Position &npc,
    const Position &oldPlayer,
    const Position &newPlayer,
    const Camera &camera
) {

    // ----------------------------------------------
    // RESTORE OLD PLAYER CELLS
    // ----------------------------------------------

    for (int y = oldPlayer.y;
         y < oldPlayer.y + PLAYER_HEIGHT;
         y++) {

        for (int x = oldPlayer.x;
             x < oldPlayer.x + PLAYER_WIDTH;
             x++) {

            // Check whether the new player still occupies this cell
            bool stillPlayer =
                x >= newPlayer.x &&
                x < newPlayer.x + PLAYER_WIDTH &&
                y >= newPlayer.y &&
                y < newPlayer.y + PLAYER_HEIGHT;

            if (stillPlayer) {
                continue;
            }

            int screenX = x - camera.x;
            int screenY = y - camera.y;

            // Ignore cells outside the viewport
            if (screenX < 0 || screenX >= camera.width ||
                screenY < 0 || screenY >= camera.height) {

                continue;
            }

            restoreMapCell(
                map,
                npc,
                screenX,
                screenY,
                x,
                y
            );
        }
    }

    // ----------------------------------------------
    // DRAW NEW PLAYER CELLS
    // ----------------------------------------------

    for (int y = newPlayer.y;
         y < newPlayer.y + PLAYER_HEIGHT;
         y++) {

        for (int x = newPlayer.x;
             x < newPlayer.x + PLAYER_WIDTH;
             x++) {

            // Check whether the old player already occupied this cell
            bool wasPlayer =
                x >= oldPlayer.x &&
                x < oldPlayer.x + PLAYER_WIDTH &&
                y >= oldPlayer.y &&
                y < oldPlayer.y + PLAYER_HEIGHT;

            if (wasPlayer) {
                continue;
            }

            int screenX = x - camera.x;
            int screenY = y - camera.y;

            // Ignore cells outside the viewport
            if (screenX < 0 || screenX >= camera.width ||
                screenY < 0 || screenY >= camera.height) {

                continue;
            }

            drawPlayerCell(
                screenX,
                screenY
            );
        }
    }

    cout.flush();
}

// ==================================================
// STATUS
// ==================================================

void updateStatus(
    const Position &player,
    const string &message,
    const Camera &camera
) {
    setCursor(0, camera.height + HEADER_HEIGHT);

    cout << "Player position: "
         << player.x << ", " << player.y
         << "                         ";

    setCursor(0, camera.height + HEADER_HEIGHT + 1);

    cout << "Status: " << message
         << "                         ";

    cout.flush();
}

// ==================================================
// MOVEMENT
// ==================================================

bool movePlayer(
    Position &player,
    int dx,
    int dy,
    const GameMap &map
) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (newX < 0 ||
        newY < 0 ||
        newX + PLAYER_WIDTH > map.width ||
        newY + PLAYER_HEIGHT > map.height) {
        return false;
    }

    player.x = newX;
    player.y = newY;

    return true;
}

// ==================================================
// MAIN
// ==================================================

bool isAdjacentToSprite(
    const Sprite &sprite,
    const Position &player,
    const Position &npc
) {
    int spriteLeft = player.x - sprite.centerX;
    int spriteTop = player.y - sprite.centerY;

    for (int y = sprite.minY; y <= sprite.maxY; y++) {
        for (int x = sprite.minX; x <= sprite.maxX; x++) {

            if (x >= (int)sprite.rows[y].length() ||
                sprite.rows[y][x] == ' ') {
                continue;
            }

            int worldX = spriteLeft + x;
            int worldY = spriteTop + y;

            int dx = npc.x - worldX;
            int dy = npc.y - worldY;

            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;

            if (dx + dy == 1) {
                return true;
            }
        }
    }

    return false;
}



int main() {
    enableANSI();

    GameMap map;

    // Load original map
    if (!loadMap(map, "map.txt")) {
        cout << "Cannot open map.txt\n";
        return 1;
    }

    

    if (map.width < PLAYER_WIDTH ||
        map.height < PLAYER_HEIGHT) {

        cout << "Map is too small or empty!\n";
        return 1;
    }


    if (!loadSprite(eliza, "Eliza.txt")) {
        cout << "Cannot open Eliza.txt\n";
        return 1;
    }

    cout << "Eliza sprite loaded: "
        << eliza.width << " x " << eliza.height << "\n";

    Sleep(1500);

    // Initialize player
    Position player;

    // Eliza's position represents the center of her occupied shape.
    player.x = map.width / 2;
    player.y = map.height / 2;

    // Initialize NPC outside Eliza's right boundary.
    Position npc;

    npc.x = player.x + (eliza.maxX - eliza.centerX) + 1;
    npc.y = player.y + (eliza.rightEdgeY - eliza.centerY);

    // Initialize camera
    Camera camera;

    int terminalWidth;
    int terminalHeight;

    if (!getTerminalSize(terminalWidth, terminalHeight)) {
        cout << "Cannot detect terminal size.\n";
        return 1;
    }

    camera.width = min(
    map.width,
    max(1, terminalWidth * 3 / 4)
    );

    const int DIALOGUE_PANEL_HEIGHT = 18;

    int dialoguePanelTop =
        terminalHeight - DIALOGUE_PANEL_HEIGHT;

    // Use the full available height while exploring.
    camera.height = min(
        map.height,
        max(1, terminalHeight - HEADER_HEIGHT - 2)
    );

    // Keep the dialogue panel configured at the bottom.
    setDialoguePanel(
        dialoguePanelTop,
        DIALOGUE_PANEL_HEIGHT
    );
    updateCamera(camera, player, map);

    string status = "Ready";
    bool npcTalked = false;

    // Clear screen once
    cout << "\033[2J\033[H";

    // Initial rendering
    renderMap(map, player, npc, camera);
    updateStatus(player, status, camera);

    // ----------------------------------------------
    // MAIN GAME LOOP
    // ----------------------------------------------

    while (true) {

        MovementInput input = getMovementInput();

        if (input.quit) {
            break;
        }
        // NPC INTERACTION
        if (input.interact) {

            if (!npcTalked && isAdjacentToSprite(eliza, player, npc)) {

                npcTalked = true;

                Speaker testSpeaker{"A"};

               // Temporarily make room for the dialogue panel.
int normalMapHeight = camera.height;

const int STATUS_HEIGHT = 2;
const int MAP_GAP = 1;

camera.height = min(
    map.height,
    max(
        1,
        dialoguePanelTop - HEADER_HEIGHT - STATUS_HEIGHT - MAP_GAP
    )
);

updateCamera(camera, player, map);

// Redraw the map in the reduced area.
renderMap(map, player, npc, camera);
updateStatus(player, status, camera);

// Display dialogue.
            say(
                testSpeaker,
                "Hello. This is a dialogue integration test."
            );

            // Restore the original map height.
            camera.height = normalMapHeight;

            updateCamera(camera, player, map);

            // Clear dialogue and redraw the complete map.
            clearDialogueScreen();
            renderMap(map, player, npc, camera);

            status = "Dialogue completed.";
            }
            else if (npcTalked) {
                status = "A has nothing else to say.";
            }
            else {
                status = "Move next to A before interacting.";
            }

            updateStatus(player, status, camera);

            continue;
        }

        Position oldPlayer = player;
        Camera oldCamera = camera;

        bool moved = movePlayer(
            player,
            input.dx,
            input.dy,
            map
        );

        if (moved) {

            // Update camera
            updateCamera(camera, player, map);

            status = "Movement successful!";

            // Redraw entire viewport to update Eliza's sprite.
            renderMap(map, player, npc, camera);
        }
        else {
            status = "Movement blocked!";
        }

        updateStatus(player, status, camera);

        // Movement repeat interval
        if (input.dx != 0 && input.dy != 0) {
    Sleep(MOVE_INTERVAL);
        }
        else {
            Sleep(MOVE_INTERVAL / 2);
        }
    }

    // Exit
    cout << "\033[0m\033[2J\033[H";
    cout << "Map test ended.\n";

    return 0;
}
