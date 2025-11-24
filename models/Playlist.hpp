#pragma once
#include <vector>
#include <string>
#include <iostream>
#include "Song.hpp"

using namespace std;

class Playlist {
private:
    string name;
    vector<Song*> songs;
public:
    Playlist(string n) : name(n) {}
    string getName() { return name; }
    const vector<Song*>& getSongs() const { return songs; }
    void addSong(Song* s) { songs.push_back(s); }
    
    void printSongs() {
        cout << "--- Playlist: " << name << " ---\n";
        for(size_t i=0; i<songs.size(); i++) {
            cout << i+1 << ". " << songs[i]->getDetails() << "\n";
        }
    }
};