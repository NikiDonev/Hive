#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <stack>
#include <unordered_set>
#include <iomanip>
#include <utility>
#include <queue>
#include "Tile.h"
#include "Moves.h"


std::vector<std::vector<int>> graph;
std::vector<Tile> tiles;
std::vector<int> available;
std::unordered_set<int>moves;
std::unordered_set<int>pb_empty;
std::unordered_set<int>pb_tiles;

int showStack = -1;
const float board_width = 1.f;
const float view_height = 800.0f;
float r = 100.0f;
int movesCount = 1;
int insect = 1;
int selectedIndex = -1;
int activePillbug = -1;
int prevMove = -1;
int pillbugMove = -1;

bool keyP = false;

sf::Font font;

enum Positions {
    onTop,
    topLeft,
    top,
    topRight,
    bottomRight,
    bottom,
    bottomLeft
};


Vec2 positions[7] = {
    {0.0f,0.0f},
    {-1.5f * r, -sqrtf(3.0f / 4.0f) * r},
    {0.0f, -sqrtf(3.0f) * r},
    {1.5f * r, -sqrtf(3.0f / 4.0f) * r},
    {1.5f * r, sqrtf(3.0f / 4.0f) * r},
    {0.0f, sqrtf(3.0f) * r},
    {-1.5f * r, sqrtf(3.0f / 4.0f) * r}
};

Vec2 hexPos[7] = {
    {0,0},
    {-1,1},
    {0,2},
    {1,1},
    {1,-1},
    {0,-2},
    {-1,-1}
};

void PrintGraph() {
    std::cout << "Graph size:" << graph.size() << " Tiles size: " << tiles.size() << std::endl;

    for (int i = 0; i < graph.size(); i++) {
        std::cout << "Node " << i << std::endl;
        for (int j = 0; j < graph[i].size(); ++j) {
            std::cout << "Neighbour " << graph[i][j] << std::endl;
        }
    }
}

void UpdateGraph(int idx) {
    if (idx<0 || idx >= graph.size()) {
        std::cout << "INVALID GRAPH ELEMENT: " << idx << std::endl;
        return;
    }
    //if (tiles[idx].type == removed) return;
    Tile& thisT = tiles[idx];
    graph[idx].assign(8, -1);
    if (thisT.type == removed) return;
    for (Tile otherT : tiles) {
        if (otherT.index == idx || otherT.type == removed) continue;
        for (int i = 1; i < 7; i++) {
            int hX = thisT.hexX + hexPos[i].x;
            int hY = thisT.hexY + hexPos[i].y;
            if (hX == otherT.hexX && hY == otherT.hexY) {
                while (graph[otherT.index][7] != -1) {
                    int placement = i < 4 ? i + 3 : i - 3;
                    graph[otherT.index][placement] = idx;
                    otherT = tiles[graph[otherT.index][7]];
                }
                graph[idx][i] = otherT.index;
                int placement = i < 4 ? i + 3 : i - 3;
                graph[otherT.index][placement] = idx;
            }
            if (thisT.hexX == otherT.hexX && thisT.hexY == otherT.hexY) {
                if (thisT.hexZ == otherT.hexZ + 1) {
                    graph[thisT.index][0] = otherT.index;
                    graph[otherT.index][7] = thisT.index;
                    //std::cout << "This index: " << thisT.index << ": " << thisT.hexZ << " Other index: " << otherT.index << " " << otherT.hexZ << std::endl;
                }
                else if (otherT.hexZ == thisT.hexZ + 1) {
                    graph[otherT.index][0] = thisT.index;
                    graph[thisT.index][7] = otherT.index;
                    //std::cout << "This index: " << thisT.index << ": " << thisT.hexZ << " Other index: " << otherT.index << " " << otherT.hexZ << std::endl;
                }
            }
        }
    }
}

