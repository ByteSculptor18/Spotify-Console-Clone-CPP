#pragma once
// FIX: Ensure this path is correct. 
// Since this file is in 'strategies', '../models' goes up one level to 'Spotify_Basic/models'.
#include "../models/Playlist.hpp" 
#include "../models/Song.hpp"
#include <stack>
#include <vector>
#include <queue>
#include <algorithm> 
#include <random>

// Forward declaration is a safety net, but the include above is required for getSongs()
class Playlist; 

// Abstract Base Class
class PlayStrategy {
protected:
    Playlist* playlist;

public:
    virtual ~PlayStrategy() = default;

    // This is the function the compiler claims is missing.
    // By keeping it inline here, we ensure it's visible.
    virtual void setPlayList(Playlist* pl) {
        this->playlist = pl;
    }

    virtual Song* next() = 0;
    virtual bool hasNext() = 0;
    virtual Song* previous() = 0;
    virtual bool hasPrevious() = 0;

    virtual void addToNext(Song* song) {
        // Default implementation does nothing
    }
};

// --- Derived Classes Below ---

class RandomPlayStrategy : public PlayStrategy {
private:
    std::vector<Song*> remainingSongs;
    std::stack<Song*> history;

public:
    void setPlayList(Playlist* pl) override {
        PlayStrategy::setPlayList(pl);
        if (!pl) return; // Safety check
        remainingSongs = pl->getSongs();
        
        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(remainingSongs.begin(), remainingSongs.end(), g);
        
        while (!history.empty()) history.pop();
    }

    Song* next() override {
        if (!hasNext()) return nullptr;
        Song* nextSong = remainingSongs.back();
        remainingSongs.pop_back();
        history.push(nextSong);
        return nextSong;
    }

    bool hasNext() override {
        return !remainingSongs.empty();
    }

    Song* previous() override {
        if (!hasPrevious()) return nullptr;
        Song* current = history.top(); 
        history.pop();
        remainingSongs.push_back(current); 
        Song* prevSong = history.top();
        return prevSong;
    }

    bool hasPrevious() override {
        return history.size() > 1; 
    }
};

class CustomQueueStrategy : public PlayStrategy {
private:
    std::queue<Song*> nextQueue;
    std::stack<Song*> historyStack;

public:
    void addToNext(Song* song) override {
        nextQueue.push(song);
    }

    Song* next() override {
        if (!hasNext()) return nullptr;
        Song* nextSong = nextQueue.front();
        nextQueue.pop();
        historyStack.push(nextSong);
        return nextSong;
    }

    bool hasNext() override {
        return !nextQueue.empty();
    }

    Song* previous() override {
        if (!hasPrevious()) return nullptr;
        Song* current = historyStack.top();
        historyStack.pop();
        Song* prevSong = historyStack.top();
        return prevSong;
    }

    bool hasPrevious() override {
        return historyStack.size() > 1;
    }
};

class SequentialPlayStrategy : public PlayStrategy {
private:
    int currentIndex = -1;

public:
    Song* next() override {
        if (!hasNext()) return nullptr;
        currentIndex++;
        return playlist->getSongs()[currentIndex];
    }

    bool hasNext() override {
        if (!playlist || playlist->getSongs().empty()) return false;
        return currentIndex < (int)playlist->getSongs().size() - 1;
    }

    Song* previous() override {
        if (!hasPrevious()) return nullptr;
        currentIndex--;
        return playlist->getSongs()[currentIndex];
    }

    bool hasPrevious() override {
        return currentIndex > 0;
    }
};