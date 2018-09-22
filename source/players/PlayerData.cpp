#include "PlayerData.h"

PlayerData::PlayerData(sf::Color color, int money) {
    this->color = color;
    this->money = money;
}

sf::Color PlayerData::getColor() {
    return color;
}
