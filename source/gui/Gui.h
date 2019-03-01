#pragma once
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

struct UIBatch {
	sf::VertexArray vertices;
	const sf::Texture *texture;
};

struct UIDrawList {
	std::vector<UIBatch>batches;
};

/*Input*/
struct UIInputMouse {
	sf::Vector2f position;
	bool pressed[3], released[3];
	bool down[3];

    bool wheel_moved;
    float wheel_delta;
};

struct UIInputOutput {
	UIInputMouse mouse;
	bool captured;
};

enum UIWindowStyle {
    UIWindow_CloseButton = 1 << 0,
    UIWindow_NoBackground = 1 << 1,
    UIWindow_Title = 1 << 2,
    UIWindow_Hide = 1 << 3
};

struct UIWindow {
    uint32_t style;

	sf::FloatRect rect;
	sf::Color color;
	std::string name;
	UIDrawList draw_list;
	bool show;
};

enum UIThemeColors {
	UIColor_Button,
	UIColor_ButtonHovered,
	UIColor_ButtonPressed,

	UIColor_Text,

	UIColor_Window,

	UIColor_Count
};

struct UITheme {
	sf::Color colors[UIColor_Count];
    int character_size;
};

struct UIState {
	UIInputOutput input;
	UITheme theme;

	sf::Font font;

    UIWindow default_window, overlay;
	std::vector<UIWindow*>windows;

	sf::Vector2f viewport;

	bool capture_input_next_frame;
};

UIState *UIGetState();
UIInputOutput *UIGetIO();

void UISetProjection(int width, int height);
void UIProcessEvent(const sf::Event &event);
void UIFree();
bool UILoadFont(const std::string &path);

void UISetTheme(const UITheme &theme);
UITheme UICreateDefaultTheme();

void UIDraw(sf::RenderTarget &render_target);
void UIUpdate(const sf::Window &window);

/*Widgets*/
UIWindow *UICreateWindow (float x, float y, float width, float height, const std::string &name, uint32_t style = 0);

bool UIButton(UIWindow *window, const sf::FloatRect &position, const std::string &label,
              const sf::Texture *texture = nullptr, const std::string *tooltip = nullptr);
sf::FloatRect UILabel(UIWindow *window, const sf::Vector2f &position, const std::string &format, ...);
void UIImage(UIWindow *window, const sf::FloatRect &rect, const sf::Texture &texture, const sf::FloatRect *texture_rect = nullptr);

/*Layout*/
enum UILayoutType {
    UILayout_Horizontal,
    UILayout_Vertical,
    UILayout_Grid
};

struct UILayout {
    UILayoutType type;

    sf::Vector2f at;
    float spacing;

    float width;
};

UILayout UIInitLayout(const sf::Vector2f &at, UILayoutType type = UILayout_Horizontal);
void UIAdvanceLayout(UILayout *layout, const sf::Vector2f &size);

bool UIButton(UIWindow *window, const sf::Vector2f &size, UILayout *layout, const std::string &label,
              const sf::Texture *texture = nullptr, const std::string *tooltip = nullptr);
sf::FloatRect UILabel(UIWindow *window, UILayout *layout, const std::string &format, ...);
void UIImage(UIWindow *window, UILayout *layout, const sf::Vector2f &size, const sf::Texture &texture);