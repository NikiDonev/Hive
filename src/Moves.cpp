#include <vector>
#include <unordered_set>
#include <stack>
#include <queue>
#include "Tile.h"

extern std::vector<std::vector<int>>graph;
extern std::unordered_set<int>moves;
extern std::vector<Tile>tiles;
extern std::vector<int>available;
extern std::unordered_set<int>pb_empty;
extern std::unordered_set<int>pb_tiles;


bool HasNeighbours(int i, int otherI) {
    for (int j = 1; j < 7; j++) {
        if (graph[i][j] == -1) continue;
        if ((tiles[graph[i][j]].type == white || tiles[graph[i][j]].type == black) && graph[i][j] != otherI) {
            return true;
        }
    }
    return false;
}

void UpdateGraph(int idx) {
    if (idx < 0 || idx >= graph.size()) {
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
                }
                else if (otherT.hexZ == thisT.hexZ + 1) {
                    graph[otherT.index][0] = thisT.index;
                    graph[thisT.index][7] = otherT.index;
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
                UpdateGraph(graph.size() - 1);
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
    int hX1 = tiles[index1].hexX, hY1 = tiles[index1].hexY;
    int hX2 = tiles[index2].hexX, hY2 = tiles[index2].hexY;
    tiles[index2].SetPosition(hX1, hY1);
    tiles[index1].SetPosition(hX2, hY2);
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
        if (graph[neighbour][placement] != idx) std::cout << "Wrong graph calculations " << idx << " " << neighbour << std::endl;
        graph[neighbour][placement] = -1;
    }
    UpdateGraph(idx);
}
void RemoveTiles(int idx) {
    if (idx == -1) return;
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
    for (int j = 0; j <= 7; j++) {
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
void BeetleUp(int i) {
    tiles[selectedIndex].hexZ = tiles[i].hexZ + 1;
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

    tiles[selectedIndex].SetPosition(tiles[i].hexX, tiles[i].hexY);

    UpdateGraph(selectedIndex);
    CreateTiles(selectedIndex);
    UpdateNeighbours(selectedIndex);
}
void BeetleSlide(int i) {
    int prev = graph[selectedIndex][0];
    tiles[selectedIndex].hexZ = tiles[i].hexZ + 1;

    tiles[selectedIndex].SetPosition(tiles[i].hexX, tiles[i].hexY);

    UpdateGraph(prev);
    UpdateGraph(selectedIndex);
    UpdateNeighbours(selectedIndex);
}
void BeetleDown(int i) {
    tiles[selectedIndex].hexZ = 0;
    int prev = graph[selectedIndex][0];

    tiles[selectedIndex].SetPosition(tiles[i].hexX, tiles[i].hexY);

    DeleteTile(i);
    UpdateGraph(prev);
    UpdateGraph(selectedIndex);
    CreateTiles(selectedIndex);
    UpdateNeighbours(selectedIndex);
}


void DFS(int src, std::vector<bool>& visited) {
    std::stack<int>s;
    s.push(src);
    while (!s.empty()) {
        int curr = s.top();
        s.pop();
        if (visited[curr]) continue;
        visited[curr] = true;
        for (int neigh : graph[curr]) {
            if (neigh != -1 && !visited[neigh] && tiles[neigh].type != empty) {
                s.push(neigh);
            }
        }
    }
}
bool Connected(int src) {
    if (graph[src][7] != -1) return false;
    if (graph[src][0] != -1) return true;
    std::vector<bool>visited(graph.size(), false);
    visited[src] = true;
    int islands = 0;

    for (int i = 0; i < graph.size(); i++) {
        if (visited[i] || tiles[i].type == empty || tiles[i].type == removed) continue;
        islands++;
        DFS(i, visited);
    }
    if (islands > 1) return false;
    return true;
}

void MoveQueen(int src) {
    for (int i = 1; i < 7; i++) {
        int neigh = graph[src][i];
        //Freedom to move rule
        int left = graph[src][(i + 4) % 6 + 1], right = graph[src][i % 6 + 1];
        if (left != -1 &&
            right != -1 &&
            tiles[left].type != empty &&
            tiles[right].type != empty &&
            tiles[neigh].type == empty) continue;
        if (neigh != -1 && tiles[neigh].type == empty && HasNeighbours(neigh, src)) {
            moves.insert(neigh);
        }
    }
}
void MoveAnt(int src) {
    std::stack<int>s;
    std::vector<bool>visited(graph.size(), false);
    s.push(src);
    while (!s.empty()) {
        int curr = s.top();
        s.pop();
        if (visited[curr]) continue;
        visited[curr] = true;
        if (curr != src) moves.insert(curr);
        for (int i = 1; i < 7; i++) {
            int neigh = graph[curr][i];
            //Freedom to move rule
            int left = graph[curr][(i + 4) % 6 + 1], right = graph[curr][i % 6 + 1];
            if (left != -1 &&
                right != -1 &&
                tiles[left].type != empty &&
                tiles[right].type != empty &&
                tiles[neigh].type == empty) continue;
            if (neigh != -1 && !visited[neigh] && tiles[neigh].type == empty && HasNeighbours(neigh, src)) {
                s.push(neigh);
            }
        }
    }

}
void MoveGrasshopper(int src) {
    for (int i = 1; i < 7; i++) {
        int next = graph[src][i];
        if (tiles[next].type == empty) continue;
        while (tiles[next].type != empty) {
            next = graph[next][i];
        }
        moves.insert(next);
    }
}
void MoveSpider(int src) {
    std::queue<std::pair<int, int>>q;
    std::vector<bool>visited(graph.size(), false);
    q.push({ src,0 });
    while (!q.empty()) {
        int curr = q.front().first;
        int dist = q.front().second;
        q.pop();
        if (visited[curr] || dist > 3) continue;
        visited[curr] = true;
        //std::cout << curr << " " << dist << std::endl;;
        if (curr != src && dist == 3) moves.insert(curr);
        for (int i = 1; i < 7; i++) {
            int neigh = graph[curr][i];
            //Freedom to move rule
            int left = graph[curr][(i + 4) % 6 + 1], right = graph[curr][i % 6 + 1];
            if (left != -1 && right != -1 && left != src && right != src &&
                tiles[left].type != empty &&
                tiles[right].type != empty &&
                tiles[neigh].type == empty) continue;
            if (neigh != -1 && !visited[neigh] && tiles[neigh].type == empty && HasNeighbours(neigh, src)) {
                if ((right != -1 && right != src && tiles[right].type != empty) ||
                    (left != -1 && left != src && tiles[left].type != empty)) {
                    q.push({ neigh,dist + 1 });
                }
            }
        }
    }
}
void MoveBeetle(int src) {
    for (int i = 1; i < 7; i++) {
        int neigh = graph[src][i];
        if (neigh == -1) continue;
        //Freedom to move rule
        int left = graph[src][(i + 4) % 6 + 1], right = graph[src][i % 6 + 1];
        if (left != -1 && right != -1 &&
            tiles[left].type != empty && tiles[right].type != empty &&
            tiles[left].hexZ >= tiles[src].hexZ && tiles[right].hexZ >= tiles[src].hexZ &&
            tiles[neigh].hexZ < tiles[src].hexZ) continue;
        if (/*tiles[neigh].type == empty && */HasNeighbours(neigh, src) || tiles[src].hexZ > 0) {
            moves.insert(neigh);
        }
    }
}
void MoveLadybug(int src) {
    std::queue<std::pair<int, int>>q;
    q.push({ src, 0 });
    while (!q.empty()) {
        int curr = q.front().first;
        int dist = q.front().second;
        q.pop();
        std::cout << curr << " " << dist << std::endl;
        if (dist > 2) continue;
        if (dist == 2) {
            for (int j = 1; j < 7; j++) {
                int left = graph[curr][(j + 4) % 6 + 1], right = graph[curr][j % 6 + 1];
                int tempZ = tempZ = tiles[curr].hexZ + 1;
                if (tiles[left].hexZ >= tempZ && tiles[right].hexZ >= tempZ) continue;
                if (tiles[graph[curr][j]].type == empty) {
                    moves.insert(graph[curr][j]);
                }
            }
        }
        for (int i = 1; i < 7; i++) {
            int neigh = graph[curr][i];
            int left = graph[curr][(i + 4) % 6 + 1], right = graph[curr][i % 6 + 1];
            int tempZ = 0;
            if (dist == 0) {
                if (tiles[neigh].hexZ < tiles[left].hexZ && tiles[neigh].hexZ < tiles[right].hexZ) {
                    continue;
                }
            }
            else {
                tempZ = tiles[curr].hexZ + 1;
                if (tiles[left].hexZ >= tempZ && tiles[right].hexZ >= tempZ &&
                    tiles[neigh].hexZ < tempZ) {
                    continue;
                }
            }
            if (neigh != -1 && neigh != src && dist < 2 && tiles[neigh].type != empty) {
                q.push({ neigh,dist + 1 });
            }
        }
    }
}
void MovePillbug(int src,int prevMove, int pillbugMove) {
    for (int i = 1; i < 7; i++) {
        int neigh = graph[src][i];
        int left = graph[src][(i + 4) % 6 + 1], right = graph[src][i % 6 + 1];
        if (tiles[left].hexZ > 0 && tiles[right].hexZ > 0) continue;
        if (tiles[neigh].type == empty) {
            pb_empty.insert(neigh);
        }
        else if (tiles[neigh].hexZ == 0 && Connected(neigh) && neigh != prevMove && neigh != pillbugMove) {
            pb_tiles.insert(neigh);
        }
    }
}
void MoveMosquito(int src,int &activePillbug) {
    if (tiles[src].hexZ > 0) {
        MoveBeetle(src);
        return;
    }
    for (int i = 1; i < 7; i++) {
        int neigh = graph[src][i];
        if (tiles[neigh].hexZ > 0) {
            MoveBeetle(src);
            continue;
        }
        if (neigh == -1 || tiles[neigh].type == empty) continue;
        switch (tiles[neigh].insectType) {
        case 0:
            MoveQueen(src);
            break;
        case 1:
            MoveAnt(src);
            break;
        case 2:
            MoveGrasshopper(src);
            break;
        case 3:
            MoveSpider(src);
            break;
        case 4:
            MoveBeetle(src);
            break;
        case 5:
            MoveLadybug(src);
            break;
        case 7:
            MoveQueen(src);
            activePillbug = src;
            break;
        }
    }
}