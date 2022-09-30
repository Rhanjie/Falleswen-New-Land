#include "ResourceManager.h"
#include "../ConfigParser.h"
#include "../../maps/Map.h"
#include "Animation.h"
#include <string>

namespace fs = std::experimental::filesystem;

void ResourceManager::loadAll() {
    this->registerAllParametersForLua();

    auto auxiliaryTexture = new ExTexture();
    auxiliaryTexture->loadFromFile("assets/default.png");
    textures["default"] = auxiliaryTexture;
    Logger::debug("Texture [default] loaded!");

    auxiliaryTexture = new ExTexture();
    auxiliaryTexture->loadFromFile("assets/delete.png");
    textures["delete"] = auxiliaryTexture;
    Logger::debug("Texture [delete] loaded!");

    this->findAndLoadPngFiles();
    this->findAndLoadLuaFiles();
    this->findAndLoadSoundFiles();
    this->findAndLoadSongFiles();

    Logger::info("All textures are loaded");
}

void ResourceManager::findAndLoadPngFiles() {
    ExTexture* auxiliaryTexture = nullptr;

    for (const auto& entry : fs::recursive_directory_iterator("assets")) {
        std::string file = entry.path().filename().string();

        if (entry.path().string().find("script") != std::string::npos ||
            file.find("no_check") != std::string::npos) {

            continue;
        }

        if (file.find(".png") != std::string::npos) {
            file.erase(file.end() - 4, file.end());

            auxiliaryTexture = new ExTexture();
            auxiliaryTexture->loadFromFile(entry.path().string());
            auxiliaryTexture->init();

            textures[file] = auxiliaryTexture;
            Logger::debug("Texture [" + file + "] loaded!");
        }
    }
}

void ResourceManager::findAndLoadSoundFiles() {
    sf::SoundBuffer* auxiliarySound = nullptr;

    std::string path = "assets/sounds";
    for (const auto& entry : fs::recursive_directory_iterator(path)) {
        std::string file = entry.path().filename().string();

        std::string extensions[] = {".ogg", ".wav", ".flac"};
        for (auto extension : extensions) {
            if (file.find(extension) != std::string::npos) {
                file.erase(file.end() - extension.length(), file.end());

                auxiliarySound = new sf::SoundBuffer();
                auxiliarySound->loadFromFile(entry.path().string());

                sounds[file] = auxiliarySound;
                Logger::debug("Sound [" + file + "] loaded!");

                break;
            }
        }
    }
}

void ResourceManager::findAndLoadSongFiles() {
    sf::Music* auxiliarySong = nullptr;

    std::string path = "assets/music";
    for (const auto& entry : fs::recursive_directory_iterator(path)) {
        std::string file = entry.path().filename().string();

        std::string extensions[] = {".ogg", ".wav", ".flac"};
        for (auto extension : extensions) {
            if (file.find(extension) != std::string::npos) {
                file.erase(file.end() - extension.length(), file.end());

                auxiliarySong = new sf::Music();
                auxiliarySong->openFromFile(entry.path().string());

                songs[file] = auxiliarySong;
                Logger::debug("Song [" + file + "] loaded!");

                break;
            }
        }
    }
}

