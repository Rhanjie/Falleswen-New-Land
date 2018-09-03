#ifndef IZOGAME_MAPPLANTANIMATED_H
#define IZOGAME_MAPPLANTANIMATED_H

#include "MapPlant.h"
#include "../../utilities/graphics/Animation.h"

class MapPlantAnimated : public MapPlant {
public:
    MapPlantAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, int tiledW, int tiledH, sf::Time frameTime,
                     std::vector<MapTile*> tilesUnder, bool buildBlock, bool centerPos = false);
    MapPlantAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, int tiledW, int tiledH, Animation &synchronizedAnimation,
                     std::vector<MapTile*> tilesUnder, bool buildBlock, bool centerPos = false);

    void update() override;
    Animation& getAnimation();

private:
    Animation* animation;

};

#endif //IZOGAME_MAPPLANTANIMATED_H
