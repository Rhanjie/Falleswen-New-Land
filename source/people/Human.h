#ifndef IZOGAME_HUMAN_H
#define IZOGAME_HUMAN_H

class Human {
public:
    Human(std::string name){}

private:
    sf::Vector2f position;
    sf::Vector2i positionOnTile;

    std::string name;
    int hp;

};

#endif //IZOGAME_HUMAN_H
