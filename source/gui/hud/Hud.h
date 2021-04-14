#ifndef FALLESWEN_HUD_H
#define FALLESWEN_HUD_H

#include <SFML/Graphics.hpp>
#include "ResearchElement.h"
#include "ResearchTree.h"
#include "Minimap.h"
#include "Icon.h"

#include "../../maps/objects/buildings/MapBuilding.h"
#include "../../shared.h"
#include "../../userInterface/UserInterface.h"

struct MessageLogLine
{
    static constexpr int32_t MAX_SIZE = 256;
    char data[MAX_SIZE] = "";
    double timestamp = 0.0f;
};

struct MenuItem {
    std::string name;
    const sf::Texture& texture;
};

class CustomScenario;
class Player;
class Map;
class Hud {
public:
    enum MenuButtonStatus {SAVE, LOAD, MAIN_MENU, EXIT, NONE};

    Hud(sf::RenderTarget &target, sf::RenderWindow &window);

    void init(Player* player, CustomScenario *scenario, sf::Vector2u windowSize, PlayerData &playerData);
    void UpdateAndDraw(float DeltaTime, sf::Vector2f mousePosition);
    void updateSize(sf::Vector2u windowSize);
	void processEvent(const sf::Event &event);
	//receive the pointers of window, player, buidlings manager
	//void setPointersForLua();

    bool interact(Map& map, sf::Vector2f mousePosition);

    void pushBuildMenuItem(const std::string &name, const std::string &texture_name);
    void resetBuildingsList();

    void setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building = nullptr);
    void setStatement(const std::string &message);
    MenuButtonStatus getMenuButtonStatus();

    Minimap &getMinimap();
    bool isEnableDebugCamera() const;

    int32_t ShouldDiscardInput();

    void PushMessage(const char* message);
    Interface::UserInterface *GetUserInteraceHandle();

    void OpenTutorialDialog(const char* dialog_text);
private:
    sf::RenderWindow &RenderWindow;
    Interface::UserInterface GUI;
    
    sf::Vector2u windowSize;

    Minimap minimap;
    int32_t isMapHovered;

    Player* player = nullptr;
    PlayerData *playerData = nullptr;
    CustomScenario* ScenarioMode = nullptr;
    MapBuilding* target = nullptr;
    ResearchTree researchTree;

    bool debugMode = 0;
    bool enableDebugCamera = false;

    sf::Font font;

    MenuButtonStatus menuButtonStatus = NONE; // TODO The flag should be modified correctly now, but it still needs to be handled externally to actually work!

    void SetupDefaultTheme();

    std::vector<MenuItem>unlocked_items;
    int32_t ResearchWndOpen = 0;

    // message log
    double ElapsedTime = 0.0f;
    std::vector<MessageLogLine>MsgLines;
    std::string DialogText;
};

#endif //IZOGAME_HUD_H
