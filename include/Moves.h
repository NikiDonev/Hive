#pragma once
bool HasNeighbours(int i, int otherI);
void DFS(int src, std::vector<bool>& visited);
bool Connected(int src);

void MoveQueen(int src);
void MoveAnt(int src);
void MoveGrasshopper(int src);
void MoveSpider(int src);
void MoveBeetle(int src);
void MoveLadybug(int src);
void MovePillbug(int src, int prevMove, int pillbugMove);
void MoveMosquito(int src,int &activePillbug);