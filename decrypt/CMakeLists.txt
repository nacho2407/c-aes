add_executable(aes-decrypt
    src/aes_decrypt.c
    src/main.c
)
target_include_directories(aes-decrypt PRIVATE include)
target_link_libraries(aes-decrypt PRIVATE aes-core)
