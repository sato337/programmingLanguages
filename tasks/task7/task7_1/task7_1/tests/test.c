#include <stdio.h>
#include <math.h>
#include "euler_calculator.h"

int main(void) {
    printf("Запуск тестов...\n");
    
    // Проверяем, что функция считает правильно для n=1
    double val = calculate_value(1.0);
    if (fabs(val - 2.0) < 1e-9) {
        printf("[OK] calculate_value(1) == 2.0\n");
    } else {
        printf("[FAIL] calculate_value(1) != 2.0\n");
    }

    return 0;
}
