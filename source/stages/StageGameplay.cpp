#include "StageGameplay.h"
#include "../GameManager.h"

#include "../utilities/utilities.h"
#include "../utilities/TileIterator.h"

StageGameplay::StageGameplay(sf::RenderWindow *window)
    : Stage(window)
    , player(sf::Color::Blue, 100, &map, &hud)
    , map(&player, &hud)
    , hud(*window, *window) {

    normalView = window->getDefaultView();
}

void StageGameplay::start() {
	this->resetGameState();

    sf::Listener::setGlobalVolume(50);

    std::vector<std::string> titles = {"shades_of_orange", "dawn"};
    //SoundManager::loadNewMusic(titles);

    unsigned int newWidth = window->getSize().x;
    unsigned int newHeight = window->getSize().y;

	normalView.setSize(newWidth, newHeight);
    normalView.setCenter(newWidth / 2, newHeight / 2);

	int index = map.getIndexFromMapCoords(map.getMapSize() / 2);
	sf::Vector2f mapCenter = map.getTile(index)->getCenterPosition();

	camera.init(sf::Vector2f(newWidth, newHeight), mapCenter);

	debug.camera = camera;

    hud.init(&player, window->getSize(), player);
    player.setObjectToBuild("cityHall");

    map.update(fixedMousePosition, camera.getView());

#if 0
    enemies.emplace_back(sf::Color::Red, 1000, &map, &hud);
#endif
    Logger::debug("Stage changed to gameplay!");
}

void StageGameplay::exit() {
    map.reset();

    for (EnemyPlayer& enemy : enemies) {
        enemy.reset();
    }

    enemies.clear();
    player.reset();

    SoundManager::clearAll();
}

void StageGameplay::setMapSettings(GameplayOptions &gameplayOptions) {
    map.setOptions(gameplayOptions.mapSize, gameplayOptions.terrainType, gameplayOptions.resourcesNum);
}

static int32_t GetTileIndex(sf::Vector2f position, Map *map)
{
    int32_t result = -1;
    {
        MapTile* tile = map->getTile(map->getTileIndex(position));
        if (tile)
        {
            result = (int32_t)tile->getIndex();
        }
    }

    return result;
}

void StageGameplay::HandleMouseButtonEvent(const sf::Event& event)
{
    UserInteraction& interaction = player.getInteraction();
    interaction.HandleMouseEvent(event, fixedMousePosition);
    
    if (event.type == sf::Event::MouseMoved && IsDragging)
    {
        sf::Vector2f distance = fixedMousePosition - DragStartCursorPos;
        float delta = fabsf(sqrtf(distance.x * distance.x + distance.y * distance.y));
        
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left) &&
            delta >= 50.0f)
        {
            // Open selection rectangle.
            if (interaction.getChosenID().empty() && !interaction.isSelectionMode())
            {
                interaction.setStartMousePosition(DragStartCursorPos);
                interaction.setSecondMousePosition(DragStartCursorPos);

                interaction.setSelectionMode(true);
            }

        }
    }

    if (event.type == sf::Event::MouseButtonPressed)
    {
        // Clear the selection on right click.
        if (event.mouseButton.button == sf::Mouse::Right)
        {
            interaction.setSelectionMode(false);
            interaction.setChosenObject("");
            player.clearChosenWarriors();

            map.clearObjectInfo();
        }
    }

    if (event.type == sf::Event::MouseButtonReleased)
    {
        if (event.mouseButton.button == sf::Mouse::Left)
        {
            // Disable the selection rectangle.
            if (interaction.isSelectionMode() && interaction.isMouseMoved())
            {
                sf::FloatRect rect = interaction.getRect();

                player.chooseWarriorsUnderSelection(rect);
                interaction.setSelectionMode(false);
            }

            // Give orders to warriors and what-have-you.
            else if (!player.getChosenWarriors().empty())
            {
                if (player.getChosenObject() != nullptr)
                {
                    auto building = dynamic_cast<MapBuilding*>(player.getChosenObject());
                    if (building != nullptr) {
                        if (building->getOwner() != &player) {
                            //player.giveGoToOrder(building->getLowestTile());
                            player.giveAttackOrder(building);
                        }
                    }
                }

                //player.giveGoToOrder(player.getLowestTile());
                MapTile* clickedTile = map.getTile(fixedMousePosition, Map::CheckType::WHOLE);

                player.giveGoToOrder(clickedTile);
            }

            else player.interact();

            interaction.setSelectionMode(false);
        }

        // Copy the right-clicked object into the selection. This should work only in debug mode.
        if (event.mouseButton.button == sf::Mouse::Right)
        {
            MapObject* object = player.getChosenObject();
            if (object != nullptr && object->getType() != "cityHall") {
                interaction.setChosenObject(object->getType());
            }
        }
    }
}

