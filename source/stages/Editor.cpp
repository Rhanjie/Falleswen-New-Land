#include "Editor.h"
#include "../GameManager.h"

Editor::Editor(sf::RenderWindow* window) :
	Stage(window),
    UserInterface(*window, Font),

    // TODO(Arc) Let's just hope any of these aren't *actually* calling the HUD when drawing.
    Players(sf::Color::Blue, 100, &GameMap, 0),
    GameMap(&Players, 0)
{
    Window = window;
    Font.loadFromFile("assets/fonts/Roboto-Regular.ttf");
    normalView = window->getDefaultView();
}

void Editor::start() {
    GameMap.setOptions(Map::SMALL, Map::Type::CONTINENTS, Map::NORMAL);
    GameMap.generate();

    unsigned int newWidth = window->getSize().x;
    unsigned int newHeight = window->getSize().y;

    normalView.setSize(newWidth, newHeight);
    normalView.setCenter(newWidth / 2, newHeight / 2);

    int index = GameMap.getIndexFromMapCoords(GameMap.getMapSize() / 2);
    sf::Vector2f mapCenter = GameMap.getTile(index)->getCenterPosition();

    Cam.init(sf::Vector2f(newWidth, newHeight), mapCenter);

    MapObjects.clear();
    for (auto& object : ResourceManager::getListOfNormalObjects()) {
        MapObjects.emplace_back(object);
    }

    for (auto& plant : ResourceManager::getListOfPlants()) {
        MapObjects.emplace_back(plant);
    }

    for (auto& building : ResourceManager::getListOfBuildings()) {
        MapObjects.emplace_back(building);
    }
}

void Editor::exit() {
    // NOTE(Arc) As we want to preserve the editor state in case
    // of switching between the game and editor, we don't free anything.
}

void Editor::pollEvent(GameManager& gameManager) {
    DeltaTime::get().update();

	while (window->pollEvent(event)) {
		UserInterface.DispatchEvent(event);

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

            Cam.updateSize(newSize);

            //hud.updateSize(sf::Vector2u(newSize));
        }

        if (event.type == sf::Event::MouseButtonPressed) {
            //...
        }

        if (isActive) {
            windowMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), normalView);

            UserInteraction& interaction = Players.getInteraction();

            Cam.handleEvent(event);

            if (event.type == sf::Event::MouseButtonReleased) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    //Players.interact(); //sigsegv
                }

                if (event.mouseButton.button == sf::Mouse::Right) {
                    MapObject* object = Players.getChosenObject();
                    if (object != nullptr && object->getType() != "cityHall") {
                        //interaction.setChosenObject(object->getType()); //sigsegv
                    }
                }
            }
        }
	}
}

void Editor::serve(GameManager& gameManager) {
    if (isActive) {
        window->setView(Cam.getView());
        Cam.handleInput(fixedMousePosition);

        fixedMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), Cam.getView());
        centerTilePosition = Camera::getMapPosition(sf::Vector2f(Cam.getCenter()));

        Players.update();
        Players.updateMouse(fixedMousePosition);
        GameMap.update(fixedMousePosition, Cam.getView());

        Window->clear();
        GameMap.render(*Window);
        Window->draw(Players);

        window->setView(normalView);

        int32_t execute = 0;
        HostScenarioEditor(&execute);
        Window->display();

        if (execute) {
            GameplayOptions options;
            options.mapSize = Map::SMALL;
            options.terrainType = Map::CONTINENTS;
            options.resourcesNum = Map::NORMAL;
            gameManager.switchToGameplay(options, &Scenario);
        }
    }
}

