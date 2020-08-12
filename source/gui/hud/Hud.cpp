#include "Hud.h"

Hud::Hud(sf::RenderTarget &target) :
    GUI(target, font)
{

}

void Hud::init(Map& map, sf::Vector2u windowSize, PlayerData &playerData)
{
    font.loadFromFile("assets/fonts/Roboto-Light.ttf");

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

void Hud::UpdateAndDraw(float deltaTime) {
    GUI.Begin();

#if 1
    if (GUI.BeginWindow("MAP", sf::FloatRect(25.0f, 25.0f, 300.0f, 300.0f)))
    {
        GUI.Image(sf::FloatRect(sf::Vector2f(0.0f, 0.0f), GUI.GetWindowSize()), minimap.getSprite().getTexture());  
        GUI.EndWindow();
    }

    if(GUI.BeginWindow("RESEARCH", sf::FloatRect(100.0f, 100.0f, 400.0f, 279.0f),
        Interface::Window_Style_Modal))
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

        {
            ResearchElement *element = researchTree->getChosenElement();
            if (element)
            {
                GUI.Text(sf::FloatRect(8.0f, 5.0f, 0.0f, 0.0f), element->getDesc().c_str());
            }

            researchTree->setChosenElement(0);
        }

        GUI.EndWindow();
    }

    // Menu
#if 0
    if (GUI.BeginWindow("MENU", sf::FloatRect(250.0f, 15.0f, 120.0f, 64.0f)))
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
#endif
#if 0
    if (GUI.BeginWindow("RESOURCES", sf::FloatRect(5.0f, 5.0f, 250.0f, 25.0f)))
    {
        GUI.Textf(sf::FloatRect(3.0f, 3.0f, 0.0f, 0.0f),
            "Money %i, Wood %i, Stone %i",
            playerData->getMoney(),
            playerData->getResource("wood"),
            playerData->getResource("stone"));

        GUI.EndWindow();
    }
#endif

    // Buildings
    if (GUI.BeginWindow("BUILDINGS", sf::FloatRect(50.0f, 50.0f, 350.0f, 65.0f)))
    {
        {
            float h = 10.0f;
            float w = GUI.GetWindowSize().x;
            float y = GUI.GetWindowSize().y - h;
            scrollValue = GUI.ScrollbarH(sf::FloatRect(0.0f, y, w, h), "Scroll", w + 200.0f, w, scrollValue);
        }

        float scroll_offset = scrollValue * GUI.GetWindowSize().x;

        {
            sf::FloatRect at = sf::FloatRect(0.0f, 0.0f, 55.0f, 55.0f);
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
#endif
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

bool Hud::isEnableDebugCamera() {
    return enableDebugCamera;
}

int32_t Hud::ShouldDiscardInput(void)
{
    return GUI.ShouldDiscardMouseInput();
}