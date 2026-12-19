#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aes_encrypt.h"

#define MAX_PLAIN_TEXT 20
#define MAX_PLAIN_KEY 256

/*
 * @brief 테스트 함수
 */
void test(void);

/*
 * @brief 한 줄을 읽어 줄바꿈을 지우고, 버퍼를 넘는 나머지 입력은 버리는 함수
 */
static void read_line(char* buf, int size);

int main(void)
{
        test();

        return 0;
}

void test(void)
{
        char plain_text[MAX_PLAIN_TEXT];

        printf("Input plain text > ");

        read_line(plain_text, MAX_PLAIN_TEXT);

        char plain_key[MAX_PLAIN_KEY];

        printf("Input key > ");

        read_line(plain_key, MAX_PLAIN_KEY);

        char* encrypted_text = encrypt(plain_text, strlen(plain_text), plain_key, AES_128);

        free(encrypted_text);
}

static void read_line(char* buf, int size)
{
        if(fgets(buf, size, stdin) == NULL) {
                buf[0] = '\0';
                return;
        }

        size_t len = strcspn(buf, "\n");

        if(buf[len] != '\n') {
                int c;

                while((c = getchar()) != '\n' && c != EOF)
                        ;
        }

        buf[len] = '\0';
}
