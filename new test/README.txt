ROOM MAP TEST

Files:
- main.cpp
- room_map.txt

Requirements:
- Windows 10/11
- g++ (TDM-GCC or MinGW)
- Run in Windows Terminal or the VS Code terminal for ANSI true-colour support.

Build in PowerShell from this folder:
    g++ -std=c++17 -mconsole main.cpp -o RoomMapTest.exe

Run:
    .\RoomMapTest.exe

Controls:
- WASD or arrow keys: move the red 5x10 player marker
- Q: quit

The map is a 84x64 colour-pixel approximation of the uploaded room image.
Each map pixel is drawn as two terminal spaces to preserve the image proportions.
Keep room_map.txt in the same folder as RoomMapTest.exe.
The map currently has no collision detection; the marker can move over furniture and walls.
