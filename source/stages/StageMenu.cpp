#include "StageMenu.h"

#include "../GameManager.h"

StageMenu::StageMenu(sf::RenderWindow *window): Stage(window) {
	Logger::debug("Stage changed to menu!");

	font.loadFromFile("assets/VT323-Regular.ttf");

	mapSize = "SMALL";
	terrainType = "CONTINENTS";
}

void StageMenu::start(void)
{
	
}

void StageMenu::exit(void)
{

}

void StageMenu::pollEvent(GameManager &gameManager) {
    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window->close();
        }

		if (event.type == sf::Event::KeyPressed
			&&event.key.code == sf::Keyboard::Enter)
		{
			gameManager.setStage(new StageGameplay(window, mapSize, terrainType));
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
	// Update Animation
	DeltaTime::get().update();

	float animation_speed = 1.2f;
	animation += DeltaTime::getDt() * animation_speed;

	// Reset Layout
	text_y_offset = 0.0f;
	text_id = 0;

	// Clamp Selection
	int selection_min = 1, selection_max = 2;
	selection = selection < selection_min ? selection_min
		: selection > selection_max ? selection_max
		: selection;

	// ...
	window->clear(sf::Color(0, 150, 255));
	drawMenu();
	window->display();

	// Reset Input
	right_pressed = false;
	left_pressed = false;
}

int StageMenu::pushMenuElement(sf::String string, int element_selection, int max,
	int characterSize)
{
	sf::Text text;
	text.setOutlineThickness(4.0f);
	text.setCharacterSize(characterSize);
	text.setFont(font);

	if (text_id == selection)
	{
		string.insert(0, "> ");
		string.insert(string.getSize(), " <");

		text.setCharacterSize(characterSize + 4);

		if (right_pressed)
		{
			element_selection++;
			if (element_selection > max - 1)
				element_selection = max - 1;
		}

		if (left_pressed)
		{
			element_selection--;
			if (element_selection < 0)
				element_selection = 0;
		}
	}

	text.setString(string);

	sf::Vector2f windowSize = (sf::Vector2f)window->getSize();
	sf::Vector2f windowHalfSize = windowSize / 2.0f;
	sf::FloatRect textBounds = text.getGlobalBounds();

	sf::Vector2f position;
	position.x = windowHalfSize.x - (textBounds.width / 2.0f);
	position.y = text_y_offset;
	text.setPosition(ceil(position.x),ceil(position.y));

	text_y_offset += text.getLocalBounds().height * 2.0f;
	text_id++;

	window->draw(text);

	return element_selection;
}

void StageMenu::drawMenu(void)
{
	std::string mapSizeStrings[4] =
	{
		"SMALL",
		 "MEDIUM",
		 "BIG",
		 "HUGE"
	};
	int mapSizeCount = 4;

	std::string terrainTypeStrings[4] =
	{
		"CONTINENTS",
		"LAKES",
		"ISLANDS",
		"ARCHIPELAGO"
	};
	int terrainTypeCount = 4;

	mapSize = mapSizeStrings[mapSizeSelection];
	terrainType = terrainTypeStrings[terrainTypeSelection];

	// Title
	pushMenuElement("FALLESWEN: NEW LAND", 0, 0, 150);
	text_y_offset += 40.0f;

	// Configuration
	mapSizeSelection = pushMenuElement("MAP SIZE: " + mapSize, mapSizeSelection, mapSizeCount);
	terrainTypeSelection = pushMenuElement("TERRAIN TYPE: " + terrainType, terrainTypeSelection, terrainTypeCount);
	text_y_offset += 245.0f;

	// ...
	pushMenuElement("Press ENTER to start the game!", 0, 85);
}