#ifndef IZOGAME_GAMEPLAYSTAGE_H
#define IZOGAME_GAMEPLAYSTAGE_H

#include "Stage.h"
#include "MenuStage.h"
#include "Map.h"

class GameplayStage: public Stage {
public:
    explicit GameplayStage(sf::RenderWindow* window);

    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;

private:
    //TODO: Add Camera class
    sf::View view;
    Map map;

};

#endif //IZOGAME_GAMEPLAYSTAGE_H
