#ifndef FALLESWEN_PLAYER_H
#define FALLESWEN_PLAYER_H

#include "PlayerData.h"
#include "behaviours/UserInteraction.h"

class Hud;
class Player final: public PlayerData {
public:
    Player(sf::Color color, int money, Map* mapHandle, Hud* hudHandle, Type type);

    void interact() override;
    void update() override;
    void reset() override;

    void setObjectToBuild(const std::string& name);

    void updateMouse(sf::Vector2f mousePosition);

    void addBasicBuildings() override;
    void addNewBuilding(const std::string& type) override;

    std::map<std::string, Human*> &getChosenWarriors();
    void chooseWarriorsUnderSelection(sf::FloatRect rect);
    void clearChosenWarriors();

    bool GiveOrders(sf::Vector2f cursor_position);

    UserInteraction &getInteraction();

    static void registerForLua();
private:
    Hud* hudHandle = nullptr;
    UserInteraction interaction;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif //FALLESWEN_PLAYER_H
