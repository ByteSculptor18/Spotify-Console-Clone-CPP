#pragma once
#include <string>
using namespace std;

class Song {
private:
    string title;
    string artist;
    string filePath; // New: Stores location of the mp3 file

public:
    Song(string t, string a, string path) : title(t), artist(a), filePath(path) {}
    
    string getTitle() const { return title; }
    string getPath() const { return filePath; }
    string getDetails() const { return title + " - " + artist; }
};