#include "StageMenu.h"

#include "../GameManager.h"

StageMenu::StageMenu(sf::RenderWindow *window) :
	Stage(window), GUI(*window, interfaceFont)
{
    font.loadFromFile("assets/fonts/VT323-Regular.ttf");
	interfaceFont.loadFromFile("assets/fonts/Roboto-Regular.ttf");
}

void StageMenu::start() {
    window->setView(sf::View(sf::FloatRect(0.0f, 0.0f, window->getSize().x, window->getSize().y)));

	Logger::debug("Stage changed to menu!");
}

void StageMenu::exit() {
    //...
}

void StageMenu::pollEvent(GameManager &gameManager) {
    //Update Animation
    DeltaTime::get().update();

    while (window->pollEvent(event)) {
		GUI.DispatchEvent(event);

        if (event.type == sf::Event::Closed)
            window->close();

        //Set Correct Aspect Ratio
        if (event.type == sf::Event::Resized)
            window->setView(sf::View(sf::FloatRect(0.0f, 0.0f, event.size.width, event.size.height)));

		if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Return) {
		    GameplayOptions options = {};
		    options.mapSize         = mapSize.second;
		    options.terrainType     = terrainType.second;
		    options.resourcesNum    = resourcesNum.second;

			gameManager.switchToGameplay(options);
		}

		if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::W)
			selection--;
		if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::S)
			selection++;

		if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::D)
			right_pressed = true;
		if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::A)
			left_pressed = true;
    }
}

void StageMenu::serve(GameManager &gameManager) {
	float animation_speed = 1.2f;
	animation += DeltaTime::getDt() * animation_speed;

    // Reset Layout
    text_y_offset = 0.0f;
    text_id = 0;

    // Clamp Selection
    int selection_min = 1, selection_max = 3;
    selection = selection < selection_min ? selection_min
        : selection > selection_max ? selection_max
        : selection;

	// ...
    this->setMapConfiguration();

    window->clear();

    // Draw
    sf::RectangleShape background;

    background.setSize(window->getView().getSize());
    background.setFillColor(sf::Color(0, 150, 255));
    window->draw(background);

	static int32_t draw_menu = 0;
	if(draw_menu)
	{
		this->drawMenu();
	}

	{
		GUI.Begin((sf::Vector2f)sf::Mouse::getPosition(*window));
		if (GUI.BeginWindow("Background", sf::FloatRect(0, 0, 2000.0f, 2000.0f), Interface::WindowStyle::Transparent))
		{
			if (GUI.Button(0.0f, 0.0f, 100.0f, 20.0f, "Button"))
			{
				draw_menu = !draw_menu;
			}

			GUI.EndWindow();
		}

		if (GUI.BeginWindow("NEW GAME", sf::FloatRect(50.0f, 50.0f, 300.0f, 140.0f), Interface::WindowStyle::Modal))
		{
			static int32_t menu = 0;
			if(menu==0)
			{
			const int32_t size_count = 4;
			const char *sizes[size_count] = 
			{
				"SMALL",
				"MEDIUM",
				"BIG",
				"HUGE",
			};
			const int32_t type_count = 4;
			const char *types[type_count] =
			{
				"CONTINENTS",
				"LAKES",
				"ISLANDS",
				"DESERT",
			};
			const int32_t resource_count = 3;
			const char *resources[resource_count] =
			{
				"LITTLE",
				"NORMAL",
				"RICH",
			};


			float x = 10.0f;
			float y = 10.0f;
			float width = 300.0f - x * 2;
			float height = 20.0f;
			float adv = height + 5.0f;
			
			sizeIdx = GUI.ComboBox(x, y, width, height, "Size", sizes, size_count, sizeIdx);
			y += adv;

			typeIdx = GUI.ComboBox(x, y, width, height, "Type", types, type_count, typeIdx);
			y += adv;

			resourceIdx = GUI.ComboBox(x, y, width, height, "Resources", resources, resource_count, resourceIdx);
			y += adv;

			const size_t len = 256;
			static char file_name[256] = "";
			GUI.InputField(x, y, width * 0.4f, height, "FILE NAME", len, file_name);
			GUI.Text(sf::FloatRect(x + 5.0f + width * 0.4f, y, 0, 0), "FILE NAME");
			y += adv;

			float prev_x = x;
			if (GUI.Button(x, y, width * 0.2f, height, "START"))
			{
				GameplayOptions options = {};
				options.mapSize         = (Map::Size)sizeIdx;
				options.terrainType     = (Map::Type)typeIdx;
				options.resourcesNum    = (Map::ResourcesNum)resourceIdx;;

				gameManager.switchToGameplay(options);
			}
			x += width * 0.2f + 2.0f;
			if (GUI.Button(x, y, width * 0.2f, height, "OPTIONS"))
			{
				menu = 1;
			}
			x = prev_x;

			y += adv;
			}
			if (menu == 1)
			{
				float x = 10.0f;
				float y = 10.0f;
				float width = 300.0f - x * 2;
				float height = 20.0f;
				float adv = height + 5.0f;

				const size_t mode_count = 3;
				const char *modes[mode_count]=
				{
					"Windowed",
					"Fullscreen",
					"Borderless",
				};
				static int32_t mode = 0;
				mode = GUI.ComboBox(x, y, width, height, "Window Mode", modes, mode_count, mode);
				y += adv;

				const size_t res_count = 2;
				const char *resolutions[res_count] =
				{
					"1920x1080",
					"640x420",
				};
				static int32_t res = 0;
				res = GUI.ComboBox(x, y, width, height, "Resolution", resolutions, res_count, res);
				y += adv;

				const size_t preset_count = 3;
				const char *presets[preset_count]=
				{
					"LOW",
					"MEDIUM",
					"HIGH",
				};
				static int32_t preset = 0;
				preset = GUI.ComboBox(x, y, width, height, "Preset", presets, preset_count, preset);
				y += adv;

				float w = width * 0.2f;
				if (GUI.Button(x, y, w, height, "Default"))
				{
					mode = 0;
					res = 0;
					preset = preset_count - 1;
				}
				x += w + 2;
				if (GUI.Button(x, y, w, height, "Apply"))
				{
					menu = 0;
				}
			}
			GUI.EndWindow();
		}

		GUI.End();
	}

    window->display();

    //window->setView(window->getDefaultView());

    // Reset Input
    right_pressed = false;
    left_pressed = false;

    //ONLY DEBUG
	//gameManager.switchToGameplay(mapSize, terrainType, numOfResources);
}

