#include "UserInterface.h"

using namespace Interface;

#include <math.h>
#include <string.h>
#include <assert.h>

#include <stdarg.h>

UserInterface::UserInterface() {
    //()(!!(0));
    assert(0);
}

UserInterface::UserInterface(sf::RenderTarget &target, const sf::Font& font) {
    memset(this, 0, sizeof(UserInterface));
    NextWindowID = 1;
    
    CmdBuffer.Create();
    FrontBuffer.Create(1024 * 1024);

    Font = &font;
    RenderTarget = &target;
    ScreenSize = (sf::Vector2f)target.getSize();

    CharacterSize = 13;
}

UserInterface::~UserInterface() {
    CmdBuffer.Destroy();
    FrontBuffer.Destroy();
}

void UserInterface::DispatchEvent(const sf::Event& event) {
    switch (event.type) {
        case sf::Event::MouseMoved: {
            sf::Vector2f prev_position = CursorPosition;
            CursorPosition = sf::Vector2f((float)event.mouseMove.x, (float)event.mouseMove.y);
            CursorDelta = CursorPosition - prev_position;
        } break;

        case sf::Event::MouseButtonPressed:
        case sf::Event::MouseButtonReleased: {
            int32_t button = event.mouseButton.button;

            if (button < 2) {
                MouseButtonDown[button] = event.type == sf::Event::MouseButtonPressed;
                if (event.type == sf::Event::MouseButtonPressed)
                {
                    MouseButtonPressed[button] = true;
                }
                if(event.type == sf::Event::MouseButtonReleased)
                {
                    MouseButtonReleased[button] = true;
                }
            }
        } break;

        case sf::Event::KeyPressed: {
            PressedKey = event.key.code;
        } break;

        case sf::Event::TextEntered:
        {
            if (CharCount < CharBufferSize)
            {
                CharBuffer[CharCount++] = event.text.unicode;
            }
        } break;

        case sf::Event::Resized:
        {
            ScreenSize = sf::Vector2f(event.size.width, event.size.height);
        } break;
    }
}

int32_t UserInterface::FindHoveredWindowID() {
    int32_t result = 0;
    for(int32_t index = WindowCount - 1; index >= 0; index--) {
        SortBufferEntry *entry = SortBuffer + index;
        sf::FloatRect bounds;
        if(entry->Wnd->Minimized)
        {
            bounds = entry->Wnd->GetTitleBarRect();
        }
        else
        {
            bounds = entry->Wnd->GetFullBounds();
        }

        // TODO Transparent windows should be skipped here.

        if(entry->Wnd->CalledLastFrame && bounds.contains(CursorPosition)) {
            result = entry->Wnd->ID;
            break;
        }
    }

    return result;
}

void UserInterface::Begin(sf::Vector2f cursor_pos) {
    HoveredWindowID = FindHoveredWindowID();
    TargetSize = (sf::Vector2f)RenderTarget->getSize();
    CursorPosition = cursor_pos;

    if (PrevFrameHoveredContextWindow != 0)
    {
        FrontBuffer.AddQuad(sf::FloatRect(ContextWindowPos, ContextWindowContentSize),
            sf::Color::Red, 0);
        FrontBuffer.AddText("ContextWindowContentSize", ContextWindowPos,
            sf::Color::White, 13, Font);
    }


    {
        static char DebugFormatBuffer[0x1000] = {};
        sprintf(DebugFormatBuffer,
            "PrevFrameHoveredContextWindow = %i\n\
                ", PrevFrameHoveredContextWindow);
        FrontBuffer.AddText(DebugFormatBuffer, sf::Vector2f(5.0f, 25.0f),
            sf::Color::White, 13, Font);
    }
}

void UserInterface::End() {
    for (int32_t index = 0; index < WindowCount; index++) {
        SortBufferEntry *entry = SortBuffer + index;
        entry->Wnd->CalledLastFrame = entry->Wnd->LastFrameActive == FrameCount;
        if(entry->Wnd->CalledLastFrame) {
            CommandBuffer::Draw(*RenderTarget, entry->Wnd->FirstCommand, entry->Wnd->CmdBufferEnd);
        }
    }

    CommandBuffer::Draw(*RenderTarget, FrontBuffer.Front(), FrontBuffer.End());

    EndFrame();
}

void UserInterface::EndFrame() {
    CmdBuffer.Flush();
    FrontBuffer.Flush();

    CharCount = 0;
    CursorDelta = sf::Vector2f();
    PressedKey = sf::Keyboard::Unknown;
    for(int32_t index = 0; index < MouseButtonCount; index++) {
        MouseButtonReleased[index] = 0;
        MouseButtonPressed[index] = 0;
    }

    LastFrameHovered = Hovered;
    Hovered = 0;

    PrevFrameHoveredContextWindow = HoveredContextWindow;
    HoveredContextWindow = 0;

    assert(HashStackIndex == 0);

    FrameCount++;
}

#include "../utilities/external/MurmurHash3.h"
Hash UserInterface::GetHash(const char* key) {
    return GetHash(key, strlen(key));
}

Hash UserInterface::GetHash(const void* data, size_t length) {
    Hash result = 0;
    MurmurHash3_x86_32(data, length,
        HashStackIndex > 0 ? HashStack[HashStackIndex - 1] : 0, &result);

    return result;
}

