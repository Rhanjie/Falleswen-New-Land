#ifndef IZOGAME_MAP_H
#define IZOGAME_MAP_H

#include <SFML/Graphics/Texture.hpp>
#include "../utilities/Logger.h"
#include "../utilities/Camera.h"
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

    void update(sf::Vector2f mousePosition, sf::View& view);
    void render(sf::RenderWindow &window);

    bool isObjectVisible(sf::Vector2i objPos);
    std::string getTerrainType(const std::string& type);

    typedef std::vector<MapTile*>::iterator TileIterator;
    MapTile* getTile(sf::Vector2f position);
    TileIterator getTileIterator(sf::Vector2f position);
    void setTile(std::string newId);

    typedef std::vector<MapPlant*>::iterator ObjectIterator;
    MapPlant* getObject(sf::Vector2f position);
    ObjectIterator getObjectIterator(sf::Vector2f position);
    void setObject(const std::string &newId, sf::Vector2f position);

    void selectTileOrObject(sf::Vector2f position);
    void buildTile(std::string id);
    void buildObject(std::string id, sf::Vector2f position);

    void sortObjects();

    //TODO: Move this variables
    MapTile* tile = nullptr;
    MapPlant* object = nullptr;
    sf::Color normalColor, normalObjectColor;
};

#endif //IZOGAME_MAP_H
