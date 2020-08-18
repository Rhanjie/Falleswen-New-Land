#ifndef FALLESWEN_SHADOW_H
#define FALLESWEN_SHADOW_H


#include "../utilities/graphics/ExTexture.h"
#include "MapRenderedObject.h"

class Shadow : public MapRenderedObject {
public:
    Shadow(sf::Vector2f position, sf::Vector2f offset, Map* mapHandle, float scale = 0);

    void setPosition(sf::Vector2f newPosition) override;

private:
    sf::Vector2f offset;
};


#endif //FALLESWEN_SHADOW_H
