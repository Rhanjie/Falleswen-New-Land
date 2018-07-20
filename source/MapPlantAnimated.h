#ifndef IZOGAME_MAPPLANTANIMATED_H
#define IZOGAME_MAPPLANTANIMATED_H

#include "MapPlant.h"
#include "utilities/Animation.h"

class MapPlantAnimated : public MapPlant {
public:
    MapPlantAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, sf::Time frameTime, bool centerPos = false);

    Animation animation;

    void update() override;

};

#endif //IZOGAME_MAPPLANTANIMATED_H
