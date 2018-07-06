#ifndef IZOGAME_RESOURCEMANAGER_H
#define IZOGAME_RESOURCEMANAGER_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "Logger.h"

class ResourceManager {
public:
    static sf::Texture &getTexture(std::string id);

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator = (const ResourceManager&) = delete;

    static ResourceManager &getInstance();

private:
    std::map<std::string, sf::Texture*> textures;

    ResourceManager();
    void loadAll();



};

#endif //IZOGAME_RESOURCEMANAGER_H
