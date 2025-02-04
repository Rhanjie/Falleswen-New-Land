#ifndef FALLESWEN_DIJKSTRAPATHFINDING_H
#define FALLESWEN_DIJKSTRAPATHFINDING_H

#include "../IPathfinding.h"
#include "../../maps/Map.h"

class DijkstraPathfinding : public IPathfinding {
public:
    DijkstraPathfinding();
    ~DijkstraPathfinding() override;

    void initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) override;
    void execute() override;

    void setStart(MapTile& newStart) override;
    void setTarget(MapTile& newTarget) override;
    void setRange(unsigned int range) override;

    std::vector<MapTile*>& getFoundPath() override;

    void clearAll() override;
    void clearStart() override;
    void clearTarget() override;

    Status getStatus() override;
    std::string getId() override;
    std::string getAlgorithmName() const override;
};

#endif //FALLESWEN_DIJKSTRAPATHFINDING_H