void StageMenu::setMapConfiguration() {
	std::pair<std::string, Map::Size> mapSizeElements[4] = {
	        std::make_pair("SMALL", Map::SMALL),
	        std::make_pair("MEDIUM", Map::MEDIUM),
	        std::make_pair("BIG", Map::BIG),
	        std::make_pair("HUGE", Map::HUGE),
    };

    std::pair<std::string, Map::Type> terrainTypeElements[4] = {
            std::make_pair("CONTINENTS", Map::CONTINENTS),
            std::make_pair("LAKES", Map::LAKES),
            std::make_pair("ISLANDS", Map::ISLANDS),
            std::make_pair("DESERT", Map::DESERT)
    };

    std::pair<std::string, Map::ResourcesNum> ResNumberElements[3] = {
            std::make_pair("LITTLE", Map::LITTLE),
            std::make_pair("NORMAL", Map::NORMAL),
            std::make_pair("RICH", Map::RICH)
    };

    mapSize = mapSizeElements[mapSizeSelection];
    terrainType = terrainTypeElements[terrainTypeSelection];
    resourcesNum = ResNumberElements[numOfResSelection];
}

int StageMenu::pushMenuElement(sf::String string, int element_selection, int max, int characterSize) {
	text.setOutlineThickness(4.0f);
	text.setCharacterSize(characterSize);
	text.setFont(font);

	if (text_id == selection) {
		string.insert(0, "> ");
		string.insert(string.getSize(), " <");

		text.setCharacterSize(characterSize + 4);

		if (right_pressed) {
			element_selection++;
			if (element_selection > max - 1)
				element_selection = max - 1;
		}

		if (left_pressed) {
			element_selection--;
			if (element_selection < 0)
				element_selection = 0;
		}
	}

	text.setString(string);

	sf::Vector2f windowSize = (sf::Vector2f)window->getView().getSize();
	sf::Vector2f windowHalfSize = windowSize / 2.0f;
	sf::FloatRect textBounds = text.getGlobalBounds();

	sf::Vector2f position;
	position.x = windowHalfSize.x - (textBounds.width / 2.0f);
	position.y = text_y_offset;
	text.setPosition(ceil(position.x), ceil(position.y));

	text_y_offset += text.getLocalBounds().height * 2.0f;
	text_id++;

	window->draw(text);

	return element_selection;
}

void StageMenu::drawMenu() {
	// Title
	pushMenuElement("FALLESWEN: NEW LAND", 0, 0, 150);
	text_y_offset += 40.0f;

	// Configuration
	mapSizeSelection = pushMenuElement("MAP SIZE: " + mapSize.first, mapSizeSelection, 4);
	terrainTypeSelection = pushMenuElement("TERRAIN TYPE: " + terrainType.first, terrainTypeSelection, 4);
    numOfResSelection = pushMenuElement("NUMBER OF RESOURCES: " + resourcesNum.first, numOfResSelection, 3);
	text_y_offset += 150.0f;

	// ...
	pushMenuElement("Press ENTER to start the game!", 0, 85);
}