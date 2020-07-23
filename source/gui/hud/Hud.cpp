#include "Hud.h"

void Hud::init(Map& map, sf::Vector2u windowSize, PlayerData &playerData) {
    this->SetupDefaultTheme();

    memset(&win_layout, 0, sizeof(win_layout));

    sf::Vector2u minimap_size = sf::Vector2u(210, 210);
    minimap.setMinimapSize(minimap_size);
    minimap.generateImage(map, windowSize);

    this->playerData = &playerData;
    this->map = &map;
    this->target = nullptr;
    this->researchTree = new ResearchTree();
    this->researchTree->setPointersForLua(this->playerData);

    unlocked_items.clear();
    pushBuildMenuItem("cityHall", "icon_cityhall");

    menuButtonStatus = NONE;
    debugMode = true;
}

void Hud::updateSize(sf::Vector2u windowSize) {
}

void Hud::processEvent(const sf::Event &event) {
    if (playerData->getCityHall() != nullptr) {

    }
}

void Hud::update(float deltaTime) {
    //playerData->getMessageLog().update(deltaTime, win_layout.log);
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {

}

void Hud::SetupDefaultTheme() {

}

void Hud::pushBuildMenuItem(const std::string &name, const std::string &texture_name) {
    unlocked_items.push_back({ name, ResourceManager::getTexture(texture_name) });
}

void Hud::setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building) {
    target = building;
}

bool Hud::interact(Map& map, sf::Vector2f mousePosition) {
    return false;
}

Minimap &Hud::getMinimap() {
    return minimap;
}

void Hud::resetBuildingsList() {
    unlocked_items.clear();
    pushBuildMenuItem("delete", "icon_delete");
}

void Hud::setStatement(const std::string &message) {

}

void Hud::TestUI() {

}

bool Hud::isEnableDebugCamera() {
    return enableDebugCamera;
}