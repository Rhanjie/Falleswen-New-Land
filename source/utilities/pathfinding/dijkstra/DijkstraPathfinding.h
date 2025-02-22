#ifndef FALLESWEN_DIJKSTRAPATHFINDING_H
#define FALLESWEN_DIJKSTRAPATHFINDING_H

#include "../IPathfinding.h"
#include <climits>
#include <queue>

class Map;
class MapTile;
class DijkstraPathfinding : public IPathfinding {
public:
    ~DijkstraPathfinding() override;

    void initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) override;
    void execute() override;

    std::vector<MapTile*>& getFoundPath(MapTile* startTile) override;
    std::string getAlgorithmName() const override;

private:
    void reconstructPath();
};

#endif //FALLESWEN_DIJKSTRAPATHFINDING_H
