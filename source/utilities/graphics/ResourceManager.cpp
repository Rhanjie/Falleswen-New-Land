#include "ResourceManager.h"
#include "../ConfigParser.h"
#include "../../maps/Map.h"

void ResourceManager::loadAll() {
    auto auxiliaryTexture = new ExTexture();
    auxiliaryTexture->loadFromFile("assets/default.png");
    textures["default"] = auxiliaryTexture;
    //attributes["default"] = std::map<std::string, std::string> ("default", "");

    Logger::debug("Texture [default] loaded!");


    script.open_libraries(sol::lib::base);
    script.script_file("assets/tiles.lua");
    script.script_file("assets/plants.lua");
    script.script_file("assets/buildings.lua");
    script.script_file("assets/gui.lua");

    std::string files[4] = {"tiles", "plants", "buildings", "gui"};

    for (int i = 0; i < 4; i++) { //!files[i].empty()
        sol::table table = script[files[i]];

        std::string textureId;
        for (const auto &key_value_pair : table) {
            sol::object rawKey = key_value_pair.first;
            textureId = rawKey.as<std::string>();

            /*sol::table conf_table;
            if (script[files[i]][textureId] != sol::nil)
                conf_table = script[files[i]][textureId];*/

            /*for (const auto& key_value_pair : conf_table ) {
                sol::object rawValue = key_value_pair.first; //sol::object

                std::string value;
                if (rawValue != sol::nil) {
                    value = rawValue.as<std::string>();

                    //std::cout << "Key: " << key << " Value: " << value << std::endl;
                }
            }*/

            if (script[files[i]][textureId]["texture"] != sol::nil) {
                auxiliaryTexture = new ExTexture();
                auxiliaryTexture->loadFromFile(script[files[i]][textureId]["texture"]);
                auxiliaryTexture->init();

                std::string type = "single";
                if (script[files[i]][textureId]["texture_type"] != sol::nil)
                    type = script[files[i]][textureId]["texture_type"];

                if (type == "multi" || type == "animation") {
                    unsigned int rows = 1;
                    unsigned int cols = 1;

                    if (script[files[i]][textureId]["rows"] != sol::nil)
                        rows = script[files[i]][textureId]["rows"];

                    if (script[files[i]][textureId]["maxColumns"] != sol::nil)
                        cols = script[files[i]][textureId]["maxColumns"];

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
        }
    }


    /*for (auto &key : config) {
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

        attributes[textureId] = config[textureId];
        if (config[textureId]["use_config"] == "true") {
            attributes[textureId].merge(attr[textureId]);
        }
    }*/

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
