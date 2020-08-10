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

    // Minimap
    if (GUI.BeginWindow("1", sf::FloatRect(25.0f, 25.0f, 300.0f, 300.0f)))
    {
        GUI.Image(sf::FloatRect(sf::Vector2f(0.0f, 0.0f), GUI.GetWindowSize()), minimap.getSprite().getTexture());  
        GUI.EndWindow();
    }

    // Research
    if(GUI.BeginWindow("2", sf::FloatRect(100.0f, 100.0f, 400.0f, 400.0f)))
    {
        {
            float h = 10.0f;
            float w = GUI.GetWindowSize().x;
            float y = GUI.GetWindowSize().y - h;
            researchScroll = GUI.ScrollbarH(sf::FloatRect(0.0f, y, w, h), "Scroll", w + 200.0f, w, researchScroll);
        }
        
        for (auto const& [index, element] : researchTree->getElements())
        {
            element->update(-researchScroll, GUI);
        }

        GUI.EndWindow();
    }

    // Menu
    if (GUI.BeginWindow("3", sf::FloatRect(250.0f, 15.0f, 120.0f, 64.0f)))
    {
        float w = GUI.GetWindowSize().x;
        float h = 16.0f;
        float y = 0.0f;
        float advance = h;

        if (GUI.Button(sf::FloatRect(0.0f, y, w, h), "Return to menu"))
        {
            menuButtonStatus = MAIN_MENU;
        }
        y += advance;

        if (GUI.Button(sf::FloatRect(0.0f, y, w, h), "Exit"))
        {
            menuButtonStatus = EXIT;
        }
        y += advance;

        if (GUI.Button(sf::FloatRect(0.0f, y, w, h), "Save"))
        {
            menuButtonStatus = SAVE;
        }
        y += advance;

        if (GUI.Button(sf::FloatRect(0.0f, y, w, h), "Load"))
        {
            menuButtonStatus = LOAD;
        }
        y += advance;

        GUI.EndWindow();
    }

    // Buildings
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