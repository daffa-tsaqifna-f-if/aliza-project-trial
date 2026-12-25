#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#ifndef WINVER
#define WINVER 0x0600
#endif

#include <windows.h>

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "../../dialogs/sfx.h"
#include "../../dialogs/text_effects.h"

using namespace std;

// These functions exist in the current sfx.cpp but are not yet declared
// in sfx.h. They are declared here for this isolated test only.
void setTypingSound(const string& filePath);
void shutdownAudio();

namespace {

const COLORREF ART_COLOR = RGB(70, 28, 40);
const COLORREF DIALOGUE_COLOR = RGB(65, 27, 39);
const UINT_PTR TIMER_ID = 1;
const UINT TIMER_INTERVAL_MS = 10;
const int EFFECT_FRAME_INTERVAL_MS = 120;

struct DialogueLine {
    string speaker;
    string text;
    aliza_text::TextEffect effect;
};

struct AppState {
    vector<string> artwork;
    vector<DialogueLine> dialogueLines;

    size_t currentLine = 0;
    size_t visibleCharacters = 0;

    bool finished = false;
    bool typingSfxEnabled = true;

    int typingSpeedMs = 45;
    int effectFrame = 0;

    ULONGLONG nextRevealAt = 0;
    ULONGLONG lastEffectFrameAt = 0;

    int clientWidth = 0;
    int clientHeight = 0;
    int cellWidth = 1;
    int cellHeight = 1;

    RECT nameRect = {};
    RECT dialogueRect = {};

    HDC backgroundDC = nullptr;
    HBITMAP backgroundBitmap = nullptr;
    HBITMAP previousBitmap = nullptr;

    HFONT artworkFont = nullptr;
    HFONT nameFont = nullptr;
    HFONT dialogueFont = nullptr;

    string executableDirectory;
};

string getExecutableDirectory() {
    char path[MAX_PATH] = {};

    DWORD length = GetModuleFileNameA(
        nullptr,
        path,
        MAX_PATH
    );

    if (length == 0 || length >= MAX_PATH) {
        return ".";
    }

    string result(path, length);
    size_t separator = result.find_last_of("\\/");

    if (separator == string::npos) {
        return ".";
    }

    return result.substr(0, separator);
}

bool loadArtwork(AppState& state, const string& path) {
    ifstream file(path);

    if (!file.is_open()) {
        return false;
    }

    string line;

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Trailing spaces do not contribute to the drawing.
        while (!line.empty() && line.back() == ' ') {
            line.pop_back();
        }

        state.artwork.push_back(line);
    }

    return !state.artwork.empty();
}

void selectEffect(AppState& state, aliza_text::TextEffect effect) {
    state.dialogueLines[state.currentLine].effect = effect;
    state.effectFrame = 0;
    state.lastEffectFrameAt = GetTickCount64();
}

void startDialogue(AppState& state, size_t index) {
    state.currentLine = index % state.dialogueLines.size();
    state.visibleCharacters = 0;
    state.finished = false;
    state.effectFrame = 0;

    ULONGLONG now = GetTickCount64();

    state.nextRevealAt = now + state.typingSpeedMs;
    state.lastEffectFrameAt = now;
}

void createArtworkFont(AppState& state) {
    if (state.artworkFont) {
        DeleteObject(state.artworkFont);
        state.artworkFont = nullptr;
    }

    state.artworkFont = CreateFontA(
        -max(5, state.cellHeight),
        max(2, state.cellWidth),
        0, 0,
        FW_NORMAL,
        FALSE, FALSE, FALSE,
        ANSI_CHARSET,
        OUT_TT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY,
        FIXED_PITCH | FF_MODERN,
        "Consolas"
    );
}

void createDialogueFonts(AppState& state) {
    if (state.nameFont) {
        DeleteObject(state.nameFont);
        state.nameFont = nullptr;
    }

    if (state.dialogueFont) {
        DeleteObject(state.dialogueFont);
        state.dialogueFont = nullptr;
    }

    // The dialogue text is approximately 8.5 times the artwork's
    // character height, matching the requested visual mock-up.
    int largeTextHeight = max(20, state.cellHeight * 8 + state.cellHeight / 2);

    state.nameFont = CreateFontA(
        -largeTextHeight,
        0, 0, 0,
        FW_BOLD,
        FALSE, FALSE, FALSE,
        ANSI_CHARSET,
        OUT_TT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY,
        FIXED_PITCH | FF_MODERN,
        "Consolas"
    );

    state.dialogueFont = CreateFontA(
        -largeTextHeight,
        0, 0, 0,
        FW_BOLD,
        FALSE, FALSE, FALSE,
        ANSI_CHARSET,
        OUT_TT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY,
        FIXED_PITCH | FF_MODERN,
        "Consolas"
    );
}

