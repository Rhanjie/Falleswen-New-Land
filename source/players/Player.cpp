#include "Player.h"

Player::Player(sf::Color color, int money)
    : PlayerData(color, money) {


}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    PlayerData::draw(target, states);
}
