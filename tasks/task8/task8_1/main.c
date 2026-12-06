#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "output.h"

int main(void){
        FILE* fp = fopen("input.txt", "r");
        if(fp == NULL){
                perror("Error open file: ");
                return 1;
        }

        int N, t, k;
        if (fscanf(fp, "%d %d %d", &N, &t, &k) != 3){
                fprintf(stderr, "Ошибка чтения чисел из input.txt\n");
                fclose(fp);
                return 1;
        }

        fclose(fp);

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
