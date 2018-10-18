#include "ResourceManager.h"
#include "../ConfigParser.h"
#include "../../maps/Map.h"

void ResourceManager::loadAll() {
    auto auxiliaryTexture = new ExTexture();
    auxiliaryTexture->loadFromFile("assets/default.png");
    textures["default"] = auxiliaryTexture;
    Logger::debug("Texture [default] loaded!");

    auxiliaryTexture = new ExTexture();
    auxiliaryTexture->loadFromFile("assets/delete.png");
    textures["delete"] = auxiliaryTexture;
    Logger::debug("Texture [delete] loaded!");

    //attributes["default"] = std::map<std::string, std::string> ("default", "");

    // Terrain assets
    ConfigParser cf("assets/map.asset");
    auto config = cf.get()["map"];

    // Plants assets
    cf.load("assets/plants.asset");
    config.merge(cf.get()["plants"]);

    // buildings assets
    cf.load("assets/buildings.asset");
    config.merge(cf.get()["buildings"]);

    // gui assets
    cf.load("assets/gui.asset");
    config.merge(cf.get()["gui"]);

    // Additional attributes
    auto attr = cf.get()["plants_config"];
    attr.merge(cf.get()["buildings_config"]);
    attr.merge(cf.get()["animals_config"]);

    std::string textureId;
    for (auto &key : config) {
        textureId = key.first;

        if (config[textureId]["texture"] != "") {
            auxiliaryTexture = new ExTexture();
            auxiliaryTexture->loadFromFile(config[textureId]["texture"]);
            auxiliaryTexture->init();

            std::string type = config[textureId]["texture_type"];
            if (type == "multi" || type == "animation") {
                //TODO: Serve std::stoi exceptions
                unsigned int rows = std::stoi(config[textureId]["rows"]);
                unsigned int cols = std::stoi(config[textureId]["max_columns"]);

                unsigned int wFrame = auxiliaryTexture->getSize().x / cols;
                unsigned int hFrame = auxiliaryTexture->getSize().y / rows;

                auxiliaryTexture->createMultiTexture(type, rows, cols, wFrame, hFrame);

                multiSprite[textureId] = new ManySprites(*auxiliaryTexture);
                Logger::debug("Multi texture [" + textureId + "] loaded!");
            }

            textures[textureId] = auxiliaryTexture;
            Logger::debug("Texture [" + textureId + "] loaded!");

            if (type == "animation") {
                syncAnimations[textureId] = new Animation(*textures[textureId], sf::seconds(0.8));

                Logger::debug("SyncAnimation [" + textureId + "] loaded!");
            }
        }

        if (config[textureId]["shadow_texture"] != "") {
            auxiliaryTexture = new ExTexture();
            auxiliaryTexture->loadFromFile(config[textureId]["shadow_texture"]);
            auxiliaryTexture->init();
            textures[textureId + "_shadow"] = auxiliaryTexture;
            Logger::debug("Texture [" + textureId + "_shadow] loaded!");
        }

        attributes[textureId] = config[textureId];
        if (config[textureId]["use_config"] == "true") {
            attributes[textureId].merge(attr[textureId]);
        }
    }

    Logger::info("All textures are loaded");
}

ExTexture &ResourceManager::getTexture(std::string id) {
    if (ResourceManager::getInstance().textures.find(id) == ResourceManager::getInstance().textures.end()) {
        Logger::warning("Cannot find texture with id: [" + id + "]");

        return *ResourceManager::getInstance().textures["default"];
    }

    return *ResourceManager::getInstance().textures[id];
}

ManySprites &ResourceManager::getMultiSprite(std::string id) {
    if (ResourceManager::getInstance().multiSprite.find(id) == ResourceManager::getInstance().multiSprite.end()) {
        Logger::warning("Cannot find multi sprite with id: [" + id + "]");

        return *new ManySprites(*ResourceManager::getInstance().textures["default"]);
    }

    return *ResourceManager::getInstance().multiSprite[id];
}

Animation& ResourceManager::getSyncAnimation(std::string id) {
    if (ResourceManager::getInstance().syncAnimations.find(id) == ResourceManager::getInstance().syncAnimations.end()) {
        Logger::warning("Cannot find synchronized animation with id: [" + id + "]");

        return *new Animation(*ResourceManager::getInstance().textures["default"], sf::seconds(1));
    }

    return *ResourceManager::getInstance().syncAnimations[id];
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
