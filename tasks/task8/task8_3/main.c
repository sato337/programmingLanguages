#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "xorFile.h"
#include "genRandKey.h"
#include "rsaEncDecryption.h"

#define PHI_N 3120

static int gcd(int a, int b) {
    while (b) { int t = a % b; a = b; b = t; }
    return a;
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    if (argc != 4) {
        printf("Usage: %s <-c|-d> <filename> <exponent>\n", argv[0]);
        return 1;
    }


    const char *filename = argv[2];
    int exponent         = atoi(argv[3]);
    const char *keyfile  = "key";

    if (argv[1][0] == '-' && argv[1][1] == 'c') {
        if (exponent <= 1 || gcd(exponent, PHI_N) != 1) {
            fprintf(stderr, "Invalid e=%d: gcd(e,%d) != 1\n", exponent, PHI_N);
            return 1;
        }

        char *xorKey = genRandKey((rand() % 1000) + 1);

        xorFile(filename, xorKey);
        rsaEncryptKeyToFile(xorKey, exponent, keyfile);
        free(xorKey);
    }
    else { /* 'd' */
        char *xorKey = rsaDecryptKeyFromFile(exponent, keyfile);

        xorFile(filename, xorKey);
        free(xorKey);
    }

    return 0;
}
