#ifndef FLOWFIELDPATHFINDING_H
#define FLOWFIELDPATHFINDING_H

#include <unordered_map>
#include "../IPathfinding.h"

class Map;
class MapTile;
class FlowFieldPathfinding : public IPathfinding {
public:
    FlowFieldPathfinding() = default;
    virtual ~FlowFieldPathfinding();

    virtual void initialize(const std::string &guid, Map& map, MapTile& newStart, MapTile& newTarget) override;
    virtual void execute() override;

    virtual std::vector<MapTile*>& getFoundPath() override;
    virtual std::string getAlgorithmName() const override;

private:
    // Mapy pomocnicze przechowujące koszt integracyjny i wybrany sąsiad dla danego kafelka
    //std::unordered_map<MapTile*, MapTile*> flowField;

    // Oblicza pole integracyjne metodą BFS (lub Dijkstry dla różnic kosztów ruchu)
    void computeIntegrationField();
    // Oblicza dla każdego kafelka kierunek przepływu – wybiera sąsiada z najniższym kosztem integracyjnym
    void computeFlowField();

    const int costForUnvisited = 999999;
};

#endif