void StageGameplay::HandleDrag(const sf::Event& event)
{
    DragEnded = 0;
    {
        if (event.type == sf::Event::MouseButtonPressed)
        {
            IsDragging = 0;
            DragStart = GetTileIndex(fixedMousePosition, &map);
            if (DragStart >= 0)
            {
                IsDragging = true;
                DragStartCursorPos = fixedMousePosition;
            }
        }

        if (event.type == sf::Event::MouseButtonReleased
            && IsDragging)
        {
            IsDragging = 0;
            DragEnd = GetTileIndex(fixedMousePosition, &map);
            if (DragEnd >= 0)
            {
                DragEnded = true;
            }
        }
    }
}

void StageGameplay::pollEvent(GameManager &gameManager) {
    DeltaTime::get().update();

    while (window->pollEvent(event)) {
        hud.processEvent(event);

        if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::F1)
            {
                Save("saves/0.save");
                hud.PushMessage("Game State Saved -> 0.save!!");
            }

            if (event.key.code == sf::Keyboard::F2)
            {
                Load("saves/0.save");
                hud.PushMessage("Game State Loaded!! -> 0.save");
            }
        }

        if (event.type == sf::Event::Closed) {
            SoundManager::clearAll();

            window->close();
        }

        if (event.type == sf::Event::LostFocus)
            isActive = false;

        if (event.type == sf::Event::GainedFocus)
            isActive = true;

        if (event.type == sf::Event::Resized) {
            unsigned int newWidth = event.size.width;
            unsigned int newHeight = event.size.height;

            sf::Vector2f newSize = sf::Vector2f(newWidth, newHeight);

            normalView.setSize(newSize);
            normalView.setCenter(newSize / 2.0f);

            camera.updateSize(newSize);

            hud.updateSize(sf::Vector2u(newSize));
        }

        if (isActive) {
            HandleDrag(event);

            //windowMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), normalView);
            if (!hud.ShouldDiscardInput()) {
                HandleMouseButtonEvent(event);

                (debug.enableDebugCamera ? debug.camera.handleEvent(event) : camera.handleEvent(event));             
            }
        }
    }
}

void StageGameplay::serve(GameManager &gameManager) {
    if (isActive) {
        if (this->updatePauseMenu(gameManager)) {
            return;
        }

        this->updateSection(gameManager);
        this->renderSection();
    }
}

void StageGameplay::updateSection(GameManager &gameManager) {
    sf::Vector2f cameraCenter = camera.getCenter();

    fixedMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());
    centerTilePosition = Camera::getMapPosition(cameraCenter);

    // Fog
    map.DimTileAlpha = player.getCityHall() ? 0.5f : 0.0f;

    if (player.getInteraction().getChosenID() == "cityHall")
    {
        map.RevealFog(fixedMousePosition, 10);
    }

    //

    float zoom = camera.getZoom();
    sf::Listener::setPosition(cameraCenter.x, (zoom - 0.4) * 600, cameraCenter.y);

    hud.getMinimap().moveMinimap(centerTilePosition.x, centerTilePosition.y);

    UserInteraction& interaction = player.getInteraction();
    if (interaction.isSelectionMode()) {
        interaction.setSecondMousePosition(fixedMousePosition);
    }

    this->updateCamera();
    player.update();
    player.updateMouse(fixedMousePosition);

    for (auto& enemy : enemies) {
        enemy.update();
        enemy.updateAI();
    }

    map.update(fixedMousePosition, camera.getView());
    SoundManager::update();
}

