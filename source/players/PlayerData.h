#ifndef IZOGAME_PLAYERDATA_H
#define IZOGAME_PLAYERDATA_H

#include <SFML/Graphics.hpp>

class PlayerData {
public:
    PlayerData(sf::Color color, int money);

    sf::Color getColor();
protected:
    sf::Color color = sf::Color::White;

    int money = 0;
    int people = 0;
    int maxPeople = 0;

    //TODO: Research Class
};

#endif //IZOGAME_PLAYERDATA_H
