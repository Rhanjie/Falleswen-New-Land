#include "Hud.h"

Hud::Hud(sf::RenderTarget &target, sf::RenderWindow &window) :
    GUI(target, font), RenderWindow(window)
{
    isMapHovered = 0;
}

void Hud::init(Map& map, sf::Vector2u windowSize, PlayerData &playerData)
{
    font.loadFromFile("assets/fonts/Roboto-Regular.ttf");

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
    Interface::UserInterface::SetupLuaCallbacks(ResourceManager::getInstance().getLuaHandle());
}

void Hud::updateSize(sf::Vector2u windowSize) {
    this->windowSize = windowSize;
}

void Hud::processEvent(const sf::Event &event) {
    if (playerData->getCityHall() != nullptr) {

    }

    // TODO The map will zoom-in and out properly now, although it seems like the
    // scroll input isn't correctly discarded along with the rest of the events.
    // The camera is also moving around.
    if (event.type == sf::Event::MouseWheelScrolled && isMapHovered)
    {
        if (event.mouseWheelScroll.delta > 0.0f)
        {
            minimap.scale(1.1f);
        }

        if (event.mouseWheelScroll.delta < 0.0f)
        {
            minimap.scale(0.9f);
        }
    }

    GUI.DispatchEvent(event);
}

void Hud::UpdateAndDraw(float deltaTime, sf::Vector2f mousePosition) {
    GUI.Begin();

    //TODO: Wywalic kiedy arc naprawi slowmotion w myszce
    GUI.CursorPosition = mousePosition;
    
    if (GUI.BeginWindow("MAP", sf::FloatRect(windowSize.x - 205.0f, windowSize.y - 205.0f, 200.0f, 200.0f)))
    {
        isMapHovered = GUI.GetWindowRect().contains(mousePosition);
        GUI.AutoImage(minimap.getSprite().getTexture(), sf::Color::White, minimap.getSprite().getTextureRect());  
        GUI.EndWindow();
    }

    static int32_t IsDebugWindowOpen = 1; // TODO Move it out to the class members
    if (GUI.BeginWindow("BAR", sf::FloatRect(0.0f, 0.0f, windowSize.x, 20.0f), Interface::WindowStyle::NoTitlebar))
    {
        if (GUI.AutoButton(100.0f, 20.0f, "Research"))
        {
            ResearchWndOpen = !ResearchWndOpen;
        }

        if(GUI.AutoButton(100.0f, 20.0f, "Menu"))
        {
            menuButtonStatus = MAIN_MENU;

            // TODO The flag should be modified correctly now, but it still needs to be handled externally to actually work!
            assert(0);
        }

        if (GUI.AutoButton(100.0f, 20.0f, "Debug"))
        {
            IsDebugWindowOpen = !IsDebugWindowOpen;
        }
        
        GUI.Space(25.0f);

        GUI.AutoImage(&ResourceManager::getTexture("iconResourceMoney"));
        GUI.AutoTextFormat("%i   ", playerData->getMoney());

        GUI.AutoImage(&ResourceManager::getTexture("iconResourceWood"));
        GUI.AutoTextFormat("%i   ", playerData->getResource("wood"));

        GUI.AutoImage(&ResourceManager::getTexture("iconResourceStone"));
        GUI.AutoTextFormat("%i   ", playerData->getResource("stone"));

        GUI.EndWindow();
    }

    if (GUI.BeginWindow("BUILDINGS", sf::FloatRect(5.0f, (windowSize.y - 70.0f), 250.0f, 65.0f), Interface::WindowStyle::Scrollbar))
    {
        for (auto item : unlocked_items)
        {
            if (GUI.AutoButton(item.name.c_str(), &item.texture))
            {
                map->getInteraction().setChosenObject(item.name);
            }

            GUI.Tooltip(item.name.c_str());
        }

        GUI.EndWindow();
    }

    if(target)
    {
        if (GUI.BeginWindow("SELECTION", sf::FloatRect((windowSize.x / 2.0f) - (300.0f / 2.0f), windowSize.y - 100.0f, 300.0f, 95.0f), Interface::WindowStyle::Modal))
        {
            GUI.Text(sf::FloatRect(5.0f, 5.0f, 0.0f, 0.0f), target->getName().c_str());
            GUI.Text(sf::FloatRect(10.0f, 24.0f, 0.0f, 0.0f), target->getDesc().c_str());
            GUI.BeginView(5.0f, 45.0f, 290.0f, 45.0f, 0.0f);
            target->drawUI(&GUI);
            GUI.EndView();
            GUI.Image(sf::FloatRect(232.0f, 10.0f, 45.0f, 45.0f), target->getSprite().getTexture());
            GUI.EndWindow();
        }
    }

    if (ResearchWndOpen)
    {
        if(GUI.BeginWindow("RESEARCH", sf::FloatRect((windowSize.x / 2.0f) - (400.0f / 2.0f), (windowSize.y / 2.0f) - (279.0f / 2.0f), 400.0f, 279.0f), Interface::WindowStyle::Modal | Interface::WindowStyle::Scrollbar | Interface::WindowStyle::Resizable))
        {
            for (auto const& [index, element] : researchTree->getElements())
            {
                element->update(0.0f, GUI);
            }

            ResearchElement *element = researchTree->getChosenElement();
            if (element)
            {
                GUI.Text(sf::FloatRect(8.0f, 5.0f, 0.0f, 0.0f), element->getDesc().c_str());
            }

            researchTree->setChosenElement(0);

            GUI.EndWindow();
        }
    }

    if (IsDebugWindowOpen)
    {
        if (GUI.BeginWindow("DEBUG", sf::FloatRect(50.0f, 50.0f, 200.0f, 400.0f), Interface::WindowStyle::Modal))
        {
            // TODO vertical layouts
            float x = 5.0f;
            float w = GUI.GetWindowSize().x - (x * 2.0f);
            float y = 5.0f;
            float h = 20.0f;
            float spacing = 1.0f;
            float adv = h + spacing;

            if(GUI.Button(x, y, w, h, "toggle camera"))
            {
                enableDebugCamera = !enableDebugCamera;
            }
            GUI.Tooltip("you can press shift + WASD to move it around!");
            y += adv;

            GUI.TextFormat(sf::FloatRect(x, y, 0.0f, 0.0f), "FPS %i", rand() % 60);
            y += adv;

            GUI.EndWindow();
        }
    }

    GUI.End();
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

bool Hud::isEnableDebugCamera() const {
    return enableDebugCamera;
}

int32_t Hud::ShouldDiscardInput()
{
    return GUI.ShouldDiscardMouseInput();
}