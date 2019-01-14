#ifndef ASTARALGORITHM_PATHFINDER_H
#define ASTARALGORITHM_PATHFINDER_H

#include <cmath>
#include <iostream>
#include <limits.h>

//Map and tile implementation
#include "../maps/tiles/MapTile.h"
#include "../maps/Map.h"

/*class Pathfinder {
public:
    enum Status {Working, FoundPath, NoPath};

    explicit Pathfinder(Map& map);

    void setStart(MapTile &newStart);
    void setTarget(MapTile &newTarget);
    void setRange(unsigned int range);
    void update(sf::RenderWindow& window);

    void clearStart();
    void clearTarget();

    Status getStatus();

private:
    std::vector<MapTile*> openList;
    std::vector<MapTile*> closedList;

    Status status = Status::Working;

    Map* map     = nullptr;
    MapTile* start  = nullptr;
    MapTile* target = nullptr;
    sf::Clock clock;

    int cost = 10;
    int maxCost = 10000;

    void step();
    void exploreNeighbors(int index);

    int countHeuristic(MapTile* tile);
    int countTotalCost(MapTile* tile);
    int findLowestScoreIndex();
};*/

#endif //ASTARALGORITHM_PATHFINDER_H
