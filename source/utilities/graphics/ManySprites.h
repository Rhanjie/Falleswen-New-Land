#ifndef FALLESWEN_MANYSPRITES_H
#define FALLESWEN_MANYSPRITES_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "../Logger.h"
#include "ExTexture.h"

class ManySprites {
public:
    explicit ManySprites(const ExTexture &texture);

    std::vector<std::vector<sf::Sprite>> sprites;

    std::pair<int, sf::Sprite*> getRandomSprite(int column = 0);
    sf::Sprite *getSprite(unsigned int x, unsigned int y);

    unsigned int getRows();
    unsigned int getColumns();
};

#endif //FALLESWEN_MANYSPRITES_H
