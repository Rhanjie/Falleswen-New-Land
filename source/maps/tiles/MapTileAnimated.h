#ifndef IZOGAME_MAPTILEANIMATED_H
#define IZOGAME_MAPTILEANIMATED_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "../../utilities/graphics/ExTexture.h"
#include "../../utilities/graphics/Animation.h"
#include "MapTile.h"

class MapTileAnimated: public MapTile {
public:
    MapTileAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, int colorBase[3],
                    int colorVar[3], sf::Time frameTime, bool buildBlock, int height = 0);

    MapTileAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, int colorBase[3],
                    int colorVar[3], Animation &synchronizedAnimation, bool buildBlock,  int height = 0);

    void update() override;
    Animation& getAnimation();

private:
    Animation* animation;
};

#endif //IZOGAME_MAPTILEANIMATED_H