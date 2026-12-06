#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void drawGrid(int N, int grid[N][N], int iter){
	printf("\niter %d\n", iter);

	printf("+");
	for (int i = 0; i < N; i++){ printf("---+"); }
	printf("\n");
	for (int i = 0; i < N; i++){ 
		printf("|");
		for (int j = 0; j < N; j++){ 
			printf(" %d |", grid[i][j]);
		 }
	printf("\n");
	printf("+");
	for (int m = 0; m < N; m++){ printf("---+"); }
	printf("\n");

	}
}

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



int main(int argc, char *argv[]){
	int N = atoi(argv[1]); 
	int t = atoi(argv[2]); 
	int k = atoi(argv[3]);
	int countD1 = 0; 

	int (*matr)[N] = calloc(N, sizeof(*matr));
	int (*nextMatr)[N] = calloc(N, sizeof(*nextMatr));
	
	srand(time(NULL));
	while (countD1 < t){
		int r = rand() % N;
		int c = rand() % N;
		if (matr[r][c] == 0){
			matr[r][c] = 1;
			countD1++; 
		}
	}

	drawGrid(N, matr, 0);

	for (int i = 1; i <= k; i++){
		nextGen(N, matr, nextMatr);

		int (*tmp)[N] = matr;
		matr = nextMatr;
		nextMatr = tmp;

		drawGrid(N, matr, i);
	}

	free(matr);
	free(nextMatr);
	return 0;

}
