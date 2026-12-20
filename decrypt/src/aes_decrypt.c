#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "aes_decrypt.h"

const uint8_t INV_SBOX[16][16] = {
    { 0x52, 0x09, 0x6A, 0xD5, 0x30, 0x36, 0xA5, 0x38,
      0xBF, 0x40, 0xA3, 0x9E, 0x81, 0xF3, 0xD7, 0xFB },
    { 0x7C, 0xE3, 0x39, 0x82, 0x9B, 0x2F, 0xFF, 0x87,
      0x34, 0x8E, 0x43, 0x44, 0xC4, 0xDE, 0xE9, 0xCB },
    { 0x54, 0x7B, 0x94, 0x32, 0xA6, 0xC2, 0x23, 0x3D,
      0xEE, 0x4C, 0x95, 0x0B, 0x42, 0xFA, 0xC3, 0x4E },
    { 0x08, 0x2E, 0xA1, 0x66, 0x28, 0xD9, 0x24, 0xB2,
      0x76, 0x5B, 0xA2, 0x49, 0x6D, 0x8B, 0xD1, 0x25 },
    { 0x72, 0xF8, 0xF6, 0x64, 0x86, 0x68, 0x98, 0x16,
      0xD4, 0xA4, 0x5C, 0xCC, 0x5D, 0x65, 0xB6, 0x92 },
    { 0x6C, 0x70, 0x48, 0x50, 0xFD, 0xED, 0xB9, 0xDA,
      0x5E, 0x15, 0x46, 0x57, 0xA7, 0x8D, 0x9D, 0x84 },
    { 0x90, 0xD8, 0xAB, 0x00, 0x8C, 0xBC, 0xD3, 0x0A,
      0xF7, 0xE4, 0x58, 0x05, 0xB8, 0xB3, 0x45, 0x06 },
    { 0xD0, 0x2C, 0x1E, 0x8F, 0xCA, 0x3F, 0x0F, 0x02,
      0xC1, 0xAF, 0xBD, 0x03, 0x01, 0x13, 0x8A, 0x6B },
    { 0x3A, 0x91, 0x11, 0x41, 0x4F, 0x67, 0xDC, 0xEA,
      0x97, 0xF2, 0xCF, 0xCE, 0xF0, 0xB4, 0xE6, 0x73 },
    { 0x96, 0xAC, 0x74, 0x22, 0xE7, 0xAD, 0x35, 0x85,
      0xE2, 0xF9, 0x37, 0xE8, 0x1C, 0x75, 0xDF, 0x6E },
    { 0x47, 0xF1, 0x1A, 0x71, 0x1D, 0x29, 0xC5, 0x89,
      0x6F, 0xB7, 0x62, 0x0E, 0xAA, 0x18, 0xBE, 0x1B },
    { 0xFC, 0x56, 0x3E, 0x4B, 0xC6, 0xD2, 0x79, 0x20,
      0x9A, 0xDB, 0xC0, 0xFE, 0x78, 0xCD, 0x5A, 0xF4 },
    { 0x1F, 0xDD, 0xA8, 0x33, 0x88, 0x07, 0xC7, 0x31,
      0xB1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xEC, 0x5F },
    { 0x60, 0x51, 0x7F, 0xA9, 0x19, 0xB5, 0x4A, 0x0D,
      0x2D, 0xE5, 0x7A, 0x9F, 0x93, 0xC9, 0x9C, 0xEF },
    { 0xA0, 0xE0, 0x3B, 0x4D, 0xAE, 0x2A, 0xF5, 0xB0,
      0xC8, 0xEB, 0xBB, 0x3C, 0x83, 0x53, 0x99, 0x61 },
    { 0x17, 0x2B, 0x04, 0x7E, 0xBA, 0x77, 0xD6, 0x26,
      0xE1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0C, 0x7D }
};

/*!
 * \brief 블록을 역 S-box를 이용해 치환한다
 *        substitutes the bytes of a block with the inverse S-box
 *
 * \param block 치환할 블록
 *              block to substitute
 */
static void inv_sub_bytes(uint8_t block[WORD_SIZE][WORD_SIZE]);

/*!
 * \brief 블록의 행을 오른쪽으로 이동시킨다
 *        shifts the rows of a block to the right
 *
 * \param block 행을 이동시킬 블록
 *              block whose rows are shifted
 */
static void inv_shift_rows(uint8_t block[WORD_SIZE][WORD_SIZE]);

/*!
 * \brief 블록의 열을 역행렬을 이용해 섞는다
 *        mixes the columns of a block with the inverse matrix
 *
 * \param block 열을 섞을 블록
 *              block whose columns are mixed
 */
static void inv_mix_columns(uint8_t block[WORD_SIZE][WORD_SIZE]);

