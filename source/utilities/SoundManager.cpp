#include "SoundManager.h"

void SoundManager::playSound(const std::string &id, float secondsDelay, sf::Vector2f position, float attenuation) {
    SoundManager &instance = SoundManager::getInstance();

    if (instance.playingSounds.size() >= 256) {
        instance.playingSounds.front()->stop();

        instance.playingSounds.erase(instance.playingSounds.begin());
    }

    sf::SoundBuffer* buffer = &ResourceManager::getSound(id);
    sf::Sound* sound = new sf::Sound();
    sound->setBuffer(*buffer);
    //sound->setPlayingOffset(sf::seconds(secondsDelay));
    sound->setPosition(position.x, 0, position.y);
    sound->setMinDistance(300);
    sound->setAttenuation(attenuation);
    //sound->setPitch(1.5);
    sound->setLoop(true);

    sound->play();

    instance.playingSounds.emplace_back(sound);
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