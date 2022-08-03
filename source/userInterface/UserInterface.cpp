#include "UserInterface.h"

using namespace Interface;

#include <math.h>
#include <string.h>
#include <assert.h>

#include <stdarg.h>

static constexpr char* ResizeHandleName = "@ResizeHandle";

static const sf::Color WindowBackgroundColor(32, 32, 32);
static const sf::Color WindowOutLineColor(25, 25, 25);

sf::Vector2f Max(sf::Vector2f A, sf::Vector2f B)
{
    sf::Vector2f result(
        fmaxf(A.x, B.x),
        fmaxf(A.y, B.y));
    return result;
}

UserInterface::UserInterface() {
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

    IsMouseAbovePopUp = 0;
    if (ActiveComboBox != 0)
    {
        IsMouseAbovePopUp = ComboBoxPopUp.contains(CursorPosition);
        ActiveComboBox  = 0;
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
    result->Cursor.LineHeight = 20.0f;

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
        (HoveredWindowID == Wnd->ID) && (!IsMouseAbovePopUp) &&
        (Hovered == 0);
    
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

Window* UserInterface::FindOrCreateWindow(const char* name, sf::FloatRect bb, sf::Keyboard::Key hotkey, int32_t style)
{
    Window* result = FindWindow(name);
    if (!result)
    {
        result = CreateWindow(bb, name, hotkey);
        if (style & WindowStyle::HideOnCreation)
        {
            result->Closed = true;
        }
    }
    return result;
}

static sf::Vector2f GetPosition(sf::FloatRect FloatRect)
{
    sf::Vector2f result(FloatRect.left, FloatRect.top);
    return result;
}

int32_t UserInterface::PushTitleBarButton(const char* label, float* x, float width)
{
    int32_t result = 0;

    sf::FloatRect bb = Wnd->ClientArea;
    bb.width = width;

    bb.height = Wnd->TitlebarHeight;
    bb.left += *x;

    Hash ID = GetHash(label);
    sf::Color color = sf::Color::Blue;
    ButtonBehaviour(ID, bb, NULL, NULL, &result);
    if (Hovered == ID)
    {
        color = sf::Color::Green;
    }
    if (Focus == ID)
    {
        color = sf::Color::Magenta;
    }
    CmdBuffer.AddQuad(bb, color, 0);
    CmdBuffer.AddText(label, sf::Vector2f(bb.left, bb.top), sf::Color::White, 13, Font);
    *x -= bb.width;
    return result;
}

void UserInterface::RenderTitleBar(sf::Color color)
{
    sf::FloatRect title_bar_bb = Wnd->GetTitleBarRect();
    Wnd->Cursor.Position.y = title_bar_bb.height;

    CmdBuffer.AddQuad(title_bar_bb, color, 0);
    CmdBuffer.AddText(Wnd->Name, GetPosition(title_bar_bb), sf::Color::White, 13, Font);
    
    if ((Wnd->Flags && WindowStyle::TitleBarButtons))
    {
        float width = Wnd->TitlebarHeight;
        float x = Wnd->ClientArea.width - width;
        if (PushTitleBarButton("x", &x, width))
        {
            Wnd->Closed = true;
        }
        if (PushTitleBarButton("-", &x, width))
        {
            Wnd->Minimized = (int32_t)((bool)!Wnd->Minimized);
        }
    }
    
    // @NOTE Drag
    ButtonBehaviour(Wnd->Hash, title_bar_bb, NULL, NULL, NULL);
    if ((Focus == Wnd->Hash))
    {
        Wnd->SetPosition(CursorPosition - CursorOffset);
    }
    //
}

void UserInterface::UpdateFocus(void)
{
    if (MouseButtonPressed[0] && (HoveredWindowID == Wnd->ID))
    {
        FocusWindow(Wnd);
    }
}

int32_t UserInterface::BeginWindow(const char* name, sf::FloatRect bb, int32_t style, sf::Keyboard::Key hotkey)
{
    int32_t result = 0;
    assert(WindowStackSize > 0);
    Window* window = FindOrCreateWindow(name, bb, hotkey, style);
    window->Flags = style;
    if (!window->Closed)
    {
        result = true;
        Wnd = window;

        Wnd->LastFrameActive = FrameCount;
        Wnd->FirstCommand = CmdBuffer.End(); // @TODO this way of sorting render commands won't work in case of calling BeginWindow multiple times per frame. they should be stored in some kind of array instead.
        Wnd->Cursor.Position = {};
        Wnd->At = {};

        PushID(Wnd->Name);
        CmdBuffer.PushClipRect(Wnd->ClientArea);

        if (!(style & WindowStyle::Modal)) // @NOTE "static" window
        {
            Wnd->ClientArea = bb;
            if (!(style & WindowStyle::Transparent))
            {
                CmdBuffer.AddQuad(Wnd->ClientArea, WindowBackgroundColor, 0);
            }
        }
        else
        if ((style & WindowStyle::Modal))
        {
            UpdateFocus();

            sf::Color out_line_color = (Focus != Wnd->Hash) ? WindowOutLineColor : sf::Color(255, 0, 0);
            if (Wnd->Minimized)
            {
                RenderTitleBar(out_line_color);
                EndWindow();
                result = 0;
            }
            else
            {
                CmdBuffer.PopClipRect();
                CmdBuffer.AddQuad(StretchRect(Wnd->ClientArea, 2.0f), out_line_color, 0);
                CmdBuffer.PushClipRect(Wnd->ClientArea);

                CmdBuffer.AddQuad(Wnd->ClientArea, WindowBackgroundColor, 0);

                if (!(style & WindowStyle::NoTitlebar))
                {
                    RenderTitleBar(out_line_color);
                }

                // @NOTE Resize
                if (Wnd->Flags & WindowStyle::Resizable)
                {
                    const Hash ID = GetHash(ResizeHandleName);
                    sf::FloatRect bb = Wnd->GetResizeHandleBounds();
                    ButtonBehaviour(ID, bb);
                    if (Focus == ID)
                    {
                        const sf::Vector2f MinSize(100.0f, 100.0f);
                        Wnd->SetSize(Max(MinSize, ((sf::Vector2f(CursorPosition.x + (bb.width / 2.0f),
                            CursorPosition.y - (bb.height / 2.0f))) - Wnd->GetPosition())));
                    }
                }
                //
            }
        } // if ((style & WindowStyle::Modal)
    }

    return result;
}

#if 0
int32_t UserInterface::BeginWindow(const char *name, sf::FloatRect rect, int32_t style, sf::Keyboard::Key key) {
    //assert(!Wnd);
    assert(WindowStackSize > 0);
    // NOTE Early out and initialization stuff.
    Wnd = FindWindow(name);
    if (!Wnd) {
        Wnd = CreateWindow(rect, name, key);
        if ((style & WindowStyle::HideOnCreation)) // close modal windows by default
        {
            Wnd->Closed = 1;
        }
    }

    Wnd->Flags = style;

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

    CommandBuffer *buffer = &CmdBuffer;
    sf::Color border_color = sf::Color(64, 64, 64);

    if (style & WindowStyle::Transparent) {
        Wnd->ClientArea = rect;
        goto end;
    }

    // NOTE Titlebar and focus is handled here    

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
                // zero-out scroll offset and restore it after drawing the buttons
                // so that they don't move along with the scrollbar

                sf::Vector2f scroll_offset = Wnd->ScrollOffset;
                Wnd->ScrollOffset = sf::Vector2f(0.0f, 0.0f);

                // draw close and minimize buttons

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

                Wnd->ScrollOffset = scroll_offset;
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
    if (!(style & WindowStyle::NoTitlebar))
    {
        buffer->AddQuad(StretchRect(Wnd->ClientArea, 2.0f), border_color, 0);
    }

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
    }.x -
    else {
        Wnd->ScrollSize = 0.0f;
    }

end:
    {
        Rect r = Wnd->ClientArea;
        r.h -= Wnd->ScrollSize;
        buffer->PushClipRect(r.GetRectangle());
    }

    Wnd->Cursor.Position = {};

    return true;
}
#endif

void UserInterface::EndWindow() {
    assert(Wnd);

    if ((!Wnd->Minimized) && (Wnd->Flags & WindowStyle::Resizable))
    {
        const Hash ID = GetHash(ResizeHandleName);
        sf::Color color = sf::Color(55, 55, 55);
        if (Hovered == ID)
        {
            color = sf::Color(80, 80, 80);
        }
        if ((Focus == ID))
        {
            color = sf::Color::Red;
        }
        CmdBuffer.AddQuad(Wnd->GetResizeHandleBounds(), color, ResizeHandleTexture);

    }

    CmdBuffer.PopClipRect();
    DeinitializeWindow();
}

int32_t UserInterface::BeginTooltip()
{
    int32_t result = 0;
    
    if (IsHovered())
    {
        Window* prev_window = Wnd;

        sf::Vector2f size = sf::Vector2f(450.0f, 120.0f);
        sf::Vector2f position = CursorPosition;
        position.y -= size.y;

        result = BeginWindow("##Tooltip", sf::FloatRect(position, size),
            WindowStyle::NoTitlebar);
        if (result)
        {
            FocusWindow(Wnd);

            assert(WindowStackIndex < WindowStackSize);
            WindowStack[WindowStackIndex++] = prev_window;

            Image(sf::FloatRect(sf::Vector2f(0.0f, 0.0f), size), 0, sf::Color(5, 5, 5));
        }
    }
    return result;
}

void UserInterface::EndTooltip()
{
    EndWindow();
    assert(WindowStackIndex > 0);
    Wnd = WindowStack[--WindowStackIndex];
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
    assert(Wnd->ViewStackIndex < Wnd->ViewStackSize);
    View *view = Wnd->ViewStack + Wnd->ViewStackIndex;
    view->Position = sf::FloatRect(x, y, width, height);
    view->Scroll = scroll;
    if (width > 0.0f && height > 0.0f) {
        view->Clip = 1;
        CmdBuffer.PushClipRect(GetItemPosition(view->Position).GetRectangle());

        //TODO: Only for debug purposes
        Image(view->Position, 0, sf::Color(32, 32, 32, 128));
    }

    Wnd->ViewStackIndex++;
}

void UserInterface::EndView() {
    assert(Wnd);
    assert(Wnd->ViewStackIndex > 0);
    View *view = Wnd->ViewStack + --Wnd->ViewStackIndex;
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

void UserInterface::TextColor(sf::FloatRect position, const char* text, sf::Color color)
{
    assert(Wnd);

    Window* window = Wnd;
    position = window->ClientToScreen(position);

    float charSize = position.width != 0 ? position.width : CharacterSize;

    CommandBuffer* buffer = &CmdBuffer;
    buffer->AddText(text, sf::Vector2f(position.left, position.top), color, charSize, Font);
}

void UserInterface::Text(sf::FloatRect position, const char* text) {
    TextColor(position, text, sf::Color::White);
}

void UserInterface::TextFontSize(float x, float y, const char* text, int32_t pixel_height, sf::Color color)
{
    int32_t prev_char_size = CharacterSize;
    CharacterSize = pixel_height;
    TextColor(sf::FloatRect(x, y, 0.0f, 0.0f), text, color);
    CharacterSize = prev_char_size;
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

bool UserInterface::Button(float x, float y, float width, float height, const char* label, const sf::Texture *texture, sf::Color color) {
    sf::FloatRect position = GetItemPosition(sf::FloatRect(x, y, width, height)).GetRectangle();

    int32_t result = 0;

    int32_t hovered = 0, pressed = 0;
    ButtonBehaviour(GetHash(label), position, &hovered, &pressed, &result);
    
    color = texture ? sf::Color::White : color;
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

// TODO multi-line support

static sf::Vector2f FindCaretPosition(const sf::Font *font, unsigned char char_size, const char *buffer, int32_t length, int32_t caret)
{
    assert(font);
    sf::Vector2f result;
    const char *at = buffer;
    for(int32_t index = 0; index < caret && index < length && *at; index++)
    {
        char ch = *at++;
        sf::Glyph glyph = font->getGlyph((sf::Uint32)ch, char_size, false);
        result.x += glyph.advance;
    }

    return result;
}

static int32_t PickCaret(const sf::Font* font, unsigned char char_size, const char* buffer, int32_t length, sf::Vector2f position)
{
    int32_t result = 0;
    float x = 0.0f;
    const char *at = buffer;
    while (*at)
    {
        char ch = *at++;
        sf::Glyph glyph = font->getGlyph((sf::Uint32)ch, char_size, false);
        if(position.x<x+glyph.bounds.width)
        {
            if(position.x - x > glyph.bounds.width / 2.0f)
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

void UserInterface::ValidateCaretPosition()
{
    assert(0);
}

int32_t UserInterface::InputField(float x, float y, float width, float height, const char* name, std::string& buffer)
{
    assert(0); // NOT IMPLEMENTEDs

    assert(Wnd);
    int32_t result = 0;
    return result;
}

void UserInterface::RemoveChars(char *buffer, int32_t length)
{
    int32_t min = std::min<int32_t>(Caret, CaretEnd);
    int32_t max = std::max<int32_t>(Caret, CaretEnd);

    size_t len = strlen(buffer + CaretEnd);
    memmove(buffer + min, buffer + max, len);
#if 0
    strset(buffer + min + len, 0);
#else
    for (int32_t index = min + len; index < length; index++)
    {
        buffer[index] = '\0';
    }
#endif
    CaretEnd = Caret = min;
}

void UserInterface::ProgressBar(float x, float y, float width, float height, float t, sf::Color color)
{
    Image(sf::FloatRect(x, y, width, height), 0, sf::Color::Black);
    Image(sf::FloatRect(x, y, width * t, height), 0, color);
}

void UserInterface::Checkbox(const char* text, float x, float y, float width, int32_t* value)
{
    {
        PushID(text);
        if (Button(x, y, width * 0.8f, width * 0.8f, "", 0, *value ? sf::Color(91, 37, 151) : sf::Color(45, 45, 45)))
        {
            *value = !*value;
        }

        Text(sf::FloatRect(x + width + 5, y, 0, 0), text);
        PopID();
    }
}

void UserInterface::ValueI32(float x, float y, float width, float height, int32_t* value, const char* name)
{
    Hash hash = GetHash(value, sizeof(*value));
    sf::FloatRect bb(x, y, width, height);
    bb = GetItemPosition(bb).GetRectangle();

    ButtonBehaviour(hash, bb, 0, 0, 0);
}

int32_t UserInterface::InputFieldC(float x, float y, float width, float height, const char* name, size_t length, char* buffer, int32_t flags)
{
    // TODO unicode
    int32_t result = 0;

    assert(Wnd);
    sf::FloatRect position = Wnd->ClientToScreen(sf::FloatRect(x, y, width, height));
    int32_t char_size = 13;
    float text_x = position.left + 5.0f;

    sf::Vector2f cursor_rel = CursorPosition;
    cursor_rel -= sf::Vector2f(text_x, position.top);

    sf::Color color = sf::Color(64, 64, 64);
    Hash hash = GetHash(name);
    if (ActiveEditBox == hash)
    {
        color = sf::Color(100, 100, 100);
        if (MouseButtonPressed[0])
        {
            if (position.contains(CursorPosition))
            {
                Caret = CaretEnd = PickCaret(Font, char_size, buffer, length, cursor_rel);
            }
            else
            {
                ActiveEditBox = 0;
            }
        }

        if (MouseButtonDown[0])
        {
            CaretEnd = PickCaret(Font, char_size, buffer, length, cursor_rel);
        }

        // TODO Make sure caret doesn't overflow the buffer

        // Insert
        if (CharCount > 0)
        {
            for (int32_t index = 0; index < CharCount; index++)
            {
                uint32_t ch = CharBuffer[index];
                if (Caret >= 0 && Caret < length)
                {
                    if (isalnum(ch) || ispunct(ch) || iswspace(ch))
                    {
                        if (Caret != CaretEnd)
                        {
                            RemoveChars(buffer, length);
                        }

                        // Insert character
                        memmove(buffer + Caret + 1, buffer + Caret, strlen(buffer + Caret));
                        buffer[Caret++] = ch;
                        CaretEnd = Caret;
                    }
                }
            }
        }

        // Remove
        if(PressedKey == sf::Keyboard::BackSpace && Caret > 0)
        {
#if 0
            RemoveChars(buffer);
#else
            if(Caret == CaretEnd)
            {
                CaretEnd = --Caret;
                memmove(buffer + Caret, buffer + Caret + 1, strlen(buffer + Caret + 1));
                buffer[strlen(buffer)-1] = '\0';
            }
            else
            {
                RemoveChars(buffer, length);
            }
#endif
        }

        // Navigation
        if(PressedKey == sf::Keyboard::Left)
        {
            CaretEnd = --Caret;
        }
        if(PressedKey == sf::Keyboard::Right)
        {
            CaretEnd = ++Caret;
        }
        if (PressedKey == sf::Keyboard::End)
        {
            CaretEnd = Caret = strlen(buffer);
        }
        if (PressedKey == sf::Keyboard::Home)
        {
            CaretEnd = Caret = 0;
        }
        
        // Copy/Paste
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl))
        {
            if (PressedKey == sf::Keyboard::C)
            {

            }
        }

        // Clamp
        size_t str_length = strlen(buffer);
        Caret = Caret < 0 ? 0 : Caret > str_length ? str_length : Caret;

        if (PressedKey == sf::Keyboard::Return)
        {
            result = 1;
            Caret = 1;
#if 0
            ActiveEditBox = 0;
#endif
        }
    }
    else
    {
        //TODO CanBeHovered()
        if (HoveredWindowID == Wnd->ID && MouseButtonPressed[0] && position.contains(CursorPosition))
        {
            ActiveEditBox = hash;
            Caret = CaretEnd = PickCaret(Font, char_size, buffer, length, cursor_rel);
        }
    }

    CmdBuffer.AddQuad(position, color, 0);
    CmdBuffer.PushClipRect(position);
    
    // Caret
    if(ActiveEditBox == hash)
    {
        // TODO
        
        static float t = 0.0f;
        t += 0.04f;
        if(t>2)
        {
            t = 00.f;
        }
        int32_t draw_caret = t < 1.0f;

        if(Caret == CaretEnd)
        {
            if(draw_caret)
            {
                sf::Vector2f caret_position = FindCaretPosition(Font, char_size, buffer, length, Caret);
                float x = position.left + caret_position.x + 5.0f;
                CmdBuffer.AddQuad(sf::FloatRect(sf::Vector2f(x, position.top + 1.0f), sf::Vector2f(1.0f, height - 2.0f)), sf::Color::Black, 0);
            }
        }
        else
        {
            int32_t min = std::min<int32_t>(Caret, CaretEnd);
            int32_t max = std::max<int32_t>(Caret, CaretEnd);

            sf::Vector2f pos = FindCaretPosition(Font, char_size, buffer, length, min);
            float width = FindCaretPosition(Font, char_size, buffer, length, max).x - pos.x;
            float x = position.left + pos.x + 5.0f;

            CmdBuffer.AddQuad(sf::FloatRect(sf::Vector2f(x, position.top), sf::Vector2f(width, height)), sf::Color(0, 122, 204), 0);
            //sf::Vector2f size = pos - FindCaretPosition(Font, char_size, buffer, length, max);

        }
    }

    CmdBuffer.AddText(buffer, sf::Vector2f(text_x, position.top), sf::Color::White, char_size, Font);
    CmdBuffer.PopClipRect();

    return result;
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

int32_t UserInterface::ComboBox(float x, float y, float width, float height, const char* name, const char** fields, int32_t count, int32_t index)
{
    assert(Wnd);
    int32_t result = index;

    Hash hash = GetHash(name);
    sf::FloatRect r = GetItemPosition(sf::FloatRect(x, y, width, height)).GetRectangle();
    float text_padding = 5.0f;

    int32_t clear_focus = 0;

    sf::Color color = sf::Color(51, 51, 55);
    sf::Color border_color = sf::Color(67, 67, 70);
    if (Focus == hash)
    {
        border_color = sf::Color(0, 122, 204);
        if (MouseButtonPressed[0])
        {
            if(!ComboBoxPopUp.contains(CursorPosition))
            {
                clear_focus = true;
            }
        }

        {
            float field_y = y + height;
            sf::FloatRect rect = r;
            rect.height = height * (float)count;
            rect.width *= 1.25f;
            rect.left += 2.0f;
            rect.top += height;
            
            ComboBoxPopUp = rect;
            // TODO CommandBuffer::OutlineRect
            FrontBuffer.AddQuad(rect, sf::Color(49, 49, 49), 0);
            FrontBuffer.AddQuad(ShrinkRect(rect, 1.0f), sf::Color(27, 27, 27), 0);
            
            rect.height = height;
            
            for (int32_t index = 0; index < count; index++)
            {
                if (rect.contains(CursorPosition))
                {
                    FrontBuffer.AddQuad(rect, sf::Color(63, 63, 70), 0);
                    if (MouseButtonReleased[0])
                    {
                        Focus = 0;
                        result = index;
                    }
                }
                FrontBuffer.AddText(fields[index], sf::Vector2f(rect.left + text_padding, rect.top), sf::Color::White, 13, Font);
                rect.top += height;
            }
            
            ActiveComboBox = hash;
        }
    }
    
    {
        PushID("_ComboBox");
        int32_t pressed = 0;
        int32_t hovered = 0;
        ButtonBehaviour(GetHash(name), r, &hovered, 0, &pressed);
        Tooltip(name);
        if (hovered)
        {
            color = sf::Color(63, 63, 70);
        }
        if (pressed)
        {
            Focus = hash;
        }
        PopID();
    }

    // TODO CommandBuffer::OutlineRect
    CmdBuffer.AddQuad(r, border_color, 0);
    CmdBuffer.AddQuad(ShrinkRect(r, 1.0f), color, 0);
    
    CmdBuffer.AddText(fields[index], sf::Vector2f(r.left + text_padding, r.top), sf::Color::White, 13, Font);

    if (clear_focus)
    {
        Focus = 0;
    }

    return result;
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
    r.y += Wnd->TitlebarHeight;
    r.SetPosition(r.GetPosition() - Wnd->ScrollOffset);

    if(Wnd->ViewStackIndex > 0)
    {
        View *view = &Wnd->ViewStack[Wnd->ViewStackIndex - 1];
        r.x += view->Position.left;
        r.y += view->Position.top;
    }

    return r;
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
    r.w = r.h = Wnd->ClientArea.height - Wnd->ScrollSize;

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
        "Text", &UserInterface::Text,
        "TextColor", &UserInterface::TextColor,
        //"InputField", &UserInterface::InputField //compilation error
        "InputFieldC", &UserInterface::InputFieldC
   );
}

void AutoLayoutCursor::Advance(float x, float y)
{
    float spacing = 4.0f;

    switch (Mode)
    {
    case AutoLayoutMode_Vertical:
    {
        Position.y += y;
    } break;
    case AutoLayoutMode_Horizontal:
    {
        Position.x += x + spacing;
    } break;
    }

}

int32_t UserInterface::_Auto_Button(const char *label)
{
    AutoLayoutCursor* cursor = &Wnd->Cursor;

    float width = 150.0f;
    float height = cursor->LineHeight;

    int32_t result = Button(cursor->Position.x, cursor->Position.y,
        width, height, label);

    cursor->Advance(width, height);

    return result;
}

void UserInterface::_Auto_Text(const char* text)
{
    AutoLayoutCursor* cursor = &Wnd->Cursor;

    Text(sf::FloatRect(cursor->Position.x, cursor->Position.y,
        0.0f, 0.0f), text);

    sf::Vector2f size = GetTextSize(text);
    cursor->Advance(size.x, size.y);
}

void UserInterface::_Auto_Check_Box(const char* label, bool* value)
{
    AutoLayoutCursor* cursor = &Wnd->Cursor;

    sf::FloatRect bb(cursor->Position,
        sf::Vector2f(cursor->LineHeight, cursor->LineHeight));

    int32_t value_int32 = (int32_t)*value;
    Checkbox(label, bb.left, bb.top, bb.width, &value_int32);
    *value = (bool)value_int32;
    bb.width += GetTextSize(label).x + 20.0f;

    cursor->Advance(bb.width, bb.height);
}

void UserInterface::_Auto_ScrollBarH(const char* label, float* value)
{
    AutoLayoutCursor* cursor = &Wnd->Cursor;

    sf::FloatRect bb(cursor->Position,
        sf::Vector2f(200.0f, cursor->LineHeight));

    *value = ScrollbarH(bb, label, 1.0f, 0.1f, *value);
    Text(sf::FloatRect(bb.left, bb.top, 0.0f, 0.0f), label);

    cursor->Advance(bb.width, bb.height);
}

void UserInterface::BeginLine(void)
{
    AutoLayoutCursor* cursor = &Wnd->Cursor;
    assert(cursor->Mode == AutoLayoutMode_Vertical);
    cursor->Mode = AutoLayoutMode_Horizontal;
}

void UserInterface::EndLine(void)
{
    AutoLayoutCursor* cursor = &Wnd->Cursor;
    assert(cursor->Mode == AutoLayoutMode_Horizontal);
    cursor->Mode = AutoLayoutMode_Vertical;
    cursor->Position.y += cursor->LineHeight;
    cursor->Position.x = 0.0f;
}