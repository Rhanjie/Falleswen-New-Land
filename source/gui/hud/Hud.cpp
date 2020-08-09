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

    if (event.type == sf::Event::MouseWheelScrolled)
    {
        if(event.mouseWheelScroll.delta > 0.0f)
        {
            minimap.scale(1.1f);
        }

        if(event.mouseWheelScroll.delta < 0.0f)
        {
            minimap.scale(0.9f);
        }
    }

    GUI.DispatchEvent(event);
}

void Hud::update(float deltaTime) {
    GUI.Update();

    if (GUI.BeginWindow("1", sf::FloatRect(25.0f, 25.0f, 300.0f, 300.0f)))
    {
        GUI.Image(sf::FloatRect(sf::Vector2f(0.0f, 0.0f), GUI.GetWindowSize()), minimap.getSprite().getTexture());  
        GUI.EndWindow();
    }

#if 0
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
#endif

    if (GUI.BeginWindow("4", sf::FloatRect(50.0f, 50.0f, 350.0f, 65.0f)))
    {
        float window_width = GUI.GetWindowSize().x;
        scrollValue = GUI.ScrollbarH(sf::FloatRect(0.0f, 51.0f, window_width, 15.0f), "Scroll", 600.0f, window_width, scrollValue);

        float scroll_offset = scrollValue * window_width;

        {
            sf::FloatRect at = sf::FloatRect(0.0f, 0.0f, 50.0f, 50.0f);
            at.left -= scroll_offset;

            for (int32_t index = 0; index < unlocked_items.size(); index++)
            {
                BuildMenuItem *item = &unlocked_items[index];
                if (GUI.Button(at, item->name.c_str(), &item->texture))
                {
                    map->getInteraction().setChosenObject(item->name);
                }

                at.left += at.width;
            }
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