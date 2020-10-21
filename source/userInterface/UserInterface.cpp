#include "UserInterface.h"

using namespace Interface;

#include <string.h>
#include <assert.h>

#include <stdarg.h>

UserInterface::UserInterface(void) {
    (void)(!!(0));
    assert(0);
}

UserInterface::UserInterface(sf::RenderTarget &target, const sf::Font& font) {
    memset(this, 0, sizeof(UserInterface));
    NextWindowID = 1;
    
    CmdBuffer.Create();
    FrontBuffer.Create(1024 * 1024);

    Font = &font;
    RenderTarget = &target;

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
    }
}

int32_t UserInterface::FindHoveredWindowID() {
    int32_t result = 0;
    for(int32_t index = WindowCount - 1; index >= 0; index--) {
        SortBufferEntry *entry = SortBuffer + index;
        if(entry->Wnd->CalledLastFrame && entry->Wnd->GetFullBounds().contains(CursorPosition)) {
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
        MouseButtonPressed[index] = 0;
    }

    Hovered = 0;

    assert(HashStackIndex == 0);

    FrameCount++;
}

#include "MurmurHash3.h"
Hash UserInterface::GetHash(const char* key) {
    return GetHash(key, strlen(key));
}

Hash UserInterface::GetHash(const void* data, size_t length) {
    Hash result = 0;
    MurmurHash3_x86_32(data, length,
        HashStackIndex > 0 ? HashStack[HashStackIndex - 1] : 0, &result);

    return result;
}

Window *UserInterface::CreateWindow(sf::FloatRect position, const char *name) {
    assert(WindowCount < MaxWindowCount);
    Window *result = WindowList + WindowCount++;
    result->Name = name;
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
        HoveredWindowID == Wnd->ID;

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

void UserInterface::DeinitializeWindow(void)
{
    PopID();

    Wnd->CmdBufferEnd = CmdBuffer.End();
    Wnd = 0;
}

int32_t UserInterface::BeginWindow(const char *name, sf::FloatRect rect, int32_t style) {
    assert(!Wnd);

    // NOTE Early out and initialization stuff.
    Wnd = FindWindow(name);
    if (!Wnd) {
        Wnd = CreateWindow(rect, name);
    }

    if (Wnd->Closed) {
        Wnd = 0;
        return 0;
    }

    Wnd->FirstCommand = CmdBuffer.End();

    // TODO An activated window will get its position reseted to the original state. A flag that lets you modify this behaviour?
    uint32_t just_activated = Wnd->LastFrameActive < (FrameCount == 0 ? 0 : FrameCount - 1);
    Wnd->LastFrameActive = FrameCount;
    
    PushID(Wnd->Name);
    Wnd->At = sf::Vector2f(0.0f, 0.0f);

    // NOW THE WINDOW STARTS FOR REALZIES
    // IMPORTANT - From now on you'll need to call DeinitializeWindow if you want to return false from this function.

    if (style & WindowStyle::Transparent) {
        assert(0); // not implemented
        //return 1;
    }

    CommandBuffer *buffer = &CmdBuffer;

    // NOTE Titlebar and focus is handled here
    sf::Color border_color = sf::Color(64, 64, 64);
    {
        if(style & WindowStyle::Modal) {
            if(just_activated) {
                Wnd->ClientArea = rect;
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
                if (Focus == hash)
                {
                    border_color = sf::Color(25, 25, 25);

                    sf::Vector2f size = Rect(Wnd->GetFullBounds()).GetPosition();
                    float x = fmaxf(50.0f, CursorPosition.x - size.x);
                    float y = fmaxf(50.0f, CursorPosition.y - (size.y + Wnd->ScrollSize));

                    Wnd->ClientArea.width = x;
                    Wnd->ClientArea.height = y;
                }
            }
        }
        else {
            Wnd->ClientArea = rect;
        }

        if(!(style & WindowStyle::NoTitlebar)) {
            buffer->AddQuad(Wnd->GetTitleBarRect(), border_color, 0);

            {
                float x = (Wnd->ClientArea.left + 4.0f);
                float y = Wnd->ClientArea.top - Wnd->TitlebarHeight;

                buffer->PushClipRect(Wnd->GetTitleBarRect());
                buffer->AddText(Wnd->Name, sf::Vector2f(x, y), sf::Color::White, 13, Font);
                buffer->PopClipRect();
            }

            if(style & WindowStyle::MinimizeButton)
            {
                float padding = 2.0f;
                float size = Wnd->TitlebarHeight - padding * 2;
                float x = Wnd->ClientArea.width - size;

                if (Button(x, -Wnd->TitlebarHeight + padding, size, size, "x"))
                {
                    Wnd->Closed = !Wnd->Closed;
                }
                x -= size;
                
                if (Button(x, -Wnd->TitlebarHeight + padding, size, size, "-"))
                {
                    Wnd->Minimized = !Wnd->Minimized;
                }
                x -= size;
            }

            // NOTE The actual drag is handled BEFORE drawing the titlebar.  
            ButtonBehaviour(Wnd->Hash, Wnd->GetTitleBarRect(), 0, 0, 0);
        }
    }

    if (Wnd->Minimized)
    {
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
    }
    else {
        Wnd->ScrollSize = 0.0f;
    }

    {
        Rect r = Wnd->ClientArea;
        r.h -= Wnd->ScrollSize;

        buffer->PushClipRect(r.GetRectangle());
    }

    return true;
}

void UserInterface::EndWindow() {
    assert(Wnd);

    CmdBuffer.PopClipRect();
    DeinitializeWindow();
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
        //Image(view->Position, 0, sf::Color::Magenta);
    }

    ViewStackIndex++;
}

void UserInterface::EndView(void) {
    assert(Wnd);
    assert(ViewStackIndex > 0);
    View *view = ViewStack + --ViewStackIndex;
    if(view->Clip) {
        CmdBuffer.PopClipRect();
    }
}

sf::Vector2f UserInterface::GetWindowSize() {
    assert(Wnd);
    sf::Vector2f result(Wnd->ClientArea.width,
        Wnd->ClientArea.height);
    return result;
}

sf::FloatRect UserInterface::GetWindowRect(void)
{
    assert(Wnd);
    sf::FloatRect result(Wnd->ClientArea);
    return result;
}

WindowIterator UserInterface::GetWindowList(void)
{
    WindowIterator result = {};
    result.windows = WindowList;
    result.count = WindowCount;
    return result;
}

void UserInterface::Text(sf::FloatRect position, const char* text) {
    assert(Wnd);

    Window *window = Wnd;
    position = window->ClientToScreen(position);

    CommandBuffer *buffer = &CmdBuffer;
    buffer->AddText(text, sf::Vector2f(position.left, position.top), sf::Color::White, CharacterSize, Font);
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

bool UserInterface::Button(float x, float y, float width, float height, const char* label, const sf::Texture *texture) {
    sf::FloatRect position = GetItemPosition(sf::FloatRect(x, y, width, height)).GetRectangle();

    int32_t result = 0;

    int32_t hovered = 0, pressed = 0;
    ButtonBehaviour(GetHash(label), position, &hovered, &pressed, &result);
    
    sf::Color color = texture ? sf::Color::White : sf::Color(45, 45, 45);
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

float UserInterface::ScrollbarH(sf::FloatRect position, const char* name, float content_size, float view_size, float value) {
    assert(Wnd);
    Window *window = Wnd;
    position = window->ClientToScreen(position);

    sf::Color thumb_color = sf::Color(104, 104, 104);
    sf::FloatRect thumb_rect = position;
    if (content_size > view_size)
    {
        thumb_rect.width *= (1.0f - ((content_size - view_size) / view_size));
        thumb_rect.width = fmaxf(thumb_rect.width, 20.0f);
    }

    float scroll_area = position.width - thumb_rect.width;
    thumb_rect.left += scroll_area * value;

    int32_t pressed = 0;
    ButtonBehaviour(GetHash(name), thumb_rect, 0, &pressed, 0);
    if (pressed) {
        thumb_color = sf::Color(239, 235, 239);

        sf::Vector2f relative = CursorPosition - RectPos(position);
        value = (relative.x - CursorOffset.x) / scroll_area;

        // clamp
        value = value < 0.0f ? 0.0f : value > 1.0f ? 1.0f : value;
    }

    CommandBuffer *buffer = &CmdBuffer;
    buffer->AddQuad(position, sf::Color(62, 62, 62), 0);
    buffer->AddQuad(thumb_rect, thumb_color, 0);

    return content_size <= view_size ? 0.0f : value;
}

int32_t UserInterface::InputField(float x, float y, float width, float height, const char* name, size_t length, char* buffer)
{
    int32_t result = 0;

    assert(Wnd);
    sf::FloatRect position = Wnd->ClientToScreen(sf::FloatRect(x, y, width, height));

    sf::Color color = sf::Color(64, 64, 64);
    Hash hash = GetHash(name);
    if (ActiveEditBox == hash)
    {
        color = sf::Color(100, 100, 100);
        if (!position.contains(CursorPosition) && MouseButtonPressed[0])
        {
            ActiveEditBox = 0;
        }

        if (CharCount > 0)
        {
            for (int32_t index = 0; index < CharCount; index++)
            {
                uint32_t ch = CharBuffer[index];
                if (Caret >= 0 && Caret < length)
                {
                    if (ch == 8) // backspace
                    {
                        buffer[Caret--] = 0;
                    }
                    else
                    {
                        buffer[Caret++] = ch;
                    }
                }
            }
        }

        if (PressedKey == sf::Keyboard::Enter)
        {
            result = 1;
            Caret = 1;
#if 0
            ActiveEditBox = 0;
#endif
        }
    }
    else if(ActiveEditBox == 0)
    {
        if (MouseButtonPressed[0] && position.contains(CursorPosition))
        {
            ActiveEditBox = hash;
            Caret = strlen(buffer);
        }
    }

    CmdBuffer.AddQuad(position, color, 0);
    CmdBuffer.AddText(buffer, sf::Vector2f(position.left + 5.0f, position.top), sf::Color::White, 13, Font);

    return result;
}

void UserInterface::Tooltip(const char* text) {
    if (IsHovered()) {
        Rect rect = sf::FloatRect(CursorPosition, GetTextSize(text));
        rect.SetPosition(rect.GetPosition() + sf::Vector2f(0.0f, -15.0f));
        rect.x = fminf(TargetSize.x - rect.w, rect.x);

        sf::FloatRect quadRect = rect.GetRectangle();
        quadRect.left -= 5;
        quadRect.top -= 5;
        quadRect.width += 10;
        quadRect.height += 10;

        FrontBuffer.AddQuad(quadRect, sf::Color::Black, 0);
        FrontBuffer.AddText(text, rect.GetPosition(), sf::Color::White, 13, Font);
    }
}

void UserInterface::PushID(const char* str) {
    assert(HashStackIndex < HashStackSize);
    HashStack[HashStackIndex++] = GetHash(str);
}

void UserInterface::PopID() {
    assert(HashStackIndex > 0);
    HashStackIndex--;
}

int32_t UserInterface::ShouldDiscardMouseInput() {
    int32_t result = HoveredWindowID != 0;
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

sf::Vector2f UserInterface::GetTextSize(const char* string) {
    sf::Text text;
    text.setString(string);
    text.setCharacterSize(CharacterSize);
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
    state->new_usertype<UserInterface>(
        "UserInterface", sol::constructors<>(),
        "Button", &UserInterface::Button,
        "Image", &UserInterface::Image,
        "Text", &UserInterface::Text);
}