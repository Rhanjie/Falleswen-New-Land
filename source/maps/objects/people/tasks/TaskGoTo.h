#ifndef FALLESWEN_TASKGOTO_H
#define FALLESWEN_TASKGOTO_H

#include "Task.h"
#include "../../../../utilities/pathfinding/PathfindingMediator.h"
#include "../../MapObject.h"
#include <thread>

class Human;
class TaskGoTo: public Task {
public:
    TaskGoTo(const std::string& id, Human* executor, int index, bool ignoreOperatingRange, const std::string& animationId = "walk");
    TaskGoTo(const std::string& id, Human* executor, std::vector<std::string>& targetIds, unsigned int range, bool ignoreOperatingRange, const std::string& animationId = "walk");
    TaskGoTo(const std::string& id, Human* executor, MapObject* target, bool ignoreOperatingRange, const std::string& animationId = "walk");
    TaskGoTo(const std::string& id, Human* executor, const std::string& existingRequestGUID, const std::string& animationId = "walk");

    void start() override;
    void executeTask() override;

    static void registerForLua();

    void setIndex(int index, bool ignoreOperatingRange);
    void setTarget(MapObject* target, bool ignoreOperatingRange);
    void setPosition(sf::Vector2f position, bool ignoreOperatingRange);
    void setTargetIds(const std::vector<std::string>& targetIds, bool ignoreOperatingRange);
    void setRange(unsigned int range);

    void reset() override;
    void forceFinish() override;

private:
    std::vector<std::string> targetIds;
    unsigned int index = 0;
    sf::Vector2f position = sf::Vector2f();

    enum Directions {UP, DOWN, RIGHT, LEFT, AUTOMATIC};
    Directions currentDirection = AUTOMATIC;

    float executorSpeed = 0.0f;

    std::vector<MapTile*> path;
    std::string requestGUID;
    MapTile *currentTile = nullptr;

    MapObject *previousObject = nullptr;
    std::string TargetObjectStr;
    //MapObject *targetObject = nullptr;

    float probability = 0;
    bool found = false;
    int range = 1;

    sf::Vector2f targetPosition;
    bool ignoreOperatingRange = false;
    float operatingRange = 10.0f;

    void moveToPosition(sf::Vector2f position);
    void eliminateSpeedInccuracy(sf::Vector2f position);

    unsigned int findClosestObject(const std::vector<std::string>& ids, int steps);
    PathRequest generatePathRequest(int start, int target, int unitCount, bool forceAlgorithm, const std::string &algorithmName);
    void findNewPath(int start, int target);

    void updateDirection();

    MapTile *checkObject(sf::Vector2i tiledPosition, const std::vector<std::string>& ids);

    MapObject* GetTargetObjectPointer();
};

#endif //FALLESWEN_TASKGOTO_H
