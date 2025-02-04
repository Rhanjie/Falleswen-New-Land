#ifndef FALLESWEN_ASTAR_H
#define FALLESWEN_ASTAR_H

#include "../IPathfinding.h"
#include "../../../maps/Map.h"

class AStar : public IPathfinding {
public:
    ~AStar() override;

    void initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) override;
    void execute() override;

    std::vector<MapTile*>& getFoundPath() override;
    std::string getAlgorithmName() const override;

private:
    void exploreNeighbors(int index);

    int countHeuristic(MapTile* tile);
    int countTotalCost(MapTile* tile);
    int findLowestScoreIndex();
};


#endif //FALLESWEN_ASTAR_H
