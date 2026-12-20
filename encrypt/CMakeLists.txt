add_executable(aes-encrypt
    src/aes_encrypt.c
    src/main.c
)
target_include_directories(aes-encrypt PRIVATE include)
target_link_libraries(aes-encrypt PRIVATE aes-core)
