#ifndef IZOGAME_HUMAN_H
#define IZOGAME_HUMAN_H

#include <SFML/Graphics.hpp>
#include "../../utilities/graphics/Animation.h"
#include "../MapRenderedObject.h"
#include "TaskGoTo.h"
#include "TaskGather.h"
//#include "../../utilities/Camera.h"

class MapBuilding;
class PlayerData;
class Camera;
class Map;
class Human: public MapRenderedObject {
public:
    Human(std::string type, MapBuilding* building, PlayerData* owner); //const std::shared_ptr<>
    ~Human();

    void update() override;

    void addNewTask(Task* newTask);

    void setAnimation(const std::string& id);

    void move(sf::Vector2f offset);
    sf::Vector2i getTiledPosition();
    sf::Vector2f getPosition() const override;
    void setPosition(sf::Vector2f newPosition) override;

    PlayerData* getOwner();
    std::string getName();
    float getSpeed();

    std::vector<Task*> &getTaskList();

    bool isIdle();

private:
    Animation* animation;
    sf::Vector2i positionOnTile;

    //std::shared_ptr<MapBuilding> building;
    //std::shared_ptr<PlayerData> owner;
    MapBuilding* building;
    PlayerData* owner;

    //TODO: Scriptable test
    std::vector<Task*>tasks;
    sol::state lua;

    //TODO: Add names list
    std::string name = "John";
    int health = 100;
    float speed = 50;

};

#endif //IZOGAME_HUMAN_H
