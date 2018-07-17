#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "MapRenderedObject.h"

class MapTile : public MapRenderedObject {
public:
    MapTile(const std::string &id, const ExTexture &texture, int posX, int posY, int colorBase[3], int colorVar[3]);
};

#endif //IZOGAME_MAPTILE_H
