#ifndef FALLESWEN_ASTAR_H
#define FALLESWEN_ASTAR_H

#include "../IPathfinding.h"

class AStar : public IPathfinding {
public:
    AStar();
    ~AStar() override;

    void initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) override;
    void setStart(MapTile& newStart) override;
    void setTarget(MapTile& newTarget) override;
    void setRange(unsigned int range) override;
    void execute() override;

    std::vector<MapTile*>& getFoundPath() override;

    void clearAll() override;
    void clearStart() override;
    void clearTarget() override;

    Status getStatus() override;
    std::string getId() override;
    std::string getAlgorithmName() const override;

private:
    void exploreNeighbors(int index);

    int countHeuristic(MapTile* tile);
    int countTotalCost(MapTile* tile);
    int findLowestScoreIndex();
};


#endif //FALLESWEN_ASTAR_H
