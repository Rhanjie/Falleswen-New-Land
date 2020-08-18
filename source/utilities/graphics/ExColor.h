#ifndef FALLESWEN_EXCOLOR_H
#define FALLESWEN_EXCOLOR_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "../Logger.h"

class ExColor {
public:
    int r = 0;
    int g = 0;
    int b = 0;
    int a = 255;

    explicit ExColor(sf::Color color = sf::Color(), sf::Color min = sf::Color::Black, sf::Color max = sf::Color::White);

    sf::Color getColor(bool updateRange = true);
    void setColor(sf::Color color, bool updateRange = true);

    void setMinColor(sf::Color min, bool updateRange = false);
    void setMaxColor(sf::Color max, bool updateRange = false);

private:
    sf::Color min;
    sf::Color max;

    void setInRange();
};

#endif //FALLESWEN_EXCOLOR_H
