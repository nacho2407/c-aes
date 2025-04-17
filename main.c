#include <stdio.h>
#include <stdlib.h>

#include "aes_encryption.h"

#define MAX_PLAIN_TEXT 20
#define MAX_PLAIN_KEY 256

/*
 * @brief 테스트 함수
 */
void test(void);

int main(void)
{
        test();

        return 0;
}

void test(void)
{
        char plain_text[MAX_PLAIN_TEXT];

        printf("Input plain text > ");

        fgets(plain_text, MAX_PLAIN_TEXT, stdin);
        plain_text[strlen(plain_text) - 1] = '\0';

        char plain_key[MAX_PLAIN_KEY];

        printf("Input key > ");

        fgets(plain_key, MAX_PLAIN_KEY, stdin);
        plain_key[strlen(plain_key) - 1] = '\0';

        char* encrypted_text = encrypt(plain_text, strlen(plain_text), plain_key, AES_128);

        free(encrypted_text);
}