Window *UserInterface::CreateWindow(sf::FloatRect position, const char *name, sf::Keyboard::Key key) {
    assert(WindowCount < MaxWindowCount);
    Window *result = WindowList + WindowCount++;
    result->Name = name;
    result->Key = key;
    result->OutlineThickness = 2.0f;
    result->TitlebarHeight = 18.0f;
    result->ClientArea = position;
    result->ID = NextWindowID++;
    result->SetPosition(sf::Vector2f(position.left, position.top));

    MurmurHash3_x86_32(result->Name, strlen(result->Name), 0, &result->Hash);
    
    SortBuffer[WindowCount - 1].Wnd = result;

    return result;
}

void UserInterface::FocusWindow(Window* window) {
    if (SortBuffer[WindowCount - 1].Wnd == window) { return; }
    if (WindowCount <= 1) { return; }

    for(int32_t index = WindowCount - 2; index >= 0; index--) {
        SortBufferEntry *entry = SortBuffer + index;
        if (entry->Wnd == window) {
            memmove(&SortBuffer[index], &SortBuffer[index + 1], (WindowCount - index - 1) * sizeof(SortBufferEntry));
            SortBuffer[WindowCount - 1].Wnd = window;

            break;
        }
    }

    printf("FocusWindow(%s)\n", window->Name);
}

Window* UserInterface::FindWindow(const char* name) {
    Window *result = 0;
    for(int32_t index = 0; index < WindowCount; index++) {
        Window *window = WindowList + index;
        if(strcmp(window->Name, name) == 0) {
            result = window;
            break;
        }
    }

    return result;
}

void UserInterface::ButtonBehaviour(Hash hash, sf::FloatRect bounds, int32_t *hovered, int32_t *pressed, int32_t *released) {
    assert(Wnd);

    int32_t can_be_hovered =
        CanBeHovered(hash);

    if (Focus == hash) {
        if(pressed) { *pressed = true; }

        if (!MouseButtonDown[0]) {
            Focus = 0;
            if (bounds.contains(CursorPosition)) {
                if(released) { *released = true; }
            }
        }
    }
    else
    if (Focus == 0 && can_be_hovered) {
        if (bounds.contains(CursorPosition)) {
            Hovered = hash;

            if(hovered) { *hovered = true; }
            if (MouseButtonPressed[0]) {
                Focus = hash;

                CursorOffset = (CursorPosition - sf::Vector2f(bounds.left, bounds.top));
            }
        }
    }

    LastHash = hash;
}

void UserInterface::DeinitializeWindow()
{
    PopID();

    Wnd->CmdBufferEnd = CmdBuffer.End();
    Wnd = 0;
}

