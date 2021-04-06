#ifndef FALLESWEN_PLAYER_H
#define FALLESWEN_PLAYER_H

#include "PlayerData.h"

//TODO:
class Player final: public PlayerData, public sf::Drawable {
public:
    Player(sf::Color color, int money, Map* mapHandle, Hud* hudHandle);


private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif //FALLESWEN_PLAYER_H
