#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics.hpp>
#include "Minimap.h"
#include "Icon.h"
#include "../../maps/objects/buildings/MapBuilding.h"
#include "../../shared.h"

#include "ResearchElement.h"
#include "ResearchTree.h"

#include "../../UserInterface/UserInterface.h"

class Map;
class Hud {
public:
    enum MenuButtonStatus {SAVE, LOAD, MAIN_MENU, EXIT, NONE};

    Hud(sf::RenderTarget &target);

    void init(Map& map, sf::Vector2u windowSize, PlayerData &playerData);
    void UpdateAndDraw(float DeltaTime);
    void updateSize(sf::Vector2u windowSize);
	void processEvent(const sf::Event &event);
	//receive the pointers of window, player, buidlings manager
	//void setPointersForLua();

    bool interact(Map& map, sf::Vector2f mousePosition);

    void pushBuildMenuItem(const std::string &name, const std::string &texture_name);
    void resetBuildingsList();

    void setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building = nullptr);
    void setStatement(const std::string &message);
    //MenuButtonStatus getMenuButtonStatus();

    Minimap &getMinimap();
    bool isEnableDebugCamera();

    int32_t ShouldDiscardInput(void);
private:
    sf::FloatRect GetAnchoredPos(float x, float y, float width, float height, int32_t flags);

    Interface::UserInterface GUI;
    
    sf::Vector2u windowSize;

    Minimap minimap;

    Map *map = nullptr;
    PlayerData *playerData = nullptr;
    MapBuilding* target = nullptr;
    ResearchTree* researchTree = nullptr;

    bool debugMode = 0;
    bool enableDebugCamera = false;

    sf::Font font;

    MenuButtonStatus menuButtonStatus = NONE;

    void SetupDefaultTheme();

    struct BuildMenuItem {
        std::string name;
        const sf::Texture &texture;
    };

    std::vector<BuildMenuItem>unlocked_items;
    float scrollValue = 0.0f;
    float researchScroll = 0.0f;
    bool ResearchWindowEnabled = 0;
};

#endif //IZOGAME_HUD_H
