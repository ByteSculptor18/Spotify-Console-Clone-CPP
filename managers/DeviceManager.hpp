#pragma once
#include "E:\AAAALLLLL\System_Design\Spotify_Basic\Device\Device.hpp"

class DeviceManager {
    static DeviceManager* instance;
    IAudioOutputDevice* currentDevice = nullptr;
    DeviceManager(){}
public:
    static DeviceManager* getInstance() { if(!instance) instance = new DeviceManager(); return instance; }
    
    void connect(DeviceType type) {
        if(currentDevice) delete currentDevice;
        currentDevice = DeviceFactory::create(type);
        std::cout << ">> Device Connected Successfully.\n";
    }
    
    IAudioOutputDevice* getDevice() {
        if(!currentDevice) throw std::runtime_error("No Device Connected!");
        return currentDevice;
    }
    bool isConnected() { return currentDevice != nullptr; }
};