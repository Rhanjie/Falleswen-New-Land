#include "ResearchElement.h"
#include "ResearchTree.h"

ResearchElement::ResearchElement()
{

}

ResearchElement::ResearchElement(const std::string &id, sf::FloatRect rect, void *window, sol::table& data, ResearchTree* tree) {
    this->id = id;
    this->window = window;
    this->type = Type::SUMMER; //data["type"];
    this->rect = rect;
    this->tree = tree;

    this->loadFromLua(data);
}

void ResearchElement::loadFromLua(sol::table& data) {
    name = data["name"];
    desc = data["description"];

    if (data["textureName"] != sol::nil)
        texture = &ResourceManager::getTexture(data["textureName"]);

    effectFunction = data["effect"];
}

void ResearchElement::update(float scrollValue, Interface::UserInterface &GUI, GameplayEvents *events) {
    //TODO: Get content size when research tree was based on grid system
    sf::Rect fixedRect = rect;
    fixedRect.top += 115.0f;
    fixedRect.left += scrollValue * 500;

    if (GUI.Button(fixedRect.left, fixedRect.top, fixedRect.width, fixedRect.height, name.c_str(), &ResourceManager::getTexture("research")))
    {
        activate();

        events->ResearchButtonPressed = 1;
        events->ResearchedElement = name;
    }
    GUI.Tooltip(name.c_str());
    if (GUI.IsHovered())
    {
        tree->setChosenElement(this);
    }

    // NOTE There's maybe a room for an optimization here somewhere?
    // It shouldn't cause any issues as of now,
    // though it may be worth taking into consideration if the tree will
    // ever grow in the future.
    int32_t all_parents_active = 1;
    for (int32_t index = 0; index < childrens.size(); index++)
    {
        ResearchElement *element = childrens[index];

        for (auto parent : element->parents)
        {
            if (!parent->isActive)
            {
                all_parents_active = 0;
                break;
            }
        }

        sf::Color color = sf::Color(100, 100, 100, 255);
        if (all_parents_active) { color = sf::Color::White; }

        if (element->rect.top < rect.top - 50.0f)
        {
            GUI.Image(sf::FloatRect(fixedRect.left + fixedRect.width, fixedRect.top - 55.0f, 10.0f, 55.0f + 19.0f), &ResourceManager::getTexture("arrow_top"), color);
        }
        else
        {
            GUI.Image(sf::FloatRect(fixedRect.left + rect.width, fixedRect.top + ((rect.height / 2.0f) - (25.0f / 2.0f)), 10.0f, 25.0f), &ResourceManager::getTexture("arrow_bottom"), color);
        }
    }

    GUI.Image(fixedRect, texture, isActive ? sf::Color::White : sf::Color(255, 255, 255, 30));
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

    rect.left = 30 + (level - 1) * (rect.width + 10);

    int size = (int)childrens.size();
    if (size > 1) {
        for(int i = 0; i < size; i++) {
            int height = (int)getChildrens()[i]->rect.height + 10;

            getChildrens()[i]->rect.top = rect.top;
            getChildrens()[i]->rect.top += i * height;
            getChildrens()[i]->rect.top -= (size / 2) * height;
            //getChildrens()[i]->rect.top += ((size + 1) % 2) * (height / 2);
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

std::string ResearchElement::getName() {
    return name;
}

std::string ResearchElement::getDesc() {
    return desc;
}