void Editor::HostScenarioEditor(int32_t *execute)
{
    // TODO(Arc) Get rid of all the static variables.
    Interface::UserInterface* UI = &UserInterface;
    
    static const char* Editor_ObjectiveSettings = "Objective Settings";
    static const char* Editor_Toolbar = "Toolbar";
    static const char* Editor_EventWindow = "Events";
    static const char* Editor_MapGenerator = "Generator";
    static const char* Editor_Tiles = "Objects";

    static int32_t selected_objective = 0;
   
    using namespace Interface::WindowStyle;
    if (1/*scenario->Mode == Scenario_Edit*/)
    {
        UI->Begin((sf::Vector2f)sf::Mouse::getPosition(*window));
#if 1
        if (UI->BeginWindow(Editor_EventWindow, sf::FloatRect(300.0f, 40.0f, 250.0f, 500.0f), Modal | MinimizeButton | Resizable, sf::Keyboard::F3))
        {
            sf::FloatRect window_position = UI->GetWindowRect();
            float w = window_position.width;
            float h = 15.0f;
            float y = 0.0f;

            static constexpr int32_t max_filename_length = 32;
            static char filename[max_filename_length] = "scenario_name";
            UI->InputField(0.0f, y, w / 2.0f, h, "Filename", max_filename_length, filename);
            if (UI->Button(w / 2.0f, y, w / 2.0f, h, "Save"))
            {
                //ScenarioMode->SaveToFile(filename);
            }
            y += h;

            static ScenarioObjectiveCondition condition_type = Condition_Null;
            condition_type = (ScenarioObjectiveCondition)UI->ComboBox(0.0f, y, w, h, "ConditionType", ScenarioConditionNames, Condition_Max, (int32_t)condition_type);
            y += h;
            if (UI->Button(0.0f, y, w / 3.0f, h, "Add"))
            {
                ScenarioObjective* objective = Scenario.PushObjective(condition_type);
            }
            if (UI->Button(w / 3.0f, y, w / 3.0f, h, "Remove"))
            {
                if (selected_objective < Scenario.Objectives.size())
                {
                    Scenario.Objectives.erase(Scenario.Objectives.begin() + selected_objective);
                    if (selected_objective > 0)
                    {
                        selected_objective--;
                    }
                }
            }
            if (UI->Button((w / 3.0f) * 2.0f, y, w / 3.0f, h, "Execute"))
            {

            }
            y += h;

            // CONDITION LIST

            // TODO(Arc) This scrollbar stuff here really should be automated.
            float scrollbar_width = 12.0;
            float scrollbar_height = window_position.height - y;
            float scrollbar_y = y;
            w -= scrollbar_width;
            static float scroll_value = 0.0f;

            UI->BeginView(0.0f, y, w, scrollbar_height, 0.0f);
            y = 0.0f;
            for (int32_t index = 0; index < Scenario.Objectives.size(); index++)
            {
                ScenarioObjective* objective = &Scenario.Objectives[index];

                char name[64];
                objective->GetName(name, 64);

                char buffer[8] = {};
                sprintf(buffer, "%i", index);
                UI->PushID(buffer); // TODO(Arc) Add PushId that takes an index.
                if (UI->Button(0.0f, y - (scroll_value * scrollbar_height), w, h, name, 0, index == selected_objective))
                {
                    selected_objective = index;
                    UI->OpenDialog(Editor_ObjectiveSettings);
                }
                UI->PopID();
                y += h;
            }
            UI->EndView();
            scroll_value = UI->ScrollbarV(sf::FloatRect(w, scrollbar_y, scrollbar_width, scrollbar_height), "Objective Scrollbar", 500.0f, scrollbar_height, scroll_value);

            UI->EndWindow();
        }
#endif
        if (UI->BeginWindow(Editor_ObjectiveSettings, sf::FloatRect(300.0f, 250.0f, 200.0f, 200.0f), Modal | MinimizeButton))
        {
            sf::FloatRect window_position = UI->GetWindowRect();
            float w = window_position.width;
            float h = 15.0f;
            float y = 0.0f;

            ScenarioObjective* objective = (ScenarioObjective*)Scenario.GetObjectiveIfExist(selected_objective);
            if (objective)
            {
                UI->ComboBox(0.0f, y, w, h, "ConditionType", ScenarioConditionNames, Condition_Max, (int32_t)objective->Header.Condition);
                y += h;
                switch (objective->Header.Condition)
                {
                case Condition_PlaceAnObject:
                {
                    ConditionPlaceAnObject* condition = (ConditionPlaceAnObject*)objective;
                    condition->ObjectName = (ScenarioObjectName)UI->ComboBox(0.0f, y, w, h, "ObjectName", ScenarioObjectNames, ObjectName_Max, (int32_t)condition->ObjectName);
                } break;

                case Condition_GatherResources:
                {
                    ConditionGatherResources* condition = (ConditionGatherResources*)objective;
                    static const char* numbers[] =
                    {
                        "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99", "100",
                    };
                    condition->Resource = (ScenarioResourceName)UI->ComboBox(0.0f, y, w, h, "ResourceType", ScenarioResourceNames, ResourceName_Max, (int32_t)condition->Resource);
                    y += h;
                    condition->RequiredAmount = UI->ComboBox(0.0f, y, w, h, "RequiredAmount", numbers, 100, condition->RequiredAmount);
                    y += h;
                } break;
                }
            }
            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Tiles, sf::FloatRect(200.0f, 200.0f, 200.0f, 200.0f), Modal | MinimizeButton | Resizable, sf::Keyboard::F5))
        {
            sf::Vector2f window_size = UI->GetWindowSize();
            float scrollbar_width = 12.0f;
            window_size.x -= scrollbar_width;
            float item_w = 40.0f;
            int32_t items_per_row = (int32_t)floorf(window_size.x / item_w);


            float x = 0.0f;
            float y = 0.0f;
            int32_t col = 0;
            for (int32_t index = 0; index < MapObjects.size(); index++)
            {
                // TODO(Arc) Cache the textures on load time.
                MapObjectMetadata* item = &MapObjects[index];

                ExTexture& iconTexture = (!item->IconTextureName.empty())
                        ? ResourceManager::getTexture(item->IconTextureName)
                        : ResourceManager::getTexture(item->StringID);

                if (UI->Button(x, y, item_w, item_w, item->StringID.c_str(), &iconTexture))
                {

                }
                UI->Tooltip(item->StringID.c_str());
                x += item_w;
                col++;
                if (col >= items_per_row)
                {
                    x = 0.0f;
                    y += item_w;
                    col = 0;
                }
            }
            static float scroll_value = 0.0f;
            scroll_value = UI->ScrollbarV(sf::FloatRect(window_size.x, 0.0f, scrollbar_width, window_size.y), "Scrollbar", 3.0f, 0.5f, scroll_value);
            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Toolbar, sf::FloatRect(0.0f, 0.0f, 2000.0f, 20.0f), NoTitlebar))
        {
            float w = 120.0f;
            float h = 20.0f;
            if (UI->AutoButton(w, h, "Events [F3]"))
            {
                UI->ToggleWindow(Editor_EventWindow);
            }
            if (UI->AutoButton(w, h, "Generator [F4]"))
            {

            }
            if (UI->AutoButton(w, h, "Tiles [F5]"))
            {
                UI->ToggleWindow(Editor_Tiles);
            }
            if (UI->AutoButton(w, h, "Execute [F9]"))
            {
                Scenario.State = 0;
                Scenario.UnlockBasicBuildingsAfterPlacingTheCityHall = true;

                *execute = true;
                // TOOD(Arc) This should somehow cause the game to setup the default gameplay state,
                // do the cleanup, load the scenario map etc.
            }
            UI->EndWindow();
        }

        UI->End();
    }
}