int32_t UserInterface::BeginWindow(const char *name, sf::FloatRect rect, int32_t style, sf::Keyboard::Key key) {
    assert(!Wnd);

    // NOTE Early out and initialization stuff.
    Wnd = FindWindow(name);
    if (!Wnd) {
        Wnd = CreateWindow(rect, name, key);
        if (style & WindowStyle::Modal | style & WindowStyle::Hidden) // close modal windows by default
        {
            Wnd->Closed = 1;
        }
    }

    if (Wnd->Closed) {
        Wnd = 0;
        return 0;
    }

    Wnd->FirstCommand = CmdBuffer.End();

    // TODO An activated window will get its position reseted to the original state. A flag that lets you modify this behaviour?
    uint32_t just_activated = Wnd->LastFrameActive < (FrameCount == 0 ? 0 : FrameCount - 1);
    Wnd->LastFrameActive = FrameCount;
    if (just_activated)
    {
        Wnd->tPopUp = 0.0f;
    }

    PushID(Wnd->Name);
    Wnd->At = sf::Vector2f(0.0f, 0.0f);

    // NOW THE WINDOW STARTS FOR REALZIES
    // IMPORTANT - From now on you'll need to call DeinitializeWindow if you want to return false from this function.

    CommandBuffer *buffer = &CmdBuffer;
    sf::Color border_color = sf::Color(64, 64, 64);

    bool isTransparent = false;
    if (style & WindowStyle::Transparent) {
        Wnd->ClientArea = rect;
        isTransparent = true;
    }

    if (!isTransparent) {
        float transparency = 1.0f;
        if (style & WindowStyle::Popup) {
            transparency = Wnd->tPopUp;
            Wnd->tPopUp += 1.0f / 100.0f; // TODO delta time
            Wnd->tPopUp = fminf(Wnd->tPopUp, 1.0f);
        }

        buffer->SetTransparency(transparency);

        // NOTE Titlebar and focus is handled here

        {
            if (style & WindowStyle::Modal) {
                if (just_activated) {
                    //Wnd->ClientArea = rect;
                    FocusWindow(Wnd);
                }

                // Drag
                if (Focus == Wnd->Hash) {
                    border_color = sf::Color(25, 25, 25);
                    Wnd->SetPosition(CursorPosition - CursorOffset);
                }

                // Focus
                if (MouseButtonPressed[0] /*&& IsHovered(Wnd->GetFullBounds())*/) {
                    int32_t can_be_hovered = (HoveredWindowID == 0 ||
                                              HoveredWindowID == Wnd->ID);

                    if (Wnd->GetFullBounds().contains(CursorPosition) && can_be_hovered) {
                        FocusWindow(Wnd);
                    }
                }

                if (style & WindowStyle::Resizable) {
                    Rect r = Wnd->GetFullBounds();
                    r.SetPosition(r.Max());
                    r.SetSize(sf::Vector2f(15.0f, 15.0f));
                    r.SetPosition(r.GetPosition() - r.GetSize());

                    Hash hash = GetHash("__Resize");
                    ButtonBehaviour(hash, r.GetRectangle(), 0, 0, 0);
                    if (Focus == hash) {
                        border_color = sf::Color(25, 25, 25);

                        sf::Vector2f size = Rect(Wnd->GetFullBounds()).GetPosition();
                        float x = fmaxf(50.0f, CursorPosition.x - size.x);
                        float y = fmaxf(50.0f, CursorPosition.y - (size.y + Wnd->ScrollSize));

                        Wnd->ClientArea.width = x;
                        Wnd->ClientArea.height = y;
                    }
                }
            } else {
                Wnd->ClientArea = rect;
            }

            if (!(style & WindowStyle::NoTitlebar)) {
                buffer->AddQuad(Wnd->GetTitleBarRect(), border_color, 0);

                {
                    float x = (Wnd->ClientArea.left + 4.0f);
                    float y = Wnd->ClientArea.top - Wnd->TitlebarHeight;

                    buffer->PushClipRect(Wnd->GetTitleBarRect());
                    buffer->AddText(Wnd->Name, sf::Vector2f(x, y), sf::Color::White, 13, Font);
                    buffer->PopClipRect();
                }

                if (style & WindowStyle::MinimizeButton) {
                    // zero-out scroll offset and restore it after drawing the buttons
                    // so that they don't move along with the scrollbar

                    sf::Vector2f scroll_offset = Wnd->ScrollOffset;
                    Wnd->ScrollOffset = sf::Vector2f(0.0f, 0.0f);

                    // draw close and minimize buttons

                    float padding = 2.0f;
                    float size = Wnd->TitlebarHeight - padding * 2;
                    float x = Wnd->ClientArea.width - size;

                    if (Button(x, -Wnd->TitlebarHeight + padding, size, size, "x")) {
                        Wnd->Closed = !Wnd->Closed;
                    }
                    x -= size;

                    if (Button(x, -Wnd->TitlebarHeight + padding, size, size, "-")) {
                        Wnd->Minimized = !Wnd->Minimized;
                    }
                    x -= size;

                    Wnd->ScrollOffset = scroll_offset;
                }

                // NOTE The actual drag is handled BEFORE drawing the titlebar.
                ButtonBehaviour(Wnd->Hash, Wnd->GetTitleBarRect(), 0, 0, 0);
            }
        }

        if (Wnd->Minimized) {
            DeinitializeWindow();
            return 0;
        }

        // Client area
        buffer->AddQuad(StretchRect(Wnd->ClientArea, 2.0f), border_color, 0);
        buffer->AddQuad(Wnd->ClientArea, sf::Color(32, 32, 32), 0);

        if (style & WindowStyle::Scrollbar) {
            Wnd->ScrollSize = 12.0f;

            Rect r;
            r.SetSize(Rect(Wnd->ClientArea).GetSize());
            r.h = Wnd->ScrollSize;
            r.y = Wnd->ClientArea.height - r.h;

            Wnd->ScrollValue = ScrollbarH(r.GetRectangle(), "_scroll", Wnd->ContentSize.x, r.w, Wnd->ScrollValue);
            Wnd->ScrollOffset.x = Wnd->ScrollValue * (Wnd->ContentSize.x - r.w);

            Wnd->ContentSize = {};
        } else {
            Wnd->ScrollSize = 0.0f;
        }
    }

    Rect r = Wnd->ClientArea;
    r.h -= Wnd->ScrollSize;
    buffer->PushClipRect(r.GetRectangle());

    return true;
}

void UserInterface::EndWindow() {
    assert(Wnd);

    CmdBuffer.PopClipRect();
    DeinitializeWindow();
}

void UserInterface::OpenDialog(const char* name)
{
    Interface::Window* window = FindWindow(name);
    if (window)
    {
        window->Closed = false;
        FocusWindow(window); // TODO(Arc) Not sure if this is valid here...
    }
}

void UserInterface::CloseDialog(const char* name)
{
    Interface::Window* window = FindWindow(name);
    if (window)
    {
        window->Closed = true;
    }
}

void UserInterface::ToggleWindow(const char *name)
{
    Interface::Window *window = FindWindow(name);
    if(window)
    {
        window->Closed = !window->Closed;
    }
}

void UserInterface::BeginView(float x, float y, float width, float height, float scroll) {
    assert(Wnd);
    assert(ViewStackIndex < ViewStackSize);
    View *view = ViewStack + ViewStackIndex;
    view->Position = sf::FloatRect(x, y, width, height);
    view->Scroll = scroll;
    if (width > 0.0f && height > 0.0f) {
        view->Clip = 1;
        CmdBuffer.PushClipRect(GetItemPosition(view->Position).GetRectangle());

        //TODO: Only for debug purposes
        Image(view->Position, 0, sf::Color(32, 32, 32, 128));
    }

    ViewStackIndex++;
}

