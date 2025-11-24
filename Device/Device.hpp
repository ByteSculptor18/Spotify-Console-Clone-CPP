#pragma once
#include <iostream>
#include <windows.h> // Required for keybd_event
#include <mmsystem.h>
#include <fstream>
#include <string>
#include <shellapi.h> 
#include "../models/Song.hpp"
#include "../enums/DeviceType.hpp"

// Interface
class IAudioOutputDevice {
public:
    virtual void play(Song* s) = 0;
    virtual void stop() = 0;
    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual ~IAudioOutputDevice() = default;
};

// ---------------------------------------------------------
// 🔧 UTILITIES
// ---------------------------------------------------------

std::string getAbsolute(const std::string& relativePath) {
    char fullPath[MAX_PATH];
    if (_fullpath(fullPath, relativePath.c_str(), MAX_PATH) != NULL) {
        return std::string(fullPath);
    }
    return relativePath;
}

// ✅ NEW HELPER: Simulates pressing a physical Media Key
void hitMediaKey(BYTE key) {
    // Simulate a key press
    keybd_event(key, 0, 0, 0);
    // Simulate a key release
    keybd_event(key, 0, KEYEVENTF_KEYUP, 0);
}

// ---------------------------------------------------------
// 🎵 ROBUST PLAYER
// ---------------------------------------------------------
void playAudioFile(std::string deviceName, Song* s) {
    // 1. Force Close Internal Players
    mciSendStringA("close all", NULL, 0, 0);

    // 2. Resolve Path
    std::string absPath = getAbsolute(s->getPath());
    std::string dirPath = absPath.substr(0, absPath.find_last_of("\\/"));
    std::string fileName = absPath.substr(absPath.find_last_of("\\/") + 1);

    // 3. Change Directory for MCI
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, originalDir);
    SetCurrentDirectoryA(dirPath.c_str());

    std::cout << " [" << deviceName << "] 🎵 Loading: " << fileName << "..." << std::endl;

    // 4. Try Console Player
    std::string cmd = "open \"" + fileName + "\" type mpegvideo alias mySong";
    MCIERROR err = mciSendStringA(cmd.c_str(), NULL, 0, 0);

    SetCurrentDirectoryA(originalDir);

    // 5. FAILURE -> LAUNCH EXTERNAL PLAYER
    if (err != 0) {
        std::cout << "   ⚠️ [Internal Player Failed] Opening Windows Media Player...\n";
        // Launch external player minimized (Background)
        ShellExecuteA(NULL, "open", absPath.c_str(), NULL, NULL, SW_SHOWMINIMIZED);
        return;
    }

    // 6. SUCCESS -> Play Internally
    mciSendStringA("play mySong", NULL, 0, 0);
    std::cout << "   ✅ Playing inside Console!\n";
}

// ---------------------------------------------------------

class BluetoothSpeaker : public IAudioOutputDevice {
public:
    void stop() override { 
        // Try stopping both internal and external
        mciSendStringA("close all", NULL, 0, 0); 
        hitMediaKey(VK_MEDIA_STOP); 
    }

    void pause() override { 
        // VK_MEDIA_PLAY_PAUSE toggles the external player
        hitMediaKey(VK_MEDIA_PLAY_PAUSE); 
        std::cout << "   [Bluetooth] ⏯ Toggled Pause/Play (External).\n";
    }

    void resume() override { 
        // Same key typically resumes
        hitMediaKey(VK_MEDIA_PLAY_PAUSE); 
        std::cout << "   [Bluetooth] ▶ Toggled Pause/Play (External).\n";
    }

    void play(Song* s) override { playAudioFile("Bluetooth", s); }
};

class Headphones : public IAudioOutputDevice {
public:
    void stop() override { mciSendStringA("close all", NULL, 0, 0); hitMediaKey(VK_MEDIA_STOP); }
    
    void pause() override { 
        hitMediaKey(VK_MEDIA_PLAY_PAUSE); 
        std::cout << "   [Headphones] ⏯ Toggled Pause/Play.\n";
    }

    void resume() override { 
        hitMediaKey(VK_MEDIA_PLAY_PAUSE); 
        std::cout << "   [Headphones] ▶ Toggled Pause/Play.\n";
    }

    void play(Song* s) override { playAudioFile("Headphones", s); }
};

class WiredSpeaker : public IAudioOutputDevice {
public:
    void stop() override { mciSendStringA("close all", NULL, 0, 0); hitMediaKey(VK_MEDIA_STOP); }
    
    void pause() override { 
        hitMediaKey(VK_MEDIA_PLAY_PAUSE); 
        std::cout << "   [Wired] ⏯ Toggled Pause/Play.\n";
    }

    void resume() override { 
        hitMediaKey(VK_MEDIA_PLAY_PAUSE); 
        std::cout << "   [Wired] ▶ Toggled Pause/Play.\n";
    }

    void play(Song* s) override { playAudioFile("Wired Aux", s); }
};

class DeviceFactory {
public:
    static IAudioOutputDevice* create(DeviceType type) {
        if (type == DeviceType::BLUETOOTH) return new BluetoothSpeaker();
        if (type == DeviceType::WIRED) return new WiredSpeaker();
        return new Headphones();
    }
};