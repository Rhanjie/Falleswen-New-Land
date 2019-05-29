#ifndef IZOGAME_RESEARCHTREE_H
#define IZOGAME_RESEARCHTREE_H

#include <sol.hpp>
#include "ResearchElement.h"

class ResearchTree{
public:
    explicit ResearchTree(UIWindow *window);

    std::map<std::string, ResearchElement*> &getElements();

private:
    UIWindow *window = nullptr;
    std::map<std::string, ResearchElement*>elements;

    sf::Vector2f elementSize = vec2(80.0f, 80.0f);

    void loadScript();
    void updateAllPositions(ResearchElement* element);
};

#endif //IZOGAME_RESEARCHTREE_H
