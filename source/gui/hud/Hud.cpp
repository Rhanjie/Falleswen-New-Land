#include "Hud.h"

void Hud::init(Map& map, sf::Vector2u windowSize) {
	uint32_t width = 1366, height = 768;

	/*Setup Theme*/
	UITheme theme = UICreateDefaultTheme();

	theme.colors[UIColor_Button] = sf::Color(62, 62, 64);
	theme.colors[UIColor_ButtonHovered] = sf::Color(0, 122, 204);
	theme.colors[UIColor_ButtonPressed] = sf::Color(104, 33, 122);

	theme.colors[UIColor_Text] = sf::Color::White;

	theme.colors[UIColor_Window] = sf::Color(45, 45, 45, 200);

	UISetTheme(theme);

	windows.toolbar = UICreateWindow(0.0f, 0.0f, (float)width, 25.0f, "Toolbar");
	windows.map = UICreateWindow(37.0f, 490.0f, 227.0f, 227.0f, "Map [M]");
	windows.weather = UICreateWindow(37.0f, 720.0f, 227.0f, 28.0f, "Weather");
	windows.selection = UICreateWindow((float)width / 2.0f - 542.0f / 2.0f, 586.0f, 542.0f, 161.0f, "Selection", false, false);
	windows.build = UICreateWindow(1105.0f, 429.0f, 252.0f, 275.0f, "Build", false, false);

	minimap.generateImage(map, windowSize);
}

void Hud::updateSize(sf::Vector2u windowSize) {
}

void Hud::processEvent(const sf::Event &event)
{
	if (event.type == sf::Event::KeyPressed)
	{
        if (event.key.code == sf::Keyboard::B)
            windows.build->show = !windows.build->show;
        if (event.key.code == sf::Keyboard::M)
            windows.map->show = !windows.map->show;
	}
}

void Hud::update(Map &map, sf::Vector2f mousePosition) {
    Toolbar();
    Selection();
    BuildMenu(map);
    WeatherInfo();
    Minimap();
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {
	
}

void Hud::setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building) {

	target = building;

	//windows.selection->show = target != nullptr;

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

void Hud::Toolbar(void)
{
    UIWindow *window = windows.toolbar;

    {
        UILayout layout = UIInitLayout(sf::Vector2f(5.0f, 2.0f));
        UIImage(window, &layout, sf::Vector2f(20.0f, 20.0f), ResourceManager::getTexture("woodcutter"));
        UILabel(window, &layout, "0/10");
    }
    
    {
        sf::Vector2f button_size = sf::Vector2f(80.0f, 19.0f);
        UILayout layout = UIInitLayout(sf::Vector2f(1000.0f, 3.0f), UILayout_Horizontal);

        if (UIButton(window, button_size, &layout, "Map [M]")) {
            windows.map->show = !windows.map->show;
        }
        if (UIButton(window, button_size, &layout, "Research")) {
            /*NOT IMPLEMENTED*/
            assert(0);
        }
        if (UIButton(window, button_size, &layout, "Log")) {
            /*NOT IMPLEMENTED*/
            assert(0);
        }
        if (UIButton(window, button_size, &layout, "Menu")) {
            /*NOT IMPLEMENTED*/
            assert(0);
        }
    }
}

void Hud::Selection(void)
{
    UIWindow *window = windows.selection;

    /*Close Button*/
    if (UIButton(windows.selection, sf::FloatRect(515.0f, 5.0f, 24.0f, 24.0f), "X")) {
        target = nullptr;
    }

    if (target) {
        window->show = true;

        const sf::Texture &texture = *target->getSprite().getTexture();
        sf::FloatRect texture_rect = sf::FloatRect(sf::Vector2f(0.0f, 0.0f), (sf::Vector2f)texture.getSize());
        UIImage(window, sf::FloatRect(sf::Vector2f(21.0f, 28.0f), sf::Vector2f(120.0f, 120.0f)), texture, &texture_rect);

        UILabel(window, sf::Vector2f(150.0f, 45.0f), name);
        UILabel(window, sf::Vector2f(154.0f, 60.0f), desc);
    }
    else {
        window->show = false;
    }
}

void Hud::BuildMenu(Map &map)
{
    UIWindow *window = windows.build;

    if (UIButton(NULL, sf::FloatRect(sf::Vector2f(1106.0f, 713.0f), sf::Vector2f(252.0f, 37.0f)), "Build [B]"))
    {
        window->show = !window->show;
    }

    /*Title*/
    UILabel(window, sf::Vector2f(109.0f, 10.0f), "BUILD");

    /*Resources*/
    {
        sf::Vector2f image_size = sf::Vector2f(20.0f, 19.0f);
        UILayout layout = UIInitLayout(sf::Vector2f(58.0f, 35.0f), UILayout_Horizontal);
        layout.spacing = 13.0f;

        UIImage(window, &layout, image_size, ResourceManager::getTexture("iconResourceMoney"));
        UILabel(window, &layout, "0");
        UIImage(window, &layout, image_size, ResourceManager::getTexture("iconResourceWood"));
        UILabel(window, &layout, "0");
        UIImage(window, &layout, image_size, ResourceManager::getTexture("iconResourceStone"));
        UILabel(window, &layout, "0");
    }

    /*Available Buildings*/
    {
        int max_row_count = 5;
        float spacing = 5.0f;

        sf::Vector2f window_size = sf::Vector2f(window->rect.width, window->rect.height);
        sf::Vector2f button_size = sf::Vector2f(40.0f, 40.0f);

        float row_width = (button_size.x * (float)max_row_count) + (spacing * (max_row_count - 1));
        sf::Vector2f at = sf::Vector2f(window_size.x / 2.0f - row_width / 2.0f, 60.0f);

        UILayout layout = UIInitLayout(at, UILayout_Horizontal); //UIGridLayout(;
        layout.spacing = spacing;

        std::string buildings[] = { "cityHall", "house", "woodCamp", "delete",
            "???", "???", "???", "???", "???", "???", "???", "???", "???", "???", "???" };
        int count = 0;
        int icon_number = 1;
        for (const std::string &building : buildings) {
            const sf::Texture &texture = ResourceManager::getTexture("icon" + std::to_string(icon_number++));

            if (UIButton(windows.build, button_size, &layout, "", &texture)) {
                map.getInteraction().setChosenObject(building);
            }

            count++;
            if (count >= max_row_count)
            {
                count = 0;
                layout.at.x = at.x;
                layout.at.y += button_size.y + layout.spacing;
            }
        }
    }
}

void Hud::WeatherInfo(void)
{
    UIWindow *window = windows.weather;

    const std::string text = "0 AD JANUARY, 8:53 AM";
    //float text_width = UIGetTextMetrics(text).width;

    UILabel(window, sf::Vector2f(40.5f, 5.0f), text);
}

void Hud::Minimap(void)
{
    UIWindow *window = windows.map;

    sf::Vector2f window_size = sf::Vector2f(window->rect.width, window->rect.height);
    sf::Vector2f minimap_size = sf::Vector2f(210.0f, 210.0f);
    sf::Vector2f at = window_size / 2.0f - minimap_size / 2.0f;

    minimap.setMinimapSize((sf::Vector2u)minimap_size);
    minimap.getImage().setPosition(windows.map->rect.left + at.x, windows.map->rect.top + at.y);

    const sf::Texture *texture = minimap.getImage().getTexture();
    const sf::FloatRect texture_rect = sf::FloatRect(sf::Vector2f(0.0f, 0.0f), (sf::Vector2f)texture->getSize());

    UIImage(windows.map, sf::FloatRect(at, minimap_size), *texture, &texture_rect);
}