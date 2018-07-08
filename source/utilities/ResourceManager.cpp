#include "ResourceManager.h"

void ResourceManager::loadAll() {
    //TODO: Loading textures info from json file
    auto auxiliaryTexture = new sf::Texture();
    std::string texturesList[] = {
            "terrain1",
            "terrain2",
            "terrain3",
            "terrain4",
    };

    auxiliaryTexture->loadFromFile("assets/default.png");

    textures["default"] = auxiliaryTexture;
    Logger::debug("Texture [default] loaded!");

    for(auto &textureID : texturesList) {
        auxiliaryTexture = new sf::Texture();
        auxiliaryTexture->loadFromFile("./assets/map/" + textureID + ".png");

        textures[textureID] = auxiliaryTexture;
        Logger::debug("Texture [" + textureID + "] loaded!");
    }

    Logger::info("All textures are loaded");
}

sf::Texture &ResourceManager::getTexture(std::string id) {
    if (ResourceManager::getInstance().textures.find(id) == ResourceManager::getInstance().textures.end()) {
        Logger::warning("Cannot find textures with id: [" + id + "]");

        return *ResourceManager::getInstance().textures["default"];
    }

    return *ResourceManager::getInstance().textures[id];
}

ResourceManager &ResourceManager::getInstance() {
    static ResourceManager resourceManager;

    return resourceManager;
}

ResourceManager::ResourceManager() {
    this->loadAll();
}
