#include <stdio.h>
#include "xorFile.h" 

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <filename> <key>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    const char *key = argv[2];

    xorFile(filename, key); 

    return 0;
}
