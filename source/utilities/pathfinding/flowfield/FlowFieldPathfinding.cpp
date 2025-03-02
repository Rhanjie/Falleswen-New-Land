#include <queue>
#include "FlowFieldPathfinding.h"
#include "../../../maps/Map.h"

FlowFieldPathfinding::~FlowFieldPathfinding() {
    path.clear();
    cachedPaths.clear();
}

void FlowFieldPathfinding::initialize(const std::string &guid, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = guid;
    this->map = &map;

    this->setStart(newStart);
    this->setTarget(newTarget);

    path.clear();
    cachedPaths.clear();
}

void FlowFieldPathfinding::setStart(MapTile& newStart) {
    start = &newStart;
}

void FlowFieldPathfinding::execute() {
    if (!map || !start || !target) {
        status = NoPath;
        return;
    }

    if (computeIntegrationField())
        computeFlowField();
}

std::vector<MapTile*>& FlowFieldPathfinding::getFoundPath(MapTile* startTile) {
    path = std::vector<MapTile*>();

    if (status == NoPath)
        return path;

    if (cachedPaths.find(startTile) != cachedPaths.end())
        return cachedPaths[startTile];

    //Get another path for every start point
    MapTile* current = startTile;
    size_t maxSteps = map->getMapSize().x * map->getMapSize().y;

    while (current != target && path.size() < maxSteps) {
        path.push_back(current);

        if (!current->isNodeExist(id)) {
            return path;
        }

        Node* currentNode = current->getNode(id);
        Node* parentNode = currentNode->getParent();

        if (parentNode == nullptr || parentNode == currentNode) {
            return path;
        }

        current = parentNode->getTile();
    }

    if (current == target) {
        path.push_back(target);
        cachedPaths[startTile] = path;

        for (auto tile : path) {
            tile->setColor(sf::Color(255, 0, 255));
        }
    }

    return path;
}

std::string FlowFieldPathfinding::getAlgorithmName() const {
    return "Flow Field Pathfinding";
}

// Oblicza pole integracyjne metodą Dijkstry
bool FlowFieldPathfinding::computeIntegrationField() {
    std::queue<MapTile*> tileQueue;

    // Ustawiamy koszt dla kafelka docelowego na 0
    Node* targetNode = target->getNode(id);
    targetNode->setMovementCost(0);
    tileQueue.push(target);

    // Przechodzimy przez kafelki, propagując koszty do sąsiadów
    while (!tileQueue.empty()) {
        MapTile* current = tileQueue.front();
        tileQueue.pop();

        Node* currentNode = current->getNode(id);
        int currentCost = currentNode->getMovementCost();

        for (MapTile* neighbor : map->getNeighbors(current)) {
            int newCost = currentCost + cost;
            if (newCost >= maxCost || neighbor == nullptr)
                continue;

            bool isTheSameObstacle = Map::isTheSameObjectAbove(neighbor, start) || Map::isTheSameObjectAbove(neighbor, target);
            bool isWalkable = isTheSameObstacle || map->isPassageBetweenTiles(current, neighbor);
            if (!isWalkable)
                continue;

            int isNodeExist = neighbor->isNodeExist(id);
            Node* neighborNode = neighbor->getNode(id);
            int neighborCost = isNodeExist
                ? neighborNode->getMovementCost()
                : costForUnvisited;

            if (newCost < neighborCost) {
                neighborNode->setParent(currentNode);
                neighborNode->setMovementCost(newCost);
                tileQueue.push(neighbor);
            }

            else {
                currentNode->setParent(neighborNode);
                currentNode->setMovementCost(newCost);
                tileQueue.push(neighbor);
            }
        }
    }

    bool pathFound = start->isNodeExist(id);
    status = pathFound
        ? FoundPath
        : NoPath;

    return pathFound;
}

// Oblicza dla każdego kafelka kierunek przepływu – wybiera sąsiada z najniższym kosztem integracyjnym
void FlowFieldPathfinding::computeFlowField() {
    for (int y = 0; y < map->getMapSize().y; y++) {
        for (int x = 0; x < map->getMapSize().x; x++) {
            int index = map->getIndexFromMapCoords(sf::Vector2i(x, y));
            MapTile* tile = map->getTile(index);
            Node* tileNode = tile->getNode(id);

            int lowestCost = tileNode->getMovementCost();
            Node* bestNeighbor = nullptr;

            for (auto neighbor : map->getNeighbors(tile)) {
                if (neighbor != nullptr && neighbor->isNodeExist(id)) {
                    Node* neighborNode = neighbor->getNode(id);
                    int neighborCost = neighborNode->getMovementCost();

                    bool isTheSameObstacle = Map::isTheSameObjectAbove(neighbor, start) || Map::isTheSameObjectAbove(neighbor, target);
                    bool isWalkable = isTheSameObstacle || map->isPassageBetweenTiles(tile, neighbor);
                    if (isWalkable && neighborCost < lowestCost) {
                        lowestCost = neighborCost;
                        bestNeighbor = neighborNode;
                    }
                }
            }

            tile->getNode(id)->setParent(bestNeighbor);
        }
    }
}
