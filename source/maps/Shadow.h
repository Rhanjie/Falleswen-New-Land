#ifndef IZOGAME_SHADOW_H
#define IZOGAME_SHADOW_H


#include "../utilities/graphics/ExTexture.h"
#include "MapRenderedObject.h"

class Shadow : public MapRenderedObject {
public:
    Shadow(const ExTexture& texture, sf::Vector2f position, Map* mapHandle);
};


#endif //IZOGAME_SHADOW_H
