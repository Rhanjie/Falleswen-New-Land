#ifndef FALLESWEN_ENEMYPLAYER_H
#define FALLESWEN_ENEMYPLAYER_H

#include "PlayerData.h"
#include "../maps/Map.h"

class EnemyPlayer final: public PlayerData {
public:
    EnemyPlayer(sf::Color color, int money, Map* mapHandle, Hud* hudHandle);

    void updateAI();

private:
    void init();
};


#endif //FALLESWEN_ENEMYPLAYER_H
