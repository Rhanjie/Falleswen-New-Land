#ifndef IZOGAME_MAPPLANTANIMATED_H
#define IZOGAME_MAPPLANTANIMATED_H

#include "MapPlant.h"
#include "../../utilities/graphics/Animation.h"

class MapPlantAnimated : public MapPlant {
public:
    MapPlantAnimated(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
            std::vector<MapTile*> &tilesUnder, bool synchronized);

    void update() override;
    Animation& getAnimation();

protected:
    Animation* animation;

    void loadLuaValues(const ExTexture &texture) override;
    void loadLuaAnimations(const ExTexture &texture);
};

#endif //IZOGAME_MAPPLANTANIMATED_H
