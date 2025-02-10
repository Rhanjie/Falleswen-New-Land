#include "DijkstraPathfinding.h"
#include "../../../maps/Map.h"
#include "../../../maps/tiles/MapTile.h"

DijkstraPathfinding::~DijkstraPathfinding() {

}

void DijkstraPathfinding::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = id;
    this->map = &map;

    this->setStart(newStart);
    this->setTarget(newTarget);
}

void DijkstraPathfinding::execute() {
    if (start == nullptr || target == nullptr || status != IPathfinding::Working) {
        status = Status::NoPath;
        return;
    }

    std::queue<Node*> priorityQueue;

    Node* targetNode = target->getNode(id);
    Node* startNode = start->getNode(id);
    startNode->setMovementCost(0);
    startNode->setState(Node::OpenList);

    priorityQueue.emplace(startNode);

    while (!priorityQueue.empty()) {
        Node* currentNode = priorityQueue.front();
        priorityQueue.pop();

        int currentCost = currentNode->getMovementCost();

        if (currentNode == targetNode) {
            if (currentNode->getMovementCost() < maxCost) {
                reconstructPath();
                status = Status::FoundPath;
            }

            else status = Status::NoPath;

            return;
        }

        currentNode->setState(Node::ClosedList);

        MapTile* currentTile = currentNode->getTile();
        for (MapTile* neighbor : map->getNeighbors(currentTile)) {
            //Neighbor is already visited. Skip
            if (neighbor->isNodeExist(id) && neighbor != target)
                continue;

            Node* neighborNode = neighbor->getNode(id);
            int newCost = currentCost + cost;
            if (newCost >= maxCost) {
                status = Status::NoPath;
                return;
            }

            float difference = currentTile->getHeight() - neighbor->getHeight();
            bool isTheSameObstacle = (
                    neighbor->getObjectOnTile() == start->getObjectOnTile() ||
                    neighbor->getObjectOnTile() == target->getObjectOnTile()
            );

            bool isWalkable = abs(difference) < 15 && isTheSameObstacle || neighbor->getState() != MapTile::Collision;
            if (isWalkable) {
                neighborNode->setMovementCost(newCost);
                priorityQueue.emplace(neighborNode);
                neighborNode->setParent(currentNode);
                neighborNode->setState(Node::OpenList);
            }
        }
    }
}

std::vector<MapTile *>& DijkstraPathfinding::getFoundPath() {
    for (auto tile : path) {
        tile->setColor(sf::Color(0, 0, 255));
    }

    return path;
}

std::string DijkstraPathfinding::getAlgorithmName() const {
    return "Dijkstra";
}

void DijkstraPathfinding::reconstructPath() {
    path.clear();

    MapTile* current = target;
    while (current != start) {
        path.push_back(current);
        current->setColorLua(0, 0, 255);

        Node* currentNode = current->getNode(id);
        currentNode->setState(Node::GoodPath);
        current = currentNode->getParent()->getTile();
    }

    if (current != start) {
        path.clear();
        status = Status::NoPath;

        return;
    }

    current->setColorLua(0, 0, 255);
    path.push_back(start);
    start->getNode(id)->setState(Node::GoodPath);
}