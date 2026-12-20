#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aes_decrypt.h"

// 16진수 2048자까지. 더 긴 입력은 2049자로 잘려 parse_hex()가 거부
// up to 2048 hex digits. longer input is cut to 2049 digits and rejected by parse_hex()
#define MAX_ENCRYPTED_TEXT 2050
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
 * \brief 16진수 문자열을 바이트 배열로 변환한다
 *        converts a hex string to a byte array
 *
 * \param hex 16진수 문자열
 *            hex string
 * \param bytes 결과를 저장할 배열. 크기는 hex 길이의 절반 이상
 *              array to store the result. at least half the length of hex
 * \return 올바른 16진수 문자열인지 여부
 *         whether the hex string is valid
 */
static bool parse_hex(const char* hex, char* bytes);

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
        fprintf(stderr, "Usage: aes-decrypt [128|192|256]\n");

        return 1;
    }

    char hex_text[MAX_ENCRYPTED_TEXT];

    fprintf(stderr, "Input encrypted text > ");

    read_line(hex_text, MAX_ENCRYPTED_TEXT);

    char plain_key[MAX_PLAIN_KEY];

    fprintf(stderr, "Input key > ");

    read_line(plain_key, MAX_PLAIN_KEY);

    char encrypted_text[MAX_ENCRYPTED_TEXT / 2];

    if (!parse_hex(hex_text, encrypted_text)) {
        fprintf(stderr, "Encrypted text is not a valid hex string\n");

        return 1;
    }

    char* decrypted_text = decrypt(encrypted_text, strlen(hex_text) / 2, plain_key, mode);

    if (decrypted_text == NULL) {
        fprintf(stderr, "Decryption failed: check the encrypted text, key, and key size\n");

        return 1;
    }

    printf("%s\n", decrypted_text);

    free(decrypted_text);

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

static bool parse_hex(const char* hex, char* bytes)
{
    size_t len = strlen(hex);

    if (len % 2 != 0) {
        return false;
    }

    for (size_t i = 0; i < len; i += 2) {
        if (!isxdigit((unsigned char) hex[i]) || !isxdigit((unsigned char) hex[i + 1])) {
            return false;
        }

        char digits[3] = { hex[i], hex[i + 1], '\0' };

        bytes[i / 2] = (char) strtoul(digits, NULL, 16);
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
