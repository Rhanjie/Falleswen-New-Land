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

static const char* Numbers[] =
{
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99", "100",
}; // This is fine.

static void EditNumber(Interface::UserInterface* UI, int32_t* value, float y, float w, float h, float x = 0.0f, const char *name = 0)
{
    *value = UI->ComboBox(x, y, w, h, name ? name : "Int32", Numbers, 100, *value);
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

static const char* GetObjectName(ScenarioObjectName name)
{
    assert(name < ObjectName_Max);
    const char* result = ScenarioObjectNames[name];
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
    float Width;
    float InspectorWidth;
    float StartX;
    float StartY;

    static constexpr int32_t NodeStackDepth = 8;
    int32_t NodeStackIndex;
    TreeViewNode NodeStack[NodeStackDepth];

    const void* SelectedNodePtr;

    int32_t PrevHash;
    int32_t *SelectedNode;
    int32_t UserDataType;
    void* UserData;
    void* Parent;

    const Cursor* Cur;
};

// TODO move to UserInterface.h
static int32_t HashPointer(const void* ptr)
{
    int32_t result = 0;
    size_t value = (size_t)ptr;
    MurmurHash3_x86_32(&value, sizeof(value), 0, &result);
    return result;
}

static int32_t IsNodeSelected(TreeView* view, const void* data)
{
    int32_t result = view->SelectedNodePtr == data;
    return result;
}

static Cursor MakeInspectorCursor(TreeView* view, const char *name)
{
    float width = 230.0f;
    Cursor cursor = MakeCursor(view->Width + Editor::ScrollbarWidth, 0.0f, sf::Vector2f(view->InspectorWidth, view->Cur->FullHeight), view->LineHeight);
    //Section(view->UI, &cursor, name);
    return cursor;
}

static TreeView BeginTreeView(Interface::UserInterface* UI, float height, const char *name, const Cursor *cursor, int32_t *SelectedNode)
{
    TreeView result = {};
    result.UI = UI;
    result.LineHeight = cursor->RowHeight;
    result.X = result.StartX = cursor->X;
    result.Y = result.StartY = cursor->Y;
    result.SelectedNode = SelectedNode;
    result.InspectorWidth = 245.0f;
    result.Width = fmaxf(50.0f, cursor->RowWidth - result.InspectorWidth) - Editor::ScrollbarWidth;
    result.Cur = cursor;

    {
        result.UI->ScrollbarV(sf::FloatRect(result.Width, result.Y, Editor::ScrollbarWidth, height),
            name, height * 2.0f, height, 0.0f);
        //result.UI->BeginView(result.X, result.Y, result.Width, height, 0.0f);
        // TODO SetBackground?
        result.UI->Image(sf::FloatRect(0.0f, 0.0f, result.Width, height), 0, sf::Color(37, 37, 37));
    }

    return result;
}

static void EndTreeView(TreeView* view)
{
    //view->UI->EndView();
}

static void TreeViewSection(TreeView* view, const char* name)
{
    view->UI->TextF(view->X, view->Y, name, sf::Color::White);
    view->Y += view->LineHeight;
}

static void TreeViewSpace(TreeView* view)
{
    view->Y += view->LineHeight * 0.5f;
}

static int32_t BeginTreeViewNode(TreeView* view, const char* name, int32_t* state, const void *data)
{
    int32_t result = 0;;

    view->UI->PushID(&view->Index, sizeof(view->Index));

    // draw horizontal line

    {
        float half_height = view->LineHeight / 2.0f;
        view->UI->Image(sf::FloatRect(view->X - half_height, view->Y + half_height, half_height, 0.5f), 0);
    } 

    // selectable

    {
        // TODO move to UserInterface.h
        int32_t hash = HashPointer(data);
        sf::FloatRect selectable_rect = sf::FloatRect(0.0f, view->Y, view->Width, view->LineHeight);
        
        if (hash == *view->SelectedNode)
        {
            view->UI->Image(selectable_rect, 0, sf::Color(0, 122, 204));
            view->SelectedNodePtr = data;
        }     

        int32_t pressed = 0;

        selectable_rect = view->UI->GetItemPosition(selectable_rect).GetRectangle();
        if (view->UI->MouseButtonPressed[0] || view->UI->MouseButtonPressed[1])
        {
            if (selectable_rect.contains(view->UI->CursorPosition) && !view->UI->MouseAboveContextMenu) // TODO UI->MouseAboveContextMenu -> UI->CanBeHovered()
            {
                *view->SelectedNode = hash;
            }
        }

        // open the context menu

        if (*view->SelectedNode && view->UI->MouseButtonReleased[1])
        {
            if (selectable_rect.contains(view->UI->CursorPosition))
            {
                view->UI->ActiveContextMenu = *view->SelectedNode;
                view->UI->ContextMenuPos = view->UI->CursorPosition;
                view->UI->ContextMenuItemIndex = 0;
            }
        }
    }

    //

    // collapse button

    float x = view->X;
    if (state)
    {
        if (view->UI->Button(view->X, view->Y, view->LineHeight, view->LineHeight, *state ? "-" : "+"))
        {
            *state = !(*state);
        }
        x += view->LineHeight;

        if (*state)
        {
            assert(view->NodeStackIndex < view->NodeStackDepth);
            TreeViewNode* node = &view->NodeStack[view->NodeStackIndex++];
            node->PosY = view->Y;

            // intend

            view->X += view->LineHeight;

            result = true;
        }
    }

    view->UI->Text(sf::FloatRect(x, view->Y, 0.0f, 0.0f), name);

    view->UI->PopID();

    // advance to the next line

    view->Y += view->LineHeight;
    view->Index++;

    return result;
}

static void EndTreeViewNode(TreeView* view)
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

static void _ParseFormat(void* data, const RTTI::StructInfo* type, char* buffer)
{
    const char* at = type->format;
    while (*at)
    {
        switch (*at)
        {
        case '$':
        {
            at++;
            int32_t offset = atoi(at);
            while (*at && isdigit(*at)) // skip the numbers
            {
                at++;
            }

            const RTTI::StructMember* member = type->members + offset;
            void* member_data = (uint8_t*)data + member->offset;
            switch (member->type)
            {
            case RTTI::Type_int32_t:
            {
                buffer += sprintf(buffer, "%i ", *(int32_t*)member_data);
            } break;
            case RTTI::Type_ScenarioResourceName:
            {
                ScenarioResourceName* value = (ScenarioResourceName*)member_data;
                buffer += sprintf(buffer, "%s ", ScenarioResourceNames[*value]);
            } break;
            case RTTI::Type_ScenarioObjectName:
            {
                ScenarioObjectName* value = (ScenarioObjectName*)member_data;
                buffer += sprintf(buffer, "%s ", ScenarioObjectNames[*value]);
            } break;
            default:
                buffer += sprintf(buffer, "(Unsupported Type): %s", member->name);
            }
        } break;
        default:
            *buffer++ = *at;
        }

        at++;
    }
}

#define ParseFormat(T, Ptr, Buffer) _ParseFormat(Ptr, &T ## _RTTI[((Ptr))->Type], Buffer)

static void InspectCondition(Interface::UserInterface* UI, ScenarioCondition* condition, Cursor* cursor)
{
    assert(condition->Type < ScenarioCondition_Max);

    // TODO RTTI - define sizes for static arrays
    const RTTI::StructInfo* TI = &ScenarioCondition_RTTI[(int32_t)condition->Type];

    char section_name[64] = "";
    sprintf(section_name, "Inspector -> %s", TI->name);
    Section(UI, cursor, section_name);

    // NOTE the first member is required to be a type field
    //type_value = UI->ComboBox(cursor->X, cursor->Y, cursor->RowWidth, cursor->RowHeight, "Condition Type", Numbers, ScenarioCondition_Max, type_value);
    if (UI->BeginComboBox(cursor->X, cursor->Y, cursor->RowWidth, cursor->RowHeight, "Condition Type", ScenarioCondition_RTTI[condition->Type].name))
    {
        for (int32_t index = 0; index < ScenarioCondition_RTTI_TypeCount; index++)
        {
            const RTTI::StructInfo* type = &ScenarioCondition_RTTI[index];
            if (UI->ComboBoxItem(type->name))
            {
                // NOTE conditions and the likes shouldn't alocate any memory, so we can just zero it out
                memset(condition, 0, sizeof(*condition));
                condition->Type = (ScenarioConditionType)index;
            }
        }
        UI->EndComboBox();
    }

    cursor->Y += cursor->RowHeight;

    for (int32_t index = 1; index < TI->member_count; index++)
    {
        const RTTI::StructMember* member = TI->members + index;
        switch (member->type)
        {
        case RTTI::Type_int32_t:
        {
            EditNumber(UI, (int32_t*)((uint8_t*)condition + member->offset), cursor->Y, cursor->RowWidth, cursor->RowHeight, cursor->X, member->name);
        } break;
        default:
            char error_message[64] = "";
            sprintf(error_message, "Unsupported Type, Field: %s", member->name);

            UI->Text(sf::FloatRect(cursor->X, cursor->Y, 0.0f, 0.0f), error_message);
        }
        cursor->Y += cursor->RowHeight;
    }
}

#define Inspect(UI, Cursor, T, Ptr) _InspectUnion(UI, Cursor, ((Ptr))->Type, RTTI::Type_ ## T ##Type, T ##_RTTI, T ##_RTTI_TypeCount, Ptr)
static void _InspectUnion(Interface::UserInterface* UI, Cursor* cursor, int32_t type_index, RTTI::Type union_type, const RTTI::StructInfo* types, int32_t type_count, void* data)
{
    assert(type_index < type_count);
    char section_name[128] = "";
    sprintf(section_name, "Inspector -> %s", (types + type_index)->name);
    Section(UI, cursor, section_name);

    {
        const RTTI::StructInfo* info = types + type_index;
        if (UI->BeginComboBox(cursor->X, cursor->Y, cursor->RowWidth, cursor->RowHeight, "Type", info->name))
        {
            for (int32_t index = 0; index < type_count; index++)
            {
                const RTTI::StructInfo* type_info = types + index;
                if (UI->ComboBoxItem(type_info->name))
                {
                    switch (union_type)
                    {
                    case RTTI::Type_ScenarioActionType:
                    {
                        ScenarioAction* action = (ScenarioAction*)data;
                        memset(action, 0, sizeof(*action));
                        action->Type = (ScenarioActionType)index;
                    } break;
                    case RTTI::Type_ScenarioConditionType:
                    {
                        ScenarioCondition* condition = (ScenarioCondition*)data;
                        memset(condition, 0, sizeof(*condition));
                        condition->Type = (ScenarioConditionType)index;
                    } break;
                    default:
                    {
                        assert(0); // unimplemented union type
                    }
                    }
                }
            }
            UI->EndComboBox();
        }
        cursor->Y += cursor->RowHeight;
    }

    const RTTI::StructInfo* info = types + type_index;
    for (int32_t index = 1; index < info->member_count; index++)
    {
        const RTTI::StructMember* member = info->members + index;
        void* member_data = (void *)((uint8_t*)data + member->offset);
        switch (member->type)
        {      
            case RTTI::Type_int32_t:
            {
                EditNumber(UI, (int32_t*)member_data, cursor->Y, cursor->RowWidth, cursor->RowHeight, cursor->X, member->name);
            } break;
            
            case RTTI::Type_ScenarioObjectName:
            {
                EditObjectName(UI, (ScenarioObjectName*)member_data, cursor->Y, cursor->RowWidth, cursor->RowHeight, cursor->X);
            } break;
            
            case RTTI::Type_ScenarioResourceName:
            {
                EditResourceName(UI, (ScenarioResourceName*)member_data, cursor->Y, cursor->RowWidth, cursor->RowHeight, cursor->X);
            } break;

            default:
                UI->Text(sf::FloatRect(cursor->X, cursor->Y, 0.0f, 0.0f), "Unsupported Inspector Type");
        }
        cursor->Y += cursor->RowHeight;
    }

}

static void ActionNodes(std::vector<ScenarioAction>* actions, TreeView* view)
{
    TreeViewSection(view, "--- ACTIONS ---");
    for (int32_t index = 0; index < actions->size(); index++)
    {
        ScenarioAction* action = actions->data() + index;
        char formatted_name[128] = "";
        ParseFormat(ScenarioAction, action, formatted_name);
        if (BeginTreeViewNode(view, formatted_name, 0, action))
        {
            EndTreeViewNode(view);
        }
        if (IsNodeSelected(view, action))
        {
            Cursor cursor = MakeInspectorCursor(view, "Node -> Event");
            Inspect(view->UI, &cursor, ScenarioAction, action);
            if (view->UI->BeginContextMenu(*view->SelectedNode))
            {
                if (view->UI->ContextMenuItem("Remove"))
                {
                    actions->erase(actions->begin() + index--);
                }

                view->UI->EndContextMenu();
            }
        }
    }
}

static void EventNodes(std::vector<ScenarioEvent>* events, TreeView* view)
{
    TreeViewSection(view, "--- EVENTS ---");
    for (int32_t index = 0; index < events->size(); index++)
    {
        ScenarioEvent* event = events->data() + index;
        char formatted_name[128] = "";
        ParseFormat(ScenarioCondition, &event->Condition, formatted_name); 
        if (BeginTreeViewNode(view, formatted_name, &event->EditorViewNodeState, event))
        {
            ActionNodes(&event->Action, view);
            EndTreeViewNode(view);
            TreeViewSpace(view);
        }
        if (IsNodeSelected(view, event))
        {
            Cursor cursor = MakeInspectorCursor(view, "Node -> Event");
            Inspect(view->UI, &cursor, ScenarioCondition, &event->Condition);
            if (view->UI->BeginContextMenu(*view->SelectedNode))
            {
                if (view->UI->ContextMenuItem("Add Action"))
                {
                    event->Action.emplace_back();
                    event->EditorViewNodeState = true;
                }

                if (view->UI->ContextMenuItem("Remove"))
                {
                    events->erase(events->begin() + index--);
                }

                view->UI->EndContextMenu();
            }
        }
    }
}

static void ObjectiveNodes(std::vector<ScenarioObjective>* objectives, TreeView* view)
{
    for (int32_t index = 0; index < objectives->size(); index++)
    {
        ScenarioObjective* objective = objectives->data() + index;
        TreeViewSection(view, "--- OBJECTIVE ---");
        if (BeginTreeViewNode(view, objective->Name, &objective->EditorViewNodeState, objective))
        {         
            EventNodes(&objective->Events, view);
            EndTreeViewNode(view);
        }
        if (IsNodeSelected(view, objective))
        {
            if (view->UI->BeginContextMenu(*view->SelectedNode))
            {
                if (view->UI->ContextMenuItem("Add Event"))
                {
                    objective->Events.emplace_back();
                    objective->EditorViewNodeState = true;
                }

                if (view->UI->ContextMenuItem("Remove"))
                {
                    objectives->erase(objectives->begin() + index--);
                }

                view->UI->EndContextMenu();
            }
        }
    }
}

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

            TreeView view = BeginTreeView(UI, cursor.FullHeight, "TreeView", &cursor, &SelectedNode);
            if (BeginTreeViewNode(&view, "Scenario", &DummyTreeNodeState, &Scenario))
            {
                ObjectiveNodes(&Scenario.Objectives, &view);
                EndTreeViewNode(&view);
            }
            if (IsNodeSelected(&view, &Scenario))
            {
                if (UI->BeginContextMenu(*view.SelectedNode))
                {
                    if (UI->ContextMenuItem("Add Objective"))
                    {
                        Scenario.Objectives.emplace_back();
                    }

                    UI->EndContextMenu();
                }
            }
            EndTreeView(&view);
#if 0
            TreeView view = BeginTreeView(UI, cursor.FullHeight, "TreeView", &cursor, &SelectedNode);
            ScenarioObjective* objectives = Scenario.Objectives.data();
            for (int32_t objective_index = 0; objective_index < Scenario.Objectives.size(); objective_index++)
            {
                ScenarioObjective* objective = objectives + objective_index;

                char node_name[ScenarioObjective::MaxNameSize + 32];
                sprintf(node_name, "%s%s", objective->Name, objective->Active ? " -- Active" : "");
             
                Section(&view, "--- OBJECTIVE ---");
                if (__BeginTreeViewNode(&view, node_name, &objective->EditorViewNodeState, objective, NodeType_Objective, 0))
                {
                    Section(&view, " --- EVENTS ---");
                    ScenarioEvent* events = objective->Events.data();
                    for (int32_t event_index = 0; event_index < objective->Events.size(); event_index++)
                    {
                        ScenarioEvent* event = events + event_index;
                        char event_name[64] = {};
                        FormatConditionName(&event->Condition, event_name, 64);

                        if (__BeginTreeViewNode(&view, event_name, &event->EditorViewNodeState, event, NodeType_Event, objective))
                        {
                            Section(&view, " --- ACTIONS ---");
                            ScenarioAction* actions = event->Action.data();
                            for (int32_t action_index = 0; action_index < event->Action.size(); action_index++)
                            {
                                ScenarioAction* action = actions + action_index;
                                if (__BeginTreeViewNode(&view, ScenarioActionNames[action->Type], 0, action, NodeType_Action, event))
                                {
                                    
                                }
                                __EndTreeViewNode(&view);
                            }
                        }

                        __EndTreeViewNode(&view);
                        //
                        if (event->Action.size() > 0 && event->EditorViewNodeState)
                        {
                            Space(&view);
                        }
                        //
                    }               
                }

                __EndTreeViewNode(&view);
            }
            EndTreeView(&view);
#endif
            //
#if 0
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
#endif
            UI->EndWindow();
        }

        if (UI->BeginWindow(Editor_Scenario, Vec4(300.0f, 300.0f, 200.0f, 400.0f), WindowStyle))
        {
            Cursor cursor = MakeCursor(0.0f, 0.0f, UI->GetWindowSize(), RowHeight);

            Section(UI, &cursor, "Initial Resources");

            EditResourceName(UI, &SelectedResource, cursor.Y, cursor.RowWidth, cursor.RowHeight);
            cursor.Y += cursor.RowHeight;
            EditNumber(UI, &Scenario.InitialResourceAmounts[SelectedResource], cursor.Y, cursor.RowWidth, cursor.RowHeight);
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