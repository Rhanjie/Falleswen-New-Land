#ifndef IZOGAME_STAGEGAMEPLAY_H
#define IZOGAME_STAGEGAMEPLAY_H

#include "Stage.h"
#include "StageMenu.h"
#include "../utilities/Camera.h"
#include "../maps/Map.h"
#include "../gui/hud/Minimap.h"

class StageGameplay: public Stage {
public:
    explicit StageGameplay(sf::RenderWindow* window);

    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;

private:
    Camera camera;
    Map map;

    sf::Vector2f mousePosition;
    sf::Vector2f windowMousePosition;

    //TODO: Move code below to HUD class
    Minimap hud;

    sf::Font font;
    sf::Text label;
};

#endif //IZOGAME_STAGEGAMEPLAY_H
