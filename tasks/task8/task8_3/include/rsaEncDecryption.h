#ifndef RSAENCDECRYPTION_H
#define RSAENCDECRYPTION_H

/* Зашифровать XOR-ключ открытой экспонентой e и записать в файл */
void rsaEncryptKeyToFile(const char *key, int e, const char *keyfile);

/* Прочитать файл, расшифровать ключ секретной экспонентой d.
   Возвращает malloc'нутый ключ или NULL при ошибке. */
char *rsaDecryptKeyFromFile(int d, const char *keyfile);

#endif
