#include "shared.h"

bool TestOverlap(const sf::FloatRect &a, const sf::FloatRect &b) {
    sf::Vector2f a_half = RectSize(a) / 2.0f;
    sf::Vector2f b_half = RectSize(b) / 2.0f;

    sf::Vector2f a_pos = RectPos(a);
    sf::Vector2f b_pos = RectPos(b);
   
    sf::Vector2f distance = (b_pos + b_half) - (a_pos + a_half);

    return
        (a_half.x + b_half.x) - std::fabsf(distance.x) > 0.0f &&
        (a_half.y + b_half.y) - std::fabsf(distance.y) > 0.0f;
}