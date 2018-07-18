#ifndef IZOGAME_MAPTILEANIMATED_H
#define IZOGAME_MAPTILEANIMATED_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "utilities/ExTexture.h"
#include "utilities/Animation.h"
#include "MapTile.h"

class MapTileAnimated: public MapTile {
public:
    MapTileAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, int colorBase[3], int colorVar[3])
            : MapTile(id, texture, posX, posY, colorBase, colorVar)
            , animation(texture, &sprite, sf::seconds(1)){

        if(texture.getType() == "animation")
            //sprite = ResourceManager::getMultiSprite(id).getRandomSprite();
            sprite.setTexture(texture);

    }

    Animation animation;

    void update() override;
};

#endif //IZOGAME_MAPTILEANIMATED_H