#include <stdio.h>
#include "output.h"

void drawGrid(int N, int grid[N][N], int iter){
        char filename[64];
        snprintf(filename, sizeof(filename), "results/iter_%03d.txt", iter); 
        FILE* fp = fopen(filename, "w");
        if (fp == NULL) {
                perror("Error open file");
                return;
        }

        fprintf(fp, "\niter %d\n", iter);

        fprintf(fp, "+");
        for (int i = 0; i < N; i++){ fprintf(fp, "---+"); }
        fprintf(fp, "\n");
        for (int i = 0; i < N; i++){ 
                fprintf(fp, "|");
                for (int j = 0; j < N; j++){ 
                        fprintf(fp, " %d |", grid[i][j]);
                 }
        fprintf(fp, "\n");
        fprintf(fp, "+");
        for (int m = 0; m < N; m++){ fprintf(fp, "---+"); }
        fprintf(fp, "\n");

        }
        fclose(fp);
}
