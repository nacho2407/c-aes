#ifndef AES_H
#define AES_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define WORD_SIZE 4

// GF(2^8); x^8 + x^4 + x^3 + x + 1
#define MOD_POLY 0x11B

#define RIGHT 0
#define LEFT 1

/*
 * @brief AES 알고리즘에 사용할 키 크기
 */
typedef enum
{
        AES_128 = 16,
        AES_192 = 24,
        AES_256 = 32
} Mode;

/*
 * @brief 바이트 Substitution에 사용하는 S-box
 */
extern const uint8_t S_BOX[16][16];

/*
 * @brief Mode 별로 라운드 개수를 반환하는 함수
 */
size_t get_n_r(Mode mode);

/*
 * @brief 워드를 n만큼 Rotation하는 함수
 */
void rot_word(uint8_t word[WORD_SIZE], size_t n, int direction);

/*
 * @brief 워드를 S-box를 이용해 Substitution하는 함수
 */
void sub_word(uint8_t word[WORD_SIZE]);

/*
 * @brief 텍스트를 크기에 맞는 블록 배열로 변환하는 함수
 */
void blockificate(const char* text, size_t text_size, uint8_t (*block)[WORD_SIZE][WORD_SIZE], size_t n_b);

/*
 * @brief GF(2^8) 유한체 상에서 곱셈을 수행하는 함수
 */
uint8_t gf_multiply(uint8_t x, uint8_t y);

/*
 * @brief 블록에 라운드 키들을 Add하는 함수
 */
void add_round_key(uint8_t block[WORD_SIZE][WORD_SIZE], uint8_t word[][WORD_SIZE], size_t round);

// for debug
#include <stdio.h>

void print_block(uint8_t (*block)[WORD_SIZE][WORD_SIZE], size_t n_b);
#endif
