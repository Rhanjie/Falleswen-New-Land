#include "ResearchTree.h"

ResearchTree::ResearchTree(UIWindow *window) {
    this->window = window;

    this->loadScript();
}

void ResearchTree::loadScript() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->script_file("assets/scripts/Research.lua");

    if ((*lua)["Research"] != sol::nil) {
        sol::table table = (*lua)["Research"];

        for(auto& pair : table) {
            std::string id = pair.first.as<std::string>();
            sf::FloatRect rect = sf::FloatRect(randInt(10, 500), window->rect.height / 2, elementSize.x, elementSize.y);

            elements[id] = new ResearchElement(id, rect, window, lua);
        }

        for(auto& [id, element] : elements) {
            if (table[id]["parents"] != sol::nil) {
                sol::table parents = table[element->getId()]["parents"];

                for(auto& pair : parents) {
                    std::string parentId = pair.second.as<std::string>();
                    element->addParent(elements[parentId]);
                }
            }
        }
    }
}

std::map<std::string, ResearchElement*> &ResearchTree::getElements() {
    return elements;
}