void UserInterface::EndView() {
    assert(Wnd);
    assert(ViewStackIndex > 0);
    View *view = ViewStack + --ViewStackIndex;
    if(view->Clip) {
        CmdBuffer.PopClipRect();
    }
}

sf::FloatRect UserInterface::GetViewRect()
{
    assert(ViewStackIndex > 0);
    return (ViewStack + (ViewStackIndex - 1))->Position;
}

sf::Vector2f UserInterface::GetWindowSize() {
    assert(Wnd);
    sf::Vector2f result(Wnd->ClientArea.width,
        Wnd->ClientArea.height);
    return result;
}

sf::FloatRect UserInterface::GetWindowRect()
{
    assert(Wnd);
    sf::FloatRect result(Wnd->ClientArea);
    return result;
}

WindowIterator UserInterface::GetWindowList()
{
    WindowIterator result = {};
    result.windows = WindowList;
    result.count = WindowCount;
    return result;
}

void UserInterface::Text(sf::FloatRect position, const char* text, sf::Color color)
{
    assert(Wnd);

    Window* window = Wnd;
    position = window->ClientToScreen(position);

    float charSize = position.width != 0 ? position.width : CharacterSize;

    CommandBuffer* buffer = &CmdBuffer;
    buffer->AddText(text, sf::Vector2f(position.left, position.top), color, charSize, Font);
}

void UserInterface::Text(sf::FloatRect position, const char* text) {
    Text(position, text, sf::Color::White);
}

void UserInterface::TextF(float x, float y, const char* text, sf::Color color)
{
    Text(sf::FloatRect(x, y, 0.0f, 0.0f), text);
}

void UserInterface::TextFormat(sf::FloatRect position, const char* format, ...) {
    constexpr int32_t max_length = 256;
    char text[max_length] = {};
    assert(strlen(format) < max_length);

    {
        va_list list;
        va_start(list, format);

        vsprintf(text, format, list);
        
        va_end(list);
    }

    Text(position, text);
}

void UserInterface::Image(sf::FloatRect position, const sf::Texture* texture, sf::Color color, sf::IntRect tex_rect) {
    CommandBuffer *buffer = &CmdBuffer;
    buffer->AddQuad(GetItemPosition(position).GetRectangle(), color, texture, tex_rect);
}

bool UserInterface::Button(float x, float y, float width, float height, const char* label, const sf::Texture *texture, bool highlight) {
    sf::FloatRect position = GetItemPosition(sf::FloatRect(x, y, width, height)).GetRectangle();

    int32_t result = 0;

    int32_t hovered = 0, pressed = 0;
    ButtonBehaviour(GetHash(label), position, &hovered, &pressed, &result);
    
    sf::Color color = texture ? sf::Color::White : sf::Color(45, 45, 45);
    if (highlight) { color = sf::Color(92, 37, 153); }
    if (hovered) { color = sf::Color(80, 80, 80); }
    if (pressed) { color = sf::Color(91, 37, 151); };
    
    CommandBuffer *buffer = &CmdBuffer;
    buffer->AddQuad(position, color, texture);

    if(!texture) {
        Rect r = Rect(position);
        sf::Vector2f text_pos = (r.GetPosition() + (r.GetSize() / 2.0f)) - (GetTextSize(label) / 2.0f);
        
        buffer->PushClipRect(position);
        buffer->AddText(label, text_pos, sf::Color::White, CharacterSize, Font);
        buffer->PopClipRect();
    }

    return result;
}

#define Scrollbar(rect, name, content_size, view_size, value) 

float UserInterface::ScrollbarH(sf::FloatRect _position, const char* name, float content_size, float view_size, float value) {
    {
        assert(Wnd); 
        Window* window = Wnd; 
        sf::FloatRect position = _position;
        position = window->ClientToScreen(position); 
        
        sf::Color thumb_color = sf::Color(104, 104, 104); 
        sf::FloatRect thumb_rect = position; 
        if (content_size > view_size)
        {
            thumb_rect.width *= (1.0f - ((content_size - view_size) / view_size)); 
            thumb_rect.width = fmaxf(thumb_rect.width, 20.0f); \
        }
            
        float scroll_area = position.width - thumb_rect.width; 
        thumb_rect.left += scroll_area * value; 
        
        int32_t pressed = 0; 
        ButtonBehaviour(GetHash(name), thumb_rect, 0, &pressed, 0); 
        if (pressed) {
            
                thumb_color = sf::Color(239, 235, 239); 
                
                sf::Vector2f relative = CursorPosition - RectPos(position); 
                value = (relative.x - CursorOffset.x) / scroll_area; 
                
                value = value < 0.0f ? 0.0f : value > 1.0f ? 1.0f : value; 
        }
            
        CommandBuffer* buffer = &CmdBuffer; 
        buffer->AddQuad(position, sf::Color(62, 62, 62), 0); 
        buffer->AddQuad(thumb_rect, thumb_color, 0); 
        
        return content_size <= view_size ? 0.0f : value; 
    }
}