void StageGameplay::renderSection() {  
    
    window->clear(sf::Color(0, 0, 0));

    map.render(*window);

    {

        MapBuilding* target = hud.GetTarget();
        if (target)
        {
            Human* worker = target->getWorker();
            if (worker)
            {
                TileIterator it(map.getTileIndex2D(target->getCenterPosition()),
                    worker->getRange(), map.getBounds());

                for (; it.Valid; it.Advance())
                {
                    if (it.InsideRadius())
                    {
                        MapTile* tile = map.GetTile(it.At);
                        RenderSprite(*window, ResourceManager::getTexture("brush"),
                            tile->getPosition(), sf::Color(255, 255, 255, 50));
                    }
                }
            }
        }        
    }
    //

    window->draw(player);

    this->drawCameraRegion();

    window->setView(normalView);
    /*{ //TODO: Check it out
        sf::Vector2f size = (sf::Vector2f)window->getSize();
        sf::FloatRect visibleArea(0.0f, 0.0f, size.x, size.y);
        window->setView(sf::View(visibleArea));
    }*/

    float deltaTime = DeltaTime::getDt();
    sf::Vector2f debugMousePosition = sf::Vector2f(sf::Mouse::getPosition(*window));
    hud.UpdateAndDraw(deltaTime, debugMousePosition);

    window->display();
}

void StageGameplay::resetGameState() {
}

void StageGameplay::updateCamera() {
    if (debug.enableDebugCamera != hud.isEnableDebugCamera()) {
        debug.enableDebugCamera = hud.isEnableDebugCamera();
        debug.camera = camera;
    }

    if (debug.enableDebugCamera) {
        window->setView(debug.camera.getView());

        if (true) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift))
                camera.handleInput(fixedMousePosition);

            else debug.camera.handleInput(fixedMousePosition);
        }

        fixedMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), debug.camera.getView());
        centerTilePosition = Camera::getMapPosition(sf::Vector2f(debug.camera.getCenter()));
    }

    else {
        window->setView(camera.getView());
        camera.handleInput(fixedMousePosition);

        fixedMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());
        centerTilePosition = Camera::getMapPosition(sf::Vector2f(camera.getCenter()));
    }
}

void StageGameplay::drawCameraRegion() {
    if (debug.enableDebugCamera) {
        sf::View view = camera.getView();

        sf::RectangleShape shape;
        shape.setFillColor(sf::Color(255, 0, 255, 100));
        shape.setSize(view.getSize());
        shape.setPosition(view.getCenter() - shape.getSize() / 2.0f);

        window->draw(shape);
    }
}
bool StageGameplay::updatePauseMenu(GameManager &gameManager) {
    switch (hud.getMenuButtonStatus()) {
        case Hud::SAVE:
            //gameManager.save("name")
            break;
        case Hud::LOAD:
            //gameManager.load("name")
            break;
        case Hud::MAIN_MENU:
            gameManager.switchToMenu();

            return true;
        case Hud::EXIT:
            window->close();
            break;
        default:
            break;
    }

    return false;
}

void StageGameplay::Load(const char* path)
{
    ByteStream stream = {};
    stream.LoadFromFile(path);

    map.Read(&stream, player);
    player.Read(&stream);

    assert(stream.At == stream.Capacity);
    free(stream.Bytes);
}

void StageGameplay::Save(const char* path)
{
    ByteStream stream = {};
    stream.Create(65536);

    map.Write(&stream);
    player.Write(&stream);

    stream.SaveToFile(path);
    free(stream.Bytes);
}