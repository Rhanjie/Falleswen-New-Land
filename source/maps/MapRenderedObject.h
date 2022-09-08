#ifndef FALLESWEN_MAPRENDEREDOBJECT_H
#define FALLESWEN_MAPRENDEREDOBJECT_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "../utilities/graphics/ExTexture.h"
#include "../utilities/graphics/ManySprites.h"
#include "../utilities/graphics/ResourceManager.h"
#include "../utilities/graphics/ExColor.h"
#include "../systems/SeasonType.h"

struct RenderObjectProperties
{
    const ExTexture* Texture = 0;
    std::string TypeName;
    ManySprites* MultiSprite;

    sf::Vector2f PositionDiff;
    
    float ColorMultiplier = 0.0f;
    int32_t ColorReversed = 0;
    bool Block = false;

    Animation* ExclusiveAnimation = 0;
    Animation* SharedAnimation = 0;
    int32_t HasAnimation = 0;
    int32_t HasExclusiveAnimation = 0;

    sf::Color BaseColor;
    sf::Color ScatterColor;
    sf::Color MinColor;
    sf::Color MaxColor;
};

struct SeasonState {
public:
    std::string customTextureName = "";
    sf::Color colorBase = sf::Color::White;
    ExColor* color = new ExColor(sf::Color::White);
};

class Map;
class MapRenderedObject: public sf::Drawable {
public:
    MapRenderedObject(RenderObjectProperties* properties, sf::Vector2f position, Map* map);

    MapRenderedObject(const std::string &type, const ExTexture &texture, sf::Vector2f position, Map* mapHandle);
    virtual ~MapRenderedObject();

    static void registerForLua();

    sf::Sprite &getSprite();
    //void setSprite(const sf::Texture &texture);

    std::string getType() const;

    //virtual because humans' position is centered on his feet
    virtual sf::Vector2f getPosition() const;
    virtual void setPosition(sf::Vector2f newPosition);

    virtual sf::Vector2f getCenterPosition() const;
    sf::Vector2i getSize() const;
    sf::Vector2i getMapCoordsMin() const;
    sf::Vector2i getMapCoordsMax() const;

    virtual void update(bool exactUpdate){};

    void setColorLua(int r, int g, int b, int a = 255);
    void setColor(sf::Color color);
    void saveCurrentColor();
    void resetColor();

    virtual void changeSeason(SeasonType newSeason);
    SeasonType getCurrentSeason();

    int getRedColor();
    int getGreenColor();
    int getBlueColor();

    sf::Color getMinimapColor();

    Map* getMapHandle();

protected:
    std::string type = "";
    Map* mapHandle = nullptr;

    std::map<SeasonType, SeasonState> seasonStates;

    SeasonType currentSeason = SeasonType::NONE;

    int textureVariant;
    sf::Sprite sprite;
    std::string textureName;
    std::string textureType;

    sf::Color defaultColor;
    sf::Color normalColor = sf::Color::White;
    sf::Vector2f positionDiff = sf::Vector2f(0, 0);
    sf::Vector2i mapCoordsMin = sf::Vector2i(0, 0);
    sf::Vector2i mapCoordsMax = sf::Vector2i(0, 0);

    bool colorReversed = false;

    virtual void updateSprite();

    void updateSeasonsState(sol::table& data);
    virtual SeasonState* loadSeasonState(sol::table& data, const std::string& type);
    virtual void loadLuaValues(const ExTexture &texture);
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif //FALLESWEN_MAPRENDEREDOBJECT_H