float UserInterface::ScrollbarV(sf::FloatRect _position, const char* name, float content_size, float view_size, float value)
{
    {
        assert(Wnd);
        Window* window = Wnd;
        sf::FloatRect position = _position;
        position = window->ClientToScreen(position);

        sf::Color thumb_color = sf::Color(104, 104, 104);
        sf::FloatRect thumb_rect = position;
        if (content_size > view_size)
        {
            thumb_rect.height *= (1.0f - ((content_size - view_size) / view_size));
            thumb_rect.height = fmaxf(thumb_rect.width, 20.0f); \
        }

        float scroll_area = position.height - thumb_rect.height;
        thumb_rect.top += scroll_area * value;

        int32_t pressed = 0;
        ButtonBehaviour(GetHash(name), thumb_rect, 0, &pressed, 0);
        if (pressed) {

            thumb_color = sf::Color(239, 235, 239);

            sf::Vector2f relative = CursorPosition - RectPos(position);
            value = (relative.y - CursorOffset.y) / scroll_area;

            value = value < 0.0f ? 0.0f : value > 1.0f ? 1.0f : value;
        }

        CommandBuffer* buffer = &CmdBuffer;
        buffer->AddQuad(position, sf::Color(62, 62, 62), 0);
        buffer->AddQuad(thumb_rect, thumb_color, 0);

        return content_size <= view_size ? 0.0f : value;
    }
}

int32_t UserInterface::InputField(float x, float y, float width, float height, const char* name, std::string& buffer)
{
    assert(Wnd);
    int32_t result = 0;
    return result;
}

void UserInterface::Checkbox(float x, float y, float width, float height, const char* name, int32_t *value)
{
    if (Button(x, y, width, height, name, 0, *value == true))
    {
        *value = !(*value);
    }
}

void UserInterface::TextWrapped(float x, float y, float wrap_width, const char *text, sf::Color color)
{
    static char wrapped_text[0x1000]; // TODO move to the header
    char* write_ptr = wrapped_text;

    float line_width = 0.0f;
    const char* at = text;
    while (*at)
    {
        const sf::Glyph& glyph = Font->getGlyph((sf::Uint32)*at, CharacterSize, false);
        line_width += glyph.advance; // TODO account for kerning
        if (line_width >= wrap_width)
        {
            line_width = 0.0f;
            *write_ptr++ = '\n';
        }
        else
        {
            *write_ptr++ = *at++;
        }
    }

    *write_ptr = 0;

    TextF(x, y, wrapped_text, color);
}

static sf::Vector2f AddX(sf::Vector2f vector, float amount)
{
    sf::Vector2f result = sf::Vector2f(vector.x + amount, vector.y);
    return result;
}

int32_t UserInterface::IsHovered(sf::FloatRect bounds, Hash hash)
{
    int32_t result = CanBeHovered(hash) && bounds.contains(CursorPosition);
    return result;
}

int32_t UserInterface::WasPressed(sf::FloatRect bounds, Hash hash, int32_t flags)
{
    int32_t result = IsHovered(bounds, hash) && MouseButtonPressed[0];
    return result;
}

// TODO move to the utility header

static int32_t Clamp(int32_t value, int32_t min, int32_t max)
{
    int32_t result = value;
    if (value < min)
    {
        result = min;
    }
    if (value > max)
    {
        result = max;
    }
    return result;
}

// delete chars from a C string
// the min and max parameters should be clamped to the size of the string
static void DeleteChars(char* buffer, size_t buffer_size, int32_t min, int32_t max)
{
    size_t len = strlen(buffer + max);
    memmove(buffer + min, buffer + max, len);

    for (int32_t index = min + len; index < buffer_size; index++)
    {
        buffer[index] = '\0';
    }
}

// insert char to a C string
// the at parameter should be a valid position in the string
static int32_t InsertChar(char* buffer, size_t buffer_size, char ch, int32_t at)
{
    int32_t result = 0;
    if (at >= 0 && at < buffer_size - 1)
    {
        if (isalnum(ch) || ispunct(ch) || iswspace(ch)) // check if the entered character is valid
        {
            // move the proceeding characters forward
            memmove(buffer + at + 1,
                buffer + at, strlen(buffer + at));
            //
            buffer[at] = ch;
            result = 1;
        }
    }
    return result;
}
//
// 
// 

// TODO multi-line support

struct InputFieldState
{
    // font
    const sf::Font* font;
    int32_t char_size;

    char* buffer;
    size_t buffer_size;

    // pointers to the persistent state

    int32_t* caret_beg;
    int32_t* caret_end;

    // editing
    sf::Vector2f position;
    sf::Vector2f relative_cursor_pos; // cursor position relative to the left top corner of the text box bounds
};

// returns the position of a character given it's position in the array
// the returned position is in the screen space
// O(n)
static sf::Vector2f FindCharLoc(const InputFieldState* state, int32_t caret)
{
    sf::Vector2f result;
    const char* at = state->buffer;
    for (int32_t index = 0; index < caret && index < state->buffer_size && *at; index++)
    {
        char ch = *at++;
        sf::Glyph glyph = state->font->getGlyph((sf::Uint32)ch, state->char_size, false);
        result.x += glyph.advance;
    }

    result += state->position;
    return result;
}

static void SetCaretPos(InputFieldState* state, int32_t index)
{
    *state->caret_end = *state->caret_beg = index;
}

static void MoveCaret(InputFieldState* state, int32_t direction)
{
    SetCaretPos(state, (*state->caret_beg) + direction);
}

