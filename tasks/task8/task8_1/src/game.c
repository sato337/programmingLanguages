#include "game.h"

int countLives(int N, int grid[N][N], int r, int c){
        int count = 0;
        for (int i = -1; i <= 1; i++){ 
                for (int j = -1; j <= 1; j++){ 

                        if (i == 0 && j == 0) {
                                continue;
                        }
                        int chR = r + i;
                        int chC = c + j;
                        if ((chR >= 0) && (chR < N) &&(chC >= 0)&& (chC < N) && grid[chR][chC] == 1){
                                count++;
                        }
                }
        }

        return count;
}

void nextGen(int N, int grid[N][N], int nextGrid[N][N]){
        for (int i = 0; i < N; i++){ 
                for (int j = 0; j < N; j++){
                        int neighbors = countLives(N, grid, i, j);
                        
                        if (grid[i][j] == 0){
                                if (neighbors == 3){ 
                                        nextGrid[i][j] = 1;
                                }  else {
                                        nextGrid[i][j] = 0;
                                }
                        }else {
                                if (neighbors == 3){ 
                                        nextGrid[i][j] = 1;
                                }else if ((neighbors > 3) ||(neighbors < 2) ) {
                                        nextGrid[i][j] = 0;
                                } else {
                                        nextGrid[i][j] = 1;
                                }
                        }
                }
        }
}
