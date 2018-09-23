#ifndef IZOGAME_MAPPLANT_H
#define IZOGAME_MAPPLANT_H

#include <SFML/Graphics.hpp>
#include "../MapRenderedObject.h"
#include "../tiles/MapTile.h"

class MapPlant : public MapRenderedObject {
public:
    MapPlant(const std::string &id, const ExTexture &texture, int posX, int posY, int tiledW, int tiledH, std::vector<MapTile*> tileUnder, bool buildBlock, bool centerPos = false);

    void update() override;

    sf::Vector2i getTiledSize();

    bool getBuildBlock();
    std::vector<MapTile*> getTilesUnder();

    static bool isHigherThanFirst(MapPlant* first, MapPlant* second);

protected:
    int sizeW = 0, sizeH = 0;
    int tiledWidth = 1, tiledHeight = 1;

    std::string name = "Unnamed";

    bool buildBlock = false;
    std::vector<MapTile*>tilesUnder;

    virtual void setCenteredPosition(int posX, int posY, bool centered);

};


#endif //IZOGAME_MAPPLANT_H
