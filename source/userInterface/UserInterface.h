#pragma once
#include "Renderer.h"
#include "Window.h"
#include "Rect.h"

#include "sol.hpp"

namespace Interface {
    typedef int32_t Hash;

    struct SortBufferEntry {
        Window *Wnd;
    };

    struct View {
        sf::FloatRect Position;
        float Scroll;
        int32_t Clip;
    };

    struct WindowIterator
    {
        int32_t count;
        Window *windows;
    };

    // Member methods are sorted in the following way:
    // 1. Flow Control
    // 2. Hash Stack
    // 3. Window Management
    // 4. Coordinate System
    // 5. Controls
    // 6. Layouting

    class UserInterface {
    public:
        // INPUT
        sf::Vector2f CursorPosition;
        static constexpr int32_t MouseButtonCount = 2;
        int32_t MouseButtonPressed[MouseButtonCount];
        int32_t MouseButtonReleased[MouseButtonCount];
        int32_t MouseButtonDown[MouseButtonCount];
        sf::Vector2f CursorOffset;
        sf::Vector2f CursorDelta;      
        static constexpr int32_t CharBufferSize = 16;
        int32_t CharCount;
        uint32_t CharBuffer[16];
        sf::Vector2f TargetSize;

        // TEXT BOX
        int32_t Caret;
        int32_t CaretEnd;
        Hash ActiveEditBox;
        float CaretBlinkT;

        // CONTEXT MENU
        int32_t InContextMenu = 0;
        //Hash ActiveContextMenu;
        //
        //sf::Vector2f ContextMenuPos;
        //int32_t MouseAboveContextMenu;
        //
        //sf::FloatRect ContextMenuHitTestTempRect; // NOTE Pop-up rectangle obtained from the last frame. Should be clear to zero at the begining of a frame.
        //int32_t ContextWindowFrameActivated = 0;
        //
        //int32_t ContextMenuItemIndex; // NOTE index of the next item in the context menu
        //float ContextMenuY; // NOTE Y position of the next context menu item
        //

        Hash Focus;
        CommandBuffer CmdBuffer;
        CommandBuffer FrontBuffer;

        static constexpr int32_t MaxWindowCount = 32;
        int32_t WindowCount;
        Window WindowList[MaxWindowCount];
        SortBufferEntry SortBuffer[MaxWindowCount];
        int32_t NextWindowID;
        Window *Wnd; // NOTE Current window

        sf::RenderTarget *RenderTarget;
        sf::Vector2f ScreenSize;

        // FONT
        const sf::Font *Font;
        int32_t CharacterSize;

        uint64_t FrameCount;

        // STACKS
        static constexpr int32_t HashStackSize = 16;
        int32_t HashStackIndex;
        Hash HashStack[HashStackSize];

        static constexpr int32_t ViewStackSize = 1;
        int32_t ViewStackIndex;
        View ViewStack[ViewStackSize];

        uint8_t TempBuffer[0x1000]; // NOTE buffer for temporary results, big enough so that we won't overflow it

        //Window *HoveredWindow;
        int32_t HoveredWindowID;
        int32_t Hovered;
        int32_t LastFrameHovered;
        int32_t LastHash;

        int32_t FindHoveredWindowID();
        void EndFrame();

        Window *CreateWindow(sf::FloatRect position, const char *name, sf::Keyboard::Key key);
        void FocusWindow(Window *window);
        Window *FindWindow(const char *name);
        void ButtonBehaviour(Hash hash, sf::FloatRect bounds, int32_t *hovered, int32_t *pressed, int32_t *released);

        int32_t CanBeHovered(Hash hash);
        Rect GetItemPosition(Rect r);
        sf::FloatRect GetItemPosition(float x, float y, float width, float height);

        sf::Vector2f GetTextSize(const char *string, int32_t characterSize = 0);

        void DeinitializeWindow();
        void RemoveChars(char *buffer, int32_t length);
    
        sf::Keyboard::Key PressedKey;

        UserInterface();
        UserInterface(sf::RenderTarget &target, const sf::Font &font);
        ~UserInterface();

        // API
        
        // 1. FLOW CONTROL

        // Call DispatchEvent per every single received event.
        // Begin and End should be called at the begining and end of the frame.
        // All of the other functions are expected to be called in this scope.
        // Latest cursor position should be passed in the first argument.
        void DispatchEvent(const sf::Event &event);
        void Begin(sf::Vector2f cursor_pos);
        void End();
        
        // Returns true if the mouse or text input was processed internally by the library.
        int32_t ShouldDiscardMouseInput();
        int32_t ShouldDiscardTextInput();

        // 2. HASH STACK

        // In most cases hash will be derived from the "name" parameter.
        // The hashes are used to identitfy widgets across multiple frames - make sure each name will be unique.
        // Otherwise - it can cause bugs in which, for example, the user will be writing to two textboxes simultaneously.
        // If you can't guarantee each of the name will be unique (as in lists and such) - check out the PushID and PopID functions at the end of this section.
        // This applies only to interactive widgets - you can ignore it for things like images or fields.

        // The hash stack has a fixed depth - you can change it through the HashStackSize variable.
        // Things like windows will automatically push their name as a hash for you - each window can be considered as its own naming space.

        // Converts string or series of bytes to the hash used internally for the purpose of identification.
        // NOTE Results will differ in accordance to the current state of hash stack!
        Hash GetHash(const char *key);
        Hash GetHash(const void *data, size_t length);

        // Should be used in case of multiple controls with the same name present in the same window.
        // Example usage can be found at the end of the documentation.
        void PushID(const char *str);
        void PushID(void *data, size_t size);
        void PopID();

