#ifndef IZOGAME_MAP_H
#define IZOGAME_MAP_H

#include <vector>
#include <SFML/Graphics/Texture.hpp>
#include "../utilities/Logger.h"
#include "../utilities/graphics/ResourceManager.h"
#include "tiles/MapTile.h"
#include "tiles/MapTileAnimated.h"
#include "objects/MapPlant.h"
#include "objects/MapPlantAnimated.h"
#include "objects/buildings/MapBuilding.h"

class Map {
private:
    std::vector<MapTile*> tiles;
    std::vector<MapPlant*> objects;
    std::vector<MapPlant*> details;

    int sizeX = 150, sizeY = 150;
    std::map<std::string, std::string> terrainType;
    std::map<std::string, std::string> plantsType;
    std::map<std::string, std::string> buildingsType;
    sf::Vector2f viewableArea, viewableAreaSize;

public:
    static const int TILE_WIDTH = 64, TILE_HEIGHT = 32;

    Map(/*sf::View* view*/);
    void generate(const std::string& mapSize, const std::string& typeOfTerrain);
    void generatePlants(const std::string& numOfResources);

    void update(sf::View& view);

    void render(sf::RenderWindow &window);

    MapTile* getTile(sf::Vector2f position);
    std::vector<MapTile*>::iterator getTileIterator(sf::Vector2f position);
    void setTile(std::vector<MapTile*>::iterator it, std::string newId);

    MapPlant* getObject(sf::Vector2f position);
    std::vector<MapPlant*>::iterator getObjectIterator(sf::Vector2f position);
    void setObject(MapTile* tile, MapPlant* plant, const std::string &newId, sf::Vector2i position);

    //TODO: Move this methods to camera class
    sf::Vector2i getIsoPos(sf::Vector2i xy);
    sf::Vector2i getMapPos(sf::Vector2f xy);

    bool isObjectVisible(sf::Vector2i objPos);

    std::string getTerrainType(const std::string& type);
};

#endif //IZOGAME_MAP_H
