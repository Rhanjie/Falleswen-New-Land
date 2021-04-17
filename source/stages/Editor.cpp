#include "Editor.h"
#include "../GameManager.h"
#include "../utilities/external/MurmurHash3.h"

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
            gameManager.switchToGameplayFromEditor(&Scenario);
        }
    }
}

static void EditObjectName(Interface::UserInterface* UI, ScenarioObjectName* name, float y, float w, float h, float x = 0.0f)
{
    *name = (ScenarioObjectName)UI->ComboBox(x, y, w, h, "ObjectName", ScenarioObjectNames, ObjectName_Max, (int32_t)*name);
}

static void EditResourceName(Interface::UserInterface* UI, ScenarioResourceName* name, float y, float w, float h, float x = 0.0f)
{
    *name = (ScenarioResourceName)UI->ComboBox(x, y, w, h, "ResourceType", ScenarioResourceNames, ResourceName_Max, (int32_t)*name);
}

static void EditInt32(Interface::UserInterface* UI, int32_t* value, float y, float w, float h, float x = 0.0f)
{
    static const char* numbers[] =
    {
        "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99", "100",
    }; // This is fine.
    *value = UI->ComboBox(x, y, w, h, "Int32", numbers, 100, *value);
}

static void EditCondition(Interface::UserInterface* UI, ScenarioCondition* condition, float y, float w, float h, float x = 0.0f)
{
    if (UI->ComboBoxPtr(x, y, w, h, "ConditionType", ScenarioConditionNames, Condition_Max, (int32_t*)&condition->Type))
    {
        ScenarioConditionType type = condition->Type;
        *condition = {};
        condition->Type = type;
    }

    y += h;

    switch (condition->Type)
    {
    case Condition_ObjectPlaced:
    {
        EditObjectName(UI, &condition->ObjectPlaced.ObjectName, y, w, h, x);
    } break;

    case Condition_ResourceAcquired:
    {
        EditResourceName(UI, &condition->GatherResources.Resource, y, w, h, x);
        y += h;
        EditInt32(UI, &condition->GatherResources.RequiredAmount, y, w, h, x);
        y += h;
    } break;
    }
}

