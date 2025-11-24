# 🎵 C++ Console Spotify Clone

A fully interactive, console-based music player application built to demonstrate advanced **System Design** and **Object-Oriented Programming** principles in C++. 

This project goes beyond simple playback; it engineers a scalable architecture using industry-standard Design Patterns.

## 🚀 Key Features
* **Interactive CLI:** A robust menu system to manage libraries, playlists, and playback.
* **Real Audio Playback:** Integrates with the Windows Multimedia API (`winmm.lib`) to play MP3s.
* **Smart Fallback:** Plays audio internally via MCI; falls back to the default System Player if encoding is too complex.
* **Playback Strategies:** Switch dynamically between **Sequential**, **Random (Shuffle)**, and **Custom Queue** modes.
* **Device Management:** Simulates connecting to Bluetooth, Headphones, or Wired AUX.
* **Media Controls:** Supports Play, Pause, and Resume (simulating global media keys).

## 🏗️ System Design & Patterns Used
This project is an implementation of Low-Level Design (LLD) concepts:

| Design Pattern | Usage in Project |
| :--- | :--- |
| **Facade Pattern** | `MusicPlayerFacade` acts as a simple interface for the Client (Main App) to talk to complex subsystems (Audio Engine, Playlist Manager). |
| **Strategy Pattern** | `PlayStrategy` allows dynamic switching of algorithms (Sequential vs. Random vs. Custom Queue) at runtime. |
| **Singleton Pattern** | Ensures only one instance of `DeviceManager`, `PlaylistManager`, and `StrategyManager` exists. |
| **Factory Pattern** | `DeviceFactory` creates specific audio device objects (Bluetooth, Headphones) based on user input. |
| **Adapter Pattern** | (Conceptual) Used to adapt different audio outputs to a common `IAudioOutputDevice` interface. |

## 🛠️ Tech Stack
* **Language:** C++ (Standard 17/20 recommended)
* **Audio API:** Windows Multimedia API (`mmsystem.h`, `winmm.lib`)
* **Platform:** Windows (Required for Audio Drivers)
* **Compiler:** MinGW (g++) / MSVC

## 📂 Project Structure
```text
Spotify_Interactive/
├── app/                # Client-side application logic
├── core/               # Core systems (Facade, Engines)
├── device/             # Audio hardware interfaces (MCI/ShellExecute)
├── enums/              # Enumerations (DeviceType, StrategyType)
├── managers/           # Singletons for state management
├── models/             # Data entities (Song, Playlist)
├── strategies/         # Algorithms for playback order
├── music/              # Folder containing .mp3 files
└── main.cpp            # Entry point