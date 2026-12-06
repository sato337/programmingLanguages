#include <math.h>
#include "euler_calculator.h"

double calculate_value(double n) {
    return pow(1.0 + 1.0 / n, n);
}
