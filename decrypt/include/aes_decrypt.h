/*!
 * \file aes_decrypt.h
 *
 * \brief AES 복호화
 *        AES decryption
 */

#ifndef AES_DECRYPT_H
#define AES_DECRYPT_H

#include <stddef.h>
#include <stdint.h>

#include "aes.h"
#include "aes_key_schedule.h"

extern const uint8_t INV_SBOX[16][16];

/*!
 * \brief AES 복호화를 수행한다
 *        performs AES decryption
 *
 * \param block 복호화할 블록 배열. 결과도 같은 배열에 저장
 *              block array to decrypt. the result is stored in the same array
 * \param n_b 블록 개수
 *            number of blocks
 * \param word 모든 라운드의 키 워드 배열
 *             array of key words for all rounds
 * \param n_r 라운드 개수
 *            number of rounds
 * \param text_size 평문의 바이트 수. 현재 쓰지 않음
 *                  number of bytes in the plaintext. currently unused
 */
void decrypt(uint8_t (*block)[WORD_SIZE][WORD_SIZE], size_t n_b, uint8_t (*word)[WORD_SIZE],
             size_t n_r, size_t text_size);
#endif
