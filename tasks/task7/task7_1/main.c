#include <stdio.h>
#include <math.h>
#include <float.h>
#include "euler_calculator.h"
#include "output.h"

int main(void){
    double n = 1.0;
    double val, delta;

    print_header();

    while (1){
        val = calculate_value(n);
        delta = fabs(val - M_E);
        
        print_row(n, val, M_E, delta);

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

    print_footer();
    return 0;
}
