#include "Hud.h"

#include <time.h>
#include "debug.hpp"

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
    using namespace Interface;
    using namespace WindowStyle;
    
    GUI.Begin(mousePosition);

    if (GUI.BeginWindow("MINIMAP", sf::FloatRect(windowSize.x - 205.0f, windowSize.y - 205.0f, 200.0f, 200.0f)))
    {
        isMapHovered = GUI.GetWindowRect().contains(mousePosition);
        GUI.AutoImage(minimap.getSprite().getTexture(), sf::Color::White, minimap.getSprite().getTextureRect());  
        GUI.EndWindow();
    }

    // TODO Handle the toggle hotkeys on the library side?

    // TODO A way to set the size of an automatic layout element.
    if (GUI.BeginWindow("BAR", sf::FloatRect(0.0f, 0.0f, windowSize.x, 20.0f), Interface::WindowStyle::NoTitlebar))
    {
        if(GUI.AutoButton(100.0f, 20.0f, "MAIN MENU"))
        {
            menuButtonStatus = MAIN_MENU;

            // TODO The flag should be modified correctly now, but it still needs to be handled externally to actually work!
        }

        WindowIterator it = GUI.GetWindowList();
        for (int32_t index = 0; index < it.count; index++)
        {
            Window *window = it.windows + index;
            if(window->Name != "BAR")
            {
                if (GUI.AutoButton(100.0f, 20.0f, window->Name))
                {
                    window->Closed = !window->Closed;
                }
            }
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

    if (GUI.BeginWindow("BUILDINGS", sf::FloatRect(5.0f, (windowSize.y - 70.0f), 400.0f, 65.0f), Interface::WindowStyle::Scrollbar))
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

    if(GUI.BeginWindow("RESEARCH", sf::FloatRect((windowSize.x / 2.0f) - (400.0f / 2.0f), (windowSize.y / 2.0f) - (279.0f / 2.0f), 400.0f, 279.0f), Modal | Scrollbar | Resizable | MinimizeButton))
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

    if (GUI.BeginWindow("DEBUG", sf::FloatRect(50.0f, 50.0f, 200.0f, 200.0f), Modal | MinimizeButton))
    {
        // TODO vertical layouts
        float x = 5.0f;
        float w = GUI.GetWindowSize().x - (x * 2.0f);
        float y = 5.0f;
        float h = 20.0f;
        float spacing = 1.0f;
        float adv = h + spacing;

        if(GUI.Button(x, y, w, h, "Toggle Camera")) {
            enableDebugCamera = !enableDebugCamera;
        }

        GUI.Tooltip("You can press shift + WASD to move it around!");
        y += adv;

        GUI.TextFormat(sf::FloatRect(x, y, 0.0f, 0.0f), "FPS %i", DeltaTime::getFps());
        y += adv;

        static char buffer[64] = ">";
        if (GUI.InputField(x, y, w, h, "Input", 64, buffer)) {
            printf("%s", buffer);
            memset(buffer, 0, 64);
            strcpy(buffer, ">");
        }
        y += adv;
        
        y+= adv;
        GUI.Text(sf::FloatRect(x, y, 0.0f, 0.0f), "Map Settings");
        y += adv;

        {
            const char *fields[] =
            {
                "CONTINENTS",
                "LAKES",
                "ISLANDS",
                "DESERT"
            };
            static int32_t index = 0;
            index = GUI.ComboBox(x, y, w, h, "Type", fields, sizeof(fields) / sizeof(const char *), index);
            y += adv;
        }

        {
            const char *fields[] =
            {
                "SMALL",
                "MEDIUM",
                "BIG",
                "HUGE"
            };
            static int32_t index = 0;
            index = GUI.ComboBox(x, y, w, h, "Size", fields, sizeof(fields) / sizeof(const char *), index);
            y += adv;
        }

        {
            const char *fields[] =
            {
                "LITTLE",
                "NORMAL",
                "RICH",
            };
            static int32_t index = 0;
            index = GUI.ComboBox(x, y, w, h, "Resources", fields, sizeof(fields) / sizeof(const char *), index);
            y += adv;
        }

        GUI.EndWindow();
    }

    sf::FloatRect rect = sf::FloatRect(150.0f, 150.0f, 350.0f, 190.0f);
    if (GUI.BeginWindow("TERMINAL", rect, Modal | MinimizeButton)) {
        static char TerminalLines[64][64];
        static int32_t LineCount = 0;

        float padding = 5.0f;
        float x = padding;
        float width = GUI.GetWindowSize().x - padding * 2;
        float y = 10.0f;

        {
            float scroll_width = 15.0f;
            float height = 150.0f;
            GUI.BeginView(x, y, width - scroll_width, height, 0.0f);
            float text_y = height - 15.0f;
            for (int32_t index = LineCount - 1; index >= 0; index--)
            {
                GUI.Text(sf::FloatRect(5.0f, text_y, 0, 0), TerminalLines[index]);
                text_y -= 15.0f;
                if (text_y < 0.0f)
                {
                    break;
                }
            }
            GUI.EndView();

            sf::FloatRect scrollbarRect = sf::FloatRect((x + width) - scroll_width, y, scroll_width, height);
            sf::Color scrollbarColor = sf::Color(64, 64, 64);

            //TODO: Fake vertical scrollbar
            GUI.Image(scrollbarRect, 0, scrollbarColor);
            y += height + 5;
        }

        static char buffer[256] = ">";
        if (GUI.InputField(x, y, width, 20.0f, "Input", 256, buffer)) {
            {
                char line[0x200] = {};
                time_t tim = time(0);
                const tm *tm_info = localtime(&tim);
                buffer[0] = ' ';
                strftime(line, 0x200, "> (%H:%M:%S)", tm_info);
                strcat(line, buffer);
                strcpy(TerminalLines[LineCount++], line);
            }

            memset(buffer, 0, 256);
            strcpy(buffer, ">");
        }
        
        GUI.EndWindow();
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

Hud::MenuButtonStatus Hud::getMenuButtonStatus() {
    return menuButtonStatus;
}