        // 3. WINDOW MANAGEMENT

        // NOTE As of now, the library expects for it to be only a one begin/end block per frame FOR each window.
        // In other words - don't call BeginWindow for the same window two times in a single frame.
        // The controls are intended to be called in the if statement created by the BeginWindow function.
        // Window styles are listed in the Window.h file.
        // The window istelf will be internally identified with the passed name - make sure it's unique.
        int32_t BeginWindow(const char *name, sf::FloatRect rect, int32_t style, sf::Keyboard::Key key = sf::Keyboard::Key::Unknown);
        void EndWindow();

        void OpenDialog(const char* name);
        void CloseDialog(const char* name);
        void ToggleWindow(const char *name);

        // 4. CONTEXT WINDOWS        
    private:
        Hash PrevFrameHoveredContextWindow = 0;
        Hash HoveredContextWindow = 0;
        Hash ActiveContextWindow = 0;
        uint64_t ContextWindowJustActivated = 0;
        sf::Vector2f ContextWindowContentSize;
        sf::Vector2f ContextWindowPos;    
    public:

        // Opens context window identified by the specified hash at the cursor position
        void OpenContextWindow(Hash hash);
        void SetContextWindowPos(sf::Vector2f position);
        int32_t BeginContextMenu(Hash hash);
        void EndContextMenu(void);
        int32_t ContextMenuItem(const char* text);
        //
        
        // Use these to obtain informations related to the currently active window.
        // Make sure you call them in an acctual window scope, it'll assert otherwise.
        sf::Vector2f GetWindowSize();
        sf::FloatRect GetWindowRect();

        // Returns count and pointer to the beginning of the window list sorted in creation order.
        // Does NOT copy any memory.
        WindowIterator GetWindowList();

        // 4. COORDINATE SYSTEMS

        // Changes coordinate system and clips controls according to the passed coordinates. 
        // NOTE It may support nesting.
        void BeginView(float x, float y, float width, float height, float scroll);
        void EndView();
        sf::FloatRect GetViewRect(void);

        // 5. CONTROLS

        // The widgets are intended to be called in a Begin/EndWindow scope.
        // Check out the beginning of 2. Hash Stack section for more information about "name" parameters.

        // If you want to avoid passing down coordinates manually,
        // check out the automatic equivalents in the "6. Layouting" section.

        void Text(sf::FloatRect position, const char* text, sf::Color color);
        void Text(sf::FloatRect position, const char *text);
        void TextF(float x, float y, const char* text, sf::Color color);
        void TextWrapped(float x, float y, float wrap_width, const char *text, sf::Color color);

        void TextFormat(sf::FloatRect position, const char *format, ...);  
        void Image(sf::FloatRect position, const sf::Texture *texture, sf::Color color = sf::Color::White, sf::IntRect tex_rect = sf::IntRect());
        bool Button(float x, float y, float width, float height, const char *label, const sf::Texture *texture = 0, bool highlight = false);
        float ScrollbarH(sf::FloatRect position, const char *name, float content_size, float view_size, float value);
        float ScrollbarV(sf::FloatRect position, const char* name, float content_size, float view_size, float value);
        int32_t InputField(float x, float y, float width, float height, const char *name, std::string &buffer);
        int32_t InputField(float x, float y, float width, float height, const char *name, size_t length, char *buffer);
        int32_t InputField(float x, float y, float width, float height, const char* name, size_t length, char* buffer, float *scroll);
        void Checkbox(float x, float y, float width, float height, const char* name, int32_t *value);
        void Selectable(float x, float y, float width, float height, const char* nam, int32_t* state);

        // NOTE "Fields" should be an array of NULL-terminated C strings
        int32_t ComboBoxPtr(float x, float y, float width, float height, const char *name, const char **fields, int32_t count, int32_t *index);
        int32_t ComboBox(float x, float y, float width, float height, const char* name, const char** fields, int32_t count, int32_t index);

        int32_t BeginComboBox(float x, float y, float width, float height, const char* name, const char *text);
        void EndComboBox(void);
        int32_t ComboBoxItem(const char* format, ...);

        // Call after the corresponding widget to get a tooltip displayed above it.
        void Tooltip(const char *text);

        // Returns true if the cursor is hovered above the last widget called right before this function.
        // NOTE As of now it will work only for interactive controls, eg. buttons and the likes.
        // Don't use it for things like static images or text fields.
        int32_t IsHovered();
        int32_t IsPressed(void);

        int32_t IsHovered(sf::FloatRect bounds, Hash hash);
        int32_t WasPressed(sf::FloatRect bounds, Hash hash, int32_t flags = 0);
        // 6. LAYOUTING

        void Space(float space);

        void AutoText(const char *text);
        void AutoTextFormat(const char *format, ...);
        void AutoImage(const sf::Texture *texture, sf::Color color = sf::Color::White, sf::IntRect tex_rect = sf::IntRect());
        int32_t AutoButton(float width, float height, const char *label, const sf::Texture *texture = 0);
        int32_t AutoButton(const char *label, const sf::Texture *texture = 0);

        // 

        static void SetupLuaCallbacks(sol::state *state);
    };
}

#if 0
void HashStackExample(Interface::UserInterface& Interface)
{
    for (int32_t index = 0; index < 8; index++)
    {
        char buffer[16] = {};
        sprintf(buffer, "%i", index);
        Interface.PushID(buffer);
        Interface.AutoButton("HashStackExample");
        Interface.PopID();
    }
}
#endif