#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "rsaEncDecryption.h"

#define RSA_N 3233

static int modPow(int base, int exp, int mod) {
    long long result = 1;
    long long b = base % mod;

    while (exp > 0) {
        if (exp & 1) result = (result * b) % mod;
        b = (b * b) % mod;
        exp >>= 1;
    }
    return (int)result;
}

void rsaEncryptKeyToFile(const char *key, int e, const char *keyfile) {
    FILE *fp = fopen(keyfile, "wb");

    uint32_t len = (uint32_t)strlen(key);
    fwrite(&len, sizeof(len), 1, fp);

    for (uint32_t i = 0; i < len; i++) {
        uint16_t c = (uint16_t)modPow((unsigned char)key[i], e, RSA_N);
        fwrite(&c, sizeof(c), 1, fp);
    }

    fclose(fp);
    printf("Key encrypted (e=%d) and written to '%s'\n", e, keyfile);
}

char *rsaDecryptKeyFromFile(int d, const char *keyfile) {
    FILE *fp = fopen(keyfile, "rb");
    if (!fp) {
        perror("Error opening key file for reading");
        return NULL;
    }

    uint32_t len = 0;
    fread(&len, sizeof(len), 1, fp);

    char *key = malloc(len + 1);

    for (uint32_t i = 0; i < len; i++) {
        uint16_t c = 0;
        fread(&c, sizeof(c), 1, fp);
        key[i] = (char)modPow(c, d, RSA_N);
    }

    key[len] = '\0';
    fclose(fp);
    return key;
}
