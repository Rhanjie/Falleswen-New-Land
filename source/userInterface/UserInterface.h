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

    // Member methods are sorted in the following way:
    // 1. Flow Control
    // 2. Hash Stack
    // 3. Window Management
    // 4. Coordinate System
    // 5. Controls
    // 6. Layouting

    class UserInterface {
        sf::Vector2f CursorPosition;
        static constexpr int32_t MouseButtonCount = 2;
        int32_t MouseButtonPressed[MouseButtonCount];
        int32_t MouseButtonDown[MouseButtonCount];
        sf::Vector2f CursorOffset;
        sf::Vector2f CursorDelta;
        sf::Keyboard::Key PressedKey;

        sf::Vector2f TargetSize;

        Hash Focus;
        CommandBuffer CmdBuffer;
        CommandBuffer FrontBuffer;

        static constexpr int32_t MaxWindowCount = 32;
        int32_t WindowCount;
        Window WindowList[MaxWindowCount];
        SortBufferEntry SortBuffer[MaxWindowCount];
        int32_t NextWindowID;

        Window *Wnd;

        sf::RenderTarget *RenderTarget;
        
        const sf::Font *Font;
        int32_t CharacterSize;

        uint64_t FrameCount;

        static constexpr int32_t HashStackSize = 16;
        int32_t HashStackIndex;
        Hash HashStack[HashStackSize];

        static constexpr int32_t ViewStackSize = 1;
        int32_t ViewStackIndex;
        View ViewStack[ViewStackSize];

        //Window *HoveredWindow;
        int32_t HoveredWindowID;
        int32_t Hovered;
        int32_t LastHash;

        int32_t FindHoveredWindowID();
        void EndFrame();

        Window *CreateWindow(sf::FloatRect position, const char *name);
        void FocusWindow(Window *window);
        Window *FindWindow(const char *name);
        void ButtonBehaviour(Hash hash, sf::FloatRect bounds, int32_t *hovered, int32_t *pressed, int32_t *released);

        Rect GetItemPosition(Rect r);
        sf::Vector2f GetTextSize(const char *string);
    public:
        UserInterface(void);
        UserInterface(sf::RenderTarget &target, const sf::Font &font);
        ~UserInterface();

        // 1. FLOW CONTROL

        // Call DispatchEvent per every single received event.
        // Begin and End should be called at the begining and end of the frame.
        // All of the other functions are expected to be called in this scope.
        // Latest cursor position should be passed in the first argument.
        void DispatchEvent(const sf::Event &event);
        void Begin(sf::Vector2f cursor_pos);
        void End();
        
        // Returns true if the mouse input was processed internally by the library.
        int32_t ShouldDiscardMouseInput();

        // 2. HASH STACK

        // Converts string or series of bytes to the hash used internally for the purpose of identification.
        // NOTE Results will differ in accordance to the current state of hash stack!
        Hash GetHash(const char *key);
        Hash GetHash(const void *data, size_t length);

        // Should be used in case of multiple controls with the same name present in the same window.
        void PushID(const char *str);
        void PopID();

        // 3. WINDOW MANAGEMENT

        // NOTE As of now, the library expects for it to be only a one begin/end block per frame FOR each window.
        // In other words - don't call BeginWindow for the same window two times in a single frame.
        // The controls are intended to be called in the if statement created by the BeginWindow function.
        // Window styles are listed in the Window.h file.
        // The window istelf will be internally identified with the passed name - make sure it's unique.
        int32_t BeginWindow(const char *name, sf::FloatRect rect, int32_t style = 0);
        void EndWindow();

        // Use these to obtain informations related to the currently active window.
        // Make sure you call them in an acctual window scope, it'll assert otherwise.
        sf::Vector2f GetWindowSize();
        sf::FloatRect GetWindowRect(void);

        // 4. COORDINATE SYSTEMS

        // Changes coordinate system and clips controls according to the passed coordinates. 
        // NOTE It may support nesting.
        void BeginView(float x, float y, float width, float height, float scroll);
        void EndView(void);

        // 5. CONTRLS

        // Control section below
        // If you want to avoid passing down coordinates manually,
        // check out the automatic equivalents in the "6. Layouting" section.

        void Text(sf::FloatRect position, const char *text);
        void TextFormat(sf::FloatRect position, const char *format, ...);  
        void Image(sf::FloatRect position, const sf::Texture *texture, sf::Color color = sf::Color::White, sf::IntRect tex_rect = sf::IntRect());
        bool Button(float x, float y, float width, float height, const char *label, const sf::Texture *texture = 0);
        float ScrollbarH(sf::FloatRect position, const char *name, float content_size, float view_size, float value);
        
        // Call after the corresponding widget to get a tooltip displayed above it.
        void Tooltip(const char *text);;

        // NOTE As of now it will work only for interactive controls, eg. buttons and the likes.
        // Don't use it for things like static images or text fields.
        int32_t IsHovered();

        // 6. LAYOUTING

        // Stuff related to automatic layouting down here.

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
