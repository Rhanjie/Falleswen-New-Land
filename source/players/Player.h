#ifndef FALLESWEN_PLAYER_H
#define FALLESWEN_PLAYER_H

#include "PlayerData.h"
#include "../gui/hud/Hud.h"

class Player final: public PlayerData, public sf::Drawable {
public:
    Player(sf::Color color, int money, Map* mapHandle, Hud* hudHandle);

    void addBasicBuildings();
    void addNewBuilding(const std::string& type);

    std::map<std::string, Human*> &getChosenWarriors();
    void chooseWarriorsUnderSelection(sf::FloatRect rect);
    void clearChosenWarriors();

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif //FALLESWEN_PLAYER_H
