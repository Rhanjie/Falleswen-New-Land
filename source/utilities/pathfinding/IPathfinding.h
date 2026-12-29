#ifndef FALLESWEN_IPATHFINDING_H
#define FALLESWEN_IPATHFINDING_H

#include <string>
#include <vector>
#include <unordered_map>

class Map;
class MapTile;
class IPathfinding {
public:
    enum Status {Working, FoundPath, NoPath};

    IPathfinding() = default;
    virtual ~IPathfinding() = default;

    virtual void initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) = 0;
    virtual void execute() = 0;

    MapTile* getStart();
    MapTile* getTarget();

    virtual void setStart(MapTile& newStart);
    virtual void setTarget(MapTile& newTarget);
    virtual void setRange(unsigned int range);

    virtual void clearAll();
    virtual void clearStart();
    virtual void clearTarget();

    virtual std::string getId();
    virtual Status getStatus();
    virtual std::vector<MapTile*>& getFoundPath(MapTile* startTile);

    virtual std::string getAlgorithmName() const = 0;

protected:
    std::vector<MapTile*> openList;
    std::vector<MapTile*> closedList;
    std::vector<MapTile*> path;

    Status status = Status::Working;

    std::unordered_map<MapTile*, std::vector<MapTile*>> cachedPaths;

    Map* map        = nullptr;
    MapTile* start  = nullptr;
    MapTile* target = nullptr;

    int cost = 10;
    int diagonalCost = 14;
    int maxCost = 10000;
    std::string id;
};

#endif //FALLESWEN_IPATHFINDING_H
