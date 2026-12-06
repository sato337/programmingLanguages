#include <stdio.h>
#include <math.h>
#include <float.h>

int main(void){
        double n = 1.0;
        double val, delta;

        for (int i = 0; i < 85; i++){ printf("-"); }
        printf("\n");
        printf("| %-18s | %-18s | %-18s | %-18s |\n", "n", "(1+1/n)^n", "e", "delta");
        for (int i = 0; i < 85; i++){
                if ((i == 0) || (i == 84) || (i % 21 == 0)){
                         printf("|");
                } else{
                         printf("-");

                }
        }
        printf("\n");


        while (1){
                val = pow(1.0 + 1.0/n, n);
                delta = fabs(val - M_E);
                printf("| %-18.0f | %-18.10f | %-18.10f | %-18.10f |\n", n, val, M_E, delta);
                if ((delta <= DBL_EPSILON) || ((1.0 + 1.0 / n) == 1.0) || (n >= 100000000.0)){
                        break;
                }

                if (n == 1.0){
                        n = 50.0;
                } else if (n == 50.0){
                        n = 100.0;
                } else{
                        n *= 10.0;
                        }


        }
        for (int i = 0; i < 85; i++){ printf("-"); }
        return 0;

}
