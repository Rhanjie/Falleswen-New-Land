#include "StageGameplay.h"
#include "../GameManager.h"
StageGameplay::StageGameplay(sf::RenderWindow *window)
    : Stage(window)
    , player(sf::Color::Blue, 100, &map, &hud)
    , map(&player, &hud)
    , hud(*window, *window) {

    normalView = window->getDefaultView();
}

void StageGameplay::start(bool forceReset) {
    Stage::start(forceReset);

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
    //player.setObjectToBuild("cityHall");

    map.update(fixedMousePosition, camera.getView());
    enemies.emplace_back(sf::Color::Red, 1000, &map, &hud);
    Logger::debug("Stage changed to gameplay!");

    if (ScenarioToCopy)
    {
        // TODO(Arc) This should be fine for now, though
        // there are variables that shouldn't really be serialized.
        ScenarioMode = *ScenarioToCopy;
    }

#if 0
    else
    {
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
    }
#endif

    InitializeScenario();
}

void StageGameplay::resetGameState() {
}

void StageGameplay::exit() {
    map.reset();

    for (EnemyPlayer& enemy : enemies) {
        enemy.reset();
    }

    enemies.clear();
    player.reset();

    ScenarioMode.Clear();
    ScenarioToCopy = 0;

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
        
        //

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
        {
            gameManager.switchToEditor();
        }

        //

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

void StageGameplay::HostCustomScenario()
{
    GameplayEvents* game_events = player.GetInteractionEvents();
    if (game_events->PlacedBuilding.compare("cityHall") == 0)
    {
        hud.resetBuildingsList();
        for (int32_t index = ObjectName_Empty + 1; index < ObjectName_Max; index++)
        {
            if (index != ObjectName_CityHall)
            {
                if (ScenarioMode.BuildingAvailability[index])
                {
                    player.addNewBuilding(ScenarioObjectNames[index]);
                }
            }
        }
    }

    // execute events

    ScenarioObjective* objectives = ScenarioMode.Objectives.data();
    for (int32_t objective_index = 0; objective_index < ScenarioMode.Objectives.size(); objective_index++)
    {
        ScenarioObjective* objective = objectives + objective_index;
        if (objective->Active)
        {
            ScenarioEvent* events = objective->Events.data();
            for (int32_t event_index = 0; event_index < objective->Events.size(); event_index++)
            {
                // TODO conditionless events should take the highest priority
                ScenarioEvent* event = events + event_index;
                if (ConditionMet(&event->Condition, game_events)) // check for condition -> execute actions
                {
                    ScenarioAction* actions = event->Action.data();
                    for (int32_t action_index = 0; action_index < event->Action.size(); action_index++)
                    {
                        ExecuteAction(actions + action_index, objective);
                    }
                }
            }

            if (objective->Completed)
            {
                // execute objective complete events
            }
        }
    }
#if 0
    ScenarioEvent* events = ScenarioMode.Events.data();
    for (int32_t index = 0; index < ScenarioMode.Events.size(); index++)
    {
        ScenarioEvent *event = events + index;
        if (event->Active) // TODO(Arc) should inactive events be removed??
        {
            if (ConditionMet(&event->Condition, game_events))
            {
                event->Active = 0;
                ScenarioAction* actions = event->Action.data();
                for (int32_t index = 0; index < event->Action.size(); index++)
                {
                    ExecuteAction(actions + index);
                }
            }
        }
    }
#endif
    game_events->Clear();
}

int32_t StageGameplay::ConditionMet(const ScenarioCondition* condition, const GameplayEvents *game_events)
{
    int32_t result = 0;
    switch (condition->Type)
    {
    case ScenarioCondition_Null:
    {
        result = true;
    } break;
    case ScenarioCondition_ObjectPlaced:
    {
        // TODO GetObjectName
        if (game_events->PlacedBuilding.compare(ScenarioObjectNames[condition->ObjectPlaced.ObjectName]) == 0)
        {
            result = true;
        }
    } break;
    default:
        printf("[SCENARIO] UNDEFINED CONDITION: %i\n", (int32_t)condition->Type);
    }
    return result;
}
void StageGameplay::ExecuteAction(const ScenarioAction* action, ScenarioObjective *objective)
{
    switch (action->Type)
    {
    case ScenarioAction_UnlockBuilding:
    {
        // TODO GetObjectName
        const char* object_name = ScenarioObjectNames[action->UnlockBuilding.ObjectName];
        player.addNewBuilding(object_name);

        // TODO(Arc) PushMessageFormat
        char buffer[64];
        sprintf(buffer, "New Building Unlocked!! %s", object_name);
        hud.PushMessage(buffer);
    } break;

    case ScenarioAction_OpenDialog:
    {
        hud.OpenTutorialDialog(ScenarioMode.GetCString(action->OpenDialog.String));
    } break;
    case ScenarioAction_CompleteObjective:
    {
        objective->Active = false;
        objective->Completed = true;
        // TODO(Arc) PushMessageFormat
        char buffer[64];
        sprintf(buffer, "Objective Completed: %s", objective->Name);
        hud.PushMessage(buffer);
    } break;
    default:
        printf("[SCENARIO] UNDEFINED ACTION: %i\n", (int32_t)action->Type);
    }
}

void StageGameplay::InitializeScenario(void)
{
    if (ScenarioMode.StartWithCityHall)
    {
        player.addNewBuilding("cityHall");
        player.setObjectToBuild("cityHall");
    }

    for (int32_t index = 0; index < ResourceName_Max; index++)
    {
        player.setResource(ScenarioResourceNames[index], ScenarioMode.InitialResourceAmounts[index]);
    }
}