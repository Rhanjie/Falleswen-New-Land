#ifndef IZOGAME_RESEARCHTREE_H
#define IZOGAME_RESEARCHTREE_H

#include <sol.hpp>
#include "ResearchElement.h"

class ResearchTree{
public:
    explicit ResearchTree(UIWindow *window);

    std::vector<ResearchElement*> &getElements();

private:
    UIWindow *window = nullptr;
    std::vector<ResearchElement*>elements;

    sf::Vector2f elementSize = vec2(80.0f, 80.0f);

    void loadScript();
};

#endif //IZOGAME_RESEARCHTREE_H
