#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include "../MapRenderedObject.h"

class MapTile : public MapRenderedObject {
    int height;

public:
    MapTile(const std::string &id, const ExTexture &texture, int posX, int posY, int colorBase[3], int colorVar[3],
            int height = 0);

    void update() override;
    int getHeight();
    void setHeight(int height);
};

#endif //IZOGAME_MAPTILE_H
