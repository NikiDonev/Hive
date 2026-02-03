#include <vector>
#include <unordered_set>
#include <stack>
#include <queue>
#include "Tile.h"

extern std::vector<std::vector<int>>graph;
extern std::unordered_set<int>moves;
extern std::vector<Tile>tiles;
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