void CreateTiles(int idx) {

    for (int i = 1; i < 7; i++) {
        if (graph[idx][i] == -1) {
            if (available.empty()) {
                graph.push_back({ -1,-1,-1,-1,-1,-1,-1,-1 });
                tiles.emplace_back(Tile(tiles[idx], i, tiles.size(), empty));
                UpdateGraph(graph.size()-1);
            }
            else {
                int newIndex = available[available.size() - 1];
                available.pop_back();
                tiles[newIndex].x = tiles[idx].x + positions[i].x;
                tiles[newIndex].y = tiles[idx].y + positions[i].y;
                tiles[newIndex].tile.setPosition(view_height + tiles[newIndex].x, view_height / 2 + tiles[newIndex].y);

                tiles[newIndex].hexX = tiles[idx].hexX + hexPos[i].x;
                tiles[newIndex].hexY = tiles[idx].hexY + hexPos[i].y;
                tiles[newIndex].type = empty;
                graph[newIndex] = { -1,-1,-1,-1,-1,-1,-1,-1 };
                UpdateGraph(newIndex);
            }
        }
    }
}

void SwapPositions(int index1, int index2) {
    //int hX1 = tiles[index1].hexX, hY1 = tiles[index1].hexY;
    //int hX2 = tiles[index1].hexX, hY2 = tiles[index1].hexY;
    //tiles[index1].SetPosition(hX2,hY2);
    //tiles[index2].SetPosition(hX1,hY1);
    std::swap(tiles[index1].x, tiles[index2].x);
    std::swap(tiles[index1].y, tiles[index2].y);
    std::swap(tiles[index1].hexX, tiles[index2].hexX);
    std::swap(tiles[index1].hexY, tiles[index2].hexY);
    tiles[index1].tile.setPosition(view_height + tiles[index1].x, view_height / 2 + tiles[index1].y);
    tiles[index2].tile.setPosition(view_height + tiles[index2].x, view_height / 2 + tiles[index2].y);
}

void DeleteTile(int idx) {
    available.push_back(idx);
    tiles[idx].type = removed;
    tiles[idx].hexX = 1000;
    tiles[idx].hexY = 1000;
    tiles[idx].x = 10000;
    tiles[idx].y = 10000;
    if (moves.count(idx)) {
        moves.erase(idx);
    }
    for (int i = 1; i < 7; i++) {
        int neighbour = graph[idx][i];
        if (neighbour == -1) continue;
        int placement = i < 4 ? i + 3 : i - 3;
        if (graph[neighbour][placement] != idx) std::cout << "Wrong graph calculations " << idx<<" "<<neighbour << std::endl;
        graph[neighbour][placement] = -1;
    }
    UpdateGraph(idx);
}

void RemoveTiles(int idx) {
    if(idx == -1) return;
    if (tiles[idx].type == white || tiles[idx].type == black) return;
    bool noNeighbours = true;
    for (int neighbours : graph[idx]) {
        if (neighbours == -1) continue;
        if (tiles[neighbours].type == white || tiles[neighbours].type == black) {
            noNeighbours = false;
        }
    }
    if (noNeighbours && tiles.size() > 7) {
        DeleteTile(idx);
    }
}

void FullGraphUpdate() {
    for (int i = 0; i < graph.size(); i++) {
        UpdateGraph(i);
    }
}

void UpdateNeighbours(int i) {
    for (int j = 0; j <= 7;j++) {
        int neigh = graph[i][j];
        if (neigh != -1) {
            UpdateGraph(neigh);
        }
    }
}

void MoveTiles(int i) {
    SwapPositions(i, selectedIndex);
    graph[i] = { -1,-1,-1,-1,-1,-1,-1,-1 };
    graph[selectedIndex] = { -1,-1,-1,-1,-1,-1,-1,-1 };
    UpdateGraph(i);
    UpdateGraph(selectedIndex);
    CreateTiles(i);
    CreateTiles(selectedIndex);
    for (int j = 1; j < 7; j++) {
        if (graph[i][j] != -1) {
            RemoveTiles(graph[i][j]);
        }
    }
    RemoveTiles(i);
    tiles[selectedIndex].image.setPosition({ view_height + tiles[selectedIndex].x + 0.f,view_height / 2 + tiles[selectedIndex].y - 5.f });
}

