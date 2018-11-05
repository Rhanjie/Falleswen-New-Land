#ifndef IZOGAME_MAPPLANT_H
#define IZOGAME_MAPPLANT_H

#include <SFML/Graphics.hpp>
#include "../MapRenderedObject.h"
#include "../tiles/MapTile.h"

class MapPlant: public MapRenderedObject {
public:
    MapPlant(const std::string &id, const ExTexture &texture,
             sf::Vector2f position, std::vector<MapTile*> tilesUnder);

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
    bool centerPosition = false;
    std::vector<MapTile*>tilesUnder;

    virtual void setCenteredPosition(sf::Vector2f position, bool centered);
    void loadLuaValues(const ExTexture &texture) override;

};


#endif //IZOGAME_MAPPLANT_H