void rebuildBackground(HWND hwnd, AppState& state) {
    RECT client = {};
    GetClientRect(hwnd, &client);

    int width = client.right - client.left;
    int height = client.bottom - client.top;

    if (width <= 0 || height <= 0 || state.artwork.empty()) {
        return;
    }

    state.clientWidth = width;
    state.clientHeight = height;

    state.cellWidth = max(
        2,
        (width - 8) / 397
    );

    state.cellHeight = max(
        4,
        (height - 8) / static_cast<int>(state.artwork.size())
    );

    HDC windowDC = GetDC(hwnd);

    if (state.backgroundDC) {
        if (state.previousBitmap) {
            SelectObject(state.backgroundDC, state.previousBitmap);
        }

        if (state.backgroundBitmap) {
            DeleteObject(state.backgroundBitmap);
        }

        DeleteDC(state.backgroundDC);

        state.backgroundDC = nullptr;
        state.backgroundBitmap = nullptr;
        state.previousBitmap = nullptr;
    }

    state.backgroundDC = CreateCompatibleDC(windowDC);
    state.backgroundBitmap = CreateCompatibleBitmap(
        windowDC,
        width,
        height
    );

    state.previousBitmap = static_cast<HBITMAP>(
        SelectObject(state.backgroundDC, state.backgroundBitmap)
    );

    ReleaseDC(hwnd, windowDC);

    RECT backgroundRect = {0, 0, width, height};

    HBRUSH whiteBrush = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(state.backgroundDC, &backgroundRect, whiteBrush);
    DeleteObject(whiteBrush);

    createArtworkFont(state);
    createDialogueFonts(state);

    SetBkMode(state.backgroundDC, TRANSPARENT);
    SetTextColor(state.backgroundDC, ART_COLOR);

    HFONT previousFont = static_cast<HFONT>(
        SelectObject(state.backgroundDC, state.artworkFont)
    );

    for (size_t row = 0; row < state.artwork.size(); row++) {
        const string& line = state.artwork[row];

        TextOutA(
            state.backgroundDC,
            4,
            static_cast<int>(row) * state.cellHeight,
            line.c_str(),
            static_cast<int>(line.size())
        );
    }

    SelectObject(state.backgroundDC, previousFont);

    // The positions are based on the original 397 x 123 artwork.
    // Keeping them relative lets the layout adapt to window resizing.
    state.nameRect.left = static_cast<LONG>(width * 0.29);
    state.nameRect.right = static_cast<LONG>(width * 0.58);
    state.nameRect.top = static_cast<LONG>(height * 0.425);
    state.nameRect.bottom = static_cast<LONG>(height * 0.555);

    state.dialogueRect.left = static_cast<LONG>(width * 0.265);
    state.dialogueRect.right = static_cast<LONG>(width * 0.91);
    state.dialogueRect.top = static_cast<LONG>(height * 0.605);
    state.dialogueRect.bottom = static_cast<LONG>(height * 0.90);
}

vector<string> wrapTextToWidth(
    HDC dc,
    HFONT font,
    const string& text,
    int maximumWidth
) {
    vector<string> result;

    if (text.empty()) {
        return result;
    }

    HFONT previousFont = static_cast<HFONT>(
        SelectObject(dc, font)
    );

    istringstream input(text);
    string word;
    string currentLine;

    while (input >> word) {
        string candidate = currentLine.empty()
            ? word
            : currentLine + " " + word;

        SIZE size = {};
        GetTextExtentPoint32A(
            dc,
            candidate.c_str(),
            static_cast<int>(candidate.size()),
            &size
        );

        if (size.cx <= maximumWidth || currentLine.empty()) {
            currentLine = candidate;
        }
        else {
            result.push_back(currentLine);
            currentLine = word;
        }
    }

    if (!currentLine.empty()) {
        result.push_back(currentLine);
    }

    SelectObject(dc, previousFont);
    return result;
}

COLORREF ansiColor(int code) {
    switch (code) {
        case 31: return RGB(190, 55, 65);
        case 33: return RGB(185, 135, 45);
        case 32: return RGB(55, 135, 75);
        case 36: return RGB(55, 145, 155);
        case 34: return RGB(65, 95, 185);
        case 35: return RGB(160, 75, 150);
        case 90: return RGB(125, 125, 125);
        case 97: return RGB(245, 245, 245);
        default: return DIALOGUE_COLOR;
    }
}

