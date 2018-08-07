#ifndef IZOGAME_MAP_BUILDING_H
#define IZOGAME_MAP_BUILDING_H

#include <SFML/Graphics.hpp>
#include "../MapPlant.h"

class MapBuilding: public MapPlant {
public:
    MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY, MapTile* tileUnder, bool centerPos = false);

private:
    std::string name = "Unnamed";
    int durability = 100;
    int cost = 0;

    sf::Time buildTime = sf::seconds(0);
    sf::Vector2i tileSize;

};

#endif //IZOGAME_MAP_BUILDING_H
