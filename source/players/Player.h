#ifndef FALLESWEN_PLAYER_H
#define FALLESWEN_PLAYER_H

#include "PlayerData.h"

class Hud;
class Player final: public PlayerData, public sf::Drawable {
public:
    Player(sf::Color color, int money, Map* mapHandle, Hud* hudHandle);

    void addBasicBuildings() override;
    void addNewBuilding(const std::string& type) override;

    std::map<std::string, Human*> &getChosenWarriors();
    void chooseWarriorsUnderSelection(sf::FloatRect rect);
    void clearChosenWarriors();

    static void registerForLua();

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif //FALLESWEN_PLAYER_H