// The existing text-effects module returns ANSI color sequences for
// Rainbow and Fade. This small parser translates those sequences to GDI.
void drawEffectString(
    HDC dc,
    int x,
    int y,
    const string& text
) {
    COLORREF currentColor = DIALOGUE_COLOR;
    SetTextColor(dc, currentColor);

    size_t index = 0;

    while (index < text.size()) {
        if (
            text[index] == '\x1B' &&
            index + 1 < text.size() &&
            text[index + 1] == '['
        ) {
            size_t end = text.find('m', index + 2);

            if (end != string::npos) {
                int code = 0;

                try {
                    code = stoi(text.substr(index + 2, end - index - 2));
                }
                catch (...) {
                    code = 0;
                }

                currentColor = code == 0
                    ? DIALOGUE_COLOR
                    : ansiColor(code);

                SetTextColor(dc, currentColor);
                index = end + 1;
                continue;
            }
        }

        char character = text[index];

        TextOutA(dc, x, y, &character, 1);

        SIZE characterSize = {};
        GetTextExtentPoint32A(dc, &character, 1, &characterSize);

        x += characterSize.cx;
        index++;
    }

    SetTextColor(dc, DIALOGUE_COLOR);
}

void drawSpeaker(HWND hwnd, AppState& state, HDC dc) {
    const DialogueLine& line = state.dialogueLines[state.currentLine];

    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, DIALOGUE_COLOR);

    HFONT previousFont = static_cast<HFONT>(
        SelectObject(dc, state.nameFont)
    );

    RECT nameArea = state.nameRect;

    DrawTextA(
        dc,
        line.speaker.c_str(),
        static_cast<int>(line.speaker.size()),
        &nameArea,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX
    );

    SelectObject(dc, previousFont);
}

void drawDialogue(HWND hwnd, AppState& state, HDC dc) {
    const DialogueLine& line = state.dialogueLines[state.currentLine];

    int frame = state.effectFrame;

    // Match the existing renderer's behavior: leave completed Flicker
    // text visible instead of allowing it to stop on a hidden frame.
    if (
        state.finished &&
        line.effect == aliza_text::TextEffect::Flicker
    ) {
        frame = 1;
    }

    if (!aliza_text::shouldShowEffect(line.effect, frame)) {
        return;
    }

    string visibleText = line.text.substr(
        0,
        state.visibleCharacters
    );

    if (visibleText.empty()) {
        return;
    }

    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, DIALOGUE_COLOR);

    HFONT previousFont = static_cast<HFONT>(
        SelectObject(dc, state.dialogueFont)
    );

    int maximumWidth =
        state.dialogueRect.right - state.dialogueRect.left - 28;

    vector<string> wrappedLines = wrapTextToWidth(
        dc,
        state.dialogueFont,
        visibleText,
        maximumWidth
    );

    TEXTMETRICA metrics = {};
    GetTextMetricsA(dc, &metrics);

    int lineHeight = metrics.tmHeight + max(8, state.cellHeight * 2);
    int totalHeight = static_cast<int>(wrappedLines.size()) * lineHeight;

    int y = static_cast<int>(state.dialogueRect.top) +
    static_cast<int>(max(0L, (
        state.dialogueRect.bottom -
        state.dialogueRect.top -
        totalHeight
    ) / 2));

    int offset = aliza_text::getEffectOffset(
    line.effect,
    frame
    );

    int x = state.dialogueRect.left + 18 + offset;

    for (const string& wrappedLine : wrappedLines) {
        string effectedLine = aliza_text::applyEffect(
            wrappedLine,
            line.effect,
            frame
        );

        drawEffectString(
            dc,
            x,
            y,
            effectedLine
        );

        y += lineHeight;
    }

    SelectObject(dc, previousFont);
}

void updateWindowTitle(HWND hwnd, const AppState& state) {
    const DialogueLine& line = state.dialogueLines[state.currentLine];

    string title =
        "ALIZA Dialogue Frame Test | Enter: next/finish | "
        "1-0: effects | U: Unstable | M: typing SFX | +/-: speed | Esc: exit";

    SetWindowTextA(hwnd, title.c_str());
}

