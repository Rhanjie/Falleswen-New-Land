#include "FlowFieldPathfinding.h"
#include "../../../maps/Map.h"
#include "../../../maps/tiles/MapTile.h"

FlowFieldPathfinding::~FlowFieldPathfinding() {
    openList.clear();
    closedList.clear();
    path.clear();
    integrationField.clear();
    flowField.clear();
}


void FlowFieldPathfinding::initialize(const std::string &guid, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = guid;
    this->map = &map;

    this->setStart(newStart);
    this->setTarget(newTarget);

    openList.clear();
    closedList.clear();
    path.clear();
    integrationField.clear();
    flowField.clear();

    // Inicjalizacja kosztów integracyjnych we wszystkich kafelkach
    auto allTiles = map.getTile();
    for (auto tile : allTiles) {
        Node* grid = tile->getGrid(guid);
        if (grid) {
            grid->setIntegrationCost(maxCost);
        }
    }
}

void FlowFieldPathfinding::execute() {
    if (!map || !start || !target) {
        status = NoPath;
        return;
    }

    computeIntegrationField();
    computeFlowField();

    // Krok 3: Wyznaczenie ścieżki, zaczynając od kafelka startowego
    MapTile* current = start;
    size_t maxSteps = map->getMapSize().x * map->getMapSize().y;

    while (current != target && path.size() < maxSteps) {
        path.push_back(current);

        // Node nie zostal utworzony, czyli nie ma polaczenia z punktem docelowym
        if (!current->isNodeExist(id)) {
            status = NoPath;
            return;
        }

        Node* currentNode = current->getNode(id);
        Node* parentNode = currentNode->getParent();

        // Jeśli nie znaleziono sąsiada z niższym kosztem lub nastąpiła pętla
        if (parentNode == nullptr || parentNode == currentNode) {
            status = NoPath;
            return;
        }

        current = parentNode->getTile();
    }

    if (current == target) {
        path.push_back(target);
        status = FoundPath;
    }

    else status = NoPath;
}

std::vector<MapTile*>& FlowFieldPathfinding::getFoundPath() {
    //TODO: Get another path for every start point
    //TODO: Cache paths

    return path;
}

std::string FlowFieldPathfinding::getAlgorithmName() const {
    return "Flow Field Pathfinding";
}

// Oblicza pole integracyjne metodą Dijkstry
void FlowFieldPathfinding::computeIntegrationField() {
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
            if (newCost >= maxCost)
                continue;

            int isNodeExist = neighbor->isNodeExist(id);
            Node* neighborNode = neighbor->getNode(id);
            int neighborCost = isNodeExist
                ? neighborNode->getMovementCost()
                : costForUnvisited;

            if (newCost < neighborCost) {
                neighborNode->setMovementCost(newCost);
                tileQueue.push(neighbor);
            }
        }
    }
}

// Oblicza dla każdego kafelka kierunek przepływu – wybiera sąsiada z najniższym kosztem integracyjnym
void FlowFieldPathfinding::computeFlowField() {
    for (int y = 0; y < map->getMapSize().y; y++) {
        for (int x = 0; x < map->getMapSize().x; x++) {
            int index = map->getIndexFromMapCoords(sf::Vector2i(x, y));
            MapTile* tile = map->getTile(index);
            Node* tileNode = tile->getNode(id);

            int lowestCost = tileNode->getMovementCost();
            Node* bestNeighbor = tileNode; // domyślnie przypisujemy siebie – gdy nie ma lepszego kierunku

            for (auto neighbor : map->getNeighbors(tile)) {
                if (neighbor->isNodeExist(id)) {
                    Node* neighborNode = neighbor->getNode(id);
                    int neighborCost = neighborNode->getMovementCost();
                    if (neighborCost < lowestCost) {
                        lowestCost = neighborCost;
                        bestNeighbor = neighborNode;
                    }
                }
            }

            tile->getNode(id)->setParent(bestNeighbor);
        }
    }
}
