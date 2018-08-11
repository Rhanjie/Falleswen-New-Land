#ifndef IZOGAME_MAPPLANT_H
#define IZOGAME_MAPPLANT_H

#include <SFML/Graphics.hpp>
#include "../MapRenderedObject.h"
#include "../tiles/MapTile.h"

class MapPlant : public MapRenderedObject {
protected:
    int sizeW, sizeH;
    bool buildBlock;

    MapTile* tileUnder;

    virtual void setCenteredPosition(int posX, int posY, bool centered);

public:
    MapPlant(const std::string &id, const ExTexture &texture, int posX, int posY, MapTile* tileUnder, bool buildBlock, bool centerPos = false);

    void update() override;

    bool getBuildBlock();
    MapTile* getTileUnder();

    /*bool operator < (MapPlant* object) {
        std::cout << "operator < " << this->getPosition().y << " < " << object->getPosition().y << std::endl;

        return (this->getPosition().y < object->getPosition().y);
    }*/
};


#endif //IZOGAME_MAPPLANT_H