// computes an index in the string based on the current mouse cursor position
static int32_t PickCaretIndex(const InputFieldState* state)
{
    int32_t result = 0;
    float x = 0.0f;
    const char* at = state->buffer;
    while (*at)
    {
        char ch = *at++;
        sf::Glyph glyph = state->font->getGlyph((sf::Uint32)ch, state->char_size, false);
        if (state->relative_cursor_pos.x < x + glyph.bounds.width)
        {
            if (state->relative_cursor_pos.x - x > glyph.bounds.width / 2.0f)
            {
                result++;
            }
            break;
        }
        x += glyph.advance;
        result++;
    }

    return result;
}

static void ClampCursor(InputFieldState* state)
{
    // TODO OPTIMIZATION the string length can be computed once
    // (at the beginning of edition) and maintaned manually
    // during insertion and deletion

    size_t length = strlen(state->buffer); 
    *state->caret_beg = Clamp(*state->caret_beg, 0, length);
    *state->caret_end = Clamp(*state->caret_end, 0, length);
}

// TODO move to the utility header
static int32_t Min(int32_t a, int32_t b)
{
    return std::min<int32_t>(a, b);
}

static int32_t Max(int32_t a, int32_t b)
{
    return std::max<int32_t>(a, b);
}

static int32_t HasSelection(InputFieldState* state)
{
    int32_t result = *state->caret_beg != *state->caret_end;
    return result;
}

// removes chars in the selection and set the cursor to it's beginning
static void DeleteSelection(InputFieldState* state)
{
    ClampCursor(state);

    int32_t min = Min(*state->caret_beg, *state->caret_end);
    DeleteChars(state->buffer, state->buffer_size,
        min, Max(*state->caret_beg, *state->caret_end));
    SetCaretPos(state, min);
}

static void HandleSpecialKeys(InputFieldState* state, sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Backspace)
    {
        if (HasSelection(state))
        {
            DeleteSelection(state);
        }
        else if(*state->caret_beg > 0)
        {
            ClampCursor(state);
            DeleteChars(state->buffer, state->buffer_size,
                *state->caret_beg - 1, *state->caret_beg);
            MoveCaret(state, -1);
        }
    }

    if (key == sf::Keyboard::Left)
    {
        MoveCaret(state, -1);
    }

    if (key == sf::Keyboard::Right)
    {
        MoveCaret(state, +1);
    }
}

static sf::Vector2f V2x(float x)
{
    sf::Vector2f result = sf::Vector2f(x, 0.0f);
    return result;
}

int32_t UserInterface::InputField(float x, float y, float width, float height, const char* name, size_t text_buffer_length, char* text_buffer, float *scroll)
{
    sf::FloatRect bounds = GetItemPosition(x, y, width, height);
    Hash hash = GetHash(name);

    CommandBuffer* cmds = &CmdBuffer; 
    cmds->AddQuad(bounds, sf::Color(200, 200, 200), 0);
    cmds->PushClipRect(bounds);

    // initialize temporary input field state
    InputFieldState state = {};
    state.char_size = 13;
    state.font = Font;
    state.buffer = text_buffer;
    state.buffer_size = text_buffer_length;

    state.caret_beg = &Caret;
    state.caret_end = &CaretEnd;

    state.position = RectPos(bounds);
    state.relative_cursor_pos = (CursorPosition -
        (state.position - V2x(*scroll)));

    // activate if pressed
    if (WasPressed(bounds, hash))
    {
        ActiveEditBox = hash;
        SetCaretPos(&state, 0);
    }

    // focused
    if (ActiveEditBox == hash)
    {
        cmds->AddQuad(bounds, sf::Color::White, 0);

        // navigation keys
        if (PressedKey != 0)
        {
            HandleSpecialKeys(&state, PressedKey);
        }

        // text entered
        if (CharCount > 0)
        {
            if (HasSelection(&state))
            {
                DeleteSelection(&state);
            }

            ClampCursor(&state);
            if (InsertChar(state.buffer, state.buffer_size, (char)CharBuffer[0], *state.caret_beg))
            {
                MoveCaret(&state, 1);
            }
        }

        // pressed
        if (WasPressed(bounds, hash))
        {
            SetCaretPos(&state, PickCaretIndex(&state));
        }

        // dragged
        if (MouseButtonDown[0] && IsHovered(bounds, hash))
        {
            *state.caret_end = PickCaretIndex(&state);
        }

        if (HasSelection(&state))
        {
            // render the selection
            sf::Vector2f min = FindCharLoc(&state, Min(Caret, CaretEnd));
            sf::Vector2f max = FindCharLoc(&state, Max(Caret, CaretEnd));
            cmds->AddQuad(sf::FloatRect(min - V2x(*scroll),
                sf::Vector2f(max.x - min.x, height)), sf::Color::Blue, 0);
        }
        else
        {
            // TODO provide delta time to the user interface state
            constexpr float DeltaTime = 1.0f / 60.0f;
            float x = FindCharLoc(&state, *state.caret_beg).x;

            // render the cursor
            CaretBlinkT += DeltaTime;
            if (fmodf(CaretBlinkT, 1.0f) < 0.5f)
            {
                cmds->AddQuad(sf::FloatRect(x - *scroll,
                    bounds.top, 1.0f, bounds.height), sf::Color::Black, 0);
            }

            x -= bounds.left; // relative to the text box position
            if ( x < *scroll)
            {
                *scroll = x;
            }
            if (x > *scroll + width)
            {
                *scroll = x - width;
            }
        }

        // clear focus
        if(MouseButtonPressed[0] && !IsHovered(bounds, hash))
        {
            ActiveEditBox = 0;
        }
    }

    // render text
    cmds->AddText(text_buffer, RectPos(bounds) - V2x(*scroll),
        sf::Color::Black, state.char_size, Font);

    cmds->PopClipRect();

    return 0;
}

