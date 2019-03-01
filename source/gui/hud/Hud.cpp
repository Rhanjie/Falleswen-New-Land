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
	windows.selection = UICreateWindow(396.0f, 586.0f, 542.0f, 161.0f, "Selection", false, false);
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
			UIToggleWindow(windows.build);
		if (event.key.code == sf::Keyboard::M)
			UIToggleWindow(windows.map);
	}
}

void Hud::update(Map &map, sf::Vector2f mousePosition) {
	{
		std::string lorem = "Lorem ipsum dolor sit amet, consectetur adipiscing\nelit. Nullam eu mi rutrum, pulvinar lectus ut, interdum\n nibh. Suspendisse in congue justo.";

		/*Toolbar*/
		{
			UIWindow *toolbar = windows.toolbar;

			{
				{
					UILayout layout = UIInitLayout(sf::Vector2f(5.0f, 2.0f));
						UIImage(toolbar, &layout, sf::Vector2f(20.0f, 20.0f), ResourceManager::getTexture("woodcutter"));
					UILabel(toolbar, &layout, "0/10");
				}

				sf::Vector2f button_size = sf::Vector2f(80.0f, 19.0f);
				UILayout layout = UIInitLayout(sf::Vector2f(1000.0f, 3.0f), UILayout_Horizontal);
				if (UIButton(windows.toolbar, button_size, &layout, "Map [M]"))
				{
					UIToggleWindow(windows.map);
				}
				if (UIButton(windows.toolbar, button_size, &layout, "Research"))
				{

				}
				if (UIButton(windows.toolbar, button_size, &layout, "Menu"))
				{
					
				}
				if (UIButton(windows.toolbar, button_size, &layout, "Log"))
				{

				}
			}
		}

		/*Selection*/
		{
			if (UIButton(windows.selection, sf::FloatRect(515.0f, 5.0f, 24.0f, 24.0f), "X"))
			{
				target = nullptr;
			}

			{
				if (target)
				{
					windows.selection->show = true;

					sf::Vector2f at = sf::Vector2f(21.0f, 28.0f);
					sf::Vector2f size = sf::Vector2f(120.0f, 120.0f);

					const sf::Texture *texture = target->getSprite().getTexture();

					UIImage(windows.selection, sf::FloatRect(at, size), *texture);
					UILabel(windows.selection, sf::Vector2f(150.0f, 45.0f), name);
					UILabel(windows.selection, sf::Vector2f(154.0f, 60.0f), desc);
				}
				else
				{
					windows.selection->show = false;
				}
			}
		}

		/*Build*/
		{
			UIWindow *build = windows.build;
			{
				sf::Vector2f image_size = sf::Vector2f(20.0f, 19.0f);
				UILayout layout = UIInitLayout(sf::Vector2f(50.0f, 10.0f), UILayout_Horizontal);
				layout.spacing = 13.0f;

				UIImage(build, &layout, image_size, ResourceManager::getTexture("iconResourceMoney"));
				UILabel(build, &layout, "0");
				UIImage(build, &layout, image_size, ResourceManager::getTexture("iconResourceWood"));
				UILabel(build, &layout, "0");
				UIImage(build, &layout, image_size, ResourceManager::getTexture("iconResourceStone"));
				UILabel(build, &layout, "0");
			}

			UILabel(windows.build, sf::Vector2f(9.0f, 10.0f), "BUILD");
			
			std::string buildings[] = { "cityHall", "house", "woodCamp", "delete" };

			if (UIButton(NULL, sf::FloatRect(sf::Vector2f(1106.0f, 713.0f), sf::Vector2f(252.0f, 37.0f)), "Build [B]"))
			{
				UIToggleWindow(windows.build);
			}

			int icon_number = 1;

			UILayout layout = UIInitLayout(sf::Vector2f(8.0f, 40.0f));
			//layout.type = UILayout_Grid;

			for (const std::string &building : buildings)
			{
				const sf::Texture &texture = ResourceManager::getTexture("icon" + std::to_string(icon_number++));
                if (UIButton(windows.build, sf::Vector2f(40.0f, 40.0f),
                    &layout, /*building*/std::string() , &texture)) {
					map.getInteraction().setChosenObject(building);
				}
			}
		}

		/*Weather*/
		{
			UILayout layout = UIInitLayout(sf::Vector2f(30.0f, 5.0f));
			UILabel(windows.weather, &layout, "0 AD JANUARY, 8:53 AM");
		}
		
		/*Map*/
		{   //
			sf::Vector2f minimap_size = sf::Vector2f(210.0f, 210.0f);
			minimap.setMinimapSize((sf::Vector2u)minimap_size);
            minimap.getImage().setPosition(windows.map->rect.left + 9.0f, windows.map->rect.top + 11.0f);

			const sf::Texture *texture = minimap.getImage().getTexture();
            const sf::FloatRect texture_rect = sf::FloatRect(sf::Vector2f(0.0f, 0.0f),
                (sf::Vector2f)minimap.getImage().getTexture()->getSize());

			UIImage(windows.map, sf::FloatRect(sf::Vector2f(9.0f, 11.0f), minimap_size), *texture, &texture_rect);
		}
	}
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