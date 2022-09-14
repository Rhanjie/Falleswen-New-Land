#include "Hud.h"
#include <time.h>
#include "../../debugInfrastructure/Debug.h"

#include "../../players/behaviours/UserInteraction.h"
#include "../../players/Player.h"
#include "../../shared.h"

Hud::Hud(sf::RenderTarget &target, sf::RenderWindow &window) :
    GUI(target, font), RenderWindow(window) {
    isMapHovered = 0;
}

void Hud::init(Player* player, sf::Vector2u windowSize, PlayerData &playerData) {
    font.loadFromFile("assets/fonts/Roboto-Regular.ttf");

    this->SetupDefaultTheme();

    sf::Vector2u minimap_size = sf::Vector2u(210, 210);
    minimap.setMinimapSize(minimap_size);
    minimap.generateImage(*player->getMapHandle(), windowSize);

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

    ResourceManager::getInstance().getLuaHandle()->new_usertype<Hud>("Hud", sol::constructors<>(),
        "PushMessage", &Hud::PushMessage);
    ResourceManager::getInstance().getLuaHandle()->new_usertype<Hud>("Hud", sol::constructors<>(),
        "BuildingMenuButton", &Hud::BuildingMenuButton);
    ResourceManager::getInstance().getLuaHandle()->new_usertype<Hud>("Hud", sol::constructors<>(),
        "RecruitButton", &Hud::RecruitButton);

    Debug::InitializeDebugContext(GUI);

    GUI.ResizeHandleTexture = &ResourceManager::getInstance().getTexture("resize_handle");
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

void Hud::BeginUIScope(sf::Vector2f cursorPosition)
{
    GUI.Begin(cursorPosition);
    Debug::BeginFrame();
}

void Hud::EndUIScope()
{
    Debug::EndFrame();
    GUI.End();
}

void Hud::DisplayHUD(float deltaTime, sf::Vector2f mousePosition) {
    using namespace Interface;
    using namespace WindowStyle;

    static constexpr int32_t HUDModalWindow = Modal | HideOnCreation;

    if (GUI.BeginWindow("MINIMAP", sf::FloatRect(windowSize.x - 205.0f, windowSize.y - 205.0f, 200.0f, 200.0f), Interface::WindowStyle::HideTitleBar, sf::Keyboard::M))
    {
        isMapHovered = GUI.GetWindowRect().contains(mousePosition);
        GUI.AutoImage(minimap.getSprite().getTexture(), sf::Color::White, minimap.getSprite().getTextureRect());
        GUI.EndWindow();
    }

    if (GUI.BeginWindow("ToolBar", sf::FloatRect(0.0f, 0.0f, windowSize.x, 20.0f),
        Interface::WindowStyle::HideTitleBar))
    {
        GUI.Image(sf::FloatRect(sf::Vector2f(), GUI.GetWindowSize()),
            0, sf::Color(20, 20, 20));

        int32_t hotkey_index = 2;
#if 1
        GUI.BeginLine();

        if (GUI._Auto_Button("Debug (~)"))
        {
            GUI.ToggleWindow("DEBUG");
        }

        WindowIterator It = GUI.GetWindowList();
        for (int32_t index = 0; index < It.count;
            index++)
        {
            Window* window = It.windows + index;
            if ((window->Flags & DebugFlag))
            {
                char button_label[256] = "";
                sprintf(button_label, "%s (F%i)", window->Name, (hotkey_index + 1));
                if (GUI._Auto_Button(button_label) ||
                    (GUI.PressedKey == sf::Keyboard::F1 + hotkey_index++))
                {
                    window->Closed = (int32_t)((bool)!window->Closed);

                    sprintf(button_label, "%s->Closed=%i", window->Name, window->Closed);
                    PushMessage(button_label);
                }
            }

            assert(hotkey_index < 12);
        }
        GUI.EndLine();
#endif
        GUI.EndWindow();
    }

    // TODO A way to set the size of an automatic layout element.
    if (GUI.BeginWindow("BAR", sf::FloatRect(0.0f, 20.0f, windowSize.x, 20.0f),
        Interface::WindowStyle::HideTitleBar))
    {
        float buttonWidth = 150.0f;
        float buttonHeight = 16.0f;
        float adv = 2.0f;

        float centerX = 25.0f;//windowSize.x / 2 - (buttonAmount + 1) * (buttonWidth + adv) / 2;

        std::string windowNames[] = {"RESEARCH", "TERMINAL"};

        if(GUI.Button(centerX, 2, buttonWidth, buttonHeight, "MAIN MENU")) {
            menuButtonStatus = MAIN_MENU;
        }

        centerX += buttonWidth + adv;
        if (GUI.Button(centerX, 2, buttonWidth, buttonHeight, "RESEARCH")) {
            GUI.ToggleWindow("RESEARCH");
        }

        centerX += buttonWidth + adv;
        centerX += 20;

        ResourceIcon(&centerX, "money", playerData->getMoney());
        ResourceIcon(&centerX, "wood", playerData->getResource("wood"));
        ResourceIcon(&centerX, "stone", playerData->getResource("stone"));
        ResourceIcon(&centerX, "food", playerData->getResource("food"));
        ResourceIcon(&centerX, "people", playerData->getTotalPopulation(), playerData->getMaxPeople());

        GUI.TextFormat(sf::FloatRect(centerX + 20, 1.0f, 15.0f, 15.0f), "Available Villagers: %i", playerData->getPeople());

        SeasonsManager* seasonsManager = playerData->getMapHandle()->getSeasonsManager();

        GUI.TextFormat(sf::FloatRect(centerX + 200, 1.0f, 15.0f, 15.0f), "Next season ", playerData->getPeople());
        GUI.ProgressBar(centerX + 290, 2.0f, 100.0f, 16.0f, seasonsManager->getCurrentTime(), sf::Color(210, 210, 210));

        GUI.TextFormat(sf::FloatRect(centerX + 400, 1.0f, 15.0f, 15.0f), seasonsManager->getCurrentSeasonName().c_str());

        //...

        centerX = windowSize.x - 100.0f;
        GUI.TextFormat(sf::FloatRect(centerX, 1.0f, 15.0f, 15.0f), "FPS %i", DeltaTime::getFps());

        GUI.EndWindow();
    }

    if (GUI.BeginWindow("BUILDINGS", sf::FloatRect(5.0f, (windowSize.y - 70.0f), 400.0f, 65.0f),
        Scrollable | HideTitleBar, sf::Keyboard::B))
    {
        for (auto item : unlocked_items)
        {
            if (GUI.AutoButton(item.name.c_str(), &item.texture))
            {
                player->setObjectToBuild(item.name);
            }

#if 1
            
            if (item.name != "flatten" && item.name != "delete")
            {
                Tooltip(item.name);
            }
            else
            {
                GUI.Tooltip(item.name.c_str());
            }
#else
            
#endif
        }

        GUI.EndWindow();
    }

    // building menu

    {
        float height = 120.0f;
        if (target && GUI.BeginWindow("SELECTION", sf::FloatRect(408.0f, windowSize.y - (height + 5.0f), 400.0f, height), HideTitleBar))
        {
            GUI.TextFontSize(5.0f, 5.0f, target->getName().c_str(), 16);

            float x = 5.0f;
            float y = 30.0f;

            {
                // training queue

                if (target->RecruitmentQueue.size() > 0)
                {
                    GUI.ProgressBar(x, y, 100.0f, 5.0f, target->GetRecruitmentCompletionPercentage());
                    y += 5.0f;

                    for (int32_t index = 0; index < target->RecruitmentQueue.size(); index++)
                    {
                        float w = 25.0f;
                        Icon(target->RecruitmentQueue[index], x + w * index, y, w);
                    }
                }

                // buttons

                {
                    float view_width = BuildingMenuGridSize.x * BuildingMenuItemWidth;
                    GUI.BeginView(GUI.GetWindowSize().x - view_width, 0.0f, view_width, GUI.GetWindowSize().y, 0.0f);

                    for (int32_t y = 0; y < 3; y++)
                    {
                        for (int32_t x = 0; x < 5; x++)
                        {
                            float width = 40.0f;
                            GUI.Image(sf::FloatRect(x * width, y * width, width, width), &ResourceManager::getTexture("icon_empty"));
                        }
                    }

                    BuildingMenuCurrentIndex = 0;
                    target->drawUI(&GUI, this);

                    //

                    BuildingMenuCurrentIndex = (BuildingMenuGridSize.x * BuildingMenuGridSize.y) - 1;
                    if (target->getType() != "cityHall")
                    {
                        if (BuildingMenuButton("icon_delete", "Delete"))
                        {
                            //TODO: Do crashes, repair it
                            //player->getInteraction().removeSelectedObject();
                            //player->getMapHandle()->removeObject(target->getUniqueId());
                        }
                    }

                    GUI.EndView();
                }
                //

                GUI.EndWindow();
            }
        }
    }

    if(GUI.BeginWindow("RESEARCH", sf::FloatRect((windowSize.x / 2.0f) - (400.0f / 2.0f), (windowSize.y / 2.0f) - (279.0f / 2.0f), 400.0f, 279.0f),
        HUDModalWindow | Scrollable | Resizable | TitleBarButtons, sf::Keyboard::R))
    {
        std::map<std::string, ResearchElement>& elements = researchTree.getElements();
        for (auto it = elements.begin(); it != elements.end(); it++)
        {
            it->second.update(0.0f, GUI);
        }

        ResearchElement *element = researchTree.getChosenElement();
        if (element)
        {
            GUI.Text(sf::FloatRect(8.0f, 5.0f, 15.0f, 0.0f), element->getDesc().c_str());
        }

        researchTree.setChosenElement(0);

        GUI.EndWindow();
    }

    if (GUI.BeginWindow("DEBUG", sf::FloatRect(50.0f, 50.0f, 245.0f, 200.0f),
        HUDModalWindow | TitleBarButtons | Resizable | Scrollable, sf::Keyboard::Tilde))
    {
        // TODO vertical layouts
        float x = 5.0f;
        float w = GUI.GetWindowSize().x - (x * 2.0f);
        float y = 5.0f;
        float h = 20.0f;
        float spacing = 1.0f;
        float adv = h + spacing;

        GUI.TextFormat(sf::FloatRect(x, y, 0.0f, 0.0f), "FPS: %i", DeltaTime::getFps());
        y += adv;

        GUI.Checkbox("enable debug camera", x, y, h, &enableDebugCamera);
        y += adv;
        GUI.Checkbox("disable fog of war", x, y, h, &player->getMapHandle()->DEBUG_DisableFogOfWar);
        y += adv;
        GUI.Checkbox("check for required resources", x, y, h, &player->getInteraction().CheckForRequiredResources);

        y += adv;
        
        y += adv;

        GUI.Text(sf::FloatRect(x, y, 0.0f, 0.0f),
            "---HIDDEN DEBUG WINDOWS---");
        
        y += adv;
        
        GUI.EndWindow();
    }

    sf::FloatRect rect = sf::FloatRect(150.0f, 150.0f, 350.0f, 190.0f);
    if (GUI.BeginWindow("TERMINAL", rect, HUDModalWindow | TitleBarButtons, sf::Keyboard::T)) {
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
        if (GUI.InputFieldC(x, y, width, 20.0f, "Input", 256, buffer)) {
            {
                char line[0x200] = {};
                time_t tim = time(0);
                const tm *tm_info = localtime(&tim);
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
            sf::FloatRect(5.0f, 40.0f, 300.0f, 128.0f),
            Transparent))
        {
            sf::FloatRect view = GUI.GetWindowRect();
            GUI.BeginView(0.0f, 0.0f, 300.0f, 128.0f, 0.0f);
            float line_height = 18.0f; // GetFontHeight
            float y = view.height - line_height;
            MessageLogLine* lines = MsgLines.data();
            for (int32_t index = MsgLines.size() - 1; index >= 0; index--)
            {
                MessageLogLine* line = lines + index;
                char message[256] = "";
                float t = ElapsedTime - line->timestamp;
                float a = t > MESSAGE_LIFETIME - FADEOUT ?
                    lerp(0.0f, 1.0f, (MESSAGE_LIFETIME - t) / FADEOUT) :
                    lerp(0.0f, 1.0f, (t / FADEIN));
                GUI.TextColor(sf::FloatRect(view.left, y, 0.0f, 0.0f), line->data,
                    sf::Color(255, 255, 255, (sf::Uint8)floorf(a*255.0f)));
                y -= line_height;
            }
            GUI.EndView();
            GUI.EndWindow();
        }
    }

    if (GUI.BeginWindow("Debug-Output-Stream", sf::FloatRect(0.0f, 0.0f, windowSize.x, windowSize.y),
        Transparent | HideTitleBar | HideOnCreation, sf::Keyboard::Tab))
    {
        Debug::DebugContext* Context = Debug::GetCurrentContext();

        sf::FloatRect R = GUI.GetWindowRect();
        GUI.Image(R, 0, sf::Color(0, 0, 0, 150));
        //static float scroll_value = 0.0f;
        //scroll_value = GUI.ScrollbarH(sf::FloatRect(0.0f, 0.0f, R.width, 25.0f), "Scrollbar", 100.0f, 50.0f, scroll_value);


        float y = 45.0f;
        GUI.Text(sf::FloatRect(25.0f, y, 0.0f, 0.0f), Context->OutputStream.c_str());

        {
            float x = R.width / 2.0f;
            //GUI.Image(sf::FloatRect(x, 0.0f, 0.5f, R.height), 0, sf::Color(200, 200, 200));
        }

        GUI.EndWindow();
    }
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

MapBuilding *Hud::GetTarget()
{
    return target;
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
    //pushBuildMenuItem("flatten", "icon_flatten");
    //pushBuildMenuItem("walkway", "icon_walkway");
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

int32_t Hud::IsUserInputAllowed(void)
{
    int32_t result = (int32_t)((bool)!ShouldDiscardInput());
    return result;
}

Hud::MenuButtonStatus Hud::getMenuButtonStatus() {
    return menuButtonStatus;
}

void Hud::ResourceIcon(float* x, const char* icon_name, int32_t count, int32_t max_count)
{
    sf::FloatRect position(*x, 3.0f, 15.0f, 15.0f);
    GUI.Image(position, &ResourceManager::getTexture(icon_name));
    
    position.left += position.width + 5.0f;

    position.top = 1.0f;

    GUI.TextFormat(position, max_count > 0 ? "%i/%i" : "%i", count, max_count);
    
    position.left += position.width + 30.0f;

    *x = position.left;
}

void Hud::RequiredResources(float x, float* y, const char* texture_name, int32_t required, int32_t total)
{
    float height = 16.0f;
    float advance = height + 5.0f;

    GUI.Image(sf::FloatRect(x, *y, height, height), &ResourceManager::getTexture(texture_name));

    GUI.TextFontSize(
        x + height + 5.0f,
        *y,
        (std::to_string(required) + "/" + std::to_string(total)).c_str(),
        14,
        total - required >= 0 ? sf::Color::White : sf::Color::Red);

    *y += advance;
}

bool Hud::BuildingMenuButton(const char* icon_name, const char *tooltip)
{
    int32_t x = BuildingMenuCurrentIndex % BuildingMenuGridSize.x;
    int32_t y = BuildingMenuCurrentIndex / BuildingMenuGridSize.x;
    GUI.PushID(icon_name);
    int32_t result = GUI.Button(
        BuildingMenuItemWidth * x,
        BuildingMenuItemWidth * y,
        BuildingMenuItemWidth, BuildingMenuItemWidth,
        "", &ResourceManager::getTexture(icon_name));
    GUI.PopID();

    if (tooltip)
    {
        GUI.Tooltip(tooltip);
    }

    BuildingMenuCurrentIndex++;
    return result;
}

bool Hud::RecruitButton(const char* unit_type, MapBuilding *building)
{
    int32_t result = 0;

    sol::state& Lua = *ResourceManager::getInstance().getLuaHandle();
    sol::table table = Lua[unit_type];
    if (table != sol::nil)
    {
        int32_t food_cost = table.get_or("foodCost", 0);
        int32_t villager_cost = table.get_or("villagerCost", 0);
        std::string icon_name = table["iconName"];
        std::string name = table.get_or("name", "[Name Undefined] (" + std::string(unit_type) + ".lua)");

        result = BuildingMenuButton(icon_name.c_str(), 0);
        if (result)
        {
            building->QueueUnit(unit_type);
        }

        if(GUI.BeginTooltip())
        {
            GUI.TextFontSize(5.0f, 5.0f, name.c_str(), 16);
            float y = 29.0f;

            float x = 5.0f;
            RequiredResources(x, &y, "food", food_cost, player->getResource("food"));
            if (villager_cost)
            {
                RequiredResources(x, &y, "people", villager_cost, player->getPeople());
            }
            GUI.EndTooltip();
        }
    }
    
    return result;
}

void Hud::Tooltip(const std::string& type)
{
    sol::state& Lua = *ResourceManager::getInstance().getLuaHandle();
    sol::table table = Lua[type];
    if (table != sol::nil)
    {
#if 1
        int32_t money = table.get_or("moneyCost", 0);
        int32_t wood = table.get_or("woodCost", 0);
        int32_t stone = table.get_or("stoneCost", 0);
        int32_t people = table["workerType"] != sol::nil ? 1 : 0;
        std::string name = table.get_or("name", "[Name Undefined] (" + type + ".lua)");
        std::string description = table["description"];

        // TODO(Arc) nested windows shouldn't intersect
        // their viewports with the parent window

        // TODO(Arc) investigate what's causing the tooltip's window flashing when the
        // cursor is directly above it

        if (GUI.BeginTooltip())
        {
            GUI.TextFontSize(5.0f, 5.0f, name.c_str(), 16);
            float y = 29.0f;
            GUI.TextFontSize(110.0f, y, description.c_str(), 14);

            // required resourcecs

            {
                float x = 5.0f;
                RequiredResources(x, &y, "wood", wood, player->getResource("wood"));
                RequiredResources(x, &y, "stone", stone, player->getResource("stone"));
                RequiredResources(x, &y, "money", money, player->getMoney());
                RequiredResources(x, &y, "people", people, player->getPeople());
            }

            GUI.EndTooltip();
        }

#endif
    }
}

void Hud::Icon(const std::string& type, float x, float y, float width)
{
    std::string icon_name;

    {
        sol::state& Lua = *ResourceManager::getInstance().getLuaHandle();
        sol::table table = Lua[type];
        if (table != sol::nil)
        {
            icon_name = table["iconName"];
        }
    }

    GUI.Image(sf::FloatRect(x, y, width, width),
        &ResourceManager::getTexture(icon_name));
}