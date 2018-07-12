#include "ResourceManager.h"
#include "ConfigParser.h"

void ResourceManager::loadAll() {
    auto auxiliaryTexture = new sf::Texture();
    auxiliaryTexture->loadFromFile("assets/default.png");
    textures["default"] = auxiliaryTexture;
    //attributes["default"] = std::map<std::string, std::string> ("default", "");

    Logger::debug("Texture [default] loaded!");

    // Terrain assets
    ConfigParser cf("assets/map.asset");
    auto config = cf.get()["map"];

    // Plants assets
    cf.load("assets/plants.asset");
    config.merge(cf.get()["plants"]);

    // Additional attributes
    auto attr = cf.get()["plants_config"];

    std::string textureId;
    for (auto &key : config) {
        textureId = key.first;

        if (config[textureId]["texture"] != "") {
            auxiliaryTexture = new sf::Texture();
            auxiliaryTexture->loadFromFile(config[textureId]["texture"]);
            textures[textureId] = auxiliaryTexture;
            Logger::debug("Texture [" + textureId + "] loaded!");
        }
        attributes[textureId] = config[textureId];
        if (config[textureId]["use_config"] == "true") {
            attributes[textureId].merge(attr[textureId]);
        }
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

std::string &ResourceManager::getAttribute(const std::string &id, const std::string &attr) {
    if (ResourceManager::getInstance().attributes.find(id) == ResourceManager::getInstance().attributes.end() ||
        ResourceManager::getInstance().attributes[id].find(attr) ==
        ResourceManager::getInstance().attributes[id].end()) {
        //Logger::warning("Cannot find attribute " + attr + " for " + id + " resource");
        return ResourceManager::getInstance().attributes["default"]["default"];
    }
    return ResourceManager::getInstance().attributes[id][attr];
}

ResourceManager &ResourceManager::getInstance() {
    static ResourceManager resourceManager;
    return resourceManager;
}

ResourceManager::ResourceManager() {
    this->loadAll();
}
