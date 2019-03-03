#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics.hpp>
#include "Minimap.h"
#include "Icon.h"
#include "../../maps/objects/buildings/MapBuilding.h"

#include "../Gui.h"
#include "../gui_layout.h"

#include "MessageLog.h"

class Map;
class Hud : public sf::Drawable {
public:
    enum MenuButtonStatus {SAVE, LOAD, MAIN_MENU, EXIT, NONE};

    void init(Map& map, sf::Vector2u windowSize, PlayerData &playerData);
    void update(Map& map, sf::Vector2f mousePosition, float DeltaTime);
    void updateSize(sf::Vector2u windowSize);
	void processEvent(const sf::Event &event);

    bool interact(Map& map, sf::Vector2f mousePosition);
    void unlockBuildings();

    void setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building = nullptr);
    void setStatement(const std::string &message);
    MenuButtonStatus getMenuButtonStatus();

    Minimap &getMinimap();

    UIWindow *GetMessageLogWindow(void);
private:
    sf::Vector2u windowSize;
    std::string name, desc;

    Minimap minimap;
    PlayerData *playerData = nullptr;
    MapBuilding* target = nullptr;

    bool debugMode;

    MenuButtonStatus menuButtonStatus = NONE;

    float resource_bar_width = 0.0f;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    struct BuildMenuItem {
        std::string name;
        const sf::Texture &texture;
    };

    std::vector<BuildMenuItem>unlocked_items;

    void PushBuildMenuItem(const std::string &name, const std::string &texture_name);

    struct Windows {
        UIWindow *toolbar, *map, *weather, *selection, *pause_menu, *research, *log, *debug, *build;
    } windows;

    void SetupLayout(float width, float height);

    void DrawToolbarWndow();
    void DrawSelectionWindow();
    void DrawTimeWindow();
    void DrawMinimapWindow();
    void DrawPauseWindow();
    void DrawResearchWindow();
    void DrawDebugWindow();
    void DrawBuildWindow(Map &map);

    UIWindow *testWindow;
    void TestUI();
};

#endif //IZOGAME_HUD_H
