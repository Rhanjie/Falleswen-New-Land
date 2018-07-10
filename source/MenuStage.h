#ifndef IZOGAME_MENUSTAGE_H
#define IZOGAME_MENUSTAGE_H

#include "Stage.h"
#include "GameplayStage.h"

class MenuStage: public Stage {
public:
    explicit MenuStage(sf::RenderWindow* window);

    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;

private:
    //...

};


#endif //IZOGAME_MENUSTAGE_H
