#include "IPathfinding.h"
#include "PathfindingMediator.h"
#include "../../maps/tiles/MapTile.h"
#include "../../maps/objects/people/tasks/TaskGoTo.h"
#include "Node.h"

MapTile* IPathfinding::getStart() {
    return start;
}

MapTile* IPathfinding::getTarget() {
    return target;
}

void IPathfinding::setStart(MapTile& newStart) {
    start = &newStart;

    if (start != nullptr) {
        start->getNode(id)->setState(Node::Start);
    }
}

void IPathfinding::setTarget(MapTile& newTarget) {
    target = &newTarget;

    if (target != nullptr) {
        target->getNode(id)->setState(Node::Target);
    }
}

void IPathfinding::setRange(unsigned int range) {
    maxCost = range;
}

void IPathfinding::clearAll() {
    this->clearStart();
    this->clearTarget();

    openList.clear();
    closedList.clear();
}

void IPathfinding::clearStart() {
    start = nullptr;
}

void IPathfinding::clearTarget() {
    target = nullptr;
}

std::string IPathfinding::getId() {
    return id;
}

IPathfinding::Status IPathfinding::getStatus() {
    return status;
}

std::vector<MapTile*>& IPathfinding::getFoundPath(MapTile* startTile) {
    if (startTile == start)
        return path;

    if (cachedPaths.find(startTile) != cachedPaths.end())
        return cachedPaths[startTile];

    PathfindingMediator* mediator = PathfindingMediator::getInstance();
    auto pathRequest = TaskGoTo::generatePathRequest(startTile, target, 1, true, getAlgorithmName());
    auto guid = mediator->handlePathRequest(pathRequest, *map, true);

    auto foundPath = mediator->getRequestResult(guid);
    if (foundPath != nullptr)
        cachedPaths[startTile] = *foundPath;
    else cachedPaths[startTile] = {};

    return cachedPaths[startTile];
}