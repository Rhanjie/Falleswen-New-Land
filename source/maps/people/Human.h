#ifndef IZOGAME_HUMAN_H
#define IZOGAME_HUMAN_H

#include <SFML/Graphics.hpp>
#include "../../utilities/graphics/Animation.h"
#include "../MapRenderedObject.h"
#include "Task.h"

class MapBuilding;
class PlayerData;
class Camera;
class Human: public MapRenderedObject {
public:
    Human(std::string type, MapBuilding* building, PlayerData* owner);

    void update() override;

    //Todo: Debug second argument
    void addNewTask(std::string taskId, sf::Vector2f newPosition);

    sf::Vector2i getTiledPosition();
    void move(sf::Vector2f offset);

    std::string getName();
    float getSpeed();

private:
    Animation* animation;
    sf::Vector2i positionOnTile;

    MapBuilding* building;
    PlayerData* owner;

    //TODO: Scriptable tasks
    std::vector<Task*>tasks;
    sol::state lua;

    //TODO: Add names list
    std::string name = "John";
    int health = 100;
    float speed = 20;

};

#endif //IZOGAME_HUMAN_H
