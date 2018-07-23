#ifndef IZOGAME_MAPPLANT_H
#define IZOGAME_MAPPLANT_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include "../MapRenderedObject.h"

class MapPlant : public MapRenderedObject {
protected:
    int sizeW, sizeH;
    virtual void setCenteredPosition(int posX, int posY, bool centered);

public:
    MapPlant(const std::string &id, const ExTexture &texture, int posX, int posY, bool centerPos = false);

    void update() override;
};


#endif //IZOGAME_MAPPLANT_H
