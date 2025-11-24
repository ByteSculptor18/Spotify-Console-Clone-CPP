#pragma once
#include "MusicPlayerFacade.hpp"
#include "../models/Song.hpp"
#include <vector>
#include <string>
#include <iostream>
#include <algorithm> // for std::find_if

using namespace std;

class MusicPlayerApplication {
private:
    static MusicPlayerApplication* instance;
    MusicPlayerFacade* musicPlayerFacade;
    vector<Song*> allSongsLibrary; // The "Database" of all songs

    MusicPlayerApplication() {
        musicPlayerFacade = MusicPlayerFacade::getInstance();
    }

public:
    static MusicPlayerApplication* getInstance() {
        if (!instance) {
            instance = new MusicPlayerApplication();
        }
        return instance;
    }

    // --- Library Management ---
    void createSongInLibrary(string title, string artist, string path) {
        Song* newSong = new Song(title, artist, path);
        allSongsLibrary.push_back(newSong);
    }

    Song* getSongFromLibrary(string title) {
        for (Song* song : allSongsLibrary) {
            if (song->getTitle() == title) return song;
        }
        throw runtime_error("Song not found in library: " + title);
    }

    // --- Facade Wrappers ---
    void createPlaylist(string name) {
        // We interact directly with managers via Facade or Managers for creation
        PlaylistManager::getInstance()->createPlaylist(name);
    }

    void addSongToPlaylist(string playlistName, string songTitle) {
        Song* song = getSongFromLibrary(songTitle);
        PlaylistManager::getInstance()->addSongToPlaylist(playlistName, song);
    }

    void connectAudioDevice(DeviceType type) {
        musicPlayerFacade->connectDevice(type);
    }

    void playSingleSong(string title) {
        Song* song = getSongFromLibrary(title);
        musicPlayerFacade->playSong(song);
    }

    void pauseCurrentSong(string title) {
        Song* song = getSongFromLibrary(title);
        musicPlayerFacade->pauseSong(song);
    }

    // --- Strategy Wrappers ---
    void selectPlayStrategy(PlayStrategyType type) {
        musicPlayerFacade->setPlayStrategy(type);
    }

    void loadPlaylist(string playlistName) {
        musicPlayerFacade->loadPlaylist(playlistName);
    }

    void playAllTracksInPlaylist() {
        musicPlayerFacade->playAllTracks();
    }

    void queueSongNext(string songTitle) {
        Song* song = getSongFromLibrary(songTitle);
        musicPlayerFacade->enqueueNext(song);
    }

    void playPreviousTrackInPlaylist() {
        musicPlayerFacade->playPreviousTrack();
    }
};