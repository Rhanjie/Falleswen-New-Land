#include "Hud.h"

#define NOT_IMPLEMENTED assert(0)

void Hud::init(Map& map, sf::Vector2u windowSize, PlayerData &playerData) {
    UIFree();

	uint32_t width = 1366, height = 768;

    {
        UITheme theme = UICreateDefaultTheme();

        theme.colors[UIColor_Button] = sf::Color(60, 60, 60, 255);
        theme.colors[UIColor_ButtonHovered] = sf::Color(0, 122, 204);
        theme.colors[UIColor_ButtonPressed] = sf::Color(104, 33, 122);

        theme.colors[UIColor_Text] = sf::Color::White;

        theme.colors[UIColor_Window] = sf::Color(45, 45, 45, 200);

        UISetTheme(theme);
    }

    memset(&windows, 0, sizeof(windows));
    this->SetupLayout((float)width, (float)height);

    sf::Vector2u minimap_size = sf::Vector2u(210, 210);
    minimap.setMinimapSize(minimap_size);
    minimap.generateImage(map, windowSize);

    this->playerData = &playerData;

    PushBuildMenuItem("cityHall", "icon1");

    debugMode = true;
}

void Hud::updateSize(sf::Vector2u windowSize) {
    sf::Vector2f screen_size = (sf::Vector2f)windowSize;

    UISetProjection(windowSize.x, windowSize.y);
    SetupLayout((float)windowSize.x, (float)windowSize.y);

    //windows.toolbar->rect = Rect(0.0f, 0.0f, screen_size.x, windows.toolbar->rect.height);
}

void Hud::processEvent(const sf::Event &event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::B)
            windows.build->show = !windows.build->show;

        if (event.key.code == sf::Keyboard::M)
            UIToggleWindow(windows.map);
        if (event.key.code == sf::Keyboard::Tab)
            UIToggleWindow(windows.log);
        if (event.key.code == sf::Keyboard::R)
            UIToggleWindow(windows.research);
        if (event.key.code == sf::Keyboard::Escape)
            UIToggleWindow(windows.pause_menu);
        if (event.key.code == sf::Keyboard::Tilde)
            UIToggleWindow(windows.debug);
    }
}

void Hud::update(Map &map, sf::Vector2f mousePosition, float deltaTime) {
    this->DrawToolbarWndow();
    this->DrawSelectionWindow();
    this->DrawTimeWindow();
    this->DrawMinimapWindow();
    this->DrawPauseWindow();
    this->DrawResearchWindow();
    this->DrawBuildWindow(map);

    if (debugMode) {
        this->DrawDebugWindow();
    }

    MapObject *object = map.getChosenObject();
    if (object) {
        sf::Vector2f offset(10.0f, 10.0f);

        UILabel(&UIGetState()->overlay, UIGetIO()->mouse.position + offset, object->getType());
    }

    //this->TestAutoLayout();
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {

}

void Hud::PushBuildMenuItem(const std::string &name, const std::string &texture_name) {
    unlocked_items.push_back({ name, ResourceManager::getInstance().getTexture(texture_name) });
}

void Hud::setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building) {
    target = building;
    windows.selection->show = target != nullptr;

    this->name = name;
    this->desc = desc;
}

bool Hud::interact(Map& map, sf::Vector2f mousePosition) {
    return UIGetIO()->captured;
}

Minimap &Hud::getMinimap() {
    return minimap;
}

void Hud::unlockBuildings() {
    unlocked_items.clear();

    PushBuildMenuItem("house",    "icon2");
    PushBuildMenuItem("woodCamp", "icon3");
    PushBuildMenuItem("farm",     "icon4");
    PushBuildMenuItem("delete",   "icon5");
}

void Hud::setStatement(const std::string &message) {

}

