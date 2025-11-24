#pragma once
#include "../models/Playlist.hpp"
#include <algorithm>
#include <random>
#include <stack>
#include <queue>

class PlayStrategy {
protected:
    Playlist* playlist;
public:
    virtual void setPlaylist(Playlist* p) { playlist = p; }
    virtual Song* next() = 0;
    virtual bool hasNext() = 0;
    virtual void addToNext(Song* s) {} 
    virtual ~PlayStrategy() = default;
};

class SequentialStrategy : public PlayStrategy {
    int index = -1;
public:
    void setPlaylist(Playlist* p) override { PlayStrategy::setPlaylist(p); index = -1; }
    bool hasNext() override { return playlist && index < (int)playlist->getSongs().size() - 1; }
    Song* next() override { return playlist->getSongs()[++index]; }
};

class RandomStrategy : public PlayStrategy {
    vector<Song*> shuffled;
public:
    void setPlaylist(Playlist* p) override { 
        PlayStrategy::setPlaylist(p); 
        shuffled = p->getSongs();
        std::shuffle(shuffled.begin(), shuffled.end(), std::mt19937{std::random_device{}()});
    }
    bool hasNext() override { return !shuffled.empty(); }
    Song* next() override { 
        Song* s = shuffled.back(); shuffled.pop_back(); return s; 
    }
};

class CustomQueueStrategy : public PlayStrategy {
    queue<Song*> q;
public:
    void addToNext(Song* s) override { q.push(s); cout << ">> Added to Queue: " << s->getTitle() << endl; }
    bool hasNext() override { return !q.empty(); }
    Song* next() override { 
        Song* s = q.front(); q.pop(); return s; 
    }
};