void UpdateNumbers() {
    for (int i = 0; i < graph.size(); i++) {
        tiles[i].text.setString(std::to_string(i));
        tiles[i].text.setPosition(view_height + tiles[i].x - 15.0f, view_height / 2 + tiles[i].y - 30.0f);
    }
}

//bool HasNeighbours(int i, int otherI) {
//    for (int j = 1; j < 7; j++) {
//        if (graph[i][j] == -1) continue;
//        if ((tiles[graph[i][j]].type == white || tiles[graph[i][j]].type == black) && graph[i][j] != otherI) {
//            return true;
//        }
//    }
//    return false;
//}

//void DFS(int src, std::vector<bool>& visited) {
//    std::stack<int>s;
//    s.push(src);
//    while (!s.empty()) {
//        int curr = s.top();
//        s.pop();
//        if (visited[curr]) continue;
//        visited[curr] = true;
//        for (int neigh : graph[curr]) {
//            if (neigh != -1 && !visited[neigh] && tiles[neigh].type != empty) {
//                s.push(neigh);
//            }
//        }
//    }
//}

//bool Connected(int src) {
//    if (graph[src][7] != -1) return false;
//    if (graph[src][0] != -1) return true;
//    std::vector<bool>visited(graph.size(), false);
//    visited[src] = true;
//    int islands = 0;
//
//    for (int i = 0; i < graph.size(); i++) {
//        if (visited[i] || tiles[i].type == empty || tiles[i].type == removed) continue;
//        islands++;
//        DFS(i, visited);
//    }
//    if (islands > 1) return false;
//    return true;
//}


void BeetleUp(int i) {
    tiles[selectedIndex].hexZ = tiles[i].hexZ + 1;
    std::cout << "Tile " << selectedIndex << " climbing " << tiles[i].hexZ << "\n";
    for (int j = 1; j < 7; j++) {
        int neigh = graph[selectedIndex][j];
            std::cout << neigh << std::endl;
        if (neigh != -1 && !HasNeighbours(neigh, selectedIndex)) {
            DeleteTile(neigh);
        }
    }

    graph[selectedIndex].assign(8, -1);
    graph[selectedIndex][0] = i;
    graph[i][7] = selectedIndex;
    tiles[selectedIndex].x = tiles[i].x;
    tiles[selectedIndex].y = tiles[i].y;
    tiles[selectedIndex].hexX = tiles[i].hexX;
    tiles[selectedIndex].hexY = tiles[i].hexY;
    tiles[selectedIndex].tile.setPosition(view_height + tiles[selectedIndex].x, view_height / 2 + tiles[selectedIndex].y);
    tiles[selectedIndex].image.setPosition({ view_height + tiles[selectedIndex].x + 0.f,
    view_height / 2 + tiles[selectedIndex].y - 5.f });

    UpdateGraph(selectedIndex);
    CreateTiles(selectedIndex);
    UpdateNeighbours(selectedIndex);
}
void BeetleSlide(int i) {
    int prev = graph[selectedIndex][0];
    tiles[selectedIndex].hexZ = tiles[i].hexZ + 1;
    tiles[selectedIndex].x = tiles[i].x;
    tiles[selectedIndex].y = tiles[i].y;
    tiles[selectedIndex].hexX = tiles[i].hexX;
    tiles[selectedIndex].hexY = tiles[i].hexY;
    tiles[selectedIndex].tile.setPosition(view_height + tiles[selectedIndex].x, view_height / 2 + tiles[selectedIndex].y);
    tiles[selectedIndex].image.setPosition({ view_height + tiles[selectedIndex].x + 0.f,
    view_height / 2 + tiles[selectedIndex].y - 5.f });

    UpdateGraph(prev);
    UpdateGraph(selectedIndex);
    UpdateNeighbours(selectedIndex);
}
void BeetleDown(int i) {
    tiles[selectedIndex].hexZ = 0;
    int prev = graph[selectedIndex][0];

    tiles[selectedIndex].x = tiles[i].x;
    tiles[selectedIndex].y = tiles[i].y;
    tiles[selectedIndex].hexX = tiles[i].hexX;
    tiles[selectedIndex].hexY = tiles[i].hexY;
    tiles[selectedIndex].tile.setPosition(view_height + tiles[selectedIndex].x, view_height / 2 + tiles[selectedIndex].y);
    tiles[selectedIndex].image.setPosition({ view_height + tiles[selectedIndex].x + 0.f,
    view_height / 2 + tiles[selectedIndex].y - 5.f });

    DeleteTile(i);
    UpdateGraph(prev);
    UpdateGraph(selectedIndex);
    CreateTiles(selectedIndex);
    UpdateNeighbours(selectedIndex);
}

