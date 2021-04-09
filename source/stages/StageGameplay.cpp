#include "StageGameplay.h"
#include "../GameManager.h"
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
    SoundManager::loadNewMusic(titles);

    unsigned int newWidth = window->getSize().x;
    unsigned int newHeight = window->getSize().y;

	normalView.setSize(newWidth, newHeight);
    normalView.setCenter(newWidth / 2, newHeight / 2);

	int index = map.getIndexFromMapCoords(map.getMapSize() / 2);
	sf::Vector2f mapCenter = map.getTile(index)->getCenterPosition();

	camera.init(sf::Vector2f(newWidth, newHeight), mapCenter);

	debug.camera = camera;

    hud.init(&player, &ScenarioMode, window->getSize(), player);
    player.setObjectToBuild("cityHall");

    map.update(fixedMousePosition, camera.getView());
    enemies.emplace_back(sf::Color::Red, 1000, &map, &hud);
    Logger::debug("Stage changed to gameplay!");

    
#if 1
    switch (ScenarioIndex)
    {
    case 0:
    {
        ScenarioMode.MakeDefaultScenario();
    } break;
    case 1:
    {
        ScenarioMode.MakeTutorialScenario1();
    } break;
    case 2:
    {
        ScenarioMode.MakeTutorialScenario2();
    } break;
    }
#else
    ScenarioMode.Mode = Scenario_Edit;
#endif
}

void StageGameplay::exit() {
    map.reset();

    for (EnemyPlayer& enemy : enemies) {
        enemy.reset();
    }

    enemies.clear();
    player.reset();

    ScenarioMode.Clear();

    SoundManager::clearAll();
}

void StageGameplay::setMapSettings(GameplayOptions &gameplayOptions) {
    map.setOptions(gameplayOptions.mapSize, gameplayOptions.terrainType, gameplayOptions.resourcesNum);
    ScenarioIndex = gameplayOptions.scenario;
}

void StageGameplay::pollEvent(GameManager &gameManager) {
    DeltaTime::get().update();

    while (window->pollEvent(event)) {
        hud.processEvent(event);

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
            windowMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), normalView);

            UserInteraction& interaction = player.getInteraction();

            if (!hud.ShouldDiscardInput()) {
                (debug.enableDebugCamera ? debug.camera.handleEvent(event) : camera.handleEvent(event));

                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        if (!hud.interact(map, windowMousePosition)) {
                            if (interaction.getChosenID().empty()) {
                                interaction.setStartMousePosition(fixedMousePosition);
                                interaction.setSecondMousePosition(fixedMousePosition);

                                interaction.setSelectionMode(true);
                            }
                        }
                    }

                    if (event.mouseButton.button == sf::Mouse::Right) {
                        interaction.setSelectionMode(false);
                        interaction.setChosenObject("");
                        player.clearChosenWarriors();

                        map.clearObjectInfo();
                    }
                }

                if (event.type == sf::Event::MouseButtonReleased) {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        if (interaction.isSelectionMode() && interaction.isMouseMoved()) {
                            sf::FloatRect rect = interaction.getRect();

                            player.chooseWarriorsUnderSelection(rect);
                            interaction.setSelectionMode(false);
                        }

                        else if (!player.getChosenWarriors().empty()) {
                            MapTile* clickedTile = map.getTile(fixedMousePosition, Map::CheckType::WHOLE);

                            player.giveGoToOrder(clickedTile);
                        }

                        else player.interact();

                        interaction.setSelectionMode(false);
                    }

                    if (event.mouseButton.button == sf::Mouse::Right) {
                        MapObject *object = player.getChosenObject();
                        if (object != nullptr && object->getType() != "cityHall") {
                            interaction.setChosenObject(object->getType());
                        }
                    }
                }
            }
        }
    }
}

void StageGameplay::serve(GameManager &gameManager) {
    if (isActive) {
        if (this->updatePauseMenu(gameManager)) {
            return;
        }

        HostCustomScenario();
        this->updateSection(gameManager);
        this->renderSection();
    }
}

void StageGameplay::updateSection(GameManager &gameManager) {
    sf::Vector2f cameraCenter = camera.getCenter();

    fixedMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());
    centerTilePosition = Camera::getMapPosition(cameraCenter);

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
    window->clear(sf::Color(0, 150, 255));

    map.render(*window);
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

void StageGameplay::HostCustomScenario(void)
{
    GameplayEvents* events = player.GetInteractionEvents();
    if (ScenarioMode.Mode == Scenario_Execute)
    {
        if (events->PlacedBuilding == "cityHall")
        {
            hud.resetBuildingsList();
            if (ScenarioMode.UnlockBasicBuildingsAfterPlacingTheCityHall)
            {
                player.addBasicBuildings();
            }
        }

        ObjectiveHeader* header = (ObjectiveHeader*)ScenarioMode.GetObjectiveIfExist();
        if (header)
        {
            if (!header->IsInitialized)
            {
                header->IsInitialized = true;
                if (header->Details)
                {
                    ScenarioMode.IsDescriptionDialogOpen = true;
                }
                char buffer[64] = "";
                ((ScenarioObjective*)header)->GetName(buffer, 64);

                char message[128] = "";
                sprintf(message, "New Objective - %s", buffer);

                hud.PushMessage(message);
            }

            switch (header->Condition)
            {
                case Condition_PlaceAnObject:
                {
                    ConditionPlaceAnObject* objective = (ConditionPlaceAnObject*)header;
                    if (events->PlacedBuilding.compare(ScenarioObjectNames[objective->ObjectName]) == 0)
                    {
                        objective->IsAccomplished = true;
                    }
                } break;
            
                case Condition_GatherResources:
                {
                    ConditionGatherResources* objective = (ConditionGatherResources*)header;
                    objective->GatheredAmount += events->GatheredResources[ScenarioResourceNames[objective->Resource]];
                    if (objective->GatheredAmount >= objective->RequiredAmount)
                    {
                        objective->IsAccomplished = true;
                    }
                } break;

                case Condition_Null:
                {
                    if (ScenarioMode.IsDescriptionDialogOpen == false)
                    {
                        header->IsAccomplished = true;
                    }
                } break;
            }
            
            if (header->IsAccomplished)
            {
                if (header->BuildingToUnlock)
                {
                    player.addNewBuilding(ScenarioObjectNames[header->BuildingToUnlock]);
                }
                ScenarioMode.State++;
            }
        }
        else
        {
            ScenarioMode.Mode = Scenario_Completed;
            hud.PushMessage("Scenario completed!!");
            hud.PushMessage("PRESS ESC TO RETURN TO THE MAIN MENU");
        }
    }

    events->Clear();
}