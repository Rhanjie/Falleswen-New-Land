#ifndef FALLESWEN_PLAYERDATA_H
#define FALLESWEN_PLAYERDATA_H

#include <SFML/Graphics.hpp>
#include "../maps/objects/people/Human.h"

class MapBuilding;
class MapCityHall;
class Map;
class Hud;

struct ModifiableData {
    unsigned int level = 1;
    float efficiency = 2;
};

class PlayerData: public sf::Drawable {
public:
    enum Type {
        PLAYER, ENEMY
    };

    Hud* hudHandle;

    PlayerData(sf::Color color, int money, Map* mapHandle, Hud *hudHandle, Type type);

    bool GiveOrders(sf::Vector2f cursor_position);

    virtual void interact();

    virtual void update();
    virtual void reset();

    static void registerForLua();

    virtual void addBasicBuildings();
    virtual void addNewBuilding(const std::string& type);

    void addMoney(int money);
    void addPeople(int people);
    void addMaxPeople(int people);

    int32_t RecruitUnit(int32_t required_food);
    int32_t RecruitVillager();

    void registerBuilding(MapBuilding* building);
    void deleteBuilding(MapBuilding* building);

    //TODO: Better resource system
    void setInitialResources();
    int getResource(const std::string& id);
    void addResource(const std::string& id, int amount);
    void setResource(const std::string& id, int amount);

    void modifyFoodConsuming(int percent);
    void modifyFoodConsumingInWinter(int percent);

    float getFoodConsuming();

    void addHuman(const std::string& id, Human* human);
    void removeHuman(const std::string& id);

    void addWarriorID(const std::string& type, MapBuilding* building, const std::string &ID);
    void addWarrior(const std::string& type, MapBuilding* building);
    void registerBasicTasks(Human* executor, int index);

    void levelUpBuildings(const std::string& type = "");
    void updateEfficiency(const std::string& type, int value);

    sf::Color getColor();
    int getMoney() const;
    int getPeople() const;
    int getTotalPopulation() const;
    int getMaxPeople() const;
    Type getType() const;

    MapBuilding* getCityHall();
    Map* getMapHandle();

    MapTile* getLowestTile();
    std::vector<MapTile*>* getChosenTiles();
    MapObject* getChosenObject();
    void setChosenObject(MapObject* object);

    bool giveGoToOrder(MapTile* tile);
    bool giveAttackOrder(MapBuilding* building);

    std::vector<std::string>& GetBuildings();

    void Write(ByteStream* stream) const;
    void Read(ByteStream* stream);
    void Clear();

    std::map<std::string, Human*>& getChosenWarriors();

    void RecruitUnit(const std::string& type, MapBuilding *building);

    bool Place(sf::Vector2i position, const char* ID);
    bool hasSufficientResources(const char *ID);
protected:
    Type type;

    //MessageLog messageLog;
    //std::vector<MapBuilding*>buildings;
    std::vector<std::string>Buildings;

    //std::map<std::string, Human*>humans;
    sf::Color color = sf::Color::White;

    MapBuilding* cityHall = nullptr;
    Map* mapHandle = nullptr;

    std::map<std::string, Human*>humans;
    std::map<std::string, Human*>warriors;

    std::map<std::string, Human*>chosenWarriors;
    std::map<std::string, int>resources;

    std::vector<MapTile*>chosenTiles;
    MapObject* chosenObject = nullptr;

    int money = 0;
    int people = 0;
    int maxPeople = 5;

    float normalMultiplier = 4;
    float winterMultiplier = 0.2f;

    int counter = 0;

    std::map<std::string, ModifiableData>buildingsData;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif //FALLESWEN_PLAYERDATA_H