void Hud::SetupLayout(float width, float height) {
    {
        UITheme *theme = UIPushTheme();
        theme->colors[UIColor_Window] = sf::Color(45, 45, 45);

        UI::InitWindow(0.0f, 0.0f, width, 25.0f, "Toolbar", 0, &windows.toolbar);

        UIPopTheme();
    }

    UI::InitWindow(37.0f, 486.0f, 227.0f, 227.0f, "Map", 0, &windows.map);
    UIWindowHide(windows.map);

    UI::InitWindow(37.0f, height - 37.0f - 18.0f, 227.0f, 37.0f, "Time", 0, &windows.weather);

    UI::InitWindow((float)width / 2.0f - 542.0f / 2.0f, 586.0f, 542.0f, 161.0f, "Selection", UIWindow_CloseButton, &windows.selection);
    UIWindowHide(windows.selection);

    {
        sf::Vector2f window_size = V2(256.0f, 275.0f), offset = V2(34.0f, 37.0f);
        
        UI::InitWindow(width - window_size.x - offset.x, height - window_size.y - offset.y, window_size.x, window_size.x, "Build", 0, &windows.build);
        UIWindowHide(windows.build);
    }

    {
        sf::Vector2f size = V2(250.0f, 138.0f);
        sf::Vector2f position = V2((float)width / 2.0f - size.x / 2.0f, (float)height / 2.0f - size.y / 2.0f);

        UI::InitWindow(position.x, position.y, size.x, size.y, "Pause Menu", UIWindow_CloseButton, &windows.pause_menu);
        UIWindowHide(windows.pause_menu);
    }

    UI::InitWindow(1000.0f, 39.0f, 336.0f, 143.0f, "Message Log", 0, &windows.log);
    UIWindowHide(windows.log);

    {
        UITheme *theme = UIPushTheme();
        theme->colors[UIColor_Window] = sf::Color(45, 45, 45);

        sf::Vector2f size = V2((float)width * 0.75f, (float)height * 0.75f);
        sf::Vector2f position = V2((float)width / 2.0f - size.x / 2.0f, (float)height / 2.0f - size.y / 2.0f);

        UI::InitWindow(position.x, position.y, size.x, size.y, "Research", UIWindow_CloseButton, &windows.research);
        UIWindowHide(windows.research);

        UIPopTheme();
    }

    {

        UITheme *theme = UIPushTheme();
        theme->colors[UIColor_Window] = sf::Color(45, 45, 45);

        UI::InitWindow(50.0f, 50.0f, 250.0f, 500.0f, "Debug Menu", 0, &windows.debug);
        windows.debug->show = false;

        UIPopTheme();
    }
}

void Hud::DrawToolbarWndow() {
    UIWindow *window = windows.toolbar;

    {
        char people[64] = { "0/10" };
        sprintf(people, "%i/%i", playerData->getPeople(), playerData->getMaxPeople());

        UILayout layout = UIInitLayout(V2(5.0f, 2.0f));
        UIImage(window, &layout, V2(20.0f, 20.0f), ResourceManager::getTexture("woodcutter"));
        UILabel(window, &layout, people);
    }
    
    if(debugMode)
    {
        UILabel(window, V2(0.0f, 4.0f), "DEBUG MODE ENABLED, PRESS [~] TO OPEN DEBUG MENU", UIAlign_Center);
    }

    {
        sf::Vector2f button_size = V2(90.0f, 19.0f);
        UILayout layout = UIInitLayout(V2(985.0f, 3.0f), UILayout_Horizontal);

        if (UIButton(window, button_size, &layout, "Map [M]")) {
            windows.map->show = !windows.map->show;
        }
        if (UIButton(window, button_size, &layout, "Log [TAB]")) {
            windows.log->show = !windows.log->show;
        }

        if (UIButton(window, button_size, &layout, "Research [R]")) {
            windows.pause_menu->show = false;

            windows.research->show = !windows.research->show;
        }
        if (UIButton(window, button_size, &layout, "Menu [ESC]")) {
            windows.research->show = false;

            windows.pause_menu->show = !windows.pause_menu->show;
        }
    }
}

