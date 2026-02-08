#pragma once

bool HasNeighbours(int i, int otherI);

void UpdateGraph(int idx);
void CreateTiles(int idx);
void SwapPositions(int index1, int index2);
void DeleteTile(int idx);
void RemoveTiles(int idx);
void FullGraphUpdate();
void UpdateNeighbours(int i);
void MoveTiles(int i);
void BeetleUp(int i);
void BeetleSlide(int i);
void BeetleDown(int i);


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