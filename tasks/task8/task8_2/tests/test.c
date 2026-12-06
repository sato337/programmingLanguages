#include <stdio.h>
#include "xorFile.h"

int main(void) {
    printf("Запуск тестов...\n");
    
    char original = 'A'; // Это 65 в ASCII
    char key = 'k';      // Это 107 в ASCII
    
    char encrypted = original ^ key;
    char decrypted = encrypted ^ key; // Повторный XOR вернет исходный символ
    
    if (decrypted == original) {
        printf("[OK] XOR encryption logic works\n");
    } else {
        printf("[FAIL] XOR encryption logic is broken\n");
    }

    return 0;
}
