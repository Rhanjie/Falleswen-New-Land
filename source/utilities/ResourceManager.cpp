#include "ResourceManager.h"
#include "ConfigParser.h"

void ResourceManager::loadAll() {
    auto auxiliaryTexture = new sf::Texture();
    auxiliaryTexture->loadFromFile("assets/default.png");
    textures["default"] = auxiliaryTexture;

    Logger::debug("Texture [default] loaded!");

    ConfigParser cf("assets/map.asset");
    auto config = cf.get()["map"];

    std::string textureId;
    for (auto &key : config) {
        textureId = key.first;

        auxiliaryTexture = new sf::Texture();
        auxiliaryTexture->loadFromFile(config[textureId]["texture"]);
        textures[textureId] = auxiliaryTexture;

        Logger::debug("Texture [" + textureId + "] loaded!");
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
