#ifndef IZOGAME_MAPPLANT_H
#define IZOGAME_MAPPLANT_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include "MapRenderedObject.h"

class MapPlant : public MapRenderedObject {
private:
    int sizeW, sizeH;
    void setCenteredPosition(int posX, int posY);

public:
    MapPlant(const std::string &id, const sf::Texture &texture, int posX, int posY);
};


#endif //IZOGAME_MAPPLANT_H