static sf::FloatRect ShrinkRect(sf::FloatRect rect, float amount)
{
    sf::FloatRect result = rect;
    result.left += amount;
    result.top += amount;
    result.width -= amount * 2.0f;
    result.height -= amount * 2.0f;
    return result;
}

static const sf::Vector2f ContextMenuItemSize = sf::Vector2f(300.0f, 14.0f);

void UserInterface::OpenContextWindow(Hash hash)
{
    ActiveContextWindow = hash;
    ContextWindowPos = CursorPosition;
    ContextWindowContentSize = sf::Vector2f();
    ContextWindowJustActivated = true;
}

void UserInterface::SetContextWindowPos(sf::Vector2f position)
{
    ContextWindowPos = position;
}

int32_t UserInterface::BeginContextMenu(Hash hash)
{
    int32_t result = 0;

    // TODO inherit the hash from the last widget
    if (ActiveContextWindow == hash)
    {
        assert(InContextMenu == 0);
        InContextMenu = true;

        sf::Vector2f contextMenuPosition = ContextWindowPos;
        contextMenuPosition.x -= 10;
        
        if (sf::FloatRect(contextMenuPosition,
            ContextWindowContentSize).contains(CursorPosition))
        {
            HoveredContextWindow = hash;
        }
        else
        if ((MouseButtonPressed[0] || MouseButtonPressed[1]) && !ContextWindowJustActivated)
        {
            ActiveContextWindow = 0;
        }

        FrontBuffer.AddQuadOutline(sf::FloatRect(contextMenuPosition, ContextWindowContentSize),
            sf::Color(70, 70, 70), sf::Color(49, 49, 49));
        ContextWindowContentSize.y = 0.0f;
        ContextWindowJustActivated = false;
        result = true;
    }

    return result;
}

void UserInterface::EndContextMenu()
{
    assert(InContextMenu == true);
    InContextMenu = 0;
}

int32_t UserInterface::ContextMenuItem(const char* text)
{
    // ASSERT ContextMenuItem should be called in the begin/end context window block
    assert(InContextMenu);

    int32_t result = 0;
    
    ContextWindowContentSize.x = fmaxf(ContextWindowContentSize.x,
        ContextMenuItemSize.x);

    sf::Vector2f position = ContextWindowPos;
    position.y += ContextWindowContentSize.y;
    position.x -= 10;
    if (sf::FloatRect(position, ContextMenuItemSize).contains(CursorPosition))
    {
        FrontBuffer.AddQuad(sf::FloatRect(position, ContextMenuItemSize), sf::Color(63, 63, 70), 0); // highlight
        if (MouseButtonReleased[0])
        {
            ActiveContextWindow = 0;
            result = true;
        }
    }

    position.x += 5;
    position.y -= 1;

    FrontBuffer.AddText(text, position,
        sf::Color::White, 13, Font);
    ContextWindowContentSize.y += ContextMenuItemSize.y;

    return result;
}

int32_t UserInterface::ComboBoxPtr(float x, float y, float width, float height, const char* name, const char** fields, int32_t count, int32_t *index)
{
    int32_t result = 0;
    if (BeginComboBox(x, y, width, height, name, fields[*index]))
    {
        for (int32_t item_index = 0; item_index < count; item_index++)
        {
            if (ComboBoxItem(fields[item_index]))
            {
                *index = item_index;
                result = 1;
            }
        }
        EndComboBox();
    }
    return result;
}

int32_t UserInterface::ComboBox(float x, float y, float width, float height, const char* name, const char** fields, int32_t count, int32_t index)
{
    int32_t result = index;
    ComboBoxPtr(x, y, width, height, name, fields, count, &result);
    return result;
}

int32_t UserInterface::CanBeHovered(Hash hash)
{
    assert(Wnd);
    return Wnd->ID == HoveredWindowID && (PrevFrameHoveredContextWindow == 0);
}

static sf::Vector2f AddY(sf::Vector2f vector, float y)
{
    sf::Vector2f result = vector;
    result.y += y;
    return result;
}

// TODO Replace User::InterfaceComboBox implementation with Begin/EndComboBox.

int32_t UserInterface::BeginComboBox(float x, float y, float width, float height, const char* name, const char *text)
{
    Hash hash = GetHash(name);

    sf::FloatRect combo_box_bounds = GetItemPosition(x, y, width, height);
    sf::FloatRect text_bounds = GetItemPosition(x + 5, y + 2, width, height);
    if (MouseButtonPressed[0] && CanBeHovered(hash))
    {
        if (combo_box_bounds.contains(CursorPosition))
        {
            if (ActiveContextWindow == hash)
            {
                ActiveContextWindow = 0;
            }
            else
            {
                OpenContextWindow(hash);
            }
            SetContextWindowPos(AddY(RectPos(combo_box_bounds), height));
        }
    }
    CmdBuffer.AddQuad(combo_box_bounds, sf::Color(80, 80, 80), 0);
    CmdBuffer.AddText(text, RectPos(text_bounds), sf::Color::White, 13, Font);
    return BeginContextMenu(hash);
}

