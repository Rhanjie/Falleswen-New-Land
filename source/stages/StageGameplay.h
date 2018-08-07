#ifndef IZOGAME_STAGEGAMEPLAY_H
#define IZOGAME_STAGEGAMEPLAY_H

#include "Stage.h"
#include "StageMenu.h"
#include "../utilities/Camera.h"
#include "../maps/Map.h"

class StageGameplay: public Stage {
public:
    explicit StageGameplay(sf::RenderWindow* window);

    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;

private:
    Camera camera;
    Map map;

    sf::Vector2f mousePosition;

    typedef std::vector<MapTile*>::iterator TileIterator;
    TileIterator tile;

};

#endif //IZOGAME_STAGEGAMEPLAY_H
