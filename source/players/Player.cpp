#include "Player.h"

Player::Player(sf::Color color, int money, Map* mapHandle)
    : PlayerData(color, money, mapHandle) {


}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    PlayerData::draw(target, states);
}
