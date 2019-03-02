#include "Hud.h"

#define NOT_IMPLEMENTED assert(0)

void Hud::init(Map& map, sf::Vector2u windowSize, PlayerData &playerData) {
    UIFree();

	uint32_t width = 1366, height = 768;
    UIFree();

	/*Setup Theme*/
	UITheme theme = UICreateDefaultTheme();

	theme.colors[UIColor_Button] = sf::Color(60, 60, 60, 255);
	theme.colors[UIColor_ButtonHovered] = sf::Color(0, 122, 204);
	theme.colors[UIColor_ButtonPressed] = sf::Color(104, 33, 122);

	theme.colors[UIColor_Text] = sf::Color::White;

	theme.colors[UIColor_Window] = sf::Color(45, 45, 45, 200);

	UISetTheme(theme);
    
    UITheme prev_theme = UIGetState()->theme; //UIPushTheme()?
    UIGetState()->theme.colors[UIColor_Window] = sf::Color(45, 45, 45);
	windows.toolbar = UICreateWindow(0.0f, 0.0f, (float)width, 25.0f, "Toolbar");
    UIGetState()->theme = prev_theme; //UIPopTheme()?

	windows.map = UICreateWindow(37.0f, 486.0f, 227.0f, 227.0f, "Map [M]", UIWindow_Hide);
	windows.weather = UICreateWindow(37.0f, 713.0f, 227.0f, 37.0f, "Weather");
	windows.selection = UICreateWindow((float)width / 2.0f - 542.0f / 2.0f, 586.0f, 542.0f, 161.0f, "Selection", UIWindow_Hide | UIWindow_CloseButton);
	windows.build = UICreateWindow(1080.0f, 438.0f, 252.0f, 275.0f, "Build", UIWindow_Hide);

    {
        sf::Vector2f size = sf::Vector2f(250.0f, 138.0f);
        sf::Vector2f position = sf::Vector2f((float)width / 2.0f - size.x / 2.0f, (float)height / 2.0f - size.y / 2.0f);
        windows.pause_menu = UICreateWindow(position.x, position.y, size.x, size.y, "Pause Menu", UIWindow_Hide | UIWindow_CloseButton);
        windows.pause_menu->show = false;
    }

    windows.log = UICreateWindow(1000.0f, 39.0f, 336.0f, 143.0f, "Message Log", UIWindow_Hide);

    {
        UITheme prev_theme = UIGetState()->theme; //UIPushTheme()?
        UIGetState()->theme.colors[UIColor_Window] = sf::Color(45, 45, 45);

        sf::Vector2f size = sf::Vector2f((float)width * 0.75f, (float)height * 0.75f);
        sf::Vector2f position = sf::Vector2f((float)width / 2.0f - size.x / 2.0f, (float)height / 2.0f - size.y / 2.0f);
        windows.research = UICreateWindow(position.x, position.y, size.x, size.y, "Research", UIWindow_Hide | UIWindow_CloseButton);
        windows.research->show = false;

        UIGetState()->theme = prev_theme; //UIPopTheme()?
    }

    sf::Vector2u minimap_size = sf::Vector2u(210, 210);
    minimap.setMinimapSize(minimap_size);
	minimap.generateImage(map, windowSize);
    
    this->playerData = &playerData;
}

void Hud::updateSize(sf::Vector2u windowSize) {
}

void Hud::processEvent(const sf::Event &event) {
	if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::B)
            windows.build->show = !windows.build->show;

        if (event.key.code == sf::Keyboard::M)
            windows.map->show = !windows.map->show;
        if (event.key.code == sf::Keyboard::Tab)
            windows.log->show = !windows.log->show;
        if (event.key.code == sf::Keyboard::R)
            windows.research->show = !windows.research->show;
        if (event.key.code == sf::Keyboard::Escape)
            windows.pause_menu->show = !windows.pause_menu->show;
	}
}

