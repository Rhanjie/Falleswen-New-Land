#ifndef FALLESWEN_TILEITERATOR_H
#define FALLESWEN_TILEITERATOR_H

#include <cstdint>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Rect.hpp>

struct TileIterator
{
    int32_t Valid;

    int32_t Range;
    sf::Vector2i Center;

    sf::Vector2i Min;
    sf::Vector2i Max;
    sf::Vector2i At;
    
    float Dist;

    TileIterator(sf::Vector2i center, int32_t range,
        sf::IntRect bounds = sf::IntRect(INT32_MIN, INT32_MIN, INT32_MAX, INT32_MAX));
    TileIterator(sf::Vector2i A, sf::Vector2i B,
        sf::IntRect bounds = sf::IntRect(INT32_MIN, INT32_MIN, INT32_MAX, INT32_MAX));

    void Advance();
    int32_t InsideRadius();
    int32_t OnCircumference();
private:
    void ClampToBounds(sf::IntRect bounds);
};

#endif //FALLESWEN_TILEITERATOR_H