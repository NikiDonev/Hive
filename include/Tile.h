#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <vector>
#include <string>
#include <unordered_set>
#include <iostream>
//#include <sstream>
#include "Vec2.h"

extern int selectedIndex;

extern const float view_height;

extern Vec2 positions[];
extern Vec2 hexPos[];
extern std::unordered_set<int>moves;
extern std::unordered_set<int>pb_empty;
extern std::unordered_set<int>pb_tiles;
extern sf::Font font;

enum TileTypes
{
    removed = -1,
    empty = 0,
    white = 1,
    black = 2
};

enum Insects
{
    queen = 0,
    ant = 1,
    grasshopper = 2,
    spider = 3,
    beetle = 4,
    ladybug = 5,
    mosquito = 6,
    pillbug = 7,
};


class Tile
{
public:
    float x = 0.0f;
    float y = 0.0f;
    int hexX = 0;
    int hexY = 0;
    int hexZ = 0;
    float r = 100.0f;
    float h;
    int index;
    int insectType = -1;
    int type = empty;
    sf::CircleShape tile;
    sf::RectangleShape image;
    sf::Text text;


    //Tile(float x, float y, float r, int type) : x(x), y(y), r(r), index(0), type(type)
    //{
    //    tile.setRadius(r);
    //    tile.setPointCount(6);
    //    tile.setOrigin(r, r);
    //    tile.setPosition(view_height + x, view_height / 2 + y);
    //    tile.setRotation(30);
    //    tile.setOutlineThickness(0.0f);
    //    tile.setOutlineColor(sf::Color::Green);
    //    h = sqrtf(3.0f / 4.0f) * r;
    //}


    Tile(float x, float y, float r, int index, int type)
        : x(x), y(y), r(r), h(sqrtf(3.0f / 4.0f)* r), index(index), type(type)
    {
        tile.setRadius(r);
        tile.setPointCount(6);
        //switch (type) {
        //case empty:
        //    tile.setFillColor(sf::Color::Yellow);
        //    break;
        //case white:
        //    tile.setFillColor(sf::Color::White);
        //    break;
        //case black:
        //    tile.setFillColor(sf::Color::Black);
        //    break;
        //}
        tile.setOrigin(r, r);
        tile.setPosition(view_height + x, view_height / 2 + y);
        tile.setRotation(30);
        tile.setOutlineThickness(0.0f);
        tile.setOutlineColor(sf::Color::Green);
        font.loadFromFile(RESOURCES_PATH "arial.ttf");
        text.setFont(font);
        text.setCharacterSize(48);
        text.setFillColor(sf::Color::Red);
        text.setPosition(view_height + x - 15.0f, view_height / 2 + y - 30.0f);
        text.setString(std::to_string(index));
    }

    Tile(const Tile& other, int position, int index, int type)
        : x(other.x + positions[position].x),
        y(other.y + positions[position].y),
        r(other.r),
        h(sqrtf(3.0f / 4.0f)* other.r),
        index(index),
        type(type),
        hexX(other.hexX + hexPos[position].x),
        hexY(other.hexY + hexPos[position].y)
    {
        tile.setRadius(other.r);
        tile.setPointCount(6);
        //switch (type) {
        //case empty:
        //    tile.setFillColor(sf::Color::Transparent);
        //    break;
        //case white:
        //    tile.setFillColor(sf::Color::White);
        //    break;
        //case black:
        //    tile.setFillColor(sf::Color::Black);
        //    break;
        //}
        tile.setOrigin(other.r, other.r);
        tile.setPosition(other.x + view_height + positions[position].x, other.y + view_height / 2 + positions[position].y);
        tile.setRotation(30);
        tile.setOutlineThickness(0.0f);
        tile.setOutlineColor(sf::Color::Green);
        h = sqrtf(3.0f / 4.0f) * r;

        font.loadFromFile(RESOURCES_PATH "arial.ttf");
        text.setFont(font);
        text.setCharacterSize(48);
        text.setFillColor(sf::Color::Red);
        text.setPosition(view_height + x - 15.0f,view_height/2 + y - 30.0f);
        text.setString(std::to_string(index));
    }

    bool HoveringOver(const sf::RenderWindow& window)
    {
        Vec2 p1 = { x - r,y };
        Vec2 p4 = { x + r,y };
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        mousePos.x -= view_height;
        mousePos.y -= view_height / 2;
        if (mousePos.y > y - h && mousePos.y < y + h &&
            -mousePos.y < sqrtf(3.0f) * mousePos.x - p1.y - sqrtf(3.0f) * p1.x &&
            -mousePos.y > sqrtf(3.0f) * mousePos.x - p4.y - sqrtf(3.0f) * p4.x &&
            -mousePos.y > -sqrtf(3.0f) * mousePos.x - p1.y + sqrtf(3.0f) * p1.x &&
            -mousePos.y < -sqrtf(3.0f) * mousePos.x - p4.y + sqrtf(3.0f) * p4.x)
        {
            return true;
        }
        return false;
    }

    void SetTexture(sf::Texture* texture) {
        image.setOrigin(135.0f, 135.0f);
        image.setPosition({ view_height+ x + 0.f,view_height / 2 + y - 5.f });
        image.setSize({ 270.f,270.f });
        image.setFillColor(sf::Color::White);
        image.setTexture(texture);
    }
    void ResetTexture() {
        sf::RectangleShape image2;
        image2.setOrigin(135.0f, 135.0f);
        image2.setPosition({ view_height + x + 0.f,view_height / 2 + y - 5.f });
        image2.setSize({ 270.f,270.f });
        image2.setFillColor(sf::Color::White);
        const sf::Texture* textureCopy = image.getTexture();
        image = image2;
        image.setTexture(NULL);
        image.setTexture(textureCopy);
    }

    void SetPosition(int hX, int hY) {
        hexX = hX;
        hexY = hY;
        float newX = hX * 1.5f * r;
        float newY = hY * h;
        x = newX;
        y = newY;
        tile.setPosition({ view_height + newX, view_height / 2 + newY });
        image.setPosition({ view_height + newX + 0.f,view_height / 2 + newY - 5.f });
    }

    void Draw(sf::RenderWindow& window)
    {

        switch (type) {
        case removed:
            tile.setOutlineColor(sf::Color::Transparent);
            tile.setFillColor(sf::Color::Transparent);
            break;
        case empty:
            tile.setFillColor(sf::Color::Transparent);
            tile.setOutlineThickness(2.0f);
            tile.setOutlineColor(sf::Color::Cyan);
            break;
        case white:
            tile.setFillColor(sf::Color::Transparent);
            tile.setOutlineThickness(0.0f);
            break;
        case black:
            tile.setFillColor(sf::Color::Transparent);
            tile.setOutlineThickness(0.0f);
            break;
        }
        if (pb_tiles.count(index)) {
            tile.setOutlineColor(sf::Color::Magenta);
            tile.setOutlineThickness(4.0f);
        }
        if(selectedIndex == index){
            tile.setOutlineColor(sf::Color::Red);
            tile.setOutlineThickness(4.0f);
        }
        if (moves.count(index)) {
            tile.setFillColor(sf::Color::Green);
        }
        window.draw(tile);
        window.draw(image);
        window.draw(text);
    }
};