void ResizeView(sf::RenderWindow& window, sf::View& view)
{
    float aspectRatio = float(window.getSize().x) / float(window.getSize().y);
    view.setSize(view_height * aspectRatio * board_width, view_height);
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(view_height * 2, view_height), "Hive",
        sf::Style::Close | sf::Style::Titlebar | sf::Style::Resize /*| sf::Style::Fullscreen*/);
    sf::View view(sf::Vector2f(view_height, view_height / 2), sf::Vector2f(2 * view_height * board_width, view_height));
    sf::View sidebar(sf::Vector2f(2 * view_height * board_width, view_height / 2), sf::Vector2f(2 * view_height, view_height));
    sidebar.setViewport(sf::FloatRect(board_width, 0.f, 1.0f - board_width, 1.f));
    window.setView(view);

#pragma region Loading insect textures
    sf::Texture white_ant, white_grasshopper, black_ant, black_grasshopper,white_queen,black_queen,white_spider,black_spider,white_beetle,black_beetle,
        white_ladybug, black_ladybug, white_mosquito, black_mosquito, white_pillbug, black_pillbug;
    white_ant.loadFromFile(RESOURCES_PATH "white_ant.png");
    white_grasshopper.loadFromFile(RESOURCES_PATH "white_grasshopper.png");
    white_queen.loadFromFile(RESOURCES_PATH "white_queen.png");
    white_spider.loadFromFile(RESOURCES_PATH "white_spider.png");
    white_beetle.loadFromFile(RESOURCES_PATH "white_beetle.png");
    white_ladybug.loadFromFile(RESOURCES_PATH "white_ladybug.png");
    white_mosquito.loadFromFile(RESOURCES_PATH "white_mosquito.png");
    white_pillbug.loadFromFile(RESOURCES_PATH "white_pillbug.png");

    black_ant.loadFromFile(RESOURCES_PATH "black_ant.png");
    black_grasshopper.loadFromFile(RESOURCES_PATH "black_grasshopper.png");
    black_queen.loadFromFile(RESOURCES_PATH "black_queen.png");
    black_spider.loadFromFile(RESOURCES_PATH "black_spider.png");
    black_beetle.loadFromFile(RESOURCES_PATH "black_beetle.png");
    black_ladybug.loadFromFile(RESOURCES_PATH "black_ladybug.png");
    black_mosquito.loadFromFile(RESOURCES_PATH "black_mosquito.png");
    black_pillbug.loadFromFile(RESOURCES_PATH "black_pillbug.png");
