#include "SoundManager.h"

void SoundManager::playSound(const std::string &id) {
    if (playingSounds.size() >= 256) {
        playingSounds.front()->stop();

        playingSounds.erase(playingSounds.begin());
    }

    sf::SoundBuffer* buffer = &ResourceManager::getSound(id);
    sf::Sound* sound = new sf::Sound();
    sound->setBuffer(*buffer);

    sound->play();

    playingSounds.emplace_back(sound);
}

void SoundManager::clearAll() {
    for (auto playingSound : playingSounds) {
        playingSound->stop();
    }

    playingSounds.clear();
}

void SoundManager::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<SoundManager>(
            "SoundManager", sol::constructors<>(),
            "getInstance", &SoundManager::getInstance,
            "playSound", &SoundManager::playSound
    );
}

SoundManager &SoundManager::getInstance() {
    static SoundManager soundManager;

    return soundManager;
}