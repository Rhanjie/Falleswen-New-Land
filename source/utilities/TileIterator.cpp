#include "TileIterator.h"
#include "utilities.h"
#include <algorithm>

void TileIterator::ClampToBounds(sf::IntRect bounds)
{
    Min.x = std::max(Min.x, bounds.left);
    Min.y = std::max(Min.y, bounds.top);
    Max.y = std::min(Max.y, bounds.height);
    Max.x = std::min(Max.x, bounds.width);
}

TileIterator::TileIterator(sf::Vector2i center, int32_t range, sf::IntRect bounds)
{
    Range = range;
    Center = center;

    Min = sf::Vector2i(center - sf::Vector2i(range, range));
    Max = sf::Vector2i(center + sf::Vector2i(range, range));

    ClampToBounds(bounds);

    At = Min;
    Valid = true;
}

TileIterator::TileIterator(sf::Vector2i A, sf::Vector2i B,
    sf::IntRect bounds)
{
    Min.x = std::min(A.x, B.x);
    Min.y = std::min(A.y, B.y);
    Max.x = std::max(A.x, B.x);
    Max.y = std::max(A.y, B.y);

    ClampToBounds(bounds);

    At = Min;
    Valid = true;
}

void TileIterator::Advance()
{
    int32_t result = true;

    At.x++;
    if (At.x > Max.x)
    {
        At.x = Min.x;
        At.y++;
        if (At.y > Max.y)
        {
            Valid = false;
        }
    }
}

int32_t TileIterator::InsideRadius()
{
    Dist = Distance((sf::Vector2f)Center, (sf::Vector2f)At);

    int32_t result = Dist <= (float)Range;
    return result;
}

int32_t TileIterator::OnCircumference()
{
    Dist = Distance((sf::Vector2f)Center, (sf::Vector2f)At);

    int32_t result = (Dist <= (float)Range) && (Dist > Range - 1 || Dist == Range);
    return result;
}