#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <array>
#include <stack>
#include <unordered_set>
#include <iomanip>
#include <utility>
#include <queue>
#include "Tile.h"
#include "Moves.h"
#include "Sidebar.h"
#include "Button.h"


std::vector<std::vector<int>> graph;
std::vector<Tile> tiles;
std::vector<int> available;
std::unordered_set<int>moves;
std::unordered_set<int>pb_empty;
std::unordered_set<int>pb_tiles;
sf::Texture textures[16];
std::array<int,16>insectCount = { 1,3,3,2,2,1,1,1,1,3,3,2,2,1,1,1 };

int showStack = -1;
const float board_width = 0.9f;
const float sidebar_width = 1 - board_width;
const float view_height = 800.0f;
float r = 100.0f;
int movesCount = 1;
int insect = 1;
int selectedIndex = -1;
int activePillbug = -1, prevMove = -1, pillbugMove = -1;

bool startGame = false;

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

struct SaveData {
    int hexX = 0, hexY = 0, hexZ = 0;
    int tileType = 0,insectType = 0;
};
std::vector<SaveData> save(4);

void PrintGraph() {
    std::cout << "Graph size:" << graph.size() << " Tiles size: " << tiles.size() << std::endl;

    for (int i = 0; i < graph.size(); i++) {
        std::cout << "Node " << i << std::endl;
        for (int j = 0; j < graph[i].size(); ++j) {
            std::cout << "Neighbour " << graph[i][j] << std::endl;
        }
    }
}
void UpdateNumbers() {
    for (int i = 0; i < graph.size(); i++) {
        tiles[i].text.setString(std::to_string(i));
        tiles[i].text.setPosition(view_height + tiles[i].x - 15.0f, view_height / 2 + tiles[i].y - 30.0f);
    }
}


void SaveGame() {

    std::vector<SaveData>tileData(tiles.size());
    for (int i = 0; i < tiles.size(); i++) {
        tileData[i].hexX = tiles[i].hexX;
        tileData[i].hexY = tiles[i].hexY;
        tileData[i].hexZ = tiles[i].hexZ;
        tileData[i].tileType = tiles[i].type;
        tileData[i].insectType = tiles[i].insectType;
    }


    std::ofstream saveFile;
    saveFile.open("save.bin", std::ios::binary);
    if (!saveFile) return;

    int tilesCount = tileData.size();

    saveFile.write(reinterpret_cast<const char*>(&movesCount), sizeof(movesCount));
    saveFile.write(reinterpret_cast<const char*>(&tilesCount), sizeof(tilesCount));
    saveFile.write(reinterpret_cast<const char*>(tileData.data()), sizeof(SaveData) * tilesCount);
}
void LoadGame(sf::Texture textures[16]) {
    std::vector<SaveData> tileData;
    std::ifstream loadFile;
    loadFile.open("save.bin", std::ios::binary);
    if (!loadFile) return;
    int tilesCount;

    loadFile.read(reinterpret_cast<char*>(&movesCount), sizeof(movesCount));
    loadFile.read(reinterpret_cast<char*>(&tilesCount), sizeof(tilesCount));
    tileData.resize(tilesCount);
    loadFile.read(reinterpret_cast<char*>(tileData.data()), sizeof(SaveData) * tilesCount);

    graph.clear();
    graph.resize(tilesCount);
    tiles.clear();
    tiles.reserve(tilesCount);

    for (int i = 0; i < tilesCount; i++) {
        tiles.emplace_back(Tile(tileData[i].hexX, tileData[i].hexY, tileData[i].hexZ, 
            tileData[i].tileType, tileData[i].insectType,i));
        if (tileData[i].tileType == white || tileData[i].tileType == black) {
            tiles[i].SetTexture(&textures[(tileData[i].tileType-1) * 8 + tileData[i].insectType]);
            insectCount[(tileData[i].tileType - 1) * 8 + tileData[i].insectType]--;
        }
    }
    for (int i = 0; i < tilesCount; i++) {
        graph[i].assign(8, -1);
    }
    FullGraphUpdate();


}

void ResizeView(sf::RenderWindow& window, sf::View& view)
{
    float aspectRatio = float(window.getSize().x) / float(window.getSize().y);
    view.setSize(view_height * aspectRatio * board_width, view_height);
}