void Hud::update(Map &map, sf::Vector2f mousePosition) {
    this->toolbar();
    this->selection();
    this->buildMenu(map);
    this->weatherInfo();
    this->minimapPanel();
    this->pauseMenu();
    this->researchMenu();
    this->messageLog();
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {
	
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

}

void Hud::setStatement(const std::string &message) {

}

void Hud::toolbar() {
    UIWindow *window = windows.toolbar;

    {
        char people[64] = { "0/10" };
        sprintf(people, "%i/%i", playerData->getPeople(), playerData->getMaxPeople());

        UILayout layout = UIInitLayout(sf::Vector2f(5.0f, 2.0f));
        UIImage(window, &layout, sf::Vector2f(20.0f, 20.0f), ResourceManager::getTexture("woodcutter"));
        UILabel(window, &layout, people);
    }
    
    {
        sf::Vector2f button_size = sf::Vector2f(90.0f, 19.0f);
        UILayout layout = UIInitLayout(sf::Vector2f(985.0f, 3.0f), UILayout_Horizontal);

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

void Hud::selection() {
    UIWindow *window = windows.selection;

    if (target) {
        const sf::Texture &texture = *target->getSprite().getTexture();
        sf::FloatRect texture_rect = (sf::FloatRect)target->getSprite().getTextureRect();
        UIImage(window, sf::FloatRect(sf::Vector2f(21.0f, 28.0f), sf::Vector2f(120.0f, 120.0f)), texture, &texture_rect);

        UILabel(window, sf::Vector2f(150.0f, 45.0f), name);
        UILabel(window, sf::Vector2f(154.0f, 60.0f), desc);
    }
}

void Hud::buildMenu(Map &map) {
    UIWindow *window = windows.build;

    /*Toggle Menu*/
    {
        UITheme prev_theme = UIGetState()->theme; //UIPushTheme()?
        UIGetState()->theme.colors[UIColor_Button] = sf::Color(45, 45, 45, 200);
        
        if (UIButton(nullptr, sf::FloatRect(sf::Vector2f(1080.0f, 713.0f), sf::Vector2f(252.0f, 37.0f)), "Build [B]")) {
            window->show = !window->show;
        }

        UIGetState()->theme = prev_theme; //UIPopTheme()?
    }

    /*Title*/
    UILabel(window, sf::Vector2f(109.0f, 10.0f), "BUILD");

    /*Resources*/ {
        sf::Vector2f image_size = sf::Vector2f(20.0f, 19.0f);
        sf::Vector2f at = resourceBarPosition;

        UILayout layout = UIInitLayout(at, UILayout_Horizontal);
        layout.spacing = 13.0f;
        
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

        resourceBarPosition.x = window->rect.width / 2.0f - layout.width / 2.0f;
    }

    /*Available Buildings*/
    int max_row_count = 4;
    float spacing = 5.0f;

    sf::Vector2f window_size = sf::Vector2f(window->rect.width, window->rect.height);
    sf::Vector2f button_size = sf::Vector2f(40.0f, 40.0f);

    float row_width = (button_size.x * (float)max_row_count) + (spacing * (max_row_count - 1));
    sf::Vector2f at = sf::Vector2f(window_size.x / 2.0f - row_width / 2.0f, 60.0f);
    at = buildingGridPosition;

    UILayout layout = UIInitLayout(at, UILayout_Horizontal);
    layout.spacing = spacing;

    std::string buildings[] = { "delete", "cityHall", "woodCamp", "farm", "house" };

    /*FOR DEBUG PURPOSES*/
    MapCityHall *cityHall = playerData->getCityHall();
    bool cityHallBuilt = cityHall != nullptr;

    int count = 0;
    for (const std::string &building : buildings) {
        if (cityHallBuilt) {
            if (building == "cityHall") {
                continue;
            }
        }
        else if (building != "cityHall") {
            continue;
        }

        std::string textureId;

        int icon_number = 4;
        //
        if (building == "cityHall") {
            icon_number = 1;
        }
        if (building == "delete") {
            icon_number = 5;
        }
        if (building == "woodCamp") {
            icon_number = 3;
        }
        if (building == "farm") {
            icon_number = 4;
        }
        if (building == "house") {
            icon_number = 2;
        }

        textureId = "icon" + std::to_string(icon_number);

        //
        const sf::Texture &texture = ResourceManager::getTexture(textureId);
        std::string tooltip = building;

        if (UIButton(windows.build, button_size, &layout, "", &texture, &tooltip)) {
            if (building != "empty")
                map.getInteraction().setChosenObject(building);
        }

        count++;
        if (count >= max_row_count) {
            count = 0;
            layout.at.x = at.x;
            layout.at.y += button_size.y + layout.spacing;
        }
    }

    buildingGridPosition.x = window->rect.width / 2.0f - layout.width / 2.0f;
}

void Hud::weatherInfo() {
    UIWindow *window = windows.weather;

    const std::string text = "0 AD JANUARY, 8:53 AM";
    //float text_width = UIGetTextMetrics(text).width;

    UILabel(window, sf::Vector2f(40.5f, 10.0f), text);
}

void Hud::minimapPanel() {
    UIWindow *window = windows.map;

    sf::Vector2f window_size = sf::Vector2f(window->rect.width, window->rect.height);
    sf::Vector2f minimap_size = sf::Vector2f(210.0f, 210.0f);
    sf::Vector2f at = window_size / 2.0f - minimap_size / 2.0f;

    sf::Vector2f window_position = sf::Vector2f(window->rect.left, window->rect.top);
    sf::Vector2f minimap_position_in_screen_space = window_position + at;
    minimap.getSprite().setPosition(minimap_position_in_screen_space);

    const sf::Texture *texture = minimap.getSprite().getTexture();
    sf::FloatRect texture_rect = minimap.getTextureRect();
    UIImage(windows.map, sf::FloatRect(at, minimap_size), *texture, &texture_rect);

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

void Hud::pauseMenu() {
    UIWindow *window = windows.pause_menu;

    sf::Vector2f window_size = sf::Vector2f(window->rect.width, window->rect.height);
    sf::Vector2f button_size = sf::Vector2f(window->rect.width * 0.70f, 25.0f);

    UILayout layout = UIInitLayout(sf::Vector2f(window_size.x / 2.0f - button_size.x / 2.0f, 10.0f), UILayout_Vertical);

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

void Hud::researchMenu() {
    UIWindow *window = windows.research;

    UITheme prev_theme = UIGetState()->theme; //UIPushTheme()?
    UIGetState()->theme.character_size = 15;

    UILabel(window, sf::Vector2f(window->rect.width / 2.0f - 120.0f / 2.0f, 7.0f), "RESEARCH CENTER");

    UIGetState()->theme = prev_theme; //UIPopTheme()?
}

void Hud::messageLog() {
    UIWindow *window = windows.log;
}

Hud::MenuButtonStatus Hud::getMenuButtonStatus() {
    return menuButtonStatus;
}