static void EditAction(Interface::UserInterface* UI, CustomScenario *scenario, ScenarioVariable variable, ScenarioAction *event, float y, float w, float h, float x = 0.0f)
{
    event->Type = (ScenarioActionType)UI->ComboBox(x, y, w, h, "EventType", ScenarioActionNames, Action_Max, (int32_t)event->Type);
    
    y += h;

    switch (event->Type)
    {
        case Action_UnlockBuilding:
        {
            EditObjectName(UI, &event->UnlockBuilding.ObjectName, y, w, h, x);
            y += h;
        } break;
        case Action_AddResources:
        {
            EditResourceName(UI, &event->AddResources.Resource, y, w, h, x);
            y += h;
            EditInt32(UI, &event->AddResources.Amount, y, w, h, x);
        } break;
        case Action_OpenDialog:
        {
            const char* name = "NULL";
            ScenarioVariableData* data = scenario->GetVariable(event->OpenDialog.String);
            if (data)
            {
                name = data->Name;
            }

            if (UI->Button(x, y, w, h, name))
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

static const char* GetObjectCString(ScenarioObjectName name)
{
    assert(name < ObjectName_Max);
    const char* result = ScenarioObjectNames[name];
    return result;
}

static void FormatConditionName(const ScenarioCondition *condition, char* buffer, size_t length)
{
    // TODO check if buffer isn't too small

    switch (condition->Type)
    {
    case Condition_Null:
    {
        sprintf(buffer, "None");
    } break;
    case Condition_ObjectPlaced:
    {
        sprintf(buffer, "%s placed", GetObjectCString(condition->ObjectPlaced.ObjectName));
    } break;
    default:
        sprintf(buffer, "Unknown Format");
    }
}

static const char* GetScenarioEventItemText(const void *data, int32_t index)
{
    ScenarioEvent* event = (ScenarioEvent*)data + index;

    char buffer[64] = {};
    FormatConditionName(&event->Condition, event->TempName, ScenarioEvent::MaxNameLength);
    
    const char* result = event->TempName;// ScenarioConditionNames[event->Condition.Type];
    return result;
}

static const char* GetScenarioActionItemText(const void* data, int32_t index)
{
    ScenarioAction* action = (ScenarioAction*)data + index;
    const char* result = ScenarioActionNames[action->Type];
    return result;
}

static const char* GetScenarioBuildingItemText(const void* data, int32_t index)
{
    ScenarioObjectName* object = (ScenarioObjectName*)data + index;
    const char* result = ScenarioObjectNames[*object];
    return result;
}

static const char* GetScenarioObjectiveItemText(const void* data, int32_t index)
{
    ScenarioObjective* objective = (ScenarioObjective*)data + index;
    const char* result = objective->Name;
    if (objective->Name[0] == 0)
    {
        result = "Unnamed Objective";
    }
    return result;
}

static void Section(Interface::UserInterface *UI, Cursor *cursor, const char *name)
{
    UI->Image(sf::FloatRect(cursor->X, cursor->Y, cursor->RowWidth, cursor->RowHeight), 0, sf::Color(0, 122, 204));
    UI->Text(sf::FloatRect(cursor->X + 5.0f, cursor->Y, 0.0f, 0.0f), name);
    cursor->Y += cursor->RowHeight;
}

struct TreeViewNode
{
    float PosY;
    int32_t NodeCount;
};

struct TreeView
{
    Interface::UserInterface* UI;
    //Cursor* Cursor;
    int32_t Index;
    float LineHeight;
    float X;
    float Y;

    static constexpr int32_t NodeStackDepth = 8;
    int32_t NodeStackIndex;
    TreeViewNode NodeStack[NodeStackDepth];

    int32_t PrevHash;
    int32_t *SelectedNode;
    int32_t UserDataType;
    void* UserData;
};

static int32_t HashPointer(const void *ptr)
{
    int32_t result = 0;
    size_t value = (size_t)ptr;
    MurmurHash3_x86_32(&value, sizeof(value), 0, &result);
    return result;
}

static TreeView BeginTreeView(Interface::UserInterface* UI, float height, const char *name, const Cursor *cursor, int32_t *SelectedNode)
{
    TreeView result = {};
    result.UI = UI;
    result.LineHeight = cursor->RowHeight;
    result.X = cursor->X;
    result.Y = cursor->Y;
    result.SelectedNode = SelectedNode;

    {
        float width = cursor->RowWidth - Editor::ScrollbarWidth;

        result.UI->ScrollbarV(sf::FloatRect(width, result.Y, Editor::ScrollbarWidth, height),
            name, height * 2.0f, height, 0.0f);
        result.UI->BeginView(result.X, result.Y, width, height, 0.0f);
        // TODO SetBackground?
        result.UI->Image(sf::FloatRect(0.0f, 0.0f, width, height), 0, sf::Color(37, 37, 37));
    }

    return result;
}

static void EndTreeView(TreeView* view)
{
    view->UI->EndView();
}

static void Section(TreeView* view, const char* name)
{
    view->UI->TextF(view->X, view->Y, name, sf::Color::White);
    view->Y += view->LineHeight;
}

static void Space(TreeView* view)
{
    view->Y += view->LineHeight * 0.5f;
}

static int32_t BeginTreeViewNode(TreeView *view, const char* name, int32_t *state, void *data, int32_t node_type)
{  
    assert(view->NodeStackIndex < view->NodeStackDepth);
    TreeViewNode* node = &view->NodeStack[view->NodeStackIndex++];
    node->PosY = view->Y;

    view->UI->PushID(&view->Index, sizeof(view->Index));

    // draw horizontal line

    {
        float half_height = view->LineHeight / 2.0f;
        view->UI->Image(sf::FloatRect(view->X - half_height, view->Y + half_height, half_height, 0.5f), 0);
    }

    // collapse button

    int32_t result = 0;
    float x = view->X;
    if (state)
    {
        if (view->UI->Button(view->X, view->Y, view->LineHeight, view->LineHeight, *state ? "-" : "+"))
        {
            *state = !(*state);
        }
        x += view->LineHeight;
        result = *state;
    }

    // selectable

    int32_t hash = HashPointer(data);
    if (view->UI->Button(x, view->Y, 165.0f, view->LineHeight, name, 0, hash == *view->SelectedNode))
    {
        *view->SelectedNode = hash;
    }

    // set the user data for the selected node

    if (hash == *view->SelectedNode)
    {
        view->UserData = data;
        view->UserDataType = node_type;
    }

    // advance to the next line

    view->X += view->LineHeight;
    view->Y += view->LineHeight;

    //

    view->Index++;
    view->UI->PopID();

    return result;
}

static void EndTreeViewNode(TreeView *view)
{
    assert(view->NodeStackIndex > 0);
    TreeViewNode* node = &view->NodeStack[--view->NodeStackIndex];

    // draw vertical line

    {
        float half_height = (view->LineHeight / 2.0f);
        float node_center = view->X - half_height;
        float A = node->PosY + view->LineHeight;
        float B = fmaxf(A, view->Y - half_height);
        view->UI->Image(sf::FloatRect(node_center, A, 0.5f, B - A), 0);
    }

    view->X -= view->LineHeight;
}

enum NodeType
{
    NodeType_Null,
    NodeType_Objective,
    NodeType_Event,
    NodeType_Action,
};

void Editor::hostScenarioEditor(int32_t *execute)
{
    // TODO(Arc) Get rid of all the static variables.
    Interface::UserInterface* UI = &userInterface;
    
    static const char* Editor_ObjectiveSettings = "Objective Editor";
    static const char* Editor_Toolbar = "Toolbar";
    static const char* Editor_Objectives = "Objectives & Events";
    static const char* Editor_MapGenerator = "Generator";
    static const char* Editor_Tiles = "Objects";
    static const char* Editor_Events = "Events";
    static const char* Editor_Variables = "Text Editor";
    static const char* Editor_Scenario = "Scenario";

    static int32_t EditedObjective = 0;
    static ScenarioVariable EditedVariable = 0;

    using namespace Interface::WindowStyle;
    const int32_t WindowStyle = Modal | MinimizeButton | Resizable;

    if (1/*scenario->Mode == Scenario_Edit*/)
    {
        UI->Begin((sf::Vector2f)sf::Mouse::getPosition(*window));

        // toolbar
        if (UI->BeginWindow(Editor_Toolbar, Vec4(0.0f, 0.0f, 2000.0f, 20.0f), NoTitlebar))
        {
            float w = 120.0f;
            float h = 20.0f;
            if (UI->AutoButton(w, h, "Scenario [F1]"))
            {
                UI->ToggleWindow(Editor_Scenario);
            }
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
            if (UI->AutoButton(w, h, "Text Editor [F6]"))
            {
                UI->ToggleWindow(Editor_Variables);
            }

            if (UI->AutoButton(w, h, "Events [F7]"))
            {
                UI->ToggleWindow(Editor_Events);
            }

            if (UI->AutoButton(w, h, "Execute [F9]"))
            {
                *execute = true;
                // TOOD(Arc) This should somehow cause the game to setup the default gameplay state,
                // do the cleanup, load the scenario map etc.
            }
            UI->EndWindow();
        }
        //

#if 1
        if (UI->BeginWindow(Editor_Objectives, Vec4(300.0f, 40.0f, 250.0f, 500.0f), Modal | MinimizeButton | Resizable, sf::Keyboard::F3))
        {
            Row row = {};
            Cursor cursor = MakeCursor(0.0f, 0.0f, UI->GetWindowSize(), RowHeight);

            // separator
            cursor.RowWidth /= 2.0f;
            Section(UI, &cursor, "Objective");
            UI->Image(sf::FloatRect(cursor.RowWidth, cursor.Y, 0.5f, cursor.FullHeight), 0);
            UI->Image(sf::FloatRect(0.0f, 0.0f, cursor.RowWidth, 0.5f), 0);

            EditList(UI, &cursor, "Objectives", 200.0f, &Scenario.Objectives, GetScenarioObjectiveItemText, &SelectedObjective, &ObjectiveListScroll);
            
            cursor.Y += 0.5f;

            Section(UI, &cursor, "Settings");
            ScenarioObjective* objective = GetIfInBounds(SelectedObjective, &Scenario.Objectives);
            if (objective)
            {
                
                UI->InputField(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Name", ScenarioObjective::MaxNameSize, objective->Name);
                cursor.Y += cursor.RowHeight;
                UI->InputField(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Description", ScenarioObjective::MaxNameSize, objective->Description);
                cursor.Y += cursor.RowHeight;
                UI->Checkbox(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Active", &objective->Active);
                cursor.Y += cursor.RowHeight;
                UI->Checkbox(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Show Progress", &objective->ShowProgress);
                cursor.Y += cursor.RowHeight;
                if (objective->ShowProgress)
                {
                    EditResourceName(UI, &objective->ProgressResource, cursor.Y, cursor.RowWidth, cursor.RowHeight);
                    cursor.Y += cursor.RowHeight;
                }

                // events
                
                //cursor = MakeCursor(0.0f, 0.0f, UI->GetWindowSize(), RowHeight);
                cursor.Y = 0.0f;
                cursor.X = cursor.RowWidth;
                Section(UI, &cursor, "Events");

                ScenarioObjective* objective = GetIfInBounds(SelectedObjective, &Scenario.Objectives);
                if (objective)
                {
                    EditList<ScenarioEvent>(UI, &cursor, "Event List", 200.0f, &objective->Events, GetScenarioEventItemText, &SelectedEvent, &EventListScrollValue);

                    UI->Image(sf::FloatRect(0.0f, cursor.Y, cursor.RowWidth, 0.5f), 0);
                    cursor.Y += 0.5f;

                    Section(UI, &cursor, "Condition");

                    ScenarioEvent* event = GetIfInBounds(SelectedEvent, &objective->Events);
                    if (event)
                    {
                        UI->InputField(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Event Name", ScenarioEvent::MaxNameLength, event->Name);
                        cursor.Y += cursor.RowHeight;
                        EditCondition(UI, &event->Condition, cursor.Y, cursor.RowWidth, cursor.RowHeight, cursor.X);
                        cursor.Y += cursor.RowHeight * 5.0f;

                        Section(UI, &cursor, "Actions");

                        EditList<ScenarioAction>(UI, &cursor, "Action List", 100.0f, &event->Action, GetScenarioActionItemText, &SelectedAction, &ActionListScrollValue);
                        UI->Image(sf::FloatRect(cursor.X, cursor.Y, cursor.RowWidth, 0.5f), 0);
                        
                        ScenarioAction* action = GetIfInBounds(SelectedAction, &event->Action);
                        if (action)
                        {
                            EditAction(UI, &Scenario, EditedVariable, action, cursor.Y, cursor.RowWidth, cursor.RowHeight, cursor.X);
                        }
                    }
                }
            }

            UI->EndWindow();
        }
#endif
        if (UI->BeginWindow(Editor_Tiles, Vec4(200.0f, 200.0f, 200.0f, 200.0f), WindowStyle, sf::Keyboard::F5))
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

        if (UI->BeginWindow(Editor_Variables, Vec4(200.0f, 200.0f, 200.0f, 300.0f), WindowStyle, sf::Keyboard::F6))
        {         
            sf::Vector2f window_size = UI->GetWindowSize();

            float y = 0.0f;
            float w = window_size.x;
            float h = 15.0f;

            // TODO(Arc) Row layouts
            if (UI->Button(0.0f, y, w / 2.0f, h, "Add"))
            {
                ScenarioVariable reference = Scenario.VariableReferenceCounter++;
                ScenarioVariableData* data = &Scenario.Variables[reference];
                data->SelfReference = reference;
                char buffer[32];
sprintf(buffer, "New Variable (%i)", data->SelfReference);
strcpy_s(data->Name, buffer);
            }
            if (UI->Button(w / 2.0f, y, w / 2.0f, h, "Remove"))
            {
                if (Scenario.Variables.find(EditedVariable) != Scenario.Variables.end())
                {
                    Scenario.Variables.erase(EditedVariable);
                }
            }
            y += h;

            float prev_y = y;
            float view_height = 125.0f;
            UI->BeginView(0.0f, y, w, view_height, 0.0f);
            y = 0.0f;

            float scrollbar_w = 12.0f;
            w -= scrollbar_w;

            for (std::map<ScenarioVariable, ScenarioVariableData>::iterator it = Scenario.Variables.begin();
                it != Scenario.Variables.end();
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
            ScenarioVariableData* variable = Scenario.GetVariable(EditedVariable);
            if (variable)
            {
                UI->InputField(0.0f, y, w, h, "Name", 256, variable->Name);
                y += h;
                UI->InputField(0.0f, y, w, h, "Data", 256, variable->String);
            }

            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Events, Vec4(300.0f, 250.0f, 200.0f, 400.0f), WindowStyle))
        {
            Cursor cursor = MakeCursor(0.0f, 0.0f, UI->GetWindowSize(), RowHeight);
            const float InspectorWidth = 245.0f;
            float tree_view_width = fmaxf(50.0f, cursor.RowWidth - InspectorWidth);
            cursor.RowWidth = tree_view_width;
            
            TreeView view = BeginTreeView(UI, cursor.FullHeight, "TreeView", &cursor, &SelectedNode);
            ScenarioObjective* objectives = Scenario.Objectives.data();
            for (int32_t objective_index = 0; objective_index < Scenario.Objectives.size(); objective_index++)
            {
                ScenarioObjective* objective = objectives + objective_index;

                char node_name[ScenarioObjective::MaxNameSize + 32];
                sprintf(node_name, "%s%s", objective->Name, objective->Active ? " -- Active" : "");
             
                Section(&view, "--- OBJECTIVE ---");
                if (BeginTreeViewNode(&view, node_name, &objective->EditorViewNodeState, objective, NodeType_Objective))
                {
                    Section(&view, " --- EVENTS ---");
                    ScenarioEvent* events = objective->Events.data();
                    for (int32_t event_index = 0; event_index < objective->Events.size(); event_index++)
                    {
                        ScenarioEvent* event = events + event_index;
                        char event_name[64] = {};
                        FormatConditionName(&event->Condition, event_name, 64);

                        if (BeginTreeViewNode(&view, event_name, &event->EditorViewNodeState, event, NodeType_Event))
                        {
                            Section(&view, " --- ACTIONS ---");
                            ScenarioAction* actions = event->Action.data();
                            for (int32_t action_index = 0; action_index < event->Action.size(); action_index++)
                            {
                                ScenarioAction* action = actions + action_index;
                                if (BeginTreeViewNode(&view, ScenarioActionNames[action->Type], 0, action, NodeType_Action))
                                {
                                    
                                }
                                EndTreeViewNode(&view);
                            }
                        }

                        EndTreeViewNode(&view);

                        //
                        if (event->Action.size() > 0 && event->EditorViewNodeState)
                        {
                            Space(&view);
                        }
                        //
                    }               
                }

                EndTreeViewNode(&view);
            }
            EndTreeView(&view);

            //
            cursor.X = tree_view_width;
            cursor.Y = 0.0f;
            cursor.RowWidth = UI->GetWindowSize().x - cursor.X;

            if (view.UserData) // this should be fine, as long as no insertion or deletion took place in the tree view block
            {
                switch (view.UserDataType)
                {
                    case NodeType_Objective:
                    {
                        ScenarioObjective* objective = (ScenarioObjective*)view.UserData;
                        Section(UI, &cursor, "Node -> Objective");        

                        UI->InputField(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Name", ScenarioObjective::MaxNameSize, objective->Name);
                        cursor.Y += cursor.RowHeight;                 
                        UI->Checkbox(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Active", &objective->Active);
                        cursor.Y += cursor.RowHeight;
                    } break;

                    case NodeType_Action:
                    {
                        Section(UI, &cursor, "Node -> Action");
                        EditAction(UI, &Scenario, EditedVariable, (ScenarioAction*)view.UserData, cursor.Y, cursor.RowWidth, cursor.RowHeight, cursor.X);
                    } break;

                    case NodeType_Event:
                    {
                        ScenarioEvent* event = (ScenarioEvent*)view.UserData;
                        Section(UI, &cursor, "Node -> Event");
                        EditCondition(UI, &event->Condition, cursor.Y, cursor.RowWidth, cursor.RowHeight, cursor.X);
                    } break;
                }
            }
            else
            {
                Section(UI, &cursor, "Node -> Not Selected");
            }

            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Scenario, Vec4(300.0f, 300.0f, 200.0f, 400.0f), WindowStyle))
        {
            Cursor cursor = MakeCursor(0.0f, 0.0f, UI->GetWindowSize(), RowHeight);

            Section(UI, &cursor, "Initial Resources");

            EditResourceName(UI, &SelectedResource, cursor.Y, cursor.RowWidth, cursor.RowHeight);
            cursor.Y += cursor.RowHeight;
            EditInt32(UI, &Scenario.InitialResourceAmounts[SelectedResource], cursor.Y, cursor.RowWidth, cursor.RowHeight);
            cursor.Y += cursor.RowHeight;
            cursor.Y += cursor.RowHeight;

            Section(UI, &cursor, "Available Buildings");
            for (int32_t index = ObjectName_CityHall + 1; index < Scenario.BuildingAvailability.size(); index++)
            {
                bool* availability = Scenario.BuildingAvailability.data() + index;
                if (UI->Button(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, ScenarioObjectNames[index], 0, *availability == 1))
                {
                    *availability = !(*availability);
                }
                cursor.Y += cursor.RowHeight;
            }
            cursor.Y += cursor.RowHeight;
            Section(UI, &cursor, "General Settings");
            if (UI->Button(cursor.X, cursor.Y, cursor.RowWidth, cursor.RowHeight, "Start With City Hall", 0, Scenario.StartWithCityHall == true))
            {
                Scenario.StartWithCityHall = !Scenario.StartWithCityHall;
            }
            UI->EndWindow();
        }
        UI->End();
    }
}