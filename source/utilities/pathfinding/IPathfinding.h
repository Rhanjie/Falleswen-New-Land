#ifndef FALLESWEN_IPATHFINDING_H
#define FALLESWEN_IPATHFINDING_H

#include "../../maps/tiles/MapTile.h"

class IPathfinding {
public:
    enum Status {Working, FoundPath, NoPath};

    IPathfinding() = default;
    virtual ~IPathfinding() = default;

    virtual void initialize(Map &map, MapTile &newStart, MapTile& newTarget) = 0;
    virtual void setStart(MapTile &newStart) = 0;
    virtual void setTarget(MapTile &newTarget) = 0;
    virtual void setRange(unsigned int range) = 0;
    virtual void execute() = 0;

    virtual std::vector<MapTile*>& getFoundPath() = 0;

    virtual void clearAll() = 0;
    virtual void clearStart() = 0;
    virtual void clearTarget() = 0;

    virtual Status getStatus() = 0;
    virtual std::string getId() = 0;
    virtual std::string getAlgorithmName() const = 0;
};

#endif //FALLESWEN_IPATHFINDING_H
