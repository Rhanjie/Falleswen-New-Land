#include "ResearchTree.h"

ResearchTree::ResearchTree(UIWindow *window) {
    this->window = window;

    this->loadScript();
}

void ResearchTree::loadScript() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->script_file("assets/scripts/Research.lua");

    if ((*lua)["research"] != sol::nil) {
        sol::table table = (*lua)["research"];

        for(const auto& [rawId, data] : table) {
            std::string id = rawId.as<std::string>();
            sf::FloatRect rect = sf::FloatRect(30, window->rect.height / 2, elementSize.x, elementSize.y);

            sol::table elementData = (*lua)["research"][id];
            elements[id] = new ResearchElement(id, rect, window, elementData);
        }

        for(auto& [id, element] : elements) {
            if (table[id]["parents"] != sol::nil) {
                sol::table parents = table[element->getId()]["parents"];

                for(auto& pair : parents) {
                    std::string parentId = pair.second.as<std::string>();
                    element->addParent(elements[parentId]);

                    elements[parentId]->addChildren(element);
                }

                element->updatePosition();
            }
        }
    }
}

std::map<std::string, ResearchElement*> &ResearchTree::getElements() {
    return elements;
}

