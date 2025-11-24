#pragma once
// FIX: Add "../" to go up one level to find the strategies folder
#include "../strategies/MusicPlayerFacade.hpp"
#include "../models/Song.hpp"
#include <vector>

class MusicPlayerApp {
    static MusicPlayerApp* instance;
    vector<Song*> library;

    MusicPlayerApp() {
        // ========================================================
        // 🎵 YOUR SONGS
        // ========================================================
        library.push_back(new Song("Baaki Sab First Class Hai", "Arijit Singh", "music/Baaki_Sab_First_Class_Hai.mp3"));
        library.push_back(new Song("Believer", "Imagine Dragons", "music/believer.mp3"));
        library.push_back(new Song("Bondhu Chol", "Zubeen Garg", "music/Bondhu_Chol.mp3"));
        library.push_back(new Song("Ekbar Bol", "Bengali Artist", "music/Ekbar_Bol.mp3"));
        library.push_back(new Song("Kesariya", "Arijit Singh", "music/kesariya.mp3"));
        library.push_back(new Song("Senorita", "Shawn Mendes", "music/Senorita.mp3"));
        library.push_back(new Song("Shape of You", "Ed Sheeran", "music/shape_of_you.mp3"));
        library.push_back(new Song("Starboy", "The Weeknd", "music/starboy.mp3"));
        library.push_back(new Song("Tum Hi Ho", "Arijit Singh", "music/tum_hi_ho.mp3"));
        library.push_back(new Song("Yeh Duniya Jaala Denge", "Anu Malik", "music/Yeh_Duniya_Jaala_Denge.mp3"));
    }

public:
    static MusicPlayerApp* getInstance() { if(!instance) instance = new MusicPlayerApp(); return instance; }

    void createPlaylist(string name) { PlaylistManager::getInstance()->create(name); }
    
    void addSongToPlaylist(string plName, int songIdx) {
        if(songIdx < 1 || songIdx > library.size()) {
            cout << ">> Invalid Song ID!\n";
            return;
        }
        PlaylistManager::getInstance()->get(plName)->addSong(library[songIdx-1]);
        cout << ">> Added " << library[songIdx-1]->getTitle() << " to " << plName << endl;
    }

    void showLibrary() {
        cout << "\n--- GLOBAL LIBRARY (Available MP3s) ---\n";
        for(size_t i=0; i<library.size(); i++) cout << i+1 << ". " << library[i]->getDetails() << endl;
    }

    void showPlaylists() {
        cout << "\n--- YOUR PLAYLISTS ---\n";
        auto all = PlaylistManager::getInstance()->getAll();
        if(all.empty()) cout << "(No Playlists created yet)\n";
        for(auto const& [name, pl] : all) cout << "- " << name << endl;
    }
    
    Song* getSong(int idx) { 
        if(idx < 1 || idx > library.size()) return nullptr;
        return library[idx-1]; 
    }
    
    void play(string plName) { MusicPlayerFacade::getInstance()->playPlaylist(plName); }
};