void ResourceManager::findAndLoadLuaFiles() {
    ExTexture* auxiliaryTexture = nullptr;

    std::string path = "assets/scripts/resources";
    for (const auto& entry : fs::recursive_directory_iterator(path)) {
        std::string file = entry.path().filename().string();

        if (file.find(".lua") != std::string::npos) {
            file.erase(file.end() - 4, file.end());

            luaHandle.script_file(entry.path().string());

            sol::table table = luaHandle[file];

            for (const auto &rawPair : table) {
                sol::object rawArg = rawPair.first;
                sol::object rawValue = rawPair.second;
            }

            std::vector<std::string> textureNames;

            std::string mainTextureName = table.get_or<std::string>("customTextureName", "");

            if (mainTextureName.empty())
                mainTextureName = file;

            if (textures.find(mainTextureName) == textures.end() && textures.find(file) == textures.end()) {
                Logger::warning("Found resource script but without main texture! ID: '" + file + "'");

                continue;
            }

            textureNames.emplace_back(mainTextureName);

            sol::table seasonVariants = table.get_or<sol::table>("seasonVariants", sol::nil);
            if (seasonVariants != sol::nil) {
                std::string seasonTypes[] = { "ANY", "SPRING", "SUMMER", "AUTUMN", "WINTER" };

                for (int i = 0; i < std::size(seasonTypes); i++) {
                    sol::table anySeasonTable = seasonVariants.get_or<sol::table>(seasonTypes[i], sol::nil);

                    if (anySeasonTable == sol::nil) {
                        continue;
                    }

                    std::string customTextureName = anySeasonTable.get_or<std::string>("customTextureName", "");
                    if (customTextureName.empty()) {
                        continue;
                    }

                    textureNames.emplace_back(customTextureName);

                    Logger::debug("Add custom texture variant! ID: '" + customTextureName + "'");
                }
            }

            for (auto textureName : textureNames) {
                std::string id = textureName;
                if (mainTextureName == textureName) {
                    id = file;
                }

                else if (textures.find(textureName) == textures.end()) {
                    Logger::warning("Not found additional texture! ID: '" + textureName + "'");

                    continue;
                }

                auxiliaryTexture = textures[textureName];

                std::string type = "single";
                if (luaHandle[file]["textureType"] != sol::nil)
                    type = luaHandle[file]["textureType"];

                if (type == "multi" || type == "animation") {
                    unsigned int rows = 1;
                    unsigned int cols = 1;

                    if (luaHandle[file]["rows"] != sol::nil)
                        rows = luaHandle[file]["rows"];

                    if (luaHandle[file]["maxColumns"] != sol::nil)
                        cols = luaHandle[file]["maxColumns"];

                    unsigned int wFrame = auxiliaryTexture->getSize().x / cols;
                    unsigned int hFrame = auxiliaryTexture->getSize().y / rows;

                    auxiliaryTexture->createMultiTexture(type, rows, cols, wFrame, hFrame);

                    multiSprite[id] = new ManySprites(*auxiliaryTexture);
                    Logger::debug("Multi texture [" + id + "] loaded!");
                }

                if (textures.find(id) == textures.end())
                    Logger::debug("Texture [" + id + "] loaded!");

                textures[id] = auxiliaryTexture;

                if (type == "animation") {
                    bool temp = luaHandle[file]["synchronizedAnim"];
                    if (temp && luaHandle[file]["animations"] != sol::nil) {
                        syncAnimations[id] = new Animation(*textures[id]);
                        Logger::debug("SyncAnimation [" + id + "] loaded!");

                        syncAnimations[id]->loadAnimationsFromLua(id);
                    }
                }
            }
        }
    }
}


MapObjectTypeInfo ResourceManager::getMapObjectType(const char* ID)
{
    MapObjectTypeInfo result = MapObjectTypeInfo();
    if (ID)
    {
        sol::table table = getInstance().luaHandle[std::string(ID)];
        if (table)
        {
            result.TileSize.x = table.get_or("tileWidth", 0);
            result.TileSize.y = table.get_or("tileHeight", 0);

            result.TextureOffset.x = table.get_or("positionDiffY", 0);
            result.TextureOffset.y = table.get_or("positionDiffX", 0);

            result.Texture = &ResourceManager::getTexture(ID);

            result.Valid = true;
        }
    }
    return result;
}

ExTexture &ResourceManager::getTexture(std::string id) {
    if (ResourceManager::getInstance().textures.find(id) == ResourceManager::getInstance().textures.end()) {
        Logger::warning("Cannot find texture with id: [" + id + "]");

        return *ResourceManager::getInstance().textures["default"];
    }

    return *ResourceManager::getInstance().textures[id];
}

ManySprites &ResourceManager::getMultiSprite(std::string id) {
    if (ResourceManager::getInstance().multiSprite.find(id) == ResourceManager::getInstance().multiSprite.end()) {
        Logger::warning("Cannot find multi sprite with id: [" + id + "]");

        return *new ManySprites(*ResourceManager::getInstance().textures["default"]);
    }

    return *ResourceManager::getInstance().multiSprite[id];
}

