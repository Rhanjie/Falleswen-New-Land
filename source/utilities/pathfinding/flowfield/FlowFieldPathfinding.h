#ifndef FLOWFIELDPATHFINDING_H
#define FLOWFIELDPATHFINDING_H

#include <unordered_map>
#include "../IPathfinding.h"

class Map;
class MapTile;
class FlowFieldPathfinding : public IPathfinding {
public:
    FlowFieldPathfinding() = default;
    ~FlowFieldPathfinding() override;

    void initialize(const std::string &guid, Map& map, MapTile& newStart, MapTile& newTarget) override;
    void execute() override;

    void setStart(MapTile &newStart) override;

    std::vector<MapTile*>& getFoundPath(MapTile* startTile) override;
    std::string getAlgorithmName() const override;

private:
    //std::unordered_map<MapTile*, std::vector<MapTile*>> cachedPaths;

    bool computeIntegrationField();

    const int costForUnvisited = 999999;
};

#endif
