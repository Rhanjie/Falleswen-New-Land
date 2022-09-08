#ifndef FALLESWEN_HUD_H
#define FALLESWEN_HUD_H

#include <SFML/Graphics.hpp>
#include "ResearchElement.h"
#include "ResearchTree.h"
#include "Minimap.h"
#include "Icon.h"

#include "../../maps/objects/buildings/MapBuilding.h"
#include "../../userInterface/UserInterface.h"
#include "../../utilities/utilities.h"

struct MessageLogLine
{
    static constexpr int32_t MAX_SIZE = 256;
    char data[MAX_SIZE] = "";
    double timestamp = 0.0f;
};

class Player;
class Map;
class Hud {
public:
    enum MenuButtonStatus {SAVE, LOAD, MAIN_MENU, EXIT, NONE};

    Hud(sf::RenderTarget &target, sf::RenderWindow &window);

    void init(Player* player, sf::Vector2u windowSize, PlayerData &playerData);
    void DisplayHUD(float DeltaTime, sf::Vector2f mousePosition);
    void updateSize(sf::Vector2u windowSize);
	void processEvent(const sf::Event &event);
	//receive the pointers of window, player, buidlings manager
	//void setPointersForLua();

    bool interact(Map& map, sf::Vector2f mousePosition);

    void pushBuildMenuItem(const std::string &name, const std::string &texture_name);
    void resetBuildingsList();

    MapBuilding *GetTarget();
    void setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building = nullptr);
    void setStatement(const std::string &message);
    MenuButtonStatus getMenuButtonStatus();

    Minimap &getMinimap();
    bool isEnableDebugCamera() const;

    int32_t ShouldDiscardInput();

    void PushMessage(const char* message);
    void Icon(const std::string& type, float x, float y, float width);
    void ResourceIcon(float* x, const char* resource_name, int32_t count, int32_t max_count = 0);
    void RequiredResources(float x, float *y, const char*resource_name, int32_t required, int32_t total);
    
    void BeginUIScope(sf::Vector2f cursorPosition);
    void EndUIScope();

    int32_t IsUserInputAllowed(void);
private:
    sf::RenderWindow &RenderWindow;
    Interface::UserInterface GUI;
    
    sf::Vector2u windowSize;

    Minimap minimap;
    int32_t isMapHovered;

    Player* player = nullptr;
    PlayerData *playerData = nullptr;
    MapBuilding* target = nullptr;
    ResearchTree researchTree;

    bool debugMode = 0;
    int32_t enableDebugCamera = false;

    sf::Font font;

    MenuButtonStatus menuButtonStatus = NONE; // TODO The flag should be modified correctly now, but it still needs to be handled externally to actually work!

    void SetupDefaultTheme();

    struct BuildMenuItem {
        std::string name;
        const sf::Texture &texture;
    };

    std::vector<BuildMenuItem>unlocked_items;
    int32_t ResearchWndOpen = 0;

    // message log
    double ElapsedTime = 0.0f;
    std::vector<MessageLogLine>MsgLines;


    float BuildingMenuItemWidth = 40.0f;
    sf::Vector2i BuildingMenuGridSize = sf::Vector2i(5, 3);
    int32_t BuildingMenuCurrentIndex = 0;
    bool BuildingMenuButton(const char* icon_name, const char *tooltip);
    bool RecruitButton(const char *unit_type, MapBuilding *building);

    void Tooltip(const std::string& type);
};

#endif //IZOGAME_HUD_H
