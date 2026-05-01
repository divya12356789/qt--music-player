# 🎵 Qt Modular Music Player

A feature-rich desktop music player built using Qt (C++) with a modular architecture.
The application supports advanced playback controls, playlist management, and a dynamic user interface.

---

## ✨ Features

### 🎶 Playback Controls

* Play / Pause / Stop
* Next / Previous track
* Shuffle and Repeat modes

### 🔊 Audio Controls

* Volume control slider
* Smooth playback handling

### 📂 Playlist & Library

* Create and manage playlists
* Song queue management
* Music library support

### 🧠 Smart Features

* Metadata display (song name, artist, etc.)
* Shuffle algorithm for random playback
* Repeat modes (single / all)

### 🖥 UI Features

* Mini player mode
* Maximize / Minimize functionality
* Clean and responsive Qt GUI

---

## 🏗️ Architecture (Modular Design)

The project follows a modular design approach:

* **UI Module (MainWindow)** → Handles user interaction and display
* **Playback Controller** → Manages audio operations (play, pause, next)
* **Playlist Manager** → Handles queue, playlists, and library
* **Metadata Handler** → Extracts and displays song information

---

## 🛠 Tech Stack

* C++
* Qt Framework (Qt Widgets)
* CMake

---

## ▶️ How to Run

1. Open the project in Qt Creator
2. Load `CMakeLists.txt`
3. Configure the kit
4. Build and run

---

## 📌 Project Structure

* `main.cpp` → Application entry point
* `mainwindow.cpp/h` → Core UI and logic
* `CMakeLists.txt` → Build configuration

---

## 🚀 Future Improvements

* Equalizer integration
* Online streaming support
* Dark mode UI
* Database for large music libraries


## 🎯 Key Learning Outcomes

* Implemented modular architecture in a desktop application
* Learned Qt framework for GUI development
* Managed real-time user interactions and event handling
* Designed a scalable music player system
