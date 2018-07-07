#ifndef IZOGAME_MAP_H
#define IZOGAME_MAP_H

#include <vector>
#include <SFML/Graphics/Texture.hpp>
#include "MapTile.h"
#include "utilities/Logger.h"

class Map {
private:
    std::vector<MapTile> tiles;
    std::vector<sf::Texture> textures;
    int sizeX = 15, sizeY = 45, tileWidth = 64, tileHeight = 32;

public:
    Map(sf::View* view);
    void generate();
    void render(sf::RenderWindow &window);

    MapTile* getTile(sf::Vector2f);
    void setTile(MapTile orgTile, int newId);
};


#endif //IZOGAME_MAP_H
