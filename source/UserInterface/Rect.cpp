#include "Rect.h"

using namespace Interface;

Rect::Rect(void)
{
    x = 0.0f;
    y = 0.0f;
    w = 0.0f;
    h = 0.0f;
}

Rect::Rect(sf::FloatRect rect)
{
    x = rect.left;
    y = rect.top;
    w = rect.width;
    h = rect.height;
}

sf::Vector2f Rect::Max(void)
{
    return Pos + Size;
}

sf::FloatRect Interface::IntersectRects(sf::FloatRect a, sf::FloatRect b)
{
    sf::FloatRect result;
    result.left = fmaxf(a.left, b.left);
    result.top  = fmaxf(a.top, b.top);
    result.width  = fminf(a.left + a.width, b.left + b.width);
    result.height = fminf(a.top + a.height, b.top + b.height);

    if(result.width < result.left)
    {
        result.width = result.left;
    }

    if(result.height < result.top)
    {
        result.height = result.top;
    }

    result.width -= result.left; result.height -= result.top;

    return result;
}

sf::FloatRect Interface::StretchRect(sf::FloatRect rect, float amount)
{
    rect.left -= amount; rect.top -= amount;
    rect.width += amount * 2.0f; rect.height += amount * 2.0f;

    return rect;
}

sf::Vector2f Interface::RectPos(sf::FloatRect rect)
{
    return sf::Vector2f(rect.left, rect.top);
}