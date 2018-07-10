#ifndef IZOGAME_MAP_H
#define IZOGAME_MAP_H

#include <vector>
#include <SFML/Graphics/Texture.hpp>
#include "MapTile.h"
#include "utilities/Logger.h"
#include "utilities/ResourceManager.h"

class Map {
private:
    std::vector<MapTile> tiles;
    int sizeX = 30, sizeY = 30;
    std::map<std::string, std::string> terrainType;

    void serveInput(sf::View &view);

public:
    static const int TILE_WIDTH = 64, TILE_HEIGHT = 32;

    Map(/*sf::View* view*/);
    void generate();
    void update(sf::View& view);
    void render(sf::RenderWindow &window);

    MapTile* getTile(sf::Vector2f);
    void setTile(MapTile *orgTile, std::string newId);
};


#endif //IZOGAME_MAP_H
