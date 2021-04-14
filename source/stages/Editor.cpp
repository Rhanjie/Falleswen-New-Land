#include "Editor.h"
#include "../GameManager.h"

typedef sf::FloatRect Vec4;

ScenarioVariableData::ScenarioVariableData(ScenarioVariable self)
{
    SelfReference = self;
}

Editor::Editor(sf::RenderWindow* window) :
	Stage(window),
    userInterface(*window, font),

    // TODO(Arc) Let's just hope any of these aren't *actually* calling the HUD when drawing.
    player(sf::Color::Blue, 100, &map, 0),
    map(&player, 0)
{
    this->window = window;
    font.loadFromFile("assets/fonts/Roboto-Regular.ttf");
    WindowView = window->getDefaultView();
}

void Editor::ResizeViews(sf::Vector2f size)
{
    WindowView.setSize(size);
    WindowView.setCenter(size / 2.0f);
    camera.updateSize(size);

}

void Editor::start(bool forceReset)
{
    Stage::start(forceReset);

    camera.init(sf::Vector2f(), sf::Vector2f());
    map.setOptions(Map::SMALL, Map::Type::CONTINENTS, Map::NORMAL);
    map.generate();

    ResizeViews((sf::Vector2f)window->getSize());
}

void Editor::exit()
{
    // NOTE(Arc) As we want to preserve the editor state in case
    // of switching between the game and editor, we don't free anything.
}

void Editor::resetGameState(void)
{

}

void Editor::pollEvent(GameManager& gameManager)
{
    sf::Event event;
	while (window->pollEvent(event))
    {
		userInterface.DispatchEvent(event);
        DispatchEvent(event);

        if (event.type == sf::Event::Resized)
        {
            ResizeViews((sf::Vector2f)sf::Vector2u(event.size.width, event.size.height));
        }

        if (isActive) 
        {
            camera.handleEvent(event);
        }
	}

    isActive = true;
}

void Editor::serve(GameManager& gameManager) {
    if (isActive)
    {     
        DeltaTime::get().update();

        window->clear(sf::Color::Magenta);  

        camera.handleInput(window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView()));
        window->setView(camera.getView());

        map.ComputeVisibilityRangeForView(camera.getView());
        map.render(*window);
        window->draw(player);

        window->setView(WindowView);
        int32_t change_to_game = 0;
        hostScenarioEditor(&change_to_game);

        window->display();

        if (change_to_game)
        {
            //TODO: Find a way to transfer map
            gameManager.switchToGameplayFromEditor(&scenario);
        }
    }
}

static void EditObjectName(Interface::UserInterface* UI, ScenarioObjectName* name, float y, float w, float h)
{
    *name = (ScenarioObjectName)UI->ComboBox(0.0f, y, w, h, "ObjectName", ScenarioObjectNames, ObjectName_Max, (int32_t)*name);
}

static void EditResourceName(Interface::UserInterface* UI, ScenarioResourceName* name, float y, float w, float h)
{
    *name = (ScenarioResourceName)UI->ComboBox(0.0f, y, w, h, "ResourceType", ScenarioResourceNames, ResourceName_Max, (int32_t)*name);
}

static void EditInt32(Interface::UserInterface* UI, int32_t* value, float y, float w, float h)
{
    static const char* numbers[] =
    {
        "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99", "100",
    }; // This is fine.
    *value = UI->ComboBox(0.0f, y, w, h, "Int32", numbers, 100, *value);
}

static void EditCondition(Interface::UserInterface* UI, ScenarioCondition* condition, float y, float w, float h)
{
    condition->Type = (ScenarioConditionType)UI->ComboBox(0.0f, y, w, h, "ConditionType", ScenarioConditionNames, Condition_Max, (int32_t)condition->Type);

    y += h;

    switch (condition->Type)
    {
    case Condition_ObjectPlaced:
    {
        EditObjectName(UI, &condition->PlaceAnObject.ObjectName, y, w, h);
    } break;

    case Condition_ResourceAcquired:
    {
        EditResourceName(UI, &condition->GatherResources.Resource, y, w, h);
        y += h;
        EditInt32(UI, &condition->GatherResources.RequiredAmount, y, w, h);
        y += h;
    } break;
    }
}

