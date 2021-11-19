#include "SoundManager.h"

sf::Sound* SoundManager::playSound(const std::string &id, float secondsDelay, sf::Vector2f position, float attenuation) {
    SoundManager &instance = SoundManager::getInstance();
    auto playingSounds = &instance.playingSounds;

    instance.checkAmount();

    sf::SoundBuffer* buffer = &ResourceManager::getSound(id);
    auto* sound = new DelayedSound();

    sound->init(secondsDelay);

    sound->setBuffer(*buffer);
    sound->setPosition(position.x, 0, position.y);

    sound->setMinDistance(300);
    sound->setAttenuation(attenuation);

    //sound->setVolume(50);

    //TODO: Implement delay
    if (secondsDelay == 0.0f) {
        sound->play();
    }

    //TODO: Implement overridden play method
    else sound->play();

    playingSounds->emplace_back(sound);

    return sound;
}

sf::Sound* SoundManager::playRelativeSound(const std::string &id, float secondsDelay) {
    SoundManager &instance = SoundManager::getInstance();
    auto playingSounds = &instance.playingSounds;

    instance.checkAmount();

    sf::SoundBuffer* buffer = &ResourceManager::getSound(id);
    auto* sound = new sf::Sound();

    sound->setBuffer(*buffer);
    sound->setRelativeToListener(true);

    sound->setVolume(80);

    sound->play();

    playingSounds->emplace_back(sound);

    return sound;
}

void SoundManager::loadNewMusic(std::vector<std::string> &titles) {
    SoundManager &instance = SoundManager::getInstance();

    instance.currentMusicIndex = 0;

    auto &songs = instance.songs;
    int index = instance.currentMusicIndex;

    if (!songs.empty()) {
        songs[index]->stop();
        songs.clear();
    }

    if (titles.empty()) {
        return;
    }

    for (auto& title : titles) {
        sf::Music* song = &ResourceManager::getSong(title);

        songs.emplace_back(song);
    }

    if (!songs.empty()) {
        songs.front()->play();
    }
}

void SoundManager::update() {
    SoundManager &instance = SoundManager::getInstance();
    auto playingSounds = &instance.playingSounds;

    auto &songs = instance.songs;

    auto sound = playingSounds->begin();

    while (sound != playingSounds->end()) {
        if ((*sound)->getStatus() == sf::Sound::Stopped) {
            (*sound)->stop();

            auto tempPointer = *sound;
            sound = playingSounds->erase(sound);

            delete tempPointer;
            Logger::debug("A sound has been deallocated");
        }

        else sound++;

    }

    if (songs.empty()) {
        return;
    }

    if (songs[instance.currentMusicIndex]->getStatus() == sf::SoundSource::Stopped) {
        instance.currentMusicIndex += 1;

        if (instance.currentMusicIndex >= songs.size()) {
            instance.currentMusicIndex = 0;
        }

        songs[instance.currentMusicIndex]->play();
    }
}


void SoundManager::clearAll() {
    SoundManager &instance = SoundManager::getInstance();
    auto playingSounds = &instance.playingSounds;

    for (auto playingSound : *playingSounds) {
        playingSound->stop();

        delete playingSound;
    }

    playingSounds->clear();

    auto &songs = instance.songs;
    if (!songs.empty()) {
        songs.front()->stop();

        songs.clear();
    }

    Logger::debug("All sound have been deallocated successfully");
}

void SoundManager::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<SoundManager>(
            "SoundManager", sol::constructors<>(),
            "getInstance", &SoundManager::getInstance,
            "playSound", &SoundManager::playSound,
            "playRelativeSound", &SoundManager::playRelativeSound,
            "loadNewMusic", &SoundManager::loadNewMusic
    );
}

SoundManager &SoundManager::getInstance() {
    static SoundManager soundManager;

    return soundManager;
}

void SoundManager::checkAmount() {
    if (playingSounds.size() >= 256) {
        playingSounds.front()->stop();

        playingSounds.erase(playingSounds.begin());
    }
}
