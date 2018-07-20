#ifndef IZOGAME_MAP_H
#define IZOGAME_MAP_H

#include <vector>
#include <SFML/Graphics/Texture.hpp>
#include "MapTile.h"
#include "utilities/Logger.h"
#include "utilities/ResourceManager.h"
#include "MapPlant.h"
#include "MapTileAnimated.h"
#include "MapPlantAnimated.h"

class Map {
private:
    std::vector<MapTile*> tiles;
    std::vector<MapPlant*> plants;
    std::vector<MapPlant*> details;

    int sizeX = 20, sizeY = 20;
    std::map<std::string, std::string> terrainType;
    std::map<std::string, std::string> plantsType;

    void serveInput(sf::View &view);

public:
    static const int TILE_WIDTH = 64, TILE_HEIGHT = 32;

    Map(/*sf::View* view*/);
    void generate();
    void generatePlants();

    void update(sf::View& view);

    void render(sf::RenderWindow &window);

    MapTile* getTile(sf::Vector2f);
    std::vector<MapTile*>::iterator getTileIterator(sf::Vector2f);
    void setTile(std::vector<MapTile*>::iterator it, std::string newId);

    sf::Vector2i getIsoPos(sf::Vector2i xy);
};


#endif //IZOGAME_MAP_H
