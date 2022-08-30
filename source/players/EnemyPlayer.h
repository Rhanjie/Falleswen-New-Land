#ifndef FALLESWEN_ENEMYPLAYER_H
#define FALLESWEN_ENEMYPLAYER_H

#include "PlayerData.h"
#include "../maps/Map.h"
#include "../gui/hud/Hud.h"
#include "behaviours/BasicPlayerInteraction.h"

class EnemyPlayer final: public PlayerData {
public:
    EnemyPlayer(sf::Color color, int money, Map* mapHandle, Hud *hudHandle, Type type);

    void updateAI();

private:
    BasicPlayerInteraction interaction;

    void init();
    void createBasicBuildings();

    bool createBuilding(const std::string& name, sf::Vector2i position);
};


#endif //FALLESWEN_ENEMYPLAYER_H
