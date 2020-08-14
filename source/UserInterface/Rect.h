#pragma once
#include <SFML/Graphics/Rect.hpp>

namespace Interface
{
    struct Rect
    {
        union
        {
            struct
            {
                float x;
                float y;
                float w;
                float h;
            };
    
            struct
            {
                sf::Vector2f Pos;
                sf::Vector2f Size;
            };

            sf::FloatRect Rectangle;
        };

        Rect(void);
        Rect(sf::FloatRect rect);

        sf::Vector2f Max(void);
    };
    
    sf::FloatRect IntersectRects(sf::FloatRect a, sf::FloatRect b);
    sf::FloatRect StretchRect(sf::FloatRect rect, float amount);
    sf::Vector2f RectPos(sf::FloatRect rect);
}