bool TitleScreen(sf::RenderWindow& window,sf::View defView) {
    sf::View view = window.getView();
    window.setView(defView);
    sf::RectangleShape bg;
    bg.setSize({ window.getSize().x*1.f, window.getSize().y*1.f});
    bg.setPosition(0.f,0.f);
    bg.setFillColor({ 233, 234, 236, 255 });

    Button gameOn;
    gameOn.setSize(300.f, 100.f);
    gameOn.setPosition( window.getSize().x/2.f - gameOn.getSize().x/2.f, window.getSize().y / 2.f - gameOn.getSize().y/2.f);
    gameOn.setText("New game",font, 50.f);
    gameOn.setColor({ 251,225,52,255 });

    Button rules(gameOn,"Rules");
    //rules.setSize(300.f, 100.f);
    rules.setPosition(window.getSize().x / 2.f - gameOn.getSize().x / 2.f, window.getSize().y / 2.f + gameOn.getSize().y / 1.5f);
    //rules.setText("Rules", font, 50.f);
    //rules.setColor({ 251,225,52,255 });


    Button loadGame(gameOn, "Load game");
    loadGame.setPosition(window.getSize().x / 2.f - gameOn.getSize().x / 2.f, window.getSize().y / 2.f - gameOn.getSize().y *1.7f);


    while (!startGame) {
        sf::Event event;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
            startGame = true;
            return 1;
        }
        while (window.pollEvent(event))
        {
            switch (event.type)
            {
            case event.Closed:
                window.close();
                return 0;
            case event.Resized:
                ResizeView(window, defView);
                break;
            }
            if (event.type == sf::Event::MouseButtonReleased) {
                if (gameOn.hovering(window, defView)) {
                    startGame = true;
                    return 1;
                }
                if (rules.hovering(window, defView)) {

#ifdef _WIN32
                    system("start https://hivegame.com/download/rules.pdf");
#elif __APPLE__
                    system("open https://hivegame.com/download/rules.pdf");
#else
                    system("xdg-open https://hivegame.com/download/rules.pdf");
#endif
                }
                if (loadGame.hovering(window, defView)) {
                    std::cout << "Load game" << std::endl;
                    LoadGame(textures);
                    startGame = true;
                    return 1;
                }
            }
        }
        int a = 5;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::B)) {
            a = 6;
        }

        window.clear(sf::Color::Black);
        window.draw(bg);
        loadGame.Draw(window, defView);
        gameOn.Draw(window,defView);
        rules.Draw(window,defView);
        window.display();
    }
    return 1;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(view_height * 2, view_height), "Hive",
        sf::Style::Close | sf::Style::Titlebar | sf::Style::Resize /*| sf::Style::Fullscreen*/);
    sf::View view(sf::Vector2f(view_height, view_height / 2), sf::Vector2f(2 * view_height * board_width, view_height));
    window.setView(view);
    sf::View defView = view;

    font.loadFromFile(RESOURCES_PATH "arial.ttf");
#pragma region Loading insect textures
    std::string colors[2] = { "white","black" };
    std::string insects[8] = { "queen","ant","grasshopper","spider","beetle","ladybug","mosquito","pillbug"};
    for (int i = 0; i < 16; i++) {
        std::string fileName = colors[i / 8] + "_" + insects[i % 8] + ".png";
        textures[i].loadFromFile(RESOURCES_PATH + fileName);
    }
#pragma endregion

    window.setView(view);

    tiles.reserve(10);
    tiles.emplace_back(Tile(0.0f, 0.0f, r, 0, empty));

    graph.resize(1);
    graph[0].assign(8, -1);
   

    if (!TitleScreen(window,defView)) {
        return 0;
    }


    Sidebar sidebar(window,sidebar_width);
    sidebar.Resize(window);
    for (int i = 0; i < 16; i++) {
        sidebar.addItem(i / 8, i % 8,insectCount[i], &textures[i]);
    }

#pragma region Background and buttons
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

    bool toggle = false;
    //button.setToggle(&toggle);
    Button quitGame;
    quitGame.setSize(200.f, 75.f);
    quitGame.setPosition(window.getSize().x / 12.f ,window.getSize().y - 100.f);
    quitGame.setText("Quit game", font, 30.f);
    quitGame.text.setFillColor({ 233, 234, 236, 255 });
    quitGame.setColor({0,41,107,255});

    Button saveGame;
    saveGame.setSize(200.f, 75.f);
    saveGame.setPosition(window.getSize().x / 12.f, window.getSize().y - 200.f);
    saveGame.setText("Save game", font, 30.f);
    saveGame.text.setFillColor({ 233, 234, 236, 255 });
    saveGame.setColor({ 0,41,107,255 });


    sf::Text text;
    text.setFont(font);
    text.setString(std::to_string(toggle));
    text.setCharacterSize(48);
    text.setFillColor(sf::Color::Black);
    text.setPosition(100.f, 100.f);

    sf::CircleShape debug(30.f);
    debug.setFillColor(sf::Color::Red);
    debug.setOrigin({ 30.f,30.f });
    debug.setPosition({ view_height,view_height/2.f });
