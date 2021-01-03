#ifndef FALLESWEN_ENEMYPLAYER_H
#define FALLESWEN_ENEMYPLAYER_H

#include "PlayerData.h"
#include "../maps/Map.h"
#include "../gui/hud/Hud.h"

class EnemyPlayer final: public PlayerData {
public:
    EnemyPlayer(sf::Color color, int money, Map* mapHandle, Hud* hudHandle);

    void updateAI();

private:
    void init();

    void createBuilding(const std::string& id);
};


#endif //FALLESWEN_ENEMYPLAYER_H
