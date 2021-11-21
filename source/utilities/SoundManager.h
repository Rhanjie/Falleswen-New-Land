#ifndef FALLESWEN_SOUNDMANAGER_H
#define FALLESWEN_SOUNDMANAGER_H

#include "ExSound.h"
#include "SFML/System.hpp"
#include "graphics/ResourceManager.h"

class SoundManager {
public:
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator = (const SoundManager&) = delete;

    static ExSound* playSound(const std::string &id, float secondsDelay, sf::Vector2f position, float attenuation);
    static ExSound* playRelativeSound(const std::string &id, float secondsDelay);

    static void loadNewMusic(std::vector<std::string> &titles);
    static void update();
    static void clearAll();

    static void registerForLua();

private:
    std::vector<ExSound*>playingSounds;

    SoundManager() = default;
    static SoundManager &getInstance();

    void checkAmount();

    std::vector<sf::Music*> songs;
    int currentMusicIndex = 0;
};

#endif //FALLESWEN_SOUNDMANAGER_H