void Hud::DrawSelectionWindow() {
    UIWindow *window = windows.selection;

    if (target) {
        const sf::Texture &texture = *target->getSprite().getTexture();
        sf::FloatRect texture_rect = (sf::FloatRect)target->getSprite().getTextureRect();
        UIImage(window, Rect(V2(21.0f, 28.0f), V2(120.0f, 120.0f)), texture, &texture_rect);

        UILabel(window, V2(150.0f, 45.0f), name);
        UILabel(window, V2(154.0f, 60.0f), desc);
    }
}

void Hud::DrawBuildWindow(Map &map) {
    UIWindow *window = windows.build;
    sf::Vector2f window_pos = RectPos(window->rect), window_size = RectSize(window->rect);

    /*TOGGLE BUTTON*/
    {
        UITheme *theme = UIPushTheme();
        theme->colors[UIColor_Button] = sf::Color(45, 45, 45, 200);

        if (UIButton(nullptr, Rect(window_pos.x, window_pos.y + window_size.y, window_size.x, 37.0f), "Build [B]")) {
            UIToggleWindow(window);
        }

        UIPopTheme();
    }

    UILabel(window, V2(0.0f, 10.0f), "BUILD MENU", UIAlign_Center);
 
    /*RESOURCES*/
    {     
        UILayout layout = UIInitLayout(V2(resource_bar_width, 35.0f), UILayout_Horizontal);
        layout.spacing = 13.0f;
        
        sf::Vector2f image_size = V2(20.0f, 19.0f);

        char money[64] = { "0" }, wood[64] = { "0" }, stone[64] = { "0" };
        MapCityHall *cityHall = playerData->getCityHall();
        if (cityHall) {
            sprintf(money, "%i", cityHall->getMoney());
            sprintf(wood, "%i", cityHall->getResource("wood"));
            sprintf(stone, "%i", cityHall->getResource("stone"));
        }

        UIImage(window, &layout, image_size, ResourceManager::getTexture("iconResourceMoney"));
        UILabel(window, &layout, money);

        UIImage(window, &layout, image_size, ResourceManager::getTexture("iconResourceWood"));
        UILabel(window, &layout, wood);

        UIImage(window, &layout, image_size, ResourceManager::getTexture("iconResourceStone"));
        UILabel(window, &layout, stone);

        resource_bar_width = window->rect.width / 2.0f - layout.width / 2.0f;
    }

    /*BUILD GRID, FOR DEBUG PURPOSES*/
    {   
        int max_row_count = 4;
        max_row_count = std::min<float>(max_row_count, unlocked_items.size());

        float spacing = 5.0f;

        sf::Vector2f button_size = V2(40.0f, 40.0f);

        float row_width = -spacing + (max_row_count * (button_size.x + spacing));
        sf::Vector2f at = V2(window_size.x / 2.0f - row_width / 2.0f, 60.0f);

        UILayout layout = UIInitLayout(at, UILayout_Horizontal);
        layout.spacing = spacing;       

        int count = 0;
        for (const BuildMenuItem &item : unlocked_items) {
            std::string tooltip = item.name;

            if (UIButton(windows.build, button_size, &layout, std::string(), &item.texture, &tooltip)) {
                map.getInteraction().setChosenObject(item.name);
            }

            count++;
            if (count >= max_row_count) {
                count = 0;

                layout.at.x = at.x; layout.at.y += button_size.y + layout.spacing;
            }
        }
    }
}

void Hud::DrawTimeWindow() {
    UIWindow *window = windows.weather;

    UILabel(window, V2(0.0f, 10.0f), "0 AD JANUARY, 8:53 AM", UIAlign_Center);
}

void Hud::DrawMinimapWindow() {
    UIWindow *window = windows.map;

    sf::Vector2f window_size = V2(window->rect.width, window->rect.height);
    sf::Vector2f minimap_size = V2(210.0f, 210.0f);
    sf::Vector2f at = window_size / 2.0f - minimap_size / 2.0f;

    sf::Vector2f window_position = V2(window->rect.left, window->rect.top);
    sf::Vector2f minimap_position_in_screen_space = window_position + at;
    minimap.getSprite().setPosition(minimap_position_in_screen_space);

    const sf::Texture *texture = minimap.getSprite().getTexture();
    sf::FloatRect texture_rect = minimap.getTextureRect();
    UIImage(windows.map, Rect(at, minimap_size), *texture, &texture_rect);

    UIInputOutput *io = UIGetIO();
    if (io->mouse.wheel_moved) {
        if (sf::FloatRect(minimap_position_in_screen_space, minimap_size).contains(io->mouse.position)) {
            if (io->mouse.wheel_delta == 1)
                minimap.scale(1.1f);

            else if (io->mouse.wheel_delta == -1)
                minimap.scale(0.9f);
        }
    }
}

