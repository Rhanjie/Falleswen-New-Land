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
        for (const auto &pair : table) {
            sol::object rawKey = pair.first;
            textureId = rawKey.as<std::string>();

            sol::table argsTable;
            if (script[files[i]][textureId] != sol::nil)
                argsTable = script[files[i]][textureId];

            for (const auto& rawPair : argsTable) {
                sol::object rawArg = rawPair.first;
                sol::object rawValue = rawPair.second;

                if (rawValue != sol::nil)
                    attributes[textureId].insert(std::make_pair(rawArg.as<std::string>(), rawValue));
            }

            if (script[files[i]][textureId]["texture"] != sol::nil) {
                auxiliaryTexture = new ExTexture();
                auxiliaryTexture->loadFromFile(script[files[i]][textureId]["texture"]);
                auxiliaryTexture->init();

                std::string type = "single";
                if (script[files[i]][textureId]["textureType"] != sol::nil)
                    type = script[files[i]][textureId]["textureType"];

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

                //TODO: Finish loading animations from lua file
                if (type == "animation") {
                    if (script[files[i]][textureId]["synchronizedAnim"] != sol::nil) {
                        if ((std::string) script[files[i]][textureId]["synchronizedAnim"] == "true") {
                            float frameTime = 1;

                            if (script[files[i]][textureId]["animations"] != sol::nil) {
                                sol::table animations = script[files[i]][textureId]["animations"];
                                bool first = false;
                                for (const auto &rawPair : animations) {
                                    if (first == false) {
                                        syncAnimations[textureId] = new Animation(*textures[textureId], 2, sf::seconds(frameTime));

                                        first = true;
                                        continue;
                                    }

                                    std::string animName11;
                                    std::string animName22;
                                    int row = 1;
                                    int columns = 1;

                                    sol::object rawKey11 = pair.first;
                                    animName11 = rawKey11.as<std::string>();

                                    sol::object rawKey22 = pair.second;
                                    animName22 = rawKey22.as<std::string>();

                                    std::cout << "Dodaje nowa animacje: " << animName11 << " ... " << animName22 << std::endl;

                                    if (rawKey11 != sol::nil) {
                                        syncAnimations[textureId]->add(animName11, 1, 2, sf::seconds(1));
                                    }


                                }
                            }

                            //if (script[files[i]][textureId]["synchronizedAnim"])



                            Logger::debug("SyncAnimation [" + textureId + "] loaded!");
                        }
                    }
                }
            }
        }
    }

    /*attributes[textureId] = config[textureId];
    if (config[textureId]["use_config"] == "true") {
        attributes[textureId].merge(attr[textureId]);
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

        return *new Animation(*ResourceManager::getInstance().textures["default"], 1, sf::seconds(1));
    }

    return *ResourceManager::getInstance().syncAnimations[id];
}

/*std::string &ResourceManager::getAttribute(const std::string &id, const std::string &attr) {
    if (ResourceManager::getInstance().attributes.find(id) == ResourceManager::getInstance().attributes.end() ||
        ResourceManager::getInstance().attributes[id].find(attr) ==
        ResourceManager::getInstance().attributes[id].end()) {
        //Logger::warning("Cannot find attribute " + attr + " for " + id + " resource");
        return ResourceManager::getInstance().attributes["default"]["default"].as<std::string>();
    }
    return ResourceManager::getInstance().attributes[id][attr].as<std::string>();
}*/

sol::object &ResourceManager::getRawAttribute(const std::string &id, const std::string &attr) {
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
