#include "shared.h"

bool testOverlap(const sf::FloatRect &a, const sf::FloatRect &b) {
    sf::Vector2f a_half = rectSize(a) / 2.0f;
    sf::Vector2f b_half = rectSize(b) / 2.0f;

    sf::Vector2f a_pos = rectPos(a);
    sf::Vector2f b_pos = rectPos(b);
   
    sf::Vector2f distance = (b_pos + b_half) - (a_pos + a_half);

    return
        (a_half.x + b_half.x) - fabsf(distance.x) > 0.0f &&
        (a_half.y + b_half.y) - fabsf(distance.y) > 0.0f;
}

float randomFloatNormalized() {
    return (float)rand() / (float)RAND_MAX;
}

float lerp(float a, float b, float t)
{
    float result = t <= 0.0f ? a :
        t >= 1.0f ? b :
        (a * (1.0f - t) + b * t);
    return result;
}