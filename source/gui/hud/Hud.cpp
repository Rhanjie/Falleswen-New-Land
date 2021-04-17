#include "Hud.h"
#include <time.h>

#include "../../players/behaviours/UserInteraction.h"
#include "../../players/Player.h"
#include "../../shared.h"

#include "../../EventSystem/ScenarioMode.h"

Hud::Hud(sf::RenderTarget &target, sf::RenderWindow &window) :
    GUI(target, font), RenderWindow(window) {
    isMapHovered = 0;
}

void Hud::init(Player* player, CustomScenario* scenario, sf::Vector2u windowSize, PlayerData &playerData) {
    font.loadFromFile("assets/fonts/Roboto-Regular.ttf");

    this->SetupDefaultTheme();

    sf::Vector2u minimap_size = sf::Vector2u(210, 210);
    minimap.setMinimapSize(minimap_size);
    minimap.generateImage(*player->getMapHandle(), windowSize);

    this->ScenarioMode = scenario;
    this->playerData = &playerData;
    this->player = player;
    this->target = nullptr;

    researchTree.initialize();//this->researchTree = neww ResearchTree();
    this->researchTree.setPointersForLua(this->playerData);

    unlocked_items.clear();

    menuButtonStatus = NONE;
    debugMode = true;

    this->windowSize = windowSize;
    Interface::UserInterface::SetupLuaCallbacks(ResourceManager::getInstance().getLuaHandle());

    //TODO: Need to create windows before close them
    this->UpdateAndDraw(0.0f, sf::Vector2f(0, 0));

    Interface::WindowIterator it = GUI.GetWindowList();
    for (int32_t index = 0; index < it.count; index++) {
        Interface::Window *window = it.windows + index;

        int buttonAmount = 2;
        std::string windowNames[] = {"RESEARCH", "TERMINAL"};

        for (int i = 0; i < buttonAmount; i++) {
            if (window->Name == windowNames[i]) {
                window->Closed = true;
            }
        }
    }

    MsgLines.clear();

    ResourceManager::getInstance().getLuaHandle()->new_usertype<Hud>("Hud", sol::constructors<>(),
        "PushMessage", &Hud::PushMessage);
}

void Hud::updateSize(sf::Vector2u windowSize) {
    this->windowSize = windowSize;
}

void Hud::processEvent(const sf::Event &event) {
    if (playerData->getCityHall() != nullptr) {

    }

    if (!GUI.ShouldDiscardTextInput()) {
        if (event.type == sf::Event::KeyPressed && event.key.code != sf::Keyboard::Unknown) {
            Interface::WindowIterator it = GUI.GetWindowList();

            for (int32_t index = 0; index < it.count; index++) {
                Interface::Window *window = it.windows + index;

                if (window->Key == event.key.code) {
                    window->Closed = !window->Closed;
                }
            }
        }
    }

    if (event.type == sf::Event::MouseWheelScrolled && isMapHovered) {
        if (event.mouseWheelScroll.delta > 0.0f) {
            minimap.scale(1.1f);
        }

        else if (event.mouseWheelScroll.delta < 0.0f) {
            minimap.scale(0.9f);
        }
    }

    GUI.DispatchEvent(event);
}

