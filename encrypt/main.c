#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aes_encrypt.h"

#define MAX_PLAIN_TEXT 1024
#define MAX_PLAIN_KEY 256

/*!
 * \brief 키 크기 문자열을 Mode로 변환한다
 *        converts a key size string to a Mode
 *
 * \param str 키 크기 문자열. 128, 192, 256 중 하나
 *            key size string. one of 128, 192, and 256
 * \param mode 결과를 저장할 Mode
 *             Mode to store the result
 * \return 지원하는 키 크기인지 여부
 *         whether the key size is supported
 */
static bool parse_mode(const char* str, Mode* mode);

/*!
 * \brief 한 줄을 읽어 줄바꿈을 지우고, 버퍼를 넘는 나머지 입력은 버린다
 *        reads a line, removes the newline, and discards input beyond the buffer
 *
 * \param buf 입력을 저장할 버퍼
 *            buffer to store the input
 * \param size 버퍼의 바이트 수
 *             number of bytes in the buffer
 */
static void read_line(char* buf, int size);

int main(int argc, char* argv[])
{
    Mode mode = AES_128;

    if (argc > 2 || (argc == 2 && !parse_mode(argv[1], &mode))) {
        fprintf(stderr, "Usage: aes-encrypt [128|192|256]\n");

        return 1;
    }

    char plain_text[MAX_PLAIN_TEXT];

    fprintf(stderr, "Input plain text > ");

    read_line(plain_text, MAX_PLAIN_TEXT);

    char plain_key[MAX_PLAIN_KEY];

    fprintf(stderr, "Input key > ");

    read_line(plain_key, MAX_PLAIN_KEY);

    size_t text_size = strlen(plain_text);

    char* encrypted_text = encrypt(plain_text, text_size, plain_key, mode);

    // 패딩을 더한 암호문의 바이트 수
    // number of bytes in the ciphertext including the padding
    size_t encrypted_size = (text_size / (WORD_SIZE * WORD_SIZE) + 1) * (WORD_SIZE * WORD_SIZE);

    for (size_t i = 0; i < encrypted_size; i++) {
        printf("%02x", (unsigned char) encrypted_text[i]);
    }

    printf("\n");

    free(encrypted_text);

    return 0;
}

static bool parse_mode(const char* str, Mode* mode)
{
    if (strcmp(str, "128") == 0) {
        *mode = AES_128;
    } else if (strcmp(str, "192") == 0) {
        *mode = AES_192;
    } else if (strcmp(str, "256") == 0) {
        *mode = AES_256;
    } else {
        return false;
    }

    return true;
}

static void read_line(char* buf, int size)
{
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }

    size_t len = strcspn(buf, "\n");

    if (buf[len] != '\n') {
        int c;

        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    buf[len] = '\0';
}
