#ifndef IZOGAME_SHADOW_H
#define IZOGAME_SHADOW_H


#include "../utilities/graphics/ExTexture.h"
#include "MapRenderedObject.h"

class Shadow : public MapRenderedObject {
public:
    Shadow(const ExTexture& texture, int posX, int posY);
};


#endif //IZOGAME_SHADOW_H
