#ifndef IZOGAME_MAPPLANTANIMATED_H
#define IZOGAME_MAPPLANTANIMATED_H

#include "MapObject.h"
#include "../../utilities/graphics/Animation.h"

class MapObjectAnimated : public MapObject {
public:
    MapObjectAnimated(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                      Map* mapHandle, std::vector<MapTile*> &tilesUnder, bool registerOnTile = true, bool synchronized = false);

    void update() override;
    Animation& getAnimation();

protected:
    Animation* animation;

    void loadLuaValues(const ExTexture &texture) override;
    void loadLuaAnimations(const ExTexture &texture);
};

#endif //IZOGAME_MAPPLANTANIMATED_H
