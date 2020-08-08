#include "Hud.h"

Hud::~Hud(void) {
    GUI.Free();
}

void Hud::init(Map& map, sf::Vector2u windowSize, PlayerData &playerData) {
    font.loadFromFile("assets/fonts/Roboto-Light.ttf");

    GUI.Initialize();
    GUI.SetDefaultFont(font);

    this->SetupDefaultTheme();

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

    this->windowSize = windowSize;
}

void Hud::updateSize(sf::Vector2u windowSize) {
}

void Hud::processEvent(const sf::Event &event) {
    if (playerData->getCityHall() != nullptr) {

    }

    GUI.DispatchEvent(event);
}

void Hud::update(float deltaTime) {
    GUI.Update();

    if (GUI.BeginWindow("1", sf::FloatRect(25.0f, 25.0f, 300.0f, 300.0f)))
    {
        GUI.EndWindow();
    }

    if (GUI.BeginWindow("2", sf::FloatRect(95.0f, 45.0f, 85.0f, 85.0f)))
    {
        if (GUI.Button(sf::FloatRect(5.0f, 5.0f, 65.0f, 17.0f), "Button 1"))
        {

        }

        if (GUI.Button(sf::FloatRect(5.0f, 25.0f, 65.0f, 17.0f), "Button 2"))
        {

        }

        GUI.EndWindow();
    }

    if (GUI.BeginWindow("3", sf::FloatRect(255.0f, 25.0f, 300.0f, 120.0f)))
    {
        if (GUI.Button(sf::FloatRect(25.0f, 25.0f, 50.0f, 50.0f), "Button 1"))
        {
            
        }

        GUI.EndWindow();
    }

    if (GUI.BeginWindow("4", sf::FloatRect(50.0f, 50.0f, 150.0f, 250.0f)))
    {
        sf::Vector2f size(GUI.GetWindowSize().x, 17.0f);
        
        float y = 0.0f;
        for (int32_t index = 0; index < unlocked_items.size(); index++)
        {
            BuildMenuItem *item = &unlocked_items[index];
            if (GUI.Button(sf::FloatRect(sf::Vector2f(0.0f, y), size), item->name.c_str()))
            {
                map->getInteraction().setChosenObject(item->name);
            }

            y += size.y;
        }

        GUI.EndWindow();
    }
}

void Hud::Draw(sf::RenderTarget& target)
{
    GUI.Draw(target);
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

bool Hud::isEnableDebugCamera() {
    return enableDebugCamera;
}

int32_t Hud::ShouldDiscardInput(void)
{
    return GUI.ShouldDiscardMouseInput();
}