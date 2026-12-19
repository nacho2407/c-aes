add_executable(aes-encrypt
    ../decrypt/aes_decrypt.c
    aes_encrypt.c
    main.c
)
target_include_directories(aes-encrypt PRIVATE ../decrypt)
target_link_libraries(aes-encrypt PRIVATE aes-core)
