#include "AStar.h"
#include "../../../maps/Map.h"

AStar::~AStar() {
	path.clear();
}

void AStar::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = id;
    this->map = &map;

    path.clear();
    openList.clear();
    closedList.clear();
    
    this->setStart(newStart);
    this->setTarget(newTarget);
}

void AStar::execute() {
    if (start == nullptr || target == nullptr || status != IPathfinding::Working) {
        status = Status::NoPath;
        return;
    }

    path.clear();
    openList.clear();
    closedList.clear();

    openList.emplace_back(start);

    while (true) {
        int index = this->findLowestScoreIndex();
        if (index == -1 || openList.empty()){
            status = IPathfinding::NoPath;
            break;
        }

        this->exploreNeighbors(index);

        if (!closedList.empty()) {
            if (countTotalCost(closedList.back()) >= maxCost) {
                status = IPathfinding::NoPath;
                break;
            }

            if (closedList.back() == target) {
                status = IPathfinding::FoundPath;
                break;
            }
        }
    }

    if (status == IPathfinding::FoundPath) {
        MapTile* tile = closedList.back();
        Node* parentNode = tile->getNode(id)->getParent();

        while (parentNode != nullptr) {
            path.emplace_back(tile);

            tile = parentNode->getTile();
            parentNode = tile->getNode(id)->getParent();
        }

        path.erase(path.end() - 1);
    }
}

std::string AStar::getAlgorithmName() const {
    return "A*";
}

void AStar::exploreNeighbors(int index) {
    MapTile* tile = *(openList.begin() + index);
    openList.erase(openList.begin() + index);
    closedList.emplace_back(tile);

    tile->getNode(id)->setState(Node::ClosedList);

    int currentCost = 0;
    for (MapTile* neighbor : map->getNeighbors(tile)) {
        currentCost = cost;

        if (neighbor == nullptr)
            continue;

        bool isTheSameObstacle = Map::isTheSameObjectAbove(neighbor, start) || Map::isTheSameObjectAbove(neighbor, target);
        bool isWalkable = isTheSameObstacle || map->isPassageBetweenTiles(tile, neighbor);
        if (isWalkable) {
            Node* neighborNode = neighbor->getNode(id);
            if (neighborNode->getState() != Node::State::OpenList && neighborNode->getState() != Node::State::ClosedList)
            {
                openList.push_back(neighbor);

                neighborNode->setState(Node::OpenList);
                neighborNode->setMovementCost(currentCost);
                neighborNode->setHeuristicCost(this->countHeuristic(openList.back()));
                neighborNode->setParent(closedList.back()->getNode(id));
            }
        }
    }
}

int AStar::findLowestScoreIndex() {
    int lowestF = maxCost;
    int index = -1;

    for (int i = 0; i < openList.size(); i++) {
        int countedTotalCost = this->countTotalCost(openList[i]);

        if (lowestF > countedTotalCost) {
            lowestF = countedTotalCost;

            index = i;
        }
    }

    return index;
}

int AStar::countTotalCost(MapTile* tile) {
    int heuristic = countHeuristic(tile);
    if (!tile->isNodeExist(id)) {
        Logger::debug("The node is not found");
        this->status = Status::NoPath;

        return heuristic;
    }

    Node* node = tile->getNode(id);
    Node* parent = node->getParent();

    if (parent != nullptr)
        node->setMovementCost(parent->getMovementCost() + cost);
    else node->setMovementCost(cost);

    node->setHeuristicCost(heuristic);

    return heuristic + node->getMovementCost();
}

int AStar::countHeuristic(MapTile *tile) {
    sf::Vector2i startCoords = map->getMapCoordsFromIndex(tile->getIndex());;
    sf::Vector2i targetCoords = map->getMapCoordsFromIndex(target->getIndex());;
    sf::Vector2i difference = targetCoords - startCoords;

    difference.x = abs(difference.x) * cost;
    difference.y = abs(difference.y) * cost;

    return difference.x + difference.y;
}