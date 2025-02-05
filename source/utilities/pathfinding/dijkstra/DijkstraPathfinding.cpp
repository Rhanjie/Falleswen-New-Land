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
    if (!map || !start || !target) {
        status = Status::NoPath;
        return;
    }

    std::queue<Node*> priorityQueue;
    int currentCost = 0;

    Node* targetNode = target->getNode(id);
    Node* startNode = start->getNode(id);
    startNode->setMovementCost(0);
    startNode->setState(Node::OpenList);

    priorityQueue.emplace(startNode);

    while (!priorityQueue.empty()) {
        Node* currentNode = priorityQueue.front();
        priorityQueue.pop();

        currentCost = cost;

        if (currentNode == targetNode) {
            reconstructPath();
            status = Status::FoundPath;
            return;
        }

        currentNode->setState(Node::ClosedList);

        MapTile* currentTile = currentNode->getTile();
        for (MapTile* neighbor : map->getNeighbors(currentTile)) {
            if (currentCost < neighbor->getNode(id)->getMovementCost()) {
                Node* neighborNode = neighbor->getNode(id);

                neighborNode->setMovementCost(currentCost);
                priorityQueue.emplace(neighborNode);
                neighborNode->setParent(currentNode);
                neighborNode->setState(Node::OpenList);
            }
        }
    }
}

std::vector<MapTile *>& DijkstraPathfinding::getFoundPath() {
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

        Node* currentNode = current->getNode(id);
        currentNode->setState(Node::GoodPath);
        current = currentNode->getParent()->getTile();
    }

    if (current != start) {
        path.clear();
        status = Status::NoPath;

        return;
    }

    path.push_back(start);
    start->getNode(id)->setState(Node::GoodPath);
    std::reverse(path.begin(), path.end());
}