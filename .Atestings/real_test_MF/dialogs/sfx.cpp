#include "sfx.h"

#include <windows.h>
#include <mmsystem.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace std;

namespace {

// ========================================
// TYPING SOUND SETTINGS
// ========================================

atomic<bool> typingSfxEnabled(true);
atomic<int> typingSfxVolume(100);

string typingSoundPath = "assets/audio/blip_1_root.wav";
mutex settingsMutex;

// ========================================
// WAV DATA
// ========================================

struct WaveData {
    WAVEFORMATEX format = {};
    vector<char> data;
};

map<string, WaveData> waveCache;
mutex cacheMutex;

// ========================================
// LOAD WAV FILE
// Supports ordinary PCM WAV files.
// ========================================

bool loadWaveFile(const string& path, WaveData& result) {
    ifstream file(path, ios::binary);

    if (!file) {
        return false;
    }

    char riff[4];
    char wave[4];

    uint32_t fileSize = 0;

    file.read(riff, 4);
    file.read(reinterpret_cast<char*>(&fileSize), 4);
    file.read(wave, 4);

    if (
        !file ||
        memcmp(riff, "RIFF", 4) != 0 ||
        memcmp(wave, "WAVE", 4) != 0
    ) {
        return false;
    }

    bool formatFound = false;
    bool dataFound = false;

    while (file && (!formatFound || !dataFound)) {

        char chunkName[4];
        uint32_t chunkSize = 0;

        file.read(chunkName, 4);
        file.read(reinterpret_cast<char*>(&chunkSize), 4);

        if (!file) {
            break;
        }

        if (memcmp(chunkName, "fmt ", 4) == 0) {

            vector<char> formatData(chunkSize);

            file.read(
                formatData.data(),
                chunkSize
            );

            if (!file || chunkSize < 16) {
                return false;
            }

            size_t copySize = min(
                static_cast<size_t>(chunkSize),
                sizeof(WAVEFORMATEX)
            );

            memcpy(
                &result.format,
                formatData.data(),
                copySize
            );

            if (chunkSize == 16) {
                result.format.cbSize = 0;
            }

            formatFound = true;
        }
        else if (memcmp(chunkName, "data", 4) == 0) {

            result.data.resize(chunkSize);

            file.read(
                result.data.data(),
                chunkSize
            );

            if (!file) {
                return false;
            }

            dataFound = true;
        }
        else {
            file.seekg(chunkSize, ios::cur);
        }

        // WAV chunks are padded to an even size.
        if (chunkSize % 2 != 0) {
            file.seekg(1, ios::cur);
        }
    }

    if (!formatFound || !dataFound || result.data.empty()) {
        return false;
    }

    if (result.format.wFormatTag != WAVE_FORMAT_PCM) {
        return false;
    }

    if (
        result.format.wBitsPerSample != 8 &&
        result.format.wBitsPerSample != 16
    ) {
        return false;
    }

    return true;
}

// ========================================
// WAV CACHE
// ========================================

bool getWaveData(const string& path, WaveData& result) {

    {
        lock_guard<mutex> lock(cacheMutex);

        auto found = waveCache.find(path);

        if (found != waveCache.end()) {
            result = found->second;
            return true;
        }
    }

    WaveData loaded;

    if (!loadWaveFile(path, loaded)) {
        return false;
    }

    {
        lock_guard<mutex> lock(cacheMutex);

        waveCache[path] = loaded;
        result = loaded;
    }

    return true;
}

// ========================================
// SOUND VOLUME
// ========================================

void applyVolume(WaveData& wave, int volume) {

    volume = max(0, min(100, volume));

    if (wave.format.wBitsPerSample == 16) {

        int16_t* samples = reinterpret_cast<int16_t*>(
            wave.data.data()
        );

        size_t count = wave.data.size() / sizeof(int16_t);

        for (size_t i = 0; i < count; i++) {
            samples[i] = static_cast<int16_t>(
                samples[i] * volume / 100
            );
        }
    }
    else if (wave.format.wBitsPerSample == 8) {

        for (char& sample : wave.data) {

            int value = static_cast<unsigned char>(sample);

            value = 128 + (value - 128) * volume / 100;

            sample = static_cast<char>(
                max(0, min(255, value))
            );
        }
    }
}

// ========================================
// SOUND PLAYBACK THREADS
// ========================================

struct SoundTask {
    thread worker;
    shared_ptr<atomic<bool>> finished;
};

vector<SoundTask> soundTasks;
mutex soundTasksMutex;

// ========================================
// REAP FINISHED THREADS
// ========================================

void reapFinishedThreads() {

    lock_guard<mutex> lock(soundTasksMutex);

    auto it = soundTasks.begin();

    while (it != soundTasks.end()) {

        if (it->finished->load()) {

            if (it->worker.joinable()) {
                it->worker.join();
            }

            it = soundTasks.erase(it);
        }
        else {
            ++it;
        }
    }
}

// ========================================
// PLAY ONE WAV INSTANCE
// ========================================

void playWaveInstance(
    WaveData wave,
    shared_ptr<atomic<bool>> finished
) {

    HWAVEOUT output = nullptr;

    MMRESULT result = waveOutOpen(
        &output,
        WAVE_MAPPER,
        &wave.format,
        0,
        0,
        CALLBACK_NULL
    );

    if (result != MMSYSERR_NOERROR) {
        finished->store(true);
        return;
    }

    WAVEHDR header = {};

    header.lpData = wave.data.data();
    header.dwBufferLength = static_cast<DWORD>(
        wave.data.size()
    );

    result = waveOutPrepareHeader(
        output,
        &header,
        sizeof(WAVEHDR)
    );

    if (result != MMSYSERR_NOERROR) {
        waveOutClose(output);
        finished->store(true);
        return;
    }

    result = waveOutWrite(
        output,
        &header,
        sizeof(WAVEHDR)
    );

    if (result == MMSYSERR_NOERROR) {

        while ((header.dwFlags & WHDR_DONE) == 0) {
            Sleep(2);
        }
    }

    waveOutUnprepareHeader(
        output,
        &header,
        sizeof(WAVEHDR)
    );

    waveOutClose(output);

    finished->store(true);
}

mutex musicMutex;

bool musicIsOpen = false;
int currentMusicVolume = 70;

// ========================================
// MCI MUSIC HELPERS
// ========================================

bool sendMusicCommand(const string& command) {
    return mciSendStringA(
        command.c_str(),
        nullptr,
        0,
        nullptr
    ) == 0;
}

void closeMusicLocked() {
    if (musicIsOpen) {
        mciSendStringA(
            "stop aliza_music",
            nullptr,
            0,
            nullptr
        );

        mciSendStringA(
            "close aliza_music",
            nullptr,
            0,
            nullptr
        );

        musicIsOpen = false;
    }
}

}

