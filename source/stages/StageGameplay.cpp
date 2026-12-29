#include "StageGameplay.h"
#include "../GameManager.h"

#include "../utilities/TileIterator.h"
#include "../utilities/DeltaTime.h"
#include "../utilities/Logger.h"
#include "../utilities/SoundManager.h"
#include "../players/PlayerData.h"
#include "../utilities/ByteStream.h"

StageGameplay::StageGameplay(sf::RenderWindow *window)
    : Stage(window)
    , player(sf::Color::Blue, 100, &map, &hud, PlayerData::PLAYER)
    , map(&player, &hud)
    , hud(*window, *window) {

    normalView = window->getDefaultView();
}

void StageGameplay::start() {
	this->resetGameState();

    window->setFramerateLimit(0);
    sf::Listener::setGlobalVolume(50);

    std::vector<std::string> titles = {"shades_of_orange", "dawn"};
    SoundManager::loadNewMusic(titles);

    unsigned int newWidth = window->getSize().x;
    unsigned int newHeight = window->getSize().y;

	normalView.setSize(newWidth, newHeight);
    normalView.setCenter(newWidth / 2, newHeight / 2);

    callPathtracingTest();

	int index = map.getIndexFromMapCoords(map.getMapSize() / 2);
	sf::Vector2f mapCenter = map.getTile(index)->getCenterPosition();

	camera.init(sf::Vector2f(newWidth, newHeight), mapCenter);

	debug.camera = camera;

    //enemies.emplace_back(sf::Color::Red, 1000, &map, &hud, PlayerData::ENEMY);

    Logger::debug("Stage changed to gameplay!");
}

void StageGameplay::callPathtracingTest() {
    GameplayOptions options = GameplayOptions();
    options.mapSize = Map::Size::MEDIUM;
    options.terrainType = Map::Type::CONTINENTS;
    options.resourcesNum = Map::ResourcesNum::RICH;
    setMapSettings(options);

    map.update(fixedMousePosition, camera.getView());
    hud.init(&player, window->getSize(), player);

    //player.createBuilding("cityHall", position);

    auto interaction = player.getInteraction();
    interaction.setChosenObject("cityHall");
    interaction.selectTileAndObject(sf::Vector2i(100, 20));
    interaction.interact();
    interaction.setChosenObject("");

    for (int i = 0; i < 100; i++) {
        player.RecruitUnit("warrior", player.getCityHall());
    }

    auto index = map.getIndexFromMapCoords(sf::Vector2i(190, 180));
    auto target = map.getTile(index);
    //player.giveGoToOrder(target);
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
            player.getInteraction().HandleDrag(event, fixedMousePosition);

            //windowMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), normalView);
            if (!hud.ShouldDiscardInput()) {
                HandleMouseButtonEvent(event);

                (debug.enableDebugCamera ? debug.camera.handleEvent(event) : camera.handleEvent(event));             
            }
        }
    }
}

void StageGameplay::HandleMouseButtonEvent(const sf::Event& event)
{
    UserInteraction& interaction = player.getInteraction();

    interaction.HandleMouseEvent(event, fixedMousePosition);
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
        map.RevealFog(fixedMousePosition, 3);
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

    MapBuilding* target = hud.GetTarget();
    if (target) {
        Human* worker = target->getWorker();
        if (worker) {
            TileIterator it(map.getTileIndex2D(target->getCenterPosition()),
                worker->getRange(), map.getBounds());

            for (; it.Valid; it.Advance()) {
                if (it.InsideRadius()) {
                    MapTile* tile = map.GetTile(it.At);

                    //TODO: Improve that and uncomment when will be ready
                    //tile->setColor(sf::Color(100, 100, 100);
                    //RenderSprite(*window, ResourceManager::getTexture("brush"),
                    //    tile->getPosition(), sf::Color(255, 255, 255, 50));
                }
            }
        }
    }        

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

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift))
            camera.handleInput(fixedMousePosition);

        else debug.camera.handleInput(fixedMousePosition);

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