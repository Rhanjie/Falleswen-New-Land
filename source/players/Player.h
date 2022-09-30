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

    void chooseWarriorsUnderSelection(sf::FloatRect rect);
    void clearChosenWarriors();
    void Say(const char* Message, ...);
    bool Place(sf::Vector2i min, sf::Vector2i max, const char* ID);

    UserInteraction &getInteraction();

    static void registerForLua();
private:
    Hud* hudHandle = nullptr;
    UserInteraction interaction;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif //FALLESWEN_PLAYER_H
