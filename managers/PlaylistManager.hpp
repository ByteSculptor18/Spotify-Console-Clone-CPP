#pragma once
#include "../models/Playlist.hpp"
#include <map>

class PlaylistManager {
    static PlaylistManager* instance;
    map<string, Playlist*> playlists;
    PlaylistManager(){}
public:
    static PlaylistManager* getInstance() { if(!instance) instance = new PlaylistManager(); return instance; }
    
    void create(string name) { playlists[name] = new Playlist(name); }
    Playlist* get(string name) {
        if(playlists.find(name) == playlists.end()) throw runtime_error("Playlist not found!");
        return playlists[name];
    }
    map<string, Playlist*> getAll() { return playlists; }
};