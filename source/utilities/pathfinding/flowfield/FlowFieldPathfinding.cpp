#include "FlowFieldPathfinding.h"

void FlowFieldPathfinding::initialize(const std::string &guid, Map& map, MapTile& newStart, MapTile& newTarget) override {
    this->id = guid;
    this->map = &map;
    this->start = &newStart;
    this->target = &newTarget;

    // Czyszczenie list i map pomocniczych
    openList.clear();
    closedList.clear();
    path.clear();
    integrationField.clear();
    flowField.clear();

    // Inicjalizacja kosztów integracyjnych we wszystkich kafelkach
    auto allTiles = map.getTiles();
    for (auto tile : allTiles) {
        Grid* grid = tile->getGrid(guid);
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

    // Krok 1: Obliczenie pola integracyjnego
    computeIntegrationField();

    // Krok 2: Obliczenie pola przepływu
    computeFlowField();

    // Krok 3: Wyznaczenie ścieżki, zaczynając od kafelka startowego
    MapTile* current = start;
    // Dla bezpieczeństwa – ścieżka nie może być dłuższa niż liczba kafelków na mapie
    size_t maxSteps = map->getTiles().size();
    while (current != target && path.size() < maxSteps) {
        path.push_back(current);
        MapTile* next = flowField[current];
        // Jeśli nie znaleziono sąsiada z niższym kosztem lub nastąpiła pętla
        if (next == nullptr || next == current) {
            status = NoPath;
            return;
        }
        current = next;
    }
    // Dodajemy kafelek docelowy
    if (current == target)
        path.push_back(target);

    status = (current == target) ? FoundPath : NoPath;
}

std::vector<MapTile*>& FlowFieldPathfinding::getFoundPath() {
    return path;
}

std::string FlowFieldPathfinding::getAlgorithmName() const {
    return "Flow Field Pathfinding";
}

void FlowFieldPathfinding::computeIntegrationField() {
    std::queue<MapTile*> tileQueue;

    // Ustawiamy koszt dla kafelka docelowego na 0
    integrationField[target] = 0;
    Grid* targetGrid = target->getGrid(id);
    if (targetGrid) {
        targetGrid->setIntegrationCost(0);
    }
    tileQueue.push(target);

    // Przechodzimy przez kafelki, propagując koszty do sąsiadów
    while (!tileQueue.empty()) {
        MapTile* current = tileQueue.front();
        tileQueue.pop();
        int currentCost = integrationField[current];

        // Pobieramy sąsiadów – zakładamy, że metoda getNeighbors() zwraca zarówno ruch ortogonalny, jak i przekątny
        std::vector<MapTile*> neighbors = current->getNeighbors();
        for (auto neighbor : neighbors) {
            // Ustalanie kosztu ruchu – domyślnie ruch ortogonalny
            int moveCost = cost;
            if (current->isDiagonalNeighbor(neighbor)) {
                moveCost = diagonalCost;
            }

            int newCost = currentCost + moveCost;
            int neighborCost = integrationField.count(neighbor) ? integrationField[neighbor] : maxCost;
            if (newCost < neighborCost) {
                integrationField[neighbor] = newCost;
                Grid* neighborGrid = neighbor->getGrid(id);
                if (neighborGrid) {
                    neighborGrid->setIntegrationCost(newCost);
                }
                tileQueue.push(neighbor);
            }
        }
    }
}

// Oblicza dla każdego kafelka kierunek przepływu – wybiera sąsiada z najniższym kosztem integracyjnym
void FlowFieldPathfinding::computeFlowField() {
    auto allTiles = map->getTiles();
    for (auto tile : allTiles) {
        int lowestCost = integrationField[tile];
        MapTile* bestNeighbor = tile; // domyślnie przypisujemy siebie – gdy nie ma lepszego kierunku

        std::vector<MapTile*> neighbors = tile->getNeighbors();
        for (auto neighbor : neighbors) {
            if (integrationField.find(neighbor) != integrationField.end()) {
                int neighborCost = integrationField[neighbor];
                if (neighborCost < lowestCost) {
                    lowestCost = neighborCost;
                    bestNeighbor = neighbor;
                }
            }
        }
        flowField[tile] = bestNeighbor;

        // Ustawienie kierunku przepływu w obiekcie Grid – przyjmujemy, że metoda getPosition() zwraca Vector2
        Grid* grid = tile->getGrid(id);
        if (grid) {
            Vector2 direction = bestNeighbor->getPosition() - tile->getPosition();
            grid->setFlowDirection(direction);
        }
    }
}
