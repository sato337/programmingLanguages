#include <stdio.h>

int main() {
    int i, j;
    printf("Heello%2$n, world!%1$n\n", &i, &j);
    printf("%d %*d", i, 3, j);
    return 0;
}
