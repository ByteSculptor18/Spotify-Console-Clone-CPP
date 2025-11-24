#include <iostream>
#include <string>
#include <limits> 
#include "E:\AAAALLLLL\System_Design\Spotify_Basic\app\MusicPlayerApp.hpp"
#include "E:\AAAALLLLL\System_Design\Spotify_Basic\strategies\MusicPlayerFacade.hpp" // Use relative path logic

/* g++ main.cpp -o main -lwinmm ; if ($?) { .\main } */

using namespace std;

// STATIC INITIALIZATIONS
DeviceManager* DeviceManager::instance = nullptr;
PlaylistManager* PlaylistManager::instance = nullptr;
StrategyManager* StrategyManager::instance = nullptr;
MusicPlayerFacade* MusicPlayerFacade::instance = nullptr;
MusicPlayerApp* MusicPlayerApp::instance = nullptr;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    MusicPlayerApp* app = MusicPlayerApp::getInstance();
    MusicPlayerFacade* facade = MusicPlayerFacade::getInstance();
    
    int choice = 0;
    string inputName;
    int inputId;

    // Connect default device on start
    facade->connectDevice(DeviceType::BLUETOOTH);

    while (true) {
        cout << "\n========================================\n";
        cout << "   🎧 SPOTIFY CONSOLE - PLAYER MENU   \n";
        cout << "========================================\n";
        cout << "1. Show Library\n";
        cout << "2. Create Playlist\n";
        cout << "3. Add Song to Playlist\n";
        cout << "4. Show Playlists\n";
        cout << "5. Switch Device\n";
        cout << "6. Select Strategy\n";
        cout << "7. Play Playlist (Auto-Loop)\n";
        cout << "8. Play Specific Song (Allows Pause)\n"; 
        cout << "9. PAUSE Music\n"; 
        cout << "10. RESUME Music\n"; 
        cout << "11. STOP Music\n"; 
        cout << "12. Exit\n";
        cout << "----------------------------------------\n";
        cout << "Enter choice: ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input.\n";
            clearInput();
            continue;
        }

        switch (choice) {
            case 1: 
                app->showLibrary(); 
                break;

            case 2:
                cout << "Enter Playlist Name: ";
                clearInput(); 
                getline(cin, inputName);
                if(!inputName.empty()) {
                    app->createPlaylist(inputName);
                    // ✅ FIXED: Added confirmation message back
                    cout << ">> Playlist '" << inputName << "' created successfully.\n";
                } else {
                    cout << ">> Error: Name cannot be empty.\n";
                }
                break;

            case 3:
                app->showPlaylists();
                cout << "Enter Playlist Name to add to: ";
                clearInput(); 
                getline(cin, inputName);
                
                app->showLibrary();
                cout << "Enter Song ID to add: "; 
                cin >> inputId;
                try { 
                    app->addSongToPlaylist(inputName, inputId); 
                    // Note: Success message is printed inside addSongToPlaylist
                } catch(...) {
                    cout << ">> Error: Playlist not found.\n";
                }
                break;

            case 4: 
                app->showPlaylists(); 
                break;

            case 5:
                cout << "1. Bluetooth 2. Headphones 3. Wired: "; cin >> inputId;
                if(inputId==1) facade->connectDevice(DeviceType::BLUETOOTH);
                else if(inputId==2) facade->connectDevice(DeviceType::HEADPHONES);
                else facade->connectDevice(DeviceType::WIRED);
                break;

            case 6:
                cout << "1. Sequential 2. Random 3. Custom: "; cin >> inputId;
                if(inputId==1) facade->setStrategy(PlayStrategyType::SEQUENTIAL);
                else if(inputId==2) facade->setStrategy(PlayStrategyType::RANDOM);
                else facade->setStrategy(PlayStrategyType::CUSTOM_QUEUE);
                break;

            case 7:
                cout << "Playlist to Play: ";
                clearInput(); getline(cin, inputName);
                try { app->play(inputName); } catch(const exception& e) { cout << "Error: " << e.what() << endl; }
                break;
            
            case 8:
                app->showLibrary();
                cout << "Enter Song ID to Play: "; cin >> inputId;
                if(app->getSong(inputId)) {
                    facade->playSingleSong(app->getSong(inputId));
                } else {
                    cout << ">> Invalid Song ID.\n";
                }
                break;

            case 9: facade->pause(); break;
            case 10: facade->resume(); break;
            case 11: facade->stop(); break;

            case 12: return 0;
            default: cout << "Invalid choice.\n";
        }
    }
}