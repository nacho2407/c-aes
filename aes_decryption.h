#ifndef AES_DECRYPTION_H
#define AES_DECRYPTION_H

#include <stdlib.h>

#include "aes.h"
#include "aes_key_schedule.h"

extern const uint8_t INV_SBOX[16][16];

/*
 * @brief AES Decryption을 수행하는 함수
 */
void decrypt(uint8_t (*block)[WORD_SIZE][WORD_SIZE], size_t n_b, uint8_t (*word)[WORD_SIZE], size_t n_r, size_t t_s);
#endif
