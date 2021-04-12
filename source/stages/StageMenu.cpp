#include "StageMenu.h"

#include "../GameManager.h"

StageMenu::StageMenu(sf::RenderWindow *window) :
	Stage(window), GUI(*window, interfaceFont) {

    font.loadFromFile("assets/fonts/VT323-Regular.ttf");
	interfaceFont.loadFromFile("assets/fonts/Roboto-Regular.ttf");
}

void StageMenu::start(bool forceReset) {
    Stage::start(forceReset);

    window->setView(sf::View(sf::FloatRect(0.0f, 0.0f, window->getSize().x, window->getSize().y)));

    //TODO: Only for tests, change and move code later

    int backgroundLayersNumber = 10;
    for (int i = 0; i < backgroundLayersNumber; i++) {
        sf::Vector2f scrollingSpeed = sf::Vector2f(0.06f * (i + 1), 0.06f * (i + 1));
        BackgroundLayer newLayer = BackgroundLayer("background_" + std::to_string(i), sf::Vector2f(0, -10.0f), scrollingSpeed);

        newLayer.setSize(window->getView().getSize());
        newLayer.setPosition(window->getView().getSize());

        backgroundLayers.emplace_back(newLayer);
    }

    std::vector<std::string> titles = {"dawn"};
    SoundManager::loadNewMusic(titles);

	Logger::debug("Stage changed to menu!");
}

void StageMenu::resetGameState() {
}

void StageMenu::exit() {
    SoundManager::clearAll();
    backgroundLayers.clear();
}

void StageMenu::pollEvent(GameManager &gameManager) {
    DeltaTime::get().update();

    while (window->pollEvent(event)) {
		GUI.DispatchEvent(event);

        if (event.type == sf::Event::Closed) {
            SoundManager::clearAll();

            window->close();
        }

        //Set Correct Aspect Ratio
        if (event.type == sf::Event::Resized) {
            window->setView(sf::View(sf::FloatRect(0.0f, 0.0f, event.size.width, event.size.height)));

            for (auto& backgroundLayer : backgroundLayers) {
                sf::Vector2f viewPosition = window->getView().getSize();

                backgroundLayer.setSize(viewPosition);
                backgroundLayer.setPosition(viewPosition);
            }
        }

        if (event.type == sf::Event::MouseEntered)
            mouseInsideWindow = true;

        if (event.type == sf::Event::MouseLeft)
            mouseInsideWindow = false;

		if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Return) {
		    GameplayOptions options = {};
		    options.mapSize         = mapSize.second;
		    options.terrainType     = terrainType.second;
		    options.resourcesNum    = resourcesNum.second;
            options.scenario        = scenarioIndex;
            assert(0);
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
    SoundManager::update();

    sf::Vector2f mousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), window->getView());

    for (auto &backgroundLayer : backgroundLayers) {
        sf::Vector2f viewPosition = window->getView().getSize();

        backgroundLayer.updatePosition(viewPosition, mousePosition);
    }

    window->clear(sf::Color(25, 25, 25));

    this->drawBackground();
    this->drawMenu(gameManager);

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
	        std::make_pair("VAST", Map::VAST),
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

