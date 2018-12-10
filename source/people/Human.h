#ifndef IZOGAME_HUMAN_H
#define IZOGAME_HUMAN_H

#include <SFML/Graphics.hpp>
#include "../utilities/graphics/Animation.h"
#include "Task.h"

class Camera;
class Human: public sf::Drawable {
public:
    Human(std::string type, sf::Vector2f position);

    void update();

    //Todo: Debug second argument
    void addNewTask(std::string taskId, sf::Vector2f newPosition);

    sf::Vector2f getPosition();
    sf::Vector2i getTiledPosition();
    void setPosition(sf::Vector2f newPosition);
    void move(sf::Vector2f offset);

    std::string getName();
    float getSpeed();

private:
    sf::Sprite sprite;
    Animation animation;

    sf::Vector2i positionOnTile;

    //TODO: Scriptable tasks
    std::vector<Task*>tasks;
    sol::state lua;

    //TODO: Add names list
    std::string name = "John";
    int health = 100;
    float speed = 20;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};

#endif //IZOGAME_HUMAN_H
