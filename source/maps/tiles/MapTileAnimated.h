#ifndef IZOGAME_MAPTILEANIMATED_H
#define IZOGAME_MAPTILEANIMATED_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "../../utilities/graphics/ExTexture.h"
#include "../../utilities/graphics/Animation.h"
#include "MapTile.h"

class MapTileAnimated: public MapTile {
public:
    MapTileAnimated(const std::string &type, const ExTexture &texture, sf::Vector2f position,
            int colorBase[3], int colorVar[3], bool synchronized, int height = 0);

    void update() override;
    Animation& getAnimation();

protected:
    Animation* animation;

    void loadLuaValues(const ExTexture &texture) override;
    void loadLuaAnimations(const ExTexture &texture);
};

#endif //IZOGAME_MAPTILEANIMATED_H