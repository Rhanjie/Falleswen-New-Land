#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include "../MapRenderedObject.h"


class MapPlant;
class MapTile : public MapRenderedObject {
public:
    MapTile(const std::string &id, const ExTexture &texture, sf::Vector2f position,
            int colorBase[3], int colorVar[3], int height = 0);

    void update() override;

    MapPlant* getObjectOnTile();
    void setObjectOnTile(MapPlant* object);

    bool getBuildBlock();

    int getHeight();
    void setHeight(int height);

protected:
    bool buildBlock = false;
    int height = 0;

    MapPlant* object = nullptr;

    void loadLuaValues(const ExTexture &texture) override;
};

#endif //IZOGAME_MAPTILE_H
