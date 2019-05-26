#include "ResearchTree.h"

ResearchTree::ResearchTree(UIWindow *window) {
    this->window = window;

    this->loadElements();
}

void ResearchTree::loadElements() {
    //ResourceManager::getLua();

    elements.emplace_back(new ResearchElement(window,
            sf::FloatRect(10, window->rect.height / 2, buttonSize.x, buttonSize.y),
            ResearchElement::SUMMER, &ResourceManager::getTexture("research_1")));

    //TODO: Load from lua file
    /*elements.emplace_back(new ResearchElement(window,
            sf::FloatRect(10, window->rect.height / 2, 80, 80),
            &ResourceManager::getTexture("research_1")));

    elements.emplace_back(new ResearchElement(window,
            sf::FloatRect(100, window->rect.height / 2, 80, 80),
            &ResourceManager::getTexture("research_1")));

    elements.back()->parents.emplace_back(elements.back() - 1);
    (elements.back() - 1)->childrens.emplace_back(elements.back());*/
}

std::vector<ResearchElement *> &ResearchTree::getElements() {
    return elements;
}

