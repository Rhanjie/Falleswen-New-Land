#ifndef FALLESWEN_SOUNDMANAGER_H
#define FALLESWEN_SOUNDMANAGER_H

#include "SFML/Audio.hpp"
#include "graphics/ResourceManager.h"

class SoundManager {
public:
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator = (const SoundManager&) = delete;
    static SoundManager &getInstance();

    void playSound(const std::string &id);
    void clearAll();

    static void registerForLua();

private:
    std::vector<sf::Sound*>playingSounds;

    SoundManager() = default;
};

#endif //FALLESWEN_SOUNDMANAGER_H