/*!
 * \brief 패딩이 올바른지 확인하고 그 자리에서 문자열을 끝낸다
 *        checks the padding and ends the string where it starts
 *
 * \param text 패딩이 붙은 평문. 크기는 text_size + 1바이트 이상
 *             plaintext with padding. at least text_size + 1 bytes
 * \param text_size 패딩을 더한 평문의 바이트 수
 *                  number of bytes in the plaintext including the padding
 * \return 패딩이 올바른지 여부
 *         whether the padding is valid
 */
static bool remove_padding(char* text, size_t text_size);

char* decrypt(const char* encrypted_text, size_t text_size, const char* key, Mode mode)
{
    if (text_size == 0 || text_size % (WORD_SIZE * WORD_SIZE) != 0) {
        return NULL;
    }

    size_t n_b = text_size / (WORD_SIZE * WORD_SIZE);

    uint8_t (*block)[WORD_SIZE][WORD_SIZE] =
        (uint8_t (*)[WORD_SIZE][WORD_SIZE]) malloc(sizeof(uint8_t[WORD_SIZE][WORD_SIZE]) * n_b);

    // 크기가 블록 크기의 배수이므로 패딩 없이 변환
    // no padding is added since the size is a multiple of the block size
    blockificate(encrypted_text, text_size, block, n_b);

    uint8_t c_key[AES_256];

    key_convert(key, c_key, mode);

    size_t n_r = get_n_r(mode);

    uint8_t (*word)[WORD_SIZE] =
        (uint8_t (*)[WORD_SIZE]) malloc(sizeof(uint8_t[WORD_SIZE]) * ((n_r + 1) * WORD_SIZE));

    key_expansion(c_key, word, mode);

    for (size_t b = 0; b < n_b; b++) {
        // 마지막 라운드 키 적용
        // apply the last round key
        add_round_key(block[b], word, n_r);

        // (n_r - 1) ~ 1 라운드
        // rounds (n_r - 1) to 1
        for (int r = n_r - 1; r >= 1; r--) {
            inv_shift_rows(block[b]);
            inv_sub_bytes(block[b]);
            add_round_key(block[b], word, r);
            inv_mix_columns(block[b]);
        }

        // 첫 라운드(InvMixColumns 생략)
        // first round (InvMixColumns omitted)
        inv_shift_rows(block[b]);
        inv_sub_bytes(block[b]);
        add_round_key(block[b], word, 0);
    }

    char* decrypted_text = (char*) malloc(sizeof(char) * (text_size + 1));

    for (size_t i = 0; i < n_b; i++) {
        for (size_t j = 0; j < WORD_SIZE; j++) {
            for (size_t k = 0; k < WORD_SIZE; k++) {
                decrypted_text[i * (WORD_SIZE * WORD_SIZE) + j * WORD_SIZE + k] =
                    (char) block[i][k][j];
            }
        }
    }

    free(word);

    free(block);

    if (!remove_padding(decrypted_text, text_size)) {
        free(decrypted_text);

        return NULL;
    }

    return decrypted_text;
}

static void inv_sub_bytes(uint8_t block[WORD_SIZE][WORD_SIZE])
{
    for (size_t i = 0; i < WORD_SIZE; i++) {
        for (size_t j = 0; j < WORD_SIZE; j++) {
            uint8_t val = block[i][j];
            block[i][j] = INV_SBOX[(val >> 4) & 0x0F][val & 0x0F];
        }
    }
}

static void inv_shift_rows(uint8_t block[WORD_SIZE][WORD_SIZE])
{
    for (size_t i = 1; i < WORD_SIZE; i++) {
        rot_word(block[i], i, RIGHT);
    }
}

static void inv_mix_columns(uint8_t block[WORD_SIZE][WORD_SIZE])
{
    static const uint8_t INV_MIX_MATRIX[WORD_SIZE][WORD_SIZE] = {
        { 0x0E, 0x0B, 0x0D, 0x09 },
        { 0x09, 0x0E, 0x0B, 0x0D },
        { 0x0D, 0x09, 0x0E, 0x0B },
        { 0x0B, 0x0D, 0x09, 0x0E }
    };

    for (size_t j = 0; j < WORD_SIZE; j++) {
        uint8_t temp[WORD_SIZE];
        for (size_t i = 0; i < WORD_SIZE; i++) {
            temp[i] = block[i][j];
        }

        for (size_t i = 0; i < WORD_SIZE; i++) {
            block[i][j] = gf_multiply(INV_MIX_MATRIX[i][0], temp[0])
                          ^ gf_multiply(INV_MIX_MATRIX[i][1], temp[1])
                          ^ gf_multiply(INV_MIX_MATRIX[i][2], temp[2])
                          ^ gf_multiply(INV_MIX_MATRIX[i][3], temp[3]);
        }
    }
}

static bool remove_padding(char* text, size_t text_size)
{
    size_t padding = (unsigned char) text[text_size - 1];

    if (padding == 0 || padding > WORD_SIZE * WORD_SIZE) {
        return false;
    }

    for (size_t i = text_size - padding; i < text_size; i++) {
        if ((unsigned char) text[i] != padding) {
            return false;
        }
    }

    text[text_size - padding] = '\0';

    return true;
}
