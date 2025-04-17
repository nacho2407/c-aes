#ifndef AES_ENCRYPTION_H
#define AES_ENCRYPTION_H

#include <stdlib.h>

#include "aes.h"
#include "aes_key_schedule.h"

extern const uint8_t MIX_MATRIX[WORD_SIZE][WORD_SIZE];

/*
 * @brief AES Encryption을 수행하는 함수
 */
char* encrypt(const char* plain_text, size_t text_size, const char* key, Mode mode);
#endif
