#pragma once
#include "../managers/DeviceManager.hpp"
#include "../managers/PlaylistManager.hpp"
#include "../managers/StrategyManager.hpp"
#include <windows.h> 

class MusicPlayerFacade {
    static MusicPlayerFacade* instance;
    PlayStrategy* strategy = nullptr;
    MusicPlayerFacade(){}
public:
    static MusicPlayerFacade* getInstance() { if(!instance) instance = new MusicPlayerFacade(); return instance; }

    void connectDevice(DeviceType type) { DeviceManager::getInstance()->connect(type); }
    
    void setStrategy(PlayStrategyType type) { 
        strategy = StrategyManager::getInstance()->get(type); 
        std::cout << ">> Strategy Updated.\n";
    }

    // NEW: Play a single song without blocking the menu
    void playSingleSong(Song* s) {
        DeviceManager::getInstance()->getDevice()->play(s);
    }

    // NEW: Pause Command
    void pause() {
        DeviceManager::getInstance()->getDevice()->pause();
    }

    // NEW: Resume Command
    void resume() {
        DeviceManager::getInstance()->getDevice()->resume();
    }

    // NEW: Stop Command
    void stop() {
        DeviceManager::getInstance()->getDevice()->stop();
    }

    void playPlaylist(string name) {
        if(!strategy) throw runtime_error("Please select a Strategy first!");
        Playlist* p = PlaylistManager::getInstance()->get(name);
        strategy->setPlaylist(p);
        
        cout << "\n>>> STARTING PLAYLIST: " << name << " (Auto-playing 5s per song) <<<\n";
        while(strategy->hasNext()) {
            Song* s = strategy->next();
            DeviceManager::getInstance()->getDevice()->play(s);
            
            // Loop blocks input for 5 seconds
            Sleep(5000); 
        }
        cout << ">>> END OF PLAYLIST <<<\n";
        stop();
    }

    void addToQueue(Song* s) { strategy->addToNext(s); }
};