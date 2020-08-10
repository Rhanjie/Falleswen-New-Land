#include "UserInterface.h"

using namespace Interface;

#include <string.h>
#include <assert.h>

#include "Rect.cpp"

UserInterface::UserInterface(const sf::Font& font)
{
    Initialize();
    DefaultFont = &font;
}

UserInterface::~UserInterface(void)
{
    Free();
}

void UserInterface::Initialize(void)
{
    memset(this, 0, sizeof(UserInterface));
    NextWindowID = 1;
}

void UserInterface::Free(void)
{
    for (int32_t index = 0; index < WindowCount; index++)
    {
        Window *window = WindowList + index;
        window->CmdBuffer.Destroy();
    }
}

void UserInterface::DispatchEvent(const sf::Event& event)
{
    switch (event.type)
    {
        case sf::Event::MouseMoved:
        {
            CursorPosition = sf::Vector2f((float)event.mouseMove.x, (float)event.mouseMove.y);
        } break;

        case sf::Event::MouseButtonPressed:
        case sf::Event::MouseButtonReleased:
        {
            int32_t button = event.mouseButton.button;
            if (button < 2)
            {
                MouseButtonDown[button] = event.type == sf::Event::MouseButtonPressed;
                if (event.type == sf::Event::MouseButtonPressed)
                {
                    MouseButtonPressed[button] = true;
                }
            }
        } break;
    }
}

int32_t UserInterface::FindHoveredWindowID(void)
{
    int32_t result = 0;
    for(int32_t index = WindowCount - 1; index >= 0; index--)
    {
        SortBufferEntry *entry = SortBuffer + index;
        if(entry->Wnd->GetFullBounds().contains(CursorPosition))
        {
            result = entry->Wnd->ID;
            break;
        }
    }

    return result;
}

void UserInterface::Update(void)
{
    HoveredWindowID = FindHoveredWindowID();
}

void UserInterface::Draw(sf::RenderTarget& target)
{
    for (int32_t index = 0; index < WindowCount; index++)
    {
        SortBufferEntry *entry = SortBuffer + index;
        entry->Wnd->CmdBuffer.Draw(target);
    }

    EndFrame();
}

void UserInterface::EndFrame(void)
{
    for(int32_t index = 0; index < MouseButtonCount; index++)
    {
        MouseButtonPressed[index] = 0;
    }

    assert(HashStackIndex == 0);
}

#include "MurmurHash3.h"
Hash UserInterface::GetHash(const char* key)
{
    return GetHash(key, strlen(key));
}

Hash UserInterface::GetHash(const void* data, size_t length)
{
    Hash result = 0;
    MurmurHash3_x86_32(data, length,
        HashStackIndex > 0 ? HashStack[HashStackIndex - 1] : 0, &result);

    return result;
}

Window *UserInterface::CreateWindow(sf::FloatRect position, const char *name)
{
    assert(WindowCount < MaxWindowCount);
    Window *result = WindowList + WindowCount++;
    result->Name = name;
    result->CmdBuffer.Create();
    result->OutlineThickness = 2.0f;
    result->TitlebarHeight = 18.0f;
    result->ClientArea = position;
    result->ID = NextWindowID++;
    result->SetPosition(sf::Vector2f(position.left, position.top));

    SortBuffer[WindowCount - 1].Wnd = result;

    return result;
}

void UserInterface::FocusWindow(Window* window)
{
    if(WindowCount <= 1) { return; }
    if(SortBuffer[WindowCount - 1].Wnd == window) { return; }

    for(int32_t index = WindowCount - 2; index >= 0; index--)
    {
        SortBufferEntry *entry = SortBuffer + index;
        if (entry->Wnd == window)
        {
            memmove(&SortBuffer[index], &SortBuffer[index + 1], (WindowCount - index - 1) * sizeof(SortBufferEntry));
            SortBuffer[WindowCount - 1].Wnd = window;

            break;
        }
    }

    printf("FocusWindow(%s)\n", window->Name);
}

Window* UserInterface::FindWindow(const char* name)
{
    Window *result = 0;
    for(int32_t index = 0; index < WindowCount; index++)
    {
        Window *window = WindowList + index;
        if(strcmp(window->Name, name) == 0)
        {
            result = window;
            break;
        }
    }

    return result;
}

void UserInterface::ButtonBehaviour(Hash hash, sf::FloatRect bounds, int32_t *hovered, int32_t *pressed, int32_t *released)
{
    assert(CurrentWindow);

    int32_t can_be_hovered =
        HoveredWindowID == CurrentWindow->ID;

    if (Focus == hash)
    {
        if(pressed) { *pressed = true; }

        if (!MouseButtonDown[0])
        {
            Focus = 0;
            if (bounds.contains(CursorPosition))
            {
                if(released) { *released = true; }
            }
        }
    }
    else
    if (Focus == 0 && can_be_hovered)
    {
        if (bounds.contains(CursorPosition))
        {
            if(hovered) { *hovered = true; }
            if (MouseButtonPressed[0])
            {               
                Focus = hash;

                CursorOffset = (CursorPosition - sf::Vector2f(bounds.left, bounds.top));
            }
        }
    }
}

