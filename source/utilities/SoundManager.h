#ifndef FALLESWEN_SOUNDMANAGER_H
#define FALLESWEN_SOUNDMANAGER_H

#include "SFML/Audio.hpp"
#include "SFML/System.hpp"
#include "graphics/ResourceManager.h"

class SoundManager {
public:
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator = (const SoundManager&) = delete;
    static SoundManager &getInstance();

    static void playSound(const std::string &id, float secondsDelay, sf::Vector2f position, float attenuation);
    void clearAll();

    static void registerForLua();

private:
    std::vector<sf::Sound*>playingSounds;

    SoundManager() = default;
};

#endif //FALLESWEN_SOUNDMANAGER_H
