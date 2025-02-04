#ifndef FALLESWEN_IPATHFINDING_H
#define FALLESWEN_IPATHFINDING_H

#include "../../maps/tiles/MapTile.h"

class IPathfinding {
public:
    enum Status {Working, FoundPath, NoPath};

    IPathfinding() = default;
    virtual ~IPathfinding() = default;

    virtual void initialize(Map& map, MapTile& newStart, MapTile& newTarget) = 0;
    virtual void setStart(MapTile& newStart) = 0;
    virtual void setTarget(MapTile& newTarget) = 0;
    virtual void setRange(unsigned int range) = 0;
    virtual void execute() = 0;

    virtual std::vector<MapTile*>& getFoundPath() = 0;

    virtual void clearAll() = 0;
    virtual void clearStart() = 0;
    virtual void clearTarget() = 0;

    virtual Status getStatus() = 0;
    virtual std::string getId() = 0;
    virtual std::string getAlgorithmName() const = 0;

protected:
    std::vector<MapTile*> openList;
    std::vector<MapTile*> closedList;
    std::vector<MapTile*> path;

    Status status = Status::Working;

    Map* map        = nullptr;
    MapTile* start  = nullptr;
    MapTile* target = nullptr;

    int cost = 10;
    int diagonalCost = 14;
    int maxCost = 10000;
    std::string id = "";
};

#endif //FALLESWEN_IPATHFINDING_H
