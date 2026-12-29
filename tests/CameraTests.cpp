#include <doctest/doctest.h>
#include "utilities/Camera.h"

TEST_CASE("Next tile on X axis lies to the right and below") {
    auto first = Camera::getIsoPosition(sf::Vector2i(0, 0));
    auto next = Camera::getIsoPosition(sf::Vector2i(1, 0));
    CHECK(next.x > first.x);
    CHECK(next.y > first.y);
}