void revealNextCharacter(HWND hwnd, AppState& state) {
    const DialogueLine& line = state.dialogueLines[state.currentLine];

    if (state.visibleCharacters >= line.text.size()) {
        state.finished = true;
        return;
    }

    unsigned char character = static_cast<unsigned char>(
        line.text[state.visibleCharacters]
    );

    state.visibleCharacters++;

    if (!isspace(character) && state.typingSfxEnabled) {
        playTypingSfx();
    }

    state.effectFrame++;

    if (state.visibleCharacters >= line.text.size()) {
        state.finished = true;
    }
    else {
        int delay = aliza_text::getEffectDelay(
            line.effect,
            state.typingSpeedMs
        );

        state.nextRevealAt = GetTickCount64() + max(1, delay);
    }

    InvalidateRect(hwnd, &state.dialogueRect, FALSE);
}

void chooseEffect(HWND hwnd, AppState& state, aliza_text::TextEffect effect) {
    selectEffect(state, effect);
    InvalidateRect(hwnd, &state.dialogueRect, FALSE);
}

void advanceDialogue(HWND hwnd, AppState& state) {
    if (!state.finished) {
        state.visibleCharacters =
            state.dialogueLines[state.currentLine].text.size();

        state.finished = true;

        // Ensure a selected Flicker effect ends on a visible frame.
        if (
            state.dialogueLines[state.currentLine].effect ==
            aliza_text::TextEffect::Flicker
        ) {
            state.effectFrame = 1;
        }

        InvalidateRect(hwnd, &state.dialogueRect, FALSE);
        return;
    }

    size_t nextLine =
        (state.currentLine + 1) % state.dialogueLines.size();

    startDialogue(state, nextLine);

    InvalidateRect(hwnd, &state.nameRect, FALSE);
    InvalidateRect(hwnd, &state.dialogueRect, FALSE);

    updateWindowTitle(hwnd, state);
}

LRESULT CALLBACK WindowProcedure(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {
    AppState* state = reinterpret_cast<AppState*>(
        GetWindowLongPtrA(hwnd, GWLP_USERDATA)
    );

    if (message == WM_NCCREATE) {
        CREATESTRUCTA* createInfo =
            reinterpret_cast<CREATESTRUCTA*>(lParam);

        state = static_cast<AppState*>(createInfo->lpCreateParams);

        SetWindowLongPtrA(
            hwnd,
            GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(state)
        );
    }

    if (!state) {
        return DefWindowProcA(hwnd, message, wParam, lParam);
    }

    switch (message) {
        case WM_CREATE:
            SetTimer(hwnd, TIMER_ID, TIMER_INTERVAL_MS, nullptr);
            rebuildBackground(hwnd, *state);
            startDialogue(*state, 0);
            updateWindowTitle(hwnd, *state);
            return 0;

        case WM_SIZE:
            rebuildBackground(hwnd, *state);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;

        case WM_ERASEBKGND:
            // The cached background bitmap prevents erase/redraw flicker.
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT paint = {};
            HDC dc = BeginPaint(hwnd, &paint);

            if (state->backgroundDC) {
                BitBlt(
                    dc,
                    0,
                    0,
                    state->clientWidth,
                    state->clientHeight,
                    state->backgroundDC,
                    0,
                    0,
                    SRCCOPY
                );
            }

            drawSpeaker(hwnd, *state, dc);
            drawDialogue(hwnd, *state, dc);

            EndPaint(hwnd, &paint);
            return 0;
        }

        case WM_TIMER: {
            ULONGLONG now = GetTickCount64();

            if (!state->finished && now >= state->nextRevealAt) {
                revealNextCharacter(hwnd, *state);
            }

            const DialogueLine& line =
                state->dialogueLines[state->currentLine];

            if (
                line.effect == aliza_text::TextEffect::ContinuousGlitch &&
                now - state->lastEffectFrameAt >= EFFECT_FRAME_INTERVAL_MS
            ) {
                state->lastEffectFrameAt = now;
                state->effectFrame++;

                InvalidateRect(hwnd, &state->dialogueRect, FALSE);
            }

            return 0;
        }

        case WM_KEYDOWN:
            if (wParam == VK_RETURN || wParam == VK_SPACE) {
                advanceDialogue(hwnd, *state);
                return 0;
            }

            if (wParam == VK_ESCAPE) {
                DestroyWindow(hwnd);
                return 0;
            }

            if (wParam == VK_ADD || wParam == VK_OEM_PLUS) {
                state->typingSpeedMs =
                    max(5, state->typingSpeedMs - 5);
                return 0;
            }

            if (wParam == VK_SUBTRACT || wParam == VK_OEM_MINUS) {
                state->typingSpeedMs =
                    min(250, state->typingSpeedMs + 5);
                return 0;
            }

            break;

        case WM_CHAR:
            switch (wParam) {
                case '1':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Normal);
                    return 0;
                case '2':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Rainbow);
                    return 0;
                case '3':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Glitch);
                    return 0;
                case '4':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::ContinuousGlitch);
                    return 0;
                case '5':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Shaky);
                    return 0;
                case '6':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Flicker);
                    return 0;
                case '7':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Fade);
                    return 0;
                case '8':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Wave);
                    return 0;
                case '9':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::RandomCase);
                    return 0;
                case '0':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Stutter);
                    return 0;
                case 'u':
                case 'U':
                    chooseEffect(hwnd, *state, aliza_text::TextEffect::Unstable);
                    return 0;
                case 'm':
                case 'M':
                    state->typingSfxEnabled = !state->typingSfxEnabled;
                    setTypingSfx(state->typingSfxEnabled);
                    return 0;
            }
            break;

        case WM_DESTROY:
            KillTimer(hwnd, TIMER_ID);

            if (state->backgroundDC) {
                if (state->previousBitmap) {
                    SelectObject(
                        state->backgroundDC,
                        state->previousBitmap
                    );
                }

                if (state->backgroundBitmap) {
                    DeleteObject(state->backgroundBitmap);
                }

                DeleteDC(state->backgroundDC);

                state->backgroundDC = nullptr;
                state->backgroundBitmap = nullptr;
                state->previousBitmap = nullptr;
            }

            if (state->artworkFont) DeleteObject(state->artworkFont);
            if (state->nameFont) DeleteObject(state->nameFont);
            if (state->dialogueFont) DeleteObject(state->dialogueFont);

            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcA(hwnd, message, wParam, lParam);
}

} // namespace

