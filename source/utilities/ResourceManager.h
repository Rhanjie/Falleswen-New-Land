#ifndef IZOGAME_RESOURCEMANAGER_H
#define IZOGAME_RESOURCEMANAGER_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "Logger.h"
#include "ExTexture.h"

/*class Animation: public sf::Sprite {
    int width = 0;
    int height = 0;

    void setAnimation() {

    }
    void play() {

    }
};*/

class ResourceManager {
public:
    static ExTexture &getTexture(std::string id);
    static std::string &getAttribute(const std::string &id, const std::string &attr);

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator = (const ResourceManager&) = delete;

    static ResourceManager &getInstance();

private:
    std::map<std::string, ExTexture*> textures;
    std::map<std::string, std::map<std::string, std::string>> attributes;

    ResourceManager();
    void loadAll();

};

#endif //IZOGAME_RESOURCEMANAGER_H
