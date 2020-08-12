#include <SFML/Graphics/Rect.hpp>

static sf::FloatRect IntersectRects(sf::FloatRect a, sf::FloatRect b)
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

static sf::FloatRect StretchRect(sf::FloatRect rect, float amount)
{
    rect.left -= amount; rect.top -= amount;
    rect.width += amount * 2.0f; rect.height += amount * 2.0f;

    return rect;
}

static sf::Vector2f RectPos(sf::FloatRect rect)
{
    return sf::Vector2f(rect.left, rect.top);
}