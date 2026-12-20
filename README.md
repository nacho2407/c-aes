# 🔐 c-aes

**한국어** | [English](./README_en.md)

***부산대학교 정보컴퓨터공학부 정보보안(2025-1): C로 구현한 AES 암호화 / 복호화 프로그램***

2025.04., 2026.12.

공개된 알고리즘을 이용해 AES를 C로 구현하고, 문자열을 암호화하는 `aes-encrypt`와 이를 다시 복호화하는 `aes-decrypt`로 구성했습니다.


## 🎮 프로젝트 소개

- **학부 정보보안 강의의 과제**로 진행한 프로젝트입니다. C 표준 라이브러리만 사용해 SubBytes, ShiftRows, MixColumns, 키 확장까지 **AES의 모든 단계를 직접 구현**했습니다

- **AES-128, AES-192, AES-256**을 지원하고, FIPS-197 표준에 맞게 동작해 OpenSSL과 동일한 암호문을 생성합니다

- 평문과 키를 입력하면 암호문을 16진수로 출력하고, 그 암호문과 키를 입력하면 원래 평문을 출력합니다


## ✨ 구현 결과

- **세 가지 키 크기**

  실행 인자로 128, 192, 256비트 중 하나를 골라 암호화하고 복호화합니다. 생략하면 AES-128을 사용합니다

- **표준과 같은 암호문**

  FIPS-197 부록 C의 예시와 결과가 같습니다. 키와 평문의 바이트가 같으면 OpenSSL의 ECB 모드와 같은 암호문이 나오고, OpenSSL이 생성한 암호문도 복호화합니다

- **문자열 키**

  키를 16진수가 아닌 문자열로 입력합니다. 키 크기보다 짧거나 긴 문자열도 키 크기에 맞게 변환해 사용합니다

- **여러 바이트 글자**

  평문과 키를 바이트 단위로 처리하므로 한글처럼 여러 바이트로 이루어진 글자도 사용할 수 있습니다

- **잘못된 입력 확인**

  16진수가 아니거나 길이가 맞지 않는 암호문, 복호화한 뒤 패딩이 올바르지 않은 결과는 출력하지 않고 오류를 알립니다


## 🧑‍💻 작업 상세

### AES 핵심 연산

- **목표**

  암호화와 복호화가 함께 사용하는 연산을 세 가지 키 크기에 모두 적용할 수 있게 구현합니다

- **구현 내용**

  16바이트 블록은 FIPS-197의 State와 같은 열 우선 순서의 4x4 배열로 다룹니다. 워드를 회전시키는 `rot_word()`는 방향을 인자로 받아 ShiftRows, InvShiftRows, 키 확장의 RotWord에 모두 사용합니다. MixColumns와 InvMixColumns에 필요한 GF(2^8) 곱셈은 `gf_multiply()`가 시프트와 XOR로 계산하며, 값이 8비트를 넘을 때마다 기약 다항식 `x^8 + x^4 + x^3 + x + 1`을 나타내는 `0x11B`를 XOR해 8비트로 줄입니다

  `key_expansion()`은 키의 워드 수와 `get_n_r()`이 반환하는 라운드 수를 기준으로 라운드 키를 생성해, 세 가지 키 크기를 함수 하나로 처리합니다. AES-256에서는 워드 8개마다 한 번씩 SubWord를 추가로 적용합니다

- **관련 코드**

  [`core/src/aes.c`](./core/src/aes.c), [`core/src/aes_key_schedule.c`](./core/src/aes_key_schedule.c), [`encrypt/src/aes_encrypt.c`](./encrypt/src/aes_encrypt.c), [`decrypt/src/aes_decrypt.c`](./decrypt/src/aes_decrypt.c)


### 암호화와 복호화 프로그램

- **목표**

  명령줄에서 문자열을 암호화하고, 출력된 암호문을 그대로 입력해 복호화할 수 있게 합니다