static void EditAction(Interface::UserInterface* UI, CustomScenario *scenario, ScenarioVariable variable, ScenarioAction *event, float y, float w, float h)
{
    event->Type = (ScenarioActionType)UI->ComboBox(0.0f, y, w, h, "EventType", ScenarioActionNames, Action_Max, (int32_t)event->Type);
    
    y += h;

    switch (event->Type)
    {
        case Action_UnlockBuilding:
        {
            EditObjectName(UI, &event->UnlockBuilding.ObjectName, y, w, h);
            y += h;
        } break;
        case Action_AddResources:
        {
            EditResourceName(UI, &event->AddResources.Resource, y, w, h);
            y += h;
            EditInt32(UI, &event->AddResources.Amount, y, w, h);
        } break;
        case Action_OpenDialog:
        {
            const char* name = "NULL";
            ScenarioVariableData* data = scenario->GetVariable(event->OpenDialog.String);
            if (data)
            {
                name = data->Name;
            }

            if (UI->Button(0.0f, y, w, h, name))
            {
                event->OpenDialog.String = variable;
            }
        } break;
    }
}

struct Cursor
{
    float RowHeight;
    float RowWidth;
    float FullHeight;
    float X;
    float Y;
};

struct Row
{
    int32_t Size;
    int32_t CurrentIndex;
    float X;
    float Y;
    float ItemWidth;
    float ItemHeight;
};

static Row BeginRow(const Cursor* cursor, int32_t size)
{
    Row result = {};
    result.Size = size;
    result.X = cursor->X;
    result.Y = cursor->Y;
    result.ItemHeight = cursor->RowHeight;
    result.ItemWidth = cursor->RowWidth / (float)size;

    return result;
}

static void EndRow(Cursor *cursor, const Row *row)
{
    cursor->Y += row->ItemHeight;
}

static int32_t Button(Interface::UserInterface *UI, Row* row, const char* text, int32_t highlight = 0)
{
    int32_t result = UI->Button(row->X, row->Y, row->ItemWidth, row->ItemHeight, text, 0, highlight);
    row->X += row->ItemWidth;
    row->CurrentIndex++;
    return result;
}

static Cursor MakeCursor(float x, float y, sf::Vector2f view_size, float row_height)
{
    Cursor result = {};
    result.RowHeight = row_height;
    result.RowWidth = view_size.x;
    result.FullHeight = view_size.y;
    result.X = x;
    result.Y = y;
    return result;
}

#if 0
template<class Type>
static void List(Interface::UserInterface* UI, Cursor* cursor, const Type* data, int32_t count, const char *(*get_item_name)(const Type *, int32_t), int32_t *value)
{

}
#else
static void List(Interface::UserInterface* UI, Cursor* cursor, const char *name, float height, const void* data, int32_t count, const char* (*get_item_text)(const void*, int32_t), int32_t* value, float *scroll_value)
{
    UI->PushID(name);
    UI->BeginView(cursor->X, cursor->Y, cursor->RowWidth, height, 0.0f);
    const float content_height = height * 5.0f;
    const float scrollbar_w = Editor::ScrollbarWidth;
    float y = 0.0f;
    float w = cursor->RowWidth - scrollbar_w;
    for (int32_t index = 0; index < count; index++)
    {
        UI->PushID(&index, sizeof(index));
        const char* text = get_item_text(data, index);
        if (text == 0)
        {
            text = "Undefined Item";
        }
        if (UI->Button(0.0f, y - (*scroll_value * content_height), w, cursor->RowHeight, text, 0, *value == index))
        {
            *value = index;
        }
        y += cursor->RowHeight;
        UI->PopID();
    }
    UI->EndView();
    *scroll_value = UI->ScrollbarV(sf::FloatRect(cursor->X + w, cursor->Y, scrollbar_w, height), "Scrollbar", content_height, height, *scroll_value);
    cursor->Y += height;
    UI->PopID();
}

// vector bound checks - coming in C++22
template<typename Type>
static int32_t InBounds(int32_t index, const std::vector<Type> *vector)
{
    int32_t result = index >= 0 && index < vector->size();
    return result;
}

template<typename Type>
static Type* GetIfInBounds(int32_t index, std::vector<Type> *vector)
{
    Type* result = 0;
    if (InBounds(index, vector))
    {
        result = vector->data() + index;
    }
    return result;
}

