/*!
 * \file aes_encrypt.h
 *
 * \brief AES 암호화
 *        AES encryption
 */

#ifndef AES_ENCRYPT_H
#define AES_ENCRYPT_H

#include <stddef.h>
#include <stdint.h>

#include "aes.h"
#include "aes_key_schedule.h"

extern const uint8_t MIX_MATRIX[WORD_SIZE][WORD_SIZE];

/*!
 * \brief AES 암호화를 수행한다
 *        performs AES encryption
 *
 * \param plain_text 평문
 *                   plaintext
 * \param text_size 평문의 바이트 수
 *                  number of bytes in the plaintext
 * \param key 키 문자열
 *            key string
 * \param mode AES 키 크기
 *             AES key size
 * \return malloc으로 할당한 암호문(16바이트 단위로 패딩). 호출한 쪽에서 해제 필요
 *         ciphertext allocated with malloc (padded to 16-byte blocks). the caller must free it
 */
char* encrypt(const char* plain_text, size_t text_size, const char* key, Mode mode);
#endif
