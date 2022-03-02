#ifndef FALLESWEN_TILEITERATOR_H
#define FALLESWEN_TILEITERATOR_H

#include <SFML/Graphics.hpp>
#include <climits>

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
        sf::IntRect bounds = sf::IntRect(INT_MIN, INT_MIN, INT_MAX, INT_MAX));
    TileIterator(sf::Vector2i A, sf::Vector2i B,
        sf::IntRect bounds = sf::IntRect(INT_MIN, INT_MIN, INT_MAX, INT_MAX));

    void Advance(void);
    int32_t InsideRadius(void);
    int32_t OnCircumference(void);
private:
    void ClampToBounds(sf::IntRect bounds);
};

#endif //FALLESWEN_TILEITERATOR_H