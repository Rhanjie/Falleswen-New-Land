#include "DijkstraPathfinding.h"
#include "../../maps/Map.h"
#include <limits.h>

DijkstraPathfinding::~DijkstraPathfinding() {

}

void DijkstraPathfinding::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = id;
    this->map = &map;

    this->setStart(newStart);
    this->setTarget(newTarget);

    start->addNewPathfind(id);
    target->addNewPathfind(id);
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

    priorityQueue.emplace(0, startNode);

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

        unsigned int tileIndex = map->getIndexFromMapCoords(currentNode->getPosition());
        MapTile* currentTile = map->getTile(tileIndex);

        for (MapTile* neighbor : map->getNeighbors(currentTile)) {
            if (currentCost < neighbor->getNode()->getMovementCost()) {
                Node* neighborNode = neighbor->getNode(id);

                neighborNode->setMovementCost(currentCost);
                priorityQueue.emplace(neighborNode);
                neighborNode->setParent(currentTile);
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

    while (current && current != start) {
        path.push_back(current);
        current->getNode()->setState(Node::GoodPath);
        current = current->getNode()->getParent();
    }

    if (current != start) {
        path.clear();
        status = Status::NoPath;

        return;
    }

    path.push_back(start);
    start->getNode()->setState(Node::GoodPath);
    std::reverse(path.begin(), path.end());
}