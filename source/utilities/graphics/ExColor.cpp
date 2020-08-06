#include "ExColor.h"

ExColor::ExColor(sf::Color color, sf::Color min, sf::Color max) {
    this->min = min;
    this->max = max;

    this->setColor(color);
}

sf::Color ExColor::getColor(bool updateRange) {
    if (updateRange) {
        this->setInRange();
    }

    return sf::Color((sf::Uint8) r, (sf::Uint8) g, (sf::Uint8) b, (sf::Uint8) a);
}

void ExColor::setColor(sf::Color color, bool updateRange) {
    r = color.r;
    g = color.g;
    b = color.b;
    a = color.a;

    if (updateRange) {
        this->setInRange();
    }
}

void ExColor::setMinColor(sf::Color min, bool updateRange) {
    this->min = min;

    if (updateRange) {
        this->setInRange();
    }
}

void ExColor::setMaxColor(sf::Color max, bool updateRange) {
    this->max = max;

    if (updateRange) {
        this->setInRange();
    }
}

void ExColor::setInRange() {
    if (r > max.r) r = max.r;
    if (g > max.g) g = max.g;
    if (b > max.b) b = max.b;
    if (a > max.a) a = max.a;

    if (r < min.r) r = min.r;
    if (g < min.g) g = min.g;
    if (b < min.b) b = min.b;
    if (a > min.a) a = min.a;
}

