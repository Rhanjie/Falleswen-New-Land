#ifndef FALLESWEN_PLAYER_H
#define FALLESWEN_PLAYER_H

#include "PlayerData.h"

class Hud;
class Player final: public PlayerData {
public:
    Player(sf::Color color, int money, Map* mapHandle, Hud* hudHandle, Type type);

    void update() override;
    void reset() override;

    void setObjectToBuild(const std::string& name);

    void addBasicBuildings() override;
    void addNewBuilding(const std::string& type) override;

    void chooseWarriorsUnderSelection(sf::FloatRect rect);
    void clearChosenWarriors();
    void Say(const char* Message, ...);
    bool Place(sf::Vector2i min, sf::Vector2i max, const char* ID);

    static void registerForLua();
    std::string objectToPlace;
private:
    Hud* hudHandle = nullptr;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif //FALLESWEN_PLAYER_H
