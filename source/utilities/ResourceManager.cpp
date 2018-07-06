#include "ResourceManager.h"

void ResourceManager::loadAll() {
    //TODO: Loading from json file
    auto axuliaryTexture = new sf::Texture();

    axuliaryTexture->loadFromFile("assets/map/terrain1.png");
    textures["default"] = axuliaryTexture;

    axuliaryTexture->loadFromFile("assets/map/terrain2.png");
    textures["grass1"] = axuliaryTexture;

    Logger::info("All textures are loaded");
}

sf::Texture &ResourceManager::getTexture(std::string id) {
    if (ResourceManager::getInstance().textures.find(id) == ResourceManager::getInstance().textures.end()) {
        Logger::debug("Can not find textures with id: [" + id + "]");

        return *ResourceManager::getInstance().textures["default"]; //default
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
