/*!
 * \file aes.h
 *
 * \brief AES 암호화와 복호화가 함께 쓰는 핵심 연산
 *        core operations shared by AES encryption and decryption
 */

#ifndef AES_H
#define AES_H

#include <stddef.h>
#include <stdint.h>

#define WORD_SIZE 4

// GF(2^8); x^8 + x^4 + x^3 + x + 1
#define MOD_POLY 0x11B

#define RIGHT 0
#define LEFT 1

/*!
 * \brief AES 알고리즘에 사용할 키 크기
 *        key sizes for the AES algorithm
 */
typedef enum
{
    AES_128 = 16,
    AES_192 = 24,
    AES_256 = 32
} Mode;

/*!
 * \brief 바이트 치환에 사용하는 S-box
 *        S-box used for byte substitution
 */
extern const uint8_t S_BOX[16][16];

/*!
 * \brief 키 크기별로 라운드 개수를 반환한다
 *        returns the number of rounds for a key size
 *
 * \param mode AES 키 크기
 *             AES key size
 * \return 라운드 개수. 지원하지 않는 키 크기면 0
 *         number of rounds. 0 if the key size is not supported
 */
size_t get_n_r(Mode mode);

/*!
 * \brief 워드를 n만큼 회전시킨다
 *        rotates a word by n bytes
 *
 * \param word 회전시킬 워드
 *             word to rotate
 * \param n 회전시킬 바이트 수
 *          number of bytes to rotate by
 * \param direction 회전 방향. LEFT 또는 RIGHT
 *                  direction to rotate. LEFT or RIGHT
 */
void rot_word(uint8_t word[WORD_SIZE], size_t n, int direction);

/*!
 * \brief 워드를 S-box를 이용해 치환한다
 *        substitutes the bytes of a word with the S-box
 *
 * \param word 치환할 워드
 *             word to substitute
 */
void sub_word(uint8_t word[WORD_SIZE]);

/*!
 * \brief 텍스트를 크기에 맞는 블록 배열로 변환한다
 *        converts text into an array of blocks that fits its size
 *
 * \param text 변환할 텍스트
 *             text to convert
 * \param text_size 텍스트의 바이트 수
 *                  number of bytes in the text
 * \param block 결과를 저장할 블록 배열
 *              block array to store the result
 * \param n_b 블록 개수
 *            number of blocks
 */
void blockificate(const char* text, size_t text_size, uint8_t (*block)[WORD_SIZE][WORD_SIZE],
                  size_t n_b);

/*!
 * \brief GF(2^8) 유한체 상에서 곱셈을 수행한다
 *        performs multiplication in the finite field GF(2^8)
 *
 * \param a 곱할 값
 *          value to multiply
 * \param b 곱할 값
 *          value to multiply
 * \return 곱셈 결과
 *         product of a and b
 */
uint8_t gf_multiply(uint8_t a, uint8_t b);

/*!
 * \brief 블록에 라운드 키들을 더한다
 *        adds the round keys to a block
 *
 * \param block 라운드 키를 더할 블록
 *              block to add the round keys to
 * \param word 모든 라운드의 키 워드 배열
 *             array of key words for all rounds
 * \param round 라운드 번호
 *              round number
 */
void add_round_key(uint8_t block[WORD_SIZE][WORD_SIZE], uint8_t word[][WORD_SIZE], size_t round);

// 디버그용
// for debug
void print_block(uint8_t (*block)[WORD_SIZE][WORD_SIZE], size_t n_b);
#endif
