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
 * \param encrypted_text 암호문
 *                       ciphertext
 * \param text_size 암호문의 바이트 수
 *                  number of bytes in the ciphertext
 * \param key 키 문자열
 *            key string
 * \param mode AES 키 크기
 *             AES key size
 * \return malloc으로 할당한 평문. 크기나 패딩이 올바르지 않으면 NULL. 호출한 쪽에서 해제 필요
 *         plaintext allocated with malloc. NULL if the size or padding is invalid.
 *         the caller must free it
 */
char* decrypt(const char* encrypted_text, size_t text_size, const char* key, Mode mode);
#endif
