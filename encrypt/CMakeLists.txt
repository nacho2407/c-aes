add_executable(aes-encrypt
    ../decrypt/src/aes_decrypt.c
    src/aes_encrypt.c
    src/main.c
)
target_include_directories(aes-encrypt PRIVATE ../decrypt/include include)
target_link_libraries(aes-encrypt PRIVATE aes-core)