int32_t UserInterface::BeginWindow(const char *name, sf::FloatRect rect)
{
    int32_t result = 0;

    assert(!CurrentWindow);
    CurrentWindow = FindWindow(name);
    if (!CurrentWindow)
    {
        CurrentWindow = CreateWindow(rect, name);
    }

    // Focus
    {
        if (MouseButtonPressed[0])
        {
            int32_t can_be_hovered = (HoveredWindowID == 0 ||
                HoveredWindowID == CurrentWindow->ID);

            if (CurrentWindow->GetFullBounds().contains(CursorPosition) && can_be_hovered)
            {
                FocusWindow(CurrentWindow);
            }
        }
    }

    int32_t title_bar_pressed = 0;

    {      
        ButtonBehaviour(GetHash(CurrentWindow->Name), CurrentWindow->GetTitleBarRect(),
            0, &title_bar_pressed, 0);

        if (title_bar_pressed)
        {
            CurrentWindow->SetPosition(CursorPosition - CursorOffset);
        }
    }

    // Render
    CommandBuffer *buffer = &CurrentWindow->CmdBuffer;
    buffer->Flush();

    sf::Color border_color = sf::Color(0, 122, 204);
    if(title_bar_pressed) { border_color = sf::Color(129, 68, 192); }

    // Title
    {
        sf::FloatRect rect = CurrentWindow->GetTitleBarRect(); 
        buffer->AddQuad(rect, border_color, 0);

        float x = rect.left + 8.0f;
        //buffer->AddText(CurrentWindow->Name, sf::Vector2f(x, rect.top), sf::Color::White, 12, DefaultFont);
    }

    // Border
    {
        float size = 2.0f;
        sf::FloatRect rect = CurrentWindow->ClientArea;
        rect.left -= size; rect.width += size * 2.0f;
        rect.height += size;

        buffer->AddQuad(rect, border_color, 0);
    }

    buffer->AddQuad(CurrentWindow->ClientArea, sf::Color(32, 32, 32), 0);
    buffer->PushClipRect(CurrentWindow->ClientArea);

    PushID(CurrentWindow->Name);

    return true;
}

void UserInterface::EndWindow(void)
{
    assert(CurrentWindow);
    CurrentWindow->CmdBuffer.PopClipRect();
    CurrentWindow = 0;
    
    PopID();
}

sf::Vector2f UserInterface::GetWindowSize(void)
{
    assert(CurrentWindow);
    sf::Vector2f result(CurrentWindow->ClientArea.width,
        CurrentWindow->ClientArea.height);
    return result;
}

void UserInterface::Image(sf::FloatRect position, const sf::Texture* texture, sf::Color color)
{
    assert(CurrentWindow);
    
    Window *window = CurrentWindow;
    position = window->ClientToScreen(position);

    CommandBuffer *buffer = &window->CmdBuffer;
    buffer->AddQuad(position, color, texture);
}

int32_t UserInterface::Button(sf::FloatRect position, const char* label, const sf::Texture *texture)
{    
    assert(CurrentWindow);
    Window *window = CurrentWindow;
    position = window->ClientToScreen(position);

    int32_t result = 0;

    int32_t hovered = 0, pressed = 0;
    ButtonBehaviour(GetHash(label), position, &hovered, &pressed, &result);
    
    sf::Color color = texture ? sf::Color::White : sf::Color(45, 45, 45);
    if(hovered) { color = sf::Color(80, 80, 80); }
    if(pressed) { color = sf::Color(91, 37, 151); };

    CommandBuffer *buffer = &window->CmdBuffer;   
    buffer->AddQuad(position, color, texture);

    buffer->PushClipRect(position);
    buffer->AddText(label, sf::Vector2f(position.left, position.top), sf::Color::White, 12, DefaultFont);
    buffer->PopClipRect();

    return result;
}

float UserInterface::ScrollbarH(sf::FloatRect position, const char* name, float content_size, float view_size, float value)
{
    assert(CurrentWindow);
    Window *window = CurrentWindow;
    position = window->ClientToScreen(position);

    sf::Color thumb_color = sf::Color::Red;
    sf::FloatRect thumb_rect = position;
    if (content_size > view_size)
    {
        thumb_rect.width *= (1.0f - ((content_size - view_size) / view_size));
    }

    float scroll_area = position.width - thumb_rect.width;
    thumb_rect.left += scroll_area * value;

    int32_t pressed = 0;
    ButtonBehaviour(GetHash(name), thumb_rect, 0, &pressed, 0);
    if (pressed)
    {
        thumb_color = sf::Color::White;

        sf::Vector2f relative = CursorPosition - RectPos(position);
        value = (relative.x - CursorOffset.x) / scroll_area;

        // clamp
        value = value < 0.0f ? 0.0f : value > 1.0f ? 1.0f : value;

        //printf("%f\n", CursorOffset.x);
    }

    CommandBuffer *buffer = &window->CmdBuffer;
    buffer->AddQuad(position, sf::Color::Blue, 0);
    buffer->AddQuad(thumb_rect, thumb_color, 0);

    return value;
}

void UserInterface::PushID(const char* str)
{
    assert(HashStackIndex < HashStackSize);
    HashStack[HashStackIndex++] = GetHash(str);
}

void UserInterface::PopID(void)
{
    assert(HashStackIndex > 0);
    HashStackIndex--;
}

int32_t UserInterface::ShouldDiscardMouseInput()
{
    int32_t result = HoveredWindowID != 0;
    return result;
}