#include "ResearchElement.h"
#include "ResearchTree.h"

ResearchElement::ResearchElement(const std::string &id, sf::FloatRect rect, UIWindow *window, sol::table& data, ResearchTree* tree) {
    this->id = id;
    this->window = window;
    this->type = Type::SUMMER; //data["type"];
    this->rect = rect;
    this->tree = tree;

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
}

//TODO: Improve or change this system
void ResearchElement::updatePosition() {
    int maxLevel = 0;

    for (auto& parent : parents) {
        if (maxLevel < parent->getLevel())
            maxLevel = parent->getLevel();
    }

    level = maxLevel + 1;
    checked = true;

    rect.left = 30 + (level - 1) * rect.width * 2;

    int size = (int)childrens.size();
    if (size > 1) {
        for(int i = 0; i < size; i++) {
            int height = ((int)getChildrens()[i]->rect.height - 20) * 2;

            getChildrens()[i]->rect.top = rect.top;
            getChildrens()[i]->rect.top += i * height;
            getChildrens()[i]->rect.top -= (size / 2) * height;
        }
    }

    else if (size == 1)
        getChildrens()[0]->rect.top = rect.top;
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
    if (effectFunction) {
        auto result = effectFunction(tree->getData());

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

int ResearchElement::getLevel() {
    return level;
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
