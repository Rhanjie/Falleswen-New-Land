#include "Hud.h"
#include <time.h>

#include "../../players/behaviours/UserInteraction.h"
#include "../../players/Player.h"
#include "../../shared.h"

#include "../../EventSystem/ScenarioMode.h"

static void HostScenarioEditor(Interface::UserInterface* UI, CustomScenario* scenario)
{
    static const char* Editor_ObjectiveSettings = "Objective Settings";
    static const char* Editor_Toolbar = "Toolbar";
    static const char* Editor_EventWindow = "Events";
    static const char* Editor_MapGenerator = "Generator";
    static const char* Editor_Tiles = "Objects";

    static int32_t selected_objective = 0;

    // TODO(Arc) Get the list of all the items set from somewhere else.
    const constexpr int32_t map_object_count = (ObjectName_Max - 1);
    static MenuItem map_objects[map_object_count] =
    {
        { std::string("cityHall"), ResourceManager::getTexture("icon_cityhall") },
        { std::string("woodcamp"), ResourceManager::getTexture("icon_woodcamp") },
        { std::string("house"), ResourceManager::getTexture("icon_house") },
        { std::string("barracks"), ResourceManager::getTexture("barracks") },
    };

    using namespace Interface::WindowStyle;
    if (1/*scenario->Mode == Scenario_Edit*/)
    {         
#if 1
        if (UI->BeginWindow(Editor_EventWindow, sf::FloatRect(300.0f, 40.0f, 250.0f, 500.0f), Modal | MinimizeButton | Resizable, sf::Keyboard::F3))
        {
            sf::FloatRect window_position = UI->GetWindowRect();
            float w = window_position.width;
            float h = 15.0f;
            float y = 0.0f;

            static constexpr int32_t max_filename_length = 32;
            static char filename[max_filename_length] = "scenario_name";
            UI->InputField(0.0f, y, w / 2.0f, h, "Filename", max_filename_length, filename);
            if (UI->Button(w / 2.0f, y, w / 2.0f, h, "Save"))
            {
                //ScenarioMode->SaveToFile(filename);
            }
            y += h;

            static ScenarioObjectiveCondition condition_type = Condition_Null;
            condition_type = (ScenarioObjectiveCondition)UI->ComboBox(0.0f, y, w, h, "ConditionType", ScenarioConditionNames, Condition_Max, (int32_t)condition_type);
            y += h;
            if (UI->Button(0.0f, y, w / 3.0f, h, "Add"))
            {
                ScenarioObjective* objective = scenario->PushObjective(condition_type);
            }
            if (UI->Button(w / 3.0f, y, w / 3.0f, h, "Remove"))
            {
                if (selected_objective < scenario->Objectives.size())
                {
                    scenario->Objectives.erase(scenario->Objectives.begin() + selected_objective);
                    if (selected_objective > 0)
                    {
                        selected_objective--;
                    }
                }
            }
            if (UI->Button((w / 3.0f) * 2.0f, y, w / 3.0f, h, "Execute"))
            {

            }
            y += h;

            // CONDITION LIST

            // TODO(Arc) This scrollbar stuff here really should be automated.
            float scrollbar_width = 12.0;
            float scrollbar_height = window_position.height - y;
            float scrollbar_y = y;
            w -= scrollbar_width;
            static float scroll_value = 0.0f;
            
            UI->BeginView(0.0f, y, w, scrollbar_height, 0.0f);
            y = 0.0f;
            for (int32_t index = 0; index < scenario->Objectives.size(); index++)
            {
                ScenarioObjective* objective = &scenario->Objectives[index];

                char name[64];
                objective->GetName(name, 64);

                char buffer[8] = {};
                sprintf(buffer, "%i", index);
                UI->PushID(buffer); // TODO(Arc) Add PushId that takes an index.
                if (UI->Button(0.0f, y - (scroll_value * scrollbar_height), w, h, name, 0, index == selected_objective))
                {
                    selected_objective = index;
                    UI->OpenDialog(Editor_ObjectiveSettings);
                }
                UI->PopID();
                y += h;
            }
            UI->EndView();
            scroll_value = UI->ScrollbarV(sf::FloatRect(w, scrollbar_y, scrollbar_width, scrollbar_height), "Objective Scrollbar", 500.0f, scrollbar_height, scroll_value);

            UI->EndWindow();
        }
#endif
        if (UI->BeginWindow(Editor_ObjectiveSettings, sf::FloatRect(300.0f, 250.0f, 200.0f, 200.0f), Modal | MinimizeButton))
        {
            sf::FloatRect window_position = UI->GetWindowRect();
            float w = window_position.width;
            float h = 15.0f;
            float y = 0.0f;

            ScenarioObjective* objective = (ScenarioObjective*)scenario->GetObjectiveIfExist(selected_objective);
            if (objective)
            {
                UI->ComboBox(0.0f, y, w, h, "ConditionType", ScenarioConditionNames, Condition_Max, (int32_t)objective->Header.Condition);
                y += h;
                switch (objective->Header.Condition)
                {
                case Condition_PlaceAnObject:
                {
                    ConditionPlaceAnObject* condition = (ConditionPlaceAnObject*)objective;
                    condition->ObjectName = (ScenarioObjectName)UI->ComboBox(0.0f, y, w, h, "ObjectName", ScenarioObjectNames, ObjectName_Max, (int32_t)condition->ObjectName);
                } break;

                case Condition_GatherResources:
                {
                    ConditionGatherResources* condition = (ConditionGatherResources*)objective;
                    static const char* numbers[] =
                    {
                        "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99", "100",
                    };
                    condition->Resource = (ScenarioResourceName)UI->ComboBox(0.0f, y, w, h, "ResourceType", ScenarioResourceNames, ResourceName_Max, (int32_t)condition->Resource);
                    y += h;
                    condition->RequiredAmount = UI->ComboBox(0.0f, y, w, h, "RequiredAmount", numbers, 100, condition->RequiredAmount);
                    y += h;
                } break;
                }
            }
            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Tiles, sf::FloatRect(200.0f, 200.0f, 200.0f, 200.0f), Modal | MinimizeButton | Resizable, sf::Keyboard::F5))
        {
            sf::Vector2f window_size = UI->GetWindowSize();
            float scrollbar_width = 12.0f;
            window_size.x -= scrollbar_width;
            float item_w = 40.0f;
            int32_t items_per_row = (int32_t)floorf(window_size.x / item_w);
            
            
            float x = 0.0f;
            float y = 0.0f;
            int32_t col = 0;
            for (int32_t index = 0; index < map_object_count; index++)
            {
                MenuItem* item = map_objects + index;
                if (UI->Button(x, y, item_w, item_w, item->name.c_str(), &item->texture))
                {

                }
                x += item_w;
                col++;
                if (col >= items_per_row)
                {
                    x = 0.0f;
                    y += item_w;
                    col = 0;
                }               
            }
            static float scroll_value = 0.0f;
            scroll_value = UI->ScrollbarV(sf::FloatRect(window_size.x, 0.0f, scrollbar_width, window_size.y), "Scrollbar", 3.0f, 0.5f, scroll_value);
            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Toolbar, sf::FloatRect(0.0f, 0.0f, 2000.0f, 20.0f), NoTitlebar))
        {
            float w = 120.0f;
            float h = 20.0f;
            if (UI->AutoButton(w, h, "Events [F3]"))
            {
                UI->ToggleWindow(Editor_EventWindow);
            }
            if (UI->AutoButton(w, h, "Generator [F4]"))
            {

            }
            if (UI->AutoButton(w, h, "Tiles [F5]"))
            {
                UI->ToggleWindow(Editor_Tiles);
            }
            if (UI->AutoButton(w, h, "Execute [F9]"))
            {
                scenario->Mode = Scenario_Execute;
                scenario->State = 0;
                scenario->UnlockBasicBuildingsAfterPlacingTheCityHall = true;

                // TOOD(Arc) This should somehow cause the game to setup the default gameplay state,
                // do the cleanup, load the scenario map etc.
            }
            UI->EndWindow();
        }
    }
}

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
    pushBuildMenuItem("cityHall", "icon_cityhall");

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

    if (ScenarioMode->Mode == Scenario_Execute)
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
                it->second.update(0.0f, GUI);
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

        if (1)
        {
            ScenarioObjective* objective = (ScenarioObjective*)ScenarioMode->GetObjectiveIfExist();
            if (objective)
            {
                if (GUI.BeginWindow("Tutorial", sf::FloatRect(500.0f, 80.0f, 550.0f, 300.0f), Modal | MinimizeButton, sf::Keyboard::Key::F2))
                {
                    if (objective->Header.Details)
                    {
                        if (GUI.Button(450.0f, 300.0f - 18.0f, 100.0f, 18.0f, "Proceed"))
                        {
#if 0
                            ScenarioMode->IsDescriptionDialogOpen = false;
#endif
                        }
                        GUI.Text(sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f), objective->Header.Details);
                    }
                    GUI.EndWindow();
                }

                if (GUI.BeginWindow("Objective", sf::FloatRect(24.0f, 167.0f, 300.0f, 150.0f), Transparent))
                {
                    GUI.BeginView(0.0f, 0.0f, 250.0f, 17.0f, 0.0f);
                    char name[64] = "";
                    objective->GetName(name, 64);

                    char buffer[128] = "";
                    sprintf(buffer, "%s", name);

                    if (objective->Header.Condition == Condition_GatherResources)
                    {
                        sprintf(buffer, "%s %i/%i", name, objective->GatherResources.GatheredAmount, objective->GatherResources.RequiredAmount);
                    }
                    GUI.Text(sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f), buffer);
                    GUI.EndView();
                    GUI.EndWindow();
                }
            }
        }
    }

    if (ScenarioMode->Mode == Scenario_Edit)
    {
        HostScenarioEditor(&GUI, ScenarioMode);
    }

    GUI.End();
}

Interface::UserInterface* Hud::GetUserInteraceHandle(void)
{
    return &GUI;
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
