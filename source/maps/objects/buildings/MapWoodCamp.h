#ifndef IZOGAME_MAPWOODCAMP_H
#define IZOGAME_MAPWOODCAMP_H

#include "MapBuilding.h"
#include "MapCityHall.h"
#include "../people/Human.h"

class MapWoodCamp final: public MapBuilding {
public:
    MapWoodCamp(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner);

    ~MapWoodCamp() override;

    void update() override;
    void updatePlayer() override;
    void updateWork() override;

    virtual void DrawUI(UIWindow *window, UILayout *layout);
protected:
    Human worker;
    int woodAmount = 0;

    std::string ownerId = "";

    void loadLuaValues(const ExTexture &texture) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    void registerTasks();
};

#endif //IZOGAME_MAPWOODCAMP_H