void Hud::DrawPauseWindow() {
    UIWindow *window = windows.pause_menu;

    sf::Vector2f window_size = V2(window->rect.width, window->rect.height);
    sf::Vector2f button_size = V2(window->rect.width * 0.70f, 25.0f);

    UILayout layout = UIInitLayout(V2(window_size.x / 2.0f - button_size.x / 2.0f, 10.0f), UILayout_Vertical);

    menuButtonStatus = NONE;
    if (UIButton(window, button_size, &layout, "Save")) {
        menuButtonStatus = SAVE;
    }

    if (UIButton(window, button_size, &layout, "Load")) {
        menuButtonStatus = LOAD;
    }
    
    if (UIButton(window, button_size, &layout, "Main Menu")) {
        menuButtonStatus = MAIN_MENU;
    }

    if (UIButton(window, button_size, &layout, "Exit game")) {
        menuButtonStatus = EXIT;
    }
}

void Hud::DrawResearchWindow() {
    UIWindow *window = windows.research;

    UITheme *theme = UIPushTheme();
    theme->character_size = 15;

    UILabel(window, V2(window->rect.width / 2.0f - 120.0f / 2.0f, 7.0f), "RESEARCH CENTER");

    UIPopTheme();
}

Hud::MenuButtonStatus Hud::getMenuButtonStatus() {
    return menuButtonStatus;
}

void Hud::TestUI(void) {

}

void Hud::DrawDebugWindow() {
    UIWindow *window = windows.debug;
    if (!window->show) {
        
    }

    UILayout layout = UIInitLayout(V2(0.0f, 8.0f), UILayout_Vertical);
    
    UILabel(window, &layout, "DEBUG MENU", UIAlign_Center);
    layout.at.y += 10.0f;

    UISeparator(window, &layout);

    UILabel(window, &layout, "PERFORMANCE", UIAlign_Center);
    layout.at.y += 10.0f;

    
    UILabel(window, &layout, std::to_string(DeltaTime::get().getFps()) + "FPS", UIAlign_Center);
    layout.at.y += 10.0f;

    UISeparator(window, &layout);

    UILabel(window, &layout, "MESSAGE LOG", UIAlign_Center);
    layout.at.y += 10.0f;

    float button_width = window->rect.width * 0.95f;
    layout.at.x = window->rect.width / 2.0f - button_width / 2.0f;

    {
        MessageLog &messageLog = playerData->GetMessageLog();    

        {
            static uint32_t messageIndex = 0;
            if (UIButton(window, V2(button_width, 20.0f), &layout, "messageLog.PushMessage()")) {
                messageLog.PushMessage("Message %i", messageIndex++);
            }
        }

        if (UIButton(window, V2(button_width, 20.0f), &layout, "Lorem ipsum dolor sit amet")) {
            messageLog.PushMessage("Lorem ipsum dolor sit amet");
        }

        if (UIButton(window, V2(button_width, 20.0f), &layout, "consectetur adipiscing elit.")) {
            messageLog.PushMessage("consectetur adipiscing elit.");
        }

        if (UIButton(window, V2(button_width, 20.0f), &layout, "Cras viverra ac felis non egestas.")) {
            messageLog.PushMessage("Cras viverra ac felis non egestas.");
        }
    }

    UISeparator(window, &layout);

    UILabel(window, &layout, "MAP EDITOR", UIAlign_Center);
}

UIWindow *Hud::GetMessageLogWindow() {
    return windows.log;
}