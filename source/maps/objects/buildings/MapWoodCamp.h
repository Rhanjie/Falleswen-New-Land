#ifndef IZOGAME_MAPWOODCAMP_H
#define IZOGAME_MAPWOODCAMP_H

#include "MapBuilding.h"
#include "MapCityHall.h"
#include "../../../people/Human.h"

class MapWoodCamp final: public MapBuilding {
public:
    MapWoodCamp(const std::string &id, const ExTexture &texture, sf::Vector2f position,
                std::vector<MapTile*> &tilesUnder, PlayerData* owner);

    void update() override;
    void updatePlayer() override;
    void updateWork() override;

protected:
    //TODO: Delete when workers are finished
    sf::Clock timeToReceive;

    Human worker;
    int woodAmount = 0;

    void loadLuaValues(const ExTexture &texture) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};

#endif //IZOGAME_MAPWOODCAMP_H
