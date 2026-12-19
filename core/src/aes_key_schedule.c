#include "aes_key_schedule.h"

const uint8_t R_CON[14][4] = {
        {0x01, 0x00, 0x00, 0x00},
        {0x02, 0x00, 0x00, 0x00},
        {0x04, 0x00, 0x00, 0x00},
        {0x08, 0x00, 0x00, 0x00},
        {0x10, 0x00, 0x00, 0x00},
        {0x20, 0x00, 0x00, 0x00},
        {0x40, 0x00, 0x00, 0x00},
        {0x80, 0x00, 0x00, 0x00},
        {0x1B, 0x00, 0x00, 0x00},
        {0x36, 0x00, 0x00, 0x00},
        {0x6C, 0x00, 0x00, 0x00},
        {0xD8, 0x00, 0x00, 0x00},
        {0xAB, 0x00, 0x00, 0x00},
        {0x4D, 0x00, 0x00, 0x00}
};

void key_convert(const char* str_key, uint8_t* key, Mode mode)
{
        for (size_t i = 0; i < mode; i++)
                key[i] = 0;

        size_t len = strlen(str_key);
        
        for (size_t i = 0; i < len; i++)
                key[i % mode] ^= str_key[i];
}

void key_expansion(const uint8_t* key, uint8_t word[][WORD_SIZE], Mode mode)
{
        // 총 필요한 라운드 워드 수
        size_t n_w = (get_n_r(mode) + 1) * 4;

        // 입력 키의 워드 수
        size_t n_k = mode / WORD_SIZE;

        for(size_t i = 0; i < n_k; i++) {
                for(size_t j = 0; j < WORD_SIZE; j++)
                        word[i][j] = key[i * WORD_SIZE + j];
        }

        for(size_t i = n_k; i < n_w; i++) {
                if(i % n_k == 0) {
                        // 매 라운드의 첫 워드

                        uint8_t temp[WORD_SIZE];
                        
                        memcpy(temp, word[i - 1], sizeof(uint8_t) * WORD_SIZE);

                        rot_word(temp, 1, LEFT);
        
                        sub_word(temp);

                        for(size_t j = 0; j < WORD_SIZE; j++)
                                word[i][j] = word[i - WORD_SIZE][j] ^ temp[j] ^ R_CON[i / n_k - 1][j];
                } else if(mode == AES_256 && i % n_k == 4) {
                        // 키의 워드 수가 6을 초과할 경우 i % n_k == 4일 때 특수 처리 필요(비선형성을 위해)
                        uint8_t temp[WORD_SIZE];
                        
                        memcpy(temp, word[i - 1], sizeof(uint8_t) * WORD_SIZE);

                        sub_word(temp);

                        for(size_t j = 0; j < WORD_SIZE; j++)
                                word[i][j] = word[i - WORD_SIZE][j] ^ temp[j];
                }else {
                        for(size_t j = 0; j < WORD_SIZE; j++)
                                word[i][j] = word[i - WORD_SIZE][j] ^ word[i - 1][j];
                }
        }
}
