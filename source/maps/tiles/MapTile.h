#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include "../MapRenderedObject.h"


class MapPlant;
class MapTile : public MapRenderedObject {
public:
    MapTile(const std::string &id, const ExTexture &texture, int posX, int posY, int colorBase[3], int colorVar[3],
            bool buildingBlock, int height = 0);

    void update() override;

    MapPlant* getObjectOnTile();
    void setObjectOnTile(MapPlant* object);

    bool getBuildBlock();

    int getHeight();
    void setHeight(int height);

private:
    bool buildBlock;
    int height;

    MapPlant* object = nullptr;
};

#endif //IZOGAME_MAPTILE_H