void Hud::UpdateAndDraw(float deltaTime, sf::Vector2f mousePosition) {
    using namespace Interface;
    using namespace WindowStyle;
    
    GUI.Begin(mousePosition);

    if (1)
    {
        if (GUI.BeginWindow("MINIMAP", sf::FloatRect(windowSize.x - 205.0f, windowSize.y - 205.0f, 200.0f, 200.0f), Interface::WindowStyle::NoTitlebar, sf::Keyboard::M))
        {
            isMapHovered = GUI.GetWindowRect().contains(mousePosition);
            GUI.AutoImage(minimap.getSprite().getTexture(), sf::Color::White, minimap.getSprite().getTextureRect());
            GUI.EndWindow();
        }

        // TODO A way to set the size of an automatic layout element.
        if (GUI.BeginWindow("BAR", sf::FloatRect(0.0f, 0.0f, windowSize.x, 20.0f), Interface::WindowStyle::NoTitlebar))
        {
            GUI.Text(sf::FloatRect(20.0f, 2.5f, 0, 0), "DEBUG MODE ENABLED, PRESS [~] TO OPEN DEBUG MENU");

            float buttonWidth = 150.0f;
            float buttonHeight = 16.0f;
            float adv = 2.0f;

            int buttonAmount = 2;
            float centerX = windowSize.x / 2 - (buttonAmount + 1) * (buttonWidth + adv) / 2;

            std::string windowNames[] = { "RESEARCH", "TERMINAL" };

            if (GUI.Button(centerX, 2, buttonWidth, buttonHeight, "MAIN MENU")) {
                menuButtonStatus = MAIN_MENU;
            }

            centerX += buttonWidth + adv;

            WindowIterator it = GUI.GetWindowList();
            for (int32_t index = 0; index < it.count; index++)
            {
                Window* window = it.windows + index;

                for (int i = 0; i < buttonAmount; i++) {
                    if (window->Name == windowNames[i]) {
                        if (GUI.Button(centerX, 2, buttonWidth, buttonHeight, window->Name)) {
                            window->Closed = !window->Closed;
                        }

                        centerX += buttonWidth + adv;
                    }
                }
            }

            centerX += 20;

            sf::FloatRect rect = sf::FloatRect(centerX, 2.5f, 0, 0);
            sf::FloatRect imageRect = sf::FloatRect(centerX, 5, 15, 10);

            GUI.Image(imageRect, &ResourceManager::getTexture("iconResourceMoney"));
            rect.left = imageRect.left + 20;
            GUI.TextFormat(rect, "%i   ", playerData->getMoney());
            imageRect.left = rect.left + 50;

            GUI.Image(imageRect, &ResourceManager::getTexture("iconResourceWood"));
            rect.left = imageRect.left + 20;
            GUI.TextFormat(rect, "%i   ", playerData->getResource("wood"));
            imageRect.left = rect.left + 50;

            GUI.Image(imageRect, &ResourceManager::getTexture("iconResourceStone"));
            rect.left = imageRect.left + 20;
            GUI.TextFormat(rect, "%i   ", playerData->getResource("stone"));
            imageRect.left = rect.left + 50;

            GUI.EndWindow();
        }

        if (GUI.BeginWindow("BUILDINGS", sf::FloatRect(5.0f, (windowSize.y - 70.0f), 400.0f, 65.0f), Interface::WindowStyle::Scrollbar | NoTitlebar, sf::Keyboard::B))
        {
            for (auto item : unlocked_items)
            {
                if (GUI.AutoButton(item.name.c_str(), &item.texture))
                {
                    player->setObjectToBuild(item.name);
                }

                GUI.Tooltip(item.name.c_str());
            }

            GUI.EndWindow();
        }

        if (target)
        {
            float selectionWidth = 400;
            float leftPadding = 60.0f;

            if (GUI.BeginWindow("SELECTION", sf::FloatRect(5.0f, windowSize.y - 100.0f, selectionWidth, 95.0f), Interface::WindowStyle::NoTitlebar))
            {
                GUI.Image(sf::FloatRect(10.0f, 22.5f, 45.0f, 45.0f), target->getSprite().getTexture());

                GUI.Text(sf::FloatRect(leftPadding + 10.0f, 5.0f, 15.0f, 0.0f), target->getName().c_str());
                GUI.Text(sf::FloatRect(leftPadding + 10.0f, 24.0f, 0.0f, 0.0f), target->getDesc().c_str());

                GUI.BeginView(leftPadding + 10.0f, 45.0f, 290.0f, 45.0f, 0.0f);
                target->drawUI(&GUI);
                GUI.EndView();

                GUI.EndWindow();
            }
        }

        if (GUI.BeginWindow("RESEARCH", sf::FloatRect((windowSize.x / 2.0f) - (400.0f / 2.0f), (windowSize.y / 2.0f) - (279.0f / 2.0f), 400.0f, 279.0f), Modal | Scrollbar | Resizable | MinimizeButton, sf::Keyboard::R))
        {
            std::map<std::string, ResearchElement>& elements = researchTree.getElements();
            for (auto it = elements.begin(); it != elements.end(); it++)
            {
                it->second.update(0.0f, GUI, &player->Events);
            }

            ResearchElement* element = researchTree.getChosenElement();
            if (element)
            {
                GUI.Text(sf::FloatRect(8.0f, 5.0f, 15.0f, 0.0f), element->getDesc().c_str());
            }

            researchTree.setChosenElement(0);

            GUI.EndWindow();
        }

        if (GUI.BeginWindow("DEBUG", sf::FloatRect(50.0f, 50.0f, 200.0f, 200.0f), Modal | MinimizeButton, sf::Keyboard::Tilde))
        {
            // TODO vertical layouts
            float x = 5.0f;
            float w = GUI.GetWindowSize().x - (x * 2.0f);
            float y = 5.0f;
            float h = 20.0f;
            float spacing = 1.0f;
            float adv = h + spacing;

            if (GUI.Button(x, y, w, h, "Toggle Camera")) {
                enableDebugCamera = !enableDebugCamera;
            }

            GUI.Tooltip("You can press shift + WASD to move it around!");
            y += adv;

            if (GUI.Button(x, y, w, h, "push message")) {
                static int32_t index = 0;
                char message[64] = "";
                sprintf(message, "message %i", index++);
                PushMessage(message);
            }
            y += adv;

            GUI.TextFormat(sf::FloatRect(x, y, 0.0f, 0.0f), "FPS: %i", DeltaTime::getFps());
            y += adv;

            static char buffer[64] = ">";
            if (GUI.InputField(x, y, w, h, "Input", 64, buffer)) {
                printf("%s", buffer);
                memset(buffer, 0, 64);
                strcpy(buffer, ">");
            }
            y += adv;

            y += adv;
            GUI.Text(sf::FloatRect(x, y, 0.0f, 0.0f), "Map Settings");
            y += adv;

            {
                const char* fields[] =
                {
                    "CONTINENTS",
                    "LAKES",
                    "ISLANDS",
                    "DESERT"
                };
                static int32_t index = 0;
                index = GUI.ComboBox(x, y, w, h, "Type", fields, sizeof(fields) / sizeof(const char*), index);
                y += adv;
            }

            {
                const char* fields[] =
                {
                    "SMALL",
                    "MEDIUM",
                    "BIG",
                    "HUGE"
                };
                static int32_t index = 0;
                index = GUI.ComboBox(x, y, w, h, "Size", fields, sizeof(fields) / sizeof(const char*), index);
                y += adv;
            }

            {
                const char* fields[] =
                {
                    "LITTLE",
                    "NORMAL",
                    "RICH",
                };
                static int32_t index = 0;
                index = GUI.ComboBox(x, y, w, h, "Resources", fields, sizeof(fields) / sizeof(const char*), index);
                y += adv;
            }

            GUI.EndWindow();
        }

        sf::FloatRect rect = sf::FloatRect(150.0f, 150.0f, 350.0f, 190.0f);
        if (GUI.BeginWindow("TERMINAL", rect, Modal | MinimizeButton, sf::Keyboard::T)) {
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
                    const tm* tm_info = localtime(&tim);
                    buffer[0] = ' ';
                    strftime(line, 0x200, "> (%H:%M:%S)", tm_info);
                    strcat(line, buffer);
                    strcpy(TerminalLines[LineCount++], line);
                    PushMessage(line);
                }

                memset(buffer, 0, 256);
                strcpy(buffer, ">");
            }

            GUI.EndWindow();
        }

        // messagelog
        {
            static constexpr float MESSAGE_LIFETIME = 5.0f;
            const float FADEIN = 0.5f;
            const float FADEOUT = 1.0f;

            ElapsedTime += deltaTime;
            if (MsgLines.size() > 0)
            {
                MessageLogLine* line = &MsgLines[0];
                if (ElapsedTime - line->timestamp >= MESSAGE_LIFETIME)
                {
                    MsgLines.erase(MsgLines.begin());
                }
            }

            if (GUI.BeginWindow(
                "log",
                sf::FloatRect(5.0f, 25.0f, 300.0f, 128.0f),
                Transparent))
            {
                sf::FloatRect view = GUI.GetWindowRect();
                GUI.BeginView(0.0f, 0.0f, 300.0f, 128.0f, 0.0f);
                float line_height = 18.0f; // GetFontHeight
                float y = view.height - line_height;
                if (MsgLines.size() > 0)
                {
                    for (int32_t index = MsgLines.size() - 1; index >= 0; index--)
                    {
                        MessageLogLine* line = &MsgLines[index];
                        char message[256] = "";
                        float t = ElapsedTime - line->timestamp;
                        float a = t > MESSAGE_LIFETIME - FADEOUT ?
                            lerp(0.0f, 1.0f, (MESSAGE_LIFETIME - t) / FADEOUT) :
                            lerp(0.0f, 1.0f, (t / FADEIN));
                        GUI.Text(sf::FloatRect(view.left, y, 0.0f, 0.0f), line->data,
                            sf::Color(255, 255, 255, (sf::Uint8)floorf(a * 255.0f)));
                        y -= line_height;
                    }
                }
                GUI.EndView();
                GUI.EndWindow();
            }
        }

        // scenario

        if (GUI.BeginWindow("Tutorial", sf::FloatRect(windowSize.x - 365.0f, 50.0f, 350.0f, 200.0f), Popup | Hidden))
        {
                if (GUI.Button(350.0f - 105.0f, 200.0f - 25.0f, 100.0f, 18.0f, "OK"))
                {
                    GUI.CloseDialog("Tutorial");
                    player->Events.DialogClosed = true;
                }
                if (!DialogText.empty())
                {
                    GUI.Text(sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f), DialogText.c_str());
                }
            GUI.EndWindow();
        }
        if (GUI.BeginWindow("Objective", sf::FloatRect(24.0f, 167.0f, 300.0f, 350.0f), Transparent))
        {
            float y = 0.0f;
            float x = 15.0f;
            float h = 14.0f;

            GUI.BeginView(0.0f, 0.0f, 250.0f, 200.0f, 0.0f);
            GUI.Text(sf::FloatRect(0.0f, y, 0.0f, 0.0f), "Active Objectives");
            y += h;
            ScenarioObjective* objectives = ScenarioMode->Objectives.data();
            for (int32_t index = 0; index < ScenarioMode->Objectives.size(); index++)
            {
                ScenarioObjective* objective = objectives + index;
                char text[256] = "";
                sprintf(text, "%s %s", objective->Name, objective->Completed ? "- Completed" : "");
                sf::Color color = objective->Completed ? sf::Color(70, 70, 70) : sf::Color::White;
                GUI.Text(sf::FloatRect(x, y, 0.0f, 0.0f), objective->Name, color);
                y += h;
                if (!objective->Completed)
                {
                    GUI.Text(sf::FloatRect(x + 10.0f, y, 0.0f, 0.0f), objective->Description);
                    y += h * 1.3f;
                }
            }
            GUI.EndView();
            GUI.EndWindow();
        }

    }

    GUI.End();
}

Interface::UserInterface* Hud::GetUserInteraceHandle()
{
    return &GUI;
}

void Hud::OpenTutorialDialog(const char* dialog_text)
{
    DialogText = dialog_text;
    GUI.OpenDialog("Tutorial");
}

void Hud::PushMessage(const char* message)
{
    MsgLines.push_back(MessageLogLine());
    MessageLogLine* line = &MsgLines.back();
    line->timestamp = ElapsedTime;
    size_t size = strlen(message);
    if (size < MessageLogLine::MAX_SIZE)
    {
        strcpy(line->data, message);
    }
    else
    {
        sprintf(line->data, "MESSAGE TOO LONG");
    }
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
