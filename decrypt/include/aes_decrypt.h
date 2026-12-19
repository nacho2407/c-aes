#ifndef AES_DECRYPT_H
#define AES_DECRYPT_H

#include <stddef.h>
#include <stdint.h>

#include "aes.h"
#include "aes_key_schedule.h"

extern const uint8_t INV_SBOX[16][16];

/*
 * @brief AES Decryption을 수행하는 함수
 */
void decrypt(uint8_t (*block)[WORD_SIZE][WORD_SIZE], size_t n_b, uint8_t (*word)[WORD_SIZE],
             size_t n_r, size_t text_size);
#endif