#pragma endregion

    sf::Clock clock;

    const float zoomStep = 0.9f;
    float mouseScroll = 0, minScr = -15, maxScr = 0;

    while (window.isOpen())
    {
        sf::Event event;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
            startGame = true;
        }
        while (window.pollEvent(event))
        {
            switch (event.type)
            {
            case event.Closed:
                window.close();
                break;
            case event.Resized:
                ResizeView(window, view);
                sidebar.Resize(window);
                mouseScroll = 0;
                break;
            }
//Zoom / Scroll sidebar
            if (!startGame) continue;
            if (event.type == sf::Event::MouseWheelScrolled &&
                event.mouseWheelScroll.wheel == sf::Mouse::VerticalWheel) {
                int windowX = window.getSize().x * board_width;
                sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
                if (pixelPos.x < windowX) {
                    sf::Vector2f beforeZoom = window.mapPixelToCoords(pixelPos, view);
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
                    sidebar.Scroll(event.mouseWheelScroll.delta * -40.f);
                }
            }
#pragma region Game logic

            for (int i = 0; i < tiles.size(); i++)
            {
//Print info 
                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && tiles[i].HoveringOver(window)) {
                    //sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    //mousePos.x -= view_height;
                    //mousePos.y -= view_height / 2;
                    //std::cout << sf::Mouse::getPosition().x<< " " << sf::Mouse::getPosition().y << std::endl;
                    //std::cout << mousePos.x<< " " << mousePos.y << std::endl;
                    std::cout << "Tile " << i << " ";
                    for (int neigh = 0; neigh <= 7; neigh++) {
                        std::cout << graph[i][neigh] << " ";
                    }
                    std::cout << "HexX: " << tiles[i].hexX;
                    std::cout << " HexY: " << tiles[i].hexY;
                    std::cout << " HexZ: " << tiles[i].hexZ << std::endl;
                }

                if (graph[i][7] != -1 || tiles[i].type == removed) continue;
//Stacked tiles preview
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
                    bool color = (movesCount + 1) % 2;
                    if (insectCount[color * 8] == 0) {


    //Pillbug available moves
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
    //Beetle up/slide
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
    //Move pillbug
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
    //Beetle down or move tiles
                        else if (selectedIndex != -1 && tiles[i].type == empty) {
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
                    }
//Add new tiles
                    if (tiles[i].type == empty) {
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
                            bool color = (movesCount+1) % 2;
                            int insectI = color * 8 + insect;
                            if (insectCount[insectI]) {
                                tiles[i].type = (movesCount + 1) % 2 + 1;
                                prevMove = -1;
                                pillbugMove = -1;
                                CreateTiles(i);
                                tiles[i].SetTexture(&textures[insectI]);
                                tiles[i].insectType = insect;
                                insectCount[insectI]--;
                                sidebar.SubstractItem(insectI);

                                movesCount++;
                                selectedIndex = -1;

                            }
                        }
                    } 
                }
            }
#pragma endregion

#pragma region Change Insect
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num0) && movesCount > 2)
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
                if ((movesCount == 7 && insectCount[0] == 1) || (movesCount == 8 && insectCount[8] == 1)) {
                    insect = queen;
                }
#pragma endregion
                if (startGame) {
                    if (event.type == sf::Event::MouseButtonReleased) {
                        if (saveGame.hovering(window, defView)) {
                            SaveGame();
                            std::cout << "Saving game" << std::endl;
                        }
                        if (quitGame.hovering(window, defView)) {
                            startGame = false;
                            graph.clear();
                            tiles.clear();
                            selectedIndex = -1;
                            movesCount = 1;
                            available.clear();
                            moves.clear();
                            pb_empty.clear();
                            pb_tiles.clear();
                            activePillbug = -1;
                            prevMove = -1;
                            pillbugMove = -1;
                            tiles.reserve(10);
                            tiles.emplace_back(Tile(0.0f, 0.0f, r, 0, empty));

                            graph.resize(1);
                            graph[0].assign(8, -1);
                            insectCount = { 1,3,3,2,2,1,1,1,1,3,3,2,2,1,1,1 };
                            for (int i = 0; i < 16; i++) {
                                sidebar.SetItem(i, insectCount[i]);
                            }
                            if (!TitleScreen(window, defView)) {
                                return 0;
                            }
                            window.setView(view);
                        }
                    }
                }
        }

        int a = 5;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::B)) {
            a = 6;
        }

        UpdateNumbers();

        text.setString(std::to_string(toggle));
        window.clear(sf::Color::Black);
        if (startGame) {
            bool color = (movesCount + 1) % 2;
            sidebar.Shift(color);

            sf::Time deltaTime = clock.restart();
            float deltaTimeSeconds = deltaTime.asSeconds();
            deltaTimeSeconds = std::min(deltaTimeSeconds, 1.f);
            deltaTimeSeconds = std::max(deltaTimeSeconds, 0.f);

            view.setViewport(sf::FloatRect({ 0.0f,0.0f }, { board_width,1.0f }));

            window.setView(view);
            window.draw(background);
            std::vector<std::pair<int, int>> drawOrder;
            for (int i = 0; i < tiles.size(); i++) {
                drawOrder.push_back({ tiles[i].hexZ,tiles[i].index });
            }
            sort(drawOrder.begin(), drawOrder.end());
            for (int i = 0; i < tiles.size(); i++)
            {
                tiles[drawOrder[i].second].Draw(window);
            }
            window.draw(text);

            window.setView(defView);
            quitGame.Draw(window,defView);
            saveGame.Draw(window,defView);
            window.setView(view);
            //window.draw(debug);
            sidebar.Draw(window);
        }
        window.display();
    }

    return 0;
}