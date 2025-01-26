#ifndef FALLESWEN_PATHFINDINGHANDLER_H
#define FALLESWEN_PATHFINDINGHANDLER_H



class PathfindingHandler {
    public:
    enum PathfindingType {
        DIJKSTRA, A_STAR, HPA_STAR, FLOW_FIELD
    };

    void InvokePathFinder(PathfindingType type);
    void InvokeAutoPathFinder(int callerAmount);
};


#endif //FALLESWEN_PATHFINDINGHANDLER_H