- **구현 내용**

  `key_convert()`는 키 문자열의 바이트를 키 크기만큼의 배열에 순서대로 순환하며 XOR해, 길이가 다른 문자열도 키로 사용할 수 있게 합니다. `encrypt()`는 평문에 PKCS#7 패딩을 더해 16바이트의 배수로 맞춘 뒤 블록마다 암호화합니다. `decrypt()`는 블록마다 복호화한 뒤 패딩의 모든 바이트를 확인해 제거하고, 패딩이 올바르지 않으면 `NULL`을 반환합니다

  암호문에는 화면에 출력할 수 없는 바이트가 포함되므로 16진수 문자열로 입출력합니다. 입력 안내와 오류는 표준 오류로, 결과는 표준 출력으로 내보내 결과를 파일이나 다른 프로그램으로 전달할 수 있습니다

- **한계와 개선 방향**

  블록을 각각 암호화하는 **ECB 모드**이므로 같은 평문 블록은 항상 같은 암호문 블록이 됩니다. 키 문자열은 XOR만으로 변환하므로 추측하기 쉬운 문자열은 무차별 대입에 취약하고, 서로 다른 문자열이 같은 키가 될 수도 있습니다. 암호문이 변경되었는지 확인하는 인증 값이 없어, 틀린 키를 입력해도 약 1/255의 확률로 패딩 검사를 통과해 깨진 글자가 출력될 수 있습니다. GCM처럼 인증을 함께 제공하는 운영 모드와 PBKDF2 같은 키 유도 함수를 사용하면 개선할 수 있습니다

- **관련 코드**

  [`encrypt/src/main.c`](./encrypt/src/main.c), [`decrypt/src/main.c`](./decrypt/src/main.c), [`core/src/aes_key_schedule.c`](./core/src/aes_key_schedule.c)


## 🛠️ 기술 스택

- **Language**: C99

- **Build**: CMake


## 🖥️ 구조

```mermaid
flowchart TD
    key[키 문자열] --> convert[키 변환]
    convert --> expansion[키 확장]
    plain[평문] --> pad[패딩 추가]
    pad --> enc[블록 암호화]
    expansion --> enc
    enc --> hex[16진수 암호문]
    hex --> dec[블록 복호화]
    expansion --> dec
    dec --> unpad[패딩 확인과 제거]
    unpad --> result[평문]
```


## 📁 디렉토리 구조

```
c-aes/
├── core/
│   ├── include/    // 핵심 연산과 키 확장 선언
│   └── src/        // 핵심 연산과 키 확장 구현
├── decrypt/
│   ├── include/    // 복호화 선언
│   └── src/        // 복호화와 프로그램 구현
├── encrypt/
│   ├── include/    // 암호화 선언
│   └── src/        // 암호화와 프로그램 구현
└── CMakeLists.txt  // 빌드 설정
```


## ❓ 빌드 및 실행

### 소스 빌드

- 요구 사항

    - C99를 지원하는 C 컴파일러

    - CMake 3.13 이상

1. 저장소 루트에서 `cmake -S . -B build`로 구성

2. `cmake --build build`로 빌드

3. 빌드 폴더에 생성된 `aes-encrypt`, `aes-decrypt` 실행


### 실행

프로그램을 실행하고, 안내에 따라 텍스트와 키를 입력합니다. 실행 인자는 키 크기이며 `128`, `192`, `256` 중 하나입니다. 생략하면 `128`을 사용합니다.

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

파일로 입력할 때 평문과 키 파일은 각각 줄바꿈으로 끝나는 한 줄이어야 합니다.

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

- 참고

    - 복호화할 때는 암호화할 때와 같은 키와 키 크기를 입력해야 합니다

    - 평문은 1023바이트, 키는 255바이트까지 읽고 넘는 부분은 버립니다


## ⚖️ 라이선스

이 프로젝트의 코드는 MIT 라이선스로 공개합니다. 자세한 내용은 [LICENSE](./LICENSE)를 확인해 주세요.
