#ifndef PATHFINDINGMEDIATOR_H
#define PATHFINDINGMEDIATOR_H

#include "Node.h"

struct PathRequest {
    MapTile* startNode;
    MapTile* endNode;
    int unitCount;
    bool forceAlgorithm;
    std::string algorithm;
};

class PathfindingMediator {
public:
    static PathfindingMediator* getInstance(const std::string& value);

    PathfindingMediator(PathfindingMediator &other) = delete;
    void operator=(const PathfindingMediator &) = delete;

    std::string handlePathRequest(const PathRequest& request, const Map& map) {
        IPathfindingAlgorithm* algorithm = nullptr;
        std::string guid; // GUID utworzonego algorytmu

        if (request.forceAlgorithm && !request.algorithm.empty())
            algorithm = SelectAlgorithmByName(request.algorithm);

        else algorithm = SelectBestAlgorithm(request, graph);

        f (!algorithm)
            return {};

        algorithm->Initialize(map, request.startNode, request.endNode);

        std::thread findPathThread(&PathfinderLegacy::execute, pathfinder);
        findPathThread.detach();

        return guid;
    }

    void getRequestStatus(const std::string& guid) {
        return activeAlgorithmInstances[outGuid].getStatus();
    }

    std::vector<MapTile*>& getRequestResult(const std::string& guid) {
        auto algorithmInstance = activeAlgorithmInstances[outGuid];
        if (algorithmInstance.getStatus() != FoundPath)
            return {};

        return algorithmInstance.getFoundPath();

    }

protected:
    static PathfindingMediator* instance;

    PathfindingMediator()
    {
        RegisterAlgorithm("Dijkstra", std::make_unique<DijkstraAlgorithm>());
        //...
    }

    // Słownik fabryk algorytmów – klucz: nazwa algorytmu
    std::unordered_map<std::string, std::function<std::unique_ptr<IPathfindingAlgorithm>()>> algorithmFactories;
    // Słownik aktywnych instancji algorytmów – klucz: wygenerowany GUID
    std::unordered_map<std::string, std::unique_ptr<IPathfindingAlgorithm>> activeAlgorithmInstances;

    void registerAlgorithm(const std::string& name, std::unique_ptr<IPathfindingAlgorithm> algorithm) {
        algorithms[name] = std::move(algorithm);
    }

    IPathfindingAlgorithm* selectBestAlgorithm(const PathRequest& request, const Map& map, std::string& outGuid) {
        // TODO: Wymagana implementacja. Przykladowe kryteria wyboru:

        if (request.unitCount > 50) {
            return selectAlgorithmByName("FlowField");
        }

        if (map.getSize().x > 1000) {
            return selectAlgorithmByName("HPAStar");
        }

        return selectAlgorithmByName("Dijkstra");
    }

    IPathfindingAlgorithm* selectAlgorithmByName(const std::string& name, std::string& outGuid) {
        auto it = algorithms.find(name);

        if (it != algorithms.end()) {
            std::unique_ptr<IPathfindingAlgorithm> newAlgorithm = it->second();

            outGuid = generateGuid();
            // Przechowujemy instancję w słowniku aktywnych algorytmów
            activeAlgorithmInstances[outGuid] = std::move(newAlgorithm);
            // Zwracamy wskaźnik do nowo utworzonego obiektu
            return activeAlgorithmInstances[outGuid].get();
        }

        return nullptr;
    }
};