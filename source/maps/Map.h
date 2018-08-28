#ifndef IZOGAME_MAP_H
#define IZOGAME_MAP_H

#include <SFML/Graphics/Texture.hpp>
#include "../utilities/Logger.h"
#include "../utilities/Camera.h"
#include "../utilities/graphics/ResourceManager.h"

#include "MapInteraction.h"

#include "tiles/MapTile.h"
#include "tiles/MapTileAnimated.h"

#include "objects/MapPlant.h"
#include "objects/MapPlantAnimated.h"
#include "objects/buildings/MapBuilding.h"

struct ChosenTile {
    MapTile* body = nullptr;
    sf::Color normalColor = sf::Color::White;
};

class Map {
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
    TileIterator getTileIterator(MapTile* tile);
    void setTile(std::string newId);

    typedef std::vector<MapPlant*>::iterator ObjectIterator;
    MapPlant* getObject(sf::Vector2f position);
    ObjectIterator getObjectIterator(MapPlant* object);
    void setObject(const std::string &newId, sf::Vector2f position);

    void sortObjects();
    void interact(sf::Vector2f mousePosition);

    MapInteraction &getInteraction();

    //TODO: Move this variables
    //MapTile* tile = nullptr;
    std::vector<MapTile*>chosenTiles;

    MapPlant* object = nullptr;

private:
    std::vector<MapTile*> tiles;
    std::vector<MapPlant*> objects;
    std::vector<MapPlant*> details;

    MapInteraction mapInteraction;

    int sizeX = 150, sizeY = 150;
    std::map<std::string, std::string> terrainType;
    std::map<std::string, std::string> plantsType;
    std::map<std::string, std::string> buildingsType;
    sf::Vector2f viewableArea, viewableAreaSize;

};

#endif //IZOGAME_MAP_H