// ========================================
// TYPING SOUND PUBLIC FUNCTIONS
// ========================================

void setTypingSfx(bool enabled) {
    typingSfxEnabled.store(enabled);
}

void setTypingSound(const string& filePath) {
    lock_guard<mutex> lock(settingsMutex);

    typingSoundPath = filePath;
}

void setTypingSfxVolume(int volume) {
    typingSfxVolume.store(
        max(0, min(100, volume))
    );
}

void playTypingSfx() {

    if (!typingSfxEnabled.load()) {
        return;
    }

    string path;

    {
        lock_guard<mutex> lock(settingsMutex);
        path = typingSoundPath;
    }

    WaveData wave;

    if (!getWaveData(path, wave)) {
        return;
    }

    applyVolume(wave, typingSfxVolume.load());

    reapFinishedThreads();

    SoundTask task;

    try {

        task.finished = make_shared<atomic<bool>>(false);

        task.worker = thread(
            playWaveInstance,
            move(wave),
            task.finished
        );

        lock_guard<mutex> lock(soundTasksMutex);

        soundTasks.push_back(move(task));

    }
    catch (...) {

        if (task.worker.joinable()) {
            task.worker.join();
        }
    }
}

// ========================================
// MUSIC PUBLIC FUNCTIONS
// ========================================

bool playMusic(const string& filePath, bool loop) {

    // MCI commands use quotation marks around paths.
    if (filePath.find('"') != string::npos) {
        return false;
    }

    string extension = filePath.substr(
        filePath.find_last_of('.') == string::npos
            ? filePath.size()
            : filePath.find_last_of('.') + 1
    );

    transform(
        extension.begin(),
        extension.end(),
        extension.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        }
    );

    string deviceType;

    if (extension == "wav") {
        deviceType = "waveaudio";
    }
    else if (extension == "mp3") {
        deviceType = "mpegvideo";
    }
    else if (extension == "mid" || extension == "midi") {
        deviceType = "sequencer";
    }
    else {
        return false;
    }

    lock_guard<mutex> lock(musicMutex);

    closeMusicLocked();

    string openCommand =
        "open \"" + filePath +
        "\" type " + deviceType +
        " alias aliza_music";

    if (!sendMusicCommand(openCommand)) {
        return false;
    }

    musicIsOpen = true;

    string volumeCommand =
        "setaudio aliza_music volume to " +
        to_string(currentMusicVolume * 10);

    sendMusicCommand(volumeCommand);

    string playCommand = "play aliza_music";

    if (loop) {
        playCommand += " repeat";
    }

    if (!sendMusicCommand(playCommand)) {
        closeMusicLocked();
        return false;
    }

    return true;
}

void stopMusic() {
    lock_guard<mutex> lock(musicMutex);
    closeMusicLocked();
}

void pauseMusic() {
    lock_guard<mutex> lock(musicMutex);

    if (musicIsOpen) {
        sendMusicCommand("pause aliza_music");
    }
}

void resumeMusic() {
    lock_guard<mutex> lock(musicMutex);

    if (musicIsOpen) {
        sendMusicCommand("resume aliza_music");
    }
}

void setMusicVolume(int volume) {

    currentMusicVolume = max(0, min(100, volume));

    lock_guard<mutex> lock(musicMutex);

    if (musicIsOpen) {

        string command =
            "setaudio aliza_music volume to " +
            to_string(currentMusicVolume * 10);

        sendMusicCommand(command);
    }
}

// ========================================
// SHUTDOWN
// ========================================

void shutdownAudio() {

    stopMusic();

    vector<SoundTask> remainingTasks;

    {
        lock_guard<mutex> lock(soundTasksMutex);

        remainingTasks.swap(soundTasks);
    }

    for (SoundTask& task : remainingTasks) {

        if (task.worker.joinable()) {
            task.worker.join();
        }
    }
}