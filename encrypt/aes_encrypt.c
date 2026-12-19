#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "aes_decrypt.h"
#include "aes_encrypt.h"

const uint8_t MIX_MATRIX[WORD_SIZE][WORD_SIZE] = {
    { 0x02, 0x03, 0x01, 0x01 },
    { 0x01, 0x02, 0x03, 0x01 },
    { 0x01, 0x01, 0x02, 0x03 },
    { 0x03, 0x01, 0x01, 0x02 }
};

/*!
 * \brief 블록을 S-box를 이용해 치환한다
 *        substitutes the bytes of a block with the S-box
 *
 * \param block 치환할 블록
 *              block to substitute
 */
static void sub_bytes(uint8_t block[WORD_SIZE][WORD_SIZE]);

/*!
 * \brief 블록의 행을 왼쪽으로 이동시킨다
 *        shifts the rows of a block to the left
 *
 * \param block 행을 이동시킬 블록
 *              block whose rows are shifted
 */
static void shift_rows(uint8_t block[WORD_SIZE][WORD_SIZE]);

/*!
 * \brief 블록의 열을 특정 행렬을 이용해 섞는다
 *        mixes the columns of a block with a fixed matrix
 *
 * \param block 열을 섞을 블록
 *              block whose columns are mixed
 */
static void mix_columns(uint8_t block[WORD_SIZE][WORD_SIZE]);

char* encrypt(const char* plain_text, size_t text_size, const char* key, Mode mode)
{
    size_t n_b = text_size / (WORD_SIZE * WORD_SIZE) + 1;

    uint8_t (*block)[WORD_SIZE][WORD_SIZE] =
        (uint8_t (*)[WORD_SIZE][WORD_SIZE]) malloc(sizeof(uint8_t[WORD_SIZE][WORD_SIZE]) * n_b);

    blockificate(plain_text, text_size, block, n_b);

    printf("Initial Block > \n");
    print_block(block, n_b);

    uint8_t c_key[AES_256];

    key_convert(key, c_key, mode);

    size_t n_r = get_n_r(mode);

    uint8_t (*word)[WORD_SIZE] =
        (uint8_t (*)[WORD_SIZE]) malloc(sizeof(uint8_t[WORD_SIZE]) * ((n_r + 1) * WORD_SIZE));

    key_expansion(c_key, word, mode);

    for (size_t i = 0; i < n_b; i++) {
        add_round_key(block[i], word, 0);

        for (size_t j = 1; j < n_r; j++) {
            sub_bytes(block[i]);

            shift_rows(block[i]);

            mix_columns(block[i]);

            add_round_key(block[i], word, j);
        }

        sub_bytes(block[i]);

        shift_rows(block[i]);

        add_round_key(block[i], word, n_r);
    }

    char* encrypted_text = (char*) malloc(sizeof(char) * (n_b * WORD_SIZE * WORD_SIZE + 1));

    for (size_t i = 0; i < n_b; i++) {
        for (size_t j = 0; j < WORD_SIZE; j++) {
            for (size_t k = 0; k < WORD_SIZE; k++) {
                encrypted_text[i * (WORD_SIZE * WORD_SIZE) + j * WORD_SIZE + k] =
                    (char) block[i][k][j];
            }
        }
    }

    encrypted_text[n_b * WORD_SIZE * WORD_SIZE] = '\0';

    printf("Encrypted Block > ");

    print_block(block, n_b);

    decrypt(block, n_b, word, n_r, text_size);

    free(word);

    free(block);

    return encrypted_text;
}

static void sub_bytes(uint8_t block[WORD_SIZE][WORD_SIZE])
{
    for (size_t i = 0; i < WORD_SIZE; i++) {
        sub_word(block[i]);
    }
}

static void shift_rows(uint8_t block[WORD_SIZE][WORD_SIZE])
{
    for (size_t i = 1; i < WORD_SIZE; i++) {
        rot_word(block[i], i, LEFT);
    }
}

static void mix_columns(uint8_t block[WORD_SIZE][WORD_SIZE])
{
    for (size_t j = 0; j < WORD_SIZE; j++) {
        uint8_t temp[WORD_SIZE];
        for (size_t i = 0; i < WORD_SIZE; i++) {
            temp[i] = block[i][j];
        }

        for (size_t i = 0; i < WORD_SIZE; i++) {
            block[i][j] = gf_multiply(MIX_MATRIX[i][0], temp[0])
                          ^ gf_multiply(MIX_MATRIX[i][1], temp[1])
                          ^ gf_multiply(MIX_MATRIX[i][2], temp[2])
                          ^ gf_multiply(MIX_MATRIX[i][3], temp[3]);
        }
    }
}