Animation& ResourceManager::getSyncAnimation(std::string id) {
    if (ResourceManager::getInstance().syncAnimations.find(id) == ResourceManager::getInstance().syncAnimations.end()) {
        Logger::warning("Cannot find synchronized animation with id: [" + id + "]");

        return *new Animation(*ResourceManager::getInstance().textures["default"]);
    }

    return *ResourceManager::getInstance().syncAnimations[id];
}

sf::SoundBuffer &ResourceManager::getSound(std::string id) {
    if (ResourceManager::getInstance().sounds.find(id) == ResourceManager::getInstance().sounds.end()) {
        Logger::warning("Cannot find sound with id: [" + id + "]");

        return *new sf::SoundBuffer();
    }

    return *ResourceManager::getInstance().sounds[id];
}

sf::Music &ResourceManager::getSong(std::string id) {
    if (ResourceManager::getInstance().songs.find(id) == ResourceManager::getInstance().songs.end()) {
        Logger::warning("Cannot find song with id: [" + id + "]");

        return *ResourceManager::getInstance().songs["dawn"];
    }

    return *ResourceManager::getInstance().songs[id];
}

ResourceManager &ResourceManager::getInstance() {
    static ResourceManager resourceManager;

    return resourceManager;
}

sol::state *ResourceManager::getLuaHandle() {
    return &luaHandle;
}

sol::table ResourceManager::getTable(const char* name)
{
    const sol::state& State = *getInstance().getLuaHandle();
    sol::table result = State[name];
    return result;
}

void ResourceManager::registerForLua() {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();

    /* -- SFML LIBRARY -- */
    lua.new_usertype<sf::Vector2f>(
            "Vector2f", sol::constructors<sf::Vector2f(float, float)>(),
            "x", &sf::Vector2f::x,
            "y", &sf::Vector2f::y
    );

    lua.new_usertype<sf::FloatRect>(
            "FloatRect", sol::constructors<sf::FloatRect(float, float, float, float)>(),
            "left", &sf::FloatRect::left,
            "top", &sf::FloatRect::top,
            "width", &sf::FloatRect::width,
            "height", &sf::FloatRect::height
    );

    lua.new_usertype<sf::Color>(
            "Color", sol::constructors<sf::Color(int, int, int), sf::Color(int, int, int, int)>()
    );

    lua.new_usertype<sf::Time>(
            "Time", sol::constructors<sf::Time()>(),
            "asSeconds", &sf::Time::asSeconds,
            "asMilliseconds", &sf::Time::asMilliseconds,
            "asMicroseconds", &sf::Time::asMicroseconds
    );

    lua.new_usertype<sf::Clock>(
            "Clock", sol::constructors<sf::Clock()>(),
            "getElapsedTime", &sf::Clock::getElapsedTime,
            "restart", &sf::Clock::restart
    );

    lua.new_usertype<SeasonType>(
        "SeasonType", sol::constructors<>()
    );

    lua.set_function("getTexture", getTexture);
    lua.set_function("getSound", getSound);
    lua.set_function("getSong", getSong);

    //Todo: Register getMultiSprite and getSyncAnimation
}

std::vector<std::string> createStringVector() {
    return {};
}

void ResourceManager::registerAllParametersForLua() {
    luaHandle.open_libraries(sol::lib::base, sol::lib::package, sol::lib::math, sol::lib::string);

    ResourceManager::registerForLua();
    SoundManager::registerForLua();
    ExTexture::registerForLua();

    MapRenderedObject::registerForLua();
    MapTile::registerForLua();
    MapObject::registerForLua();
    MapBuilding::registerForLua();
    PlayerData::registerForLua();
    Human::registerForLua();
    SeasonsManager::registerForLua();

    Task::registerForLua();
    TaskGoTo::registerForLua();
    TaskGather::registerForLua();

    //Create empty vector<string> because lua do not have templates
    luaHandle.set_function("createStringVector", &createStringVector);

    luaHandle.new_enum("SeasonType",
        "NONE", SeasonType::NONE,
        "SPRING", SeasonType::SPRING,
        "SUMMER", SeasonType::SUMMER,
        "AUTUMN", SeasonType::AUTUMN,
        "WINTER", SeasonType::WINTER
    );

    //registerGuiElements();
    //MessageLog::registerForLua();
}
