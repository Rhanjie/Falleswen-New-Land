#ifndef IZOGAME_TASKGOTO_H
#define IZOGAME_TASKGOTO_H

#include "Task.h"
//#include "../../utilities/Camera.h"
#include "../../../utilities/Pathfinder.h"

class Human;
class TaskGoTo: public Task {
public:
    TaskGoTo(const std::string& id, Human* executor, sf::Vector2f newPosition, const std::string& animationId = "walk");
    TaskGoTo(const std::string& id, Human* executor, std::string targetId, const std::string& animationId = "walk");

    void start() override;
    void executeTask() override;

private:
    std::string targetId = "";
    sf::Vector2f newPosition;
    float executorSpeed = 0.0f;

    std::vector<MapTile*> path;
    Pathfinder *pathfinder = nullptr;
    MapTile *currentTile = nullptr;

    float probability = 0;
    bool found = false;

    sf::Vector2f findClosestObject(const std::string& id, int steps);
    void findNewPath(sf::Vector2f start, sf::Vector2f target);

    MapTile *checkObject(sf::Vector2i tiledPosition, const std::string &id);

    void reset() override;
};

#endif //IZOGAME_TASKGOTO_H
