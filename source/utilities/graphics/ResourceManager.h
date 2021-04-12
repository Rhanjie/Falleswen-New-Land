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

struct MapObjectMetadata
{
    std::string StringID;
    std::string IconTextureName;

    MapObjectMetadata(const char *string_id, const char *icon_texture_name);
};

class Animation;
class ResourceManager {
public:
    static ExTexture &getTexture(std::string id);
    static ManySprites &getMultiSprite(std::string id);
    static Animation &getSyncAnimation(std::string id);
    static sf::SoundBuffer &getSound(std::string id);
    static sf::Music &getSong(std::string id);

    static const std::vector<std::string> &getListOfTiles();
    static const std::vector<MapObjectMetadata> &getListOfNormalObjects();
    static const std::vector<MapObjectMetadata> &getListOfPlants();
    static const std::vector<MapObjectMetadata> &getListOfBuildings();
    static const std::vector<MapObjectMetadata>& getUnorderedObjectList(void);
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
    std::vector<MapObjectMetadata> listOfNormalObjects;
    std::vector<MapObjectMetadata> listOfPlants;
    std::vector<MapObjectMetadata> listOfBuildings;
    std::vector<MapObjectMetadata> unorderedObjectList;

    sol::state luaHandle;

    ResourceManager() = default;
    void registerAllParametersForLua();

    void findAndLoadPngFiles();
    void findAndLoadSoundFiles();
    void findAndLoadSongFiles();
    void findAndLoadLuaFiles();
};

#endif //FALLESWEN_RESOURCEMANAGER_H
