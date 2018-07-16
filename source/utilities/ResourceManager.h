#ifndef IZOGAME_RESOURCEMANAGER_H
#define IZOGAME_RESOURCEMANAGER_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "Logger.h"

class ExTexture: public sf::Texture {
public:
    ExTexture() {
        rows    = 1;
        columns = 1;

        wFrame = this->getSize().x;
        hFrame = this->getSize().y;
    }

    void createMultiTexture(std::string type, int rows, int columns, int wFrame, int hFrame) {
        this->type = type;

        this->rows = rows;
        this->columns = columns;

        this->wFrame = wFrame;
        this->hFrame = hFrame;
    }

    std::string getType() {return type;}
    int getRows() {return rows;}
    int getColumns() {return columns;}
    int getWFrame() {return wFrame;}
    int getHFrame() {return hFrame;}

private:
    //TODO: Add enum class
    std::string type = "single";

    int rows, columns;
    int wFrame, hFrame;
};

class ManyTextures {
    std::vector<std::vector<sf::Sprite>> sprites;

    explicit ManyTextures(ExTexture &texture){
        //...
    }

    sf::Sprite &getRandomSprite(){
        int y = rand() % sprites.size() - 1;
        int x = rand() % sprites[y].size() - 1;

        return sprites[y][x];
    }
    sf::Sprite &getSprite(int x, int y) {
        if (y <= sprites.size() - 1) {
            if (x <= sprites[y].size() - 1) {
                return sprites[y][x];
            }

            else sprites[y][sprites[y].size() - 1];
        }

        else sprites[sprites.size() - 1][0];
    }
};

/*class Animation: public sf::Sprite {
    int width = 0;
    int height = 0;

    void setAnimation() {

    }
    void play() {

    }
};*/

class ResourceManager {
public:
    static sf::Texture &getTexture(std::string id);
    static std::string &getAttribute(const std::string &id, const std::string &attr);

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator = (const ResourceManager&) = delete;

    static ResourceManager &getInstance();

private:
    std::map<std::string, ExTexture*> textures;
    std::map<std::string, std::map<std::string, std::string>> attributes;

    ResourceManager();
    void loadAll();

};

#endif //IZOGAME_RESOURCEMANAGER_H
