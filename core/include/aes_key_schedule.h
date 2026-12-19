/*!
 * \file aes_key_schedule.h
 *
 * \brief AES 키 변환과 키 확장
 *        AES key conversion and key expansion
 */

#ifndef AES_KEY_H
#define AES_KEY_H

#include <stdint.h>

#include "aes.h"

extern const uint8_t R_CON[14][4];

/*!
 * \brief 입력받은 문자열을 AES 키 크기에 맞게 변환한다
 *        converts the input string to fit the AES key size
 *
 * \param str_key 키 문자열
 *                key string
 * \param key 결과를 저장할 배열. 크기는 mode바이트 이상
 *            array to store the result. at least mode bytes
 * \param mode AES 키 크기
 *             AES key size
 */
void key_convert(const char* str_key, uint8_t* key, Mode mode);

/*!
 * \brief 키 크기에 따라 키를 이용하여 필요한 수의 워드 배열을 만든다
 *        expands the key into the number of words required by the key size
 *
 * \param key mode바이트 크기의 키
 *            key of mode bytes
 * \param word 결과를 저장할 워드 배열. 크기는 (라운드 개수 + 1) * 4개 이상
 *             word array to store the result. at least (number of rounds + 1) * 4 words
 * \param mode AES 키 크기
 *             AES key size
 */
void key_expansion(const uint8_t* key, uint8_t word[][WORD_SIZE], Mode mode);
#endif