void UserInterface::EndComboBox()
{
    EndContextMenu();
}

int32_t UserInterface::ComboBoxItem(const char* format, ...)
{
    return ContextMenuItem(format);
}

void UserInterface::Tooltip(const char* text) {
    if (IsHovered()) {
        Rect rect = sf::FloatRect(CursorPosition, GetTextSize(text));
        rect.SetPosition(rect.GetPosition() + sf::Vector2f(0.0f, -15.0f));
        rect.x = fminf(TargetSize.x - rect.w, rect.x);
        FrontBuffer.AddQuad(StretchRect(rect.GetRectangle(), 5.0f), sf::Color::Black, 0);
        FrontBuffer.AddText(text, rect.GetPosition(), sf::Color::White, 13, Font);
    }
}

void UserInterface::PushID(const char* str) {
    assert(HashStackIndex < HashStackSize);
    HashStack[HashStackIndex++] = GetHash(str);
}

void UserInterface::PushID(void* data, size_t size)
{
    assert(HashStackIndex < HashStackSize);
    HashStack[HashStackIndex++] = GetHash(data, size);
}

void UserInterface::PopID() {
    assert(HashStackIndex > 0);
    HashStackIndex--;
}

int32_t UserInterface::ShouldDiscardMouseInput() {
    int32_t result = HoveredWindowID != 0;
    return result;
}

int32_t UserInterface::ShouldDiscardTextInput()
{
    int32_t result = ActiveEditBox != 0;
    return result;
}

int32_t UserInterface::IsHovered() {
    int32_t result = LastHash == Hovered;
    return result;
}

Rect UserInterface::GetItemPosition(Rect r) {
    assert(Wnd);
    Wnd->ContentSize.x  = fmaxf(Wnd->ContentSize.x, r.Max().x);

    r.SetPosition(r.GetPosition() + Rect(Wnd->ClientArea).GetPosition());
    r.SetPosition(r.GetPosition() - Wnd->ScrollOffset);

    if(ViewStackIndex > 0)
    {
        View *view = &ViewStack[ViewStackIndex - 1];
        r.x += view->Position.left;
        r.y += view->Position.top;
    }

    return r;
}

/// <summary>
/// Applies view transformations and converts between local window coordinates to screen coordinates.
/// </summary>
sf::FloatRect UserInterface::GetItemPosition(float x, float y, float width, float height)
{
    sf::FloatRect result = GetItemPosition(sf::FloatRect(x, y, width, height)).GetRectangle();
    return result;
}

sf::Vector2f UserInterface::GetTextSize(const char* string, int32_t characterSize) {
    if (characterSize == 0) {
        characterSize = CharacterSize;
    }

    sf::Text text;
    text.setString(string);
    text.setCharacterSize(characterSize);
    text.setFont(*Font);
    
    sf::Vector2f result;
    result.y = Font->getLineSpacing(CharacterSize);
    
    const char *at = string;
    while (*at) {
        const sf::Glyph &glyph = Font->getGlyph((sf::Uint32)*at, CharacterSize, false);
        result.x += glyph.advance;

        at++;
    }

    return result;
}

void UserInterface::Space(float space) {
    assert(Wnd);
    Wnd->At.x += space;
}

void UserInterface::AutoText(const char* text) {
    assert(Wnd);

    Rect r;
    r.SetSize(GetTextSize(text));
    r.SetPosition(Wnd->At);
    Wnd->At.x += r.w;

    r.w = 0;
    r.h = 0;

    Text(r.GetRectangle(), text);
}

void UserInterface::AutoTextFormat(const char* format, ...) {
    constexpr int32_t max_length = 256;
    char text[max_length] = {};
    assert(strlen(format) < max_length);

    {
        va_list list;
        va_start(list, format);

        vsprintf(text, format, list);

        va_end(list);
    }

    AutoText(text);
}

void UserInterface::AutoImage(const sf::Texture* texture, sf::Color color, sf::IntRect tex_rect) {
    assert(Wnd);

    Rect r;
    r.w = r.h = Wnd->ClientArea.height - Wnd->ScrollSize;;

    r.SetPosition(r.GetPosition() + Wnd->At);
    Wnd->At.x += r.w;

    Image(r.GetRectangle(), texture, color, tex_rect);
}

int32_t UserInterface::AutoButton(float width, float height, const char* label, const sf::Texture* texture) {
    assert(Wnd);

    Rect r;
    r.SetSize(sf::Vector2f(width, height));

    r.SetPosition(r.GetPosition() + Wnd->At);
    Wnd->At.x += r.w;

    return Button(r.x, r.y, r.w, r.h, label, texture);
}

int32_t UserInterface::AutoButton(const char* label, const sf::Texture* texture) {
    float w = Wnd->ClientArea.height - Wnd->ScrollSize;
    return AutoButton(w, w, label, texture);
}

void UserInterface::SetupLuaCallbacks(sol::state* state) {
    //state->new_usertype<UserInterface>(
    //    "UserInterface", sol::constructors<>(),
    //    "Button", &UserInterface::Button,
    //    "Image", &UserInterface::Image,
    //    "Text", &UserInterface::Text);
}