#pragma endregion

    tiles.reserve(10);
    tiles.emplace_back(Tile(0.0f, 0.0f, r, 0, empty));

    graph.resize(1);
    graph[0].assign(8, -1);

    sf::RectangleShape counter({ 50.f,50.f });
    counter.setPosition({ 0.f,0.f });
    counter.setOutlineThickness(5.f);
    counter.setOutlineColor(sf::Color::Green);
    counter.setFillColor(sf::Color::White);

    sf::Vector2u ws = window.getSize();
    float sidebarPixelWidth = ws.x * (1.0f - board_width);
    float sidebarPixelHeight = (float)ws.y;
    sidebar.setSize(sidebarPixelWidth, sidebarPixelHeight);
    sidebar.setCenter(sidebarPixelWidth / 2.f, sidebarPixelHeight / 2.f);
    sf::RectangleShape bg;
    bg.setSize(sidebar.getSize());
    bg.setFillColor(sf::Color::Red);
    sf::Vector2f center = sidebar.getCenter();
    sf::Vector2f size = sidebar.getSize();
    //bg.setPosition(center.x - size.x / 2.f, center.y - size.y / 2.f);
    bg.setPosition(0.0f,0.0f);

    sf::RectangleShape background;
    background.setSize({ 20000.0f,20000.0f });
    background.setPosition({ view_height - 10000.0f, view_height / 2 - 10000.0f });
    sf::Texture wood;
    //wood.loadFromFile(RESOURCES_PATH "green-thatch-tileable-texture.jpg");
    wood.loadFromFile(RESOURCES_PATH "subtle_website_background_134.jpg");
    wood.setRepeated(true);
    wood.setSmooth(true);
    background.setTexture(&wood);
    sf::Vector2f bgSize = background.getSize();
    background.setTextureRect(sf::IntRect(0, 0, (int)bgSize.x/5, (int)bgSize.y/5));

    font.loadFromFile(RESOURCES_PATH "arial.ttf");
    sf::Text text;
    text.setFont(font);
    text.setString("Hello");
    text.setCharacterSize(48);
    text.setFillColor(sf::Color::Black);
    text.setPosition(100.f, 100.f);

    sf::Clock clock;

    const float zoomStep = 0.9f;
    float mouseScroll = 0, minScr = -15, maxScr = 0;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            switch (event.type)
            {
            case event.Closed:
                window.close();
                break;
            case event.Resized:
                ResizeView(window, view);
                sf::Vector2u ws = window.getSize();
                float sidebarPixelWidth = ws.x * (1.0f - board_width);
                float sidebarPixelHeight = (float)ws.y;
                sidebar.setSize(sidebarPixelWidth, sidebarPixelHeight);
                sidebar.setCenter(sidebarPixelWidth / 2.f, sidebarPixelHeight / 2.f);
                mouseScroll = 0;
                break;
            }

            if (event.type == sf::Event::MouseWheelScrolled &&
                event.mouseWheelScroll.wheel == sf::Mouse::VerticalWheel) {
                int windowX = window.getSize().x * board_width;
                sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
                std::cout << windowX<<" "<<pixelPos.x << std::endl;
                if (pixelPos.x < windowX) {
                    sf::Vector2f beforeZoom = window.mapPixelToCoords(pixelPos, view);
                    //std::cout << "Mouse: "<<beforeZoom.x << " " << beforeZoom.y << std::endl;
                    mouseScroll += event.mouseWheelScroll.delta;
                    if (mouseScroll > maxScr) mouseScroll = maxScr;
                    if (mouseScroll < minScr) mouseScroll = minScr;
                    if (mouseScroll < maxScr && mouseScroll > minScr) {
                        if (event.mouseWheelScroll.delta > 0)
                            view.zoom(zoomStep);
                        else if (event.mouseWheelScroll.delta < 0)
                            view.zoom(1.f / zoomStep);
                        sf::Vector2f afterZoom = window.mapPixelToCoords(pixelPos, view);
                        sf::Vector2f offset = beforeZoom - afterZoom;
                        view.move(offset);
                    }

                }
                else {
                    if (event.mouseWheelScroll.delta > 0) {
                        std::cout << "Positive " << event.mouseWheelScroll.delta << std::endl;
                    }
                    else {
                        std::cout << "Negative " << event.mouseWheelScroll.delta << std::endl;
                    }
                    sidebar.move({ 0.0f, event.mouseWheelScroll.delta * -10 });
                }
            }

            for (int i = 0; i < tiles.size(); i++)
            {
//Tile clicked
                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && tiles[i].HoveringOver(window)) {
                    std::cout << "Tile " << i << " ";
                    for (int neigh = 0; neigh <= 7; neigh++) {
                        std::cout << graph[i][neigh] << " ";
                    }
                    std::cout << "HexX: " << tiles[i].hexX;
                    std::cout << " HexY: " << tiles[i].hexY;
                    std::cout << " HexZ: " << tiles[i].hexZ << std::endl;
                }

                if (graph[i][7] != -1 || tiles[i].type == removed) continue;
                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && tiles[i].HoveringOver(window) && showStack == -1){
                    if (tiles[i].hexZ > 0) {
                        showStack = i;
                        while (graph[showStack][0] != -1) {
                            tiles[showStack].y -= 1.4 * tiles[showStack].h * tiles[showStack].hexZ;
                            tiles[showStack].tile.setPosition({ view_height + tiles[showStack].x, view_height / 2 + tiles[showStack].y });
                            tiles[showStack].image.setPosition({ view_height + tiles[showStack].x + 0.f,view_height / 2 + tiles[showStack].y - 5.f });
                            showStack = graph[showStack][0];
                        }
                        showStack = i;
                    }
                    UpdateNumbers();
                    //UpdateGraph(i);
                }
                if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && showStack != -1) {
                    while (graph[showStack][0] != -1) {
                        tiles[showStack].y += 1.4 * tiles[showStack].h * tiles[showStack].hexZ;
                        tiles[showStack].tile.setPosition({ view_height + tiles[showStack].x, view_height / 2 + tiles[showStack].y });
                        tiles[showStack].image.setPosition({ view_height + tiles[showStack].x + 0.f,view_height / 2 + tiles[showStack].y - 5.f });
                        showStack = graph[showStack][0];
                    }
                    showStack = -1;
                }
                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && tiles[i].HoveringOver(window)) {
//Tile -> tile
                    if (selectedIndex != -1 && pb_tiles.count(i)) {
                        if (selectedIndex != i) {
                            moves.clear();
                            for (int t : pb_empty) {
                                moves.insert(t);
                            }
                            selectedIndex = i;
                        }
                        else {
                            selectedIndex = -1;
                            pb_tiles.clear();
                            pb_empty.clear();
                            activePillbug = -1;
                        }
                    }
                    else if (selectedIndex != -1 && tiles[i].type != empty && i != selectedIndex && moves.count(i)) {
                            if (tiles[selectedIndex].hexZ == 0) {
                                BeetleUp(i);
                            }
                            else {
                                BeetleSlide(i);
                            }
                            movesCount++;
                            prevMove = selectedIndex;
                            pillbugMove = -1;
                            selectedIndex = -1;
                            moves.clear();
                    }
                    else if (tiles[i].type == (movesCount + 1) % 2 + 1) {
//Selecting tile                    
                        if (selectedIndex != i) {
                            selectedIndex = i;
                            moves.clear();
                            pb_tiles.clear();
                            pb_empty.clear();
                            activePillbug = -1;
                            if ((Connected(selectedIndex) || tiles[selectedIndex].hexZ > 0) && selectedIndex != pillbugMove) {
                                switch (tiles[selectedIndex].insectType) {
                                case 0:
                                    MoveQueen(selectedIndex);
                                    break;
                                case 1:
                                    MoveAnt(selectedIndex);
                                    break;
                                case 2:
                                    MoveGrasshopper(selectedIndex);
                                    break;
                                case 3:
                                    MoveSpider(selectedIndex);
                                    break;
                                case 4:
                                    MoveBeetle(selectedIndex);
                                    break;
                                case 5:
                                    MoveLadybug(selectedIndex);
                                    break;
                                case 6:
                                    MoveMosquito(selectedIndex,activePillbug);
                                    break;
                                case 7:
                                    MoveQueen(selectedIndex);
                                    break;
                                }
                            }
                            if (tiles[selectedIndex].insectType == mosquito) {
                                for (int j = 1; j < 7; j++) {
                                    int neigh = graph[selectedIndex][j];
                                    if (tiles[neigh].insectType == pillbug) {
                                        activePillbug = selectedIndex;
                                    }
                                }
                            }
                            if (tiles[selectedIndex].insectType == pillbug) {
                                activePillbug = selectedIndex;
                            }
                            if (activePillbug == selectedIndex) {
                                MovePillbug(activePillbug,prevMove,pillbugMove);
                            }
                        } else {
                            selectedIndex = -1;
                            activePillbug = -1;
                            moves.clear();
                            pb_tiles.clear();
                            pb_empty.clear();
                        }

                    }
                    else if (selectedIndex != -1 && tiles[i].type == empty) {
//Tile -> empty
                        if (tiles[selectedIndex].hexZ > 0 && moves.count(i)) {
                            BeetleDown(i);
                            prevMove = selectedIndex;
                            pillbugMove = -1;
                            selectedIndex = -1;
                            movesCount++;
                            moves.clear();
                        }
                        else if (moves.count(i)) {
//Moving tile
                            MoveTiles(i);
                            prevMove = selectedIndex;
                            if (activePillbug != -1) {
                                pillbugMove = selectedIndex;
                            }
                            else {
                                pillbugMove = -1;
                            }
                            selectedIndex = -1;
                            activePillbug = -1;
                            movesCount++;
                            moves.clear();
                            pb_tiles.clear();
                            pb_empty.clear();
                        }

                    }
                    else if (tiles[i].type == empty) {
//Adding new tiles
                        bool placeable = true;
                        for (int j = 1; j < 7; j++) {
                            if (graph[i][j] != -1) {
                                if (tiles[graph[i][j]].type == movesCount % 2 + 1) {
                                    placeable = false;
                                    break;
                                }
                            }
                        }
                        if (placeable || movesCount <= 2) {
                            tiles[i].type = (movesCount + 1) % 2 + 1;
                            prevMove = -1;
                            pillbugMove = -1;
                            CreateTiles(i);
                            if (movesCount % 2 == 1) {
                                switch (insect) {
                                case 0:
                                    tiles[i].SetTexture(&white_queen);
                                    tiles[i].insectType = 0;
                                    break;
                                case 1:
                                    tiles[i].SetTexture(&white_ant);
                                    tiles[i].insectType = 1;
                                    break;
                                case 2:
                                    tiles[i].SetTexture(&white_grasshopper);
                                    tiles[i].insectType = 2;
                                    break;
                                case 3:
                                    tiles[i].SetTexture(&white_spider);
                                    tiles[i].insectType = 3;
                                    break;
                                case 4:
                                    tiles[i].SetTexture(&white_beetle);
                                    tiles[i].insectType = 4;
                                    break;
                                case 5:
                                    tiles[i].SetTexture(&white_ladybug);
                                    tiles[i].insectType = 5;
                                    break;
                                case 6:
                                    tiles[i].SetTexture(&white_mosquito);
                                    tiles[i].insectType = 6;
                                    break;
                                case 7:
                                    tiles[i].SetTexture(&white_pillbug);
                                    tiles[i].insectType = 7;
                                    break;
                                }
                            }
                            else {
                                switch (insect) {
                                case 0:
                                    tiles[i].SetTexture(&black_queen);
                                    tiles[i].insectType = 0;
                                    break;
                                case 1:
                                    tiles[i].SetTexture(&black_ant);
                                    tiles[i].insectType = 1;
                                    break;
                                case 2:
                                    tiles[i].SetTexture(&black_grasshopper);
                                    tiles[i].insectType = 2;
                                    break;
                                case 3:
                                    tiles[i].SetTexture(&black_spider);
                                    tiles[i].insectType = 3;
                                    break;
                                case 4:
                                    tiles[i].SetTexture(&black_beetle);
                                    tiles[i].insectType = 4;
                                    break;
                                case 5:
                                    tiles[i].SetTexture(&black_ladybug);
                                    tiles[i].insectType = 5;
                                    break;
                                case 6:
                                    tiles[i].SetTexture(&black_mosquito);
                                    tiles[i].insectType = 6;
                                    break;
                                case 7:
                                    tiles[i].SetTexture(&black_pillbug);
                                    tiles[i].insectType = 7;
                                    break;
                                }
                            }
                            movesCount++;
                            selectedIndex = -1;
                        }
                    } 

                }
            }

