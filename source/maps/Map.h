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

class Map {
private:
    std::vector<MapTile*> tiles;
    std::vector<MapPlant*> plants;
    std::vector<MapPlant*> details;

    int sizeX = 150, sizeY = 150;
    std::map<std::string, std::string> terrainType;
    std::map<std::string, std::string> plantsType;
    sf::Vector2f viewableArea, viewableAreaSize;

public:
    static const int TILE_WIDTH = 64, TILE_HEIGHT = 32;

    Map(/*sf::View* view*/);
    void generate(const std::string& mapSize, const std::string& typeOfTerrain);
    void generatePlants(const std::string& numOfResources);

    void update(sf::View& view);

    void render(sf::RenderWindow &window);

    MapTile* getTile(sf::Vector2f);
    std::vector<MapTile*>::iterator getTileIterator(sf::Vector2f);
    void setTile(std::vector<MapTile*>::iterator it, std::string newId);

    sf::Vector2i getIsoPos(sf::Vector2i xy);

    bool isObjectVisible(sf::Vector2i objPos);

    std::string getTerrainType(const std::string& type);
};

#endif //IZOGAME_MAP_H
