#ifndef ASTARALGORITHM_NODE_H
#define ASTARALGORITHM_NODE_H

#include <SFML/Graphics.hpp>

class MapTile;
class Node {
public:
    enum State {Unknown, Start, Target, OpenList, ClosedList, GoodPath};

    explicit Node(MapTile* tileHandler);

    MapTile* getTile() const;

    void setParent(Node* newParent);
    Node* getParent() const;

    void setState(State newState);
    State& getState();

    void setMovementCost(int newCost);
    int getMovementCost() const;

    void setHeuristicCost(int newCost);
    int getHeuristicCost() const;

    //sf::Vector2f getPosition() const;

    void resetCosts();
    void resetState();
    void resetParent();

private:
    MapTile* tileHandler = nullptr;
    Node* parent = nullptr;
    State state = State::Unknown;

    int movementCost = 0;
    int heuristicCost = 0;
};

#endif //ASTARALGORITHM_NODE_H
