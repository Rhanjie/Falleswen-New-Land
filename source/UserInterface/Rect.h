#pragma once
#include <SFML/Graphics/Rect.hpp>

namespace Interface
{
    struct Rect
    {
        float x;
        float y;
        float w;
        float h;

        Rect(void);
        Rect(sf::FloatRect rect);

        sf::Vector2f Max(void);

        void SetSize(sf::Vector2f size);
        void SetPosition(sf::Vector2f position);

        sf::Vector2f GetPosition();
        sf::Vector2f GetSize();
        sf::FloatRect GetRectangle();
    };
    
    sf::FloatRect IntersectRects(sf::FloatRect a, sf::FloatRect b);
    sf::FloatRect StretchRect(sf::FloatRect rect, float amount);
    sf::Vector2f RectPos(sf::FloatRect rect);
}