#pragma region Change Insect
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num0))
                {
                    insect = queen;
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
                {
                    insect = ant;
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
                {
                    insect = grasshopper;
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
                {
                    insect = spider;
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num4))
                {
                    insect = beetle;
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num5))
                {
                    insect = ladybug;
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num6))
                {
                    insect = mosquito;
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num7))
                {
                    insect = pillbug;
                }
#pragma endregion

        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::B)) {
            text.setString("Break");
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P) && !keyP) {
            keyP = true;
            for (Tile& thisT : tiles) {
                std::cout  << thisT.x << " " << thisT.x << " " << thisT.hexX << " " << thisT.hexY  << std::endl;
                float newX = thisT.hexX * 1.5f * thisT.r;
                float newY = thisT.hexY * -1.5f * thisT.r;
                std::cout << newX << " " << newY << std::endl;
                std::cout << std::endl;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L)) {
#ifdef _WIN32
            system("start https://hivegame.com/download/rules.pdf");
#elif __APPLE__
            system("open https://hivegame.com/download/rules.pdf");
#else
            system("xdg-open https://hivegame.com/download/rules.pdf");
#endif
        }
        UpdateNumbers();
        //if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
        //    moves.clear();
        //    pb_tiles.clear();
        //    pb_empty.clear();
        //    activePillbug = -1;
        //    if (Connected(selectedIndex) || tiles[selectedIndex].hexZ > 0) {
        //        switch (tiles[selectedIndex].insectType) {
        //        case 0:
        //            MoveQueen(selectedIndex);
        //            break;
        //        case 1:
        //            MoveAnt(selectedIndex);
        //            break;
        //        case 2:
        //            MoveGrasshopper(selectedIndex);
        //            break;
        //        case 3:
        //            MoveSpider(selectedIndex);
        //            break;
        //        case 4:
        //            MoveBeetle(selectedIndex);
        //            break;
        //        case 5:
        //            MoveLadybug(selectedIndex);
        //            break;
        //        case 6:
        //            MoveMosquito(selectedIndex,activePillbug);
        //            break;
        //        case 7:
        //            MoveQueen(selectedIndex);
        //            activePillbug = selectedIndex;
        //            break;
        //        }
        //        if (activePillbug == selectedIndex) {
        //            MovePillbug(activePillbug, prevMove, pillbugMove);
        //        }
        //    }
        //}

        text.setString(std::to_string(pillbugMove));
        if (prevMove != -1) {
            //std::cout << prevMove << std::endl;

        }
        if (movesCount % 2 == 1) {
            counter.setFillColor(sf::Color::White);
        }
        else {
            counter.setFillColor(sf::Color::Black);
        }

        sf::Time deltaTime = clock.restart();
        float deltaTimeSeconds = deltaTime.asSeconds();
        deltaTimeSeconds = std::min(deltaTimeSeconds, 1.f);
        deltaTimeSeconds = std::max(deltaTimeSeconds, 0.f);

        window.clear(sf::Color::Black);
        view.setViewport(sf::FloatRect({ 0.0f,0.0f }, { board_width,1.0f }));

        window.setView(view);
        window.draw(background);
        std::vector<std::pair<int,int>> drawOrder;
        for (int i = 0; i < tiles.size(); i++) {
            drawOrder.push_back({tiles[i].hexZ,tiles[i].index});
        }
        sort(drawOrder.begin(), drawOrder.end());
        for (int i=0;i<tiles.size();i++)
        {
            tiles[drawOrder[i].second].Draw(window);
        }
        window.draw(counter);
        window.draw(text);
        window.setView(sidebar);
        window.draw(bg);
        window.setView(view);
        window.display();
    }

    return 0;
}