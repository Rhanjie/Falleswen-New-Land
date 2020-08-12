#include "Hud.h"

Hud::Hud(sf::RenderTarget &target) :
    GUI(target, font)
{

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
}

void Hud::updateSize(sf::Vector2u windowSize) {
    this->windowSize = windowSize;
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
    if (GUI.BeginWindow("MAP", sf::FloatRect(windowSize.x - 205.0f, windowSize.y - 205.0f, 200.0f, 200.0f)))
    {
        GUI.Image(sf::FloatRect(sf::Vector2f(0.0f, 0.0f), GUI.GetWindowSize()), minimap.getSprite().getTexture());  
        GUI.EndWindow();
    }

    if(ResearchWindowEnabled)
    {
        if(GUI.BeginWindow("RESEARCH", sf::FloatRect((windowSize.x / 2.0f) - (400.0f / 2.0f),
            (windowSize.y / 2.0f) - (279.0f / 2.0f), 400.0f, 279.0f), Interface::Window_Style_Modal))
        {
            {
                float h = 10.0f;
                float w = GUI.GetWindowSize().x;
                float y = GUI.GetWindowSize().y - h;
                researchScroll = GUI.ScrollbarH(sf::FloatRect(0.0f, y, w, h), "Scroll", 600.0f, w, researchScroll);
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
    }

    // Buildings
    if (GUI.BeginWindow("BUILDINGS", sf::FloatRect(5.0f, (windowSize.y - 70.0f), 350.0f, 65.0f)))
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

    if (GUI.BeginWindow("BAR", sf::FloatRect(0.0f, 0.0f, windowSize.x, 20.0f), Interface::Window_Style_NoTitlebar))
    {
        float x = 15.0f;
        if (GUI.Button(sf::FloatRect(x, 0.0f, 100.0f, 15.0f), "RESEARCH [R]"))
        {
            ResearchWindowEnabled = !ResearchWindowEnabled;
        }
        x+= 130.0f;

        GUI.Image(sf::FloatRect(x, 0.0f, 20.0f, 20.0f), &ResourceManager::getTexture("iconResourceMoney"));
        GUI.Textf(sf::FloatRect(x + 25.0f, 0.0f, 0.0f, 0.0f), "%05i", playerData->getMoney());
        x += 75.0f;

        GUI.Image(sf::FloatRect(x, 0.0f, 20.0f, 20.0f), &ResourceManager::getTexture("iconResourceWood"));
        GUI.Textf(sf::FloatRect(x + 25.0f, 0.0f, 0.0f, 0.0f), "%05i", playerData->getResource("wood"));
        x += 75.0f;

        GUI.Image(sf::FloatRect(x, 0.0f, 20.0f, 20.0f), &ResourceManager::getTexture("iconResourceStone"));
        GUI.Textf(sf::FloatRect(x + 25.0f, 0.0f, 0.0f, 0.0f), "%05i", playerData->getResource("stone"));
        x += 75.0f;

        GUI.EndWindow();
    }

    if(target)
    {
        if (GUI.BeginWindow("SELECTION", sf::FloatRect((windowSize.x / 2.0f) - (300.0f / 2.0f), windowSize.y - 70.0f, 300.0f, 65.0f), Interface::Window_Style_Modal))
        {
            GUI.Text(sf::FloatRect(5.0f, 5.0f, 0.0f, 0.0f), target->getName().c_str());
            GUI.Text(sf::FloatRect(10.0f, 24.0f, 0.0f, 0.0f), target->getDesc().c_str());
            GUI.Image(sf::FloatRect(232.0f, 10.0f, 45.0f, 45.0f), target->getSprite().getTexture());
            GUI.EndWindow();
        }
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