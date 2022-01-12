#include "ManySprites.h"

ManySprites::ManySprites(const ExTexture &texture) {
    sprites.resize(texture.getRows());

    for(unsigned int y = 0; y < texture.getRows(); y++) {
        sprites[y].resize(texture.getColumns());

        for(unsigned int x = 0; x < texture.getColumns(); x++) {
            sprites[y][x] = sf::Sprite(texture);

            int w = texture.getWFrame();
            int h = texture.getHFrame();

            sprites[y][x].setTextureRect(sf::IntRect(x * w, y * h, w, h));
        }
    }
}

std::pair<int, sf::Sprite*> ManySprites::getRandomSprite(int column) {
    int y = rand() % sprites.size();

    return std::make_pair(y, &sprites[y][column]);
}

sf::Sprite *ManySprites::getSprite(unsigned int x, unsigned int y) {
    if (y <= sprites.size() - 1) {
        if (x <= sprites[y].size() - 1) {
            return &sprites[y][x];
        }

        else return &sprites[y][sprites[y].size() - 1];
    }

    else return nullptr;
}

unsigned int ManySprites::getRows() {
    return (unsigned int)sprites.size();
}

unsigned int ManySprites::getColumns() {
    return (unsigned int)sprites[0].size();
}
