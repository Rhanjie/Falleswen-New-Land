#ifndef IZOGAME_MAP_H
#define IZOGAME_MAP_H

#include <SFML/Graphics/Texture.hpp>
#include "../utilities/Logger.h"
#include "../utilities/Camera.h"
#include "../utilities/graphics/ResourceManager.h"

#include "../players/PlayerData.h"

#include "MapInteraction.h"
#include "MapChunk.h"

#include "tiles/MapTile.h"

#include "objects/MapObject.h"
#include "objects/MapGrowablePlant.h"
#include "objects/MapObjectAnimated.h"
#include "objects/buildings/MapBuilding.h"
#include "objects/buildings/MapCityHall.h"
#include "objects/buildings/MapHouse.h"
#include "objects/buildings/MapWoodCamp.h"
#include "objects/buildings/MapFarm.h"
#include "Shadow.h"

#define MAP_SIZE_SMALL "SMALL"
#define MAP_SIZE_MEDIUM "MEDIUM"
#define MAP_SIZE_BIG "BIG"
#define MAP_SIZE_HUGE "HUGE"

#define MAP_CONTINENTS "CONTINENTS"
#define MAP_LAKES "LAKES"
#define MAP_ISLANDS "ISLANDS"
#define MAP_ARCHIPELAGO "ARCHIPELAGO"

#define MAP_RESOURCES_LITTLE "LITTLE"
#define MAP_RESOURCES_MEDIUM "MEDIUM"
#define MAP_RESOURCES_HIGH "HIGH"

class Hud;
class Map {
public:
    static const unsigned int TILE_WIDTH = 64, TILE_HEIGHT = 32;
    static const unsigned int TILE_TEXTURE_WIDTH = 64, TILE_TEXTURE_HEIGHT = 41;

    Map(const std::string& size, const std::string& type, const std::string& numOfResources, PlayerData* player, Hud* hud);
    void setOptions(const std::string& size, const std::string& type, const std::string& numOfResources);
    void generate();
    void generatePlants();

    void update(sf::Vector2f mousePosition, sf::View& view);
    void render(sf::RenderWindow &window);

    bool isObjectVisible(sf::Vector2f objPos, sf::Vector2i objSize = sf::Vector2i(0, 0));
    sf::Vector2i getMapSize();

    unsigned int getTileIndex(sf::Vector2f position);
    MapTile* getTile(sf::Vector2f position, bool inaccurate = false);
    MapTile* getTile(unsigned int index);

    std::string getObjectId(sf::Vector2f position);
    MapObject* getObject(sf::Vector2f position);
    MapObject* getVisibleObject(sf::Vector2f position);
    MapObject* getObject(const std::string& id);
    MapObject* setObject(const std::string &newId, PlayerData& owner);
    MapObject* setObjectOnPosition(const std::string &newId, PlayerData& owner, sf::Vector2f position);
    void removeSelectedObject();
    void removeObject(const std::string &id);

    void sortObjects();
    void interact(PlayerData& owner);

    MapInteraction &getInteraction();
    PlayerData* getPlayer();
    Hud* getHud();
    MapTile* getLowestTile();

    std::vector<MapTile*>* getChosenTiles();
    void setChosenObject(MapObject* object);
    MapObject* getChosenObject();

    MapChunk getChunk();

    //TODO: Move this variables


private:
    std::vector<MapTile> tiles;
    std::map<std::string, MapObject*> objects;
    std::vector<MapObject*> drawable;
    std::vector<MapObject> details;
    MapChunk mapChunk;

    MapInteraction mapInteraction;
    PlayerData* player; //std::unique_ptr<>
    Hud* hud; //std::unique_ptr<>

    std::vector<MapTile*>chosenTiles;
    MapObject* chosenObject = nullptr;

    std::string size = "SMALL";
    std::string type = "ISLANDS";
    std::string numOfResources = "LITTLE";
    unsigned int sizeX = 35, sizeY = 35;

    sf::Clock clock;
    int objectIndex = 0;
    bool needUpdate = false;
    sf::Vector2f viewableArea, viewableAreaSize;

    void choiceGoodObjectType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner);
    void choiceGoodBuildingType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner);
};

#endif //IZOGAME_MAP_H