template<typename Type>
static void EditList(Interface::UserInterface* UI, Cursor* cursor, const char* name, float height, std::vector<Type>* vector, const char* (*get_item_text)(const void*, int32_t), int32_t* value, float* scroll_value)
{
    UI->PushID(name);
    Row row = BeginRow(cursor, 3);
    if (Button(UI, &row, "Insert"))
    {
        if (InBounds(*value, vector))
        {
            vector->insert(vector->begin() + ((size_t)*value + 1), Type());
        }
        else
        {
            vector->emplace_back();
        }
    }
    if (Button(UI, &row, "Delete"))
    {
        if (InBounds(*value, vector))
        {
            vector->erase(vector->begin() + (*value)--);
        }
    }
    if (Button(UI, &row, "Copy"))
    {
        if (InBounds(*value, vector))
        {
            assert(0);
        }
    }
    EndRow(cursor, &row);
    UI->PopID();
    List(UI, cursor, name, height, vector->data(), vector->size(), get_item_text, value, scroll_value);
}
#endif

static const char* GetScenarioEventItemText(const void *data, int32_t index)
{
    ScenarioEvent* event = (ScenarioEvent*)data + index;
    const char* result = event->Name;// ScenarioConditionNames[event->Condition.Type];
    if (event->Name[0] == 0)
    {
        result = "Unnamed Event";
    }
    return result;
}

static const char* GetScenarioActionItemText(const void* data, int32_t index)
{
    ScenarioAction* action = (ScenarioAction*)data + index;
    const char* result = ScenarioActionNames[action->Type];
    return result;
}

void Editor::hostScenarioEditor(int32_t *execute)
{
    // TODO(Arc) Get rid of all the static variables.
    Interface::UserInterface* UI = &userInterface;
    
    static const char* Editor_ObjectiveSettings = "Objective Editor";
    static const char* Editor_Toolbar = "Toolbar";
    static const char* Editor_Objectives = "Objectives";
    static const char* Editor_MapGenerator = "Generator";
    static const char* Editor_Tiles = "Objects";
    static const char* Editor_Events = "Events";
    static const char* Editor_Variables = "Variables";

    static int32_t EditedObjective = 0;
    static ScenarioVariable EditedVariable = 0;

    using namespace Interface::WindowStyle;
    if (1/*scenario->Mode == Scenario_Edit*/)
    {
        UI->Begin((sf::Vector2f)sf::Mouse::getPosition(*window));
#if 0
        if (UI->BeginWindow(Editor_Objectives, Vec4(300.0f, 40.0f, 250.0f, 500.0f), Modal | MinimizeButton | Resizable, sf::Keyboard::F3))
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

            static ScenarioConditionType condition_type = Condition_Null;
            condition_type = (ScenarioConditionType)UI->ComboBox(0.0f, y, w, h, "ConditionType", ScenarioConditionNames, Condition_Max, (int32_t)condition_type);
            y += h;
            if (UI->Button(0.0f, y, w / 3.0f, h, "Add"))
            {
                ScenarioObjective* objective = scenario.PushObjective(condition_type);
            }
            if (UI->Button(w / 3.0f, y, w / 3.0f, h, "Remove"))
            {
                if (EditedObjective < scenario.Objectives.size())
                {
                    scenario.Objectives.erase(scenario.Objectives.begin() + EditedObjective);
                    if (EditedObjective > 0)
                    {
                        EditedObjective--;
                    }
                }
            }
            if (UI->Button((w / 3.0f) * 2.0f, y, w / 3.0f, h, "Execute"))
            {

            }
            y += h;

            // OBJECTIVE LIST

            // TODO(Arc) This scrollbar stuff here really should be automated.
            float scrollbar_width = 12.0;
            float scrollbar_height = window_position.height - y;
            float scrollbar_y = y;
            w -= scrollbar_width;
            static float scroll_value = 0.0f;

            UI->BeginView(0.0f, y, w, scrollbar_height, 0.0f);
            y = 0.0f;
            for (int32_t index = 0; index < scenario.Objectives.size(); index++)
            {
                ScenarioObjective* objective = &scenario.Objectives[index];

                char name[64];
                if (objective->Condition.Type == Condition_Null)
                {
                    sprintf(name, "%s", ScenarioActionNames[objective->Action.Type]);
                }
                else
                {
                    objective->Condition.GetName(name, 64);
                }

                char buffer[8] = {};
                sprintf(buffer, "%i", index);
                UI->PushID(buffer); // TODO(Arc) PushId that takes an index.
                if (UI->Button(0.0f, y - (scroll_value * scrollbar_height), w, h, name, 0, index == EditedObjective))
                {
                    EditedObjective = index;
                    UI->OpenDialog(Editor_ObjectiveSettings);
                }
                UI->PopID();
                y += h;
            }
            UI->EndView();
            scroll_value = UI->ScrollbarV(sf::FloatRect(w, scrollbar_y, scrollbar_width, scrollbar_height), "Objective Scrollbar", 500.0f, scrollbar_height, scroll_value);

            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_ObjectiveSettings, Vec4(300.0f, 250.0f, 200.0f, 200.0f), Modal | MinimizeButton))
        {
            sf::FloatRect window_position = UI->GetWindowRect();
            float w = window_position.width;
            float h = 15.0f;
            float y = 0.0f;

            ScenarioObjective* objective = scenario.GetCurrentState(EditedObjective);
            if (objective)
            {
                // TODO(Arc) Tabs
                static int32_t Tab = 0;
                int32_t TabCount = 2;
                float tab_w = w / (float)TabCount;
                if (UI->Button(tab_w * 0, y, tab_w, h, "Condition", 0, Tab == 0))
                {
                    Tab = 0;
                }
                if (UI->Button(tab_w * 1, y, tab_w, h, "Event", 0, Tab == 1))
                {
                    Tab = 1;
                }

                y += h;
                
                //UI->Image(sf::FloatRect(0.0f, y, w, 250.0f), 0, sf::Color(92, 37, 153));

                if (Tab == 0)
                {
                    EditCondition(UI, &objective->Condition, y, w, h);
                }
                if (Tab == 1)
                {
                    EditAction(UI, &scenario, EditedVariable, &objective->Action, y, w, h);
                }
            }
            UI->EndWindow();
        }
