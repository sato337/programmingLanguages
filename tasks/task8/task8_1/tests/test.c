#include <stdio.h>
#include "game.h"

int main(void) {
    printf("Запуск тестов...\n");
    
    int grid[3][3] = {
        {1, 1, 0},
        {1, 1, 0},
        {0, 0, 0}
    };
    
    int lives = countLives(3, grid, 0, 0);
    if (lives == 3) {
        printf("[OK] countLives(0,0) == 3\n");
    } else {
        printf("[FAIL] countLives(0,0) != 3\n");
    }

    return 0;
}