void StageMenu::drawMenu(GameManager &gameManager) {
    GUI.Begin((sf::Vector2f)sf::Mouse::getPosition(*window));

    sf::Vector2f windowSize = sf::Vector2f(window->getSize());
    sf::Vector2f menuSize = sf::Vector2f(300.0f, 400.0f); //370
    sf::Vector2f centerPosition = sf::Vector2f(
            windowSize.x / 2 - menuSize.x / 2,
            windowSize.y / 2 - menuSize.y / 2
    );

    sf::FloatRect windowRect = sf::FloatRect(centerPosition.x, centerPosition.y + 100, menuSize.x, menuSize.y);
    if (GUI.BeginWindow("Falleswen - New Land", windowRect, Interface::WindowStyle::NoTitlebar)) {
        static int32_t menu = 0;
        if (menu == 0) {
            const int32_t size_count = 4;
            const int32_t type_count = 4;
            const int32_t resource_count = 3;

            const char *sizes[size_count] = {"SMALL", "MEDIUM", "BIG", "HUGE"};
            const char *types[type_count] = {"CONTINENTS", "LAKES", "ISLANDS", "DESERT"};
            const char *resources[resource_count] = {"LITTLE","NORMAL","RICH"};

            float x = 10.0f;
            float y = 10.0f;
            float width = 300.0f - x * 2;
            float height = 20.0f;
            float adv = height + 5.0f;

            sf::FloatRect elementRect = sf::FloatRect(x, y, width, height + 67);

            GUI.Image(elementRect, &ResourceManager::getTexture("logo"));

            y += adv + 87;

            float buttonWidth = width - 50;
            float centerX = windowRect.width / 2 - buttonWidth * 0.5f;

            if (GUI.Button(centerX, y, buttonWidth, height, "START")) {
                GameplayOptions options = {};
                options.mapSize         = (Map::Size)sizeIdx;
                options.terrainType     = (Map::Type)typeIdx;
                options.resourcesNum    = (Map::ResourcesNum)resourceIdx;;
                options.scenario = scenarioIndex;

                gameManager.switchToGameplay(options);
            }

            y += adv;

            const int32_t scenario_count = 3;
            const char* scenarios[scenario_count] { "NORMAL GAME", "TUTORIAL", "ADVANCED TUTORIAL"};
            scenarioIndex = GUI.ComboBox(centerX, y, buttonWidth, height, "Scenario", scenarios, scenario_count, scenarioIndex);
            y += adv;

            if (GUI.Button(centerX, y, buttonWidth, height, "LOAD")) {
                //TODO:
            }

            y += adv;

            if (GUI.Button(centerX, y, buttonWidth, height, "OPTIONS")) {
                menu = 1;
            }

            y += adv;

            if (GUI.Button(centerX, y, buttonWidth, height, "QUIT")) {
                window->close();
            }

            y += adv * 2;

            elementRect = sf::FloatRect(centerX, y, 0, 0);
            GUI.Text(elementRect, "Generator Options:");

            y += adv;

            sizeIdx = GUI.ComboBox(centerX, y, buttonWidth, height, "Size", sizes, size_count, sizeIdx);
            y += adv;

            typeIdx = GUI.ComboBox(centerX, y, buttonWidth, height, "Type", types, type_count, typeIdx);
            y += adv;

            resourceIdx = GUI.ComboBox(centerX, y, buttonWidth, height, "Resources", resources, resource_count, resourceIdx);
            y += adv;

            const size_t len = 256;
            static char file_name[256] = "";

            y += adv;

            elementRect = sf::FloatRect(centerX, y, 0, 0);

            std::string fps = "FPS:" + std::to_string(DeltaTime::getFps());
            GUI.Text(elementRect, fps.c_str());
        }

        if (menu == 1) {
            float x = 10.0f;
            float y = 10.0f;
            float width = 300.0f - x * 2;
            float height = 20.0f;
            float adv = height + 5.0f;

            const size_t mode_count = 3;
            const size_t res_count = 2;
            const size_t preset_count = 3;

            const char *modes[mode_count] = {"Windowed", "Fullscreen", "Borderless"};
            const char *resolutions[res_count] = {"1920x1080", "640x420"};
            const char *presets[preset_count] = {"LOW", "MEDIUM", "HIGH"};

            static int32_t mode = 0;
            static int32_t res = 0;
            static int32_t preset = 0;

            mode = GUI.ComboBox(x, y, width, height, "Window Mode", modes, mode_count, mode);
            y += adv;

            res = GUI.ComboBox(x, y, width, height, "Resolution", resolutions, res_count, res);
            y += adv;

            preset = GUI.ComboBox(x, y, width, height, "Preset", presets, preset_count, preset);
            y += adv;

            float w = width * 0.2f;
            if (GUI.Button(x, y, w, height, "Default")) {
                mode = 0;
                res = 0;
                preset = preset_count - 1;
            }

            x += w + 2;

            if (GUI.Button(x, y, w, height, "Apply")) {
                menu = 0;
            }
        }

        GUI.EndWindow();
    }

    GUI.End();
}

void StageMenu::drawBackground() {
    for (auto& backgroundLayer : backgroundLayers) {
        window->draw(backgroundLayer);
    }
}