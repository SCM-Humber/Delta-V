#include <core/SoundManager.h>

void SoundManager::loadSounds() {
    for (auto& sound : soundsToLoad) {
        string filename = "game/assets/snd/" + string(to_string(sound)) + ".mp3";
        loadedSounds.emplace_back(sound, LoadSound(filename.c_str()));
    }
    soundsToLoad.clear();
};
void SoundManager::addSounds(Sounds _sound) {
    soundsToLoad.push_back(_sound);
};
void SoundManager::addSounds(const vector<Sounds> &_sounds) {
    for (auto& sound: _sounds) {
        soundsToLoad.push_back(sound);
    }
};
void SoundManager::playSound(Sounds _sound) {
    for (auto& sound : loadedSounds) {
        if (sound.first == _sound) {
            if (IsSoundValid(sound.second)){
                if (IsSoundPlaying(sound.second)) {
                    StopSound(sound.second);
                }
                PlaySound(sound.second);
            }
        }
    }
};
void SoundManager::stopSound(Sounds _sound) {
    for (auto& sound : loadedSounds) {
        if (sound.first == _sound) {
            if (IsSoundValid(sound.second)){
                if (IsSoundPlaying(sound.second)) {
                    StopSound(sound.second);
                }
            }
        }
    }
};
bool SoundManager::isPlaying(Sounds _sound) {
    for (auto& sound : loadedSounds) {
        if (sound.first == _sound) {
            if (IsSoundValid(sound.second)){
                if (IsSoundPlaying(sound.second)) {
                    return true;
                }
            }
        }
    }
    return false;
}
void SoundManager::unloadSounds() {
    if (!IsAudioDeviceReady()) return;

    for (auto& sound : loadedSounds) {
        if (IsSoundValid(sound.second)) {
            UnloadSound(sound.second);
        }
    }
    loadedSounds.clear();
};