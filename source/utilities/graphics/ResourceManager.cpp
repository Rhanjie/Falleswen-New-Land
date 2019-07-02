#include "ResourceManager.h"
#include "../ConfigParser.h"
#include "../../maps/Map.h"
#include "Animation.h"
#include <string>

namespace fs = std::experimental::filesystem;

void ResourceManager::loadAll() {
    auto auxiliaryTexture = new ExTexture();
    auxiliaryTexture->loadFromFile("assets/default.png");
    textures["default"] = auxiliaryTexture;
    Logger::debug("Texture [default] loaded!");

    auxiliaryTexture = new ExTexture();
    auxiliaryTexture->loadFromFile("assets/delete.png");
    textures["delete"] = auxiliaryTexture;
    Logger::debug("Texture [delete] loaded!");

    luaHandle.open_libraries(sol::lib::base, sol::lib::package);
    /*std::string files[] = {"tiles", "objects", "characters", "gui",
                           "buildings/cityhall", "buildings/house",
                           "buildings/woodcamp", "buildings/farm"};*/

    for (const auto& entry : fs::directory_iterator("assets/scripts/resources")) {
        std::string file = entry.path().filename().string();
        if (file.find(".lua") != std::string::npos) {
            file.erase(file.end() - 4, file.end());

            luaHandle.script_file(entry.path().string());

            sol::table table = luaHandle[file];

            std::string textureId;
            for (const auto &pair : table) {
                sol::object rawKey = pair.first;
                textureId = rawKey.as<std::string>();

                sol::table argsTable;
                if (luaHandle[file][textureId] != sol::nil)
                    argsTable = luaHandle[file][textureId];

                else continue;

                for (const auto &rawPair : argsTable) {
                    sol::object rawArg = rawPair.first;
                    sol::object rawValue = rawPair.second;

                    if (rawValue != sol::nil)
                        attributes[textureId].insert(std::make_pair(rawArg.as<std::string>(), rawValue));
                }

                if (luaHandle[file][textureId]["texture"] != sol::nil) {
                    auxiliaryTexture = new ExTexture();
                    auxiliaryTexture->loadFromFile(luaHandle[file][textureId]["texture"]);
                    auxiliaryTexture->init();

                    std::string type = "single";
                    if (luaHandle[file][textureId]["textureType"] != sol::nil)
                        type = luaHandle[file][textureId]["textureType"];

                    if (type == "multi" || type == "animation") {
                        unsigned int rows = 1;
                        unsigned int cols = 1;

                        if (luaHandle[file][textureId]["rows"] != sol::nil)
                            rows = luaHandle[file][textureId]["rows"];

                        if (luaHandle[file][textureId]["maxColumns"] != sol::nil)
                            cols = luaHandle[file][textureId]["maxColumns"];

                        unsigned int wFrame = auxiliaryTexture->getSize().x / cols;
                        unsigned int hFrame = auxiliaryTexture->getSize().y / rows;

                        auxiliaryTexture->createMultiTexture(type, rows, cols, wFrame, hFrame);

                        multiSprite[textureId] = new ManySprites(*auxiliaryTexture);
                        Logger::debug("Multi texture [" + textureId + "] loaded!");
                    }

                    textures[textureId] = auxiliaryTexture;
                    Logger::debug("Texture [" + textureId + "] loaded!");

                    if (type == "animation") {
                        std::string temp = luaHandle[file][textureId]["synchronizedAnim"];
                        if (temp != std::string()) {
                            temp = luaHandle[file][textureId]["synchronizedAnim"];
                            if (temp == "true") {
                                if (luaHandle[file][textureId]["animations"] != sol::nil) {
                                    syncAnimations[textureId] = new Animation(*textures[textureId]);
                                    Logger::debug("SyncAnimation [" + textureId + "] loaded!");

                                    syncAnimations[textureId]->loadAnimationsFromLua(textureId);
                                }
                            }
                        }
                    }

                    if (luaHandle[file][textureId]["shadowTexture"] != sol::nil) {
                        auxiliaryTexture = new ExTexture();
                        auxiliaryTexture->loadFromFile(luaHandle[file][textureId]["shadowTexture"]);
                        auxiliaryTexture->init();
                        textures[textureId + "_shadow"] = auxiliaryTexture;
                        Logger::debug("Texture [" + textureId + "_shadow] loaded!");
                    }
                }
            }
        }
    }

    //TODO: Better way to loading separated buildings
    for (const auto& entry : fs::directory_iterator("assets/scripts/resources/buildings")) {
        std::string file = entry.path().filename().string();
        if (file.find(".lua") != std::string::npos) {
            file.erase(file.end() - 4, file.end());

            luaHandle.script_file(entry.path().string());

            sol::table table = luaHandle[file];

            for (const auto &rawPair : table) {
                sol::object rawArg = rawPair.first;
                sol::object rawValue = rawPair.second;

                if (rawValue != sol::nil)
                    attributes[file].insert(std::make_pair(rawArg.as<std::string>(), rawValue));
            }

            if (luaHandle[file]["texture"] != sol::nil) {
                auxiliaryTexture = new ExTexture();
                auxiliaryTexture->loadFromFile(luaHandle[file]["texture"]);
                auxiliaryTexture->init();

                std::string type = "single";
                if (luaHandle[file]["textureType"] != sol::nil)
                    type = luaHandle[file]["textureType"];

                if (type == "multi" || type == "animation") {
                    unsigned int rows = 1;
                    unsigned int cols = 1;

                    if (luaHandle[file]["rows"] != sol::nil)
                        rows = luaHandle[file]["rows"];

                    if (luaHandle[file]["maxColumns"] != sol::nil)
                        cols = luaHandle[file]["maxColumns"];

                    unsigned int wFrame = auxiliaryTexture->getSize().x / cols;
                    unsigned int hFrame = auxiliaryTexture->getSize().y / rows;

                    auxiliaryTexture->createMultiTexture(type, rows, cols, wFrame, hFrame);

                    multiSprite[file] = new ManySprites(*auxiliaryTexture);
                    Logger::debug("Multi texture [" + file + "] loaded!");
                }

                textures[file] = auxiliaryTexture;
                Logger::debug("Texture [" + file + "] loaded!");

                if (type == "animation") {
                    std::string temp = luaHandle[file]["synchronizedAnim"];
                    if (temp != std::string()) {
                        temp = luaHandle[file]["synchronizedAnim"];
                        if (temp == "true") {
                            if (luaHandle[file]["animations"] != sol::nil) {
                                syncAnimations[file] = new Animation(*textures[file]);
                                Logger::debug("SyncAnimation [" + file + "] loaded!");

                                syncAnimations[file]->loadAnimationsFromLua(file);
                            }
                        }
                    }
                }

                if (luaHandle[file]["shadowTexture"] != sol::nil) {
                    auxiliaryTexture = new ExTexture();
                    auxiliaryTexture->loadFromFile(luaHandle[file]["shadowTexture"]);
                    auxiliaryTexture->init();
                    textures[file + "_shadow"] = auxiliaryTexture;
                    Logger::debug("Texture [" + file + "_shadow] loaded!");
                }
            }
        }
    }

    //TODO: Other attributes
    /*attributes[textureId] = config[textureId];
    if (config[textureId]["use_config"] == "true") {
        attributes[textureId].merge(attr[textureId]);
    }*/

    this->registerAllParametersForLua();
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

        return *new Animation(*ResourceManager::getInstance().textures["default"]);
    }

    return *ResourceManager::getInstance().syncAnimations[id];
}

//TODO: Delete it. [DEPRECATED]
sol::object &ResourceManager::getRawAttribute(const std::string &id, const std::string &attr) {
    ResourceManager& resourceManager = ResourceManager::getInstance();

    if (id.empty() || attr.empty())
        return resourceManager.attributes["default"]["default"];

    if (resourceManager.attributes.find(id) == resourceManager.attributes.end() ||
        resourceManager.attributes[id].find(attr) == resourceManager.attributes[id].end()) {
        //Logger::warning("Cannot find attribute " + attr + " for " + id + " resource");
        return resourceManager.attributes["default"]["default"];
    }

    return resourceManager.attributes[id][attr];
}

ResourceManager &ResourceManager::getInstance() {
    static ResourceManager resourceManager;
    return resourceManager;
}

sol::state *ResourceManager::getLuaHandle() {
    return &luaHandle;
}

//TODO: Find better way
void ResourceManager::registerAllParametersForLua() {
    MapBuilding::registerForLua();
    PlayerData::registerForLua();
    Human::registerForLua();

    Task::registerForLua();
    TaskGoTo::registerForLua();
    TaskGather::registerForLua();
}