int WINAPI WinMain(
    HINSTANCE instance,
    HINSTANCE,
    LPSTR,
    int showCommand
) {
    AppState state;

    state.executableDirectory = getExecutableDirectory();

    string artworkPath =
        state.executableDirectory + "\\frame.txt";

    if (!loadArtwork(state, artworkPath)) {
        MessageBoxA(
            nullptr,
            ("Could not load frame.txt:\n" + artworkPath).c_str(),
            "ALIZA Dialogue Frame Test",
            MB_OK | MB_ICONERROR
        );

        return 1;
    }

    state.dialogueLines = {
        {
            "ALIZA",
            "Hey... you're finally here.",
            aliza_text::TextEffect::Normal
        },
        {
            "ALIZA",
            "I thought you might have forgotten about me.",
            aliza_text::TextEffect::Rainbow
        },
        {
            "UNKNOWN",
            "Something is wrong with the clock.",
            aliza_text::TextEffect::Glitch
        },
        {
            "ALIZA",
            "...can you hear it too?",
            aliza_text::TextEffect::ContinuousGlitch
        }
    };

    // The existing SFX module reads paths relative to the process.
    // This path points from .Atestings/dialogue-frame-test back to
    // the repository's existing assets/audio directory.
    string audioPath =
        state.executableDirectory +
        "\\..\\..\\assets\\audio\\blip_1_root.wav";

    setTypingSound(audioPath);
    setTypingSfx(true);

    WNDCLASSA windowClass = {};
    windowClass.lpfnWndProc = WindowProcedure;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = "AlizaDialogueFrameTestWindow";
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground =
        static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH));

    if (!RegisterClassA(&windowClass)) {
        MessageBoxA(
            nullptr,
            "Could not register the test window.",
            "ALIZA Dialogue Frame Test",
            MB_OK | MB_ICONERROR
        );

        shutdownAudio();
        return 1;
    }

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    int windowWidth = min(1600, screenWidth - 60);
    int windowHeight = min(900, screenHeight - 100);

    HWND hwnd = CreateWindowExA(
        0,
        windowClass.lpszClassName,
        "ALIZA Dialogue Frame Test",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        windowWidth,
        windowHeight,
        nullptr,
        nullptr,
        instance,
        &state
    );

    if (!hwnd) {
        MessageBoxA(
            nullptr,
            "Could not create the test window.",
            "ALIZA Dialogue Frame Test",
            MB_OK | MB_ICONERROR
        );

        shutdownAudio();
        return 1;
    }

    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);

    MSG message = {};

    while (GetMessageA(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }

    shutdownAudio();
    return 0;
}
