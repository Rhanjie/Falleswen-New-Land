#ifndef IZOGAME_STAGEGAMEPLAY_H
#define IZOGAME_STAGEGAMEPLAY_H

#include "Stage.h"
#include "StageMenu.h"
#include "../Map.h"

class StageGameplay: public Stage {
public:
    explicit StageGameplay(sf::RenderWindow* window);

    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;

private:
    //TODO: Add Camera class
    sf::View view;
    Map map;

};

#endif //IZOGAME_STAGEGAMEPLAY_H
