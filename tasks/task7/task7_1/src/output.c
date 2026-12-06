#include <stdio.h>
#include "output.h"

void print_header(void) {
    for (int i = 0; i < 85; i++){ printf("-"); }
    printf("\n");
    printf("| %-18s | %-18s | %-18s | %-18s |\n", "n", "(1+1/n)^n", "e", "delta");
    for (int i = 0; i < 85; i++){
        if ((i == 0) || (i == 84) || (i % 21 == 0)){
            printf("|");
        } else {
            printf("-");
        }
    }
    printf("\n");
}

void print_row(double n, double val, double e, double delta) {
    printf("| %-18.0f | %-18.10f | %-18.10f | %-18.10f |\n", n, val, e, delta);
}

void print_footer(void) {
    for (int i = 0; i < 85; i++){ printf("-"); }
    printf("\n");
}
