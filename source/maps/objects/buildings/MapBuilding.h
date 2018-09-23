#ifndef IZOGAME_MAP_BUILDING_H
#define IZOGAME_MAP_BUILDING_H

#include <SFML/Graphics.hpp>
#include "../MapPlant.h"

class MapBuilding: public MapPlant {
public:
    MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY,
                int tiledW, int tiledH, std::vector<MapTile*> &tilesUnder, bool centerPos = false);

private:
    int hp = 100;
    int cost = 0;
    //TODO: Workers

    sf::Time buildTime = sf::seconds(0);
    sf::Vector2i tileSize;

};

#endif //IZOGAME_MAP_BUILDING_H
