#ifndef GAME_H
#define GAME_H

// Считает количество живых соседей вокруг клетки (r, c)
int countLives(int N, int grid[N][N], int r, int c);

// Вычисляет следующее поколение клеток по правилам игры
void nextGen(int N, int grid[N][N], int nextGrid[N][N]);

#endif
