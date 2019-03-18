#ifndef IZOGAME_MAPFARM_H
#define IZOGAME_MAPFARM_H

#include "MapBuilding.h"
#include "MapCityHall.h"

class MapFarm final: public MapBuilding {
public:
    MapFarm(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
             Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner);

    ~MapFarm() override;

    void update() override;
    void updatePlayer() override;
    void updateWork() override;

    void DrawUI(UIWindow *window, UILayout *layout) override;

protected:
    Human worker;
    int wheatAmount = 0;
    int maxWheatAmount = 16;

    std::vector<MapObject*>wheatFields;

    std::string ownerId = "";
    int removedFieldIndex = -1;

    void loadLuaValues(const ExTexture &texture) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    void registerTasks();
    void sowFields();
};

#endif //IZOGAME_MAPFARM_H
