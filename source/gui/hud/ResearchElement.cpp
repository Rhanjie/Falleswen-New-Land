#include "ResearchElement.h"

ResearchElement::ResearchElement(const std::string &id, sf::FloatRect rect, UIWindow *window, sol::table& data) {
    this->id = id;
    this->window = window;
    this->type = Type::SUMMER; //data["type"];
    this->rect = rect;

    this->loadFromLua(data);
}

void ResearchElement::loadFromLua(sol::table& data) {
    if (data["name"] != sol::nil)
        name = data["name"];

    if (data["desciption"] != sol::nil)
        desc = data["desciption"];

    if (data["texture"] != sol::nil)
        texture = &ResourceManager::getTexture(data["texture"]);

    if (data["effect"] != sol::nil)
        effectFunction = data["effect"];
}

void ResearchElement::update() {
    sf::Vector2f windowSize = vec2(window->rect.width, window->rect.height);

    if(UIButton(window, rect, "", &ResourceManager::getTexture("research"), nullptr))
        this->activate();

    sf::Color color = sf::Color(255, 255, 255, 30);
    if (isActive)
        color = sf::Color(255, 255, 255, 255);

    UIImage(window, rect, *texture, nullptr, color);
    UILabel(window, sf::Vector2f(rect.left, rect.top + 80), name);


    /*sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(rect.left, rect.top)),
            sf::Vertex(sf::Vector2f(parent->rect.left, 1parent->rect.top))
    };*/

    //window.draw(line, 2, sf::Lines);
}

void ResearchElement::updatePosition() {
    int maxCol = 0;

    for (auto& parent : parents) {
        if (maxCol < parent->getCol())
            maxCol = parent->getCol();
    }

    col = maxCol + 1;
    checked = true;

    rect.left = 30 + (col - 1) * rect.width * 2;


    /*int maxRow = 0;
    for (auto& parent : parents) {
        if (maxRow < parent->getChildrens().size())
            maxRow = (int)parent->getChildrens().size();
    }
    */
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

    if (effectFunction) {
        auto result = effectFunction();

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found method body in lua script");
}

void ResearchElement::addParent(ResearchElement *parent) {
    parents.emplace_back(parent);
}

void ResearchElement::addChildren(ResearchElement *children) {
    childrens.emplace_back(children);
}

std::vector<ResearchElement *> &ResearchElement::getParents() {
    return parents;
}

std::vector<ResearchElement *> &ResearchElement::getChildrens() {
    return childrens;
}

std::string ResearchElement::getId() {
    return id;
}

ResearchElement::Type ResearchElement::getType() {
    return type;
}

int ResearchElement::getCol() {
    return col;
}

bool ResearchElement::isChecked() {
    return checked;
}

bool ResearchElement::checkIfParentsAreActive() {
    for(auto& parent : this->getParents()) {
        if (!parent->isChecked()) {
            return false;
        }
    }

    return true;
}

int ResearchElement::getRow() {
    return row;
}
