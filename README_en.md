# 🔐 c-aes

[한국어](./README.md) | **English**

***Pusan National University, School of Computer Science and Engineering, Information Security (Spring 2025): AES encryption / decryption programs in C***

2025.04., 2026.12.

This project implements the publicly available AES algorithm in C, and provides it as two programs: `aes-encrypt`, which encrypts a string, and `aes-decrypt`, which decrypts it back.


## 🎮 Project Overview

- This project was done as an **assignment for an undergraduate information security course**. **Every step of AES is implemented by hand**, from SubBytes, ShiftRows, and MixColumns to the key expansion, using only the C standard library

- The programs support **AES-128, AES-192, and AES-256**, and follow the FIPS-197 standard, so they produce the same ciphertext as OpenSSL

- Given a plaintext and a key, they print the ciphertext in hexadecimal, and given that ciphertext and the key, they print the original plaintext


## ✨ Features

- **Three Key Sizes**

  Encrypts and decrypts with a key size of 128, 192, or 256 bits, chosen with a command-line argument. AES-128 is used if it is omitted

- **Standard-Compliant Ciphertext**

  The results match the examples in FIPS-197 Appendix C. With the same key and plaintext bytes, the ciphertext is the same as that of OpenSSL in ECB mode, and ciphertext made by OpenSSL can be decrypted as well

- **String Keys**

  Keys are entered as strings, not in hexadecimal. Strings shorter or longer than the key size are also converted to fit the key size

- **Multibyte Characters**

  Plaintext and keys are processed byte by byte, so multibyte characters such as Korean can be used

- **Invalid Input Checks**

  Ciphertext that is not hexadecimal or has an invalid length, and decrypted results with invalid padding, are reported as errors instead of being printed


## 🧑‍💻 Work Details

### AES Core Operations

- **Goal**

  Implement the operations shared by encryption and decryption so that they work with all three key sizes

- **Implementation**

  A 16-byte block is handled as a 4x4 array in column-major order, like the State in FIPS-197. `rot_word()`, which rotates a word, takes the direction as an argument and is used for ShiftRows, InvShiftRows, and RotWord in the key expansion. The GF(2^8) multiplication needed for MixColumns and InvMixColumns is computed by `gf_multiply()` with shifts and XORs, and whenever the value exceeds 8 bits, it is reduced back to 8 bits by XORing `0x11B`, which represents the irreducible polynomial `x^8 + x^4 + x^3 + x + 1`

  `key_expansion()` generates the round keys based on the number of words in the key and the number of rounds returned by `get_n_r()`, so a single function handles all three key sizes. For AES-256, it applies an additional SubWord once every 8 words

- **Related Code**

  [`core/src/aes.c`](./core/src/aes.c), [`core/src/aes_key_schedule.c`](./core/src/aes_key_schedule.c), [`encrypt/src/aes_encrypt.c`](./encrypt/src/aes_encrypt.c), [`decrypt/src/aes_decrypt.c`](./decrypt/src/aes_decrypt.c)


### Encryption and Decryption Programs

- **Goal**

  Encrypt a string on the command line, and decrypt the printed ciphertext by entering it as is

- **Implementation**

  `key_convert()` XORs the bytes of the key string into an array of the key size, wrapping around at the end, so that strings whose length differs from the key size can also be used as keys. `encrypt()` adds PKCS#7 padding to make the plaintext a multiple of 16 bytes and then encrypts it block by block. `decrypt()` decrypts block by block, then checks every byte of the padding and removes it, and returns `NULL` if the padding is invalid

  Ciphertext contains bytes that cannot be printed on the screen, so it is exchanged as a hexadecimal string. Prompts and errors are written to standard error and results to standard output, so the results can be passed to a file or another program

- **Limitations and Future Work**

  Because each block is encrypted separately in **ECB mode**, identical plaintext blocks always become identical ciphertext blocks. Because the key string is converted only with XOR, easily guessed strings are vulnerable to brute-force attacks, and different strings can result in the same key. There is no authentication value to check whether the ciphertext has been changed, so even with a wrong key, the padding happens to be valid with a probability of about 1/255 and garbled text can be printed. These can be improved by using a mode of operation that also provides authentication, such as GCM, and a key derivation function such as PBKDF2

- **Related Code**

  [`encrypt/src/main.c`](./encrypt/src/main.c), [`decrypt/src/main.c`](./decrypt/src/main.c), [`core/src/aes_key_schedule.c`](./core/src/aes_key_schedule.c)


## 🛠️ Tech Stack

- **Language**: C99

- **Build**: CMake


## 🖥️ Architecture

```mermaid
flowchart TD
    key[Key string] --> convert[Key conversion]
    convert --> expansion[Key expansion]
    plain[Plaintext] --> pad[Add padding]
    pad --> enc[Block encryption]
    expansion --> enc
    enc --> hex[Hexadecimal ciphertext]
    hex --> dec[Block decryption]
    expansion --> dec
    dec --> unpad[Check and remove padding]
    unpad --> result[Plaintext]
```


## 📁 Directory Structure

```
c-aes/
├── core/
│   ├── include/    // Declarations of the core operations and key expansion
│   └── src/        // Implementation of the core operations and key expansion
├── decrypt/
│   ├── include/    // Declarations of decryption
│   └── src/        // Implementation of decryption and its program
├── encrypt/
│   ├── include/    // Declarations of encryption
│   └── src/        // Implementation of encryption and its program
└── CMakeLists.txt  // Build configuration
```


## ❓ Build and Run

### Building from Source

- Requirements

    - A C compiler that supports C99

    - CMake 3.13 or later

1. Configure with `cmake -S . -B build` from the repository root

2. Build with `cmake --build build`

3. Run `aes-encrypt` and `aes-decrypt`, created in the build folder


### Running

Run a program and enter the text and the key as prompted. The command-line argument is the key size, one of `128`, `192`, and `256`. If it is omitted, `128` is used.

```sh
$ ./build/aes-encrypt 256
Input plain text > 싸우자 세상아
Input key > 미안해 오지마
40ee4aec1e73227b648efb65bed01d11f039ad151b980bdc85f7d3de2e175c3a
$ ./build/aes-decrypt 256
Input encrypted text > 40ee4aec1e73227b648efb65bed01d11f039ad151b980bdc85f7d3de2e175c3a
Input key > 미안해 오지마
싸우자 세상아
```

When using files as input, the plaintext file and the key file must each be a single line that ends with a newline.

```sh
$ echo 'Hello, world!' > plain.txt
$ echo '1q2w3e4r' > key.txt
$ cat plain.txt key.txt | ./build/aes-encrypt 2> /dev/null > encrypted.txt
$ cat encrypted.txt
7f559370135ed3e8deea2273b5b660b0
$ cat encrypted.txt key.txt | ./build/aes-decrypt 2> /dev/null > decrypted.txt
$ cat decrypted.txt
Hello, world!
```

- Notes

    - To decrypt, enter the same key and key size that were used to encrypt

    - Up to 1023 bytes of plaintext and 255 bytes of the key are read, and anything beyond that is discarded


## ⚖️ License

This project's code is released under the MIT License. See [LICENSE](./LICENSE) for details.
