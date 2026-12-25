# ALIZA Dialogue Frame Test

This is an isolated Windows GUI test for the ornate ASCII dialogue frame.

It does **not** modify the current `dialogs/dialogue.cpp` or
`dialogs/dialogue_renderer.cpp`.

## Put the folder here

Extract this folder into the repository's existing `.Atestings` directory:

```text
aliza-project-trial/
├── .Atestings/
│   └── dialogue-frame-test/
│       ├── main.cpp
│       ├── frame.txt
│       └── README.md
├── assets/
│   └── audio/
│       └── blip_1_root.wav
└── dialogs/
    ├── sfx.cpp
    ├── sfx.h
    ├── text_effects.cpp
    └── text_effects.h
```

The test reuses the existing `dialogs/sfx.cpp` and
`dialogs/text_effects.cpp` directly. Do not copy or edit those files.

## Build (MinGW g++)

Run this command from the repository root:

```bash
g++ -std=c++17 -O2 -DNOMINMAX -mwindows ^
  ".Atestings/dialogue-frame-test/main.cpp" ^
  "dialogs/text_effects.cpp" ^
  "dialogs/sfx.cpp" ^
  -o ".Atestings/dialogue-frame-test/DialogueFrameTest.exe" ^
  -lgdi32 -luser32 -lwinmm -pthread
```

If using PowerShell, the caret `^` line continuation is for Command Prompt.
In PowerShell, use a single line:

```powershell
g++ -std=c++17 -O2 -DNOMINMAX -mwindows ".Atestings/dialogue-frame-test/main.cpp" "dialogs/text_effects.cpp" "dialogs/sfx.cpp" -o ".Atestings/dialogue-frame-test/DialogueFrameTest.exe" -lgdi32 -luser32 -lwinmm -pthread
```

Run it from the repository root:

```powershell
& ".Atestings/dialogue-frame-test/DialogueFrameTest.exe"
```

## Controls

- `ENTER` or `SPACE`: finish typing, then advance to the next sample line
- `1`: Normal
- `2`: Rainbow
- `3`: Glitch
- `4`: Continuous Glitch
- `5`: Shaky
- `6`: Flicker
- `7`: Fade
- `8`: Wave
- `9`: Random Case
- `0`: Stutter
- `U`: Unstable
- `M`: Toggle typing sound
- `+` / `-`: Change typing speed
- `ESC`: Exit

The first four dialogue entries demonstrate Normal, Rainbow, Glitch, and
Continuous Glitch automatically. Number keys let you switch the effect
for the current line.

## Notes

- This test uses a Win32 GDI window because a normal console cannot render
  the dialogue text at a larger font size than the ASCII artwork.
- The ASCII frame is drawn once into a cached background bitmap. The
  speaker and dialogue are rendered over the empty areas.
- The existing typewriter SFX and text-effect implementations are reused.
- `Flicker` is included for testing but should be used cautiously. It
  hides the dialogue text on selected frames; the decorative frame itself
  does not flash.
- The test expects the existing `assets/audio/blip_1_root.wav` file.
- The current `sfx.cpp` defines `setTypingSound()` and `shutdownAudio()`
  but does not declare them in `sfx.h`; this test declares those two
  existing functions locally rather than changing your project header.
