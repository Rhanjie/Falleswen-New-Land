#ifndef FALLESWEN_RESOURCEMANAGER_H
#define FALLESWEN_RESOURCEMANAGER_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <experimental/filesystem>
#include "sol.hpp"
#include "../Logger.h"
#include "ExTexture.h"
#include "ManySprites.h"
#include "../SoundManager.h"

class Animation;
class ResourceManager {
public:
    static ExTexture &getTexture(std::string id);
    static ManySprites &getMultiSprite(std::string id);
    static Animation &getSyncAnimation(std::string id);
    static sf::SoundBuffer &getSound(std::string id);
    static sf::Music &getSong(std::string id);

    static std::vector<std::string> getListOfTiles();
    static std::vector<std::pair<std::string, std::string>> getListOfNormalObjects();
    static std::vector<std::pair<std::string, std::string>> getListOfPlants();
    static std::vector<std::pair<std::string, std::string>> getListOfBuildings();

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator = (const ResourceManager&) = delete;
    static ResourceManager &getInstance();

    static void registerForLua();
    sol::state* getLuaHandle();

    void loadAll();

private:
    std::map<std::string, ExTexture*> textures;
    std::map<std::string, ManySprites*> multiSprite;
    std::map<std::string, Animation*> syncAnimations;
    std::map<std::string, sf::SoundBuffer*> sounds;
    std::map<std::string, sf::Music*> songs;

    std::vector<std::string> listOfTiles;
    std::vector<std::pair<std::string, std::string>> listOfNormalObjects;
    std::vector<std::pair<std::string, std::string>> listOfPlants;
    std::vector<std::pair<std::string, std::string>> listOfBuildings;

    sol::state luaHandle;

    ResourceManager() = default;
    void registerAllParametersForLua();

    void findAndLoadPngFiles();
    void findAndLoadSoundFiles();
    void findAndLoadSongFiles();
    void findAndLoadLuaFiles();
};

#endif //FALLESWEN_RESOURCEMANAGER_H
