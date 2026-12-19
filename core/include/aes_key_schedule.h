#ifndef AES_KEY_H
#define AES_KEY_H

#include <stdint.h>

#include "aes.h"

extern const uint8_t R_CON[14][4];

/*
 * @brief 입력받은 문자열을 AES 키 크기에 맞게 변환하는 함수
 */
void key_convert(const char* str_key, uint8_t* key, Mode mode);

/*
 * @brief 키 크기에 따라 키를 이용하여 필요한 수의 word 배열을 반환하는 함수
 */
void key_expansion(const uint8_t* key, uint8_t word[][WORD_SIZE], Mode mode);
#endif
