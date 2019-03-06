#ifndef IZOGAME_MAPPLANT_H
#define IZOGAME_MAPPLANT_H

#include <SFML/Graphics.hpp>
#include "../MapRenderedObject.h"
#include "../tiles/MapTile.h"
#include "../Shadow.h"

#include "../../gui/Gui.h"

class MapObject: public MapRenderedObject {
public:
    MapObject(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
              Map* mapHandle, std::vector<MapTile*> &tilesUnder, bool registerOnTile = true);

    void update() override;

    void setShadowAlpha(sf::Uint8 alpha);

    std::string getUniqueId();
    bool getBuildBlock();
    bool getMovingBlock();
    sf::Vector2i getTiledSize();
    std::vector<MapTile*> getTilesUnder();
    MapTile* getLowestTile();

    static bool isHigherThanFirst(MapObject *first, MapObject *second);

    virtual void DrawUI(UIWindow *window, UILayout *layout);
protected:
    //TODO: Look at this
    sf::Vector2i textureSize = sf::Vector2i(0, 0);
    sf::Vector2i tiledSize = sf::Vector2i(1, 1);

    std::string name = "Unnamed";
    std::string uniqueId = "";

    bool buildBlock = false;
    bool movingBlock = false;
    bool centerPosition = false;
    std::vector<MapTile*>tilesUnder;
    Shadow* shadow = nullptr;

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
    virtual void setCenteredPosition(sf::Vector2f position, bool centered);
    void loadLuaValues(const ExTexture &texture) override;

};


#endif //IZOGAME_MAPPLANT_H