#endif
        if (UI->BeginWindow(Editor_Tiles, Vec4(200.0f, 200.0f, 200.0f, 200.0f), Modal | MinimizeButton | Resizable, sf::Keyboard::F5))
        {
            sf::Vector2f window_size = UI->GetWindowSize();
            float scrollbar_width = 12.0f;
            window_size.x -= scrollbar_width;
            float item_w = 40.0f;
            int32_t items_per_row = (int32_t)floorf(window_size.x / item_w);

            float x = 0.0f;
            float y = 0.0f;
            int32_t col = 0;

            std::vector<MapObjectMetadata>objects = ResourceManager::getInstance().getUnorderedObjectList();
            for (int32_t index = 0; index < objects.size(); index++)
            {
                // TODO(Arc) Cache the textures on load time.
                MapObjectMetadata* item = &objects[index];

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

        if (UI->BeginWindow(Editor_Variables, Vec4(200.0f, 200.0f, 200.0f, 300.0f), Modal | MinimizeButton | Resizable, sf::Keyboard::F6))
        {         
            sf::Vector2f window_size = UI->GetWindowSize();

            float y = 0.0f;
            float w = window_size.x;
            float h = 15.0f;

            // TODO(Arc) Row layouts
            if (UI->Button(0.0f, y, w / 2.0f, h, "Add"))
            {
                ScenarioVariable reference = scenario.VariableReferenceCounter++;
                ScenarioVariableData* data = &scenario.Variables[reference];
                data->SelfReference = reference;
                char buffer[32];
sprintf(buffer, "New Variable (%i)", data->SelfReference);
strcpy_s(data->Name, buffer);
            }
            if (UI->Button(w / 2.0f, y, w / 2.0f, h, "Remove"))
            {
                if (scenario.Variables.find(EditedVariable) != scenario.Variables.end())
                {
                    scenario.Variables.erase(EditedVariable);
                }
            }
            y += h;

            float prev_y = y;
            float view_height = 125.0f;
            UI->BeginView(0.0f, y, w, view_height, 0.0f);
            y = 0.0f;

            float scrollbar_w = 12.0f;
            w -= scrollbar_w;

            for (std::map<ScenarioVariable, ScenarioVariableData>::iterator it = scenario.Variables.begin();
                it != scenario.Variables.end();
                it++)
            {
                ScenarioVariableData* data = &it->second;
                if (UI->Button(0.0f, y, w, h, data->Name, 0, EditedVariable == data->SelfReference))
                {
                    EditedVariable = data->SelfReference;
                }
                y += h;
            }

            static float scroll_value = 0.0f;
            scroll_value = UI->ScrollbarV(sf::FloatRect(w, prev_y, scrollbar_w, view_height), "Scrollbar", 400.0f, view_height, scroll_value);

            w += scrollbar_w;
            UI->EndView();
            y = prev_y + view_height;

            // TODO(Arc) Section
            UI->Image(sf::FloatRect(0.0f, y, w, 0.5f), 0, sf::Color(64, 64, 64));
#if 0
            UI->Image(sf::FloatRect(0.0f, y, w, h), 0, sf::Color(64, 64, 64));
            UI->Text(sf::FloatRect(5.0f, y, 0.0f, 0.0f), "Data");
            y += h;
#endif
            ScenarioVariableData* variable = scenario.GetVariable(EditedVariable);
            if (variable)
            {
                UI->InputField(0.0f, y, w, h, "Name", 256, variable->Name);
                y += h;
                UI->InputField(0.0f, y, w, h, "Data", 256, variable->String);
            }

            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Toolbar, Vec4(0.0f, 0.0f, 2000.0f, 20.0f), NoTitlebar))
        {
            float w = 120.0f;
            float h = 20.0f;
            if (UI->AutoButton(w, h, "Objectives [F3]"))
            {
                UI->ToggleWindow(Editor_Objectives);
            }
            if (UI->AutoButton(w, h, "Generator [F4]"))
            {

            }
            if (UI->AutoButton(w, h, "Tiles [F5]"))
            {
                UI->ToggleWindow(Editor_Tiles);
            }
            if (UI->AutoButton(w, h, "Variables [F6]"))
            {
                UI->ToggleWindow(Editor_Variables);
            }

            if (UI->AutoButton(w, h, "Events [F7]"))
            {
                UI->ToggleWindow(Editor_Events);
            }

            if (UI->AutoButton(w, h, "Execute [F9]"))
            {
                scenario.State = 0;
                *execute = true;
                // TOOD(Arc) This should somehow cause the game to setup the default gameplay state,
                // do the cleanup, load the scenario map etc.
            }
            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Events, Vec4(300.0f, 250.0f, 200.0f, 400.0f), Modal | MinimizeButton | Resizable))
        {
            Row row = {};
            Cursor cursor = MakeCursor(0.0f, 0.0f, UI->GetWindowSize(), RowHeight);

            EditList<ScenarioEvent>(UI, &cursor, "Event List", 200.0f, &scenario.Events, GetScenarioEventItemText, &SelectedEvent, &EventListScrollValue);

            UI->Image(sf::FloatRect(0.0f, cursor.Y, cursor.RowWidth, 0.5f), 0);
            cursor.Y += 0.5f;

            row = BeginRow(&cursor, 2);
            if (Button(UI, &row, "Condition", EventTab == row.CurrentIndex))
            {
                EventTab = (row.CurrentIndex - 1);
            }
            if (Button(UI, &row, "Actions", EventTab == row.CurrentIndex))
            {
                EventTab = (row.CurrentIndex - 1);
            }
            EndRow(&cursor, &row);

            ScenarioEvent* event = GetIfInBounds(SelectedEvent, &scenario.Events);
            if (event)
            {
                if (EventTab == 0)
                {
                    UI->InputField(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Event Name", ScenarioEvent::MaxNameLength, event->Name);
                    cursor.Y += cursor.RowHeight;
                    EditCondition(UI, &event->Condition, cursor.Y, cursor.RowWidth, cursor.RowHeight);
                }
                if (EventTab == 1)
                {
                    cursor.X = cursor.RowWidth / 2.0f;
                    cursor.RowWidth = cursor.X;

                    ScenarioAction* action = GetIfInBounds(SelectedAction, &event->Action);
                    if (action)
                    {
                        EditAction(UI, &scenario, EditedVariable, action, cursor.Y, cursor.RowWidth, cursor.RowHeight);
                    }
                    UI->Image(sf::FloatRect(cursor.RowWidth - 0.5f, cursor.Y, 0.5f, cursor.FullHeight), 0);
                    
                    EditList<ScenarioAction>(UI, &cursor, "Action List", cursor.FullHeight - cursor.Y, &event->Action, GetScenarioActionItemText, &SelectedAction, &ActionListScrollValue);
                }
            }

            UI->EndWindow();
        }
        UI->End();
    }
}