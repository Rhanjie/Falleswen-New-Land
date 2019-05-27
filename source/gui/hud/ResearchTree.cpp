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
            elements.emplace_back(new ResearchElement(id, window, lua));
        }
    }
}

std::vector<ResearchElement *> &ResearchTree::getElements() {
    return elements;
}

