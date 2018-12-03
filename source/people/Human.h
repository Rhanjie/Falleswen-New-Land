#ifndef IZOGAME_HUMAN_H
#define IZOGAME_HUMAN_H

#include <SFML/Graphics.hpp>
#include "../utilities/graphics/Animation.h"

class Camera;
class Human: public sf::Drawable {
public:
    Human(std::string type, sf::Vector2f position);

    void update();

    void addNewTask(std::string taskId);

    sf::Vector2f getPosition();
    sf::Vector2i getTiledPosition();
    void setPosition(sf::Vector2f newPosition);

    std::string getName();

private:
    sf::Sprite sprite;
    Animation animation;

    sf::Vector2i positionOnTile;

    //TODO: Scriptable tasks
    //std::vector<Task>vTasks;
    sol::state lua;

    //TODO: Add names list
    std::string name = "John";
    int health = 100;
    int speed = 1;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};

#endif //IZOGAME_HUMAN_H
