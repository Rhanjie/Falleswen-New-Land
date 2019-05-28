#include "ResearchElement.h"

ResearchElement::ResearchElement(const std::string &id, sf::FloatRect rect, UIWindow *window, sol::state *lua) {
    sol::table data = (*lua)["Research"][id];

    this->id = id;
    this->window = window;
    this->name = data["name"];
    this->desc = data["desciption"];
    this->type = Type::SUMMER; //data["type"];
    this->rect = rect;
    this->texture = &ResourceManager::getTexture(data["texture"]);
}

void ResearchElement::update() {
    sf::Vector2f windowSize = vec2(window->rect.width, window->rect.height);

    if(UIButton(window, rect, "", &ResourceManager::getTexture("research"), nullptr))
        this->activate();

    if (isActive) {
        sf::FloatRect rect2 = sf::FloatRect(0, 0, 80, 80);
        UIImage(window, rect, *texture, &rect2);
        //TODO: Change color of UIImage
    }

    UILabel(window, sf::Vector2f(rect.left, rect.top + 80), name);


    /*sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(rect.left, rect.top)),
            sf::Vertex(sf::Vector2f(parent->rect.left, 1parent->rect.top))
    };*/

    //window.draw(line, 2, sf::Lines);
}

void ResearchElement::activate() {
    if (!isActive) {
        for (auto const& parent : parents) {
            if (!parent->isActive) {
                return;
            }
        }

        isActive = true;
        this->doEffect();
    }
}

void ResearchElement::doEffect() {
    //TODO: Different effects for all research elements
}

std::string ResearchElement::getId() {
    return id;
}


ResearchElement::Type ResearchElement::getType() {
    return type;
}

void ResearchElement::addParent(ResearchElement *parent) {
    parents.emplace_back(parent);
}

void ResearchElement::addChildren(ResearchElement *children) {
    childrens.emplace_back(children);
}
