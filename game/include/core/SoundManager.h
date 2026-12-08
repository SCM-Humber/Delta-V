#pragma once
#include <vector>
#include <raylib.h>
#include <string>

using namespace std;

class SoundManager {
public:
    enum Sounds {
        MenuMove,
        MenuSelect,
        MenuDeselect,
        EntityThrust,
        EntityShoot,
        EntityDie
    };

private:
    static constexpr string_view to_string(Sounds s) {
        switch (s) {
            case MenuMove:   return "MenuMove";
            case MenuSelect:   return "MenuSelect";
            case MenuDeselect:   return "MenuDeselect";
            case EntityThrust:   return "EntityThrust";
            case EntityShoot:   return "EntityShoot";
            case EntityDie:   return "EntityDie";
        }
        return "Error";
    }
    vector<Sounds> soundsToLoad;
    vector<pair<Sounds, Sound>> loadedSounds;

public:
    SoundManager() = default;
    SoundManager(const vector<Sounds> &sounds) {
        for (auto& sound: sounds) {
            soundsToLoad.push_back(sound);
        }
    };
    ~SoundManager() {
        unloadSounds();
    }
    // Prevent shallow-copying Raylib Sound handles
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;

    void loadSounds();
    void addSounds(Sounds _sound);
    void addSounds(const vector<Sounds> &_sounds);
    void playSound(Sounds _sound);
    void stopSound(Sounds _sound);
    bool isPlaying(Sounds _sound);
    void unloadSounds();
};