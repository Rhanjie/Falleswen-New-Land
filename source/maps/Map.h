#ifndef IZOGAME_MAP_H
#define IZOGAME_MAP_H

#include <SFML/Graphics/Texture.hpp>
#include "../utilities/Logger.h"
#include "../utilities/Camera.h"
#include "../utilities/graphics/ResourceManager.h"

#include "../players/PlayerData.h"

#include "MapInteraction.h"

#include "tiles/MapTile.h"
#include "tiles/MapTileAnimated.h"

#include "objects/MapObject.h"
#include "objects/MapObjectAnimated.h"
#include "objects/buildings/MapBuilding.h"
#include "objects/buildings/MapCityHall.h"
#include "objects/buildings/MapHouse.h"
#include "objects/buildings/MapWoodCamp.h"
#include "Shadow.h"

class Hud;
class Map {
public:
    static const int TILE_WIDTH = 64, TILE_HEIGHT = 32;

    Map(const std::string& size, const std::string& type, const std::string& numOfResources, PlayerData* player, Hud* hud);
    void setOptions(const std::string& size, const std::string& type, const std::string& numOfResources);
    void generate();
    void generatePlants();

    void update(sf::Vector2f mousePosition, sf::View& view);
    void render(sf::RenderWindow &window);

    bool isObjectVisible(sf::Vector2f objPos, sf::Vector2i objSize = sf::Vector2i(0, 0));
    std::string getTerrainType(const std::string& type);
    sf::Vector2i getMapSize();

    unsigned int getTileIndex(sf::Vector2f position);
    MapTile* getTile(sf::Vector2f position);
    MapTile* getTile(unsigned int index);
    void setTile(std::string newId);
    void setTile(const std::string newId, unsigned int index);

    std::string getObjectId(sf::Vector2f position);
    MapObject* getObject(sf::Vector2f position);
    MapObject* getObject(const std::string& id);
    MapObject* setObject(const std::string &newId, PlayerData& owner);
    void removeSelectedObject(PlayerData& owner);
    void removeObject(const std::string &id);

    void sortObjects();
    void interact(PlayerData& owner);

    MapInteraction &getInteraction();
    PlayerData* getPlayer();
    Hud* getHud();
    MapTile* getLowestTile();

    //TODO: Move this variables
    std::vector<MapTile*>chosenTiles;
    MapObject* chosenObject = nullptr;

private:
    std::vector<MapTile>  tiles;
    std::map<std::string, MapObject*> objects;
    std::vector<MapRenderedObject*> drawable;
    std::vector<MapObject> details;

    MapInteraction mapInteraction;
    PlayerData* player; //std::unique_ptr<
    Hud* hud;

    std::string size = "SMALL";
    std::string type = "ISLANDS";
    std::string numOfResources = "LITTLE";
    int sizeX = 35, sizeY = 35;
    int objectIndex = 0;
    bool needUpdate = false;

    std::map<std::string, std::string> terrainType;
    std::map<std::string, std::string> plantsType;
    std::map<std::string, std::string> buildingsType;
    sf::Vector2f viewableArea, viewableAreaSize;

    sf::Clock clock;

    void setMapElementsID();
    void choiceGoodObjectType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> tilesUnder, PlayerData* owner);
    void choiceGoodBuildingType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> tilesUnder, PlayerData* owner);
};

#endif //IZOGAME_MAP_H
